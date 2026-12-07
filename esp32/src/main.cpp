#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include "../config.h"
#include "auth_manager.h"
#include "device_manager.h"
#include "firebase_manager.h"
#include "preferences_manager.h"
#include "web_server.h"

constexpr uint8_t ESP32_RX_FROM_UNO = 16;
constexpr uint8_t ESP32_TX_TO_UNO = 17;
constexpr unsigned long FIREBASE_POLL_MS = 1000;
constexpr unsigned long WIFI_RETRY_MS = 30000;
constexpr uint8_t MAX_WIFI_NETWORKS = 12;

PreferencesManager preferences;
DeviceManager devices;
FirebaseManager firebase;
AuthManager auth(preferences);
SmartHomeWebServer webServer(devices, firebase, auth, preferences);

unsigned long lastFirebasePoll = 0;
unsigned long lastStatusPrint = 0;
unsigned long lastWiFiRetry = 0;
String lastDeviceSnapshot;
bool firebaseStarted = false;
bool setupAccessPointStarted = false;
bool webServerStarted = false;

struct SavedWiFi {
  String ssid;
  String password;
};

void setStatusLeds(bool networkConnected) {
  digitalWrite(STATUS_LED_GREEN_PIN, networkConnected ? HIGH : LOW);
  digitalWrite(STATUS_LED_RED_PIN, networkConnected ? LOW : HIGH);
}

void initStatusLeds() {
  pinMode(STATUS_LED_GREEN_PIN, OUTPUT);
  pinMode(STATUS_LED_RED_PIN, OUTPUT);
  setStatusLeds(false);
}

uint8_t loadSavedWiFi(SavedWiFi networks[], uint8_t maxNetworks) {
  uint8_t count = 0;
  for (uint8_t i = 0; i < WIFI_NETWORK_COUNT && count < maxNetworks; i++) {
    networks[count++] = {WIFI_NETWORKS[i].ssid, WIFI_NETWORKS[i].password};
  }

  JsonDocument doc;
  if (!deserializeJson(doc, preferences.getWiFiJson()) && doc.is<JsonArray>()) {
    for (JsonObjectConst item : doc.as<JsonArrayConst>()) {
      if (count >= maxNetworks) {
        break;
      }
      String ssid = item["ssid"] | "";
      String password = item["password"] | "";
      ssid.trim();
      if (ssid.length() > 0 && password.length() > 0) {
        networks[count++] = {ssid, password};
      }
    }
  }
  return count;
}

int findBestAvailableWiFi(const SavedWiFi networks[], uint8_t networkCount) {
  Serial.println("Scanning nearby WiFi networks...");
  int scanCount = WiFi.scanNetworks();
  if (scanCount <= 0) {
    Serial.println("No WiFi networks found.");
    return -1;
  }

  int selectedIndex = -1;
  int selectedRssi = -1000;
  for (int scanned = 0; scanned < scanCount; scanned++) {
    String scannedSsid = WiFi.SSID(scanned);
    int scannedRssi = WiFi.RSSI(scanned);
    for (uint8_t saved = 0; saved < networkCount; saved++) {
      if (scannedSsid == networks[saved].ssid && scannedRssi > selectedRssi) {
        selectedIndex = saved;
        selectedRssi = scannedRssi;
      }
    }
  }
  WiFi.scanDelete();
  return selectedIndex;
}

bool connectWiFi() {
  WiFi.mode(setupAccessPointStarted ? WIFI_AP_STA : WIFI_STA);
  WiFi.setAutoReconnect(true);

  SavedWiFi networks[MAX_WIFI_NETWORKS];
  uint8_t networkCount = loadSavedWiFi(networks, MAX_WIFI_NETWORKS);
  int selectedIndex = findBestAvailableWiFi(networks, networkCount);
  if (selectedIndex < 0) {
    Serial.println("No saved WiFi is available nearby.");
    setStatusLeds(false);
    return false;
  }

  Serial.print("Connecting directly to available WiFi: ");
  Serial.println(networks[selectedIndex].ssid);
  WiFi.begin(networks[selectedIndex].ssid.c_str(), networks[selectedIndex].password.c_str());

  unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startedAt < 15000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Selected WiFi was found but connection failed.");
    WiFi.disconnect(false);
    setStatusLeds(false);
    return false;
  }

  if (setupAccessPointStarted) {
    WiFi.softAPdisconnect(true);
    setupAccessPointStarted = false;
  }

  setStatusLeds(true);
  Serial.print("Connected WiFi SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("ESP32 IP address: ");
  Serial.println(WiFi.localIP());
  return true;
}

void startSetupAccessPoint() {
  if (setupAccessPointStarted) {
    return;
  }
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP("CloudSwitch-Setup", "cloudswitch");
  setupAccessPointStarted = true;
  Serial.println("Setup WiFi started: CloudSwitch-Setup");
  Serial.println("Password: cloudswitch");
  Serial.print("Open WiFi setup page: http://");
  Serial.println(WiFi.softAPIP());
}

void startFirebaseIfReady() {
  if (firebaseStarted || WiFi.status() != WL_CONNECTED) {
    return;
  }
  firebase.begin();
  firebaseStarted = true;
}

void startWebServerIfNeeded() {
  if (webServerStarted) {
    return;
  }
  webServer.begin();
  webServerStarted = true;
  Serial.println("Local web server started.");
}

void sendRelayCommands() {
  Serial.print("Sending relay commands. Device count: ");
  Serial.println(devices.count());
  for (uint8_t i = 0; i < devices.count(); i++) {
    Device *device = devices.byIndex(i);
    if (!device) {
      Serial.println("Skipped null device.");
      continue;
    }
    if (device->pin == 255) {
      Serial.println("Skipped device without valid pin: " + device->id);
      continue;
    }
    Serial2.println(device->command());
    Serial.println("UNO <= " + device->command());
    delay(15);
  }
}

void syncDevicesFromFirebase() {
  if (millis() - lastFirebasePoll < FIREBASE_POLL_MS) {
    return;
  }
  lastFirebasePoll = millis();

  if (!firebase.ready()) {
    if (millis() - lastStatusPrint > 5000) {
      lastStatusPrint = millis();
      Serial.println("Waiting for Firebase authentication/connection...");
    }
    return;
  }

  String json;
  if (!firebase.getDevicesJson(json)) {
    return;
  }
  if (json == lastDeviceSnapshot) {
    return;
  }
  if (devices.loadFromJson(json)) {
    lastDeviceSnapshot = json;
    preferences.setDevicesJson(json);
    Serial.println("Firebase devices updated:");
    Serial.println(json);
    sendRelayCommands();
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, ESP32_RX_FROM_UNO, ESP32_TX_TO_UNO);
  initStatusLeds();

  preferences.begin();
  devices.loadFromJson(preferences.getDevicesJson());

  if (connectWiFi()) {
    startWebServerIfNeeded();
    startFirebaseIfReady();
  } else {
    startSetupAccessPoint();
    startWebServerIfNeeded();
  }

  Serial.println("Smart Home Automation System started.");
}

void loop() {
  setStatusLeds(WiFi.status() == WL_CONNECTED);
  if (webServerStarted) {
    webServer.handleClient();
  }
  if (WiFi.status() != WL_CONNECTED && millis() - lastWiFiRetry > WIFI_RETRY_MS) {
    lastWiFiRetry = millis();
    if (connectWiFi()) {
      startWebServerIfNeeded();
      startFirebaseIfReady();
    } else {
      startSetupAccessPoint();
      startWebServerIfNeeded();
    }
  }
  startFirebaseIfReady();
  syncDevicesFromFirebase();
  devices.applySchedules();
}
