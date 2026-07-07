#include "display.h"
#include "config.h"

DisplayManager displayManager;

static bool runI2CBusScanDiagnostic() {
  return displayManager.runI2CBusScan();
}

static bool runLeftOledDiagnostic() {
  return displayManager.runLeftDiagnostic();
}

static bool runRightOledDiagnostic() {
  return displayManager.runRightDiagnostic();
}

static bool runLeftOledTestPattern() {
  return displayManager.runLeftTestPattern();
}

static bool runRightOledTestPattern() {
  return displayManager.runRightTestPattern();
}

static bool runRightBusScanDiagnostic() {
  return displayManager.runRightBusScan();
}

OledDisplay::OledDisplay(OledPosition position, uint8_t address, const char* label,
                         TwoWire* twire, bool useHardwareI2C, uint8_t sdaPin, uint8_t sclPin)
  : position_(position),
    address_(address),
    label_(label),
    present_(false),
    twire_(twire),
    useHardwareI2C_(useHardwareI2C),
    sdaPin_(sdaPin),
    sclPin_(sclPin),
    u8g2Ptr_(nullptr) {
}

bool OledDisplay::detect() {
  TwoWire* bus = twire_ ? twire_ : &Wire;
  bus->beginTransmission(address_);
  const int result = bus->endTransmission();
  return result == 0;
}

bool OledDisplay::begin() {
  // Instantiate the appropriate u8g2 backend (HW or SW) on first use.
  if (!u8g2Ptr_) {
    Serial.print(label_);
    Serial.print(F(" creating U8g2 instance (useHardwareI2C="));
    Serial.print(useHardwareI2C_ ? F("true") : F("false"));
    Serial.println(F(")"));

    if (useHardwareI2C_) {
      // Use the HW I2C constructor and specify clock/data pins so the
      // library initializes the bus on those pins.
      u8g2Ptr_ = new U8G2_SH1106_128X64_NONAME_F_HW_I2C(U8G2_R0, /* reset=*/ OLED_RESET_PIN, sclPin_, sdaPin_);
    } else {
      // SW I2C constructor expects (rotation, clock, data, reset)
      u8g2Ptr_ = new U8G2_SH1106_128X64_NONAME_F_SW_I2C(U8G2_R0, sclPin_, sdaPin_, /* reset=*/ OLED_RESET_PIN);
    }
  }

  if (useHardwareI2C_) {
    present_ = detect();
    if (!present_) {
      Serial.print(label_);
      Serial.print(F(" not detected at 0x"));
      Serial.println(address_, HEX);
      return false;
    }
  }

  const uint8_t u8g2Address = address_ << 1;
  Serial.print(label_);
  Serial.print(F(" setting U8g2 I2C address to 0x"));
  Serial.println(u8g2Address, HEX);
  u8g2Ptr_->setI2CAddress(u8g2Address);

  Serial.print(label_);
  Serial.println(F(" calling begin()"));
  bool success = false;
  const int maxAttempts = useHardwareI2C_ ? 1 : 3;
  for (int attempt = 1; attempt <= maxAttempts; ++attempt) {
    Serial.print(label_);
    Serial.print(F(" begin() attempt "));
    Serial.println(attempt);
    success = u8g2Ptr_->begin();
    if (success) break;
    delay(50);
  }

  if (success) {
    present_ = true;
    Serial.print(label_);
    Serial.println(F(" begin() succeeded"));
  } else {
    present_ = false;
    Serial.print(label_);
    Serial.println(F(" begin() failed"));
  }

  return success;
}

bool OledDisplay::runDiagnostic() {
  Serial.print(F("Detecting "));
  Serial.print(label_);
  Serial.print(F(" at 0x"));
  Serial.println(address_, HEX);

  if (useHardwareI2C_) {
    present_ = detect();
    if (!present_) {
      Serial.print(label_);
      Serial.print(F(" not detected at 0x"));
      Serial.println(address_, HEX);
      return false;
    }

    Serial.print(label_);
    Serial.println(F(" detected"));

    if (!begin()) {
      Serial.print(label_);
      Serial.println(F(" initialization failed"));
      if (position_ == OledPosition::Left) {
        Serial.println(F("Critical: left display failed to initialize. Halting."));
        while (true) { delay(1000); }
      } else {
        Serial.println(F("Non-critical: skipping right display after failure."));
        return false;
      }
    }
  } else {
    Serial.print(label_);
    Serial.println(F(" using SW I2C: attempting initialization without TwoWire detect"));
    if (!begin()) {
      Serial.print(label_);
      Serial.println(F(" SW init failed; skipping right display."));
      return false;
    }
    present_ = true;
  }

  showMessage("Hello AI-Calc!");
  return true;
}

