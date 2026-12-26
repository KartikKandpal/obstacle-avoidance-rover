/*
 * Obstacle Avoidance Rover
 * Arduino Uno + L298N + HC-SR04 + SG90 servo
 */
#include <Servo.h>

// Left motors
const int ENA = 5, IN1 = 7, IN2 = 8;
// Right motors
const int IN3 = 4, IN4 = 2, ENB = 6;
// Sensor and servo
const int TRIG = A0, ECHO = A1;
const int SERVO_PIN = 11;

// Settings you can tune
const int SPEED = 170;     // 0-255
const int SAFE_CM = 25;    // obstacle distance
const int TURN_MS = 400;   // turning time

Servo head;

// Speed from -255 (backward) to 255 (forward)
void setMotors(int left, int right) {
  digitalWrite(IN1, left > 0);
  digitalWrite(IN2, left < 0);
  digitalWrite(IN3, right > 0);
  digitalWrite(IN4, right < 0);
  analogWrite(ENA, abs(left));
  analogWrite(ENB, abs(right));
}

// Distance in centimetres
long readCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long us = pulseIn(ECHO, HIGH, 25000);
  if (us == 0) return 400;   // no echo: treat as clear
  return us / 58;
}

// Turn the sensor and measure
long lookAt(int angle) {
  head.write(angle);
  delay(400);
  return readCm();
}

void setup() {
  int outputs[] = {ENA, IN1, IN2, IN3, IN4, ENB, TRIG};
  for (int pin : outputs) pinMode(pin, OUTPUT);
  pinMode(ECHO, INPUT);

  head.attach(SERVO_PIN);
  head.write(90);   // look straight
  delay(1000);
}

void loop() {
  // Path clear: keep moving
  if (readCm() > SAFE_CM) {
    setMotors(SPEED, SPEED);
    delay(60);
    return;
  }

  // Obstacle: stop, then reverse
  setMotors(0, 0);
  delay(200);
  setMotors(-SPEED, -SPEED);
  delay(300);
  setMotors(0, 0);

  // Check both sides
  long left = lookAt(160);
  long right = lookAt(20);
  head.write(90);
  delay(300);

  // Turn towards more space
  if (left > right) {
    setMotors(-SPEED, SPEED);
  } else {
    setMotors(SPEED, -SPEED);
  }
  delay(TURN_MS);
  setMotors(0, 0);
}
