# Obstacle Avoidance Rover 🤖
![Rover side view](rover.jpg)
![Rover top view](roverup.jpg)
A 4-wheel Arduino rover that avoids obstacles and shows its status on an LCD.


> Code rebuilt after the original was lost.

## Components
- Arduino Uno
- L298N motor driver
- HC-SR04 ultrasonic sensor
- SG90 servo
- 16x2 I2C LCD
- 4 motors, wheels and chassis
- 3 Li-ion cells with battery holder

## Chassis
3D printed chassis. Model files are in the [3d-models](3d-models) folder.

## Wiring
| Part | Arduino pin |
|---|---|
| ENA, IN1, IN2 (left motors) | 5, 7, 8 |
| IN3, IN4, ENB (right motors) | 4, 2, 6 |
| TRIG, ECHO | A0, A1 |
| Servo signal | 11 |
| LCD SDA, SCL | A4, A5 |

## How it works
1. Drives forward while the path is clear.
2. Stops and reverses when an obstacle is within 25 cm.
3. Scans left and right using the servo.
4. Turns towards the side with more space.
5. Shows status and distance on the LCD.

## Future upgrades
- Replace `delay()` with `millis()`
- Add wheel encoders and PID control
