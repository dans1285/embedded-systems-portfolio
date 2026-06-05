// 05_Hardware_Interrupt_Counter.ino
/*
 * Hardware Interrupt Counter
 * 
 * Demonstrates hardware interrupts and shift register control 
 * (74HC595) to drive a 7-segment display.
 */

#include <Arduino.h>

// --- Pin Definitions ---
const uint8_t LATCH_PIN = 3;  // RCLK
const uint8_t CLOCK_PIN = 2;  // SRCLK
const uint8_t DATA_PIN = 4;   // SER

const uint8_t SW_EVEN = 21;   // Interrupt Pin for Even numbers
const uint8_t SW_ODD = 20;    // Interrupt Pin for Odd numbers

// --- Global State ---
volatile int counter = 0;
volatile bool isEvenMode = true; 

// Hex codes for 7-segment display digits 0-9 (Common Cathode)
const byte digitMap[] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

// --- Timing ---
unsigned long lastUpdateTime = 0;
const unsigned long UPDATE_INTERVAL = 1000; // 1 second

// --- Interrupt Service Routines ---
void resetEven() {
  counter = 0;
  isEvenMode = true;
}

void resetOdd() {
  counter = 1;
  isEvenMode = false;
}

// --- Helper Functions ---
void updateShiftRegister(byte data) {
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, data);
  digitalWrite(LATCH_PIN, HIGH);
}

void setup() {
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN, OUTPUT);

  pinMode(SW_EVEN, INPUT_PULLUP);
  pinMode(SW_ODD, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(SW_EVEN), resetEven, FALLING);
  attachInterrupt(digitalPinToInterrupt(SW_ODD), resetOdd, FALLING);
  
  // Initial display
  updateShiftRegister(digitMap[counter]);
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastUpdateTime >= UPDATE_INTERVAL) {
    lastUpdateTime = currentMillis;

    // Update display
    updateShiftRegister(digitMap[counter]);

    // Increment
    counter += 2;
    
    // Wrap around
    if (isEvenMode && counter > 8) counter = 0;
    if (!isEvenMode && counter > 9) counter = 1;
  }
}
