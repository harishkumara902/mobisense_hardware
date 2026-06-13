#ifndef MOBISENSE_FALL_DETECTION_H
#define MOBISENSE_FALL_DETECTION_H

#include <Arduino.h>
#include "fsr.h"
#include "imu.h"

enum class SafetyState {
  Stable,
  InstabilityWarning,
  FallSuspected,
  FallConfirmed
};

struct FallDetectionResult {
  SafetyState state;
  bool shouldDeploySupport;
  bool shouldTriggerEmergency;
  float riskScore;
};

class FallDetection {
 public:
  void begin();
  FallDetectionResult update(const ImuReading &imu, const FsrReading &fsr, uint32_t nowMs);
  const char *stateName() const;

 private:
  SafetyState state_ = SafetyState::Stable;
  uint32_t possibleImpactStartedMs_ = 0;

  float computeRiskScore_(const ImuReading &imu, const FsrReading &fsr) const;
  bool isImpactLike_(const ImuReading &imu) const;
  bool isInstabilityLike_(const ImuReading &imu, const FsrReading &fsr) const;
};

#endif
