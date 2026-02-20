

#include "LedControl.h"

void LedControl::begin(uint8_t ledPin) {
    _ledPin = ledPin;
    _state = false;
    pinMode(_ledPin, OUTPUT);
    digitalWrite(_ledPin, LOW);
}

void LedControl::turnOn() {
    digitalWrite(_ledPin, HIGH);
    _state = true;
}

void LedControl::turnOff() {
    digitalWrite(_ledPin, LOW);
    _state = false;
}

bool LedControl::isOn() const {
    return _state;
}
