

#include <Arduino.h>
#include "LedControl.h"
#include "SerialHandler.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

LedControl ledOnArduino;
LedControl ledOnBoard;
SerialHandler serialHandler;

void setup() {
    serialHandler.begin(9600);
    ledOnArduino.begin(LED_BUILTIN);   
    ledOnBoard.begin(8);              


    printf("Lab 1.1 - Serial STDIO\n");
    printf("Commands: led on | led off | led blink\n");
    printf("Ready.\n");
}

void loop() {
    
    if (Serial.available() > 0) {
        char command[20]; 
        
        
        int result = scanf("%19s", command);
        
        if (result == 1) {  
            for (int i = 0; command[i]; i++) {
                command[i] = tolower(command[i]);
            }
            
            if (strcmp(command, "led") == 0) {
                char action[10];
                if (scanf("%9s", action) == 1) {
                    for (int i = 0; action[i]; i++) {
                        action[i] = tolower(action[i]);
                    }
                    
                    if (strcmp(action, "on") == 0) {
                        ledOnArduino.turnOn();
                        ledOnBoard.turnOn();
                        printf("OK: LED is ON\n");
                    } else if (strcmp(action, "off") == 0) {
                        ledOnArduino.turnOff();
                        ledOnBoard.turnOff();
                        printf("OK: LED is OFF\n");
                    } else if (strcmp(action, "blink") == 0) {
                        printf("OK: LED blinking (send 'led off' to stop)\n");
                        unsigned long lastBlinkTime = 0;
                        bool ledState = false;
                        const unsigned long blinkInterval = 500;
                        
                        while (true) {
                            if (Serial.available() > 0) {
                                char newCommand[20];
                                char newAction[10];
                                
                                if (scanf("%19s", newCommand) == 1) {
                                    for (int i = 0; newCommand[i]; i++) {
                                        newCommand[i] = tolower(newCommand[i]);
                                    }
                                    
                                    if (strcmp(newCommand, "led") == 0) {
                                        if (scanf("%9s", newAction) == 1) {
                                            for (int i = 0; newAction[i]; i++) {
                                                newAction[i] = tolower(newAction[i]);
                                            }
                                            
                                            if (strcmp(newAction, "on") == 0) {
                                                ledOnArduino.turnOn();
                                                ledOnBoard.turnOn();
                                                printf("OK: LED is ON\n");
                                                break;
                                            } else if (strcmp(newAction, "off") == 0) {
                                                ledOnArduino.turnOff();
                                                ledOnBoard.turnOff();
                                                printf("OK: LED is OFF\n");
                                                break;
                                            } else if (strcmp(newAction, "blink") == 0) {
                                                lastBlinkTime = 0;
                                                ledState = false;
                                                printf("OK: LED blinking\n");
                                            } else {
                                                printf("Unknown command. Use: led on | led off | led blink\n");
                                                break;
                                            }
                                        }
                                    } else {
                                        while (Serial.available() > 0 && Serial.read() != '\n');
                                        printf("Unknown command. Use: led on | led off | led blink\n");
                                        break;
                                    }
                                }
                            }
                            
                            unsigned long currentTime = millis();
                            if (currentTime - lastBlinkTime >= blinkInterval) {
                                ledState = !ledState;
                                if (ledState) {
                                    ledOnArduino.turnOn();
                                    ledOnBoard.turnOn();
                                } else {
                                    ledOnArduino.turnOff();
                                    ledOnBoard.turnOff();
                                }
                                lastBlinkTime = currentTime;
                            }
                            
                            delay(10);
                        }
                    } else {
                        printf("Unknown command. Use: led on | led off | led blink\n");
                    }
                }
            } else {
                while (Serial.available() > 0 && Serial.read() != '\n');
                printf("Unknown command. Use: led on | led off | led blink\n");
            }
        }
    }
}
