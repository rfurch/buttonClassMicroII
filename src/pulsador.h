//--------------------------------------------------

#define NAME_MAX_LEN   30
#define MAX_BUFFER_LEN 5

class pulsador {

    public:
        //pulsador();                         // constructor sin parametros
        pulsador(int pin);                  // constructor sobrecargado 
        pulsador(int pin, char name[]);     // constructor sobrecargado 
        pulsador(int pin, char name[], bool activeOn);     // constructor sobrecargado 
        ~pulsador(); 
        void imprimir(); 
        void setPin(int pin);
        void setName(char name[]);
        void setActiveOn(bool activeOn);

        bool isPressed();
        bool rising(); 
        bool falling(); 
        void update(); 


    private:  
        int8_t     pin;
        char       name[NAME_MAX_LEN];
        bool       activeOn;
        uint8_t    buffer[MAX_BUFFER_LEN];

        bool       pressed; 
        bool       pressedLast; 
        void       init(int pin);
    };
