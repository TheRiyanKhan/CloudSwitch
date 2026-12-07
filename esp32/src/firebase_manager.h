#pragma once

#include <Arduino.h>
#include <Firebase_ESP_Client.h>

class FirebaseManager {
public:
  void begin();
  bool ready();
  bool getDevicesJson(String &json);
  bool setDeviceState(const String &id, bool state);
  bool setDeviceTimer(const String &id, unsigned long timerEndsAt);

private:
  FirebaseData fbdo;
  FirebaseAuth auth;
  FirebaseConfig config;
};
