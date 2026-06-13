static const uint32_t SERIAL_BAUD_RATE = 115200;
static const uint8_t PIN_FSR = 4;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  pinMode(PIN_FSR, INPUT);
  delay(500);

  Serial.println("FSR calibration sketch");
  Serial.println("Record unloaded, normal support, and high support ADC values.");
}

void loop() {
  int raw = analogRead(PIN_FSR);
  float normalized = raw / 4095.0f;

  Serial.print("fsr_raw=");
  Serial.print(raw);
  Serial.print(", normalized=");
  Serial.println(normalized, 3);

  delay(100);
}
