# 02 — Presence & Darkness Light (Rocket Switch Override)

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
* **Physical Hardware Note:** On the physical desk build, the **pre-built LDR sensor module** already includes this series resistor , outputting the divided midpoint voltage directly through its `Analog` pin.

## Build & Troubleshooting Notes
• **Simulation vs. Physical Build:** Tinkercad was used to test the logic; pins and thresholds differ from the physical build.
  
• **Fixing the Shaky Servo (Power Split):** At first, the MG90S servo just vibrated instead of moving smoothly because it was sharing power with the sensors on the breadboard. Plugging the servo directly into the Arduino's 5V and GND pins—while moving the LDR, ultrasonic sensor (HC-SR04), and LED over to the 3.3V rail and the second GND pin—solved the power drop. Even though the HC-SR04 usually asks for 5V, it worked fine at 3.3V for short 40 cm desk detection, and separating the power kept the sensor readings steady.

• **Lining Up the Servo:** The servo was set to 90° in code first before attaching the double-arm horn so the mounted ultrasonic sensor sweeps evenly from 30° to 150° in 5° steps.

• **Testing the Switch Without a Multimeter:** Without a multimeter to check which side of the rocker switch was ON or OFF, a quick test loop was built using the Arduino's power pins, an LED, and a resistor to see which side lit up before wiring it into D3.

• **Adjusting the Light Sensor:** For afternoon testing, the light sensor (A0) threshold was adjusted to 450 so it would trigger in daylight, while 600 works cleanly in complete darkness.

• **Code:** Generated with AI to combine the servo sweep, light sensor (A0), ultrasonic distance check (D8/D10) with a 2-second hold timer, and manual override switch (D3).


## Limitations
* **Living vs. Non-Living:** The HC-SR04 only bounces sound waves off solid surfaces, so it triggers on any object within 40 cm—whether a person or a chair.
* **Distance vs. Motion:** It measures distance rather than actual movement.


  
https://github.com/user-attachments/assets/20971754-146a-4fd3-893a-d7b9789c3025


https://github.com/user-attachments/assets/3d78b544-6734-4774-9515-d1c023322eb1


