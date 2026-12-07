#include "firebase_manager.h"
#include "../config.h"
#include "addons/TokenHelper.h"

void FirebaseManager::begin() {
  config.api_key = FIREBASE_API_KEY;
  config.database_url = FIREBASE_DATABASE_URL;
  config.token_status_callback = tokenStatusCallback;
  auth.user.email = FIREBASE_USER_EMAIL;
  auth.user.password = FIREBASE_USER_PASSWORD;
  Firebase.reconnectWiFi(true);
  Firebase.begin(&config, &auth);
  Serial.println("Firebase initialization started.");
}

bool FirebaseManager::ready() {
  return Firebase.ready();
}

bool FirebaseManager::getDevicesJson(String &json) {
  if (!ready()) {
    return false;
  }
  if (!Firebase.RTDB.getJSON(&fbdo, "/devices")) {
    Serial.println("Firebase read failed: " + fbdo.errorReason());
    return false;
  }
  FirebaseJson *payload = fbdo.to<FirebaseJson *>();
  payload->toString(json, false);
  return true;
}

bool FirebaseManager::setDeviceState(const String &id, bool state) {
  if (!ready()) {
    return false;
  }
  return Firebase.RTDB.setBool(&fbdo, "/devices/" + id + "/state", state);
}

bool FirebaseManager::setDeviceTimer(const String &id, unsigned long timerEndsAt) {
  if (!ready()) {
    return false;
  }
  return Firebase.RTDB.setInt(&fbdo, "/devices/" + id + "/timerEndsAt",
                              timerEndsAt);
}
