#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int ENA = 5, IN1 = 7, IN2 = 8;   // left motors
const int IN3 = 4, IN4 = 2, ENB = 6;   // right motors
const int TRIG = A0, ECHO = A1;
const int SERVO_PIN = 11;

const int SPEED = 170;
const int SAFE_CM = 25;
const int TURN_MS = 400;

Servo head;
LiquidCrystal_I2C lcd(0x27, 16, 2);    // blank text? try 0x3F

void show(const char* status, long cm) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", status);
  lcd.setCursor(0, 0);
  lcd.print(line);
  snprintf(line, sizeof(line), "Dist: %3ld cm   ", cm);
  lcd.setCursor(0, 1);
  lcd.print(line);
}

void setMotors(int left, int right) {
  digitalWrite(IN1, left > 0);
  digitalWrite(IN2, left < 0);
  digitalWrite(IN3, right > 0);
  digitalWrite(IN4, right < 0);
  analogWrite(ENA, abs(left));
  analogWrite(ENB, abs(right));
}

long readCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 25000);
  if (us == 0) return 400;             // no echo: treat as clear
  return us / 58;
}

long lookAt(int angle) {
  head.write(angle);
  delay(400);
  return readCm();
}

void setup() {
  int outputs[] = {ENA, IN1, IN2, IN3, IN4, ENB, TRIG};
  for (int pin : outputs) pinMode(pin, OUTPUT);
  pinMode(ECHO, INPUT);
  lcd.init();
  lcd.backlight();
  head.attach(SERVO_PIN);
  head.write(90);
  show("Rover ready", readCm());
  delay(1000);
}

void loop() {
  long front = readCm();
  if (front > SAFE_CM) {
    show("Moving forward", front);
    setMotors(SPEED, SPEED);
    delay(100);
    return;
  }

  setMotors(0, 0);
  show("Obstacle!", front);
  delay(200);
  setMotors(-SPEED, -SPEED);
  delay(300);
  setMotors(0, 0);

  long left = lookAt(160);
  show("Checking left", left);
  long right = lookAt(20);
  show("Checking right", right);
  head.write(90);
  delay(300);

  if (left > right) {
    show("Turning left", left);
    setMotors(-SPEED, SPEED);
  } else {
    show("Turning right", right);
    setMotors(SPEED, -SPEED);
  }
  delay(TURN_MS);
  setMotors(0, 0);
}
