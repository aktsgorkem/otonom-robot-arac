// =============================================================================
//  AUTONOMOUS ROBOT CAR – Config.h
//  All pins and tunable constants. To change the robot's behaviour you
//  usually only need to edit this file.
// =============================================================================
#pragma once

// ---------------- L298N motor driver ----------------
const int PIN_ENA = 5;    // Left motor speed (PWM)
const int PIN_IN1 = 7;    // Left motor direction
const int PIN_IN2 = 8;
const int PIN_ENB = 6;    // Right motor speed (PWM)
const int PIN_IN3 = 9;    // Right motor direction (Servo lib disables PWM on 9-10; fine as a direction pin)
const int PIN_IN4 = 4;

// ---------------- Sensors ----------------
const int PIN_TRIG  = 12;   // HC-SR04
const int PIN_ECHO  = 11;
const int PIN_SERVO = 10;   // SG90 that pans the ultrasonic sensor
const int PIN_IR_LEFT   = A2; // Line sensors (TCRT5000). Read 1 on a black line.
const int PIN_IR_CENTER = A3;
const int PIN_IR_RIGHT  = A4;
const int PIN_BATTERY   = A0; // Battery voltage through a 10k + 10k divider (half is measured)

// ---------------- User interface ----------------
const int PIN_MODE_BUTTON = 2;   // Mode button (to GND, internal pull-up)
const int PIN_BUZZER      = 3;
const int PIN_LED         = 13;

// ---------------- Speeds (0-255) ----------------
const int SPEED_CRUISE  = 170;
const int SPEED_TURN    = 150;
const int SPEED_LINE    = 130;   // Base speed for line following
const int SPEED_MIN_MOVE = 70;   // Motors usually stall below this

// ---------------- Obstacle avoidance ----------------
const float OBSTACLE_NEAR_CM      = 25.0;  // Stop and look around at this distance
const float OBSTACLE_TOO_CLOSE_CM = 10.0;  // Back up first at this distance
const int   SERVO_CENTER = 90, SERVO_LEFT = 160, SERVO_RIGHT = 20;

// ---------------- Line following PID ----------------
const float LINE_KP = 45.0;
const float LINE_KI = 0.0;
const float LINE_KD = 25.0;

// ---------------- Battery ----------------
const float BATTERY_DIVIDER_RATIO = 2.0;  // (R1 + R2) / R2
const float BATTERY_LOW_V         = 6.6;  // ~3.3 V per cell for 2 x 18650

// ---------------- Communication ----------------
const long SERIAL_BAUD = 9600;            // HC-05 default
