#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include "internet.h"
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Bounce2.h>

//================================================MQTT================================================================
const char *mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char *mqtt_client_id = "senai134_esp_bomba";
const char *mqtt_topic_sub = "esp_central";   // ouve os comandos da central
const char *mqtt_topic_pub = "desarmadores";  // envia status para a central

WiFiClient espClient;
PubSubClient client(espClient);
unsigned long ultimaTentativaMqtt = 0;

//================================================PINOS===============================================================
const int ledVerm = 19;
const int ledVerd = 4;
const int ledAzu = 16;
const int ldr = 32;      // ADC1 (ADC2 nao funciona com Wi-Fi)
const int trig = 5;
const int echo = 18;     // lembrar do divisor 1k + 2k no ECHO (5 V -> 3,3 V)
const int poten = 34;    // ADC1, ok

// GPIO 12 e pino de boot. Jumpers em 25, 26 e 27.
const int pinoJumper[3] = {27, 26, 25};   // 0 = AZUL, 1 = ROXO, 2 = LARANJA
const char *corJumper[3] = {"AZUL", "ROXO", "LARANJA"};
Bounce jumper[3];

LiquidCrystal_I2C lcd(0x27, 20, 4);
Adafruit_MPU6050 mpu;
bool mpuOk = false;

//================================================CONFIGURACOES DO JOGO===============================================
const unsigned long TEMPO_TOTAL = 240000;       // 4 minutos
const unsigned long PENALIDADE_ERRO = 20000;    // -20 s a cada erro de um desarmador
const int TOTAL_ACOES = 4;                      // acoes (dicas) para desarmar
const unsigned long HOLD_MS = 1000;             // tempo que a condicao precisa ficar valida

const int LDR_ESCURO = 500;    // abaixo disso = sensor coberto    (CALIBRAR no Serial)
const int LDR_CLARO = 2000;    // acima disso = lanterna no sensor (CALIBRAR no Serial)
const float INCLINACAO_MIN = 40.0;  // graus
const int TOL_COFRE = 4;            // +- 4 %
const int TOL_DIST = 3;             // +- 3 cm

//================================================ACOES POSSIVEIS=====================================================
enum Acao {
  A_JUMPER_AZUL,      // 0  (a ordem dos 3 jumpers precisa casar com pinoJumper[])
  A_JUMPER_ROXO,      // 1
  A_JUMPER_LARANJA,   // 2
  A_INCLINAR,
  A_BALANCAR,
  A_LUZ_COBRIR,
  A_LUZ_ILUMINAR,
  A_COFRE,
  A_DISTANCIA,
  QTD_ACOES_POSSIVEIS
};

//================================================ESTADO DO JOGO======================================================
bool jogoAtivo = false;
bool explodida = false;            // true se a explosao foi detectada pela propria bomba
unsigned long fimDoJogo = 0;       // instante (millis) em que a bomba explode

int plano[TOTAL_ACOES];            // acoes sorteadas para esta partida (na ordem das dicas)
bool feito[TOTAL_ACOES];
unsigned long desde[TOTAL_ACOES];  // desde quando a condicao esta valida (0 = nao esta)
int dicasReveladas = 0;
int acoesCorretas = 0;
int alvoCofre = 50;                // % alvo do potenciometro
int alvoDist = 20;                 // cm alvo do ultrassonico

// Variáveis para o LED piscando na explosão
unsigned long tempoAntPiscaExplosao = 0;
const unsigned long intervaloPiscaExplosao = 250; // Velocidade do piscar em ms (menor = mais rápido)
bool estadoLedExplosao = LOW;

// leituras dos sensores
float inclinacaoGraus = 0;
int picos = 0;                     // contagem de "balancos"
unsigned long ultimoPico = 0;
int ldrValor = 0;
int cofrePct = 0;
float distCm = 0;

unsigned long ultimaLeituraMpu = 0;
unsigned long ultimaLeituraAnalog = 0;
unsigned long ultimaLeituraDist = 0;

// mensagem temporaria no LCD (sem delay)
char msgL1[21] = "";
char msgL2[21] = "";
unsigned long msgAte = 0;
unsigned long ledAte = 0;

char cacheLcd[4][21];              // evita reescrever o LCD sem necessidade

