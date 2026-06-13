#ifndef MOBISENSE_CONFIG_H
#define MOBISENSE_CONFIG_H

#include <Arduino.h>

// Board and serial settings
static const uint32_t SERIAL_BAUD_RATE = 115200;
static const uint32_t SENSOR_SAMPLE_INTERVAL_MS = 20;   // 50 Hz
static const uint32_t TELEMETRY_INTERVAL_MS = 250;

// ESP32-S3 prototype pin map
static const uint8_t PIN_IMU_SDA = 8;
static const uint8_t PIN_IMU_SCL = 9;
static const uint8_t PIN_FSR = 4;
static const uint8_t PIN_SUPPORT_SERVO = 5;
static const uint8_t PIN_BUZZER = 6;
static const uint8_t PIN_STATUS_LED = 7;

// Support leg servo angles
static const uint8_t SUPPORT_LEG_RETRACTED_ANGLE = 15;
static const uint8_t SUPPORT_LEG_DEPLOYED_ANGLE = 105;
static const uint32_t SUPPORT_LEG_DEPLOY_TIME_MS = 700;
static const uint32_t SUPPORT_LEG_LOCKOUT_MS = 2500;

// Fall detection thresholds. Tune these values from calibration logs.
static const float FALL_IMPACT_ACCEL_G = 2.60f;
static const float FALL_TILT_ANGLE_DEG = 55.0f;
static const float FALL_GYRO_DPS = 260.0f;
static const uint32_t FALL_INACTIVITY_WINDOW_MS = 1200;

// Fall prevention thresholds
static const float INSTABILITY_TILT_ANGLE_DEG = 35.0f;
static const float INSTABILITY_GYRO_DPS = 160.0f;
static const int FSR_LOW_SUPPORT_THRESHOLD = 450;
static const int FSR_HIGH_SUPPORT_THRESHOLD = 2600;

// BLE identifiers
static const char *BLE_DEVICE_NAME = "RooCare-MobiSense";
static const char *BLE_SERVICE_UUID = "f4d60001-6f24-4dd9-a9cb-2fb9f7d4b001";
static const char *BLE_TELEMETRY_UUID = "f4d60002-6f24-4dd9-a9cb-2fb9f7d4b001";
static const char *BLE_EVENT_UUID = "f4d60003-6f24-4dd9-a9cb-2fb9f7d4b001";

#endif
