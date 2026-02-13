

#include "SerialHandler.h"
#include <stdio.h>

static FILE uartout = { 0 };
static FILE uartin = { 0 };


static int uart_putchar(char c, FILE *stream) {
    if (c == '\n') {
        Serial.write('\r');  
    }
    Serial.write(c);
    return 0;
}


static int uart_getchar(FILE *stream) {
    while (Serial.available() == 0) {
    }
    return Serial.read();
}

void SerialHandler::begin(unsigned long baudRate) {
    Serial.begin(baudRate);
    
    fdev_setup_stream(&uartout, uart_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &uartout;
    
    fdev_setup_stream(&uartin, NULL, uart_getchar, _FDEV_SETUP_READ);
    stdin = &uartin;
}

String SerialHandler::readLine() {
    if (Serial.available() <= 0) {
        return "";
    }
    String line = Serial.readStringUntil('\n');
    line.trim();
    return line;
}

void SerialHandler::print(const String& text) {
    printf("%s", text.c_str());  
}

void SerialHandler::println(const String& text) {
    printf("%s\n", text.c_str());  
}

bool SerialHandler::available() const {
    return Serial.available() > 0;
}
