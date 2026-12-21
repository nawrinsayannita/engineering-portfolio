#include <Servo.h>

// PROJECT 02: SMOOTH RADAR PRESENCE & DARKNESS LIGHT WITH ROCKER OVERRIDE
Servo scannerServo;
int servoPin = 11;      // Servo Signal -> D11 (~PWM)
int ldrPin = A0;        // LDR Module AO -> A0
int trigPin = 8;        // Ultrasonic TRIG -> D8
int echoPin = 10;       // Ultrasonic ECHO -> D10
int switchPin = 3;      // Rocker Switch -> D3 (other pin to GND)
int ledPin = 7;         // Red LED (via 220Ω resistor) -> D7

int lightThreshold = 600;   // Midpoint calibrated for your room
int distanceThreshold = 40; // Presence range in cm

int angle = 30;
int stepDir = 5;            // Smaller 5° steps = smoother, steadier scan
unsigned long lastSeenTime = 0; // Remembers when someone was last spotted

void setup() {
  Serial.begin(9600);
  scannerServo.attach(servoPin);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(switchPin, INPUT_PULLUP);
}

void loop() {
  // 1. Check Rocker Switch for Manual Override (LOW = connected to GND = Forced OFF)
  if (digitalRead(switchPin) == LOW) {
    digitalWrite(ledPin, LOW);
    Serial.println("MANUAL OVERRIDE: FORCED OFF");
    delay(150);
    return;
  }

  // 2. Move Servo smoothly and let it settle before pinging
  scannerServo.write(angle);
  delay(80); // Longer pause stops vibration before ultrasonic ping

  // 3. Read Physical LDR Brightness & Ultrasonic Distance
  int lightValue = analogRead(ldrPin);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  int distance = duration * 0.034 / 2;

  Serial.print("Angle: "); Serial.print(angle);
  Serial.print("° | Light: "); Serial.print(lightValue);
  Serial.print(" | Dist: "); Serial.println(distance);

  // 4. If BOTH Dark AND Someone Within 40 cm, reset the 2-second hold timer
  if (lightValue > lightThreshold && distance > 0 && distance <= distanceThreshold) {
    lastSeenTime = millis();
  }

  // Keep LED ON for 2000 ms (2 seconds) after last detection, or OFF if bright
  if (lightValue > lightThreshold && (millis() - lastSeenTime < 2000) && lastSeenTime > 0) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  // 5. Advance to next angle
  angle += stepDir;
  if (angle >= 150 || angle <= 30) {
    stepDir = -stepDir;
  }
}
