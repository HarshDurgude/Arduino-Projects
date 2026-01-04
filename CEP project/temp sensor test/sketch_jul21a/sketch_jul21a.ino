#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// DHT Sensor Setup
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Web Server on port 80
WebServer server(80);

// Wi-Fi AP credentials
const char* ssid = "ESP32_Hotspot";
const char* password = "12345678";  // Minimum 8 characters

// Web Page HTML
const char MAIN_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Temperature Monitor</title>
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <style>
    body{font-family:Arial;text-align:center;margin-top:40px}
    #temp{font-size:48px;font-weight:bold}
  </style>
</head>
<body>
  <h1>ESP32 Temperature Monitor</h1>
  <div id="temp">-- &deg;C</div>
  <script>
    async function loadTemp(){
      try{
        const r = await fetch('/temp');
        const j = await r.json();
        document.getElementById('temp').innerHTML =
               j.temperature.toFixed(1)+' &deg;C';
      }catch(e){console.log(e)}
    }
    loadTemp();
    setInterval(loadTemp, 2000);
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", MAIN_page);
}

void handleTemp() {
  float t = dht.readTemperature();
  if (isnan(t)) {
    server.send(500, "application/json", "{\"error\":\"NaN\"}");
    return;
  }
  String json = "{\"temperature\":" + String(t, 1) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("Access Point IP: ");
  Serial.println(IP);  // Usually 192.168.4.1

  server.on("/", handleRoot);
  server.on("/temp", handleTemp);
  server.begin();
}

void loop() {
  server.handleClient();
}
