/*ROJO: 0
AMARILLO: 13
VERDE: 4
D1: a->25, b->26, c->12, d->14, e->27, f->33, g->32
D2: a->21, b->19, c->16, d->17, e->18, f->22, g->23
*/
#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>


const char* ssid = "FIBRA-WIFI6-8572_EXT";
const char* password = "2846121600";

// Servidor Asíncrono 
AsyncWebServer server(80);

int tim = 0; //tiempo
//int t_pre = millis();
//int TR = 20000; // rojo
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

// HTML -> no cambia
const char pagina_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <title>CONTROLADOR TEMPORIZADOR</title>
    <style>
        body {
            background-color: lightgray;
            font-family: Arial, sans-serif;
            text-align: center;
            display: flex;
            flex-direction: column;
            align-items: center;
            margin: 0;
            padding: 20px;
        }

        /* Título según especificación */
        .titulo {
            font-family: 'Impact', sans-serif;
            font-size: 36px;
            font-weight: bold;
            text-transform: uppercase;
        }

        .contenedor-botones {
            display: flex;
            flex-direction: row;
            justify-content: center;
            gap: 10px;
            margin-bottom: 20px;
        }

        /* Clase genérica "boton" */
        .boton {
            width: 80px;
            height: 40px;
            color: black;
            font-weight: bold;
            border: 2px solid black;
            border-radius: 6px;
            display: inline-flex;
            align-items: center;
            justify-content: center;
            text-decoration: none;
            box-sizing: border-box;
            cursor: pointer;
        }

        /* Clases individuales */
        .diez { background-color: yellow; }
        .treinta { background-color: orange; }
        .min { background-color: green; }

        /* División "display" según especificación */
        .display {
            padding: 30px;
            border: 2px solid black;
            font-size: 32px;
            text-align: center;
            width: fit-content;
            min-width: 320px;
            box-sizing: border-box;
            margin-top: 15px;
            background-color: white;
            color: black;
        }

        /* Botones de control con enlaces a /pausa y /cancelar */
        .btn-control {
            display: inline-block;
            padding: 8px 16px;
            font-size: 16px;
            font-weight: bold;
            border: 2px solid black;
            border-radius: 4px;
            text-decoration: none;
            color: black;
            background-color: #e0e0e0;
            margin: 10px 5px;
        }
    </style>
