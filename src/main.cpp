//--------------------------------------------------

#include<Arduino.h>
#include "pulsador.h"

//--------------------------------------------------

#define NAME_MAX_LEN   30

//--------------------------------------------------

pulsador  pulsadorBajar(5, (char *) "bajar", LOW);               // variables globales
pulsador  pulsadorFCBajar(4, (char *) "fcbajar", LOW);          

pulsador  pulsadorSubir(6, (char *) "subir", HIGH);          
pulsador  pulsadorFCSubir(7, (char *) "fcsubir", HIGH);      

void setup() {
  Serial.begin(9600); 
  Serial.println("SETUP!!!!");
  delay(1000);
}

//--------------------------------------------------
void loop() {
    static uint32_t counter = 0;
    

    pulsadorBajar.update();
    pulsadorSubir.update();
    pulsadorFCBajar.update();
    pulsadorFCSubir.update();
    

    if (pulsadorSubir.rising())
      Serial.println("Se  presiono SUBIR");
    if (pulsadorBajar.rising())
      Serial.println("Se  presiono BAJAR");
    if (pulsadorFCBajar.rising())
      Serial.println("Se  presiono pulsadorFCBajar");
    if (pulsadorFCSubir.rising())
      Serial.println("Se  presiono pulsadorFCSubir");


    if (pulsadorSubir.falling())
      Serial.println("Se  solto SUBIR");
    if (pulsadorBajar.falling())
      Serial.println("Se  solto BAJAR");
    if (pulsadorFCBajar.falling())
      Serial.println("Se  solto pulsadorFCBajar");
    if (pulsadorFCSubir.falling())
      Serial.println("Se  solto pulsadorFCSubir");


    if (counter++ > 100) {

        Serial.print("Loop....");
        if (pulsadorBajar.isPressed())
          Serial.println("El pulsador bajar esta presionado");  
        else
          Serial.println("El pulsador bajar NO esta presionado");  
         

        Serial.print("\r\n");  
        counter=0;
        }

    delay(20);
}


//--------------------------------------------------
