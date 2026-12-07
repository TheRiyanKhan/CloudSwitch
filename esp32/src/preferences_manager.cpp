#include "preferences_manager.h"
#include "../config.h"

void PreferencesManager::begin() {
  prefs.begin("smart-home", false);
  if (!prefs.isKey("username")) {
    setCredentials(DEFAULT_ADMIN_USERNAME, DEFAULT_ADMIN_PASSWORD);
  }
}

String PreferencesManager::getUsername() const {
  return prefs.getString("username", DEFAULT_ADMIN_USERNAME);
}

String PreferencesManager::getPassword() const {
  return prefs.getString("password", DEFAULT_ADMIN_PASSWORD);
}

void PreferencesManager::setCredentials(const String &username,
                                        const String &password) {
  prefs.putString("username", username);
  prefs.putString("password", password);
}

String PreferencesManager::getDevicesJson() const {
  return prefs.getString("devices", "{}");
}

void PreferencesManager::setDevicesJson(const String &json) {
  prefs.putString("devices", json);
}

String PreferencesManager::getWiFiJson() const {
  if (!prefs.isKey("wifi")) {
    return "[]";
  }
  return prefs.getString("wifi", "[]");
}

void PreferencesManager::setWiFiJson(const String &json) {
  prefs.putString("wifi", json);
}
