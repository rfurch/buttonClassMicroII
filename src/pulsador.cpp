//--------------------------------------------------
#include<Arduino.h>

#include "pulsador.h"

//--------------------------------------------------

    pulsador::pulsador(int pin) {     // constructor sobrecargado 
        init(pin);        
        this->setPin(pin);
        Serial.print("Se instancio un pulsador de nombre: ");
        Serial.print( this->name );        
        Serial.print(" en el pin ");
        Serial.println(pin);
    }

    pulsador::pulsador(int pin, char name[]) {     // constructor sobrecargado 
        init(pin);        
        this->setPin(pin);
        this->setName(name);
        this->setActiveOn(LOW);
        Serial.print("Se instancio un pulsador en el pin ");
        Serial.print(pin);
        Serial.print(" llamado: ");
        Serial.println(name);
    }

    pulsador::pulsador(int pin, char name[], bool activeOn) {     // constructor sobrecargado 
        init(pin);        
        this->setPin(pin);
        this->setName(name);
        this->setActiveOn(activeOn);
        Serial.print("Se instancio un pulsador en el pin ");
        Serial.print(pin);
        Serial.print(" llamado: ");
        Serial.println(name);

    }

    pulsador::~pulsador() {   // destructor
        Serial.print("Se destruyo un pulsador de nombre: ");   
        Serial.println(this->name);   
    }

    void pulsador::imprimir() {     
        Serial.println("Se llamo a imprimir !!!");    
    }

    void pulsador::init(int pin) {
        this->pin = pin;
        this->activeOn = LOW;

        for (int i=0 ; i<MAX_BUFFER_LEN ; i++)
          buffer[i] = 0;;

        setName((char *) "---");
    }

    void pulsador::setPin(int nPin){
        pin = (int8_t) nPin;
        }

    void pulsador::setName(char name[]){
        strncpy(this->name, name, NAME_MAX_LEN - 1);
        this->name[NAME_MAX_LEN - 1] = 0;
       }

    void pulsador::setActiveOn(bool activeOn) {
        this->activeOn = activeOn;
        if (this->activeOn == LOW)
          pinMode(this->pin, INPUT_PULLUP);
        else
          pinMode(this->pin, INPUT);
       }

    bool pulsador::isPressed() {
        return(this->pressed);
        }

    bool pulsador::rising() {
        if (this->pressed && !this->pressedLast)
            return(true);
        return(false);
        }

    bool pulsador::falling() {
        if (!this->pressed && this->pressedLast)
            return(true);
        return(false);
        }

    void pulsador::update() {


        this->pressedLast = this->pressed;
        
        // buffer 
        buffer[0] = buffer[1];
        buffer[1] = buffer[2];
        buffer[2] = buffer[3];
        buffer[3] = buffer[4];
        buffer[4] = digitalRead (this->pin);
        
        //memmove(buffer, &(buffer[1]) , MAX_BUFFER_LEN - 1);
        //buffer[MAX_BUFFER_LEN - 1] = digitalRead (this->pin);


        if (buffer[0] == buffer[1]  && buffer[1] == buffer[2] && buffer[2] == buffer[3] && buffer[3] == buffer[4] && buffer[4] == this->activeOn)
          this->pressed = true;

        if (buffer[0] == buffer[1]  && buffer[1] == buffer[2] && buffer[2] == buffer[3] && buffer[3] == buffer[4] && buffer[4] == !this->activeOn)
          this->pressed = false;
    }


//--------------------------------------------------
