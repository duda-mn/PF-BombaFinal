// #include <Arduino.h>
// #include <WiFi.h> 
// #include <HTTPClient.h>


// void conexaoWifi(); 
// void reconexaoWifi();

// const char *SSID = "SENAI EDUCACIONAL";
// const char *SENHA = "info@134";

// const unsigned long tempoConexao = 10000;
// const unsigned long tempoReconexao = 5000;


// const String enderecoApi = "https://wttr.in/Sao+Caetano+do+sul?lang=pt&format=";

// float temperatura, sensacaoTer;
// int umidade, pressao;
// String condicao, nascerSol;

// String consultaApi(String codigo);



// void setup() {
//   Serial.begin(115200);
//   //conexao wifi ----------------------
//   conexaoWifi();
  
// }

// void loop() {
//   reconexaoWifi();

//   temperatura = consultaApi("%t").toFloat();
//   sensacaoTer = consultaApi("%f").toFloat();
//   umidade = consultaApi("%h").toInt();
//   pressao = consultaApi("%P").toInt();
//   condicao = consultaApi("%C");
//   nascerSol = consultaApi("%S");

//   Serial.println("Temp: " + String(temperatura));
//   Serial.printf("Sensacao: " + String(sensacaoTer));
//   Serial.printf("Umidade: " + String(umidade));
//   Serial.printf("Pressao: " + String( pressao));
//   Serial.println("Condicao: "+ condicao);
//   Serial.println("Nascer do Sol: "+nascerSol);
//   Serial.println("---------------------------------");

//   delay(10000);
// }

// void conexaoWifi() {
  
//   Serial.printf("conectando ao wifi: %s", SSID);
  
//   WiFi.begin(SSID, SENHA);
  
//   unsigned long tempoWifi= millis();
  
//   //cod p esperar a conexao --------------------
  
//   while (WiFi.status()!=WL_CONNECTED &&  millis()- tempoWifi<tempoConexao) //enquanto wifi estiver desconectado
//   {
//     Serial.print(".");
//     delay(500);//ficar parado esperando conectar    
//   }
  
//   if (WiFi.status()==WL_CONNECTED)
//   {
//     Serial.println("Wifi conwctado com sucesso");
//     Serial.print("Endereco de IP: ");
//     Serial.println(WiFi.localIP());
//   }
  
//   else{
//     Serial.println("Falha ao conectar");
//   }
  
// }


// void reconexaoWifi(){
//   unsigned long tempoAtual = millis();
//   unsigned long tempoUltimaConexao = 0;
  
//   if (tempoAtual-tempoUltimaConexao>tempoReconexao)
//   {
//     if (WiFi.status() != WL_CONNECTED)
//     {
//       Serial.println("Conexao Wifi perdida");
//       conexaoWifi();
//     }
    
//   }
  
  
// }
// String consultaApi(String codigo){
//   HTTPClient http; 

//   http.begin(enderecoApi+ codigo);
//   int codigohttp = http.GET();
//   String resposta = " ";

//   if (codigohttp= 200)
//   {
//     resposta= http.getString();
//   }
//   else
//   {
//     Serial.println("Deu erro. Codigo "+String(codigohttp));
//   }
  
//   http.end();
//   return resposta;
  

// }

// EXERCICIO 1 ===================================================================================
// etapa 1 - conectar wifi
// et. 2 - consumir api
// et. 3 - consumir biblioteca de data (eztime)
// et. 4 - salvar os dados no jason
// et. 5 - lcd
// obs - não usar delay


#include <Arduino.h>
#include <WiFi.h> 
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <ezTime.h>
#include <LiquidCrystal_I2C.h>


unsigned long intervalo = 10000;

//conectar no wifi-----------------------
void conexaoWifi(); 
void reconexaoWifi();

const char *SSID = "SENAI EDUCACIONAL";
const char *SENHA = "info@134";

const unsigned long tempoConexao = 10000;
const unsigned long tempoReconexao = 5000;


//consumir API -----------------------
const String enderecoApi = "https://wttr.in/Sao+Caetano+do+sul?lang=pt&format=";

