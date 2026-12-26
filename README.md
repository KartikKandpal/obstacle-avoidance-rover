# Obstacle Avoidance Rover 🤖

A 4-wheel Arduino rover that detects obstacles and steers around them on its own.

> Code rebuilt after the original was lost.

## Components
- Arduino Uno
- L298N motor driver
- HC-SR04 ultrasonic sensor
- SG90 servo
- 4 motors, wheels and chassis
- 2 × 18650 cells

## Wiring
| Part | Arduino pin |
|---|---|
| ENA, IN1, IN2 (left motors) | 5, 7, 8 |
| IN3, IN4, ENB (right motors) | 4, 2, 6 |
| TRIG, ECHO | A0, A1 |
| Servo signal | 11 |

All grounds are connected together.

## How it works
1. The rover drives forward while the path is clear.
2. If an obstacle is within 25 cm, it stops and reverses.
3. The servo turns the sensor left and right.
4. The rover turns towards the side with more space.

## Future upgrades
- Replace `delay()` with `millis()`
- Filter sensor readings
- Add wheel encoders and PID control
