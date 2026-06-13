static const uint32_t SERIAL_BAUD_RATE = 115200;
static const uint8_t PIN_FSR = 4;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  pinMode(PIN_FSR, INPUT);
  delay(500);
  Serial.println("Raw sensor monitor");
  Serial.println("TODO: Add IMU library reads for accel/gyro columns.");
}

void loop() {
  int fsrRaw = analogRead(PIN_FSR);

  Serial.print("fsr=");
  Serial.print(fsrRaw);
  Serial.println(", accel_x=TODO, accel_y=TODO, accel_z=TODO, gyro_x=TODO, gyro_y=TODO, gyro_z=TODO");

  delay(100);
}
