# ESP32 RFID Access System

A simple RFID-based access control system using ESP32-S3, PN532, and TFT display.

## Features
- RFID authentication using PN532
- Multiple user support (hardcoded UIDs)
- TFT display feedback
- Welcome / Access Denied UI

## Hardware Used
- ESP32-S3
- PN532 RFID Module (I2C)
- 2.4" TFT SPI Display

## How It Works
1. User taps RFID card
2. UID is read by PN532
3. UID is compared with stored users
4. Display shows:
   - Welcome Home <User>
   - Access Denied

## Users
- Shweta
- Ganesh
- Kartik
- Shreya
- Mansi
- Sejal

## Future Improvements
- Logging system
- Web dashboard (Django integration)
- Buzzer / LED alerts

## Author
Rohan Deshmukh
