# ☁️ CloudSwitch — Smart Home Automation System
### ESP32 + Arduino UNO + Firebase IoT project

Control real home appliances from anywhere in the world: a web dashboard with login, voice commands and timers sends commands through Firebase to an ESP32, which drives relays through an Arduino UNO.

<p align="center">
  <img src="docs/images/prototype.jpg" alt="CloudSwitch working prototype: ESP32 and Arduino UNO on a breadboard wired to a 2-channel relay module" width="380">
  <br><em>Working prototype: ESP32 + Arduino UNO + 2-channel relay module</em>
</p>

## 🗺️ How it works

```mermaid
flowchart LR
    U["📱 User<br/>Phone / Laptop"] -->|"Tap, timer or voice"| D["🌐 Web Dashboard<br/>HTML · CSS · JS"]
    D -->|"Writes device state"| F[("☁️ Firebase<br/>Realtime Database")]
    F -->|"Live updates over WiFi"| E["📡 ESP32<br/>WiFi + cloud controller"]
    E -->|"Serial commands<br/>e.g. LIGHT_ON"| A["🔧 Arduino UNO<br/>Relay controller"]
    A -->|"GPIO signals"| R["⚡ Relay Module"]
    R --> L["💡 Appliances<br/>Light · Fan · TV · Socket"]
```

**Built with:** C++ (OOP) · ESP32 · Arduino UNO · Firebase Realtime Database · HTML/CSS/JavaScript · Web Speech API

---

## ✅ Current Project Status

This repository now contains a working classroom-demo implementation:

- ESP32 firmware in `esp32/`
- Arduino UNO relay firmware in `arduino/`
- Firebase-powered web dashboard in `web/`
- Realtime Database starter data in `firebase/`
- Setup and testing guide in `docs/SETUP_AND_TESTING.md`
- Compact box wiring plan in `docs/BOX_WIRING_PLAN.md`

Start here:

```text
docs/SETUP_AND_TESTING.md
docs/BOX_WIRING_PLAN.md
```

---

# 📌 Project Overview

This project is an advanced IoT-based Smart Home Automation System developed using:

- ESP32
- Arduino UNO
- Relay Module
- Firebase Realtime Database
- Web Technologies (HTML/CSS/JavaScript)
- Object-Oriented Programming (OOP) Concepts in C++

The system allows users to control home appliances such as:
- Lights
- Fans
- TV
- Sockets
- Other electrical devices

through:
- Mobile phone
- Browser dashboard
- Voice commands
- Internet from anywhere in the world

---

# 🎯 Main Objective

The main objective of this project is to create a smart, secure, scalable, and modern home automation platform using IoT and OOP concepts.

This project demonstrates:
- IoT communication
- WAN network communication
- Firebase cloud integration
- Web server handling
- Real-time device control
- Dynamic device management
- OOP implementation in Embedded Systems

---

# 🧠 Core Working Principle

The complete communication flow of the project is:

User → Firebase → ESP32 → Arduino UNO → Relay Module → Appliance

---

# ⚙️ System Architecture

## Step-by-Step Working

### 1. User Access
The user opens the dashboard on a mobile phone or laptop.

The dashboard can be accessed through:
- Local WiFi
- Internet (WAN Network)

---

### 2. Login Authentication
The user must enter:
- Username
- Password

Only authenticated users can access the dashboard.

---

### 3. Dashboard Interface
After successful login:
- All appliances are displayed
- Each device has:
  - Name
  - Icon
  - ON/OFF Toggle
  - Timer
  - Rename option
  - Delete option

---

### 4. Firebase Communication
When the user presses ON/OFF:
- The command is sent to Firebase Realtime Database.
- ESP32 continuously monitors Firebase.
- ESP32 reads updated values instantly.

---

### 5. ESP32 Processing
ESP32 acts as:
- WiFi controller
- Cloud communication manager
- Authentication handler
- Web server
- Command processor

After receiving data from Firebase:
- ESP32 sends serial commands to Arduino UNO.

Example:
LIGHT_ON
FAN_OFF

---

### 6. Arduino UNO Relay Control
Arduino UNO receives serial commands from ESP32.

Arduino:
- Decodes commands
- Controls relay pins
- Switches appliances ON/OFF

---

### 7. Relay Module
Relay module works as an electrical switch.

It isolates:
- Low voltage electronics
from
- High voltage AC appliances

---

# 🌐 WAN Network Concept

## What is WAN?

WAN = Wide Area Network

This means:
the system can be controlled from anywhere using the internet.

Example:
- User is in college
- Home light can still be controlled remotely

This is possible using:
- Firebase Cloud Database

---

# ☁️ Firebase Integration

## Why Firebase?

Firebase is used because:
- Real-time communication
- Cloud synchronization
- Internet accessibility
- Fast response
- Easy integration with ESP32

---

## Firebase Stores:
- Device status
- User credentials
- Device names
- Schedules
- Device configuration

---

# 📱 Mobile App Style Dashboard

The web dashboard is designed like a mobile application.

## Features:
- Dark Mode UI
- Smooth animations
- Responsive layout
- Floating Add Button
- Real-time updates
- Device cards
- Toggle animations

---

# 🎤 Voice Control System

The system supports voice commands using:
- JavaScript Speech Recognition API

Example commands:
- Turn on bedroom light
- Turn off fan
- All lights off

Voice → Text → Firebase → ESP32 → Arduino → Relay

---

# 🧩 Dynamic Device Management

Users can dynamically:
- Add devices
- Delete devices
- Rename devices

Maximum supported devices:
10

---

