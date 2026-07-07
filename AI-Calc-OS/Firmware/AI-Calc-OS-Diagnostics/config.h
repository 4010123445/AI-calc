#pragma once

#include <Arduino.h>

// Serial settings
constexpr int BAUD_RATE = 115200;

// I2C bus configuration for ESP32
constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;
constexpr uint32_t I2C_FREQUENCY = 400000;
// Secondary I2C for right OLED (separate bus since both OLEDs use 0x3C)
constexpr int RIGHT_SDA_PIN = 18;
constexpr int RIGHT_SCL_PIN = 19;

// OLED display settings
// Both physical SH1106 modules use the same 7-bit address (0x3C).
// They are placed on separate I2C buses, so keep the same address for both.
constexpr uint8_t LEFT_OLED_I2C_ADDRESS = 0x3C;
constexpr uint8_t RIGHT_OLED_I2C_ADDRESS = 0x3C;
constexpr int OLED_RESET_PIN = -1; // No reset pin used for I2C SH1106 modules
constexpr unsigned long STARTUP_SPLASH_MS = 500ul;

// Display dimensions
constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 64;

// Diagnostic framework limits
constexpr uint8_t MAX_DIAGNOSTIC_TESTS = 12;
