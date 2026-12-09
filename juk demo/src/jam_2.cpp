#include <Arduino.h>
#include <iostream>
#include <list>
#include <array>

const int HP = 22;  // Passive piezo buzzer pin

const int BTN_MARIO   = 23;  // Button 1
const int BTN_TETRIS  = 18;  // Button 2
const int BTN_POKEMON = 19;  // Button 3
const int BTN_ZELDA   = 21;  // Button 4
const int BTN_S7 = 25; //Button 5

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

// Extra notes for Mario and Zelda (same scale, flattened notes)
const long te2 = 858;   // flat 7th
const long le2 = 963;   // flat 6th

const long REST = 0;    // silence

const unsigned long temp  = 200;       // Normal note: 200 ms
const unsigned long ftemp = temp/2;    // Short note: 100 ms
const unsigned long ltemp = temp/1.5;  // Long note
const unsigned long wtemp = temp*2;    // Very long note: 400 ms

const int syl = 20;  // Pause between notes in milliseconds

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
    {mi3, wtemp, syl}, {si2, temp, syl}, {do3, temp, syl}, {re3, wtemp, syl},
    {do3, temp, syl}, {si2, temp, syl},
    {la2, wtemp, syl}, {la2, temp, syl}, {do3, temp, syl}, {mi3, wtemp, syl},
    {re3, temp, syl}, {do3, temp, syl},
    {si2, temp*3, syl}, {do3, temp, syl}, {re3, wtemp, syl}, {mi3, wtemp, syl},
    {do3, wtemp, syl}, {la2, wtemp, syl}, {la2, wtemp*2, syl},
    {REST, temp, 0}, {re3, temp*3, syl}, {fa3, temp, syl}, {la3, wtemp, syl},
    {sol3, temp, syl}, {fa3, temp, syl},
    {mi3, temp*3, syl}, {do3, temp, syl}, {mi3, wtemp, syl}, {re3, temp, syl},
    {do3, temp, syl},
    {si2, wtemp, syl}, {si2, temp, syl}, {do3, temp, syl}, {re3, wtemp, syl},
    {mi3, wtemp, syl},
    {do3, wtemp, syl}, {la2, wtemp, syl}, {la2, wtemp*2, syl}};

// Pokemon - approximate theme hook (tweak by ear if needed)
std::list<std::array<int, 3>> s3 = {
    {sol2, temp, syl}, {do3, temp, syl}, {do3, temp, syl}, {do3, temp, syl},
    {re3, temp, syl}, {mi3, wtemp, syl},
    {mi3, temp, syl}, {mi3, temp, syl}, {re3, temp, syl}, {mi3, temp, syl},
    {sol3, wtemp, syl}, {REST, temp, 0},
    {sol2, temp, syl}, {do3, temp, syl}, {do3, temp, syl}, {do3, temp, syl},
    {re3, temp, syl}, {mi3, wtemp, syl},
    {re3, temp, syl}, {do3, temp, syl}, {re3, temp, syl}, {mi3, temp, syl},
    {do3, temp*3, syl}};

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
    {mi1, ftemp,syl}, {fa5, ftemp,syl}, {mi4, ftemp,syl}, {mi2, temp,syl},
    {do1, ftemp,syl}, {fa1, temp,syl}, {re1, ftemp,syl}, {mi3, ftemp,syl},
    {fa4, ftemp,syl}, {mi1, ftemp,syl}, {mi1, temp,syl}, {do1, ftemp,syl},
    {fa1, temp,syl}, {re1, ftemp,syl}, {do1, ftemp,syl}};

const int buttonCount = 5;
const int buttonPins[buttonCount] = { BTN_MARIO, BTN_TETRIS, BTN_POKEMON, BTN_ZELDA, BTN_S7};
int lastButtonState[buttonCount];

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

void playSong(const std::list<std::array<int, 3>>& song)
{
  for (const auto& i : song)
  {
    if (i[0] == REST)
    {
      delay(i[1]);           // silence
    }
    else
    {
      playNote(i[0], i[1]);  // play the note
    }
    delay(i[2]);             // pause after the note
  }

  delay(150);
}

void mus1()  // Mario
{
  Serial.println("Playing Mario");
  playSong(s1);
}

void mus2()  // Tetris
{
  Serial.println("Playing Tetris");
  playSong(s2);
}

void mus3()  // Pokemon
{
  Serial.println("Playing Pokemon");
  playSong(s3);
}

void mus4()  // Zelda
{
  Serial.println("Playing Zelda");
  playSong(s4);
}
void mus7()  // Original track
{
  Serial.println("Playing track 7");
  playSong(s7);
}

void (*buttonActions[buttonCount])() = { mus1, mus2, mus3, mus4, mus7};

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(HP, OUTPUT);
  digitalWrite(HP, LOW);

  for (int i = 0; i < buttonCount; i++)
  {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastButtonState[i] = HIGH;
  }

  Serial.println("ESP32 started");
  Serial.println("Button 1 = Mario, 2 = Tetris, 3 = Pokemon, 4 = Zelda");
}

void loop()
{
  for (int i = 0; i < buttonCount; i++)
  {
    int state = digitalRead(buttonPins[i]);

    // INPUT_PULLUP means LOW = button pressed.
    // This detects only the transition from released to pressed.
    if (lastButtonState[i] == HIGH && state == LOW)
    {
      Serial.print("Button ");
      Serial.print(i + 1);
      Serial.println(" pressed");

      buttonActions[i]();

      // Re-read after the song so a press during playback doesn't replay it.
      lastButtonState[i] = digitalRead(buttonPins[i]);
      continue;
    }

    lastButtonState[i] = state;
  }

  delay(10);
}
