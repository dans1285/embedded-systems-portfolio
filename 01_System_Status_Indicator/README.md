# 01 System Status Indicator

## Overview
This project implements a non-blocking system status indicator. In professional embedded systems, status LEDs are often used to signal the device's operational state to the user without interrupting critical backend tasks. This is achieved by utilizing a Finite State Machine (FSM) and non-blocking timers.

## Architecture
Instead of utilizing the standard `delay()` function which halts the microcontroller's execution, this system relies on:
- **Non-blocking Timers (`millis()`)**: Allows the CPU to continuously loop and check time elapsed, leaving cycles free for other concurrent operations.
- **Finite State Machine (FSM)**: The blink sequence is controlled via explicitly defined states (`STATE_FAST_BLINK` and `STATE_SLOW_BLINK`), making the system deterministic and easy to extend.
- **Hardware Abstraction Layer (HAL)**: Hardware-specific logic (like `digitalWrite` and `pinMode`) is encapsulated in dedicated functions, separating the business logic from hardware implementation.

## GitHub Description / Caption
**System Status Indicator**: A non-blocking Arduino state machine implementation for managing system status LEDs using `millis()`, demonstrating professional embedded programming techniques without using `delay()`.

## Electronic Parts Used
- **1x Arduino Mega 2560** (or any compatible microcontroller)
- **1x Onboard LED** (LED_BUILTIN)
- *(No external components required)*

## Real-World Application
This architecture is standard in industrial PLCs, networking routers, and smart home appliances, where an LED might blink fast during a boot sequence or Wi-Fi pairing mode, and transition to a slow pulse or solid state when operation is normal.
