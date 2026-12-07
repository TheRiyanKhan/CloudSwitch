#pragma once

#include <Arduino.h>
#include <Preferences.h>

class PreferencesManager {
public:
  void begin();
  String getUsername() const;
  String getPassword() const;
  void setCredentials(const String &username, const String &password);
  String getDevicesJson() const;
  void setDevicesJson(const String &json);
  String getWiFiJson() const;
  void setWiFiJson(const String &json);

private:
  mutable Preferences prefs;
};
