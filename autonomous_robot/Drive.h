// =============================================================================
//  Drive.h – two-motor differential drive with an L298N
//  Speed -255 ... +255: negative means reverse.
// =============================================================================
#pragma once
#include <Arduino.h>

class Drive {
public:
  void begin();
  void tank(int left, int right);       // Independent wheel speeds
  void forward(int speed)   { tank(speed, speed); }
  void backward(int speed)  { tank(-speed, -speed); }
  void spinLeft(int speed)  { tank(-speed, speed); }   // Turn in place
  void spinRight(int speed) { tank(speed, -speed); }
  void stop()               { tank(0, 0); }
  void brake();                         // Short the motor terminals for a quick stop
  int  leftSpeed() const  { return _left; }
  int  rightSpeed() const { return _right; }

private:
  void motor(int en, int a, int b, int speed);
  int _left = 0, _right = 0;
};
