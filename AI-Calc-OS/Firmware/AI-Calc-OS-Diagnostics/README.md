# AI-Calc OS Diagnostics

Arduino IDE project for ESP32-D0WD-V3 diagnostics.

## Required library

- `U8g2` by olikraus

Install using the Arduino Library Manager:
1. Open Arduino IDE
2. Go to `Sketch` > `Include Library` > `Manage Libraries...`
3. Search for `U8g2`
4. Install `U8g2` by olikraus

## Wiring

ESP32 to SH1106 OLED:
- `3V3` -> `VCC`
- `GND` -> `GND`
- `GPIO21` -> `SDA`
- `GPIO22` -> `SCL`

For two displays on this board, both OLED modules use the same 7-bit I2C address `0x3C`.
They must be placed on separate I2C buses (different SDA/SCL pins) so both can be used simultaneously.
 - `LEFT_OLED_I2C_ADDRESS = 0x3C`
 - `RIGHT_OLED_I2C_ADDRESS = 0x3C`

## Troubleshooting

- Verify the display is powered from `3V3`, not `5V`.
- Confirm `GND` is common between ESP32 and the OLED.
- If no display is detected, check the I2C address jumper on the OLED module.
- The program now performs an I2C bus scan and prints detected address(es) to Serial.

## Notes

- `main.cpp` initializes Serial and I2C
- `diagnostics.cpp/h` handles test registration and execution
- `display.cpp/h` handles OLED detection and status output
- Additional diagnostics can be added without modifying `main.cpp`
