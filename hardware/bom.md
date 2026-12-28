# Hardware Bill of Materials (BOM) & Pinout

| Component | Qty | Interface / Address | Pin / Rail | Honesty Tag |
| :--- | :---: | :--- | :--- | :--- |
| ESP-WROOM-32 DevKit | 1 | Wi-Fi + I2C + GPIO | 3.3V / 5V USB | `Not Yet Verified` (lab bench) |
| INA219 Current Sensor (Ch1) | 1 | I2C `0x40` | SDA=21, SCL=22 | `Not Yet Verified` |
| INA219 Current Sensor (Ch2) | 1 | I2C `0x41` (A0 bridged) | SDA=21, SCL=22 | `Not Yet Verified` |
| SSD1306 128x64 OLED | 1 | I2C `0x3C` | SDA=21, SCL=22 | `Not Yet Verified` |
| 2-Channel Relay Module | 1 | Digital Out (Active HIGH) | Ch1=GPIO26, Ch2=GPIO27 | `Not Yet Verified` |
| 12V BLDC Cooling Fans | 2 | 12V DC Power Rail | Switched via Relay COM/NO | `Not Yet Verified` |
| Manual Latch Reset Button | 1 | Digital In (`INPUT_PULLUP`) | GPIO14 -> GND | `Not Yet Verified` |
