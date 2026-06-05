# Environmental Monitor

## GitHub Description / Caption
**Environmental Monitor**: A temperature sensing station that reads an analog thermistor, processes the data through the Steinhart-Hart equation (encapsulated in OOP), applies data smoothing, and outputs the result to a multiplexed 4-digit 7-segment display using `SevSeg`.

## Electronic Parts Used
- **1x Arduino Mega** (or Uno)
- **1x 10kΩ Thermistor** (NTC)
- **1x 10kΩ Resistor** (Voltage divider for the thermistor)
- **1x 4-Digit 7-Segment Display** (Common Cathode)
- **4x 220Ω - 330Ω Resistors** (Current limiting for the display)
- **Jumper Wires**
- **1x Breadboard**

## Overview
This project continuously monitors the ambient temperature using a 10k Thermistor and displays the resulting Celsius reading on a 4-Digit 7-Segment display with precision to 2 decimal places.

## Architecture & Design Patterns
1. **Mathematical Encapsulation (OOP)**: The complex `Steinhart-Hart` equation logic needed to convert raw analog data into Celsius is cleanly abstracted away into a C++ `Thermistor` class.
2. **Data Smoothing Algorithm**: To prevent the display from flickering wildly due to analog sensor noise, the system takes 10 consecutive readings over a 1-second interval, averages them together, and only then updates the display.
3. **Display Multiplexing**: The `SevSeg` library runs continuously in the non-blocking main loop (`refreshDisplay()`), constantly switching which digit is powered on so rapidly that human persistence of vision blends it into a solid image.
