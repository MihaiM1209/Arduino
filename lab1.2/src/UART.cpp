#include "UART.h"

void UartInit(uint32_t baudRate) {
  Serial.begin(baudRate);
  while (!Serial && millis() < 3000); // Wait for serial or timeout after 3s
}

bool UartAvailable() {
  return Serial.available() > 0;
}

char UartRead() {
  return Serial.read();
}

void UartWrite(char c) {
  Serial.write(c);
}

void UartPrint(const char* str) {
  Serial.print(str);
}

void UartPrintln(const char* str) {
  Serial.println(str);
}
