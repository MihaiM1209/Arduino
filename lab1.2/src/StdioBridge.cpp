#include "StdioBridge.h"

#if defined(ARDUINO_ARCH_AVR)

#include <stdio.h>
#include <Keypad.h>   // NO_KEY
#include "KeypadController.h"
#include "LCDIO.h"

static int lcd_putchar(char c, FILE *stream) {
  (void)stream;
  LcdStdioWrite(c);
  return 0;
}

static int keypad_getchar(FILE *stream) {
  (void)stream;

  char k;
  do {
    k = KeypadGetKey();
    if (k == NO_KEY) delay(10);
  } while (k == NO_KEY);

  return (int)k;
}

static FILE lcd_stdout;
static FILE keypad_stdin;

void StdioBridgeInit() {
  fdev_setup_stream(&lcd_stdout, lcd_putchar, NULL, _FDEV_SETUP_WRITE);
  fdev_setup_stream(&keypad_stdin, NULL, keypad_getchar, _FDEV_SETUP_READ);

  stdout = &lcd_stdout;
  stdin  = &keypad_stdin;
}

#else

void StdioBridgeInit() {}

#endif
