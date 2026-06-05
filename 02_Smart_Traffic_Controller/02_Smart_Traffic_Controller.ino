/*
 * Smart Traffic Controller
 * 
 * Architecture:
 * This sketch implements a Finite State Machine (FSM) to control a traffic light 
 * intersection with pedestrian crossing. It utilizes a non-blocking design using 
 * millis() to ensure responsive inputs and extensible architecture.
 * 
 * Hardware:
 * - Vehicle LEDs: GREEN (Pin 8), YELLOW (Pin 9), RED (Pin 10)
 * - Pedestrian LEDs: GREEN (Pin 11), RED (Pin 12)
 * - Push Button: Pin 2 (INPUT_PULLUP)
 */

#include <Arduino.h>

// ========== PIN DEFINITIONS ==========
const uint8_t PIN_VEHICLE_GREEN  = 8;
const uint8_t PIN_VEHICLE_YELLOW = 9;
const uint8_t PIN_VEHICLE_RED    = 10;
const uint8_t PIN_PED_GREEN      = 11;
const uint8_t PIN_PED_RED        = 12;
const uint8_t PIN_BUTTON         = 2;

// ========== TIMING CONSTANTS (ms) ==========
const uint32_t TIME_IDLE_TIMEOUT    = 20000; // Auto-cycle every 20 seconds
const uint32_t TIME_GREEN_EXT_DELAY = 2000;  // 2s delay after trigger
const uint32_t TIME_YELLOW          = 2000;  // 2s yellow light
const uint32_t TIME_ALL_RED_1       = 1000;  // 1s all-red before ped walk
const uint32_t TIME_PED_WALK        = 5000;  // 5s ped walk (solid green)
const uint32_t TIME_PED_FLASH       = 4000;  // 4s ped flash
const uint32_t TIME_FLASH_INTERVAL  = 250;   // 250ms toggle for flash
const uint32_t TIME_ALL_RED_2       = 1000;  // 1s all-red after ped walk

// ========== FSM STATES ==========
enum TrafficState {
  STATE_IDLE,
  STATE_GREEN_EXTENDED,
  STATE_VEHICLE_YELLOW,
  STATE_ALL_RED_1,
  STATE_PED_WALK,
  STATE_PED_FLASH,
  STATE_ALL_RED_2
};

// ========== SYSTEM VARIABLES ==========
TrafficState currentState = STATE_IDLE;
uint32_t stateStartTime = 0;
uint32_t lastFlashTime = 0;
bool pedGreenFlashState = false;
bool buttonPressed = false;

// ========== FUNCTION PROTOTYPES ==========
void initHardware();
void runStateMachine();
void changeState(TrafficState newState);
void setLights(bool vGreen, bool vYellow, bool vRed, bool pGreen, bool pRed);
void handleButtonPress();

void setup() {
  initHardware();
  changeState(STATE_IDLE);
}

void loop() {
  handleButtonPress();
  runStateMachine();
}

void initHardware() {
  pinMode(PIN_VEHICLE_GREEN, OUTPUT);
  pinMode(PIN_VEHICLE_YELLOW, OUTPUT);
  pinMode(PIN_VEHICLE_RED, OUTPUT);
  pinMode(PIN_PED_GREEN, OUTPUT);
  pinMode(PIN_PED_RED, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
}

void handleButtonPress() {
  // Read button (LOW means pressed due to INPUT_PULLUP)
  // Only accept button presses during the IDLE state
  if (currentState == STATE_IDLE && digitalRead(PIN_BUTTON) == LOW) {
    buttonPressed = true;
  }
}

void setLights(bool vGreen, bool vYellow, bool vRed, bool pGreen, bool pRed) {
  digitalWrite(PIN_VEHICLE_GREEN, vGreen ? HIGH : LOW);
  digitalWrite(PIN_VEHICLE_YELLOW, vYellow ? HIGH : LOW);
  digitalWrite(PIN_VEHICLE_RED, vRed ? HIGH : LOW);
  digitalWrite(PIN_PED_GREEN, pGreen ? HIGH : LOW);
  digitalWrite(PIN_PED_RED, pRed ? HIGH : LOW);
}

void changeState(TrafficState newState) {
  currentState = newState;
  stateStartTime = millis();

  // Initial outputs for each state
  switch (currentState) {
    case STATE_IDLE:
      setLights(true, false, false, false, true); // V_G, P_R
      buttonPressed = false; // Reset button flag
      break;
    case STATE_GREEN_EXTENDED:
      // No light changes, just a 2s delay
      break;
    case STATE_VEHICLE_YELLOW:
      setLights(false, true, false, false, true); // V_Y, P_R
      break;
    case STATE_ALL_RED_1:
    case STATE_ALL_RED_2:
      setLights(false, false, true, false, true); // V_R, P_R
      break;
    case STATE_PED_WALK:
      setLights(false, false, true, true, false); // V_R, P_G
      break;
    case STATE_PED_FLASH:
      pedGreenFlashState = false; 
      lastFlashTime = millis();
      setLights(false, false, true, pedGreenFlashState, false); 
      break;
  }
}

void runStateMachine() {
  uint32_t currentTime = millis();
  uint32_t elapsedTime = currentTime - stateStartTime;

  switch (currentState) {
    case STATE_IDLE:
      if (buttonPressed || elapsedTime >= TIME_IDLE_TIMEOUT) {
        changeState(STATE_GREEN_EXTENDED);
      }
      break;

    case STATE_GREEN_EXTENDED:
      if (elapsedTime >= TIME_GREEN_EXT_DELAY) {
        changeState(STATE_VEHICLE_YELLOW);
      }
      break;

    case STATE_VEHICLE_YELLOW:
      if (elapsedTime >= TIME_YELLOW) {
        changeState(STATE_ALL_RED_1);
      }
      break;

    case STATE_ALL_RED_1:
      if (elapsedTime >= TIME_ALL_RED_1) {
        changeState(STATE_PED_WALK);
      }
      break;

    case STATE_PED_WALK:
      if (elapsedTime >= TIME_PED_WALK) {
        changeState(STATE_PED_FLASH);
      }
      break;

    case STATE_PED_FLASH:
      // Handle flashing logic independently of state transitions
      if (currentTime - lastFlashTime >= TIME_FLASH_INTERVAL) {
        pedGreenFlashState = !pedGreenFlashState;
        digitalWrite(PIN_PED_GREEN, pedGreenFlashState ? HIGH : LOW);
        lastFlashTime = currentTime;
      }
      
      // Check for state completion
      if (elapsedTime >= TIME_PED_FLASH) {
        changeState(STATE_ALL_RED_2);
      }
      break;

    case STATE_ALL_RED_2:
      if (elapsedTime >= TIME_ALL_RED_2) {
        changeState(STATE_IDLE);
      }
      break;
  }
}
