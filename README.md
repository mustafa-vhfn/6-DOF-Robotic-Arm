# 6-DOF Robotic Arm

A personal project where I built a **6-DOF robotic arm** controlled via **joysticks** or a **web interface**. The arm combines **MG995** servos for the main joints and **MG90S** servos for the smaller joints, all powered by an external 5V 5A power supply.

---

## Features

- **6 Degrees of Freedom (6-DOF)**
- **Dual control modes**:
  - Joystick control
  - Web interface control via ESP8266
- **Independent power supply** for stable servo operation
- **Web server** interface using LittleFS to host HTML controls

---

## Hardware

- **Arduino Uno** – main controller for servos
- **ESP8266 (NodeMCU V3)** – hosts web server and communicates with Arduino via UART
- **Servos**:
  - J1, J2, J3: MG995 high-torque servos
  - J4, J5, J6: MG90S micro servos
- **Power supply**: 5V 5A external supply for all servos
- **Two analog joysticks** for manual control
- **LED indicators** for mode (green => joystick, red => web)
- **Toggle switch** switches between joystick and web control

---

## Software

This project uses **PlatformIO** for building and uploading the code. The project contains two main components:

1. **Arduino Code** (`main.cpp`):
   - Reads joystick input
   - Maps joystick values to servo angles with deadzone filtering
   - Receives servo commands from the ESP8266 via UART
   - Manages LEDs and mode switching

2. **ESP8266 Code** (`main.cpp`):
   - Connects to Wi-Fi and starts a web server
   - Hosts an HTML control page stored in LittleFS
   - Sends servo commands to Arduino (`J1:angle` format)

---

## Usage

1. **Setup Arduino:**
   - Wire the components as shown in “robotic_arm_circuit_diagram.png”
   - Upload `main.cpp` to Arduino 

2. **Setup ESP8266:**
   - Replace `YOUR_SSID` and `YOUR_PASSWORD` in the code with your Wi-Fi credentials
   - Upload the code to ESP8266
   - Ensure LittleFS contains `index.html` for the web interface

3. **Control the Arm:**
   - **Web mode:** Enable by flipping the TSS switch, then open the ESP8266 IP in a browser.
    Use the web interface to adjust individual servo angles.
   - **Joystick mode:** Enable by flipping the TSS switch.

---
