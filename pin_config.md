# Pin Configuration

## ESP32-S3 + TFT + PN532

### TFT Display (SPI)
| TFT Pin | ESP32-S3 |
|--------|----------|
| VCC | 3.3V |
| GND | GND |
| CS | GPIO 5 |
| DC | GPIO 2 |
| RST | GPIO 4 |
| MOSI | GPIO 11 |
| SCK | GPIO 12 |
| MISO | GPIO 13 |
| LED | 3.3V |

### PN532 (I2C)
| PN532 Pin | ESP32-S3 |
|----------|----------|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 39 |
| SCL | GPIO 38 |

### Notes
- PN532 must be in I2C mode
- TFT touch pins are not used
