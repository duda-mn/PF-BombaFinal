// ETAPA 1 -LER DHT MANDAR PARA ESP 2 - ESP 2 RECEBE E MOSTRA NA SERIAL
// #include <Arduino.h>
// #include <DHT.h>
// #include <BluetoothSerial.h>

// BluetoothSerial BT;
// //  14:33:5C:51:F7:3A

// uint8_t endSlave[] = {0xf4, 0x65, 0x0b, 0x55, 0x4f, 0x26};

// #define pinDHT 17
// #define tipoDHT DHT22

// DHT medidor(pinDHT, tipoDHT);
// float tempC;
// float tempF;
// float umi;

// void setup()
// {
//     Serial.begin(115200);
//     Serial.setTimeout(5000);

//     // LIGA DHT
//     medidor.begin();
//     Serial.println("Teste de DHT22");

//     // BLUETOOTH
//     if (BT.begin("BtMasterDu", true))
//     {
//         Serial.println("Bluetooth iniciado com sucesso");

//     }
//     else
//     {
//         Serial.println("Erro ao iniciar Bluetooth");
//     }
    
    
//     if (BT.connect(endSlave))
//     {
//         Serial.println("Conectado com sucesso");
        
//     }
//     else
//     {
//         Serial.println("Erro ao conectar");
//     }
    
//     tempC = medidor.readTemperature();
//     tempF = medidor.readTemperature(true);
//     umi = medidor.readHumidity();
    
//    if (medidor.readTemperature())
//     {
//         BT.print("Temperatura ");
//         // BT.println("Temperatura C ");
//         BT.println(tempC);
//         Serial.println("TempC enviada");
//     }
    
//     if (medidor.readHumidity())
//     {
//         BT.print("Umidade ");
//         // BT.println("Temperatura C ");
//         BT.println(umi);
//         Serial.println("Umidade enviada");
//     }
    
//     // BT.write(tempC);
//     // Serial.print("Temperatura:");
//     // Serial.println(tempC);
    
//     // String msgEnviar = BT.readStringUntil('\n');
//     // msgEnviar.trim();
//     // BT.println(umi);
// }

// void loop()
// {
    
//     if (BT.available()) // envia para o bt
//     {
        
        
//     }
// }

// ETAPA 2 - LER DHT E ENVIA A CADA 2s OU QUANDO HOUVER ALTERAÇÃO - ESP2 RECEBE DADOS E EXIBE LCD


#include <Arduino.h>
#include <DHT.h>
#include <BluetoothSerial.h>

BluetoothSerial BT; 
//  14:33:5C:51:F7:3A

uint8_t endSlave[] = {0xf4, 0x65, 0x0b, 0x55, 0x4f, 0x26};

#define pinDHT 17
#define tipoDHT DHT22

DHT medidor(pinDHT, tipoDHT);
float tempC;
float tempF;
float umi;

float tempAnt = 0;
// float estadoF = 0;
float umiAnt = 0;

void setup()
{
    Serial.begin(115200);
    Serial.setTimeout(5000);

    // LIGA DHT
    medidor.begin();
    Serial.println("Teste de DHT22");

    // BLUETOOTH
    if (BT.begin("BtMasterDu", true))
    {
        Serial.println("Bluetooth iniciado com sucesso");

    }
    else
    {
        Serial.println("Erro ao iniciar Bluetooth");
    }
    
    
    if (BT.connect(endSlave))
    {
        Serial.println("Conectado com sucesso");
        
    }
    else
    {
        Serial.println("Erro ao conectar");
    }
    
}

void loop()
{
    tempC = medidor.readTemperature();
    tempF = medidor.readTemperature(true);
    umi = medidor.readHumidity();
    
    if (tempC != tempAnt)
    {
        // BT.print("Temperatura ");
        // BT.println("Temperatura C ");
        BT.print(tempC);
        Serial.println("TempC enviada");
    
        BT.print(",");
    
        tempAnt = tempC;
    }
    
    if (umi != umiAnt);
    {
        // BT.print("Umidade ");
        // BT.println("Temperatura C ");
        BT.println(umi);
        Serial.println("Umidade enviada");

        umiAnt = umi;
    }
    
    // BT.write(tempC);
    // Serial.print("Temperatura:");
    // Serial.println(tempC);
    
    // String msgEnviar = BT.readStringUntil('\n');
    // msgEnviar.trim();
    // BT.println(umi);
    
    
}