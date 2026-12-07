#pragma once

// Copy this file to config.h and fill your own values.

struct WiFiCredential {
  const char *ssid;
  const char *password;
};

const WiFiCredential WIFI_NETWORKS[] = {
    {"YOUR_WIFI_NAME_1", "YOUR_WIFI_PASSWORD_1"},
    {"YOUR_WIFI_NAME_2", "YOUR_WIFI_PASSWORD_2"},
    {"YOUR_WIFI_NAME_3", "YOUR_WIFI_PASSWORD_3"},
    {"YOUR_WIFI_NAME_4", "YOUR_WIFI_PASSWORD_4"},
};

const uint8_t WIFI_NETWORK_COUNT = sizeof(WIFI_NETWORKS) / sizeof(WIFI_NETWORKS[0]);

// Firebase Realtime Database URL, for example:
// https://smart-home-demo-default-rtdb.asia-southeast1.firebasedatabase.app/
#define FIREBASE_DATABASE_URL "YOUR_DATABASE_URL"

// Firebase Web API key from Project settings > General > Web API Key.
#define FIREBASE_API_KEY "YOUR_FIREBASE_WEB_API_KEY"

// Create this user in Firebase Authentication or use anonymous auth.
// For simplest classroom demo, enable Email/Password and create this account.
#define FIREBASE_USER_EMAIL "esp32-demo@example.com"
#define FIREBASE_USER_PASSWORD "esp32password"

// Local dashboard login stored on ESP32 Preferences.
#define DEFAULT_ADMIN_USERNAME "admin"
#define DEFAULT_ADMIN_PASSWORD "admin123"

// Status LEDs. Red turns ON when ESP32 is not connected; green turns ON when connected.
#define STATUS_LED_RED_PIN 5
#define STATUS_LED_GREEN_PIN 18
