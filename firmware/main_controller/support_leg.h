#ifndef MOBISENSE_SUPPORT_LEG_H
#define MOBISENSE_SUPPORT_LEG_H

#include <Arduino.h>

enum class SupportLegState {
  Retracted,
  Deploying,
  Deployed,
  Retracting,
  LockedOut
};

class SupportLeg {
 public:
  void begin();
  void update(uint32_t nowMs);
  bool deploy(uint32_t nowMs);
  bool retract(uint32_t nowMs);
  SupportLegState state() const;
  const char *stateName() const;

 private:
  SupportLegState state_ = SupportLegState::Retracted;
  uint32_t stateStartedMs_ = 0;
  uint32_t lastDeploymentMs_ = 0;
};

#endif
