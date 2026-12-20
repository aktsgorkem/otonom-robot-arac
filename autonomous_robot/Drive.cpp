#include "Drive.h"
#include "Config.h"

void Drive::begin()
{
  pinMode(PIN_ENA, OUTPUT); pinMode(PIN_IN1, OUTPUT); pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENB, OUTPUT); pinMode(PIN_IN3, OUTPUT); pinMode(PIN_IN4, OUTPUT);
  stop();
}

// IN1/IN2: 1-0 forward, 0-1 reverse, 0-0 coast, 1-1 brake
void Drive::motor(int en, int a, int b, int speed)
{
  speed = constrain(speed, -255, 255);
  if (speed > 0)      { digitalWrite(a, HIGH); digitalWrite(b, LOW); }
  else if (speed < 0) { digitalWrite(a, LOW);  digitalWrite(b, HIGH); }
  else                { digitalWrite(a, LOW);  digitalWrite(b, LOW); }

  int pwm = abs(speed);
  if (pwm > 0 && pwm < SPEED_MIN_MOVE) pwm = SPEED_MIN_MOVE;   // Skip the dead zone
  analogWrite(en, pwm);
}

void Drive::tank(int left, int right)
{
  _left = left; _right = right;
  motor(PIN_ENA, PIN_IN1, PIN_IN2, left);
  motor(PIN_ENB, PIN_IN3, PIN_IN4, right);
}

void Drive::brake()
{
  digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, HIGH);
  digitalWrite(PIN_IN3, HIGH); digitalWrite(PIN_IN4, HIGH);
  analogWrite(PIN_ENA, 255);   analogWrite(PIN_ENB, 255);
  _left = _right = 0;
}