float temperatura;
float sensacaoTer;
int umidade;
int pressao;
String condicao;
String nascerSol;

float temperaturaAnt;
float sensacaoTerAnt;
int umidadeAnt;
int pressaoAnt;
String condicaoAnt;
String nascerSolAnt;

String consultaApi(String codigo);


//consumir biblio de data (eztime) --------------------
Timezone sp;
String dia, mes, ano, diaSemana;

String data;
String hora;

String dataAnt;
String horaAnt;

//consumir biblio de data (eztime) --------------------
JsonDocument doc;

//consumir biblio de data (eztime) --------------------
LiquidCrystal_I2C lcd (0x27, 20, 4);

void setup() {
  Serial.begin(115200);
  //conexao wifi ----------------------
  conexaoWifi();
  waitForSync(); 
  sp.setLocation("America/Sao_Paulo");
  Serial.println(sp.dateTime());


  //Config  data --------------------------------------------------
  dia = sp.dateTime("d");
  ano = sp.dateTime("Y");

  //ARRAY - dia da semana 
  const String diasDaSemana [] = {"domingo", "segunda", "terça", "quarta","quinta", "sexta","sabado"};
  diaSemana = diasDaSemana[sp.weekday()-1];
    
  //ARRAY - mes
  const String mesDoAno [] = {"janeiro", "fevereiro", "marco", "abril","maio", "junho","julho","agosto","setembro","outubro","novembro","dezembro"};
  mes = mesDoAno [sp.month() - 1];

  Serial.printf("%s de %s de %s, %s",
  dia, mes, ano, diaSemana);


  //config json -------------------------------------------
  String mensagem;

  // DeserializationError erro = deserializeJson(doc, mensagem);

  // if (erro){
  //     Serial.println("Erro ao interpretar json");
  // }

  String name = doc["nome"];
  float idade = doc["idade"];
  bool habilitado = doc["habilitado"];

  Serial.println(mensagem);


  //Config lcd ---------------------------------------------------------
  lcd.init();
  lcd.backlight();

  //linha 1
  lcd.setCursor(0,0);
  lcd.print("T: ");
  lcd.setCursor(8,0);
  lcd.print(" ST: ");
  
  //linha 2
  lcd.setCursor(0,1);
  lcd.print("U: ");
  lcd.setCursor(6,1);
  lcd.print(" P: ");
  
  //linha 3
  lcd.setCursor(0,2);
  lcd.print("C: ");
  lcd.setCursor(9,2);
  lcd.print(" Sol: ");
  
  //linha 4
  lcd.setCursor(0,3);
  lcd.print("D: ");
  lcd.setCursor(12,3);
  lcd.print(" H: ");

  
}

