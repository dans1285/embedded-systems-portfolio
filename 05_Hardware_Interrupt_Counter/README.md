# Hardware Interrupt Counter

## GitHub Description / Caption
**Hardware Interrupt Counter**: An embedded counting system utilizing a 74HC595 shift register for 7-segment display control. Features non-blocking timers and hardware interrupts to instantly switch between even and odd counting sequences.

## Electronic Parts Used
- **1x Arduino Mega 2560** (Requires interrupt-capable pins 20 and 21)
- **1x 7-Segment Display** (Common Cathode)
- **1x 74HC595 Shift Register**
- **2x Push Buttons / Tactile Switches**
- **8x 220Ω - 330Ω Resistors** (Current limiting for the display segments)
- **Jumper Wires**
- **1x Breadboard**

## Overview
This project displays a counter on a single 7-segment display. By default, it counts up every 1 second. The primary feature of the system is the use of external hardware interrupts to instantly modify the state of the machine.

## Architecture
1. **Hardware Interrupts (`attachInterrupt`)**: Two buttons are wired to the Arduino Mega's external interrupt pins (20 and 21). When pressed, the microcontroller drops what it is doing and instantly invokes the ISR (Interrupt Service Routine) to toggle the counting mode between even (0, 2, 4...) and odd (1, 3, 5...). 
2. **Shift Register Protocol**: Instead of consuming 8 digital pins for a single display, the codebase utilizes a 74HC595 Shift Register, allowing 8 LEDs to be driven by only 3 pins (Latch, Clock, Data) using the `shiftOut` command.
3. **Non-Blocking Timer**: The 1-second interval is managed via `millis()`, ensuring the main loop never halts and guaranteeing high responsiveness.
