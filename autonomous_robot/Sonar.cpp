#include "Sonar.h"

void Sonar::begin()
{
  pinMode(_trig, OUTPUT);
  pinMode(_echo, INPUT);
  digitalWrite(_trig, LOW);
}

// Speed of sound ≈ 343 m/s = 0.0343 cm/µs. Halved because the sound travels there and back.
float Sonar::readCm()
{
  digitalWrite(_trig, LOW);  delayMicroseconds(2);
  digitalWrite(_trig, HIGH); delayMicroseconds(10);
  digitalWrite(_trig, LOW);
  unsigned long duration = pulseIn(_echo, HIGH, 25000UL);   // Don't wait beyond ~4 m
  if (duration == 0) return -1;
  return duration * 0.0343f / 2.0f;
}

float Sonar::readFilteredCm()
{
  float a = readCm(); delay(5);
  float b = readCm(); delay(5);
  float c = readCm();
  // Median of three numbers
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}
