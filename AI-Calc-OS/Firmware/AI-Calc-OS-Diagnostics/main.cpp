#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "diagnostics.h"
#include "display.h"
#include "boot.h"

void startupSplash() {
  Serial.println();
  Serial.println(F("================================="));
  Serial.println(F("AI-Calc OS Diagnostics"));
  Serial.print(F("Build: "));
  Serial.println(F("ESP32-D0WD-V3"));
  Serial.println(F("================================="));
  delay(STARTUP_SPLASH_MS);
}

void setup() {
  Serial.begin(BAUD_RATE);
  while (!Serial && millis() < 2000) {
    delay(10);
  }

  Wire.begin(SDA_PIN, SCL_PIN, I2C_FREQUENCY);
  // Initialize secondary TwoWire for the right OLED on different pins
  static TwoWire I2C_RIGHT = TwoWire(1);
  I2C_RIGHT.begin(RIGHT_SDA_PIN, RIGHT_SCL_PIN, I2C_FREQUENCY);
  Serial.print(F("Initialized right I2C on SDA=")); Serial.print(RIGHT_SDA_PIN);
  Serial.print(F(" SCL=")); Serial.println(RIGHT_SCL_PIN);
  startupSplash();

  // Provide display manager with bus pointers before starting the boot flow
  displayManager.configureDisplays(&Wire, &I2C_RIGHT);
  displayManager.begin();
  bootManager.runStartupAnimation(displayManager);
  bootManager.showMainInterface(displayManager);
}

void loop() {
  diagnostics.loop();
}
