// =============================================================================
//  Command.h – Bluetooth (HC-05) / serial command decoder
//  Android "Arduino Bluetooth RC Car" style apps send single letters:
//    F forward, B back, L left, R right, G forward-left, I forward-right, S stop
//    0-9 speed level, q full speed
//  Extra commands in this project:
//    M -> next mode,  X -> emergency stop,  ? -> status report
// =============================================================================
#pragma once

enum CommandType {
  CMD_NONE, CMD_FORWARD, CMD_BACK, CMD_LEFT, CMD_RIGHT, CMD_FORWARD_LEFT, CMD_FORWARD_RIGHT,
  CMD_STOP, CMD_SPEED, CMD_MODE, CMD_EMERGENCY_STOP, CMD_STATUS
};

struct Command {
  CommandType type;
  int value;      // 0-255 for CMD_SPEED
};

Command decodeCommand(char c);   // Hardware independent, testable
