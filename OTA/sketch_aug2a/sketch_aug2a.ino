#include <WiFi.h>
#include <ArduinoOTA.h>

const char* ssid = "Oneplus";
const char* password = "12345678";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");

  ArduinoOTA.begin();
  ArduinoOTA.setPassword("xyz");
  Serial.println("OTA Ready. IP: " + WiFi.localIP().toString());
}

void loop() {
  ArduinoOTA.handle();
}
