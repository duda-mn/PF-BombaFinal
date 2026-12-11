#include <Arduino.h>

void setup() {
  Serial.begin(115200);

  //for(variavel;condição; incremento)
  // i++ - aumentando de 1 em 1(i=i+1) / i+2 (de 2 em 2) etc etc
  // for (int i = 0; i < 10; i++)
  // {
  //   Serial.println(i+1);
  // }

  //exibir a tabuada 
  // for (int t = 0; t < 10; t++)
  // {
    //   Serial.printf("4 x %s",t, " = ");
    
    //   // Serial.println(res);
    //   // Serial.printf("4 x %s",t);
    //   // tabuada= "4"+ "X" + t4 + "=" + r4;
    // }
    
    // for (int res = 4; res <= 40; res=res+4)
    // {
    //   Serial.print("4 x ");
    //   Serial.print(t);
    //   Serial.print(" = ");
    //   Serial.println(res);

    //   t = t+1;
 
      
    // }

    // for (int t = 0; t <= 10; t++)
    // {
    //   Serial.print("4 x ");
    //   Serial.print(t+1);
    //   Serial.print(" = ");
    //   Serial.println(4*(t+1));
      
    // }

    int i = 0;
    while (i<10)
    {
      
      Serial.print("4 x ");
      Serial.print(i+1);
      Serial.print(" = ");
      Serial.println(4*(i));
      
      i++;
    }
    
    
    int i = 10;
    do
    {
      Serial.print(i+1);
    } while (i<10);
    
  
  
  
}

void loop() {
}

