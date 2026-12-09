ESP32 Wi-Fi Smart Home Automation System

Rajan Robotics | ESP32 Project 13

Overview

This project demonstrates a simple Wi-Fi-based home automation prototype using an ESP32 DevKit V1 and a two-channel relay module.

The ESP32 hosts a local web dashboard that allows users to control two independent electrical loads through a smartphone or computer.

For the initial demonstration, low-voltage DC loads such as LEDs can be used instead of household appliances.

The ESP32 operates as a Wi-Fi Access Point, so no external internet connection is required.

Features

- Two independent relay-controlled outputs
- Smartphone-based ON/OFF control
- Live load status monitoring
- Local Wi-Fi web dashboard
- ESP32 Access Point
- No internet connection required
- Simple HTML dashboard

Components Required

Component| Quantity
ESP32 DevKit V1| 1
Two-channel 5V relay module| 1
LEDs for demonstration| 2
220Ω resistors| 2
Suitable external supply| 1
Breadboard and jumper wires| As required

Circuit Connections

ESP32 to Relay Module

Relay Pin| ESP32 Connection
IN1| GPIO 23
IN2| GPIO 22
VCC| Suitable 5V supply
GND| GND

Ensure the relay input is compatible with ESP32 3.3V logic. Connect the grounds appropriately for the relay module and ESP32 power arrangement.

Load Connections

For each low-voltage demonstration load:

- External supply positive → Relay COM
- Relay NO → Load positive
- Load negative → External supply negative

The relay's NO contact keeps the load OFF when the relay is inactive.

Check the relay contact ratings and the load's voltage and current requirements.

Wi-Fi Configuration

Parameter| Value
Wi-Fi SSID| Rajan_Robotics
Password| RR123456
ESP32 IP Address| 192.168.4.1
Dashboard URL| http://192.168.4.1

Working Principle

1. ESP32 creates a Wi-Fi Access Point.
2. A smartphone connects to the ESP32 network.
3. The user opens the web dashboard.
4. The user selects ON or OFF for either load.
5. ESP32 receives the web command.
6. The corresponding relay is activated or deactivated.
7. The dashboard displays the current output status.

Arduino IDE Setup

1. Install the ESP32 board package.
2. Select ESP32 Dev Module.
3. Connect ESP32 to the computer.
4. Open "ESP32_Home_Automation.ino".
5. Select the correct COM port.
6. Upload the sketch.
7. Open Serial Monitor at 115200 baud.

No additional Arduino libraries are required.

How to Use

1. Assemble the ESP32 and relay circuit.
2. Connect low-voltage demonstration loads.
3. Upload the Arduino program.
4. Connect your smartphone to "Rajan_Robotics".
5. Enter password "RR123456".
6. Open "http://192.168.4.1".
7. Control Load 1 and Load 2 independently.

Applications

- Smart home automation demonstrations
- Wireless light control prototypes
- IoT-based appliance control learning
- Embedded systems training
- Student electronics projects

Learning Outcomes

- ESP32 GPIO control
- Relay interfacing
- Wi-Fi Access Point configuration
- Web server development
- HTML and JavaScript basics
- HTTP request handling
- IoT-based wireless control

Future Improvements

- Add voice control
- Add three or four relay channels
- Add timer-based switching
- Add scheduled automation
- Add OLED status display
- Add energy monitoring

Safety Precautions

- Start with low-voltage DC loads only.
- Never connect exposed mains wiring on a breadboard.
- Household AC appliance control requires a properly enclosed, mains-rated design installed by a qualified electrician.
- Use a suitable external power supply for the relay and loads.
- Verify relay logic and ratings before connecting any load.

Project Information

Project: ESP32 Project 13
Developed by: Rajan Robotics
Category: ESP32 | IoT | Home Automation
Hardware: ESP32 DevKit V1 + 2-Channel Relay

![ESP32 Smart Home Automation](ESP32_Smart_Home_Automation.png)

Vision to Reality – Rajan Robotics
