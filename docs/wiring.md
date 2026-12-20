# Wiring

| Part | Pin | Arduino |
|---|---|---|
| L298N ENA (left speed, remove jumper) | ENA | D5 (PWM) |
| L298N IN1 / IN2 (left direction) | IN1, IN2 | D7, D8 |
| L298N ENB (right speed, remove jumper) | ENB | D6 (PWM) |
| L298N IN3 / IN4 (right direction) | IN3, IN4 | D9, D4 |
| L298N 12V input | +12V | Battery + (7.4 V) |
| L298N GND | GND | Battery − **and** Arduino GND (common ground is required) |
| L298N 5V output | 5V | Arduino 5V (the L298N regulator supplies it when the battery is 7–12 V) |
| HC-SR04 | TRIG / ECHO | D12 / D11 |
| SG90 servo signal | orange | D10 |
| Line sensors left / center / right | OUT | A2 / A3 / A4 |
| HC-05 TX | TX | D0 (RX) |
| HC-05 RX | RX | D1 (TX) – **through a 1 kΩ / 2 kΩ voltage divider** |
| Mode button | | D2 ↔ GND |
| Buzzer | + | D3 |
| Battery sense | | Battery + → 10 kΩ → **A0** → 10 kΩ → GND |

## Things to watch

1. **Common ground:** motor driver, Arduino and sensors must share GND. This is the most common mistake.
2. **Servo noise:** if the Arduino resets when the servo moves, add a 470 µF capacitor between 5V and GND.
3. **HC-05 voltage:** its RX pin is 3.3 V logic. Driving it straight from the Arduino's 5 V TX can damage it over time.
4. **Battery divider:** 7.4 V → 3.7 V on A0 after the divider, which is safe. For a 12 V pack use 20k / 10k and set
   `BATTERY_DIVIDER_RATIO = 3.0` in `Config.h`.
5. **Line sensors:** turn the module's trimmer so the LED is off on white and on over black tape.
