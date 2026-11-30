#include <Arduino.h>
const int P1 = 23; // the number of the pushbutton pin
const int HP = 22;
// variables will change:
int button1State = 0;

long do1 = 3058;
long re1 = 2724;
long mi1 = 2427;
long fa1 = 2290;
long sol1 = 2040;
long la1 = 1818;
long si1 = 1619;
long do2 = 1529;
long re2 = 1362;
long mi2 = 1213;
long fa2 = 1145;
long sol2 = 1020;
long la2 = 909;
long si2 = 808;
long do3 = 764;
long re3 = 681;
long mi3 = 606;
long fa3 = 572;
long sol3 = 510;
long la3 = 454;
long si3 = 404;
long do4 = 382;
long re4 = 340;
long mi4 = 303;
long fa4 = 286;
long sol4 = 255;
long la4 = 227;
long si4 = 202;
long do5 = 191;
long re5 = 170;
long mi5 = 151;
long fa5 = 143;
long sol5 = 127;
long la5 = 113;
long si5 = 101;
long do6 = 95;

int b1memo = button1State;

int Selector = 10;

long temp = 20000;
long ftemp = temp / 2;
long ltemp = temp * 1.5;
long wtemp = temp * 2;
int decl = 5000;
int syl = 20;
int nsyl = 5;

void check()
{
  // read the state of the pushbutton value:
  b1memo = button1State;
  button1State = digitalRead(P1);
}
void splay(int note, long lgt)
{
  check();
  int phase = 0;
  
  
  Serial.println("play "+ String(note) + " for " + String(lgt) + " microseconds");
  while (lgt)
  {
  
    lgt = lgt - 1;
    if (phase == note)
    {
      if (digitalRead(HP) == 0x1)
      {
        digitalWrite(HP, LOW);
      }
      else
      {
        digitalWrite(HP, HIGH);
      }
      phase = 0;
    }
    phase = phase + 1;
    delayMicroseconds(10);
  }
  
  
}

void repaire()
{
  syl = 20;
  nsyl = 5;
}

void mus7()
{
  Serial.println("play track 7");
  splay(mi1, ftemp);
  delay(syl);
  splay(fa1, ftemp);
  delay(syl);
  splay(mi1, ftemp);
  delay(syl);
  splay(mi1, temp);
  delay(syl);
  splay(do1, ftemp);
  delay(syl);
  splay(fa1, temp);
  delay(syl);
  splay(re1, ftemp);
  delay(syl);

  splay(mi1, ftemp);
  delay(syl);
  splay(fa1, ftemp);
  delay(syl);
  splay(mi1, ftemp);
  delay(syl);
  splay(mi1, temp);
  delay(syl);
  splay(do1, ftemp);
  delay(syl);
  splay(fa1, temp);
  delay(syl);
  splay(re1, ftemp);
  delay(syl);
  splay(do1, ftemp);
  delay(syl);

 
  delay(syl);
  delay(150);
}


void SelApp()
{
  if (button1State == 0)
  {
    Serial.println("turn on the musik");
    mus7();
  }
}


void setup()
{
  // initialize the LED pin as an output:
 Serial.begin(115200);
  delay(1000);

  pinMode(HP, OUTPUT);
    // initialize the pushbutton pin as an input:
  pinMode(P1, INPUT_PULLUP);

  Serial.println("ESP32 started");


}
void loop()
{
  
  check();

  SelApp();
  repaire();
  delay(10);
}