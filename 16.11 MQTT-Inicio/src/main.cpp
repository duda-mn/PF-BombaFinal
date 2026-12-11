// #include <Arduino.h>
// #include <WiFi.h>
// #include <ArduinoJson.h>
// #include <PubSubClient.h>
// #include "internet.h" 

// // const char *mqtt_server = "broker.hivemq.com";
// const char *mqtt_server = "broker.emqx.io";
// const int mqtt_port =1883;
// const char *mqtt_client_id = "senai134_esp_duda";
// const char *mqtt_topic_sub = "senai134/devgoogle/sub";
// const char *mqtt_topic_pub = "senai134/devgoogle/pub";


// void conectaMqtt();
// void retornoMqtt(char *topic,byte *payload, unsigned int length);

// WiFiClient espClient;
// PubSubClient client (espClient);



// void setup() {
    
//   Serial.begin(115200);
//   Serial.setTimeout(5000);
//   //conexao wifi ----------------------
//   conexaoWifi();

//   client.setServer(mqtt_server, mqtt_port);
//   client.setCallback(retornoMqtt);
// }

// void loop() {
//     reconexaoWifi();

//     client.loop();
//     if (!client.connected())
//     {
//         conectaMqtt();
//     }


//     //-=-=-=-=-=-=-= le da serial
//     if (Serial.available()>0)
//     {
//         String textoDigitado = Serial.readStringUntil('\n');
//         textoDigitado.trim();
//         if (textoDigitado.length()==0)
//         {
//             Serial.println("msg vazia");
//             return;
//         }
        

//         //montar json
//         JsonDocument doc;
//         doc["disp"]="Esp-duda";
//         doc["msg"]=textoDigitado;

//         String stringJson;
//         serializeJson(doc,stringJson);

//         client.publish(mqtt_topic_pub, stringJson.c_str());

//         Serial.print("Enviado: ");
//         Serial.println(stringJson);
        
    
//     }
    
    
// }

// void conectaMqtt(){
//     while (!client.connected())
//     {
//         Serial.println ("conectando como a mqtt");
//         if (client.connect("senai134_esp_duda"))
//         {
//             Serial.println ("conectado");
//             client.subscribe ("senai134/devgoogle/sub");
//             /* code */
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
//     Serial.print("mensagem recebida em ");
//     Serial.print(topic);
//     Serial.print(": ");

//     String msgRecebida = " ";
//     for (int i = 0; i < length; i++)
//     { 
//         msgRecebida+= (char)payload[i];
//     }
    
//     Serial.println (msgRecebida);
    
//     JsonDocument doc;
//     DeserializationError erro = deserializeJson(doc,msgRecebida);
  
//         if (erro)
//         {
//             Serial.print ("Erro ao conectar no json");
//             Serial.println (erro.c_str());
//             return;
//         }

//         // acessar os campos do json
//         const char* dispositivo = doc["disp"];
//         const char* msg = doc["msg"];
        
//         Serial.println ("Dados decodificados ");
//         Serial.print ("esp: ");
//         Serial.println (dispositivo);
//         Serial.print ("Mensagem ");
//         Serial.println (msg);
//         Serial.println ("--------------------------------");




//     }

#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include "internet.h" 
#include <ezTime.h>

#define Led 2
bool estadoL;

// const char *mqtt_server = "broker.hivemq.com";
const char *mqtt_server = "broker.emqx.io";
const int mqtt_port =1883;
const char *mqtt_client_id = "senai134_esp_duda";
const char *mqtt_topic_sub = "burro123/pub";
const char *mqtt_topic_pub = "shrek123/pub";


void conectaMqtt();
void retornoMqtt(char *topic,byte *payload, unsigned int length);

WiFiClient espClient;
PubSubClient client (espClient);

Timezone sp;
String data;
String hora;
String dia, mes, ano, diaSemana;

