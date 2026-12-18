# 01 — Ultrasonic Proximity Indicator

## What It Does
Uses an HC-SR04 ultrasonic sensor to measure distance with sound waves and turns on a Red LED whenever an object stays within 25 cm.

## Wiring Map

| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| HC-SR04 Ultrasonic | `VCC` | `5V` |
| HC-SR04 Ultrasonic | `GND` | `GND` |
| HC-SR04 Ultrasonic | `TRIG` | `D8` |
| HC-SR04 Ultrasonic | `ECHO` | `D10` |
| 5mm Red LED | Long leg (`+`) via `220 Ω` resistor | `D7` |
| 5mm Red LED | Short leg (`-`) | `GND` |

## Notes
* A `220 Ω` resistor is placed in series with the Red LED to limit current and prevent it from burning out.
* The HC-SR04 has a ~2–3 cm blind spot directly in front of the sensor.
### **Why ultrasonic?**

➡️ **Sonic** = Sound. Just like bats and dolphins, this sensor measures distance by sending out a sound pulse and timing how fast the echo bounces back.

➡️ **Ultra** =  Used to state capability beyond standard human or physical limits. Here, it's hearing.

https://github.com/user-attachments/assets/0e809c35-b150-47fb-8ffd-2e12b850c8e7

## **Development & Testing**

• **Code**: Generated with AI to match my chosen pins (TRIG on D8, ECHO on D10, LED on D7), and adjusted the preferred trigger distance after testing on my desk.

• **Troubleshooting**: Used Arduino's Serial Monitor to confirm the sensor was reading real distances while fixing the breadboard LED wiring and USB port lock.
