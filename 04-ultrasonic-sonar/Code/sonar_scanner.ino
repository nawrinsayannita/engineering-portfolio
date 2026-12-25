#include <Servo.h>

// PROJECT 04: 180° ULTRASONIC SONAR SCANNER
Servo radarServo;
int servoPin = 11;        // Servo Signal -> D11 (~PWM)
int trigPin = 5;          // Ultrasonic TRIG -> D5
int echoPin = 3;          // Ultrasonic ECHO -> D3
int warningLed = 8;       // Red Warning LED (via 220Ω) -> D8

int outerZone = 22;       // Outer boundary in cm (Solid ON)
int innerZone = 12;       // Inner safety boundary in cm (Progressive Blink)

unsigned long lastBlinkTime = 0;
unsigned long lastSeenTime = 0;
int activeDistance = 999;

int readDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 15000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void updateAlertLED(int distance) {
  if (distance <= innerZone) {
    unsigned long blinkInterval;
    if (distance > 9) {
      blinkInterval = 180;      // 10–12 cm
    } else if (distance > 6) {
      blinkInterval = 110;      // 7–9 cm
    } else if (distance > 3) {
      blinkInterval = 55;       // 4–6 cm
    } else {
      blinkInterval = 25;       // <= 3 cm
    }

    if (millis() - lastBlinkTime >= blinkInterval) {
      digitalWrite(warningLed, !digitalRead(warningLed));
      lastBlinkTime = millis();
    }
  } else if (distance <= outerZone) {
    digitalWrite(warningLed, HIGH); // 13–22 cm: Solid ON
  } else {
    digitalWrite(warningLed, LOW);  // Outside 22 cm: OFF
  }
}

void scanAtAngle(int angle) {
  radarServo.write(angle);

  unsigned long start = millis();
  while (millis() - start < 8) {
    updateAlertLED(activeDistance);
  }

  int distance = readDistanceCM();

  if (distance <= outerZone) {
    activeDistance = distance;
    lastSeenTime = millis();
  } else if (millis() - lastSeenTime > 650) {
    activeDistance = 999;
  }

  updateAlertLED(activeDistance);

  Serial.print(angle);
  Serial.print(",");
  Serial.print(distance);
  Serial.println(".");
}

void setup() {
  Serial.begin(115200);
  radarServo.attach(servoPin);
  radarServo.write(90);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(warningLed, OUTPUT);
  delay(400);
}

void loop() {
  for (int angle = 30; angle <= 150; angle += 1) {
    scanAtAngle(angle);
  }
  for (int angle = 150; angle >= 30; angle -= 1) {
    scanAtAngle(angle);
  }
}
