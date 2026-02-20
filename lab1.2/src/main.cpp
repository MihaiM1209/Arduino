#include <Arduino.h>
#include <stdio.h>
#include <string.h>

#include "ledControl.h"
#include "KeypadController.h"
#include "LCDIO.h"
#include "StdioBridge.h"
#include "UART.h"

static const char CorrectPassword[] = "1234";
static const int PasswordLength = 4;
static const int ResultDisplayTime = 3000;

static void ShowPrompt() {
  printf("\fEnter Password:\nCode: ");
  Serial.println("=================================");
  Serial.println("System Ready - Waiting for input");
  Serial.println("=================================");
}

static void ReadPassword(char *out4) {
  memset(out4, 0, PasswordLength + 1);
  int idx = 0;

  ShowPrompt();

  while (1) {
    char k = 0;
    if (scanf(" %c", &k) != 1) continue;

    // Log key press to serial
    Serial.print("Key pressed: ");
    Serial.println(k);

    if (k == '*') {
      idx = 0;
      memset(out4, 0, PasswordLength + 1);
      LedTurnOff();
      Serial.println(">>> Input cleared - Reset password entry");
      ShowPrompt();
      continue;
    }

    if (k == '#') {
      if (idx == PasswordLength) {
        Serial.println(">>> Confirmation key pressed - Verifying password...");
        return; // already null-terminated by memset
      } else {
        printf("\nNeed 4 digits");
        Serial.print(">>> Error: Only ");
        Serial.print(idx);
        Serial.println(" digits entered. Need 4 digits.");
        delay(1000);
        idx = 0;
        memset(out4, 0, PasswordLength + 1);
        ShowPrompt();
        continue;
      }
    }

    if (k >= '0' && k <= '9') {
      if (idx < PasswordLength) {
        out4[idx++] = k;
        printf("*");
        Serial.print(">>> Digit entered (");
        Serial.print(idx);
        Serial.println("/4)");
      }
    } else {
      Serial.print(">>> Invalid key ignored: ");
      Serial.println(k);
    }
  }
}

void setup() {
  // Initialize UART communication
  UartInit(9600);
  
  Serial.println("\n\n");
  Serial.println("====================================");
  Serial.println("  PASSWORD VERIFICATION SYSTEM");
  Serial.println("====================================");
  Serial.println("Hardware: Arduino Uno");
  Serial.println("System: 4-Digit Keypad Security");
  Serial.println("Correct Password: 1234");
  Serial.println("====================================");
  Serial.println("Initializing components...");
  
  LedInit();
  Serial.println("[OK] LED indicators initialized");
  
  LcdInit();
  Serial.println("[OK] LCD display initialized");

  // Redirect stdio: scanf <- keypad, printf -> LCD
  StdioBridgeInit();
  Serial.println("[OK] Stdio bridge initialized");
  Serial.println("====================================");
  Serial.println("System initialization complete!");
  Serial.println();

  ShowPrompt();
}

void loop() {
  char entered[PasswordLength + 1];
  ReadPassword(entered);

  bool ok = (strcmp(entered, CorrectPassword) == 0);

  // Log verification result
  Serial.println();
  Serial.println("--- VERIFICATION RESULT ---");
  Serial.print("Entered code: ");
  Serial.println(entered);
  Serial.print("Expected code: ");
  Serial.println(CorrectPassword);
  Serial.print("Result: ");
  
  if (ok) {
    Serial.println("✓ ACCESS GRANTED");
    Serial.println("Status: Password matches - Green LED ON");
  } else {
    Serial.println("✗ ACCESS DENIED");
    Serial.println("Status: Password mismatch - Red LED ON");
  }
  Serial.println("---------------------------");
  Serial.println();

  printf("\f%s\n%s",
         ok ? "Access Granted!" : "Access Denied!",
         ok ? "Password OK" : "Wrong Password");

  LedShow(ok);
  delay(ResultDisplayTime);

  LedTurnOff();
  Serial.println(">>> LEDs turned off - Resetting system");
  Serial.println();
  ShowPrompt();
}