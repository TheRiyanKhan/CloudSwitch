constexpr uint8_t RELAY_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
constexpr uint8_t RELAY_COUNT = sizeof(RELAY_PINS) / sizeof(RELAY_PINS[0]);
constexpr uint8_t RELAY_ON = LOW;
constexpr uint8_t RELAY_OFF = HIGH;

class RelayController {
public:
  void begin() {
    for (uint8_t i = 0; i < RELAY_COUNT; i++) {
      pinMode(RELAY_PINS[i], OUTPUT);
      digitalWrite(RELAY_PINS[i], RELAY_OFF);
    }
  }

  bool setRelay(uint8_t pin, bool enabled) {
    if (!isAllowedPin(pin)) {
      return false;
    }
    digitalWrite(pin, enabled ? RELAY_ON : RELAY_OFF);
    return true;
  }

  void allOff() {
    for (uint8_t i = 0; i < RELAY_COUNT; i++) {
      digitalWrite(RELAY_PINS[i], RELAY_OFF);
    }
  }

private:
  bool isAllowedPin(uint8_t pin) const {
    for (uint8_t i = 0; i < RELAY_COUNT; i++) {
      if (RELAY_PINS[i] == pin) {
        return true;
      }
    }
    return false;
  }
};

RelayController relays;

void processCommand(String command) {
  command.trim();
  if (command.length() == 0) {
    return;
  }

  Serial.print("RX:");
  Serial.println(command);

  String normalized = command;
  normalized.trim();
  normalized.toUpperCase();
  normalized.replace(" ", "_");

  if (normalized == "ALL_OFF" || normalized == "ALLOFF" || normalized == "OFF") {
    relays.allOff();
    Serial.println("OK:ALL_OFF");
    return;
  }

  // Expected command from ESP32: PIN:2:1 or PIN:2:0
  if (!normalized.startsWith("PIN:")) {
    Serial.println("ERR:UNKNOWN_COMMAND");
    return;
  }

  int firstSeparator = normalized.indexOf(':');
  int secondSeparator = normalized.indexOf(':', firstSeparator + 1);
  if (secondSeparator < 0) {
    Serial.println("ERR:BAD_FORMAT");
    return;
  }

  uint8_t pin = normalized.substring(firstSeparator + 1, secondSeparator).toInt();
  bool enabled = normalized.substring(secondSeparator + 1).toInt() == 1;

  if (relays.setRelay(pin, enabled)) {
    Serial.print("OK:PIN:");
    Serial.print(pin);
    Serial.print(":");
    Serial.println(enabled ? 1 : 0);
  } else {
    Serial.println("ERR:PIN_NOT_ALLOWED");
  }
}

void setup() {
  Serial.begin(9600);
  relays.begin();
  Serial.println("Arduino relay controller ready");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    processCommand(command);
  }
}
