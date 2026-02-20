#ifndef LCD_IO_H
#define LCD_IO_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

const int LcdI2cAddress = 0x27;
const int LcdCols = 16;
const int LcdRows = 2;

void LcdInit();
void LcdClear();

// Used by printf() redirection
void LcdStdioWrite(char c);

#endif
