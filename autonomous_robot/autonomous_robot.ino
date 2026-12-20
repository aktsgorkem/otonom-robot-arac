// =============================================================================
//  AUTONOMOUS ROBOT CAR – Arduino Uno
//  Three operating modes:
//    1) OBSTACLE AVOIDANCE : looks ahead with an ultrasonic sensor; when blocked
//                            it pans the servo left/right and turns to the open side.
//    2) LINE FOLLOWING     : follows a black line with 3 IR sensors + PID.
//    3) BLUETOOTH          : driven manually from a phone app (HC-05).
//  The mode button (pin 2) or the 'M' command cycles modes.
//  In every mode the robot brakes if something is closer than 10 cm in front.
// =============================================================================
#include <Servo.h>
#include "Config.h"
#include "Drive.h"
#include "Sonar.h"
#include "PID.h"
#include "Decisions.h"
#include "Command.h"

// ---------------- Objects ----------------
Drive drive;
Sonar sonar(PIN_TRIG, PIN_ECHO);
Servo pan;
PID   linePid(LINE_KP, LINE_KI, LINE_KD, 255);

// ---------------- Modes ----------------
enum Mode { MODE_IDLE, MODE_OBSTACLE, MODE_LINE, MODE_BLUETOOTH };
const char* MODE_NAME[] = { "IDLE", "OBSTACLE AVOIDANCE", "LINE FOLLOWING", "BLUETOOTH" };
Mode mode = MODE_IDLE;

// Sub-states of obstacle avoidance (state machine)
enum AvoidState { A_CRUISE, A_BACKUP, A_LOOK_LEFT, A_LOOK_RIGHT, A_DECIDE, A_TURN };
AvoidState avoidState = A_CRUISE;
unsigned long avoidTime = 0;
float distLeft = -1, distRight = -1;
EscapeDirection chosenDir = DIR_FORWARD;

// Line following
int lastLineError = 0;
unsigned long lastPidTime = 0;

// Bluetooth
int btSpeed = SPEED_CRUISE;
unsigned long lastCommandTime = 0;
const unsigned long BT_TIMEOUT_MS = 1000;   // Stop if no command for 1 s (lost connection safety)

// Mode button
int buttonPrev = HIGH;
unsigned long buttonTime = 0;

// Battery
bool batteryLow = false;
unsigned long lastBatteryCheck = 0;

// =============================================================================
void beep(int count)
{
  for (int i = 0; i < count; i++) {
    tone(PIN_BUZZER, 2000, 80);
    delay(150);
  }
}

void setMode(Mode m)
{
  drive.stop();
  mode = m;
  avoidState = A_CRUISE;
  pan.write(SERVO_CENTER);
  linePid.reset();
  lastLineError = 0;
  Serial.print(F("Mode: "));
  Serial.println(MODE_NAME[mode]);
  beep((int)mode + 1);           // Number of beeps tells the mode
}

void nextMode()
{
  setMode((Mode)(((int)mode + 1) % 4));
}

float batteryVoltage()
{
  return analogRead(PIN_BATTERY) * (5.0f / 1023.0f) * BATTERY_DIVIDER_RATIO;
}

// =============================================================================
//  MODE 1: OBSTACLE AVOIDANCE (non-blocking state machine)
// =============================================================================
void avoidObstacles()
{
  unsigned long now = millis();
  unsigned long elapsed = now - avoidTime;

  switch (avoidState) {
    case A_CRUISE: {
      float front = sonar.readFilteredCm();
      if (front > 0 && front < OBSTACLE_TOO_CLOSE_CM) {       // Too close: back up first
        drive.backward(SPEED_TURN);
        avoidState = A_BACKUP; avoidTime = now;
      } else if (front > 0 && front < OBSTACLE_NEAR_CM) {     // Close: stop and look around
        drive.brake();
        pan.write(SERVO_LEFT);
        avoidState = A_LOOK_LEFT; avoidTime = now;
      } else {
        drive.forward(SPEED_CRUISE);
      }
      break;
    }
    case A_BACKUP:
      if (elapsed > 400) {
        drive.stop();
        pan.write(SERVO_LEFT);
        avoidState = A_LOOK_LEFT; avoidTime = now;
      }
      break;

    case A_LOOK_LEFT:
      if (elapsed > 350) {                                     // Give the servo time to turn
        distLeft = sonar.readFilteredCm();
        pan.write(SERVO_RIGHT);
        avoidState = A_LOOK_RIGHT; avoidTime = now;
      }
      break;

    case A_LOOK_RIGHT:
      if (elapsed > 500) {                                     // Left to right is a longer swing
        distRight = sonar.readFilteredCm();
        pan.write(SERVO_CENTER);
        avoidState = A_DECIDE; avoidTime = now;
      }
      break;

    case A_DECIDE:
      if (elapsed > 250) {
        float front = sonar.readFilteredCm();
        chosenDir = chooseEscape(distLeft, front, distRight, OBSTACLE_NEAR_CM);
        Serial.print(F("Left=")); Serial.print(distLeft, 1);
        Serial.print(F(" Front=")); Serial.print(front, 1);
        Serial.print(F(" Right=")); Serial.print(distRight, 1);
        Serial.print(F(" -> dir=")); Serial.println((int)chosenDir);

        if (chosenDir == DIR_LEFT)             drive.spinLeft(SPEED_TURN);
        else if (chosenDir == DIR_RIGHT)       drive.spinRight(SPEED_TURN);
        else if (chosenDir == DIR_TURN_AROUND) drive.spinRight(SPEED_TURN);  // ~180° turn
        avoidState = A_TURN; avoidTime = now;
      }
      break;

    case A_TURN: {
      unsigned long turnTime = (chosenDir == DIR_TURN_AROUND) ? 900 : 450;   // ~180° / ~90°
      if (chosenDir == DIR_FORWARD || elapsed > turnTime) {
        drive.stop();
        avoidState = A_CRUISE;
      }
      break;
    }
  }
}

