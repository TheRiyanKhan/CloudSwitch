#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include "auth_manager.h"
#include "device_manager.h"
#include "firebase_manager.h"
#include "preferences_manager.h"

class SmartHomeWebServer {
public:
  SmartHomeWebServer(DeviceManager &devices, FirebaseManager &firebase,
                     AuthManager &auth, PreferencesManager &preferences);
  void begin();
  void handleClient();

private:
  WebServer server;
  DeviceManager &deviceManager;
  FirebaseManager &firebaseManager;
  AuthManager &authManager;
  PreferencesManager &preferencesManager;

  void routes();
  void sendCors();
  void handleRoot();
  void handleLogin();
  void handleDevices();
  void handleToggle();
  void handlePassword();
  void handleWiFiPage();
  void handleWiFiList();
  void handleWiFiAdd();
};
