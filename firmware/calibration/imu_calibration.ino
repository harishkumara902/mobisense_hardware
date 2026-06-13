#include <Wire.h>

static const uint32_t SERIAL_BAUD_RATE = 115200;
static const uint8_t PIN_IMU_SDA = 8;
static const uint8_t PIN_IMU_SCL = 9;
static const uint16_t SAMPLE_COUNT = 500;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(500);
  Wire.begin(PIN_IMU_SDA, PIN_IMU_SCL);

  Serial.println("IMU calibration sketch");
  Serial.println("Keep the crutch completely still during sampling.");
  Serial.println("Replace placeholder reads with your IMU library calls.");
}

void loop() {
  float sumAx = 0.0f;
  float sumAy = 0.0f;
  float sumAz = 0.0f;
  float sumGx = 0.0f;
  float sumGy = 0.0f;
  float sumGz = 0.0f;

  for (uint16_t i = 0; i < SAMPLE_COUNT; i++) {
    // TODO: Replace these placeholder values with real IMU reads.
    float ax = 0.0f;
    float ay = 0.0f;
    float az = 1.0f;
    float gx = 0.0f;
    float gy = 0.0f;
    float gz = 0.0f;

    sumAx += ax;
    sumAy += ay;
    sumAz += az;
    sumGx += gx;
    sumGy += gy;
    sumGz += gz;
    delay(5);
  }

  Serial.println("Suggested offsets:");
  Serial.print("accelOffsetX="); Serial.println(sumAx / SAMPLE_COUNT, 6);
  Serial.print("accelOffsetY="); Serial.println(sumAy / SAMPLE_COUNT, 6);
  Serial.print("accelOffsetZ="); Serial.println((sumAz / SAMPLE_COUNT) - 1.0f, 6);
  Serial.print("gyroOffsetX="); Serial.println(sumGx / SAMPLE_COUNT, 6);
  Serial.print("gyroOffsetY="); Serial.println(sumGy / SAMPLE_COUNT, 6);
  Serial.print("gyroOffsetZ="); Serial.println(sumGz / SAMPLE_COUNT, 6);
  Serial.println();

  delay(3000);
}
