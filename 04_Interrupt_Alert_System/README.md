# Interrupt-Driven Alert System

## Overview
This project is an advanced, refactored version of a basic LED blinking script. It demonstrates a robust and professional approach to embedded systems programming using the Arduino platform. The system uses hardware interrupts to toggle between a "Normal" state and an "Alert" state, managing outputs without blocking the main CPU loop.

## Architecture & Design Patterns

The codebase is structured around several core embedded programming best practices:

1. **Hardware Abstraction Layer (HAL)**: 
   - Hardware components like LEDs and Buttons are encapsulated in C++ classes (`LED` and `Button`). 
   - This abstraction cleanly separates the high-level application logic from low-level pin manipulations, making the code much easier to read, maintain, and port to other microcontrollers.

2. **Hardware Interrupts**:
   - The button input is handled via a hardware interrupt (`INT0` on Pin 2) rather than polling. 
   - This ensures immediate response to the user's input regardless of what the main loop is doing, significantly improving the system's responsiveness and efficiency.
   - The Interrupt Service Routine (ISR) is kept exceptionally lightweight, only updating state flags.

3. **Software Debouncing**:
   - Mechanical button bounce is handled within the ISR using a non-blocking timestamp comparison (`millis()`). This prevents multiple rapid triggers from a single physical button press.

4. **Non-Blocking Timing**:
   - Instead of using `delay()`, which halts the entire processor, the alert state's blinking mechanism uses `millis()` for cooperative multitasking. 
   - This non-blocking architecture allows the microcontroller to execute other tasks or manage other inputs while simultaneously timing the LED flashes.

## System States

- **Normal State**: The Yellow LED is continuously ON, indicating the system is active and monitoring. The Red LED is OFF.
- **Alert State**: Triggered by pressing the hardware button. The Yellow LED turns OFF, and the Red LED flashes continuously at a set interval. Pressing the button again will revert the system to the Normal state.

## GitHub Description / Caption
**Interrupt-Driven Alert System**: A professional Arduino project demonstrating non-blocking timing (`millis()`), hardware abstractions (OOP), and hardware interrupts (INT0) to build a robust, responsive state machine without using `delay()`.

## Electronic Parts Used
- **1x Arduino Uno** (or compatible microcontroller)
- **1x Yellow LED** (Normal State Indicator, connected to Pin 11)
- **1x Red LED** (Alert State Indicator, connected to Pin 12)
- **2x 220Ω - 330Ω Resistors** (Current limiting for the LEDs)
- **1x Push Button / Tactile Switch** (Alert Trigger, connected to Pin 2 for INT0)
- **Jumper Wires**
- **1x Breadboard**
