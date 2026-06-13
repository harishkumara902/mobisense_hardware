#ifndef MOBISENSE_IMU_H
#define MOBISENSE_IMU_H

#include <Arduino.h>

struct ImuReading {
  float accelX;
  float accelY;
  float accelZ;
  float gyroX;
  float gyroY;
  float gyroZ;
  float accelMagnitudeG;
  float gyroMagnitudeDps;
  float tiltAngleDeg;
  bool valid;
};

class ImuSensor {
 public:
  bool begin();
  ImuReading read();
  void setOffsets(float ax, float ay, float az, float gx, float gy, float gz);

 private:
  float accelOffsetX_ = 0.0f;
  float accelOffsetY_ = 0.0f;
  float accelOffsetZ_ = 0.0f;
  float gyroOffsetX_ = 0.0f;
  float gyroOffsetY_ = 0.0f;
  float gyroOffsetZ_ = 0.0f;

  ImuReading readRawPlaceholder_();
};

#endif
