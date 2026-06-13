# Wiring Connections

This wiring map is intended for the first ESP32-S3 prototype. Update the pin map after final PCB routing.

## Prototype Pin Map

| Module | Signal | ESP32-S3 Pin | Electrical Notes |
| --- | --- | --- | --- |
| IMU | VCC | 3.3V | Use 3.3V module or level shifting |
| IMU | GND | GND | Common ground required |
| IMU | SDA | GPIO 8 | I2C data |
| IMU | SCL | GPIO 9 | I2C clock |
| FSR Divider | Analog Out | GPIO 4 | ADC input |
| Servo/Motor Driver | Signal/PWM | GPIO 5 | Use external power for servo |
| Buzzer | Signal | GPIO 6 | Use transistor driver for high-current buzzer |
| Status LED | Signal | GPIO 7 | Add current-limiting resistor |
| Battery Monitor | Analog Out | GPIO 3 | Optional voltage divider |

## FSR Voltage Divider

Connect the FSR in a voltage divider so the ESP32-S3 reads changing pressure as an analog value.

```text
3.3V ---- FSR ---- ADC GPIO ---- 10k resistor ---- GND
```

Higher pressure usually lowers FSR resistance. Confirm the direction using `firmware/calibration/fsr_calibration.ino` before final threshold tuning.

## Servo Power Note

Do not power a servo directly from the ESP32-S3 3.3V pin. Use a separate regulated 5V supply or battery rail capable of the servo stall current. Connect servo ground and ESP32-S3 ground together.

## Safety Notes

- Validate the support leg mechanically before automatic deployment.
- Add a physical emergency stop or disable switch during prototype tests.
- Test fall detection only in controlled, supervised conditions.
- Tune thresholds with real sensor data before public demonstration.
