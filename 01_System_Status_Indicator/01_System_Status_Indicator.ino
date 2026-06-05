/**
 * @file 01_System_Status_Indicator.ino
 * @brief Non-blocking system status indicator for embedded devices.
 * 
 * This module demonstrates a finite state machine (FSM) implementation
 * for a system status LED, outputting distinct blink patterns (e.g., fast 
 * vs. slow blinks) to indicate system states without blocking the main CPU loop.
 * 
 * Architecture:
 * - Non-blocking timer using millis()
 * - Finite State Machine (FSM) for blink pattern sequencing
 * - Hardware Abstraction Layer (HAL) for LED control
 */

#define STATUS_LED_PIN LED_BUILTIN

// Blink timing configurations (in milliseconds)
const unsigned long FAST_BLINK_INTERVAL = 100;
const unsigned long SLOW_BLINK_INTERVAL = 900;
const int BLINKS_PER_PATTERN = 3;

// FSM States for the blink sequence
enum SystemState {
  STATE_FAST_BLINK,
  STATE_SLOW_BLINK
};

// State variables
SystemState currentState = STATE_FAST_BLINK;
unsigned long previousMillis = 0;
bool ledState = LOW;
int blinkCount = 0;

void setupHardware() {
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);
}

void setLedState(bool state) {
  ledState = state;
  digitalWrite(STATUS_LED_PIN, state ? HIGH : LOW);
}

void setup() {
  setupHardware();
}

void loop() {
  unsigned long currentMillis = millis();
  unsigned long currentInterval = (currentState == STATE_FAST_BLINK) ? FAST_BLINK_INTERVAL : SLOW_BLINK_INTERVAL;

  // Non-blocking timer check
  if (currentMillis - previousMillis >= currentInterval) {
    previousMillis = currentMillis;

    // Toggle LED
    setLedState(!ledState);

    // If we just completed a full blink (turned off)
    if (!ledState) {
      blinkCount++;
      
      // Check if we need to transition states
      if (blinkCount >= BLINKS_PER_PATTERN) {
        blinkCount = 0; // Reset counter
        
        // Transition to next state
        if (currentState == STATE_FAST_BLINK) {
          currentState = STATE_SLOW_BLINK;
        } else {
          currentState = STATE_FAST_BLINK;
        }
      }
    }
  }
  
  // Other system tasks can run here without being blocked
}