void loop() {

  unsigned long tempoAtual = millis();
  unsigned long tempoAnterior = 0;

  if (tempoAtual-tempoAnterior >= intervalo)
  {
    reconexaoWifi();

    //guardar wttr no doc
    doc["temperatura"]= consultaApi("%t").toFloat();
    doc["sensacaoTer"]= consultaApi("%f").toFloat();
    doc["umidade"]= consultaApi("%h").toInt();
    doc["pressao"]= consultaApi("%P").toInt();
    doc["condicao"]= consultaApi("%C");
    doc["nascerSol"]= consultaApi("%S");
    
    //guardar data no doc
    doc["data"]= sp.dateTime("d/m/y");
    doc["hora"]= sp.dateTime("H:i");

    serializeJsonPretty(doc,Serial);
    Serial.println(" ");

    float temperatura = doc["temperatura"];
    float sensacaoTer = doc["sensacaoTer"];
    int umidade = doc["umidade"];
    int pressao = doc["pressao"];
    String condicao = doc["condicao"]; 
    String nascerSol = doc["nascerSol"];
    String data = doc["data"];
    String hora = doc["hora"];

    
    //mostra no lcd----------------------------
    
    // lcd.setCursor(0,0);
    // lcd.print("T: "+ String(temperatura, 1) + " ST: " + String(sensacaoTer, 1));
    // lcd.setCursor(0,1);
    // lcd.print("U: "+ String(umidade) + " P: " + pressao);
    // lcd.setCursor(0,2);
    // lcd.print("Ch: "+ condicao.substring(6,11) + " Sol: " + nascerSol.substring(0, 5));
    // lcd.setCursor(0,3);
    // lcd.print("D: "+ data + " H: "+ hora.substring(0,5));
    


    // Serial.println("Temp: " + String(temperatura));
    // Serial.println("Sensacao: " + String(sensacaoTer));
    // Serial.println("Umidade: " + String(umidade));
    // Serial.println("Pressao: " + String( pressao));
    // Serial.println("Condicao: "+ condicao);
    // Serial.println("Nascer do Sol: "+nascerSol);
    // Serial.println("Data: "+data);
    // Serial.println("---------------------------------");
    
    if (temperaturaAnt != temperatura||sensacaoTerAnt != sensacaoTer||umidadeAnt != umidade||pressaoAnt != pressao||condicaoAnt != condicao||temperaturaAnt != temperatura||nascerSolAnt != nascerSol||dataAnt != data||horaAnt != hora)
    {
      lcd.setCursor(0,0);
      lcd.print("T: "+ String(temperatura, 1) + " ST: " + String(sensacaoTer, 1));
      lcd.setCursor(0,1);
      lcd.print("U: "+ String(umidade) + " P: " + pressao);
      lcd.setCursor(0,2);
      lcd.print("C: "+ condicao.substring(5,10) + " Sol: " + nascerSol.substring(0, 5));
      lcd.setCursor(0,3);
      lcd.print("D: "+ data + " H: "+ hora.substring(0,5));
    
      temperaturaAnt=temperatura;
      sensacaoTerAnt=sensacaoTer;
      umidadeAnt=umidade;
      pressaoAnt=pressao;
      condicaoAnt=condicao;
      nascerSolAnt=nascerSol;
      dataAnt=data;
      horaAnt=hora;
    }

    tempoAnterior = tempoAtual;
  }


  //   //linha 1
  // lcd.setCursor(4,0);
  // lcd.print(String(temperatura, 1));
  // lcd.setCursor(13,0);
  // lcd.print(String(sensacaoTer, 1));
  
  // //linha 2
  // lcd.setCursor(4,1);
  // lcd.print(String(umidade));
  // lcd.setCursor(10,1);
  // lcd.print(pressao);
  
  // //linha 3
  // lcd.setCursor(4,2);
  // lcd.print(condicao.substring(5,11));
  // lcd.setCursor(15,2);
  // lcd.print(nascerSol.substring(0, 5));
  
  // //linha 4
  // lcd.setCursor(0,3);
  // lcd.print("D: ");
  // lcd.setCursor(12,3);
  // lcd.print(" H: ");
    
    
  
}

void conexaoWifi() {
  
  Serial.printf("conectando ao wifi: %s", SSID);
  
  WiFi.begin(SSID, SENHA);
  
  unsigned long tempoWifi= millis();
  
  //cod p esperar a conexao --------------------
  
  while (WiFi.status()!=WL_CONNECTED &&  millis()- tempoWifi<tempoConexao) //enquanto wifi estiver desconectado
  {
    Serial.print(".");
    delay(500);//ficar parado esperando conectar    
  }
  
  if (WiFi.status()==WL_CONNECTED)
  {
    Serial.println("Wifi conectado com sucesso");
    Serial.print("Endereco de IP: ");
    Serial.println(WiFi.localIP());
  }
  
  else{
    Serial.println("Falha ao conectar");
  }
  
}


void reconexaoWifi(){
  unsigned long tempoAtual = millis();
  unsigned long tempoUltimaConexao = 0;
  
  if (tempoAtual-tempoUltimaConexao>tempoReconexao)
  {
    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("Conexao Wifi perdida");
      conexaoWifi();
    }
    
  }
  
  
}
String consultaApi(String codigo){
  HTTPClient http; 

  http.begin(enderecoApi+ codigo);
  int codigohttp = http.GET();
  String resposta = " ";

  if (codigohttp= 200)
  {
    resposta = http.getString();
  }
  else
  {
    Serial.println("Deu erro. Codigo "+String(codigohttp));
  }
  
  http.end();
  return resposta;
  

}