bool OledDisplay::showTestPattern() {
  if (!present_ || !u8g2Ptr_) {
    return false;
  }

  u8g2Ptr_->clearBuffer();
  u8g2Ptr_->drawFrame(2, 2, OLED_WIDTH - 4, OLED_HEIGHT - 4);
  u8g2Ptr_->drawLine(4, 4, OLED_WIDTH - 5, OLED_HEIGHT - 5);
  u8g2Ptr_->drawLine(OLED_WIDTH - 5, 4, 4, OLED_HEIGHT - 5);
  u8g2Ptr_->setFont(u8g2_font_6x12_tr);
  drawCenteredText(label_, 18);
  drawCenteredText("TEST", 46);
  u8g2Ptr_->sendBuffer();
  return true;
}

bool OledDisplay::scanBus() {
  Serial.print(label_);
  Serial.println(F(" scanning its I2C bus..."));

  // Try scanning the provided TwoWire first (if any), then fall back to
  // the global Wire. This helps diagnose which bus the device is on.
  TwoWire* candidates[2] = { twire_, &Wire };
  for (int c = 0; c < 2; ++c) {
    TwoWire* bus = candidates[c];
    if (!bus) continue;
    Serial.print(F("Using "));
    Serial.print((bus == &Wire) ? F("Wire (global)") : F("provided TwoWire"));
    Serial.println();

    bool foundAny = false;
    for (uint8_t address = 1; address < 127; ++address) {
      bus->beginTransmission(address);
      const int result = bus->endTransmission();
      delay(2);
      if (result == 0) {
        foundAny = true;
        Serial.print(F("  Found on "));
        Serial.print(label_);
        Serial.print(F(" at 0x"));
        if (address < 16) Serial.print('0');
        Serial.println(address, HEX);
      }
    }

    if (foundAny) {
      return true;
    } else {
      Serial.print(label_);
      Serial.println(F(" found no I2C devices on this bus."));
    }
  }

  return false;
}

bool OledDisplay::showCenteredText(const char* text, int y) {
  if (!present_ || !u8g2Ptr_) {
    return false;
  }

  u8g2Ptr_->clearBuffer();
  u8g2Ptr_->setFont(u8g2_font_6x12_tr);
  drawCenteredText(text, y);
  u8g2Ptr_->sendBuffer();
  return true;
}

void OledDisplay::clearDisplay() {
  if (!u8g2Ptr_) {
    return;
  }

  u8g2Ptr_->clearBuffer();
  u8g2Ptr_->sendBuffer();
}

void OledDisplay::showMessage(const char* message) {
  if (!present_) {
    return;
  }

  Serial.print(label_);
  Serial.println(F(" clearing display buffer"));
  u8g2Ptr_->clearBuffer();

  Serial.print(label_);
  Serial.println(F(" drawing text"));
  u8g2Ptr_->setFont(u8g2_font_6x12_tr);
  drawCenteredText(label_, 20);
  drawCenteredText(message, 44);

  Serial.print(label_);
  Serial.println(F(" sending buffer"));
  u8g2Ptr_->sendBuffer();
  Serial.print(label_);
  Serial.println(F(" buffer sent"));
}

void OledDisplay::drawCenteredText(const char* text, int y) {
  const int16_t textWidth = u8g2Ptr_->getStrWidth(text);
  const int16_t x = (OLED_WIDTH - textWidth) / 2;
  u8g2Ptr_->drawStr(x, y, text);
}

const char* OledDisplay::label() const {
  return label_;
}

bool OledDisplay::isPresent() const {
  return present_;
}

