#include <Arduino.h>

const int P1 = 23;  // Pushbutton pin
const int HP = 22;  // Passive piezo buzzer pin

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

// Original tempo values converted to milliseconds.
// In the original code, splay() used 10 microseconds per loop:
// temp = 20000 loops = 200 ms
// ftemp = 10000 loops = 100 ms
// ltemp = 30000 loops = 300 ms
// wtemp = 40000 loops = 400 ms
const unsigned long temp  = 200;  // Normal note: 200 ms
const unsigned long ftemp = temp/2;  // Short note: 100 ms
const unsigned long ltemp = temp/1.5;  // Long note: 300 ms
const unsigned long wtemp = temp*2;  // Very long note: 400 ms

const int syl = 20;  // Pause between notes in milliseconds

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

  playNote(mi1, ftemp);
  delay(syl);

  playNote(fa5, ftemp);
  delay(syl);

  playNote(mi4, ftemp);
  delay(syl);

  playNote(mi2, temp);
  delay(syl);

  playNote(do1, ftemp);
  delay(syl);

  playNote(fa1, temp);
  delay(syl);

  playNote(re1, ftemp);
  delay(syl);

  playNote(mi3, ftemp);
  delay(syl);

  playNote(fa4, ftemp);
  delay(syl);

  playNote(mi1, ftemp);
  delay(syl);

  playNote(mi1, temp);
  delay(syl);

  playNote(do1, ftemp);
  delay(syl);

  playNote(fa1, temp);
  delay(syl);

  playNote(re1, ftemp);
  delay(syl);

  playNote(do1, ftemp);
  delay(syl);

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
  currentButtonState = digitalRead(P1);

  // INPUT_PULLUP means LOW = button pressed.
  // This detects only the transition from released to pressed.
  if (lastButtonState == HIGH && currentButtonState == LOW)
  {
    Serial.println("Button pressed");
    mus7();
  }

  lastButtonState = currentButtonState;

  delay(10);
}
