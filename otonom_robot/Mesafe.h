// =============================================================================
//  Mesafe.h – HC-SR04 ultrasonik sensör, 3 ölçümün medyanı ile
// =============================================================================
#pragma once
#include <Arduino.h>

class Mesafe {
public:
  Mesafe(int trig, int echo) : _trig(trig), _echo(echo) {}
  void  baslat();
  float olcCm();          // Tek ölçüm, menzil dışıysa -1
  float olcFiltreliCm();  // 3 ölçümün ortancası (ani hatalı değerleri eler)
private:
  int _trig, _echo;
};
