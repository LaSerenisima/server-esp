#include <Arduino.h>
const int pines[7] = {25, 26, 12, 14, 27, 33, 32}; // a, b, c, d, e, f, g

// Matriz de segmentos para números del 0 al 9 (1 = ON, 0 = OFF)
// Cátodo común: HIGH enciende el segmento.
// (Si usas Ánodo Común, invierte los 1s por 0s).
const byte numeros[10][7] = {
  {1, 0, 0, 0, 0, 0, 0}, // 0
  {0, 1, 0, 0, 0, 0, 0}, // 1
  {0, 0, 1, 0, 0, 0, 0}, // 2
  {0, 0, 0, 1, 0, 0, 0}, // 3
  {0, 0, 0, 0, 1, 0, 0}, // 4
  {0, 0, 0, 0, 0, 1, 0}, // 5
  {0, 0, 0, 0, 0, 0, 1}, // 6
};

int contador = 0;
unsigned long ultimoTiempo = 0;
const unsigned long intervalo = 250; // Cambio de número cada 1 segundo

void mostrarNumero(int num) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(pines[i], numeros[num][i]);
  }
}

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(pines[i], OUTPUT);
  }
}

void loop() {
  if (millis() - ultimoTiempo >= intervalo) {
    ultimoTiempo = millis();
    
    mostrarNumero(contador);
    
    contador = (contador + 1) % 10; // Avanza de 0 a 9 y reinicia
  }
}