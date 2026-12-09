#include <Servo.h>

Servo lidMotor;

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;

const int openAngle = 90;
const int closeAngle = 0;
const int detectionDistance = 20;

unsigned long lastDetection = 0;

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lidMotor.attach(servoPin);
  lidMotor.write(closeAngle);

  lastDetection = millis() - 3000;

  Serial.begin(9600);
}

void loop() {
  int distance = getDistance();

  if (distance > 0 &&
      distance <= detectionDistance) {
    lastDetection = millis();
  }

  if (millis() - lastDetection < 3000) {
    lidMotor.write(openAngle);
  } else {
    lidMotor.write(closeAngle);
  }

  delay(100);
}