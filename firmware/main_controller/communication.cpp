#include "communication.h"

#include "config.h"

bool Communication::begin() {
  // TODO: Initialize BLE service and characteristics.
  // Recommended for production: NimBLE-Arduino for lower memory usage.
  Serial.print("BLE device name: ");
  Serial.println(BLE_DEVICE_NAME);
  bleReady_ = true;
  return bleReady_;
}

void Communication::sendTelemetry(const ImuReading &imu, const FsrReading &fsr, const FallDetectionResult &fall, const SupportLeg &leg) {
  String payload = "{";
  payload += "\"accel_g\":" + String(imu.accelMagnitudeG, 2) + ",";
  payload += "\"gyro_dps\":" + String(imu.gyroMagnitudeDps, 1) + ",";
  payload += "\"tilt_deg\":" + String(imu.tiltAngleDeg, 1) + ",";
  payload += "\"fsr\":" + String(fsr.raw) + ",";
  payload += "\"risk\":" + String(fall.riskScore, 2) + ",";
  payload += "\"state\":\"" + String(fall.state == SafetyState::FallConfirmed ? "fall_confirmed" : "monitoring") + "\",";
  payload += "\"support_leg\":\"" + String(leg.stateName()) + "\"";
  payload += "}";

  Serial.println(payload);

  // TODO: Write payload to BLE telemetry characteristic and notify subscribers.
}

void Communication::sendEmergencyAlert(const FallDetectionResult &fall) {
  String payload = "{";
  payload += "\"event\":\"emergency_alert\",";
  payload += "\"risk\":" + String(fall.riskScore, 2) + ",";
  payload += "\"message\":\"Possible fall detected\"";
  payload += "}";

  Serial.println(payload);

  // TODO: Notify BLE emergency characteristic and trigger mobile app alert flow.
}
