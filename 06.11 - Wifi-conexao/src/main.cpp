//content ==========================================================================================
// #include <Arduino.h>
// #include <WiFi.h>
// #include <ezTime.h>

// //Protótipo das funções
// void conexaoWifi(); 
// void reconexaoWifi(); 

// const char *SSID = "SENAI EDUCACIONAL";
// const char *SENHA = "info@134";

// const unsigned long tempoConexao = 10000;
// const unsigned long tempoReconexao = 5000;

// Timezone sp;

// void setup() {
//   Serial.begin(115200);

  // //conexao wifi ----------------------
  // conexaoWifi();
  // waitForSync(); 

//   sp.setLocation("America/Sao_Paulo");
//   Serial.println(sp.dateTime());
//   Serial.println(sp.dateTime("d/m/Y H:i:s")); //atenção às minusculas e maiusculas
  
  
//   //caracteres 
//   // Y - ano 4 digitos (2026)
//   // d - dia (01-31)
//   // H - hora (00-23)
//   // i - minuto (00-59)
//   // s - segundo (00-59)
//   // l - dia da semana por extenso (thursday)
//   // D - dia da semana abreviado (thu)
//   // F - nome completo do mês (november)
//   // M - mes abreviado (nov)
//   // a/A - am/pm
//   // T - sigla do fuso (BRT)
//   // z - dia do ano (0-365)
  
//   Serial.println(sp.minute());
//   Serial.println(sp.second());
//   Serial.println(sp.hour());
//   Serial.println(sp.hourFormat12());
//   Serial.println(sp.day());
//   Serial.println(sp.dayOfYear());
//   Serial.println(sp.month());
//   Serial.println(sp.year());
//   Serial.println(sp.isAM());
//   Serial.println(sp.isPM());

// }

// void loop() {
//   reconexaoWifi();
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

//Atividade 1 ==========================================================================================
#include <Arduino.h>
#include <WiFi.h>
#include <ezTime.h>

//Protótipo das funções
void conexaoWifi(); 
void reconexaoWifi(); 

const char *SSID = "SENAI EDUCACIONAL";
const char *SENHA = "info@134";

const unsigned long tempoConexao = 10000;
const unsigned long tempoReconexao = 5000;

Timezone sp;
String data;
String dias;

// String diaSemana;
// String mes;

String dia, mes, ano, diaSemana;


void setup() {
  Serial.begin(115200);

  //conexao wifi ----------------------
  conexaoWifi();
  waitForSync(); 

  sp.setLocation("America/Sao_Paulo");
  Serial.println(sp.dateTime());

  // Serial.println(sp.dateTime("d/m/Y H:i:s")); //atenção às minusculas e maiusculas
  // Serial.println(sp.dateTime("\\Ho\\j\\e \\e l")); 
  
  // DUDA ----------------
  // const int diasFalt = 365 - sp.dayOfYear();
  
  // if (sp.dateTime("l") == "Friday"){
  //   diaSemana = "sexta-feira";
  // }
  
  // if (sp.dateTime("F")== "November"){
  //   mes = "novembro";
  // }
  
  
  // Serial.printf("Hoje e ");
  // Serial.print(sp.dateTime("d \\d\\e "));
  // Serial.print(mes);
  // Serial.print(sp.dateTime(" \\d\\e Y\\, "));
  // Serial.print(diaSemana);
  // Serial.print(" e faltam ");
  // Serial.print(diasFalt);
  // Serial.print(" para o fim do ano");
  
  // ODIRLEI ----------------
  
  dia = sp.dateTime("d");
  
  // if (sp.dateTime("m")=="11"){
  //   mes = "novembro";
  // }
  
  ano = sp.dateTime("Y");
  
  // if (sp.weekday()== 6){
  //   diaSemana = "sexta-feira";
  // }

  int diasFalt = 365 - sp.dayOfYear();
  

  //ARRAY - dia da semana 
  const String diasDaSemana [] = {"domingo", "segunda", "terça", "quarta","quinta", "sexta","sabado"};
  diaSemana = diasDaSemana[sp.weekday()-1];
    
  //ARRAY - mes
  const String mesDoAno [] = {"janeiro", "fevereiro", "marco", "abril","maio", "junho","julho","agosto","setembro","outubro","novembro","dezembro"};
  mes = mesDoAno [sp.month() - 1];

  
  Serial.printf("Hoje e %s de %s de %s, %s e faltam %i para o fim do ano",
  dia, mes, ano, diaSemana, diasFalt);
  
}

void loop() {
  reconexaoWifi();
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