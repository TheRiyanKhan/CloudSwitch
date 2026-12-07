#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

constexpr uint8_t MAX_DEVICES = 10;

class Device {
public:
  String id;
  String name;
  String icon;
  String type;
  uint8_t pin = 255;
  bool state = false;
  uint64_t timerEndsAt = 0;
  String scheduleOn;
  String scheduleOff;

  Device() = default;

  Device(const String &deviceId, const String &deviceName, uint8_t relayPin)
      : id(deviceId), name(deviceName), pin(relayPin) {}

  virtual ~Device() = default;

  virtual String command() const {
    return "PIN:" + String(pin) + ":" + String(state ? 1 : 0);
  }

  void fromJson(const JsonObjectConst &obj) {
    id = obj["id"] | id;
    name = obj["name"] | name;
    icon = obj["icon"] | "power";
    type = obj["type"] | "generic";
    int parsedPin = obj["pin"] | 255;
    pin = static_cast<uint8_t>(parsedPin);
    state = obj["state"] | false;
    timerEndsAt = obj["timerEndsAt"] | 0ULL;
    scheduleOn = obj["scheduleOn"] | "";
    scheduleOff = obj["scheduleOff"] | "";
  }

  void toJson(JsonObject obj) const {
    obj["id"] = id;
    obj["name"] = name;
    obj["icon"] = icon;
    obj["type"] = type;
    obj["pin"] = pin;
    obj["state"] = state;
    obj["timerEndsAt"] = timerEndsAt;
    obj["scheduleOn"] = scheduleOn;
    obj["scheduleOff"] = scheduleOff;
  }
};

class LightDevice : public Device {
public:
  using Device::Device;
};

class FanDevice : public Device {
public:
  using Device::Device;
};

class DeviceManager {
public:
  bool loadFromJson(const String &json);
  String toJson() const;
  void applySchedules();
  bool updateState(const String &id, bool state);
  bool addOrReplace(const Device &device);
  bool remove(const String &id);
  Device *find(const String &id);
  Device *byIndex(uint8_t index);
  uint8_t count() const { return deviceCount; }

private:
  Device devices[MAX_DEVICES];
  uint8_t deviceCount = 0;
};
