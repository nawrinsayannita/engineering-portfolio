#include <Servo.h>

// PROJECT 03: STABILIZED TOUCHLESS ACTUATED BARRIER
Servo barrierServo;
int servoPin = 9;         // Servo Signal -> D9 (~PWM)
int trigPin = 11;         // Ultrasonic TRIG -> D11
int echoPin = 12;         // Ultrasonic ECHO -> D12
int redLed = 8;           // Red LED 1 ("Stop" / Closed) -> D8
int greenLed = 2;         // Red LED 2 ("Go" / Open) -> D2
int shutdownSwitch = 4;   // Rocker Switch -> D4 (other pin to GND rail)

int triggerDistance = 13; // Opens within 13 cm
int closedAngle = 50;     // Barrier flat (closed)
int openAngle = 0;        // Barrier upright (open)
int currentAngle = 50;

bool barrierOpen = false;
int clearCount = 0;       // Prevents 1-frame sensor glitches from dropping the gate early

void moveBarrierSmoothly(int targetAngle) {
  if (currentAngle < targetAngle) {
    for (int pos = currentAngle; pos <= targetAngle; pos += 3) {
      barrierServo.write(pos);
      delay(25);
    }
  } else {
    for (int pos = currentAngle; pos >= targetAngle; pos -= 3) {
      barrierServo.write(pos);
      delay(25);
    }
  }
  currentAngle = targetAngle;
  barrierServo.write(currentAngle);
}

int readDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 999; // Ignore missed echoes instead of returning 0
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(9600);
  barrierServo.attach(servoPin);
  barrierServo.write(closedAngle);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(shutdownSwitch, INPUT_PULLUP);

  Serial.println("Barrier Ready: Closed (Stop LED ON)");
}

void loop() {
  // 1. Check Rocker Switch for Complete Shutdown
  if (digitalRead(shutdownSwitch) == LOW) {
    if (currentAngle != closedAngle) {
      moveBarrierSmoothly(closedAngle);
    }
    barrierOpen = false;
    clearCount = 0;
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, LOW);
    Serial.println("SYSTEM SHUTDOWN: ALL OFF");
    delay(150);
    return;
  }

  // 2. Measure Distance cleanly
  int distance = readDistanceCM();
  bool objectInZone = (distance <= triggerDistance);

  // 3. Barrier & Signal Control
  if (!barrierOpen) {
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);

    if (objectInZone) {
      barrierOpen = true;
      clearCount = 0;
      digitalWrite(redLed, LOW);
      digitalWrite(greenLed, HIGH);
      Serial.println(">> Approach Detected! Lifting Barrier...");
      moveBarrierSmoothly(openAngle);
    }
  } else {
    // Require 5 consecutive clear readings (~0.5s) + 1s pause before closing
    if (!objectInZone) {
      clearCount++;
      if (clearCount >= 5) {
        delay(1000);
        Serial.println(">> Path Cleared! Lowering Barrier...");
        moveBarrierSmoothly(closedAngle);
        barrierOpen = false;
        clearCount = 0;
        digitalWrite(greenLed, LOW);
        digitalWrite(redLed, HIGH);
      }
    } else {
      clearCount = 0; // Reset if object is still there
    }
  }

  delay(80);
}
