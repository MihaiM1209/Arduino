

#ifndef SERIAL_HANDLER_H
#define SERIAL_HANDLER_H

#include <Arduino.h>

class SerialHandler {
public:
    
    void begin(unsigned long baudRate = 9600);

    
    String readLine();

    void print(const String& text);

    void println(const String& text);

    bool available() const;
};

#endif 
