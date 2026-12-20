// Host tests for decisions, PID and command decoding. Run: ./run_tests.sh
#include <cstdio>
#include <cmath>
#include "Decisions.h"
#include "PID.h"
#include "Command.h"

int failures = 0;
#define CHECK(x, m) do { if(!(x)) { printf("FAIL: %s\n", m); failures++; } else printf("  ok: %s\n", m); } while(0)

int main()
{
  printf("Obstacle escape direction\n");
  CHECK(chooseEscape(10, 50, 10, 25) == DIR_FORWARD,  "Front clear -> forward");
  CHECK(chooseEscape(80, 15, 30, 25) == DIR_LEFT,     "Left more open -> left");
  CHECK(chooseEscape(30, 15, 90, 25) == DIR_RIGHT,    "Right more open -> right");
  CHECK(chooseEscape(12, 10, 8, 25)  == DIR_TURN_AROUND, "All blocked -> turn around");
  CHECK(chooseEscape(-1, 15, 40, 25) == DIR_LEFT,     "Left out of range = wide open -> left");
  CHECK(chooseEscape(20, -1, 20, 25) == DIR_FORWARD,  "Front out of range -> forward");

  printf("Line error\n");
  CHECK(lineError(0,1,0,0) == 0,  "Centered -> 0");
  CHECK(lineError(1,1,0,0) == -1, "Slightly left -> -1");
  CHECK(lineError(1,0,0,0) == -2, "Far left -> -2");
  CHECK(lineError(0,0,1,0) == 2,  "Far right -> +2");
  CHECK(lineError(0,0,0,-2) == -3, "Lost, last seen left -> -3");
  CHECK(lineError(0,0,0,1) == 3,   "Lost, last seen right -> +3");

  printf("Differential speeds\n");
  int l, r;
  differentialSpeeds(130, -50, l, r);
  CHECK(l == 80 && r == 180, "Line on the left: left slower, right faster");
  differentialSpeeds(200, 100, l, r);
  CHECK(l == 255 && r == 100, "Clamped at 255");

  printf("PID\n");
  PID p(2.0, 0.0, 0.0, 100);
  CHECK(fabs(p.update(10, 0.01) - 20) < 1e-4, "P only: 2 x 10 = 20");
  CHECK(fabs(p.update(100, 0.01) - 100) < 1e-4, "Output limit 100");
  PID d(0, 0, 1.0, 1000);
  d.update(0, 0.01);
  CHECK(fabs(d.update(1, 0.01) - 100) < 1e-3, "D term: (1-0)/0.01 = 100");
  PID i(0, 10.0, 0, 50);
  for (int k = 0; k < 1000; k++) i.update(1, 0.01);
  CHECK(fabs(i.update(1, 0.01) - 50) < 1e-3, "I term anti-windup: stays at 50");

  printf("Bluetooth commands\n");
  CHECK(decodeCommand('F').type == CMD_FORWARD, "F -> forward");
  CHECK(decodeCommand('s').type == CMD_STOP, "s -> stop");
  Command k = decodeCommand('9');
  CHECK(k.type == CMD_SPEED && k.value == 255, "9 -> speed 255");
  CHECK(decodeCommand('0').value == 75, "0 -> speed 75");
  CHECK(decodeCommand('Z').type == CMD_NONE, "Unknown -> none");

  printf(failures ? "\n%d TESTS FAILED\n" : "\nALL TESTS PASSED\n", failures);
  return failures != 0;
}
