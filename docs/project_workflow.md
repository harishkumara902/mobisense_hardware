# Project Workflow

## 1. Prototype Build

- Assemble ESP32-S3, IMU, FSR divider, servo/motor driver, buzzer, and LED.
- Verify common ground across all modules.
- Keep actuator power separate from ESP32-S3 logic power.

## 2. Sensor Bring-Up

- Upload `firmware/testing/raw_sensor_monitor.ino`.
- Confirm IMU acceleration and gyro values change correctly.
- Confirm FSR ADC values respond to load.

## 3. Calibration

- Run IMU calibration.
- Record baseline offsets.
- Run FSR calibration.
- Record unloaded, normal, and high-pressure values.
- Save results in `testing/calibration_results`.

## 4. Firmware Integration

- Update `config.h` thresholds.
- Upload `firmware/main_controller/main_controller.ino`.
- Validate state transitions through Serial Monitor.

## 5. Safety Testing

- Test support leg deployment without user load.
- Test simulated instability by tilting the crutch.
- Test emergency events through Serial Monitor and BLE.

## 6. Demo Preparation

- Capture clear prototype photos.
- Record sensor logs.
- Show before/after support leg behavior.
- Keep the demo flow focused on safety, independence, and rehabilitation.
