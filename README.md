# Roo Care / MobiSense Hardware

AI-powered smart crutch hardware for fall detection, fall prevention, emergency assistance, and rehabilitation tracking.

Roo Care, also called MobiSense Hardware, is a smart assistive mobility system built around the ESP32-S3. It combines inertial sensing, pressure sensing, BLE connectivity, emergency alert workflows, and a kangaroo-inspired support leg that can deploy automatically when instability is detected.

## Problem Statement

Elderly users, people recovering from injury, and users with disabilities often depend on crutches for daily mobility. Traditional crutches provide mechanical support, but they do not understand user stability, detect dangerous falls, alert caregivers, or help clinicians track rehabilitation progress.

Falls can lead to severe injury, delayed emergency response, loss of independence, and reduced confidence during recovery. Roo Care addresses this gap by turning a passive crutch into an intelligent safety and rehabilitation companion.

## Solution Overview

MobiSense Hardware monitors motion and weight distribution in real time. The ESP32-S3 reads IMU and FSR sensor data, estimates instability risk, triggers fall detection logic, deploys a smart support leg when needed, and communicates key events to a companion mobile app over BLE.

The system is designed for hackathon prototyping while keeping the architecture modular enough for future clinical validation, enclosure design, PCB development, and mobile/cloud integration.

## Key Features

- Real-time fall detection using accelerometer and gyroscope data
- Fall prevention using instability detection before impact
- FSR-based weight and pressure sensing
- Kangaroo-inspired deployable support leg for automatic stabilization
- Servo/motor control layer for support mechanism actuation
- BLE telemetry for mobile app integration
- Emergency alert event generation
- Rehabilitation tracking through step, pressure, and movement patterns
- Sensor calibration sketches for threshold tuning
- Modular ESP32-S3 firmware structure
- Documentation-first hardware repository layout

## Hardware Components

| Component | Purpose |
| --- | --- |
| ESP32-S3 | Main controller, BLE communication, sensor processing |
| IMU Sensor | Acceleration and angular velocity for fall/tilt detection |
| FSR Sensor | Pressure and load sensing on the crutch grip or base |
| Servo/Motor | Deploys and retracts the support leg |
| Support Leg Mechanism | Extra balance point inspired by kangaroo tail/leg support |
| Battery Pack | Portable power source |
| Buzzer/LED | Local emergency feedback and status indication |
| Mobile App | Receives BLE status, alerts, and rehabilitation data |

## Working Principle

1. The ESP32-S3 continuously samples IMU and FSR readings.
2. The IMU module filters raw acceleration and gyroscope values.
3. The fall detection module estimates posture, tilt, impact, and post-impact inactivity.
4. The FSR module measures support pressure and load distribution.
5. The support leg module deploys when instability risk crosses a configured threshold.
6. The communication module broadcasts live status and emergency events over BLE.
7. Rehabilitation data can be logged or streamed for future app/cloud dashboards.

## Fall Detection

The fall detection layer combines multiple signals instead of depending on a single threshold:

- Acceleration magnitude spike for possible impact
- Tilt angle change for abnormal posture
- Gyroscope activity for sudden rotation
- Low movement after impact for possible collapse
- FSR pressure drop or abnormal loading for loss of support

The firmware currently includes threshold-based templates that can be tuned through calibration. Future versions can add ML classification trained on sensor logs.

## Fall Prevention

Fall prevention runs before impact. It watches for instability patterns such as:

- Rapid tilt beyond a safe leaning angle
- Unstable angular velocity
- Uneven or sudden pressure changes on the FSR
- Reduced support load during risky movement

When risk is high, the firmware can deploy the support leg, trigger haptic/audio feedback, and notify the mobile app.

## Rehabilitation Tracking

Roo Care can support rehabilitation by tracking:

- Crutch usage duration
- Step or movement sessions
- Pressure/load trends
- Stability score over time
- Recovery progress indicators

The `testing/sensor_logs` and `testing/calibration_results` folders are prepared for experiment data that can be used to tune thresholds and build future analytics.

## Kangaroo-Inspired Support Leg

The mechanical support concept is inspired by how kangaroos use their tail and hind-limb posture for stability. In Roo Care, a compact deployable leg acts as an additional ground contact point when the crutch detects instability.

