#include "KeypadController.h"
#include <Keypad.h>

static char keys[KeypadRows][KeypadCols] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

static byte rowPins[KeypadRows] = {9, 8, 7, 6};
static byte colPins[KeypadCols] = {5, 4, 3, 2};

static Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, KeypadRows, KeypadCols);

char KeypadGetKey() {
    return keypad.getKey();
}
