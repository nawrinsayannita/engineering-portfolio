# 02 — Motion & Darkness Light (Pushbutton Override)

## What It Does
Monitors both room brightness and nearby presence so the LED turns on automatically only when the room is dark and someone is nearby—with a physical pushbutton to manually force the light off anytime.

## Wiring Map

| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| LDR Light Sensor | `VCC` | `5V` |
| LDR Light Sensor | `GND` | `GND` |
| LDR Light Sensor | `AO` (Analog Out) | `A0` |
| HC-SR04 Ultrasonic | `VCC` | `5V` |
| HC-SR04 Ultrasonic | `GND` | `GND` |
| HC-SR04 Ultrasonic | `TRIG` | `D8` |
| HC-SR04 Ultrasonic | `ECHO` | `D10` |
| Pushbutton Switch | Leg 1 | `D4` |
| Pushbutton Switch | Diagonally opposite leg | `GND` |
| 5mm Red LED | Long leg (`+`) via `220 Ω` resistor | `D7` |
| 5mm Red LED | Short leg (`-`) | `GND` |

## Development & Testing
* **Code:** Generated with AI to combine analog light readings (`A0`), ultrasonic distance checks (`D8`/`D10`), and a pushbutton manual override (`D4`), then calibrated the light and distance cutoffs on my desk.
* **Key Notes:** Used `INPUT_PULLUP` on `D4` so the pushbutton works cleanly with two wires and no extra resistor.
