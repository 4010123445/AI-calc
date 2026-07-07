#pragma once

#include <Arduino.h>
#include "display.h"

class BootManager {
public:
  void runStartupAnimation(DisplayManager& displayManager);
  void showMainInterface(DisplayManager& displayManager);
};

extern BootManager bootManager;
