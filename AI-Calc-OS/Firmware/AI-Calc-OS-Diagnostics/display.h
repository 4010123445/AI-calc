#pragma once

#include <Arduino.h>
#include <Wire.h>

// Requires the U8g2 library (install via Arduino Library Manager):
// Search for "U8g2" by olikraus.
#include <U8g2lib.h>
#include "config.h"
#include "diagnostics.h"

enum class OledPosition {
  Left,
  Right
};

class OledDisplay {
public:
  // If useHardwareI2C is true the display will be created using the HW I2C
  // constructor; otherwise a SW I2C constructor will be used with the
  // provided sda/scl pins. The TwoWire* parameter is used for detection
  // (and for the hw case it's expected to be &Wire or another TwoWire).
  OledDisplay(OledPosition position, uint8_t address, const char* label,
              TwoWire* twire = nullptr, bool useHardwareI2C = true,
              uint8_t sdaPin = 0, uint8_t sclPin = 0);
  bool detect();
  bool begin();
  bool runDiagnostic();
  bool showTestPattern();
  bool scanBus();
  bool showCenteredText(const char* text, int y = 32);
  void clearDisplay();
  void showMessage(const char* message);
  const char* label() const;
  bool isPresent() const;

private:
  void drawCenteredText(const char* text, int y);

  OledPosition position_;
  uint8_t address_;
  const char* label_;
  bool present_;
  TwoWire* twire_;
  bool useHardwareI2C_;
  uint8_t sdaPin_;
  uint8_t sclPin_;
  U8G2* u8g2Ptr_;
};

class DisplayManager {
public:
  DisplayManager();
  void begin();
  void configureDisplays(TwoWire* leftWire, TwoWire* rightWire);
  void registerDiagnostics(DiagnosticsManager& diagnostics);
  bool runI2CBusScan();
  bool runRightBusScan();
  bool runLeftDiagnostic();
  bool runRightDiagnostic();
  bool runLeftTestPattern();
  bool runRightTestPattern();
  bool showLeftText(const char* text, int y = 32);
  bool showRightText(const char* text, int y = 32);
  void clearBoth();

private:
  OledDisplay leftDisplay_;
  OledDisplay rightDisplay_;
};

extern DisplayManager displayManager;
