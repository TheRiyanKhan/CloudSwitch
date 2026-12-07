#pragma once

#include <Arduino.h>
#include "preferences_manager.h"

class AuthManager {
public:
  explicit AuthManager(PreferencesManager &preferences) : prefs(preferences) {}

  bool login(const String &username, const String &password) const {
    return username == prefs.getUsername() && password == prefs.getPassword();
  }

  void changePassword(const String &newPassword) {
    prefs.setCredentials(prefs.getUsername(), newPassword);
  }

private:
  PreferencesManager &prefs;
};
