#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "FIBRA-WIFI6-8572";
const char* password = "2846121600";

WebServer server(80);

const int p_1[6] = {2, 32, 33, 25, 26, 27};
int animacion = 0; // 0: OFF, 1: Animación 1, 2: Animación 2

bool estadoLed1 = LOW;
bool estadoLed2 = HIGH;

unsigned long ultimoTiempo = 0;
const unsigned long intervalo = 1000;

const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>webos</title>
  <style>
    body { font-family: comic sans ms; text-align: center; margin-top: 80px; }
    .btn { padding: 15px 30px; font-size: 20px; text-decoration: none; border-radius: 5px; color: white; margin: 10px; display: inline-block; }
    .one { background-color: #0ce21a; }
    .two { background-color: #d0e20c; }
    .off { background-color: #1106e6; }
  </style>
</head>
<body>
  <h1>Comandos</h1>
  <a href="/animacion1" class="btn one">1</a>
  <a href="/animacion2" class="btn two">2</a>
  <a href="/off" class="btn off">OFF</a>
</body>
</html>
)rawliteral";

void off() {
  for (int i = 0; i < 6; i++) {
    digitalWrite(p_1[i], LOW);
  }
}

void reeboot() {
  estadoLed1 = LOW;
  estadoLed2 = HIGH;
  ultimoTiempo = millis();
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 6; i++) {
    pinMode(p_1[i], OUTPUT);
  }
  off();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  server.on("/", []() {
    server.send(200, "text/html", HTML);
  });

  server.on("/animacion1", []() {
    animacion = 1;
    reeboot();
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/animacion2", []() {
    animacion = 2;
    reeboot();
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/off", []() {
    animacion = 0;
    off();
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

  if (animacion > 0 && (millis() - ultimoTiempo >= intervalo)) {
    ultimoTiempo = millis();

    // Garantiza que un estado sea siempre el opuesto del otro
    estadoLed1 = !estadoLed1;
    estadoLed2 = !estadoLed1;

    if (animacion == 1) {
      digitalWrite(2, estadoLed2);
      digitalWrite(32, estadoLed2);
      digitalWrite(33, estadoLed2);
      digitalWrite(25, estadoLed1);
      digitalWrite(26, estadoLed2);
      digitalWrite(27, estadoLed2);
    } 
    else if (animacion == 2) {
      digitalWrite(2, estadoLed1);
      digitalWrite(32, estadoLed2);
      digitalWrite(33, estadoLed1);
      digitalWrite(25, estadoLed2);
      digitalWrite(26, estadoLed1);
      digitalWrite(27, estadoLed2);
    }
  }
}