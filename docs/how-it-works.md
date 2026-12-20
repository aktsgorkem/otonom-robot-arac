# How It Works

## 1. Why no `delay()`?

At the same time the robot has to listen for commands, watch the button, check the battery and drive.
With `delay(500)` it would miss a Bluetooth command or the emergency stop for half a second.
Instead every job is split into small steps that check "how much time has passed?" with `millis()`.

## 2. Obstacle avoidance state machine

```
          obstacle < 10 cm         400 ms
 ┌────────┐ ─────────────► ┌────────┐ ──────► ┌───────────┐ 350 ms ┌────────────┐ 500 ms ┌────────┐
 │ CRUISE │                │ BACKUP │         │ LOOK_LEFT │ ─────► │ LOOK_RIGHT │ ─────► │ DECIDE │
 └────────┘ ───────────────────────────────►  └───────────┘        └────────────┘        └────────┘
     ▲        obstacle < 25 cm                                                              │
     │                                 turn time elapsed     ┌──────┐                       │
     └───────────────────────────────────────────────────────│ TURN │◄──────────────────────┘
                                                             └──────┘
```

`chooseEscape()` rules:
- Front clear beyond 25 cm → forward
- Left and right both blocked → turn around (180°)
- Otherwise → turn 90° toward the more open side
- No echo at all (−1) counts as "wide open"

Turn angles are set by time (450 ms ≈ 90°). That depends on the motors, battery and floor;
adjust it in the `A_TURN` case of `autonomous_robot.ino`.

## 3. Line following and PID

The sensors produce an **error** from −3 to +3. Zero means the line is centered.

```
correction  = Kp·error + Ki·∫error·dt + Kd·(Δerror / dt)
left motor  = base speed + correction
right motor = base speed − correction
```

- **P:** correct in proportion to how far off you are. Too large and the robot zig-zags.
- **D:** reacts to how fast the error changes and damps the zig-zag (like a shock absorber).
- **I:** removes a constant drift (one motor stronger than the other). Usually left at 0 with 3 sensors.

The control loop runs at 100 Hz (every 10 ms) and `dt` is computed from the real elapsed time.

## 4. Distance

```
distance (cm) = echo time (µs) × 0.0343 / 2
```
Sound travels at 343 m/s and goes there and back, hence the division by two.
Three readings are taken and the **median** is used, so one bad reading (0 or 400 cm) doesn't trigger a turn.

## 5. Battery voltage

```
V_battery = ADC × (5 / 1023) × (R1 + R2) / R2
```
With 10k + 10k the ratio is 2. For 2 × 18650 cells, below 6.6 V is treated as low (3.3 V per cell).
