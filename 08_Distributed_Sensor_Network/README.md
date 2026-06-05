# Distributed Sensor Network

## GitHub Description / Caption
**Distributed Sensor Network**: A complex, multi-sensor I2C slave node that integrates DHT11, Ultrasonic, and PIR sensors with LCD, 7-Segment, Motor, and Buzzer actuators. Features non-blocking task scheduling and real-time remote commands via I2C (`Wire.h`).

## Electronic Parts Used
- **1x Arduino Mega 2560** (Acts as I2C Slave)
- **1x DHT11 Temperature & Humidity Sensor**
- **1x HC-SR04 Ultrasonic Sensor**
- **1x HC-SR501 PIR Motion Sensor**
- **1x 16x2 LCD Display**
- **1x 4-Digit 7-Segment Display**
- **1x DC Motor** (Simulating an HVAC Fan)
- **1x Active Buzzer**
- **8x LEDs** (4x Yellow, 4x Red)
- **Resistors, Jumper Wires, Breadboards**

## Overview
This project represents a highly sophisticated distributed hardware node. The Arduino Mega functions as an I2C Slave (Address `0x08`), accepting remote commands to turn the system on/off or change the target temperature threshold. It simultaneously monitors multiple sensors and actuates various outputs in real-time.

## Architecture
1. **I2C Inter-Integrated Circuit**: Uses the standard `Wire` library to receive remote configuration payloads (`S` for Start, `X` for Stop, `T` for Target Temp).
2. **Environmental Control**: If motion is detected and the room temperature exceeds the target threshold, a DC Motor (Fan) is activated.
3. **Safety Override**: The Ultrasonic sensor acts as a safety perimeter. If an object comes within 20cm of the fan, the motor is immediately halted and an audible buzzer alert is sounded.
4. **Hardware Runtime Tracking**: The system accurately tracks exactly how many total seconds the DC Motor has been active and continuously multiplexes this total onto a 4-Digit 7-segment display without blocking the rest of the sensors.
