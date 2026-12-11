#include <Arduino.h>
#include <WiFi.h> 
#include "internet.h"
#include "senha.h"


const unsigned long tempoConexao = 10000;
const unsigned long tempoReconexao = 5000;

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