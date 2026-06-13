#ifndef MOBISENSE_COMMUNICATION_H
#define MOBISENSE_COMMUNICATION_H

#include <Arduino.h>
#include "fall_detection.h"
#include "fsr.h"
#include "imu.h"
#include "support_leg.h"

class Communication {
 public:
  bool begin();
  void sendTelemetry(const ImuReading &imu, const FsrReading &fsr, const FallDetectionResult &fall, const SupportLeg &leg);
  void sendEmergencyAlert(const FallDetectionResult &fall);

 private:
  bool bleReady_ = false;
};

#endif
