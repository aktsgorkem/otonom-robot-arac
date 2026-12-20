#include "Surus.h"
#include "Ayarlar.h"

void Surus::baslat()
{
  pinMode(PIN_ENA, OUTPUT); pinMode(PIN_IN1, OUTPUT); pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENB, OUTPUT); pinMode(PIN_IN3, OUTPUT); pinMode(PIN_IN4, OUTPUT);
  dur();
}

// IN1/IN2: 1-0 ileri, 0-1 geri, 0-0 boşta, 1-1 fren
void Surus::motor(int en, int a, int b, int hiz)
{
  hiz = constrain(hiz, -255, 255);
  if (hiz > 0)      { digitalWrite(a, HIGH); digitalWrite(b, LOW); }
  else if (hiz < 0) { digitalWrite(a, LOW);  digitalWrite(b, HIGH); }
  else              { digitalWrite(a, LOW);  digitalWrite(b, LOW); }

  int pwm = abs(hiz);
  if (pwm > 0 && pwm < HIZ_MIN_HAREKET) pwm = HIZ_MIN_HAREKET;   // Ölü bölgeyi atla
  analogWrite(en, pwm);
}

void Surus::tank(int sol, int sag)
{
  _sol = sol; _sag = sag;
  motor(PIN_ENA, PIN_IN1, PIN_IN2, sol);
  motor(PIN_ENB, PIN_IN3, PIN_IN4, sag);
}

void Surus::fren()
{
  digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, HIGH);
  digitalWrite(PIN_IN3, HIGH); digitalWrite(PIN_IN4, HIGH);
  analogWrite(PIN_ENA, 255);   analogWrite(PIN_ENB, 255);
  _sol = _sag = 0;
}
