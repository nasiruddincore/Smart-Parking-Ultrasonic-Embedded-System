Smart Parking System using Ultrasonic Sensors

An industry-oriented, end-to-end Smart Parking System prototype designed for real-time parking bay detection, visual status indication, local LCD/OLED display updates, automated barrier gate control, and hardware-free simulation with real-time web telemetry.
📌 Table of Contents

    Overview & Problem Statement

    Key Features

    System Architecture

    Hardware & Components

    Pin Configuration Matrix

    Circuit Diagram & Schematics

    Folder Structure

    Installation & Terminal Setup

    Virtual Simulation Setup (Hardware-Free)

    Testing Strategy

    Sample Serial Output

    Interview Preparation & Portfolio Highlights

    License & Author

🎯 Overview & Problem Statement

Traditional parking garages cause traffic congestion, higher fuel waste, and increased driver frustration due to lack of real-time bay occupancy visibility.

This project implements an automated Smart Parking System using HC-SR04 ultrasonic sensors mounted at each parking bay. An ESP32 / Arduino UNO processes distance readings against threshold rules, dynamically updates local LEDs (Green = Free, Red = Occupied), updates an I2C LCD readout, drives an automated servo barrier gate, and streams real-time status data to a web dashboard.
✨ Key Features

    Real-Time Bay Monitoring: Reads distances across multiple ultrasonic sensors using sequential trigger pulses and outlier filtering.

    Threshold & Debounce Logic: Applies distance boundary rules (<15 cm⇒Occupied) with anti-flicker signal debounce.

    Visual & Audio Feedback: Individual Green/Red slot indicators plus an active buzzer alarm when full.

    Automated Barrier Gate: Servo-driven entry barrier (90∘ Open when space is available, 0∘ Closed when Full).

    Dual Display Interface: Local 16x2 I2C LCD readout and a Streamlit-based web dashboard.

    Hardware-Free Execution: Full Wokwi virtual simulator support and Python background data producer pipeline.

🏗 System Architecture
Plaintext

                               +-----------------------------+
                               |     HC-SR04 Sensors (1..4)  |
                               +--------------+--------------+
                                              |
                                              v (Echo Time Pulse)
+------------------------+     +--------------+--------------+     +------------------------+
| 16x2 I2C LCD / OLED    | <---|                             | --->| Slot LEDs (Green/Red)  |
+------------------------+     |    ESP32 / Arduino UNO      |     +------------------------+
| Web Dashboard (GUI)    | <---|    (Central Processing)     | --->| Active Alarm Buzzer    |
+------------------------+     +--------------+--------------+     +------------------------+
                                              |
                                              v (PWM Angle Control)
                               +--------------+--------------+
                               |   SG90 Servo Barrier Gate   |
                               +-----------------------------+

🔌 Hardware & Components
Component	Quantity	Purpose
ESP32 DevKit V1 / Arduino UNO	1	Main Microcontroller
HC-SR04 Ultrasonic Sensors	4	Bay Vehicle Detection
Green LEDs & Red LEDs	4 Pairs	Per-Slot Status Indicators
220Ω Resistors	8	Current Limiting for LEDs
16x2 LCD with I2C Backpack	1	Local Status & Free Count Readout
SG90 Micro Servo Motor	1	Entry Gate Barrier Actuation
5V Active Buzzer	1	Parking Full Warning Tone
Breadboard & Jumper Wires	1 Set	Circuit Prototyping
📍 Pin Configuration Matrix
ESP32 Mapping
Peripheral Component	Trigger / Signal Pin	Echo / Data Pin	Power (VCC / GND)
Slot 1 Ultrasonic Sensor	GPIO 5	GPIO 17 (via divider)	5V / GND
Slot 2 Ultrasonic Sensor	GPIO 16	GPIO 4 (via divider)	5V / GND
Slot 3 Ultrasonic Sensor	GPIO 27	GPIO 26	5V / GND
Slot 4 Ultrasonic Sensor	GPIO 25	GPIO 33	5V / GND
I2C LCD Display	SDA: GPIO 21	SCL: GPIO 22	5V / GND
SG90 Servo Gate	GPIO 18 (PWM)	—	5V / GND
Active Buzzer	GPIO 19	—	5V / GND
Slot Status LEDs (1-4)	Green: 12, 14, 32, 15	Red: 2, 13, 23, 34	GND
📐 Circuit Diagram & Schematics

    Power Bus: Connect all ground connections to a common Ground (GND) rail. Ultrasonic VCC and Servo VCC connect to 5V.

    Voltage Divider Notice: When using ESP32 (3.3V logic tolerant), pass each 5V Echo output through a resistor divider (1 kΩ and 2 kΩ) before connecting to ESP32 GPIOs.

📂 Folder Structure
Plaintext

