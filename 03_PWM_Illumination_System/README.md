# PWM Illumination System

## GitHub Description / Caption
**PWM Illumination System**: A hardware-accelerated ambient lighting controller that uses a mathematical sine wave to smoothly pulsate 10 independent LED channels via Pulse Width Modulation (PWM) and non-blocking timers.

## Electronic Parts Used
- **1x Arduino Mega** (or board with at least 10 PWM pins)
- **10x LEDs** (Any color)
- **10x 220Ω - 330Ω Resistors** (Current limiting for LEDs)
- **Jumper Wires**
- **1x Breadboard**

## Overview
This project demonstrates fluid, ambient light control by applying a mathematical sine wave to the brightness levels of multiple LEDs. Using hardware Pulse Width Modulation (PWM), the LEDs slowly pulsate.

## Architecture & Design Patterns
1. **Mathematical Smoothness**: By mapping a sine wave (0 to 180 degrees) over the PWM duty cycle (0 to 255), the human eye perceives a much smoother and natural "breathing" light effect compared to a linear ramp.
2. **Non-Blocking Architecture**: The system uses `millis()` to track 10ms intervals. Because it completely avoids the `delay()` function, the microcontroller remains free to run other background tasks, poll sensors, or handle communications without interrupting the light animation.
3. **Array Abstraction**: The LED pins are managed via an array, making the code extremely scalable and concise.
