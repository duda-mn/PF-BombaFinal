// #include <Arduino.h>
// #include <DHT.h>
// #include <ArduinoJson.h>
// #include <WiFi.h>
// #include "internet.h"
// #include <PubSubClient.h>

// #define pinDHT 23
// #define tipoDHT DHT22

// const int ldr = 34;

// DHT medidor(pinDHT, tipoDHT);

// // const char *mqtt_server = "broker.hivemq.com";
// const char *mqtt_server = "broker.emqx.io";
// const int mqtt_port =1883;
// const char *mqtt_client_id = "senai134_esp_duda";
// const char *mqtt_topic_sub = "burro123/pub";
// const char *mqtt_topic_pub = "shrek123/pub";

// void conectaMqtt();
// void retornoMqtt(char *topic,byte *payload, unsigned int length);

// WiFiClient espClient;
// PubSubClient client (espClient);

// float tempC;
// float tempF;
// float umi;
// int lumi;

// unsigned long tempoAnterior = 0;
// unsigned long intervalo = 3000;

// void setup() {
//   Serial.begin(115200);

//   medidor.begin();

//   //conexao wifi ----------------------
//   conexaoWifi();

//   // mqtt
//   client.setServer(mqtt_server, mqtt_port);
//   client.setCallback(retornoMqtt);

// }

// void loop() {

//   reconexaoWifi();

//   client.loop();

//   if (!client.connected())
//   {
//     conectaMqtt();
//   }

//   unsigned long tempoAtual = millis();

//   if (tempoAtual - tempoAnterior >=intervalo)
//   {
//     tempC = medidor.readTemperature();
//     tempF = medidor.readTemperature(true);
//     umi = medidor.readHumidity();
//     lumi = analogRead(ldr);

//       //montar json
//       JsonDocument doc;
//       doc["disp"]="Esp-duda";
//       doc["tempC"]=tempC;
//       doc["tempF"]= tempF;
//       doc["umi"]= umi;
//       doc["lumi"]= lumi;

//       String stringJson;
//       serializeJson(doc,stringJson);

//       client.publish(mqtt_topic_pub, stringJson.c_str());

//       Serial.print("Enviado: ");
//       Serial.println(stringJson);
//       // String textoDigitado = Serial.readStringUntil('\n');
//       // textoDigitado.trim();
//       // if (textoDigitado.length()==0)
//       // {
//       //   Serial.println("msg vazia");
//       //   return;
//       // }

//     tempoAnterior=tempoAtual;
//   }

// }

// void conectaMqtt(){
//     while (!client.connected())
//     {
//         Serial.println ("conectando como a mqtt");
//         if (client.connect("senai134_esp_duda"))
//         {
//             Serial.println ("conectado");
//             client.subscribe (mqtt_topic_sub);
//         }

//         else{
//             Serial.println ("falha ao conectar ");
//             Serial.println(client.state());
//             Serial.println ("tentando novanenre, em 5 segundos");
//             delay(5000);
//         }
//     }

// }

// void retornoMqtt(char *topic, byte *payload, unsigned int length){
//   Serial.print("mensagem recebida em ");
//   Serial.print(topic);
//   Serial.print(": ");

//   String msgRecebida = " ";
//   for (int i = 0; i < length; i++)
//   {
//       msgRecebida+= (char)payload[i];
//   }

//   Serial.println (msgRecebida);

//   JsonDocument doc;
//   DeserializationError erro = deserializeJson(doc,msgRecebida);

//   if (erro)
//   {
//     Serial.print ("Erro ao conectar no json");
//     Serial.println (erro.c_str());
//     return;
//   }

// }

#include <Arduino.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include "internet.h"
#include <PubSubClient.h>

#define pinDHT 23
#define tipoDHT DHT22
#define led 2

unsigned long tempoAntPisca = 0;
unsigned long intervalo = 3000;
unsigned long tempoPressionou = 0;

bool estadoLed = false;
bool piscando = false;
bool pressionado = false;
bool estadoRemoto = false;

const int ldr = 34;

DHT medidor(pinDHT, tipoDHT);

// const char *mqtt_server = "broker.hivemq.com";
const char *mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char *mqtt_client_id = "senai134_esp_duda";
const char *mqtt_topic_sub = "burro123/pub";
const char *mqtt_topic_pub = "shrek123/pub";

void conectaMqtt();
void retornoMqtt(char *topic, byte *payload, unsigned int length);

WiFiClient espClient;
PubSubClient client(espClient);

float tempC;
float tempF;
float umi;
int lumi;

String msgRecebida = "";

void setup()
{
  Serial.begin(115200);

  medidor.begin();

  // conexao wifi ----------------------
  conexaoWifi();

  // mqtt
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(retornoMqtt);

  pinMode(led, OUTPUT);
}

void loop()
{
  reconexaoWifi();

  client.loop();

  if (!client.connected())
  {
    conectaMqtt();
  }

  unsigned long agora = millis();

  if (msgRecebida.length() > 0)
  {

    Serial.println("Mensagem");
  }

  if (piscando)
  {
    if (agora - tempoAntPisca >= intervalo)
    {
      estadoLed = !estadoLed;
      tempoAntPisca = agora;
    }
  }

  digitalWrite(led, estadoLed);
}

void conectaMqtt()
{
  while (!client.connected())
  {
    Serial.println("conectando como a mqtt");
    if (client.connect("senai134_esp_duda"))
    {
      Serial.println("conectado");
      client.subscribe(mqtt_topic_sub);
    }

    else
    {
      Serial.println("falha ao conectar ");
      Serial.println(client.state());
      Serial.println("tentando novanenre, em 5 segundos");
      delay(5000);
    }
  }
}

void retornoMqtt(char *topic, byte *payload, unsigned int length)
{
  Serial.print("mensagem recebida em ");
  Serial.print(topic);
  Serial.print(": ");

  String msgRecebida = " ";
  for (int i = 0; i < length; i++)
  {
    msgRecebida += (char)payload[i];
  }

  JsonDocument doc;
  DeserializationError erro = deserializeJson(doc, msgRecebida);

  if (erro)
  {
    Serial.print("Erro ao conectar no json");
    Serial.println(erro.c_str());
    return;
  }
  msgRecebida = doc["led"].as<String>();

  Serial.println(msgRecebida);


  if (msgRecebida == "ligar")
  {
    piscando = false;
    estadoLed = true;
  }

  else if (msgRecebida == "desligar")
  {
    piscando = false;
    estadoLed = false;
  }

  else if (msgRecebida == "piscar")
  {
    piscando = true;
    Serial.println("piscando");
  }
  else
  {
    Serial.println("Mensagem invalida");
  }

  // String mensagemTexto = String(msgRecebida); // Converte para String para poder pesquisar palavras
  // mensagemTexto.toLowerCase();        // Deixa tudo minúsculo
  // if (mensagemTexto.indexOf("desligar") != -1)
  // {
  //   digitalWrite(led, LOW);
  // }
  // else if (mensagemTexto.indexOf("ligar") != -1)
  // {
  //   digitalWrite(led, HIGH);
  // }
}