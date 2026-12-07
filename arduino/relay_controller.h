#pragma once

#include <Arduino.h>

constexpr uint8_t RELAY_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
constexpr uint8_t RELAY_COUNT = sizeof(RELAY_PINS) / sizeof(RELAY_PINS[0]);

class RelayController {
public:
  void begin();
  bool setRelay(uint8_t pin, bool enabled);
  void allOff();
  bool isAllowedPin(uint8_t pin) const;
};
