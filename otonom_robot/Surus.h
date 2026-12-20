// =============================================================================
//  Surus.h – L298N ile iki motorlu diferansiyel sürüş
//  Hız -255 ... +255: negatif değer geri yön demek.
// =============================================================================
#pragma once
#include <Arduino.h>

class Surus {
public:
  void baslat();
  void tank(int sol, int sag);          // Her teker ayrı hız
  void ileri(int hiz)  { tank(hiz, hiz); }
  void geri(int hiz)   { tank(-hiz, -hiz); }
  void solaDon(int hiz){ tank(-hiz, hiz); }   // Yerinde dönüş
  void sagaDon(int hiz){ tank(hiz, -hiz); }
  void dur()           { tank(0, 0); }
  void fren();                          // Motor uçlarını kısa devre ederek hızlı durma
  int  solHiz() const { return _sol; }
  int  sagHiz() const { return _sag; }

private:
  void motor(int en, int a, int b, int hiz);
  int _sol = 0, _sag = 0;
};
