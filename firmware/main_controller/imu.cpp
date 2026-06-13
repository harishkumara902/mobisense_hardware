#include "imu.h"

#include <Wire.h>
#include "config.h"

bool ImuSensor::begin() {
  Wire.begin(PIN_IMU_SDA, PIN_IMU_SCL);

  // TODO: Initialize your exact IMU here, for example MPU6050, MPU9250, or ICM-20948.
  // Keep this module as the only place that depends on the chosen IMU library.
  return true;
}

void ImuSensor::setOffsets(float ax, float ay, float az, float gx, float gy, float gz) {
  accelOffsetX_ = ax;
  accelOffsetY_ = ay;
  accelOffsetZ_ = az;
  gyroOffsetX_ = gx;
  gyroOffsetY_ = gy;
  gyroOffsetZ_ = gz;
}

ImuReading ImuSensor::read() {
  ImuReading reading = readRawPlaceholder_();

  reading.accelX -= accelOffsetX_;
  reading.accelY -= accelOffsetY_;
  reading.accelZ -= accelOffsetZ_;
  reading.gyroX -= gyroOffsetX_;
  reading.gyroY -= gyroOffsetY_;
  reading.gyroZ -= gyroOffsetZ_;

  reading.accelMagnitudeG = sqrt(
      reading.accelX * reading.accelX +
      reading.accelY * reading.accelY +
      reading.accelZ * reading.accelZ);

  reading.gyroMagnitudeDps = sqrt(
      reading.gyroX * reading.gyroX +
      reading.gyroY * reading.gyroY +
      reading.gyroZ * reading.gyroZ);

  float horizontalMagnitude = sqrt(
      reading.accelX * reading.accelX +
      reading.accelY * reading.accelY);

  reading.tiltAngleDeg = atan2(horizontalMagnitude, abs(reading.accelZ)) * 180.0f / PI;
  reading.valid = true;

  return reading;
}

ImuReading ImuSensor::readRawPlaceholder_() {
  // Replace this placeholder with real sensor reads from your IMU library.
  // Values are shaped like a resting crutch: about 1 g on Z and no rotation.
  ImuReading reading;
  reading.accelX = 0.0f;
  reading.accelY = 0.0f;
  reading.accelZ = 1.0f;
  reading.gyroX = 0.0f;
  reading.gyroY = 0.0f;
  reading.gyroZ = 0.0f;
  reading.accelMagnitudeG = 1.0f;
  reading.gyroMagnitudeDps = 0.0f;
  reading.tiltAngleDeg = 0.0f;
  reading.valid = false;
  return reading;
}
