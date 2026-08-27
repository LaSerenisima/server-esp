#include <Arduino.h>

const int L = 32;
const int P = 34;

// LECD
const int canalPWM = 0;
const int frec = 5000; 
const int resolucion = 8; 

void setup() {
  Serial.begin(115200);
  pinMode(P, INPUT);

  ledcSetup(canalPWM, frec, resolucion);
ledcAttachPin(L, canalPWM);
}

void loop() {
  int lectura = analogRead(P); 
  int brillo = map(lectura, 0, 4095, 0, 255);   // Map 0 a 255

  //pwm
  ledcWrite(canalPWM, brillo);

  //monitor
  Serial.print("Lectura Pot: ");
  Serial.print(lectura);
  Serial.print(" -> PWM LED: ");
  Serial.println(brillo);

  delay(50); // estabilizar
}