const int pumpPin = 2;  // GPIO connected to pump (via transistor)

void setup() {
  Serial.begin(115200);
  delay(100); // Allow time for serial monitor

  // Optional: Disable unused peripherals for lower power
  // WiFi.mode(WIFI_OFF);
  // btStop();

  // Run the pump
  pinMode(pumpPin, OUTPUT);
  digitalWrite(pumpPin, HIGH);
  Serial.println("Pump ON for 20 seconds...");
  delay(20000);  // 20 seconds
  digitalWrite(pumpPin, LOW);
  Serial.println("Pump OFF");

  // Sleep for 24 hours
  Serial.println("Going to deep sleep for 24 hours...");
  esp_sleep_enable_timer_wakeup(24ULL * 60 * 60 * 1000000ULL);  // 24 hours in microseconds
  esp_deep_sleep_start();
}

void loop() {
  // Not used
}
