# Bill of Materials

| Item | Quantity | Purpose | Notes |
| --- | ---: | --- | --- |
| ESP32-S3 development board | 1 | Main controller | BLE-enabled MCU |
| IMU sensor module | 1 | Motion sensing | MPU6050/ICM-20948 or equivalent |
| FSR sensor | 1+ | Pressure sensing | Choose size by mounting point |
| Servo motor or geared motor | 1 | Support leg deployment | Match torque to mechanism |
| Motor/servo driver | 1 | Actuation control | Required for higher current loads |
| Buzzer | 1 | Emergency feedback | Use transistor driver if needed |
| LED + resistor | 1 | Status indicator | Optional RGB LED for states |
| Battery pack | 1 | Portable power | Include protection/charging circuit |
| Mechanical support leg parts | 1 set | Stabilization | Prototype with 3D-printed parts |
| Wires/connectors | As needed | Assembly | Use secure connectors for demo |

## Notes

- Add supplier links, part numbers, prices, and measured current draw during final build.
- Keep actuator power requirements visible for judge review.
