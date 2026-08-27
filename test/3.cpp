#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "FIBRA-WIFI6-8572";
const char* password = "2846121600";

WebServer server(80);

int P_1 [3] = {32, 33, 25};
int t_pre = millis();
int cond = 4; // Variable para controlar la condición de la luz roja

int UTR = 20000; // actualizadores
int UTY1 = 21000;
int UTG = 61000; 
int UTY2 = 62000;

int TR = 20000; // rojo
int TY1 = 21000; // primer amarillo
int TG = 61000; // verde
int TY2 = 62000; // segnudo amarillo

const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Semáforo</title>
  <style>
    body {
      background-color: #ffffff;
      text-align: center;
      font-family: Arial, sans-serif;
      margin: 0;
      padding: 20px;
      display: flex;
      flex-direction: column;
      align-items: center;
    }

    h1.titulo {
      font-family: 'Impact', sans-serif;
      font-weight: bold;
      text-decoration: underline;
      font-size: 45px;
      text-transform: uppercase;
      margin-bottom: 25px;
    }

    .contenedor-botones {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 15px;
      margin-bottom: 25px;
    }

    .boton {
      width: 200px;
      height: 200px;
      color: black;
      font-size: 23px;
      border: 3px solid black;
      border-radius: 100px;
      cursor: pointer;
      display: flex;
      align-items: center;
      justify-content: center;
      font-weight: normal;
      text-decoration: none;
    }

    .lento {
      background-color: red;
    }

    .normal {
      background-color: yellow;
    }

    .rapido, .rápido {
      background-color: green;
    }

    .emergencia {
      background-color: orange;
    }

    .leyenda-modo {
      font-size: 20px;
    }

    .leyenda-modo b {
      font-weight: bold;
    }
  </style>
</head>
<body>

  <h1 class="titulo">SEMÁFORO</h1>

  <div class="contenedor-botones">
    <a href="/A" class="boton lento" onclick="seleccionarModo('Lento')">Lento</a>
    <a href="/B" class="boton normal" onclick="seleccionarModo('Normal')">Normal</a>
    <a href="/C" class="boton rapido" onclick="seleccionarModo('Rápido')">Rápido</a>
    <a href="/D" class="boton emergencia" onclick="seleccionarModo('Emergencia')">Emergencia</a>
  </div>

  <span class="leyenda-modo">Modo: <b id="modo-texto">XXX</b></span>

  <script>
    function seleccionarModo(modo) {
      document.getElementById('modo-texto').textContent = modo;
    }
  </script>

</body>
</html>
)rawliteral";


void off() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(P_1[i], LOW);
  }
}

void updt() { // actualizador
  TR = UTR;
  TY1 = UTY1;
  TG = UTG;
  TY2 = UTY2; 
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 3; i++) {
    pinMode(P_1[i], OUTPUT);
  }
  off();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  server.on("/", []() {
    server.send(200, "text/html", HTML);
  });
  
  server.on("/A", []() {
    UTR = 70000; 
    UTY1 = 73000; 
    UTG = 123000; 
    UTY2 = 126000;
    cond = 4;
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/B", []() {
    UTR = 45000; 
    UTY1 = 47000; 
    UTG = 112000; 
    UTY2 = 114000;
    cond = 4;
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/C", []() {
    UTR = 20000; 
    UTY1 = 21000; 
    UTG = 61000; 
    UTY2 = 62000; 
    cond = 4;
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/D", []() {
    cond = 5;
    server.sendHeader("Location", "/");
    server.send(303);
  });

  Serial.println("\nOK!");
  Serial.print("IP: http://");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  server.handleClient();
  const unsigned long t_now = millis();

  if(t_now - t_pre == TR) {
    cond = 2;
  } else if (t_now - t_pre == TY1 && cond == 2) {
    cond = 3;
    updt();
  } else if (t_now - t_pre == TG && cond == 3) {
    cond = 4;
  } else if (t_now - t_pre == TY2 && cond == 4) {
    cond = 1;
    t_pre = t_now;
    updt();
  }

  if (cond == 1) { // rojo
    digitalWrite(P_1[0], HIGH);
    digitalWrite(P_1[1], LOW);
    digitalWrite(P_1[2], LOW);
  }
  
  if (cond == 2) { // amarillo 1
    digitalWrite(P_1[0], LOW);
    digitalWrite(P_1[1], HIGH);
    digitalWrite(P_1[2], LOW);
  }
  
  if (cond == 3) { // verde
    digitalWrite(P_1[0], LOW);
    digitalWrite(P_1[1], LOW);
    digitalWrite(P_1[2], HIGH);
  }

  if (cond == 4) { // amarillo 2
    digitalWrite(P_1[0], LOW);
    digitalWrite(P_1[1], HIGH);
    digitalWrite(P_1[2], LOW);
  }

  if (cond == 5) { // EMERGENCIA
    digitalWrite(P_1[0], LOW);
    digitalWrite(P_1[1], HIGH);
    delay(1500);
    digitalWrite(P_1[0], HIGH);
    digitalWrite(P_1[1], LOW);
    delay(1500);
    updt();
  }
}