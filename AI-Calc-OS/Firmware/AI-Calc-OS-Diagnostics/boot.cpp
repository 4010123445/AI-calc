#include "boot.h"

BootManager bootManager;

void BootManager::runStartupAnimation(DisplayManager& displayManager) {
  const char* leftText = "AI-CALC";
  const char* rightText = "OS v1.0";

  displayManager.clearBoth();
  for (int frame = 0; frame < 8; ++frame) {
    const int yLeft = 24 + (frame % 2 == 0 ? 0 : 2);
    const int yRight = 28 + (frame % 2 == 0 ? 0 : 2);
    displayManager.showLeftText(leftText, yLeft);
    displayManager.showRightText(rightText, yRight);
    delay(180);
  }

  displayManager.showLeftText(leftText, 24);
  displayManager.showRightText(rightText, 28);
  delay(1200);
}

void BootManager::showMainInterface(DisplayManager& displayManager) {
  displayManager.clearBoth();
  displayManager.showLeftText("MAIN", 24);
  displayManager.showRightText("READY", 28);
}
