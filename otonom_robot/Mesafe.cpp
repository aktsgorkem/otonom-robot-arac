#include "Mesafe.h"

void Mesafe::baslat()
{
  pinMode(_trig, OUTPUT);
  pinMode(_echo, INPUT);
  digitalWrite(_trig, LOW);
}

// Ses hızı ≈ 343 m/s = 0.0343 cm/µs. Ses gidip döndüğü için ikiye bölünür.
float Mesafe::olcCm()
{
  digitalWrite(_trig, LOW);  delayMicroseconds(2);
  digitalWrite(_trig, HIGH); delayMicroseconds(10);
  digitalWrite(_trig, LOW);
  unsigned long sure = pulseIn(_echo, HIGH, 25000UL);   // ~4 m'den uzağı bekleme
  if (sure == 0) return -1;
  return sure * 0.0343f / 2.0f;
}

float Mesafe::olcFiltreliCm()
{
  float a = olcCm(); delay(5);
  float b = olcCm(); delay(5);
  float c = olcCm();
  // Üç sayının ortancası
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}
