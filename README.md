# Automated Climate-Controlled Window

An Arduino-based automated window control system that monitors ambient temperature and time of day to operate a 12V linear actuator, regulating indoor temperature.

## Overview

The system uses an LM35DZ temperature sensor to monitor room temperature. An Arduino processes sensor measurements using a circular moving average and controls a linear actuator through a BTS7960 H-bridge motor driver.

Temperature thresholds with hysteresis determine when the window opens or closes, while non-blocking timing allows the system to operate without interrupting sensor measurements.

An MCP7940N real-time clock (RTC) provides timekeeping over I2C, enabling scheduled window control independent of temperature thresholds. A battery backup maintains timekeeping when the main power supply is disconnected.

## Hardware

| Component | Purpose |
|---|---|
| Arduino Nano | Main microcontroller |
| LM35DZ | Temperature sensing |
| BTS7960 | H-bridge motor driver |
| MCP7940N | Real-time clock |
| 32.768 kHz quartz crystal | RTC frequency reference |
| CR2032 battery | RTC backup power |
| 12V linear actuator | Window actuation |
| 12V power supply | System power |
| Fuse and fuse holder | Overcurrent protection |

## Firmware Features

- Temperature acquisition through the Arduino ADC
- 10-sample circular moving average filter
- Hysteresis-based temperature control
  - Above 23°C: Open window
  - Below 21°C: Close window
- Non-blocking actuator timing using `millis()`
- PWM motor control through the BTS7960

### Scheduled Control (In Development)

- I2C communication with the MCP7940N RTC
- Time-of-day-based window control
- Scheduled window closure between 7:00 AM and 9:00 AM, overriding temperature-based control
- Battery-backed timekeeping across power cycles

## System Architecture

![System Architecture](images/system-architecture.svg)

## Hardware Design

![Schematic]("Project Outputs for ClimateControlSystem"/Schematic.png)

The custom PCB integrates:

- RC low-pass filtering for temperature sensor measurements
- Power supply decoupling capacitors
- Pull-down resistors to prevent unintended motor activation during microcontroller startup
- I2C pull-up resistors
- External RTC crystal oscillator circuit with load capacitors
- Battery-backed RTC power supply
- Input overcurrent protection
- Removable Arduino Nano and BTS7960 modules
- Test points for hardware debugging and validation

TODO: Add photographs of prototype, PCB and oscilloscope measurements.

## Currently

- Designing a custom PCB in Altium Designer
- Integrating the MCP7940N RTC into hardware and firmware
- Sourcing components and validating PCB footprints
- Creating a 3D-printed window mount
- Stress-testing multi-day continuous runtime of the integrated prototype

## Future Improvements

- Manufacture, assemble and validate the custom PCB
- Add wireless temperature monitoring
- Replace the LM35DZ with sensors capable of measuring humidity and CO₂
- Add configurable temperature thresholds and operating schedules

## Technologies

Arduino C++, embedded systems, I2C, RTC, PWM, ADC, digital signal filtering, H-bridge motor control
