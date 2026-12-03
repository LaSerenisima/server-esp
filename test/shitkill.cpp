#include <Arduino.h>

int tim = 99; //tiempo
int t_pre = millis();
int TR = 20000; // rojo
bool paus = false; // Variable para controlar la pausa

int p_1[7] = {25, 26, 12, 14, 27, 33, 32}; // Pines del Display 1
int p_2[7] = {21, 19, 16, 17, 18, 22, 23}; // Pines del Display 2
int ani[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 0, 0, 1, 1}  // 9
};

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 7; i++) {
    pinMode(p_1[i], OUTPUT);
    pinMode(p_2[i], OUTPUT);
  }
  pinMode(0, OUTPUT); // Rojo
  pinMode(4, OUTPUT); // Verde
  pinMode(13, OUTPUT); // Amarillo
}

void loop() {
 //tareas de hardware.
  const unsigned long t_now = millis();

    if(tim==0){
        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[0][i]);
            digitalWrite(p_2[i], ani[0][i]);
        }
        if(t_now - t_pre < 3000) {
        digitalWrite(0, HIGH);
        digitalWrite(4, HIGH);
        digitalWrite(13, HIGH);
        }
        else{
        digitalWrite(0, LOW);
        digitalWrite(4, LOW);
        digitalWrite(13, LOW);
        }
    }
    else if(paus==false){
        
        int decenas = tim / 10;
        int unidades = tim % 10;

        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[decenas][i]);
            digitalWrite(p_2[i], ani[unidades][i]);
        }
        tim--;
    } 
    else{ //estado pausa
        digitalWrite(0, LOW); 
        digitalWrite(4, LOW);  
      if(t_now - t_pre == 500) {
    digitalWrite(13, HIGH); // Enciende el LED amarillo
  } else if (t_now - t_pre == 1000) {
    digitalWrite(13, LOW);
    }
}

    if (tim > 10) {
        digitalWrite(13, LOW); 
        digitalWrite(4, HIGH);  
        digitalWrite(0, LOW);
    }
    else if (tim < 11 && tim > 5) {
        digitalWrite(13, HIGH); 
        digitalWrite(4, LOW);  
        digitalWrite(0, LOW);
    }
    else if (tim < 6 && tim > 0) {
        digitalWrite(13, LOW); 
        digitalWrite(4, LOW);  
      if(t_now - t_pre == 500) {
    digitalWrite(0, HIGH); // Enciende el LED rojo
  } else if (t_now - t_pre == 1000) {
    digitalWrite(0, LOW);
  }
}
}