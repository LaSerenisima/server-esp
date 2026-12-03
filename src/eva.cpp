#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "FIBRA-WIFI6-8572";
const char* pw = "2846121600";

AsyncWebServer server (80);

//strings
String tiempo=""; //refresh
String contador="XXs"; //del reinicio
String fondo="blue"; //cambia color
String estado="XXXX";

//variables
int t_pre=millis();
bool enable=false;
bool exe = false;
int t=0;
int mode = 0;

const char pag_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset = "UTF-8">
    <title>PANEL DE CONTROL DE MÁQUINA</title>
    <meta http-equiv="refresh" content="_TIM_">
    <style>
        h1{
            font-family:Impact, Haettenschweiler, 'Arial Narrow Bold', sans-serif;
            font: size 36px bold;
            justify-self: center;
        }

        .button{
            width:110px;
            height:40px;
            font: bold;
            border-width: 2px;
            border-radius:15px;
        }

        .panel_estado{
            background-color:_FONDO_;
            justify-self: center;
        }

    </style>
</head>
<body style="background-color:lightgrey; justify-self: center;">

    <h1>PANEL DE CONTROL DE MÁQUINA</h1>

    <a href="/detener"><button class="button" style="background-color:orange;">DETENER</button></a>
    <a href="/normal"><button class="button" style="background-color:green";>NORMAL</button></a>
    <a href="/falla"><button class="button" style="background-color:red";>FALLA</button></a>
    <a href="/reinicio"><button class="button" style="background-color:yellow";>REINICIO</button></a>

    <div class="panel_estado">
        ESTADO ACTUAL: _STAT_
    </div>
    <div style="justify-self: center;">
        REINICIO EN: _TEMP_
    </div>
</body>
</html>
)rawliteral";

//voids
void raiz(AsyncWebServerRequest *request) {

    String page = pag_template; //variable imitacion de la pagina para evitar modificaciones irreversibles

    if(enable){
        contador=t;
        t--;
        tiempo="1";
        fondo = "yellow";
        estado = "REINICIANDO";
    }
    if(t<-1 && exe){
        enable=false;
        tiempo="";
        estado="NORMAL";
        fondo="green";
        exe=false;
        contador="reinicio completo";
    }

    page.replace("_TIM_", tiempo);
    page.replace("_TEMP_", contador);
    page.replace("_FONDO_", fondo);
    page.replace("_STAT_", estado);

    request->send(200, "text/html", page);//solicitud de cambios a la pagina, con la vairiable imitacion
}

void stop(AsyncWebServerRequest *request){//detener

    fondo = "orange";
    estado = "DETENER";

    mode = 2;

    request->redirect("/");
}

void norm(AsyncWebServerRequest *request){//normal

    fondo = "green";
    estado = "NORMAL";

    mode = 1;

    request-> redirect("/");
}

void fail(AsyncWebServerRequest *request){//fallo

    fondo = "red";
    estado = "FALLA";

    mode = 3;

    request->redirect("/");
}

void reboot(AsyncWebServerRequest *request){//reinicio

    fondo = "yellow";
    estado = "REINICIANDO";
    enable = true;
    exe = true;
    t=10;

    mode = 0;

    request-> redirect("/");
}

void setup(){
pinMode(25,OUTPUT); //red
pinMode(26,OUTPUT); //yellow
pinMode(27,OUTPUT); //green

Serial.begin(115200);
Serial.print(ssid);
WiFi.begin(ssid,pw);

for(int i=12; i>0; i--) delay(500);

if(WiFi.status() != WL_CONNECTED){
    Serial.println("XXXX // REBOOTING");
    delay(1000);
    ESP.restart();
}
Serial.println("OK!");
Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, raiz);
  server.on("/detener", HTTP_GET, stop);
  server.on("/normal", HTTP_GET, norm);
  server.on("/falla", HTTP_GET, fail);
  server.on("/reinicio", HTTP_GET, reboot);

  server.begin();
}

void loop(){
switch(mode){
    case 0:
        digitalWrite(25,LOW);
        digitalWrite(26,LOW);
        digitalWrite(27,LOW);
        break;
    case 1:
        digitalWrite(25,LOW);
        digitalWrite(26,LOW);
        digitalWrite(27,HIGH);
        break;
    case 2:
        digitalWrite(25,LOW);
        digitalWrite(26,HIGH);
        digitalWrite(27,LOW);
        break;
    case 3:
        if(millis()-t_pre<500){
        digitalWrite(25,LOW);
        digitalWrite(26,LOW);
        digitalWrite(27,LOW);
        }
        if(millis()-t_pre>500){
        digitalWrite(25,HIGH);
        }
        if(millis()-t_pre>1000){
            t_pre=millis();
        }
        break;
}
}