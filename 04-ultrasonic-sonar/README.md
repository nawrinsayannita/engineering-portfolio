# 04 — 180° Ultrasonic SONAR Scanner

## What It Does
Sweeps an ultrasonic sensor from `30°` to `150°` and sends live `angle,distance.` readings over USB to a Processing display on a laptop. The screen draws a green fan for open space, highlights objects within `22 cm` in orange/red, estimates horizontal width, and lights a Red warning LED on the breadboard (solidly on at `13–22 cm`, blinking faster inside `12 cm`).

## Wiring Map (Physical Build)

| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| MG90S Micro Servo | `VCC` / `GND` | `5V` (Pin 1) / `GND` (Direct) |
| MG90S Micro Servo | `Signal` | `D11` (`~` PWM) |
| HC-SR04 Ultrasonic | `VCC` / `GND` | `5V` (Second `5V` pin) / `GND` rail |
| HC-SR04 Ultrasonic | `TRIG` / `ECHO` | `D5` / `D3` |
| Red Warning LED | Long leg (`+`) via `220 Ω` resistor | `D8` (Short leg to `GND` rail) |

## Build & Troubleshooting Notes
* **Skipped Tinkercad:** Component wiring was already familiar from earlier builds, and Tinkercad cannot connect externally to Processing.
* **Dual `5V` Power Split:** Used one `5V` pin exclusively for the servo and the second `5V` pin on the Uno for the HC-SR04 and LED to prevent power drops.
* **Setup & Custom Pins:** Centered the servo at `90°` before mounting the sensor with foam padding and wire slack; all digital pins (`D11`, `D5`, `D3`, `D8`) were assigned manually.
* **Sweep & Screen Tuning:** Most debugging focused on smoothing the laptop SONAR sweep and steadying the LED alert. With AI guidance, USB data speed and screen updates were tuned to remove lag, a short hold timer kept the LED lit across sweeps, and warning zones were set to `22 cm` and `12 cm`.
* **Pragmatic Stopping Point:** The progressive LED blinking inside `12 cm` did not fully match the initial vision, as fast sweeping made blink speed changes hard to read. Rather than getting stuck perfecting it, the working version was kept to move forward.
* **Code:** Generated and tuned with AI for `1°` servo stepping, LED alert timing, USB data streaming, and Processing visualization.

## Limitations
* **Inaccurate Width Estimation:** Because the sensor is constantly moving, it does not scan object cleanly enough to give reliable width readings.
* **No Mass or Object Identification:** Echo timing only measures distance to a surface, not object weight or identity.
* **Unexplained LED Dimming:** The Red LED grew dimmer over extended testing, and the exact cause could not be determined.



https://github.com/user-attachments/assets/347f7d1e-dbf3-4a97-8dfc-815cbfa424d3



https://github.com/user-attachments/assets/307aae65-c474-4af5-9301-8671a9208f7c



