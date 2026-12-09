#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// These GPIO numbers are examples for a standard ESP32 development board.
// Change them to free GPIOs on your particular ESP32 board if needed.
#define SDA_PIN 21
#define SCK_PIN 22
#define BUTTON_PIN 23

// Replace these with the song-title keys from your existing song dictionary.
// Keep the titles in the order you want the button to cycle through them.
const char* songTitles[] = {"Song One", "Song Two", "Song Three"};
const int songCount = sizeof(songTitles) / sizeof(songTitles[0]);
int songIndex = 0;

// Try SH1106 first: it is common on 1.3-inch 128x64 I2C OLEDs.
// If the I2C scan finds the screen but it stays blank, see the SSD1306
// replacement line in the accompanying instructions.
U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE,
                                             SCK_PIN, SDA_PIN);

bool lastReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastChangeTime = 0;
const unsigned long debounceMs = 40;

void showMessage(const char* line1, const char* line2) {
  display.clearBuffer();
  display.setFont(u8g2_font_6x10_tf);
  display.drawStr(0, 18, line1);
  display.drawStr(0, 38, line2);
  display.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLDOWN);
  Wire.begin(SDA_PIN, SCK_PIN);

  // Arduino reports a 7-bit I2C address (usually 0x3C or 0x3D).
  int address = -1;
  for (int candidate : {0x3C, 0x3D}) {
    Wire.beginTransmission(candidate);
    if (Wire.endTransmission() == 0) {
      address = candidate;
      break;
    }
  }

  if (address == -1) {
    Serial.println("OLED not found at 0x3C or 0x3D. Check wiring and pins.");
    while (true) {
      delay(1000);
    }
  }

  Serial.printf("OLED found at 0x%02X\n", address);
  display.setI2CAddress(address << 1); // U8g2 uses the 8-bit form.
  display.begin();
  showMessage("Song selector", "Press the button");
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastChangeTime = millis();
  }

  if (millis() - lastChangeTime > debounceMs && reading != stableButtonState) {
    stableButtonState = reading;

    if (stableButtonState == LOW) {
      showMessage("Selected song:", songTitles[songIndex]);
      Serial.println(songTitles[songIndex]);
      songIndex = (songIndex + 1) % songCount;
    }
  }

  lastReading = reading;
}