</head>
<body>

    <h1 class="titulo">CONTROLADOR TEMPORIZADOR</h1>

    <!-- Botones de selección de tiempo con rutas HTTP y clases solicitadas -->
    <div class="contenedor-botones">
        <a href="/10" class="boton diez" onclick="iniciarTiempo(10); return false;">10s</a>
        <a href="/30" class="boton treinta" onclick="iniciarTiempo(30); return false;">30s</a>
        <a href="/60" class="boton min" onclick="iniciarTiempo(60); return false;">1min</a>
    </div>

    <!-- División Display -->
    <div class="display" id="displayBox">
        <h2 id="timeText" style="margin: 0 0 15px 0;">Tiempo Restante: 0s</h2>
        
        <div>
            <a href="/pausa" class="btn-control" onclick="alternarPausa(); return false;">PAUSAR / CONTINUAR</a>
            <a href="/cancelar" class="btn-control" onclick="cancelar(); return false;">CANCELAR</a>
        </div>

        <h3 id="statText" style="margin: 15px 0 0 0;">ESTADO: ESPERANDO</h3>
    </div>

    <script>
        let t = 0;
        let timerInterval = null;
        let estado = "ESPERANDO"; // ESPERANDO, CONTANDO, PAUSADO, FINALIZADO

        function cambiarEstado(nuevoEstado) {
            estado = nuevoEstado;
            document.getElementById("statText").innerText = "ESTADO: " + estado;
        }

        function iniciarTiempo(segundos) {
            t = segundos;
            cambiarEstado("CONTANDO");
            actualizarUI();

            if (timerInterval) clearInterval(timerInterval);
            timerInterval = setInterval(descontarTiempo, 1000);
        }

        function descontarTiempo() {
            if (estado === "PAUSADO") return;

            if (t > 0) {
                t--;
                actualizarUI();
            }
            
            if (t === 0) {
                finalizar();
            }
        }

        function actualizarUI() {
            const displayBox = document.getElementById("displayBox");
            const timeText = document.getElementById("timeText");

            if (estado === "FINALIZADO") {
                timeText.innerText = "TIEMPO FINALIZADO";
                displayBox.style.backgroundColor = "red";
                displayBox.style.color = "white";
                return;
            }

            timeText.innerText = "Tiempo Restante: " + t + "s";

            // Reglas de cambio de estilos dinámicos:
            if (t > 10) {
                // Más de 10 segundos: fondo blanco, texto negro
                displayBox.style.backgroundColor = "white";
                displayBox.style.color = "black";
            } else if (t > 5 && t <= 10) {
                // 10 segundos o menos (hasta 6s): fondo amarillo #f1c40f
                displayBox.style.backgroundColor = "#f1c40f";
                displayBox.style.color = "black";
            } else if (t > 0 && t <= 5) {
                // 5 segundos o menos: paridad de colores intercalados entre texto y fondo
                if (t % 2 !== 0) {
                    // Segundos impares: texto rojo, fondo negro
                    displayBox.style.backgroundColor = "black";
                    displayBox.style.color = "red";
                } else {
                    // Segundos pares: texto negro, fondo rojo
                    displayBox.style.backgroundColor = "red";
                    displayBox.style.color = "black";
                }
            }
        }

        function alternarPausa() {
            if (estado === "CONTANDO") {
                cambiarEstado("PAUSADO");
            } else if (estado === "PAUSADO") {
                cambiarEstado("CONTANDO");
            }
        }

        function cancelar() {
            if (timerInterval) clearInterval(timerInterval);
            timerInterval = null;
            t = 0;
            cambiarEstado("ESPERANDO");
            
            const displayBox = document.getElementById("displayBox");
            const timeText = document.getElementById("timeText");
            timeText.innerText = "Tiempo Restante: 0s";
            displayBox.style.backgroundColor = "white";
            displayBox.style.color = "black";
        }

        function finalizar() {
            if (timerInterval) clearInterval(timerInterval);
            timerInterval = null;
            cambiarEstado("FINALIZADO");
            actualizarUI();
        }
    </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 7; i++) {
    pinMode(p_1[i], OUTPUT);
    pinMode(p_2[i], OUTPUT);
  }
  pinMode(0, OUTPUT); // Rojo
  pinMode(4, OUTPUT); // Verde
  pinMode(13, OUTPUT); // Amarillo
  Serial.print("buscando ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  // Conexion wifi como antes
 int timeout = 20; 
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(500);
    Serial.print("*");
    timeout--;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nXXX");
    Serial.println("\nREboot");
    delay(1000);
    ESP.restart();
  }
  Serial.println("\nOK!");
  Serial.print("IP: http://");
  Serial.println(WiFi.localIP());


  // Defino rutas de cada peticion para el sv asíncrono
  // La función ahora recibe un puntero a la petición (request)
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", pagina_template);
  });

  server.on("/10", HTTP_GET, [](AsyncWebServerRequest *request) {
        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[1][i]);
            digitalWrite(p_2[i], ani[0][i]);
        }
        request->redirect("/"); //lo mando a la ruta (/)
  });

  server.on("/30", HTTP_GET, [](AsyncWebServerRequest *request) {
        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[3][i]);
            digitalWrite(p_2[i], ani[0][i]);
        }
        request->redirect("/"); //lo mando a la ruta (/)
  });

  server.on("/60", HTTP_GET, [](AsyncWebServerRequest *request) {
        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[6][i]);
            digitalWrite(p_2[i], ani[0][i]);
        }
        request->redirect("/"); //lo mando a la ruta (/)
  });

    server.on("/pausa", HTTP_GET, [](AsyncWebServerRequest *request) {
        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[0][i]);
            digitalWrite(p_2[i], ani[0][i]);
        }
        request->redirect("/"); //lo mando a la ruta (/)
  });

    server.on("/cancelar", HTTP_GET, [](AsyncWebServerRequest *request) {
        for(int i = 0; i < 7; i++) {
            digitalWrite(p_1[i], ani[0][i]);
            digitalWrite(p_2[i], ani[0][i]);
        }
        digitalWrite(0, LOW); // Rojo
        digitalWrite(4, LOW); // Verde
        digitalWrite(13, LOW); // Amarillo
        request->redirect("/"); //lo mando a la ruta (/)
  });
  // Iniciar servidor
  server.begin();
}

void loop() {
/*  //tareas de hardware.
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
}*/

  }