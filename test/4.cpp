#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "FIBRA-WIFI6-8572";
const char* password = "2846121600";

WebServer server(80);

const int L = 32;
const int P = 34;

// LEDC
const int canalPWM = 0;
const int frec = 5000; 
const int resolucion = 8;     // 8 bits (valores de 0 a 255)
int brillo = 0; 
bool enable = true; 

const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>MONITOR TENSIÓN</title>
  <style>
    body {
      background-color: red;
      text-align: center;
      font-family: Arial, sans-serif;
      margin: 0;
      padding: 20px;
    }

    .titulo {
      font-family: 'Courier', monospace;
      font-size: 32px;
      font-weight: bold;
      font-style: italic;
      color: white;
    }

    .borde {
      width: 170px;
      height: 100px;
      border: 5px solid black;
      border-radius: 18px;
      background-color: black;
      margin: 20px auto;
      display: inline-block;
    }

    .pantalla {
      width: 160px;
      height: 90px;
      border: 1px solid black;
      border-radius: 10px;
      background-color: cyan;
      margin: 4px 4px;
      line-height: 90px;
      box-sizing: border-box;
    }

    .pantalla span {
      color: black;
      font-size: 16px;
    }

    .boton {
      width: 110px;
      height: 45px;
      background-color: yellow;
      color: black;
      border: 2px solid black;
      border-radius: 80px;
      font-weight: bold;
      cursor: pointer;
      display: block;
      margin: 20px auto;
    }
  </style>
</head>
<body>

  <h1 class="titulo">MONITOR TENSIÓN</h1>

  <div class="borde">
    <div class="pantalla">
      <span>&nbsp;&nbsp;Tensión: <b id="val-tension">0.00</b>V</span>
    </div>
  </div>

  <button id="btn-estado" class="boton" onclick="toggleLED()">ENCENDIDO</button>

  <script>
    function actualizar() {
      fetch('/datos')
        .then(res => res.json())
        .then(data => {
          document.getElementById('val-tension').innerText = data.tension;
          document.getElementById('btn-estado').innerText = data.estado;
        });
    }

    function toggleLED() {
      fetch('/toggle').then(() => actualizar());
    }

    // Consulta la tensión y el estado cada 500ms
    setInterval(actualizar, 500);
    actualizar();
  </script>

</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(P, INPUT);

  ledcSetup(canalPWM, frec, resolucion);
  ledcAttachPin(L, canalPWM);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  server.on("/", []() {
    server.send(200, "text/html", HTML);
  });

  // Conmuta el estado de activación del LED
  server.on("/toggle", []() {
    enable = !enable;
    server.send(200, "text/plain", "OK");
  });

  // Entrega lectura de tensión y el estado en .JSON
  server.on("/datos", []() {
    int lecturaRaw = analogRead(P);
    float tension = (lecturaRaw / 4095.0) * 3.3;
    String estadoTexto = enable ? "ENCENDIDO" : "APAGADO";
    
    String json = "{\"tension\":\"" + String(tension, 2) + "\",\"estado\":\"" + estadoTexto + "\"}";
    server.send(200, "application/json", json);
  });

  Serial.println("\nOK!");
  Serial.print("IP: http://");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  server.handleClient();

  if(enable == true) {
    int lectura = analogRead(P);
    brillo = map(lectura, 0, 4095, 0, 255);   // Map 0 a 255

    // Enviar el valor de PWM al LED
    ledcWrite(canalPWM, brillo);

    delay(50); //estabilizar
  }
  else if (enable == false) {
    ledcWrite(canalPWM, 0);
  }
}