#include "Decisions.h"

static float openIfNone(float d) { return (d < 0) ? 400.0f : d; }   // Out of range = very far

EscapeDirection chooseEscape(float left, float front, float right, float nearThreshold)
{
  front = openIfNone(front);
  left  = openIfNone(left);
  right = openIfNone(right);

  if (front >= nearThreshold) return DIR_FORWARD;                       // Path is clear
  if (left < nearThreshold && right < nearThreshold) return DIR_TURN_AROUND;  // Dead end
  return (left >= right) ? DIR_LEFT : DIR_RIGHT;                        // Go to the more open side
}

int lineError(bool left, bool center, bool right, int lastError)
{
  if (left && center && right) return 0;
  if (!left && center && !right) return 0;
  if (left && center)  return -1;
  if (center && right) return 1;
  if (left)            return -2;
  if (right)           return 2;
  // No sensor sees the line: turn hard toward where it was last seen
  if (lastError < 0)   return -3;
  if (lastError > 0)   return 3;
  return 0;
}

int clampInt(int value, int lo, int hi)
{
  if (value < lo) return lo;
  if (value > hi) return hi;
  return value;
}

// Negative error (line on the left) -> negative correction -> left slows, right speeds up -> turns left
void differentialSpeeds(int base, float correction, int &left, int &right)
{
  left  = clampInt((int)(base + correction), -255, 255);
  right = clampInt((int)(base - correction), -255, 255);
}