# 🔌 Pin Management System

When a GPIO pin is assigned:
- It becomes unavailable for other devices.
- Prevents duplicate pin assignment.

Example:
D7 already assigned → hidden from dropdown list.

---

# ⏰ Timer & Scheduler

Users can:
- Schedule ON/OFF time
- Set countdown timers

Example:
- Fan OFF after 30 minutes
- Light ON at 7:00 PM

---

# 🔐 Security Features

## Authentication
- Username/password login
- Password change option

## Future Security Possibilities
- OTP login
- Firebase Authentication
- Encryption

---

# 💾 Data Storage

ESP32 internal flash memory (Preferences Library) is used for:
- Saving devices
- Saving settings
- Saving credentials

No external EEPROM module is required.

---

# 🏗️ Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main IoT Controller |
| Arduino UNO | Relay Pin Controller |
| Relay Module | Appliance Switching |
| Firebase | Cloud Communication |
| Mobile Phone | User Control Interface |
| WiFi Network | Internet Connectivity |

---

# 🔌 Hardware Connections

## ESP32 ↔ Arduino UNO

| ESP32 | Arduino UNO |
|---|---|
| GPIO17 (TX) | RX (Pin 0) |
| GND | GND |

---

## Relay Module ↔ Arduino UNO

| Relay Module | Arduino UNO |
|---|---|
| IN1 | D2 |
| IN2 | D3 |
| IN3 | D4 |
| IN4 | D5 |
| ... | ... |

---

# 📂 Project Folder Structure

smart-home-automation/
│
├── esp32/
│   ├── platformio.ini
│   ├── config.example.h
│   └── src/
│       ├── main.cpp
│       ├── firebase_manager.h
│       ├── firebase_manager.cpp
│       ├── web_server.h
│       ├── web_server.cpp
│       ├── auth_manager.h
│       ├── device_manager.h
│       ├── device_manager.cpp
│       ├── preferences_manager.h
│       └── preferences_manager.cpp
│
├── arduino/
│   ├── relay_controller.cpp
│   ├── relay_controller.h
│   └── arduino_main/
│       └── arduino_main.ino
│
├── web/
│   ├── index.html
│   ├── style.css
│   ├── app.js
│   ├── firebase-config.example.js
│   └── icons/
│
├── firebase/
│   └── firebase_structure.json
│
├── docs/
│   └── SETUP_AND_TESTING.md
│
└── Readme.md

---

# 🧠 OOP Concepts Used in Project

This project is specially designed for OOPs in C++ subject.

The following OOP concepts are implemented:

---

# 1. Class

Classes are used to represent:
- Devices
- Users
- Relay controllers
- Firebase managers
- Web servers

Example:
class Device
{
};

---

# 2. Object

Objects are created from classes.

Example:
Device light;
Device fan;

---

# 3. Encapsulation

Data and functions are combined inside classes.

Example:
- Device name
- Device pin
- Device status

all are stored privately inside classes.

Only public methods can access them.

---

# 4. Abstraction

Complex internal logic is hidden.

Example:
The user only presses:
turnOn()

without knowing:
- relay switching logic
- Firebase logic
- serial communication

---

# 5. Inheritance

Base class:
Device

Derived classes:
- LightDevice
- FanDevice
- TVDevice

Example:
class LightDevice : public Device
{
};

This reduces code duplication.

---

# 6. Polymorphism

Same function behaves differently for different devices.

Example:
virtual void operate();

Light device:
- turns light ON

Fan device:
- controls fan relay

---

# 7. Function Overloading

Same function name with different parameters.

Example:
addDevice(name);
addDevice(name, pin);

---

# 8. Constructor

Used for automatic initialization.

Example:
Device("Bedroom Light", 7);

---

# 9. Destructor

Used for cleanup when object is removed.

Example:
~Device();

---

# 10. Dynamic Memory Allocation

Used for:
- Dynamic device creation
- Runtime device management

Example:
Device* newDevice = new LightDevice();

---

# 🧪 Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core Programming |
| OOP | Software Design |
| Firebase | Cloud Backend |
| HTML/CSS/JS | Dashboard UI |
| AJAX | Real-time updates |
| ESP32 WiFi | Networking |
| Arduino IDE | Development |
| Serial Communication | ESP32 ↔ Arduino |

---

# 🚀 Features List

## Completed / Planned Features

✅ Login Authentication  
✅ Password Change  
✅ Dark Mode UI  
✅ Mobile App Style Dashboard  
✅ Dynamic Device Add  
✅ Rename Device  
✅ Delete Device  
✅ Device Icons  
✅ Real-time Toggle Animation  
✅ Timer/Scheduler  
✅ Firebase Integration  
✅ Internet Control  
✅ Voice Control  
✅ Relay Automation  
✅ OOP-Based Architecture  
✅ WAN Network Communication  

---

# 🔮 Future Enhancements

- Google Assistant Integration
- AI Automation
- Energy Monitoring
- Mobile App
- OTA Updates
- Sensor Integration
- Face Recognition Login

---

# 📖 Educational Concepts Covered

This project demonstrates:
- IoT
- Cloud Computing
- Embedded Systems
- OOP in C++
- Web Development
- Real-time Communication
- WAN Networking
- Firebase Integration

---

# 🏁 Conclusion

This Smart Home Automation System is a complete IoT + OOP based project that combines:
- Embedded systems
- Cloud communication
- Real-time automation
- Modern UI design
- Object-oriented programming

The project is scalable, secure, modern, and suitable for:
- College projects
- OOP practical implementation
- IoT demonstrations
- Smart home research