// =============================================================================
//  MODE 2: LINE FOLLOWING (PID)
// =============================================================================
void followLine()
{
  unsigned long now = millis();
  if (now - lastPidTime < 10) return;                     // 100 Hz control loop
  float dt = (now - lastPidTime) / 1000.0f;
  lastPidTime = now;

  bool left   = digitalRead(PIN_IR_LEFT);
  bool center = digitalRead(PIN_IR_CENTER);
  bool right  = digitalRead(PIN_IR_RIGHT);

  int error = lineError(left, center, right, lastLineError);
  lastLineError = error;

  if (left && center && right) {                          // Thick cross line = finish
    drive.brake();
    return;
  }

  float correction = linePid.update((float)error, dt);
  int leftSpeed, rightSpeed;
  // Line lost (±3): no forward speed, spin in place to find it
  int base = (abs(error) == 3) ? 0 : SPEED_LINE;
  differentialSpeeds(base, correction, leftSpeed, rightSpeed);
  drive.tank(leftSpeed, rightSpeed);
}

// =============================================================================
//  MODE 3: MANUAL BLUETOOTH DRIVING
// =============================================================================
void bluetoothDrive(const Command& k)
{
  switch (k.type) {
    case CMD_FORWARD:       drive.forward(btSpeed);  break;
    case CMD_BACK:          drive.backward(btSpeed); break;
    case CMD_LEFT:          drive.spinLeft(btSpeed); break;
    case CMD_RIGHT:         drive.spinRight(btSpeed); break;
    case CMD_FORWARD_LEFT:  drive.tank(btSpeed / 3, btSpeed); break;
    case CMD_FORWARD_RIGHT: drive.tank(btSpeed, btSpeed / 3); break;
    case CMD_STOP:          drive.stop(); break;
    case CMD_SPEED:         btSpeed = k.value; break;
    default: break;
  }
}

// =============================================================================
//  Shared: read commands (in every mode)
// =============================================================================
void readCommands()
{
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    Command k = decodeCommand(c);
    if (k.type == CMD_NONE) continue;
    lastCommandTime = millis();

    if (k.type == CMD_MODE)           { nextMode(); continue; }
    if (k.type == CMD_EMERGENCY_STOP) { setMode(MODE_IDLE); continue; }
    if (k.type == CMD_STATUS) {
      Serial.print(F("Mode=")); Serial.print(MODE_NAME[mode]);
      Serial.print(F(" Battery=")); Serial.print(batteryVoltage(), 2);
      Serial.print(F("V Left=")); Serial.print(drive.leftSpeed());
      Serial.print(F(" Right=")); Serial.println(drive.rightSpeed());
      continue;
    }
    if (mode == MODE_BLUETOOTH) bluetoothDrive(k);
  }
}

void readButton()
{
  int b = digitalRead(PIN_MODE_BUTTON);
  if (b == LOW && buttonPrev == HIGH && millis() - buttonTime > 250) {
    buttonTime = millis();
    nextMode();
  }
  buttonPrev = b;
}

void checkBattery()
{
  if (millis() - lastBatteryCheck < 2000) return;
  lastBatteryCheck = millis();
  float v = batteryVoltage();
  // With no battery (powered over USB) about 0 V is read: don't warn
  bool low = (v > 1.0f && v < BATTERY_LOW_V);
  if (low && !batteryLow) {
    Serial.print(F("WARNING: low battery! ")); Serial.println(v, 2);
    beep(3);
  }
  batteryLow = low;
}

// =============================================================================
void setup()
{
  Serial.begin(SERIAL_BAUD);
  pinMode(PIN_MODE_BUTTON, INPUT_PULLUP);
  pinMode(PIN_IR_LEFT, INPUT);
  pinMode(PIN_IR_CENTER, INPUT);
  pinMode(PIN_IR_RIGHT, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  drive.begin();
  sonar.begin();
  pan.attach(PIN_SERVO);
  pan.write(SERVO_CENTER);

  Serial.println(F("Autonomous robot car ready. Use the mode button or 'M' to pick a mode."));
  Serial.println(F("Commands: F B L R G I S, 0-9 speed, M mode, X emergency stop, ? status"));
  beep(1);
}

void loop()
{
  readCommands();
  readButton();
  checkBattery();

  // Status LED: slow blink when idle, fast blink when running
  digitalWrite(PIN_LED, (millis() / (mode == MODE_IDLE ? 500 : 120)) % 2);

  switch (mode) {
    case MODE_IDLE:
      drive.stop();
      break;

    case MODE_OBSTACLE:
      avoidObstacles();
      break;

    case MODE_LINE:
      followLine();
      break;

    case MODE_BLUETOOTH:
      // Lost connection or no commands: don't let the robot run away
      if (millis() - lastCommandTime > BT_TIMEOUT_MS) drive.stop();
      // Even when driven manually, don't hit what is right in front
      if (drive.leftSpeed() > 0 && drive.rightSpeed() > 0) {
        float front = sonar.readCm();
        if (front > 0 && front < OBSTACLE_TOO_CLOSE_CM) drive.brake();
      }
      break;
  }
}
