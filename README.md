# Smart Parking System using Ultrasonic Sensors

## Overview
An industry-oriented embedded IoT/Embedded Systems project that automates vehicle occupancy tracking, provides local and visual parking status guidance, and controls gate barriers using ultrasonic sensing and threshold logic.

## Key Features
- **Real-Time Occupancy Detection:** Individual bay tracking using HC-SR04 sensors.
- **Dual Visual Guidance:** Per-bay Green/Red status indicators + central I2C LCD readout.
- **Automated Gate Barrier:** Servo-actuated entry control based on garage availability.
- **Audible Warning System:** Automated buzzer activation when facility reaches maximum capacity.

## Hardware Circuit Setup
Refer to `docs/pinout_mapping.pdf` for complete wiring specs and resistor voltage dividers.

## How to Run
1. Open `arduino_code/smart_parking_system.ino` in Arduino IDE.
2. Compile and flash to your microcontroller target (Arduino UNO or ESP32).
3. Test using Wokwi virtual simulator or physical hardware layout.

## Author
**Your Name** - Embedded Systems Student