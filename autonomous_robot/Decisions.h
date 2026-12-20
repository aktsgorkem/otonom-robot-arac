// =============================================================================
//  Decisions.h – hardware-independent decision functions
//  These never read or write pins, so they can be tested on a PC.
// =============================================================================
#pragma once

enum EscapeDirection { DIR_FORWARD, DIR_LEFT, DIR_RIGHT, DIR_TURN_AROUND };

// Chooses where to go from the distances in three directions.
// distance < 0 -> no echo / out of range (treated as open space)
EscapeDirection chooseEscape(float left, float front, float right, float nearThreshold);

// Position error from the line sensors.
//   left center right -> error
//    0     1     0    ->  0   (centered)
//    1     1     0    -> -1   (line slightly to the left)
//    1     0     0    -> -2   (line far left)
//    0     1     1    -> +1
//    0     0     1    -> +2
//    0     0     0    -> line lost: hardest error toward the last known side (±3)
//    1     1     1    ->  0   (junction / finish line)
int lineError(bool left, bool center, bool right, int lastError);

// Clamp a value to [lo, hi]
int clampInt(int value, int lo, int hi);

// Left/right wheel speeds from a base speed plus a correction (differential drive)
void differentialSpeeds(int base, float correction, int &left, int &right);
