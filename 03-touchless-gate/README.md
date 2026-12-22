# 03 — Touchless Actuated Barrier

## What It Does
Watches the entrance of a miniature barrier gate using an ultrasonic distance sensor. When an object enters within `13 cm`, the "Stop" LED turns off, the "Go" LED turns on, and a micro servo lifts the striped barrier arm smoothly from `50°` (closed) to `0°` (open). Once the path clears for 5 consecutive readings plus a `1-second` pause, the barrier lowers gently back to `50°` and switches back to the "Stop" LED—with a physical rocker switch for complete system shutdown.

## Wiring Map (Physical Build)

| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| MG90S Micro Servo | `VCC` (Red) / `GND` (Brown) | `5V` (Direct) / `GND` (Direct) |
| MG90S Micro Servo | `Signal` (Orange) | `D9` (`~` PWM) |
| HC-SR04 Ultrasonic | `VCC` / `GND` | `3.3V` rail / `GND` rail |
| HC-SR04 Ultrasonic | `TRIG` / `ECHO` | `D11` / `D12` |
| Red LED 1 ("Stop" / Closed) | Long leg (`+`) via `220 Ω` resistor | `D8` (Short leg to `GND` rail) |
| Red LED 2 ("Go" / Open) | Long leg (`+`) via `220 Ω` resistor | `D2` (Short leg to `GND` rail) |
| Rocker Switch (Shutdown) | Pin 1 / Pin 2 | `D4` (`INPUT_PULLUP`) / `GND` rail |

## Build & Troubleshooting Notes
* **Tinkercad vs. Physical Setup:** Since Tinkercad does not include physical gate parts, the rotating servo horn itself was treated as the barrier arm to verify the logic. Also, Tinkercad was used to test the logic; pins and thresholds differ from the physical build.
* **Custom Pin Assignments & Trigger Distance:** All Arduino pin numbers in the code were chosen and set to match the physical layout, and the `13 cm` trigger distance was selected based on real desk measurements of the booth entrance.
* **Finding the Real Servo Angles & Slower Speed:** Multiple angles had to be tested to find what sat flat horizontal and lifted noticeably upward—settling on `50°` for closed and `0°` for open. Because the initial movement was too fast, the code was updated with AI to step the servo in small `3°` increments (`25 ms` delay) so the paper arm opens and closes gently.
* **Repositioning the Ultrasonic Sensor:** The HC-SR04's initial mounting spot did not detect approaching objects reliably, so it was repositioned closer to the road surface facing the entrance.
* **Debugging the Open-Gate LED:** Getting the "Go" LED to turn on required troubleshooting across different resistors, breadboard columns, Arduino pins, jumper wires, and LEDs before discovering that both the original LED and a jumper wire were faulty. Replacing both resolved the issue, and since only working Red LEDs were available, two separate Red LEDs were used to indicate Stop (`D8`) and Go (`D2`).
* **Power Split:** The MG90S servo was powered directly from the Arduino's `5V` and `GND` pins while running the HC-SR04 and LEDs off the `3.3V` rail and second `GND` pin for stable operation.
* **Code:** Generated and adjusted with AI for ultrasonic distance filtering, slow servo stepping, dual-LED status signals, and a complete shutdown override switch.

## Limitations
* **No Object vs. Vehicle Classification:** The HC-SR04 only measures distance to solid surfaces, so any object entering the `13 cm` zone (a hand, battery cell, or toy car) triggers the barrier.
* **Single-Sensor Clearance:** Relies on a clear reading and a `1-second` pause on the entrance side rather than a second sensor past the barrier to confirm the object completely exited.



https://github.com/user-attachments/assets/473627c4-aca2-4f78-ac1f-874e66dffa47



https://github.com/user-attachments/assets/a9901464-d0d6-4e42-a6fe-bc2b93819e96

