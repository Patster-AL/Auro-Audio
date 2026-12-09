//Tracks are only defined but never called because The button needs to be defined first

#include <Arduino.h>

//const int P1 = 23;  // Pushbutton pin
const int HP = 22;  // Passive piezo buzzer pin

const int BTN_MARIO   = 23;  // Button 1
const int BTN_TETRIS  = 18;  // Button 2
const int BTN_POKEMON = 19;  // Button 3
const int BTN_ZELDA   = 21;  // Button 4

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

// Extra notes needed for Mario and Zelda (same scale, flattened notes)
const long te2 = 858;   // flat 7th
const long le2 = 963;   // flat 6th

const long REST = 0;    // silence

const int syl = 20;     // Pause between notes in milliseconds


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

struct Note
{
  long half;   // Hz, 0 = rest
  int units;  // length in "units" (each song sets how long a unit is)
};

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

void playSong(const Note* song, size_t length, unsigned long unitMs)
{
  for (size_t i = 0; i < length; i++)
  {
    unsigned long duration = song[i].units * unitMs;

    if (song[i].half == REST)
    {
      delay(duration);
    }
    else
    {
      playNote(song[i].half, duration - syl);
      delay(syl);
    }
  }
  delay(150);
}

// ---------- Song data ----------

// Super Mario Bros. overworld theme (1 unit = one step)
const Note marioSong[] = {
  {mi3,1},{mi3,1},{REST,1},{mi3,1},{REST,1},{do3,1},{mi3,1},{REST,1},
  {sol3,1},{REST,3},{sol2,1},{REST,3},
  {do3,1},{REST,2},{sol2,1},{REST,2},{mi2,1},{REST,2},
  {la2,1},{REST,1},{si2,1},{REST,1},{te2,1},{la2,1},{REST,1},
  {sol2,1},{mi3,1},{sol3,1},{la3,1},{REST,1},{fa3,1},{sol3,1},{REST,1},
  {mi3,1},{REST,1},{do3,1},{re3,1},{si2,1},{REST,3}
};

// Tetris Theme A / Korobeiniki (1 unit = an eighth note)
const Note tetrisSong[] = {
  {mi3,2},{si2,1},{do3,1},{re3,2},{do3,1},{si2,1},
  {la2,2},{la2,1},{do3,1},{mi3,2},{re3,1},{do3,1},
  {si2,3},{do3,1},{re3,2},{mi3,2},
  {do3,2},{la2,2},{la2,4},
  {REST,1},{re3,3},{fa3,1},{la3,2},{sol3,1},{fa3,1},
  {mi3,3},{do3,1},{mi3,2},{re3,1},{do3,1},
  {si2,2},{si2,1},{do3,1},{re3,2},{mi3,2},
  {do3,2},{la2,2},{la2,4}
};

// Pokemon - approximate theme hook (tweak by ear if needed)
const Note pokemonSong[] = {
  {sol2,2},{do3,2},{do3,2},{do3,2},{re3,2},{mi3,4},
  {mi3,2},{mi3,2},{re3,2},{mi3,2},{sol3,4},{REST,2},
  {sol2,2},{do3,2},{do3,2},{do3,2},{re3,2},{mi3,4},
  {re3,2},{do3,2},{re3,2},{mi3,2},{do3,6}
};

// Zelda overworld theme, opening phrase (1 unit = a sixteenth note)
const Note zeldaSong[] = {
  {do3,8},{sol2,2},{sol2,2},{do3,2},{te2,1},{le2,1},{te2,8},
  {do3,8},{sol2,4},{sol2,2},{do3,2},{te2,1},{le2,1},{te2,2},
  {fa3,8},{REST,2},{do3,2},{do3,2},{fa3,2},{mi3,1},{re3,1},
  {mi3,8}
};

const unsigned long marioUnit   = 110;
const unsigned long tetrisUnit  = 160;
const unsigned long pokemonUnit = 130;
const unsigned long zeldaUnit   = 100;

#define LEN(arr) (sizeof(arr) / sizeof(arr[0]))

// ---------- Tracks ----------
void mus1()  // Mario
{
  Serial.println("Playing Mario");
  playSong(marioSong, LEN(marioSong), marioUnit);
}

void mus2()  // Tetris
{
  Serial.println("Playing Tetris");
  playSong(tetrisSong, LEN(tetrisSong), tetrisUnit);
}

void mus3()  // Pokemon
{
  Serial.println("Playing Pokemon");
  playSong(pokemonSong, LEN(pokemonSong), pokemonUnit);
}

void mus4()  // Zelda
{
  Serial.println("Playing Zelda");
  playSong(zeldaSong, LEN(zeldaSong), zeldaUnit);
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

// ---------- Button handling ----------
const int buttonCount = 4;
const int buttonPins[buttonCount] = { BTN_MARIO, BTN_TETRIS, BTN_POKEMON, BTN_ZELDA };
void (*buttonActions[buttonCount])() = { mus1, mus2, mus3, mus4 };
int lastButtonState[buttonCount];

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(HP, OUTPUT);
  pinMode(HP, INPUT_PULLUP);

  for (int i = 0; i < buttonCount; i++)
  {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastButtonState[i] = HIGH;
  }

  Serial.println("ESP32 started");
  Serial.println("Press the button to play the song");
}

void loop()
{
  for (int i = 0; i < buttonCount; i++)
  {
    int state = digitalRead(buttonPins[i]);

    // INPUT_PULLUP means LOW = button pressed.
    // Detect only the transition from released to pressed.
    if (lastButtonState[i] == HIGH && state == LOW)
    {
      Serial.print("Button ");
      Serial.print(i + 1);
      Serial.println(" pressed");

      buttonActions[i]();

      // Re-read after the song so a press during playback doesn't trigger a replay.
      lastButtonState[i] = digitalRead(buttonPins[i]);
      continue;
    }

    lastButtonState[i] = state;
  }

  delay(10);
}
