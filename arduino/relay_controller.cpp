#include "relay_controller.h"

constexpr uint8_t RELAY_ON = LOW;
constexpr uint8_t RELAY_OFF = HIGH;

void RelayController::begin() {
  for (uint8_t i = 0; i < RELAY_COUNT; i++) {
    pinMode(RELAY_PINS[i], OUTPUT);
    digitalWrite(RELAY_PINS[i], RELAY_OFF);
  }
}

bool RelayController::setRelay(uint8_t pin, bool enabled) {
  if (!isAllowedPin(pin)) {
    return false;
  }
  digitalWrite(pin, enabled ? RELAY_ON : RELAY_OFF);
  return true;
}

void RelayController::allOff() {
  for (uint8_t i = 0; i < RELAY_COUNT; i++) {
    digitalWrite(RELAY_PINS[i], RELAY_OFF);
  }
}

bool RelayController::isAllowedPin(uint8_t pin) const {
  for (uint8_t i = 0; i < RELAY_COUNT; i++) {
    if (RELAY_PINS[i] == pin) {
      return true;
    }
  }
  return false;
}