Smart-Parking-Ultrasonic-Embedded-System/
│
├── arduino_code/
│   └── smart_parking_system.ino   # Main Firmware Execution File
├── src/
│   └── main.cpp                   # Modular C++ Source for PlatformIO
├── python_simulation/
│   └── sensor_sim.py              # Background Virtual Sensor Log Generator
├── dashboard/
│   └── app.py                     # Streamlit Live Web Monitoring GUI
├── simulation/
│   ├── diagram.json               # Wokwi Virtual Wiring Diagram
│   └── simulation_guide.md        # Step-by-Step Simulation Instructions
├── data/
│   └── parking_logs.csv           # Historical Sensor Dataset
├── docs/
│   ├── project_report.md          # Complete Technical Academic Report
│   └── circuit_schematic.png      # High-Resolution Wiring Diagram
├── assets/
│   ├── dashboard_home.png         # Web Dashboard Screenshot
│   └── simulation_full.png        # Wokwi Full Garage Alert Screenshot
├── .gitignore                     # Git Tracking Exclusion Rules
└── README.md                      # Complete Project Documentation

🖥 Installation & Terminal Setup
Prerequisites

    Python 3.8+

    PlatformIO CLI OR Arduino CLI

Terminal Commands

    Clone the Repository:
    Bash

    git clone https://github.com/nasiruddincore/Smart-Parking-Ultrasonic-Embedded-System.git
    cd Smart-Parking-Ultrasonic-Embedded-System

    Set up Python Virtual Environment & Install Dashboard Dependencies:
    Bash

    python -m venv venv
    # On Windows:
    .\venv\Scripts\activate
    # On Linux/macOS:
    source venv/bin/activate

    pip install streamlit pandas

    Compile Code via PlatformIO or Arduino CLI:
    Bash

    # Using PlatformIO
    pio run

    # Using Arduino CLI (UNO Example)
    arduino-cli compile --fqbn arduino:avr:uno arduino_code/smart_parking_system.ino

💻 Virtual Simulation Setup (Hardware-Free)

You can run this project with zero hardware using Two Terminals:
Terminal 1: Background Sensor Producer

Simulates vehicle arrivals/departures and writes metric data to data/parking_logs.csv:
Bash

python python_simulation/sensor_sim.py

Terminal 2: Streamlit Live Web Dashboard

Launch the real-time monitoring portal:
Bash

streamlit run dashboard/app.py

🧪 Testing Strategy
Test Case	Condition / Input	Expected Output	Status
TC-01	All slot distances >20 cm	4 Green LEDs ON; LCD displays Free:4; Gate Servo @ 90∘	PASS
TC-02	Slot 1 distance =5 cm	Slot 1 Red LED ON; LCD displays S1:O Free:3	PASS
TC-03	All slot distances <15 cm	All Red LEDs ON; LCD displays PARKING FULL!; Buzzer ON; Gate Servo @ 0∘	PASS
TC-04	Slot 2 cleared (5 cm→40 cm)	Buzzer turns OFF; LCD updates Free:1; Gate Servo opens (90∘)	PASS
📊 Sample Serial Output
Plaintext

==================================================
   SMART PARKING SYSTEM - REAL-TIME TELEMETRY     
==================================================
[00:01] System Init Complete. Sensors Active.
[00:03] S1: FREE (38cm) | S2: FREE (42cm) | S3: FREE (35cm) | S4: FREE (40cm)
[00:03] Status: AVAILABLE | Slots Free: 4/4 | Gate: OPEN
--------------------------------------------------
[00:07] Vehicle Detected in Slot 1 (Distance: 6cm)
[00:08] S1: OCC   | S2: FREE (41cm) | S3: FREE (35cm) | S4: FREE (40cm)
[00:08] Status: AVAILABLE | Slots Free: 3/4 | Gate: OPEN
--------------------------------------------------
[00:15] ALL BAYS OCCUPIED!
[00:15] S1: OCC   | S2: OCC   | S3: OCC   | S4: OCC  
[00:15] Status: PARKING FULL! | Slots Free: 0/4 | Gate: CLOSED | Alarm: ACTIVE

🎓 Interview Preparation & Portfolio Highlights

    Key Pitch: "I built an embedded Smart Parking System prototype using ESP32 and HC-SR04 ultrasonic sensors that detects vehicle occupancy in real-time, manages local visual/audio feedback, controls barrier gate automation via PWM, and outputs telemetry to an interactive web dashboard."

    Core Concepts Demonstrated: GPIO Input/Output, Ultrasonic Pulse Timing (pulseIn), Signal Debouncing, PWM Servo Control, I2C Communication Protocol, Edge Processing, and Software Producer-Consumer Architecture.

📜 License & Author

Distributed under the MIT License.

Author: Nasiruddin

Project Link: https://github.com/nasiruddincore/Smart-Parking-Ultrasonic-Embedded-System
