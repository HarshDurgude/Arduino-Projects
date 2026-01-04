#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

#define DHTPIN 15        // <-- change to your pin if needed
#define DHTTYPE DHT11   // or DHT22 if you use that

const char* ssid = "ESP_TEMP";
const char* password = "12345678";

WebServer server(80);
DHT dht(DHTPIN, DHTTYPE);

void handleRoot() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  String html = "<!DOCTYPE html><html><body><h1>ESP32 Temp</h1><p>";
  if (isnan(t) || isnan(h)) html += "Sensor read error";
  else html += "Temp: " + String(t,1) + " °C, Humidity: " + String(h,1) + " %";
  html += "</p></body></html>";
  server.send(200, "text/html", html);
}

void handleTemp() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  String json = "{\"temp\":" + String(t,1) + ",\"humidity\":" + String(h,1) + ",\"unit\":\"C\"}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();   // usually 192.168.4.1
  Serial.print("AP IP: "); Serial.println(IP);

  server.on("/", handleRoot);
  server.on("/temp", handleTemp);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
