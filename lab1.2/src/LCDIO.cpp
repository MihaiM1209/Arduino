#include "LCDIO.h"

static LiquidCrystal_I2C lcd(LcdI2cAddress, LcdCols, LcdRows);
static uint8_t curCol = 0;
static uint8_t curRow = 0;

void LcdInit() {
  lcd.init();
  lcd.backlight();
  LcdClear();
}

void LcdClear() {
  lcd.clear();
  delay(10);
  curCol = 0;
  curRow = 0;
  lcd.setCursor(0, 0);
}

void LcdStdioWrite(char c) {
  if (c == '\f') {          // clear screen
    LcdClear();
    return;
  }
  if (c == '\r') {          // column 0, same row
    curCol = 0;
    lcd.setCursor(curCol, curRow);
    return;
  }
  if (c == '\n') {          // next row
    curRow = (curRow + 1) % LcdRows;
    curCol = 0;
    lcd.setCursor(curCol, curRow);
    return;
  }

  lcd.write((uint8_t)c);
  curCol++;

  if (curCol >= LcdCols) {  // simple wrap
    curCol = 0;
    curRow = (curRow + 1) % LcdRows;
    lcd.setCursor(curCol, curRow);
  }
}
