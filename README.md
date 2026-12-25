# Engineering Portfolio

A documentation tracking how I wired components, programmed an Arduino Uno, and tested working robot and electronics prototypes.

## Hardware Platform
* **Microcontroller:** Arduino Uno R3 (ATmega328P)
* **Sensors:** HC-SR04 Ultrasonic Distance Sensor, IR Obstacle/Line Modules (x2), LDR Photoresistor Module
* **Actuators:** MG90S Metal-Gear Micro Servo, DC Gear Motors (2WD Chassis), L298N Dual H-Bridge Motor Driver
* **Power System:** 2S 18650 Li-ion Battery Pack (7.4V nominal / 8.4V peak)

## Build Log

| ID | Project | Core Concepts | Status |
| :--- | :--- | :--- | :--- |
| `01` | [Ultrasonic Proximity Indicator](./01-ultrasonic-proximity-led) | Ultrasonic distance sensing, LED alert control, resistor protection | Completed ✅|
| `02` | [Presence & Darkness Light](./02-ldr-ambient-light) | Analog light sensing, ultrasonic presence detection, manual override| Completed ✅|
| `03` | [Touchless Actuated Barrier](./03-touchless-gate) | Servo angle stepping, ultrasonic trigger detection, dual-LED status signals | Completed ✅ |
| `04` | [180° Ultrasonic SONAR](./04-ultrasonic-sonar) | Sweeping servo kinematics, serial telemetry, Processing SONAR plot | Completed ✅ |
| `05` | [Autonomous Line Follower](./05-line-following-robot) | Dual-IR Differential Steering, L298N H-Bridge Control | Planned |
| `06` | [Autonomous Obstacle Avoider](./06-obstacle-avoiding-robot) | Active Environment Scanning, Autonomous Path Selection | Planned |
| `07`| [Bidirectional Railway Crossing Gate](./07-bidirectional-railway-crossing-gate) | Servo barrier control, dual-IR latching detection,                                   Red/Green signal logic| planned |


