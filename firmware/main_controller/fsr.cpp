#include "fsr.h"

#include "config.h"

void FsrSensor::begin() {
  pinMode(PIN_FSR, INPUT);
}

FsrReading FsrSensor::read() {
  FsrReading reading;
  reading.raw = analogRead(PIN_FSR);
  reading.normalized = constrain(reading.raw / 4095.0f, 0.0f, 1.0f);
  reading.loadState = classify_(reading.raw);
  return reading;
}

SupportLoadState FsrSensor::classify_(int raw) const {
  if (raw < FSR_LOW_SUPPORT_THRESHOLD) {
    return SupportLoadState::NoLoad;
  }

  if (raw > FSR_HIGH_SUPPORT_THRESHOLD) {
    return SupportLoadState::HighLoad;
  }

  return SupportLoadState::NormalLoad;
}