//================================================PROTOTIPOS==========================================================
void tentaMqtt();
void retornoMqtt(char *topic, byte *payload, unsigned int length);
void iniciaJogo();
void revelarDica();
void penalizar(unsigned long ms, const char *l1, const char *l2);
void completarAcao(int idx);
void desarmar();
void explodir(const char *motivo = "Tempo esgotado!");
void lerJumpers();
void lerSensores(unsigned long agora);
void avaliaAcoes(unsigned long agora);
void atualizaTela(unsigned long agora);
void textoDica(int acao, char *l1, char *l2);
void mostraMsg(const char *l1, const char *l2, unsigned long ms);
void escreveLinha(uint8_t linha, const char *txt);
void limpaTela();
void publicaStatus(const char *msg);

//================================================SETUP===============================================================
void setup() {
  Serial.begin(115200);
  Serial.setTimeout(5000);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  limpaTela();
  escreveLinha(1, "Conectando...");

  conexaoWifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(retornoMqtt);

  pinMode(ledVerm, OUTPUT);
  pinMode(ledVerd, OUTPUT);
  pinMode(ledAzu, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(poten, INPUT);
  pinMode(ldr, INPUT);

  for (int i = 0; i < 3; i++) {
    jumper[i].attach(pinoJumper[i], INPUT_PULLUP);
    jumper[i].interval(50);  // debounce
  }

  if (!mpu.begin()) {
    Serial.println("Falha ao encontrar o MPU6050. Verifique as ligacoes!");
    mpuOk = false;
  } else {
    Serial.println("MPU6050 encontrado com sucesso!");
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    mpuOk = true;
  }

  randomSeed(esp_random());

  // espera a primeira conexao MQTT (so no inicio)
  while (!client.connected()) {
    tentaMqtt();
    delay(100);
    
  }
  
  limpaTela();
  escreveLinha(0, "AGUARDANDO START...");
  escreveLinha(2, "Conectado ao MQTT");
  
  digitalWrite(ledAzu, HIGH);//pronto para começar
}

//================================================LOOP================================================================
void loop() {
  reconexaoWifi();
  tentaMqtt();
  client.loop();

  unsigned long agora = millis();

 // Se a bomba explodiu, faz o LED vermelho piscar continuamente
  if (explodida) {
    if (agora - tempoAntPiscaExplosao >= intervaloPiscaExplosao) {
      estadoLedExplosao = !estadoLedExplosao;
      digitalWrite(ledVerm, estadoLedExplosao);
      tempoAntPiscaExplosao = agora;
    }
  } else {
    // Comportamento normal para penalidades durante o jogo
    if (ledAte != 0 && agora >= ledAte) {
      digitalWrite(ledVerm, LOW);
      ledAte = 0;
    }
  }

  if (!jogoAtivo) return;

  // 1. tempo restante (sempre visivel no LCD)
  long restante = (long)(fimDoJogo - agora);
  if (restante <= 0) {
    explodir();
    return;
  }

  // 2. entradas
  lerJumpers();
  if (!jogoAtivo) return;
  lerSensores(agora);
  avaliaAcoes(agora);
  if (!jogoAtivo) return;

  // 3. tela
  atualizaTela(agora);
}

//================================================INICIO / DICAS / PENALIDADES========================================
void iniciaJogo() {
  explodida = false;

  // sorteia 4 acoes diferentes entre as possiveis (Fisher-Yates)
  int pool[QTD_ACOES_POSSIVEIS];
  for (int i = 0; i < QTD_ACOES_POSSIVEIS; i++) pool[i] = i;
  for (int i = QTD_ACOES_POSSIVEIS - 1; i > 0; i--) {
    int j = random(i + 1);
    int t = pool[i]; pool[i] = pool[j]; pool[j] = t;
  }
  for (int i = 0; i < TOTAL_ACOES; i++) {
    plano[i] = pool[i];
    feito[i] = false;
    desde[i] = 0;
  }

  alvoCofre = random(2, 10) * 10;   // 20, 30 ... 90 %
  alvoDist = random(1, 4) * 10;     // 10, 20 ou 30 cm

  dicasReveladas = 0;
  acoesCorretas = 0;
  picos = 0;
  fimDoJogo = millis() + TEMPO_TOTAL;
  jogoAtivo = true;
  digitalWrite(ledVerm, LOW);
  ledAte = 0;

  Serial.print("Plano da partida:");
  for (int i = 0; i < TOTAL_ACOES; i++) {
    Serial.print(" ");
    Serial.print(plano[i]);
  }
  Serial.printf(" | cofre=%d%% dist=%dcm\n", alvoCofre, alvoDist);

  limpaTela();
  mostraMsg("JOGO INICIADO!", "Aguarde a 1a dica", 2500);
}

void revelarDica() {
  // if (!jogoAtivo || dicasReveladas >= TOTAL_ACOES) return;
  // dicasReveladas++;

  // char l1[21], l2[21];
  // textoDica(plano[dicasReveladas - 1], l1, l2);
  // Serial.printf("DICA %d: %s %s\n", dicasReveladas, l1, l2);
  // mostraMsg(l1, l2, 4000);  // destaca a nova dica por 4 s

  
  if (!jogoAtivo || dicasReveladas >= TOTAL_ACOES) return;
  dicasReveladas++;

  char l1[21], l2[21];
  textoDica(plano[dicasReveladas - 1], l1, l2);
  Serial.printf("DICA %d: %s %s\n", dicasReveladas, l1, l2);
  mostraMsg(l1, l2, 6000);  // destaca a nova dica por 6 s

}

void penalizar(unsigned long ms, const char *l1, const char *l2) {
  if (!jogoAtivo) return;
  fimDoJogo -= ms;
  digitalWrite(ledVerm, HIGH);
  ledAte = millis() + 1500;
  mostraMsg(l1, l2, 1500);
  if ((long)(fimDoJogo - millis()) <= 0) explodir();
}

void completarAcao(int idx) {
  feito[idx] = true;
  desde[idx] = 0;
  acoesCorretas++;
  Serial.printf("Acao %d concluida (%d/%d)\n", idx, acoesCorretas, TOTAL_ACOES);

  if (acoesCorretas >= TOTAL_ACOES) {
    desarmar();
  } else {
    mostraMsg("CORRETO!", "Acao concluida", 2000);
  }
}

void desarmar() {
  jogoAtivo = false;
  publicaStatus("desarmada");
  digitalWrite(ledVerm, LOW);
  digitalWrite(ledVerd, HIGH);
  limpaTela();
  escreveLinha(0, " BOMBA DESARMADA! ");
  escreveLinha(2, " Vitoria da Equipe! ");
}

void explodir(const char *motivo) {
  jogoAtivo = false;
  explodida = true;
  publicaStatus("explodiu");
  

  limpaTela();
  escreveLinha(1, "  BOOM! EXPLODIU!  ");
  escreveLinha(2, motivo);


}

//================================================LEITURA DE ENTRADAS=================================================
void lerJumpers() {
  for (int j = 0; j < 3; j++) {
    jumper[j].update();
    if (jumper[j].rose()) {  // LOW -> HIGH = jumper removido
      int acaoJ = A_JUMPER_AZUL + j;
      int idx = -1;
      for (int i = 0; i < dicasReveladas; i++) {
        if (plano[i] == acaoJ && !feito[i]) idx = i;
      }
      if (idx >= 0) {
        completarAcao(idx);
      } else {
        char motivo[21];
        snprintf(motivo, sizeof(motivo), "Jumper %s errado!", corJumper[j]);
        explodir(motivo);
      }
      if (!jogoAtivo) return;
    }
  }
}

void lerSensores(unsigned long agora) {
  // MPU6050 a cada 20 ms
  if (mpuOk && agora - ultimaLeituraMpu >= 20) {
    ultimaLeituraMpu = agora;
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    float mag = sqrt(a.acceleration.x * a.acceleration.x +
                     a.acceleration.y * a.acceleration.y +
                     a.acceleration.z * a.acceleration.z);
    if (mag > 0.1) {
      // angulo entre o eixo Z do sensor e a vertical (0 = bomba deitada)
      inclinacaoGraus = degrees(acos(constrain(a.acceleration.z / mag, -1.0, 1.0)));
    }

    // balanco = variacoes bruscas da aceleracao
    if (fabs(mag - 9.81) > 10.0 && agora - ultimoPico > 150) {
      picos++;
      ultimoPico = agora;
    }
    if (agora - ultimoPico > 1500) picos = 0;
  }

  // LDR + potenciometro a cada 100 ms (media de 8 leituras)
  if (agora - ultimaLeituraAnalog >= 100) {
    ultimaLeituraAnalog = agora;
    long somaL = 0, somaP = 0;
    for (int i = 0; i < 8; i++) {
      somaL += analogRead(ldr);
      somaP += analogRead(poten);
    }
    ldrValor = somaL / 8;
    cofrePct = map(somaP / 8, 0, 4095, 0, 100);
  }

  // ultrassonico so quando a acao estiver pendente
  if (agora - ultimaLeituraDist >= 100) {
    ultimaLeituraDist = agora;
    bool precisa = false;
    for (int i = 0; i < dicasReveladas; i++) {
      if (!feito[i] && plano[i] == A_DISTANCIA) precisa = true;
    }
    if (precisa) {
      digitalWrite(trig, LOW);
      delayMicroseconds(2);
      digitalWrite(trig, HIGH);
      delayMicroseconds(10);
      digitalWrite(trig, LOW);
      long duracao = pulseIn(echo, HIGH, 30000);
      distCm = (duracao == 0) ? 0 : duracao * 0.034 / 2;
    }
  }
}

void avaliaAcoes(unsigned long agora) {
  for (int i = 0; i < dicasReveladas; i++) {
    if (feito[i]) continue;
    int a = plano[i];
    if (a <= A_JUMPER_LARANJA) continue;  // jumpers sao tratados em lerJumpers()

    bool cond = false;
    unsigned long hold = HOLD_MS;

    switch (a) {
      case A_INCLINAR:     cond = mpuOk && inclinacaoGraus >= INCLINACAO_MIN; break;
      case A_BALANCAR:     cond = (picos >= 5); hold = 0; break;
      case A_LUZ_COBRIR:   cond = (ldrValor < LDR_ESCURO); break;
      case A_LUZ_ILUMINAR: cond = (ldrValor > LDR_CLARO); break;
      case A_COFRE:        cond = abs(cofrePct - alvoCofre) <= TOL_COFRE; break;
      case A_DISTANCIA:    cond = (distCm > 0 && fabs(distCm - alvoDist) <= TOL_DIST); break;
    }

    if (!cond) {
      desde[i] = 0;
      continue;
    }
    if (desde[i] == 0) desde[i] = agora | 1;  // |1 garante que nunca vira 0

    if (agora - desde[i] >= hold) {
      if (a == A_BALANCAR) picos = 0;
      completarAcao(i);
      if (!jogoAtivo) return;
    }
  }
}

//================================================TEXTOS E LCD========================================================
// Cada linha tem no maximo 20 caracteres e sem acento
void textoDica(int acao, char *l1, char *l2) {
  switch (acao) {
    case A_JUMPER_AZUL:    strcpy(l1, "Retire o jumper");   strcpy(l2, "da cor AZUL"); break;
    case A_JUMPER_ROXO:    strcpy(l1, "Retire o jumper");   strcpy(l2, "da cor ROXO"); break;
    case A_JUMPER_LARANJA: strcpy(l1, "Retire o jumper");   strcpy(l2, "da cor LARANJA"); break;
    case A_INCLINAR:       strcpy(l1, "Incline a bomba");   strcpy(l2, "ate uns 45 graus"); break;
    case A_BALANCAR:       strcpy(l1, "Balance a bomba");   strcpy(l2, "com forca!"); break;
    case A_LUZ_COBRIR:     strcpy(l1, "Cubra o sensor de"); strcpy(l2, "luz com a mao"); break;
    case A_LUZ_ILUMINAR:   strcpy(l1, "Ilumine o sensor");  strcpy(l2, "com a lanterna"); break;
    case A_COFRE:          strcpy(l1, "Gire o cofre ate");  snprintf(l2, 21, "o valor %d%%", alvoCofre); break;
    case A_DISTANCIA:      snprintf(l1, 21, "Mao a %d cm do", alvoDist); strcpy(l2, "sensor ultrassonico"); break;
    default:               strcpy(l1, ""); strcpy(l2, ""); break;
  }
}

void mostraMsg(const char *l1, const char *l2, unsigned long ms) {
  strncpy(msgL1, l1, 20); msgL1[20] = '\0';
  strncpy(msgL2, l2, 20); msgL2[20] = '\0';
  msgAte = millis() + ms;
}

void atualizaTela(unsigned long agora) {
  // linha 0: tempo + progresso (sempre visivel)
  long restante = (long)(fimDoJogo - agora);
  if (restante < 0) restante = 0;
  int seg = (restante + 999) / 1000;
  char buf[21];
  snprintf(buf, sizeof(buf), "TEMPO %02d:%02d ACAO %d/%d", seg / 60, seg % 60, acoesCorretas, TOTAL_ACOES);
  escreveLinha(0, buf);

  // linhas 1 e 2: mensagem temporaria OU dica pendente
  if (agora < msgAte) {
    escreveLinha(1, msgL1);
    escreveLinha(2, msgL2);
    snprintf(buf, sizeof(buf), "Dicas: %d/%d", dicasReveladas, TOTAL_ACOES);
    escreveLinha(3, buf);
    return;
  }

  // lista as acoes pendentes
  int pend[TOTAL_ACOES];
  int n = 0;
  for (int i = 0; i < dicasReveladas; i++) {
    if (!feito[i]) pend[n++] = i;
  }

  if (n == 0) {
    if (dicasReveladas >= TOTAL_ACOES) {
      escreveLinha(1, "Todas as dicas ok!");
      escreveLinha(2, "");
    } else {
      escreveLinha(1, "Aguardando a proxima");
      escreveLinha(2, "dica da central...");
    }
    snprintf(buf, sizeof(buf), "Dicas: %d/%d", dicasReveladas, TOTAL_ACOES);
    escreveLinha(3, buf);
    return;
  }

  // alterna entre as dicas pendentes a cada 3 s
  int sel = pend[(agora / 3000) % n];
  char l1[21], l2[21];
  textoDica(plano[sel], l1, l2);
  escreveLinha(1, l1);
  escreveLinha(2, l2);

  // linha 3: feedback ao vivo para cofre e distancia, senao contador de dicas
  if (plano[sel] == A_COFRE) {
    snprintf(buf, sizeof(buf), "Cofre atual: %d%%", cofrePct);
  } else if (plano[sel] == A_DISTANCIA) {
    snprintf(buf, sizeof(buf), "Distancia: %d cm", (int)distCm);
  } else {
    snprintf(buf, sizeof(buf), "Dicas: %d/%d  Falta:%d", dicasReveladas, TOTAL_ACOES, n);
  }
  escreveLinha(3, buf);
}

void escreveLinha(uint8_t linha, const char *txt) {
  char buf[21];
  snprintf(buf, sizeof(buf), "%-20s", txt);  // completa com espacos (apaga restos)
  if (strcmp(buf, cacheLcd[linha]) == 0) return;
  strcpy(cacheLcd[linha], buf);
  lcd.setCursor(0, linha);
  lcd.print(buf);
}

void limpaTela() {
  lcd.clear();
  for (int i = 0; i < 4; i++) cacheLcd[i][0] = '\0';
}

//================================================MQTT================================================================
void publicaStatus(const char *msg) {
  JsonDocument doc;
  doc["disp"] = "bomba";
  doc["msg"] = msg;
  String s;
  serializeJson(doc, s);
  client.publish(mqtt_topic_pub, s.c_str());
  Serial.print("Enviado: ");
  Serial.println(s);
}

void tentaMqtt() {
  if (client.connected()) return;
  if (millis() - ultimaTentativaMqtt < 2000) return;  // nao bloqueia o timer da bomba
  ultimaTentativaMqtt = millis();

  Serial.print("Conectando ao MQTT...");
  if (client.connect(mqtt_client_id)) {
    Serial.println("conectado!");
    client.subscribe(mqtt_topic_sub);
  } else {
    Serial.printf("falhou (%d)\n", client.state());
  }
}

void retornoMqtt(char *topic, byte *payload, unsigned int length) {
  String msgRecebida = "";
  for (unsigned int i = 0; i < length; i++) msgRecebida += (char)payload[i];
  Serial.print("Recebido: ");
  Serial.println(msgRecebida);

  JsonDocument doc;
  if (deserializeJson(doc, msgRecebida)) return;



  const char *dispositivo = doc["disp"];
  const char *comando = doc["msg"];
  if (!dispositivo || !comando) return;

  String cmd = String(comando);
  cmd.toLowerCase();

  if (cmd == "start") {
    iniciaJogo();
  }
  else if (cmd.startsWith("dica")) {   // central envia uma dica a cada acerto
    revelarDica();
  }
  else if (cmd == "penalidade") {    // central envia a cada erro
    penalizar(PENALIDADE_ERRO, "ERRO NO DESARMADOR", "-20 segundos!");
  }
  else if (cmd == "fim_desarmada") {
    jogoAtivo = false;
    digitalWrite(ledVerm, LOW);
    limpaTela();
    escreveLinha(0, " BOMBA DESARMADA! ");
  }
  else if (cmd == "fim_explodiu") {
    jogoAtivo = false;
    digitalWrite(ledVerm, HIGH);
    if (!explodida) {                // so redesenha se a explosao nao foi da propria bomba
      limpaTela();
      escreveLinha(0, "   FIM DE JOGO   ");
      escreveLinha(1, "  A BOMBA EXPLODIU ");
    }
  }
}


