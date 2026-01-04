int analogPin = 34;
#define VREF 3.24 // Use your calibrated reference
#define MAX_VOLTAGE 4.2
#define MIN_VOLTAGE 3.2

float getBatteryPercent(float voltage) {
  if (voltage >= 4.2) return 100.0;
  if (voltage <= 3.2) return 0.0;

  // Linear approximation between 3.2V and 4.2V
  return (voltage - 3.2) * 100.0 / (4.2 - 3.2);
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(analogPin);
  float adcVoltage = (raw / 4095.0) * VREF;

  // Replace 2 with your actual multiplier based on calibration
  float batteryVoltage = adcVoltage * 1.17;


  float percent = getBatteryPercent(batteryVoltage);

  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage);
  Serial.print(" V, Battery %: ");
  Serial.print(percent);
  Serial.println(" %");

  Serial.print("ADC Raw: ");
  Serial.print(raw);
  Serial.print(" | ADC Voltage: ");
  Serial.println(adcVoltage);


  delay(1000);
}
