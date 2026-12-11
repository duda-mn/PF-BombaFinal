// // CONTENT =============================================
// #include <Arduino.h>
// #include <ArduinoJson.h>

// String mensagem = "ESP32 - String e Json";
// String mensagemAlterada;

// void setup() {
//   Serial.begin(115200);
//   Serial.setTimeout(5000);

//   Serial.println("Digite a mensagem: ");
// }

// void loop() {
  // if (Serial.available()){
  //   mensagem= Serial.readStringUntil('\n');
  // }
  
  // // Serial.print("Mensagem recebida: ")
  // // Serial.println(mensagem);

  // mensagemAlterada="Mensagem recebida" + mensagem + "!"; //junta tudo 

  // Serial.println(mensagemAlterada);
  // Serial.println(mensagemAlterada.length());//tamanho da mensagem 
  
  // String parte = mensagemAlterada.substring(19,24); //pega parte da mensagem
  // Serial.println(parte); //mostra essa parte 

  // parte.toLowerCase();//para transformar o texto para caixa baixa
  // parte.toUpperCase();//para transformar o texto para caixa ALTA


  // String msg = "Temp: 25.5"
  
  // if (msg.startWith("Temp"))//pega a mensagem que "começa com..."
  // {
  //   Serial.println("Temperatura recebida");
  // }
  

  //Json - JAVASCRIPT OBJECT NOTATION
  // {
  //   "temperatura": 25.5,
  //   "umidade": 80,
  //   "chovendo": true,
  //   "céu": "nublado"

  // }

//   delay(300);
// }


// =====================================================
// #include <Arduino.h>
// #include <ArduinoJson.h>

// void setup() {
  
//   //Cria objeto json
//   JsonDocument doc;

//   //adiciona os dados ao objeto
//   doc["temp"] = 25.5;
//   doc["umi"] = 60;
//   doc["sensor"] = "DHT22";

//   //manda para serial
//   serializeJsonPretty(doc, Serial);

//   //acesso aos valores do json
//   float temperatura = doc["temp"];
//   float umidade = doc["umi"];
//   String sensor = doc["sensor"];

//   //exibe os dados
//   Serial.println(sensor);


// }

// void loop() {

// }


// LETS GOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
// #include <Arduino.h>
// #include <ArduinoJson.h>
// #include <DHT.h>
// #include <BluetoothSerial.h>

// BluetoothSerial BT;
// //  14:33:5C:51:F7:3A

// uint8_t endSlave[] = {0xf4,0x65,0x0b,0x55,0x4f,0x26};

// #define pinDHT 17
// #define tipoDHT DHT22


// DHT medidor(pinDHT, tipoDHT);
// float tempC;
// float umi;


// JsonDocument doc;

// void setup() {
  
//   //inicia e configura o BT

//   Serial.begin(115200);
//   Serial.setTimeout(5000);

//   if (BT.begin("BtMasterDu", true)){
//     Serial.println("Bluetooth iniciado com sucesso");
//   }else{
//     Serial.println("Erro ao iniciar Bluetooth");
//   }

//   if (BT.connect(endSlave))
//   {
//     Serial.println("Conectado com sucesso");
//   }else{
//     Serial.println("Erro ao conectar");
//   }


// }

// void loop() {


  //LE OS DADOS E ENVIA ------------------------

  //le os dado do dht 22

  //salvar os dados no doc
  // doc["temp"] = 25.5; //valor lido no dht - medidor.read....
  // doc["umi"]=80; 

  // String mensagem;
  // serializeJson(doc, mensagem);
  
  // BT.println(mensagem);
  
  
  //RECEBE OS DADOS E EXIBE ----------------------
  
  //recebeu os dados do BT
//   String mensagem;
//   DeserializationError erro = deserializeJson(doc, mensagem);

//   if (erro)
//   {
//     Serial.println("Erro ao interpretar json");
//   }
  
//   float temperatura = doc["temp"];
// }

// EX. 1 - ETAPA 2 - DHT E LCD NO BLUETOOTH =======================================

// #include <Arduino.h>
// #include <ArduinoJson.h>
// #include <DHT.h>
// #include <BluetoothSerial.h>

// BluetoothSerial BT;
// //  14:33:5C:51:F7:3A

// uint8_t endSlave[] = {0xf4,0x65,0x0b,0x55,0x4f,0x26};

// #define pinDHT 17
// #define tipoDHT DHT22


// DHT medidor(pinDHT, tipoDHT);
// float tempC;
// float umi;
// float tempAnt = 0;
// float umiAnt = 0;

// float tempChange;

// unsigned long tempoAnt = 0;

// JsonDocument doc;

// void setup() {
  
//   //inicia e configura o BT

//   Serial.begin(115200);
//   Serial.setTimeout(5000);

//   medidor.begin();


//   if (BT.begin("BtMasterDu", true)){
//     Serial.println("Bluetooth iniciado com sucesso");
//   }else{
//     Serial.println("Erro ao iniciar Bluetooth");
//   }

//   if (BT.connect(endSlave))
//   {
//     Serial.println("Conectado com sucesso");
//   }else{
//     Serial.println("Erro ao conectar");
//   }


// }

// void loop() {


//     unsigned long tempoAtual = millis();

//     tempC = medidor.readTemperature();
//     umi = medidor.readHumidity();


//     if (tempoAtual - tempoAnt > 2000 || tempC != tempAnt || umi!= umiAnt)
//     {

//       if (!isnan(tempC) && !isnan(umi) ){

//         doc["temp"] = tempC;
//  	      doc["umi"] = umi;

// 	      String mensagem;
//       	serializeJson(doc, mensagem);

// 	      BT.println(mensagem);

// 	      Serial.print("Enviado: ");
//         Serial.println(mensagem);
      
//       } 
//       tempoAnt = tempoAtual;
//       umiAnt = umi;
//       tempAnt = tempC;
//     }
// }


// EXERCICIO 2 - bluetooth + json: nome, idade e habilitado ====================================

#include <Arduino.h>
#include <ArduinoJson.h>
#include <BluetoothSerial.h>

BluetoothSerial BT;
//  14:33:5C:51:F7:3A

uint8_t endSlave[] = {0xf4,0x65,0x0b,0x55,0x4f,0x26};

unsigned long tempoAnt = 0;

JsonDocument doc;

String msgRecebida;

void setup() {
  
  //inicia e configura o BT

  Serial.begin(115200);
  Serial.setTimeout(5000);

  if (BT.begin("BtMasterDu", true)){
    Serial.println("Bluetooth iniciado com sucesso");
  }else{
    Serial.println("Erro ao iniciar Bluetooth");
  }

  if (BT.connect(endSlave))
  {
    Serial.println("Conectado com sucesso");
  }else{
    Serial.println("Erro ao conectar");
  }



  if (BT.available()) // verifica se tem info no bt e mostra na serial
  {

    String mensagem;
    DeserializationError erro = deserializeJson(doc, mensagem);

    if (erro){
      Serial.println("Erro ao interpretar json");
    }

    // String name = doc["nome"];
    // float idade = doc["idade"];
    // bool habilitado = doc["habilitado"];

    Serial.println(mensagem);
    
  }

  //   String msgRecebida = BT.readStringUntil('\n');
  //   msgRecebida.trim();
  //   Serial.printf("Mensagem recebida: %s", msgRecebida);
  //   Serial.println();
  // }
}

void loop() {

}