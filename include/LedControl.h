

#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <Arduino.h>

class LedControl {
public:
   
    void begin(uint8_t ledPin = LED_BUILTIN);

    void turnOn();


    void turnOff();


    bool isOn() const;

private:
    uint8_t _ledPin;
    bool _state;
};

#endif
