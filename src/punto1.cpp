//Dar diagrama de conexiones y codificar un programa que simule un servidor web local conectado a la red WiFi del instituto tal q ue: al recibir la petición /animacion1 realice una determinada animación de 5 LEDs conectados a un ESP32 (especificarla en el código); al recibir la petición /animacion2 realice otra determinada animación de los mismos 5 LEDs (también especificarla en el código); al recibir la petición /apagar apague completamente los 5 LEDs.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Wifi";
const char* password = "contraseña";

WiFiServer server(80);

int leds[5]={1,2,3,4,5};
int animacion1[5]={1,1,1,1,1};
int animacion2[5][5]={
    {1,0,0,0,0},
    {0,1,0,0,0},
    {0,0,1,0,0},
    {0,0,0,1,0},
    {0,0,0,0,1}
};
int apagar[5]={0,0,0,0,0};
int i=0;
int ta=0, td=1000, tp=0;
int j=0;

const char* pagina_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Control LED ESP32</title>
  <style>
    html { font-family: sans-serif; text-align: center; }
    .btn { display: inline-block; background-color:rgb(255, 230, 0); border: none; color: rgb(0, 0, 0);
           padding: 16px 30px; text-decoration: none; font-size: 24px; margin: 2px; cursor: pointer; border-radius: 8px; }
    .btn-a { background-color:rgb(25, 0, 255); }
    .btn-b { background-color: #f44336; }
  </style>
</head>
<body>
  <h1>Servidor Web</h1>
  <p>Control del LED interno</p>
  <p>
    <a href="/one"><button class="btn">uno</button></a>
  </p>
  <p>
    <a href="/two"><button class="btn btn-a">dos</button></a>
  </p>
  <p>
    <a href="/off"><button class="btn btn-b">apagar</button></a>
  </p>
</body>
</html>
)rawliteral";

void setup(){
    Serial.begin(115200);
    for (i=0; i<5; i++){
        pinMode(leds[i], OUTPUT);
        digitalWrite(leds[i], LOW);
    }
    Serial.print("Conectado a:");
    Serial.println(ssid);
    WiFi.begin(ssid, password);

    int timeout= 20;
    while (WiFi.status()!= WL_CONNECTED && timeout > 0){
        delay(500);
        Serial.print(".");
        timeout--;
    }
      if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexion. Reiniciando...");
    delay(1000);
    ESP.restart();
  }


  Serial.println("\nConexion Wi-Fi exitosa!");
  Serial.print("IP del servidor: http://");
  Serial.println(WiFi.localIP());
  server.begin();
}


void loop() {
  WiFiClient client = server.available();
  if (!client) {
    return; 
  }

  Serial.println("\n[Nuevo Cliente Conectado]");


  String header = "";           
  String currentLine = "";      


  while (client.connected()) {
    if (client.available()) {
      char c = client.read();   
      header += c;              


      if (c == '\n') {
    
        if (currentLine.length() == 0) {

          // 3. Interpretar la petición y actuar
          if (header.indexOf("GET /one") >= 0) {
            Serial.println("Request para secuencia 1");
            for(i=0;i<5;i++){
              digitalWrite(leds[i],animacion1[i]);
            }
          }
          else if(header.indexOf("GET /two")>=0){
            Serial.println("request para secuencia 2");
            for(i=0;i<5;i++){
                for(j=0;j<5;j++){
                  digitalWrite(leds[j],animacion2[i][j]);
                }
            delay (500);  
            }
         }
        
          else if (header.indexOf("GET /off") >= 0) {
            Serial.println("Request para apagar el LED");
            for(i=0;i<5;i++){
              digitalWrite(leds[i], apaga[i]);
            }
          }


          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println("Connection: close");
          client.println(); 

     
          client.print(pagina_html);

        
          break;
        } else {
   
          currentLine = "";
        }
      } else if (c != '\r') {
    
        currentLine += c;
      }
    }
}
 
  client.stop();
  Serial.println("[Cliente Desconectado]");
  }
