// #include <Arduino.h>
// #include <WiFi.h> 
// #include <HTTPClient.h>
// #include <ArduinoJson.h>

// //conectar no wifi-----------------------
// void conexaoWifi(); 
// void reconexaoWifi();

// const char *SSID = "SENAI EDUCACIONAL";
// const char *SENHA = "info@134";

// const unsigned long tempoConexao = 10000;
// const unsigned long tempoReconexao = 5000;

// //consumir API -----------------------
// const String enderecoApi = "https://brasilapi.com.br/api/cep/v2/";



// String consultaApiCep(String cep);

// void setup() {
//   Serial.begin(115200);
//   //conexao wifi ----------------------
//   conexaoWifi();

//   String cep = "09510200";
//   String respostaApiCep = consultaApiCep(cep);

//   if (respostaApiCep!="")
//   {
//     JsonDocument doc;
//     DeserializationError erro = deserializeJson(doc,respostaApiCep);
    
//     if (!erro)//verifica o erro, se é falso
//     {
//       String rua = doc["street"];
//       String bairro = doc["neighborhood"];
//       String cidade = doc["city"];
//       String estado = doc["state"];

//       Serial.println();
//       Serial.println("DADOS DO ENDERECO");
//       Serial.println("-----------------");
//       Serial.println("CEP: "+cep);
//       Serial.println("Rua: "+rua);
//       Serial.println("Bairro: "+bairro);
//       Serial.println("Cidade: "+cidade);
//       Serial.println("Estado: "+estado);
//     }
    
//   }
  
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
//     Serial.println("Wifi conectado com sucesso");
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
// String consultaApiCep(String cep){
//   HTTPClient http; 

//   http.begin(enderecoApi+ cep);
//   int codigohttp = http.GET();
//   String resposta;

//   delay(3000);

//   if (codigohttp= 200)
//   {
//     resposta = http.getString();
//   }
//   else
//   {
//     Serial.println("Deu erro. Codigo "+String(codigohttp));
//   }
  
//   http.end();
//   return resposta;
  

// }


// EXERCICIO
// etapa 1 - pedir p o usuario digitar cep na serial
//etapa 2 - realizar a consulta apenas se o for digitado um cep
// etapa 3 - validar se o cep é valido antes de fazer a consulta :
//    verificar se tem 8 caracteres
// etapa 4 - verificar se o erro for 404 e exibir cep nao encontrado


#include <Arduino.h>
#include <WiFi.h> 
#include <HTTPClient.h>
#include <ArduinoJson.h>

//conectar no wifi-----------------------
void conexaoWifi(); 
void reconexaoWifi();

const char *SSID = "SENAI EDUCACIONAL";
const char *SENHA = "info@134";

const unsigned long tempoConexao = 10000;
const unsigned long tempoReconexao = 5000;

//consumir API -----------------------
const String enderecoApi = "https://brasilapi.com.br/api/cep/v2/";


String consultaApiCep(String cep);

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(5000);
  //conexao wifi ----------------------
  conexaoWifi();

}

void loop() {
  reconexaoWifi();

  String respostaApiCep = "";
  String cep = "";

  if (Serial.available()>0)
  {
    
    Serial.println("Digite o CEP");
    String cep = Serial.readStringUntil('\n');
    cep.trim();
    
    if (cep.length()==8){
      respostaApiCep= consultaApiCep(cep);
    }
    else{
      Serial.println("CEP invalido");
    }
    
  }

  if (respostaApiCep!="")
  {
    JsonDocument doc;
    DeserializationError erro = deserializeJson(doc,respostaApiCep);
  
    if (!erro)//verifica o erro, se é falso
    {
      Serial.println("CEP valido");
  
      String rua = doc["street"];
      String bairro = doc["neighborhood"];
      String cidade = doc["city"];
      String estado = doc["state"];
  
      Serial.println("");
      Serial.println("DADOS DO ENDERECO");
      Serial.println("-----------------");
      Serial.println("CEP: "+cep);
      Serial.println("Rua: "+rua);
      Serial.println("Bairro: "+bairro);
      Serial.println("Cidade: "+cidade);
      Serial.println("Estado: "+estado);

  }
}
  
  
//   if (WiFi.status() == WL_CONNECTED)
//   {
//     Serial.println("Digite o CEP: ");
//     String cep= Serial.readStringUntil('\n');
//     if (cep.length()==8)
//     {
  
//       Serial.println("CEP valido");
//       String respostaApiCep = consultaApiCep(cep);
  
//       if (respostaApiCep!="")
//       {
        // JsonDocument doc;
        // DeserializationError erro = deserializeJson(doc,respostaApiCep);
  
        // if (!erro)//verifica o erro, se é falso
        // {
//           {
//             Serial.println("CEP valido");
  
//             String rua = doc["street"];
//             String bairro = doc["neighborhood"];
//             String cidade = doc["city"];
//             String estado = doc["state"];
  
//             Serial.println();
//             Serial.println("DADOS DO ENDERECO");
//             Serial.println("-----------------");
//             Serial.println("CEP: "+cep);
//             Serial.println("Rua: "+rua);
//             Serial.println("Bairro: "+bairro);
//             Serial.println("Cidade: "+cidade);
//             Serial.println("Estado: "+estado);
//           }
//           // else{
//           //   Serial.println("Cep invalido. Deve conter 8 numeros");
//           // }      
//         }
//       }
//     }
  
    
//     else{
//       Serial.println("CEP invalido. Tente novamente");
//     }
//   }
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
String consultaApiCep(String cep){
  HTTPClient http; 

  http.begin(enderecoApi+ cep);
  int codigohttp = http.GET();
  String resposta;

  delay(3000);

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