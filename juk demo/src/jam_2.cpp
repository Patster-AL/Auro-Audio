#include <Arduino.h>
#include <iostream>
#include <list>
#include <Keypad.h>
#include <U8g2lib.h>
#include <Wire.h>


const int HP = 19;   // Passive piezo buzzer pin
const byte ROWS = 4; // The dimensions for the keypad.
const byte COLS = 4; // A 4 by 4.

#define SDA_PIN 21
#define SCK_PIN 22
// The keypad layout
char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};

// The ESP32 GPIO connections (To be maybe changed). I am doing this without the board so no debugging possible rn.
byte rowPins[ROWS] = {13, 12, 14, 27};
byte colPins[COLS] = {26, 25, 33, 32};

// This creates a keypad object.
Keypad keypad = Keypad(
    makeKeymap(keys),
    rowPins,
    colPins,
    ROWS,
    COLS);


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

// Note half-periods in microseconds.
const long do1 = 3058;
const long re1 = 2724;
const long mi1 = 2427;
const long fa1 = 2290;
const long sol1 = 2040;
const long la1 = 1818;
const long si1 = 1619;

const long do2 = 1529;
const long re2 = 1362;
const long mi2 = 1213;
const long fa2 = 1145;
const long sol2 = 1020;
const long la2 = 909;
const long si2 = 808;

const long do3 = 764;
const long re3 = 681;
const long mi3 = 606;
const long fa3 = 572;
const long sol3 = 510;
const long la3 = 454;
const long si3 = 404;

const long do4 = 382;
const long re4 = 340;
const long mi4 = 303;
const long fa4 = 286;
const long sol4 = 255;
const long la4 = 227;
const long si4 = 202;

const long do5 = 191;
const long re5 = 170;
const long mi5 = 151;
const long fa5 = 143;
const long sol5 = 127;
const long la5 = 113;
const long si5 = 101;

const long do6 = 95;

// Extra notes for Mario and Zelda (same scale, flattened notes)
const long te2 = 858;   // flat 7th
const long le2 = 963;   // flat 6th

const long REST = 0; // Rest note

const unsigned long temp = 200;         // Normal note: 200 ms
const unsigned long ftemp = temp / 2;   // Short note: 100 ms
const unsigned long ltemp = temp / 1.5; // Long note: 300 ms
const unsigned long wtemp = temp * 2;   // Very long note: 400 ms

const int syl = 20; // Pause between notes in milliseconds

// Super Mario Bros. overworld theme
std::list<std::array<int, 3>> s1 = {
{mi3, ftemp, syl}, {mi3, ftemp, syl}, {REST, ftemp, 0}, {mi3, ftemp, syl},
{REST, ftemp, 0}, {do3, ftemp, syl}, {mi3, ftemp, syl}, {REST, ftemp, 0},
{sol3, ftemp, syl}, {REST, ftemp*3, 0}, {sol2, ftemp, syl}, {REST, ftemp*3, 0},
{do3, ftemp, syl}, {REST, temp, 0}, {sol2, ftemp, syl}, {REST, temp, 0},
{mi2, ftemp, syl}, {REST, temp, 0},
{la2, ftemp, syl}, {REST, ftemp, 0}, {si2, ftemp, syl}, {REST, ftemp, 0},
{te2, ftemp, syl}, {la2, ftemp, syl}, {REST, ftemp, 0},
{sol2, ftemp, syl}, {mi3, ftemp, syl}, {sol3, ftemp, syl}, {la3, ftemp, syl},
{REST, ftemp, 0}, {fa3, ftemp, syl}, {sol3, ftemp, syl}, {REST, ftemp, 0},
{mi3, ftemp, syl}, {REST, ftemp, 0}, {do3, ftemp, syl}, {re3, ftemp, syl},
{si2, ftemp, syl}, {REST, ftemp*3, 0}};

// Tetris Theme A / Korobeiniki
std::list<std::array<int, 3>> s2 = {
    {mi3, wtemp, syl}, {si2, temp, syl}, {do3, temp, syl}, {re3, wtemp, syl}, {do3, temp, syl}, {si2, temp, syl}, {la2, wtemp, syl}, {la2, temp, syl}, {do3, temp, syl}, {mi3, wtemp, syl}, {re3, temp, syl}, {do3, temp, syl}, {si2, temp * 3, syl}, {do3, temp, syl}, {re3, wtemp, syl}, {mi3, wtemp, syl}, {do3, wtemp, syl}, {la2, wtemp, syl}, {la2, wtemp * 2, syl}, {REST, temp, 0}, {re3, temp * 3, syl}, {fa3, temp, syl}, {la3, wtemp, syl}, {sol3, temp, syl}, {fa3, temp, syl}, {mi3, temp * 3, syl}, {do3, temp, syl}, {mi3, wtemp, syl}, {re3, temp, syl}, {do3, temp, syl}, {si2, wtemp, syl}, {si2, temp, syl}, {do3, temp, syl}, {re3, wtemp, syl}, {mi3, wtemp, syl}, {do3, wtemp, syl}, {la2, wtemp, syl}, {la2, wtemp * 2, syl}};

