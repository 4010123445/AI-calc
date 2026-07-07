#pragma once

#include <Arduino.h>
#include "config.h"

using DiagnosticFunction = bool (*)();

struct DiagnosticsTest {
  const char* name;
  DiagnosticFunction function;
};

class DiagnosticsManager {
public:
  DiagnosticsManager();
  void addTest(const DiagnosticsTest& test);
  void runAllTests();
  void loop();

private:
  DiagnosticsTest tests_[MAX_DIAGNOSTIC_TESTS];
  uint8_t testCount_;
};

extern DiagnosticsManager diagnostics;
