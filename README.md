# Autonomous Robot Car

*[Türkçe](README.tr.md)*

A two-wheel Arduino robot that can dodge obstacles, follow a black line, or be driven from a phone
over Bluetooth. I wanted one project that covers the things every robotics club build ends up needing:
motor control, sensors, a state machine and a bit of PID.

## What it does

The robot has three modes and you cycle through them with a button (the buzzer beeps once per mode number):

- **Obstacle avoidance:** drives forward until the ultrasonic sensor sees something within 25 cm. Then it
  stops, turns the sensor left and right on a servo, and heads toward whichever side has more room.
  If it's boxed in on all sides it turns around.
- **Line following:** three IR sensors give a position error and a PID loop turns that into left/right
  wheel speeds. If the line disappears it spins toward the side where it last saw it.
- **Bluetooth:** drive it from any "Bluetooth RC car" app on Android. If the phone stops sending commands
  for a second, the car stops by itself.

In every mode it brakes if something is closer than 10 cm, and it warns when the battery gets low.

## Hardware

Arduino Uno, L298N motor driver, a 2WD chassis with two TT gear motors, HC-SR04 ultrasonic sensor
on an SG90 servo, three TCRT5000 line sensors, an HC-05 Bluetooth module and two 18650 cells.
Pin-by-pin wiring is in [docs/wiring.md](docs/wiring.md).

## Running it

1. Open `autonomous_robot/autonomous_robot.ino` in the Arduino IDE (the other files open as tabs).
2. Select **Arduino Uno** and upload. Unplug the HC-05's RX/TX while uploading, since it shares the Uno's
   only serial port.
3. Try it with the wheels off the ground first; if a wheel spins the wrong way, swap that motor's wires.

Bluetooth commands: `F B L R` move, `G I` curve, `S` stop, `0`–`9` speed, `M` next mode, `X` emergency stop,
`?` status.

## The tricky parts

- **Not using `delay()`.** Obstacle avoidance has to wait for the servo to turn before each measurement.
  With `delay()` the robot would ignore the mode button and the emergency stop while it's "looking around",
  so I wrote it as a small state machine driven by `millis()` and the loop never blocks.
- **Noisy distance readings.** The HC-SR04 is known for returning a random 0 or 400 cm now and then. Taking
  the median of three readings filters those out, so one bad reading can't make the car turn.
- **PID tuning.** The numbers in `Config.h` are a starting point, not final values. Every chassis behaves
  differently; [docs/pid-tuning.md](docs/pid-tuning.md) is the step-by-step method I'd use on a real track.

## Testing

The decision logic (escape direction, line error, PID, command decoding) has 23 unit tests that run on a PC,
and the whole sketch is compiled and run against a fake Arduino API to catch mistakes:

```bash
cd test && ./run_tests.sh
```

So far it has been tested this way, in simulation, not on an assembled car.

## What's next

Wheel encoders for straighter driving, an MPU6050 gyro for exact 90° turns, and counting junctions so it can
solve a simple maze.

---
*This is a study project. I wrote it together with Claude, an AI assistant, and I'm using it to learn how
each part works.*
