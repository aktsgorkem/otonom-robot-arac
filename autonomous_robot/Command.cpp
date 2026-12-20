#include "Command.h"

Command decodeCommand(char c)
{
  Command k = { CMD_NONE, 0 };
  switch (c) {
    case 'F': case 'f': k.type = CMD_FORWARD; break;
    case 'B': case 'b': k.type = CMD_BACK;    break;
    case 'L': case 'l': k.type = CMD_LEFT;    break;
    case 'R': case 'r': k.type = CMD_RIGHT;   break;
    case 'G': case 'g': k.type = CMD_FORWARD_LEFT;  break;
    case 'I': case 'i': k.type = CMD_FORWARD_RIGHT; break;
    case 'S': case 's': k.type = CMD_STOP;    break;
    case 'M': case 'm': k.type = CMD_MODE;    break;
    case 'X': case 'x': k.type = CMD_EMERGENCY_STOP; break;
    case '?':           k.type = CMD_STATUS;  break;
    case 'q':           k.type = CMD_SPEED; k.value = 255; break;
    default:
      if (c >= '0' && c <= '9') {
        k.type = CMD_SPEED;
        k.value = 75 + (c - '0') * 20;   // 0 -> 75, 9 -> 255
      }
  }
  return k;
}
