# Smart Home Automation Setup and Testing Guide

Follow these steps in order.

## 1. Firebase Setup

1. Open Firebase Console and create a new project.
2. Create a Realtime Database.
3. Start in test mode for class demo, then use these demo rules:

```json
{
  "rules": {
    ".read": true,
    ".write": true
  }
}
```

4. Open the Realtime Database import option and import:

```text
firebase/firebase_structure.json
```

5. Go to Project settings and add a Web App.
6. Copy the Firebase config object.
7. Copy `web/firebase-config.example.js` to `web/firebase-config.js`.
8. Paste your config values inside `firebaseConfig`.

## 2. ESP32 Firebase Auth Setup

For the ESP32 firmware, use Firebase Authentication:

1. Open Firebase Console > Authentication.
2. Enable Email/Password sign-in.
3. Add this user, or choose your own:

```text
Email: esp32-demo@example.com
Password: YOUR_ESP32_USER_PASSWORD
```

4. Copy `esp32/config.example.h` to `esp32/config.h`.
5. Fill these values:

WiFi is configured as a list, so ESP32 tries each network until one connects:

```cpp
const WiFiCredential WIFI_NETWORKS[] = {
    {"R", "Imran9811@"},
    {"GALGOTIAS-ARUBA", "1234567@"},
    {"GU Auditorium-1", "1234567@"},
};
```

## 3. Upload Arduino UNO Code

1. Open Arduino IDE.
2. Open `arduino/arduino_main/arduino_main.ino`.
3. Select board: Arduino UNO.
4. Select the correct port.
5. Upload.
6. Open Serial Monitor at `9600`.
7. Test manually:

```text
PIN:2:1
PIN:2:0
ALL_OFF
```

Relay on D2 should turn ON, OFF, then all relays should turn OFF.

## 4. Upload ESP32 Code

Recommended method: PlatformIO.

1. Open the `esp32` folder in VS Code with PlatformIO installed.
2. Make sure `esp32/config.h` exists.
3. Build and upload.
4. Open Serial Monitor at `115200`.
5. Confirm you see an IP address and Firebase connection messages.

## 5. Hardware Wiring

ESP32 to Arduino UNO:

| ESP32 | Arduino UNO |
|---|---|
| GPIO17 TX2 | RX Pin 0 |
| GND | GND |

ESP32 status LEDs:

| ESP32 | LED |
|---|---|
| D5 / GPIO5 | Red status LED positive through resistor |
| D18 / GPIO18 | Green status LED positive through resistor |
| GND | Both LED negatives |

Red means the ESP32 is not connected to a WiFi network and the local setup/server mode is available. Green means the ESP32 is connected to the network.

Arduino UNO to 2-Channel Relay Module:

| Arduino UNO | Relay |
|---|---|
| D2 | IN1 |
| D3 | IN2 |
| 5V | VCC |
| GND | GND |

For future expansion, take Arduino pins D4-D11 to an external header outside the box.
See `docs/BOX_WIRING_PLAN.md`.

Important: disconnect ESP32 TX from Arduino RX while uploading code to the UNO, then reconnect it after upload.

## 6. Run Web Dashboard

Because the dashboard uses JavaScript modules, run it through a small local server.

From the project root:

```bash
cd web
python3 -m http.server 8080
```

Open:

```text
http://localhost:8080
```

Default login:

```text
Username: admin
Password: admin123
```

If login fails, confirm Realtime Database has this value:

```json
{
  "users": {
    "admin": {
      "password": "admin123"
    }
  }
}
```

Also confirm Realtime Database rules allow read/write during the demo.

## 7. End-to-End Test

1. Open the web dashboard.
2. Login.
3. Toggle Bedroom Light ON.
4. Check Firebase Realtime Database:
   - `/devices/device_1/state` should become `true`.
5. Check ESP32 Serial Monitor:
   - It should print a command like `UNO <= PIN:2:1`.
6. Check Arduino Serial Monitor or relay:
   - Relay connected to D2 should switch ON.
7. Toggle the device OFF:
   - Relay should switch OFF.

## 8. Voice Command Test

Use Chrome browser.

Try:

```text
turn on bedroom light
turn off fan
all lights off
```

## 9. Timer Test

1. Click Timer on any device.
2. Enter `1` minute.
3. Save.
4. The dashboard will switch the device OFF after 1 minute by updating Firebase.

## 10. Common Problems

Firebase config missing:
- Create `web/firebase-config.js` from the example file.

ESP32 cannot connect:
- Check WiFi name/password.
- Use 2.4 GHz WiFi, not 5 GHz.

Firebase permission denied:
- For demo, temporarily use open database rules.
- After demo, make rules stricter.

Arduino upload fails:
- Disconnect ESP32 GPIO17 from Arduino RX Pin 0 while uploading.

Relay works opposite:
- This project is now configured for common active-LOW relay modules.
- `PIN:2:1` turns relay ON.
- `PIN:2:0` turns relay OFF.