void setup() {
    
  Serial.begin(115200);
  Serial.setTimeout(5000);
  //conexao wifi ----------------------
  conexaoWifi();

  pinMode(Led, OUTPUT);
  
  // mqtt
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(retornoMqtt);
  
  //ez time --------------------------
  waitForSync(); 

  sp.setLocation("America/Sao_Paulo");

  dia = sp.dateTime("d");
  
  ano = sp.dateTime("Y");

  int diasFalt = 365 - sp.dayOfYear();

  //ARRAY - dia da semana 
  const String diasDaSemana [] = {"domingo", "segunda", "terça", "quarta","quinta", "sexta","sabado"};
  diaSemana = diasDaSemana[sp.weekday()-1];
    
  //ARRAY - mes
  const String mesDoAno [] = {"janeiro", "fevereiro", "marco", "abril","maio", "junho","julho","agosto","setembro","outubro","novembro","dezembro"};
  mes = mesDoAno [sp.month() - 1];
}

void loop() {
    events();
    reconexaoWifi();

    client.loop();
    time_t timestampLocal = sp.now();
    String dataFormatada = sp.dateTime(timestampLocal, "d/m/Y H:i:s");

    if (!client.connected())
    {
        conectaMqtt();
    }


    //-=-=-=-=-=-=-= le da serial
    if (Serial.available()>0)
    {
        String textoDigitado = Serial.readStringUntil('\n');
        textoDigitado.trim();
        if (textoDigitado.length()==0)
        {
            Serial.println("msg vazia");
            return;
        }

        //montar json
        JsonDocument doc;
        doc["disp"]="Esp-duda";
        doc["msg"]=textoDigitado;
        doc["timestamp"]= dataFormatada;

        String stringJson;
        serializeJson(doc,stringJson);

        client.publish(mqtt_topic_pub, stringJson.c_str());

        Serial.print("Enviado: ");
        Serial.println(stringJson);
        
       
        
    
    }
    
    
}

void conectaMqtt(){
    while (!client.connected())
    {
        Serial.println ("conectando como a mqtt");
        if (client.connect("senai134_esp_duda"))
        {
            Serial.println ("conectado");
            client.subscribe (mqtt_topic_sub);
        }
        
        else{
            Serial.println ("falha ao conectar ");
            Serial.println(client.state());
            Serial.println ("tentando novanenre, em 5 segundos");
            delay(5000);
        }
    }

    
}

void retornoMqtt(char *topic, byte *payload, unsigned int length){
    Serial.print("mensagem recebida em ");
    Serial.print(topic);
    Serial.print(": ");
    
    String msgRecebida = " ";
    for (int i = 0; i < length; i++)
    { 
        msgRecebida+= (char)payload[i];
    }
    
    
    
    
    Serial.println (msgRecebida);
    
    JsonDocument doc;
    DeserializationError erro = deserializeJson(doc,msgRecebida);
    
    if (erro)
    {
        Serial.print ("Erro ao conectar no json");
        Serial.println (erro.c_str());
        return;
    }
    
    // acessar os campos do json
    const char* dispositivo = doc["disp"];
    const char* msg = doc["msg"];
    const char* timestamp = doc["timestamp"];
    
    Serial.println ("Dados decodificados ");
    Serial.print ("esp: ");
    Serial.println (dispositivo);
    Serial.print ("Mensagem ");
    Serial.println (msg);
    Serial.print ("Data e hora: ");
    Serial.print (timestamp);
    Serial.println ("--------------------------------");
    
    // String msgLed = String(msg); 
    
    // if (msgLed.indexof() == "l")
    // {
    //     digitalWrite(Led, HIGH);
    // }
    // else if (msgLed.indexof() == "d")
    // {
    //     digitalWrite(Led, LOW);
    // }
    
    String mensagemTexto = String(msg); // Converte para String para poder pesquisar palavras
  mensagemTexto.toLowerCase();        // Deixa tudo minúsculo 
  if (mensagemTexto.indexOf("desligar") != -1)
  {
    digitalWrite(Led, LOW);
  }
  else if (mensagemTexto.indexOf("ligar") != -1)
  {
    digitalWrite(Led, HIGH);
  }
  


}
