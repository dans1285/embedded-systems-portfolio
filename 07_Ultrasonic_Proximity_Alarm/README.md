# Motion Proximity Alarm

## GitHub Description / Caption
**Motion Proximity Alarm**: A security monitoring system utilizing a Passive Infrared (PIR) sensor, featuring object-oriented hardware abstractions and non-blocking visual alerts.

## Electronic Parts Used
- **1x Arduino Uno** (or compatible)
- **1x PIR Motion Sensor** (HC-SR501 or similar)
- **1x Red LED** (Alert Indicator)
- **1x 220Ω - 330Ω Resistor** (Current limiting for LED)
- **Jumper Wires**
- **1x Breadboard**

## Overview
This system monitors an area for movement using a Passive Infrared (PIR) sensor. When motion is detected, it triggers a fast-blinking LED alert and logs the event over serial communication. When the motion ceases, it automatically returns to a standby monitoring state.

## Architecture & Design Patterns
1. **Object-Oriented Sensors**: The PIR sensor and the Alert LED are both encapsulated into C++ classes. This cleanly separates the hardware interaction (`digitalRead`, `digitalWrite`) from the core application logic.
2. **State Change Detection**: The system tracks the `previousState` of the sensor so that it only prints to the Serial Monitor *once* when the motion starts, and *once* when it ends, preventing terminal spam.
3. **Non-Blocking Alert**: The LED blink logic is encapsulated inside the `AlertLED::update()` method using `millis()`, allowing the system to continuously poll the PIR sensor without pausing execution.