// Pokemon - approximate theme hook (tweak by ear if needed)
std::list<std::array<int, 3>> s3 = {
    {sol2, temp, syl}, {do3, temp, syl}, {do3, temp, syl}, {do3, temp, syl}, {re3, temp, syl}, {mi3, wtemp, syl}, {mi3, temp, syl}, {mi3, temp, syl}, {re3, temp, syl}, {mi3, temp, syl}, {sol3, wtemp, syl}, {REST, temp, 0}, {sol2, temp, syl}, {do3, temp, syl}, {do3, temp, syl}, {do3, temp, syl}, {re3, temp, syl}, {mi3, wtemp, syl}, {re3, temp, syl}, {do3, temp, syl}, {re3, temp, syl}, {mi3, temp, syl}, {do3, temp * 3, syl}};

// Zelda overworld theme, opening phrase
std::list<std::array<int, 3>> s4 = {
    {do3, wtemp*2, syl}, {sol2, temp, syl}, {sol2, temp, syl}, {do3, temp, syl},
    {te2, ftemp, syl}, {le2, ftemp, syl}, {te2, wtemp*2, syl},
    {do3, wtemp*2, syl}, {sol2, wtemp, syl}, {sol2, temp, syl}, {do3, temp, syl},
    {te2, ftemp, syl}, {le2, ftemp, syl}, {te2, temp, syl},
    {fa3, wtemp*2, syl}, {REST, temp, 0}, {do3, temp, syl}, {do3, temp, syl},
    {fa3, temp, syl}, {mi3, ftemp, syl}, {re3, ftemp, syl},
    {mi3, wtemp*2, syl}};

std::list<std::array<int, 3>> s7 = {
    {mi1, ftemp, syl}, {fa5, ftemp, syl}, {mi4, ftemp, syl}, {mi2, temp, syl}, {do1, ftemp, syl}, {fa1, temp, syl}, {re1, ftemp, syl}, {mi3, ftemp, syl}, {fa4, ftemp, syl}, {mi1, ftemp, syl}, {mi1, temp, syl}, {do1, ftemp, syl}, {fa1, temp, syl}, {re1, ftemp, syl}, {do1, ftemp, syl}};

int currentButtonState = HIGH;
int lastButtonState = HIGH;

void playNote(long noteHalfPeriod, unsigned long durationMs)
{
    unsigned long startTime = millis();
    bool buzzerState = LOW;

    while (millis() - startTime < durationMs)
    {
        buzzerState = !buzzerState;
        digitalWrite(HP, buzzerState);

        // Toggle every half-period to create the note frequency.
        delayMicroseconds(noteHalfPeriod);
    }

    // Stop the buzzer after each note.
    digitalWrite(HP, LOW);
}

void musplay(std::list<std::array<int, 3>>track)
{
    Serial.println("Playing track ");
    for (const auto &i : track)
    {
        playNote(i[0], i[1]);
        delay(i[2]);
    }

    delay(150);
}

void setup()
{
    Serial.begin(115200);
    delay(1000);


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

    pinMode(HP, OUTPUT);
  

    digitalWrite(HP, LOW);

    Serial.println("ESP32 started");
    Serial.println("Press the button to play the song");
}

void loop()
{
    char button = keypad.getKey();

    if (button)
    {
        switch (button)
        {
        case '1':
        showMessage("Playing", "Mario theme");
            musplay(s1);// mus1();

            break;

        case '2':
        showMessage("Playing", "tetris theme");
            musplay(s2);
            break;

        case '3':
        showMessage("Playing", "Pokemon? theme");
            musplay(s3);
            break;

        case '4':
        showMessage("Playing", "Zelda? theme");
            musplay(s4);
            break;

        case '5':
            // mus5();
            break;

        case '6':
            // mus6();
            break;

        case '7':
        showMessage("Playing", "Mario theme");
            musplay(s7);
            break;

        case '8':
            // mus8();
            break;

        case '9':
            // mus9();
            break;

        case '0':
            // mus0();
            break;

        case 'A':
            Serial.println("A pressed");
            break;

        case 'B':
            Serial.println("B pressed");
            break;

        case 'C':
            Serial.println("C pressed");
            break;

        case 'D':
            Serial.println("D pressed");
            break;

        case '*':
            Serial.println("Star pressed");
            break;

        case '#':
            Serial.println("Hash pressed");
            break;
        }
    }
}