DisplayManager::DisplayManager()
  : leftDisplay_(OledPosition::Left, LEFT_OLED_I2C_ADDRESS, "LEFT OLED", &Wire, true, SDA_PIN, SCL_PIN),
    rightDisplay_(OledPosition::Right, RIGHT_OLED_I2C_ADDRESS, "RIGHT OLED", nullptr, false, RIGHT_SDA_PIN, RIGHT_SCL_PIN) {
}

void DisplayManager::configureDisplays(TwoWire* leftWire, TwoWire* rightWire) {
  // Configure left display to use hardware I2C (global Wire)
  leftDisplay_ = OledDisplay(OledPosition::Left, LEFT_OLED_I2C_ADDRESS, "LEFT OLED",
                             leftWire, true, SDA_PIN, SCL_PIN);

  // Configure right display: use TwoWire (rightWire) for bus presence checks.
  // We'll use software I2C for the u8g2 instance to allow using pins
  // independently; detection still uses the provided TwoWire.
    // Use software (bit-banged) I2C on the right pins so the display is
    // driven directly on the specified GPIOs independent of the global Wire.
    rightDisplay_ = OledDisplay(OledPosition::Right, RIGHT_OLED_I2C_ADDRESS, "RIGHT OLED",
                  rightWire, false, RIGHT_SDA_PIN, RIGHT_SCL_PIN);
}

void DisplayManager::begin() {
  Serial.println(F("Initializing displays for boot flow"));
  leftDisplay_.begin();
  rightDisplay_.begin();
}

bool DisplayManager::runI2CBusScan() {
  Serial.println(F("Scanning I2C bus for devices..."));
  bool foundAny = false;

  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    const int result = Wire.endTransmission();
    if (result == 0) {
      foundAny = true;
      Serial.print(F("  Found I2C device at 0x"));
      if (address < 16) {
        Serial.print('0');
      }
      Serial.println(address, HEX);
    }
  }

  if (!foundAny) {
    Serial.println(F("  No I2C devices found. Check wiring and power."));
  }

  return foundAny;
}

bool DisplayManager::runRightBusScan() {
  return rightDisplay_.scanBus();
}

bool DisplayManager::runLeftDiagnostic() {
  return leftDisplay_.runDiagnostic();
}

bool DisplayManager::runRightDiagnostic() {
  Serial.println(F("Checking RIGHT OLED presence (scanning its bus first)"));
  // First, scan the right bus to see if any devices are present. This is
  // more robust on platforms where direct detection may intermittently fail.
  bool found = rightDisplay_.scanBus();
  if (!found) {
    Serial.println(F("RIGHT OLED not detected on its bus; skipping right OLED initialization."));
    return true;
  }

  // If bus scan found devices, attempt the regular detection/initialization.
  if (!rightDisplay_.detect()) {
    Serial.println(F("RIGHT OLED bus has devices but direct detect() failed; attempting initialization anyway."));
  }

  return rightDisplay_.runDiagnostic();
}

bool DisplayManager::runLeftTestPattern() {
  return leftDisplay_.showTestPattern();
}

bool DisplayManager::runRightTestPattern() {
  return rightDisplay_.showTestPattern();
}

bool DisplayManager::showLeftText(const char* text, int y) {
  return leftDisplay_.showCenteredText(text, y);
}

bool DisplayManager::showRightText(const char* text, int y) {
  return rightDisplay_.showCenteredText(text, y);
}

void DisplayManager::clearBoth() {
  leftDisplay_.clearDisplay();
  rightDisplay_.clearDisplay();
}

void DisplayManager::registerDiagnostics(DiagnosticsManager& diagnostics) {
  diagnostics.addTest({"I2C BUS SCAN", runI2CBusScanDiagnostic});
  diagnostics.addTest({"LEFT OLED", runLeftOledDiagnostic});
  diagnostics.addTest({"RIGHT OLED", runRightOledDiagnostic});
  diagnostics.addTest({"LEFT OLED TEST", runLeftOledTestPattern});
  diagnostics.addTest({"RIGHT OLED TEST", runRightOledTestPattern});
  diagnostics.addTest({"RIGHT I2C BUS SCAN", runRightBusScanDiagnostic});
}
