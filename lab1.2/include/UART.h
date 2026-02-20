#ifndef UART_H
#define UART_H

#include <Arduino.h>

// UART initialization and utility functions
void UartInit(uint32_t baudRate = 9600);
bool UartAvailable();
char UartRead();
void UartWrite(char c);
void UartPrint(const char* str);
void UartPrintln(const char* str);

#endif
