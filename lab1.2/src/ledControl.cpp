#include "ledControl.h"

void LedInit() {
    pinMode(GreenLedPin, OUTPUT);
    pinMode(RedLedPin, OUTPUT);
    LedTurnOff();
}

void LedShow(bool isGreen) {
    digitalWrite(GreenLedPin, isGreen ? HIGH : LOW);
    digitalWrite(RedLedPin, isGreen ? LOW : HIGH);
}

void LedTurnOff() {
    digitalWrite(GreenLedPin, LOW);
    digitalWrite(RedLedPin, LOW);
}
