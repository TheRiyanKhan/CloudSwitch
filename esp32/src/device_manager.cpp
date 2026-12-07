#include "device_manager.h"

bool DeviceManager::loadFromJson(const String &json) {
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, json);
  if (error || !doc.is<JsonObject>()) {
    return false;
  }

  deviceCount = 0;
  for (JsonPairConst pair : doc.as<JsonObjectConst>()) {
    if (deviceCount >= MAX_DEVICES) {
      break;
    }

    JsonObjectConst obj = pair.value().as<JsonObjectConst>();
    if (obj.isNull()) {
      Serial.print("Skipped non-object Firebase child: ");
      Serial.println(pair.key().c_str());
      continue;
    }

    Device device;
    device.fromJson(obj);
    if (device.id.length() == 0) {
      device.id = pair.key().c_str();
    }

    Serial.print("Parsed device ");
    Serial.print(device.id);
    Serial.print(" pin=");
    Serial.print(device.pin);
    Serial.print(" state=");
    Serial.println(device.state ? "ON" : "OFF");

    devices[deviceCount++] = device;
  }
  return true;
}

String DeviceManager::toJson() const {
  JsonDocument doc;
  JsonObject root = doc.to<JsonObject>();
  for (uint8_t i = 0; i < deviceCount; i++) {
    JsonObject obj = root[devices[i].id].to<JsonObject>();
    devices[i].toJson(obj);
  }
  String out;
  serializeJson(doc, out);
  return out;
}

void DeviceManager::applySchedules() {
  unsigned long nowMs = millis();
  for (uint8_t i = 0; i < deviceCount; i++) {
    if (devices[i].timerEndsAt > 0 && nowMs >= devices[i].timerEndsAt) {
      devices[i].state = false;
      devices[i].timerEndsAt = 0;
    }
  }
}

bool DeviceManager::updateState(const String &id, bool state) {
  Device *device = find(id);
  if (!device) {
    return false;
  }
  device->state = state;
  return true;
}

bool DeviceManager::addOrReplace(const Device &device) {
  Device *existing = find(device.id);
  if (existing) {
    *existing = device;
    return true;
  }
  if (deviceCount >= MAX_DEVICES) {
    return false;
  }
  devices[deviceCount++] = device;
  return true;
}

bool DeviceManager::remove(const String &id) {
  for (uint8_t i = 0; i < deviceCount; i++) {
    if (devices[i].id == id) {
      for (uint8_t j = i; j + 1 < deviceCount; j++) {
        devices[j] = devices[j + 1];
      }
      deviceCount--;
      return true;
    }
  }
  return false;
}

Device *DeviceManager::find(const String &id) {
  for (uint8_t i = 0; i < deviceCount; i++) {
    if (devices[i].id == id) {
      return &devices[i];
    }
  }
  return nullptr;
}

Device *DeviceManager::byIndex(uint8_t index) {
  if (index >= deviceCount) {
    return nullptr;
  }
  return &devices[index];
}
