#include <Arduino.h>
#include <iostream>
#include <list>
#include <Keypad.h>


const int P1 = 23;  // Pushbutton pin
const int HP = 22;  // Passive piezo buzzer pin
const byte ROWS = 4; //The dimensions for the keypad. 
const byte COLS = 4; //A 4 by 4.

//The keypad layout
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

//The ESP32 GPIO connections (To be maybe changed). I am doing this without the board so no debugging possible rn.
byte rowPins[ROWS] = {13, 12, 14, 27};
byte colPins[COLS] = {26, 25, 33, 32};

//This creates a keypad object.
Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// Note half-periods in microseconds.
const long do1  = 3058;
const long re1  = 2724;
const long mi1  = 2427;
const long fa1  = 2290;
const long sol1 = 2040;
const long la1  = 1818;
const long si1  = 1619;

const long do2  = 1529;
const long re2  = 1362;
const long mi2  = 1213;
const long fa2  = 1145;
const long sol2 = 1020;
const long la2  = 909;
const long si2  = 808;

const long do3  = 764;
const long re3  = 681;
const long mi3  = 606;
const long fa3  = 572;
const long sol3 = 510;
const long la3  = 454;
const long si3  = 404;

const long do4  = 382;
const long re4  = 340;
const long mi4  = 303;
const long fa4  = 286;
const long sol4 = 255;
const long la4  = 227;
const long si4  = 202;

const long do5  = 191;
const long re5  = 170;
const long mi5  = 151;
const long fa5  = 143;
const long sol5 = 127;
const long la5  = 113;
const long si5  = 101;

const long do6  = 95;

const unsigned long temp  = 200;  // Normal note: 200 ms
const unsigned long ftemp = temp/2;  // Short note: 100 ms
const unsigned long ltemp = temp/1.5;  // Long note: 300 ms
const unsigned long wtemp = temp*2;  // Very long note: 400 ms

const int syl = 20;  // Pause between notes in milliseconds

std::list<std::array<int, 3>> s7 = {
    {mi1, ftemp,syl}, {fa5, ftemp,syl}, {mi4, ftemp,syl}, {mi2, temp,syl},
    {do1, ftemp,syl}, {fa1, temp,syl}, {re1, ftemp,syl}, {mi3, ftemp,syl},
    {fa4, ftemp,syl}, {mi1, ftemp,syl}, {mi1, temp,syl}, {do1, ftemp,syl},
    {fa1, temp,syl}, {re1, ftemp,syl}, {do1, ftemp,syl}};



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

void mus7()
{
  Serial.println("Playing track 7");
 for (const auto& i : s7)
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

  pinMode(HP, OUTPUT);
  pinMode(P1, INPUT_PULLUP);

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
                // mus1();
                break;

            case '2':
                // mus2();
                break;

            case '3':
                // mus3();
                break;

            case '4':
                // mus4();
                break;

            case '5':
                // mus5();
                break;

            case '6':
                // mus6();
                break;

            case '7':
                mus7();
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
