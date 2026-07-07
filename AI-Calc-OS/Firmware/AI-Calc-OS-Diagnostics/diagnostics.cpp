#include "diagnostics.h"
#include "display.h"
#include "config.h"

DiagnosticsManager diagnostics;

DiagnosticsManager::DiagnosticsManager()
  : testCount_(0) {
}

void DiagnosticsManager::addTest(const DiagnosticsTest& test) {
  if (testCount_ < MAX_DIAGNOSTIC_TESTS) {
    tests_[testCount_++] = test;
  }
}

void DiagnosticsManager::runAllTests() {
  Serial.println(F("Starting diagnostics sequence..."));

  for (uint8_t index = 0; index < testCount_; ++index) {
    const DiagnosticsTest& test = tests_[index];
    Serial.print(F("- "));
    Serial.print(test.name);
    Serial.print(F(" : "));

    bool result = test.function();
    Serial.println(result ? F("OK") : F("FAIL"));
  }

  Serial.println(F("Diagnostics sequence complete."));
}

void DiagnosticsManager::loop() {
  // Reserved for future non-blocking periodic diagnostics.
}
