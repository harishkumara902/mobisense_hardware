#include "support_leg.h"

#include <Servo.h>
#include "config.h"

static Servo supportServo;

void SupportLeg::begin() {
  supportServo.attach(PIN_SUPPORT_SERVO);
  supportServo.write(SUPPORT_LEG_RETRACTED_ANGLE);
  state_ = SupportLegState::Retracted;
  stateStartedMs_ = millis();
}

void SupportLeg::update(uint32_t nowMs) {
  if (state_ == SupportLegState::Deploying &&
      nowMs - stateStartedMs_ >= SUPPORT_LEG_DEPLOY_TIME_MS) {
    state_ = SupportLegState::Deployed;
  }

  if (state_ == SupportLegState::Retracting &&
      nowMs - stateStartedMs_ >= SUPPORT_LEG_DEPLOY_TIME_MS) {
    state_ = SupportLegState::Retracted;
  }

  if (state_ == SupportLegState::LockedOut &&
      nowMs - lastDeploymentMs_ >= SUPPORT_LEG_LOCKOUT_MS) {
    state_ = SupportLegState::Retracted;
  }
}

bool SupportLeg::deploy(uint32_t nowMs) {
  if (state_ == SupportLegState::Deployed || state_ == SupportLegState::Deploying) {
    return false;
  }

  if (nowMs - lastDeploymentMs_ < SUPPORT_LEG_LOCKOUT_MS) {
    state_ = SupportLegState::LockedOut;
    return false;
  }

  supportServo.write(SUPPORT_LEG_DEPLOYED_ANGLE);
  state_ = SupportLegState::Deploying;
  stateStartedMs_ = nowMs;
  lastDeploymentMs_ = nowMs;
  return true;
}

bool SupportLeg::retract(uint32_t nowMs) {
  if (state_ == SupportLegState::Retracted || state_ == SupportLegState::Retracting) {
    return false;
  }

  supportServo.write(SUPPORT_LEG_RETRACTED_ANGLE);
  state_ = SupportLegState::Retracting;
  stateStartedMs_ = nowMs;
  return true;
}

SupportLegState SupportLeg::state() const {
  return state_;
}

const char *SupportLeg::stateName() const {
  switch (state_) {
    case SupportLegState::Retracted:
      return "retracted";
    case SupportLegState::Deploying:
      return "deploying";
    case SupportLegState::Deployed:
      return "deployed";
    case SupportLegState::Retracting:
      return "retracting";
    case SupportLegState::LockedOut:
      return "locked_out";
  }

  return "unknown";
}
