#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <Arduino.h>

const int GreenLedPin = 11;
const int RedLedPin = 13;

void LedInit();
void LedShow(bool isGreen);
void LedTurnOff();

#endif
