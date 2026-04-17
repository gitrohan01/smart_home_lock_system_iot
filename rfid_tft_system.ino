#include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Adafruit_PN532.h>

// ===== TFT =====
#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

// ===== PN532 =====
#define SDA_PIN 39
#define SCL_PIN 38

Adafruit_PN532 nfc(SDA_PIN, SCL_PIN);

// ===== USER STRUCT =====
struct User {
  uint8_t uid[4];
  String name;
};

// ===== USERS (YOUR CARDS) =====
User users[] = {
  {{0x23, 0xFA, 0xDC, 0x39}, "Shweta"},
  {{0x33, 0x05, 0x25, 0x31}, "Ganesh"},
  {{0x43, 0x12, 0x37, 0x22}, "Kartik"},
  {{0x43, 0x1F, 0xBB, 0x38}, "Shreya"},
  {{0x33, 0x5C, 0xDD, 0x39}, "Mansi"},
  {{0xD3, 0x0B, 0x9E, 0x39}, "Sejal"}
};

int userCount = sizeof(users) / sizeof(users[0]);

// ===== UI FUNCTIONS =====
void showWelcome(String name) {
  tft.fillScreen(ILI9341_BLACK);

  // Border for better UI
  tft.drawRect(0, 0, 240, 320, ILI9341_WHITE);

  tft.setTextColor(ILI9341_GREEN);
  tft.setTextSize(3);

  tft.setCursor(25, 60);
  tft.println("WELCOME");

  tft.setTextSize(2);
  tft.setCursor(40, 130);
  tft.println(name);
}

void showDenied() {
  tft.fillScreen(ILI9341_BLACK);

  tft.drawRect(0, 0, 240, 320, ILI9341_WHITE);

  tft.setTextColor(ILI9341_RED);
  tft.setTextSize(3);

  tft.setCursor(40, 100);
  tft.println("DENIED");
}

// ===== MATCH FUNCTION =====
int findUser(uint8_t *uid) {
  for (int i = 0; i < userCount; i++) {

    bool match = true;

    for (int j = 0; j < 4; j++) {
      if (users[i].uid[j] != uid[j]) {
        match = false;
        break;
      }
    }

    if (match) return i;
  }

  return -1;
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  // TFT init
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  // I2C init
  Wire.begin(SDA_PIN, SCL_PIN);

  // PN532 init
  nfc.begin();

  if (!nfc.getFirmwareVersion()) {
    Serial.println("PN532 not found");
    while (1);
  }

  nfc.SAMConfig();

  Serial.println("Ready to scan...");
}

// ===== LOOP =====
void loop() {
  uint8_t uid[7];
  uint8_t length;

  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &length)) {

    Serial.print("UID: ");
    for (int i = 0; i < length; i++) {
      Serial.print(uid[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    int userIndex = findUser(uid);

    if (userIndex != -1) {
      showWelcome(users[userIndex].name);
    } else {
      showDenied();
    }

    delay(3000);
    tft.fillScreen(ILI9341_BLACK);
  }
}
