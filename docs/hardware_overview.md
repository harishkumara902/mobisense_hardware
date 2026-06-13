# Hardware Overview

Roo Care / MobiSense Hardware is organized as a sensor-processing and actuation system around the ESP32-S3.

## Controller

The ESP32-S3 is responsible for:

- Sensor sampling
- Fall and instability detection
- Servo/motor control
- BLE communication
- Emergency event generation
- Rehabilitation metrics

## Sensing Layer

### IMU

The IMU provides acceleration and angular velocity. It is used to estimate:

- Sudden impact
- Tilt angle
- Rotation intensity
- Movement after a possible fall
- Stability score

### FSR

The force-sensitive resistor measures pressure on the crutch. It can be mounted near the hand grip, under the base, or in a load-bearing surface depending on the prototype.

FSR data helps detect:

- Weight transfer
- Loss of support
- Uneven loading
- Rehabilitation load trends

## Actuation Layer

The deployable support leg is controlled through a servo or motor driver. The firmware keeps actuation logic separate so the mechanical design can evolve without rewriting fall detection.

## Communication Layer

BLE is used to send:

- Device status
- Sensor summaries
- Fall risk state
- Emergency alerts
- Rehabilitation counters

## Power Layer

Use a battery pack with sufficient current for the ESP32-S3 and actuator. Keep motor/servo power isolated from sensor power where possible, while maintaining common ground.
