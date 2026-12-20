# PID Tuning on a Track

1. In `Config.h` set `LINE_KI = 0`, `LINE_KD = 0`, `LINE_KP = 20`. Start with `SPEED_LINE = 100`.
2. Run the robot on the track.
   - Misses the line in corners → **increase Kp** (steps of 5).
   - Wobbles left and right on straights → Kp is too high, lower it a bit.
3. Bring Kp to the point where it takes the corners but still wobbles.
4. Increase **Kd** starting at 5. The wobble fades. If the robot starts to jitter, back off.
5. Once both are settled, raise `SPEED_LINE` by 10 at a time and retune Kp and Kd slightly at each speed.
6. If it keeps drifting to one side on straights, try a small **Ki** (0.5 – 2).

Write every attempt down:

| Try | Speed | Kp | Kd | Ki | Result |
|---|---|---|---|---|---|
| 1 | 100 | 20 | 0 | 0 | Lost the line in a corner |
| 2 | 100 | 35 | 0 | 0 | Corners OK, wobbles |
| 3 | 100 | 35 | 15 | 0 | Smooth |
