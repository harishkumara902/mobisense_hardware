#include "fall_detection.h"

#include "config.h"

void FallDetection::begin() {
  state_ = SafetyState::Stable;
  possibleImpactStartedMs_ = 0;
}

FallDetectionResult FallDetection::update(const ImuReading &imu, const FsrReading &fsr, uint32_t nowMs) {
  FallDetectionResult result;
  result.riskScore = computeRiskScore_(imu, fsr);
  result.shouldDeploySupport = false;
  result.shouldTriggerEmergency = false;

  if (isImpactLike_(imu)) {
    state_ = SafetyState::FallSuspected;
    possibleImpactStartedMs_ = nowMs;
  } else if (state_ == SafetyState::FallSuspected) {
    bool inactiveAfterImpact = imu.gyroMagnitudeDps < 20.0f &&
                               imu.accelMagnitudeG > 0.75f &&
                               imu.accelMagnitudeG < 1.35f;

    if (inactiveAfterImpact && nowMs - possibleImpactStartedMs_ > FALL_INACTIVITY_WINDOW_MS) {
      state_ = SafetyState::FallConfirmed;
    } else if (nowMs - possibleImpactStartedMs_ > FALL_INACTIVITY_WINDOW_MS * 2) {
      state_ = SafetyState::Stable;
    }
  } else if (isInstabilityLike_(imu, fsr)) {
    state_ = SafetyState::InstabilityWarning;
    result.shouldDeploySupport = true;
  } else {
    state_ = SafetyState::Stable;
  }

  if (state_ == SafetyState::FallConfirmed) {
    result.shouldDeploySupport = true;
    result.shouldTriggerEmergency = true;
  }

  result.state = state_;
  return result;
}

const char *FallDetection::stateName() const {
  switch (state_) {
    case SafetyState::Stable:
      return "stable";
    case SafetyState::InstabilityWarning:
      return "instability_warning";
    case SafetyState::FallSuspected:
      return "fall_suspected";
    case SafetyState::FallConfirmed:
      return "fall_confirmed";
  }

  return "unknown";
}

float FallDetection::computeRiskScore_(const ImuReading &imu, const FsrReading &fsr) const {
  float tiltRisk = constrain(imu.tiltAngleDeg / FALL_TILT_ANGLE_DEG, 0.0f, 1.0f);
  float gyroRisk = constrain(imu.gyroMagnitudeDps / FALL_GYRO_DPS, 0.0f, 1.0f);
  float impactRisk = constrain(imu.accelMagnitudeG / FALL_IMPACT_ACCEL_G, 0.0f, 1.0f);
  float supportRisk = fsr.loadState == SupportLoadState::NoLoad ? 1.0f : 0.0f;

  return (0.35f * tiltRisk) + (0.25f * gyroRisk) + (0.25f * impactRisk) + (0.15f * supportRisk);
}

bool FallDetection::isImpactLike_(const ImuReading &imu) const {
  return imu.accelMagnitudeG >= FALL_IMPACT_ACCEL_G ||
         imu.gyroMagnitudeDps >= FALL_GYRO_DPS;
}

bool FallDetection::isInstabilityLike_(const ImuReading &imu, const FsrReading &fsr) const {
  bool riskyTilt = imu.tiltAngleDeg >= INSTABILITY_TILT_ANGLE_DEG;
  bool riskyRotation = imu.gyroMagnitudeDps >= INSTABILITY_GYRO_DPS;
  bool supportLost = fsr.loadState == SupportLoadState::NoLoad;

  return riskyTilt || riskyRotation || supportLost;
}
