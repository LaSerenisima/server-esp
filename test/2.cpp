#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "FIBRA-WIFI6-8572_EXT";
const char* password = "2846121600";

WebServer server(80);

int ani = 10; // 0-9: números, 10: OFF
int display = 2;

const int p_1[7] = {25, 26, 12, 14, 27, 33, 32}; // Display 1 (a, b, c, d, e, f, g)
const int p_2[7] = {21, 19, 16, 17, 18, 22, 23}; // Display 2 (a, b, c, d, e, f, g)

// Matriz de segmentos para digitos 0 al 9
int numeros[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>7 Segmentos</title>
  <style>
    body { background-color: #ffffff; font-family: Arial, sans-serif; text-align: center; padding: 30px 10px; }
    h1 { color: #000000; }
    .btn-main { display: inline-block; padding: 12px 28px; margin: 5px; font-size: 18px; color: white; background-color: #007bff; text-decoration: none; border-radius: 5px; }
    .panel-numeros { display: none; justify-content: center; flex-wrap: wrap; max-width: 350px; margin: 25px auto 0 auto; }
    .btn-num { display: inline-block; padding: 10px 18px; margin: 5px; font-size: 16px; color: white; background-color: #28a745; text-decoration: none; border-radius: 5px; }
  </style>
</head>
<body>
  <h1>7 segmentos</h1>
   <iframe width="1000px" height="800px" src="https://actualidadtecnologica.com/wp-content/uploads/2020/04/Display-de-7-segmentos-anodo-comun.jpg" title="himno" frameborder="2px" allow="  encrypted-media; picture-in-picture" allowfullscreen></iframe>
  <h3>Pines ESP32 Display 1: a->25, b->26, c->12, d->14, e->27, f->33, g->32</h3>
  <h3>Pines ESP32 Display 2: a->21, b->19, c->16, d->17, e->18, f->22, g->23</h3>
  <hr width="800px">
    <a href="/A" class="btn-num">display 1</a>
    <a href="/B" class="btn-num">display 2</a>
  <hr width="800px">
  <div>
    <a href="/E1" class="btn-main" onclick="desplegarBotones(event)">Panel 1</a>
    <a href="/E2" class="btn-main" onclick="desplegarBotones(event)">Panel 2</a>
  </div>
  <div id="numeros" class="panel-numeros">
    <a href="/0" class="btn-num">0</a>
    <a href="/1" class="btn-num">1</a>
    <a href="/2" class="btn-num">2</a>
    <a href="/3" class="btn-num">3</a>
    <a href="/4" class="btn-num">4</a>
    <a href="/5" class="btn-num">5</a>
    <a href="/6" class="btn-num">6</a>
    <a href="/7" class="btn-num">7</a>
    <a href="/8" class="btn-num">8</a>
    <a href="/9" class="btn-num">9</a>
    <a href="/OFF" class="btn-num">OFF</a>
  </div>
  <script>
    function desplegarBotones(e) {
      e.preventDefault();
      document.getElementById('numeros').style.display = 'flex';
    }
  </script>
</body>
</html>
)rawliteral";

void off() {
  for (int i = 0; i < 7; i++) {
    digitalWrite(p_1[i], LOW);
    digitalWrite(p_2[i], LOW);
  }
}

void show(int num, const int pines[7]) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(pines[i], numeros[num][i]);
  }
}

void cargaNum() {
  off();
  
  if (ani >= 0 && ani <= 9) {
    if (display == 1) {
      show(ani, p_1);
    } else if (display == 2) {
      show(ani, p_2);
    }
  }
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 7; i++) {
    pinMode(p_1[i], OUTPUT);
    pinMode(p_2[i], OUTPUT);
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
    display = 1;
    cargaNum();
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.on("/B", []() {
    display = 2;
    cargaNum();
    server.sendHeader("Location", "/");
    server.send(303);
  });

  // Configuración de rutas para los dígitos (0-9)
  for (int i = 0; i <= 9; i++) {
    String ruta = "/" + String(i);
    server.on(ruta.c_str(), [i]() {
      ani = i;
      cargaNum();
      server.sendHeader("Location", "/");
      server.send(303);
    });
  }

  server.on("/OFF", []() {
    ani = 10;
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
}