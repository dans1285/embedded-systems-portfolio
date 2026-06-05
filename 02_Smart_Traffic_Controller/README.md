# Smart Traffic Controller

## GitHub Description / Caption
**Smart Traffic Controller**: An advanced finite state machine (FSM) implementation of a pedestrian-actuated traffic light intersection. Features non-blocking architecture using `millis()` for deterministic timing and responsive inputs.

## Electronic Parts Used
- **1x Arduino Uno** (or compatible microcontroller)
- **2x Green LEDs** (1 for Vehicle, 1 for Pedestrian)
- **1x Yellow LED** (Vehicle)
- **2x Red LEDs** (1 for Vehicle, 1 for Pedestrian)
- **5x 220Ω - 330Ω Resistors** (Current limiting for all LEDs)
- **1x Push Button / Tactile Switch** (Pedestrian Crossing Trigger)
- **Jumper Wires**
- **1x Breadboard**

## Overview
This project implements a Finite State Machine (FSM) to control a traffic light intersection with a pedestrian crossing. It utilizes a non-blocking design using `millis()` to ensure responsive inputs and an extensible architecture.

## Architecture
- **Finite State Machine**: Manages states like IDLE, GREEN_EXTENDED, VEHICLE_YELLOW, ALL_RED, PED_WALK, and PED_FLASH.
- **Non-blocking Delays**: Uses time-tracking (`millis()`) to handle the independent flashing of the pedestrian light while keeping track of total state duration.
- **Software Debouncing / State Filtering**: Button inputs are cleanly handled and only accepted during the IDLE state.

## Pin Configuration
- **Vehicle GREEN**: Pin 8
- **Vehicle YELLOW**: Pin 9
- **Vehicle RED**: Pin 10
- **Pedestrian GREEN**: Pin 11
- **Pedestrian RED**: Pin 12
- **Pedestrian Button**: Pin 2 (Uses internal pull-up resistor)
