// =============================================================================
//  Sonar.h – HC-SR04 ultrasonic sensor with a median-of-3 filter
// =============================================================================
#pragma once
#include <Arduino.h>

class Sonar {
public:
  Sonar(int trig, int echo) : _trig(trig), _echo(echo) {}
  void  begin();
  float readCm();          // Single reading, -1 when out of range
  float readFilteredCm();  // Median of 3 readings (rejects single bad readings)
private:
  int _trig, _echo;
};
