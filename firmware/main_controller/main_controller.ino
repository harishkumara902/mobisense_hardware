#include "communication.h"
#include "fall_detection.h"
#include "fsr.h"
#include "imu.h"
#include "support_leg.h"
#include "config.h"

ImuSensor imu;
FsrSensor fsr;
FallDetection fallDetection;
SupportLeg supportLeg;
Communication communication;

uint32_t lastSensorSampleMs = 0;
uint32_t lastTelemetryMs = 0;
bool emergencyAlertSent = false;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(300);

  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_STATUS_LED, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_STATUS_LED, LOW);

  Serial.println("Roo Care / MobiSense Hardware booting...");

  imu.begin();
  fsr.begin();
  fallDetection.begin();
  supportLeg.begin();
  communication.begin();

  Serial.println("System ready.");
}

void loop() {
  uint32_t nowMs = millis();
  supportLeg.update(nowMs);

  if (nowMs - lastSensorSampleMs < SENSOR_SAMPLE_INTERVAL_MS) {
    return;
  }

  lastSensorSampleMs = nowMs;

  ImuReading imuReading = imu.read();
  FsrReading fsrReading = fsr.read();
  FallDetectionResult fallResult = fallDetection.update(imuReading, fsrReading, nowMs);

  if (fallResult.shouldDeploySupport) {
    supportLeg.deploy(nowMs);
  }

  bool emergencyActive = fallResult.shouldTriggerEmergency;
  digitalWrite(PIN_STATUS_LED, emergencyActive ? HIGH : LOW);
  digitalWrite(PIN_BUZZER, emergencyActive ? HIGH : LOW);

  if (emergencyActive && !emergencyAlertSent) {
    communication.sendEmergencyAlert(fallResult);
    emergencyAlertSent = true;
  }

  if (!emergencyActive) {
    emergencyAlertSent = false;
  }

  if (nowMs - lastTelemetryMs >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryMs = nowMs;
    communication.sendTelemetry(imuReading, fsrReading, fallResult, supportLeg);
  }
}
