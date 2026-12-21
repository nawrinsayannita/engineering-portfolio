# 02 — Motion & Darkness Light (Rocker Switch Override)

## What It Does
Sweeps an ultrasonic distance sensor across a 120° arc (`30°` to `150°`) using a micro servo while monitoring room brightness with an LDR module. When the room is dark and presence is detected within `40 cm`, the Red LED turns on and holds for 2 seconds—with a physical rocker switch to manually force the light off anytime.

## Wiring Map

| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| MG90S Micro Servo | `VCC` (Red) | `5V` (Direct header) |
| MG90S Micro Servo | `GND` (Brown) | `GND` (Direct header) |
| MG90S Micro Servo | `Signal` (Orange) | `D11` (`~` PWM) |
| LDR Light Sensor | `VCC` / `GND` | `3.3V` rail / `GND` rail |
| LDR Light Sensor | `AO` (Analog Out) | `A0` |
| HC-SR04 Ultrasonic | `VCC` / `GND` | `3.3V` rail / `GND` rail |
| HC-SR04 Ultrasonic | `TRIG` / `ECHO` | `D8` / `D10` |
| Rocker Switch | Pin 1 / Pin 2 | `D3` / `GND` rail |
| 5mm Red LED | Long leg (`+`) via `220 Ω` resistor | `D7` |
| 5mm Red LED | Short leg (`-`) | `GND` rail |


## Why a Voltage Divider Is Needed (for the light sensor)
The Arduino's `Analog` pin measures voltage (`0V` to `5V`), not resistance directly. Because a bare LDR only changes its resistance in response to light, it is paired in series with a fixed `10 kΩ` resistor between `5V` and `GND` to form a voltage divider, with `A0` reading the midpoint voltage:

* **Bright Light:** The LDR's resistance drops low, allowing `5V` to pull the midpoint (`A pin`) high.
* **Darkness:** The LDR's resistance rises high, allowing the `10 kΩ` resistor to pull the midpoint (`A pin`) down toward `0V`.
* **Physical Hardware Note:** On the physical desk build, the **pre-built LDR sensor module** already includes this series resistor on its PCB, outputting the divided midpoint voltage directly through its `Analog` pin.

## Build & Troubleshooting Notes
* **Simulation vs. Physical Build:** The Tinkercad simulation was not wired pin-for-pin identically to the desk prototype—it was used solely as a conceptual sandbox to verify the circuit logic, voltage divider behavior, and threshold rules before assembling the physical hardware.
* **Power Split for Servo Stability:** The MG90S servo only vibrated when powered through the breadboard rails alongside the sensors. Connecting the servo directly to the Arduino's `5V` and `GND` pins while running the LDR, HC-SR04, and LED off the `3.3V` rail and second `GND` pin solved the voltage drop and kept sensor readings clean.  While standard HC-SR04 datasheets specify 5V, this module operated reliably at 3.3V for short-range (40 cm) desk detection, keeping the sensor rail isolated from servo motor noise.
* **Servo Centering & Mounting:** Centered the servo electronically at `90°` before attaching the double-arm horn so the mounted HC-SR04 sweeps symmetrically from `30°` to `150°` in `5°` steps.
* **Testing Without a Multimeter:** Before wiring the rocker switch into `D3`, I tested its ON/OFF orientation by building a simple test loop with the Arduino, LED, and resistor to see which side completed the circuit.
* **Light Threshold Calibration:** Tested during midday light, so I adjusted the threshold to `450` for afternoon testing (whereas `600` works cleanly in complete darkness).
* **Code:** Generated with AI to combine servo sweeping, analog light sensing (`A0`), ultrasonic presence checks (`D8`/`D10`) with a 2-second hold timer, and a manual override switch (`D3`).
  
https://github.com/user-attachments/assets/20971754-146a-4fd3-893a-d7b9789c3025