The support leg module abstracts:

- Deployment command
- Retraction command
- Servo angle limits
- Motion timeout
- Safety lockout
- Current mechanism state

This makes the firmware ready for different prototypes, including servo-driven, geared motor, or spring-assisted designs.

## Architecture

![Architecture Diagram](docs/architecture_diagram.png)

## Block Diagram

![Block Diagram](docs/block_diagram.png)

## Circuit Diagram

![Circuit Diagram](docs/circuit_diagram.png)

## Repository Structure

```text
mobisense_hardware/
|-- README.md
|-- LICENSE
|-- .gitignore
|-- docs/
|-- firmware/
|   |-- main_controller/
|   |-- calibration/
|   `-- testing/
|-- hardware/
|   |-- pcb/
|   |-- schematics/
|   |-- gerber_files/
|   |-- 3d_models/
|   `-- bom/
`-- testing/
    |-- sensor_logs/
    |-- calibration_results/
    `-- experimental_results.md
```

## Firmware Modules

| Module | Responsibility |
| --- | --- |
| `main_controller.ino` | Main firmware loop and module orchestration |
| `imu.*` | IMU setup, sampling, filtering, and motion values |
| `fall_detection.*` | Fall risk and fall event detection |
| `fsr.*` | FSR pressure reading and load classification |
| `support_leg.*` | Servo/motor deployment control |
| `communication.*` | BLE telemetry and emergency event payloads |
| `config.h` | Pins, thresholds, timing, and BLE constants |

## Setup Guide

1. Install Arduino IDE or PlatformIO.
2. Add ESP32 board support.
3. Select an ESP32-S3 board profile.
4. Install required libraries:
   - ESP32 BLE Arduino / NimBLE-Arduino
   - Servo library compatible with ESP32
   - IMU library matching your sensor module
5. Open `firmware/main_controller/main_controller.ino`.
6. Update sensor pins and thresholds in `firmware/main_controller/config.h`.
7. Upload the sketch to the ESP32-S3.
8. Open Serial Monitor at `115200` baud.

## Wiring Guide

See [docs/wiring_connections.md](docs/wiring_connections.md) for the recommended prototype wiring map.

Typical prototype mapping:

| Signal | ESP32-S3 Pin | Notes |
| --- | --- | --- |
| IMU SDA | GPIO 8 | I2C data |
| IMU SCL | GPIO 9 | I2C clock |
| FSR Analog | GPIO 4 | ADC input through voltage divider |
| Servo Signal | GPIO 5 | PWM output |
| Buzzer | GPIO 6 | Emergency feedback |
| Status LED | GPIO 7 | System state |

## Calibration Workflow

1. Run `firmware/calibration/imu_calibration.ino`.
2. Record resting acceleration and gyro offsets.
3. Run `firmware/calibration/fsr_calibration.ino`.
4. Record unloaded, normal support, and high-pressure ADC values.
5. Update thresholds in `config.h`.
6. Validate with `firmware/testing/raw_sensor_monitor.ino`.
7. Test controlled movement using `firmware/testing/fall_detection_test.ino`.

## Demo Checklist

- Show live IMU and FSR telemetry in Serial Monitor.
- Demonstrate normal crutch usage without false alerts.
- Simulate instability and show support leg deployment.
- Simulate fall event and show BLE/emergency event payload.
- Present calibration logs and explain threshold tuning.
- Show repository documentation and modular firmware layout.

## Future Scope

- ML-based fall classification using collected sensor data
- Companion mobile app with caregiver alerts
- GPS/location sharing during emergency events
- Cloud dashboard for rehabilitation progress
- Custom PCB and compact enclosure
- Battery health and low-power optimization
- Clinical testing with supervised datasets
- Waterproof and ruggedized mechanical design

## Team

Built for HackPrix by the Roo Care / MobiSense team.

Suggested roles:

- Hardware and embedded systems
- Mechanical support leg design
- Mobile app and BLE integration
- AI/analytics and rehabilitation metrics
- Product pitch and demo validation

## Demo

Add your final demo video, pitch deck, and photos here:

- Demo video:
- Prototype photos:
- Mobile app demo:
- Pitch deck:

## License

This project is released under the MIT License. See [LICENSE](LICENSE).
