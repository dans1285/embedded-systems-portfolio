// 04_Interrupt_Alert_System.ino
/*
 * Interrupt Alert System
 * 
 * This code demonstrates a clean embedded architecture utilizing hardware interrupts
 * and non-blocking timing to manage an alert system.
 */

#include <Arduino.h>

// --- Hardware Abstraction Layer ---

class LED {
private:
    uint8_t pin;
    bool state;
public:
    LED(uint8_t pin) : pin(pin), state(false) {}
    
    void init() {
        pinMode(pin, OUTPUT);
        off();
    }
    
    void on() {
        digitalWrite(pin, HIGH);
        state = true;
    }
    
    void off() {
        digitalWrite(pin, LOW);
        state = false;
    }
    
    void toggle() {
        state ? off() : on();
    }
    
    bool isOn() const {
        return state;
    }
};

class Button {
private:
    uint8_t pin;
public:
    Button(uint8_t pin) : pin(pin) {}
    
    void init() {
        pinMode(pin, INPUT_PULLUP);
    }
    
    uint8_t getPin() const {
        return pin;
    }
};

// --- System Configuration ---

constexpr uint8_t YELLOW_LED_PIN = 11;
constexpr uint8_t RED_LED_PIN = 12;
constexpr uint8_t BUTTON_PIN = 2; // INT0

LED yellowLED(YELLOW_LED_PIN);
LED redLED(RED_LED_PIN);
Button alertButton(BUTTON_PIN);

// --- Global State ---

// volatile because it's modified in the ISR
volatile bool alertTriggered = false;
volatile unsigned long lastInterruptTime = 0;
constexpr unsigned long DEBOUNCE_DELAY = 200; // ms

// --- Interrupt Service Routine ---

void handleButtonPress() {
    unsigned long interruptTime = millis();
    // Software debounce
    if (interruptTime - lastInterruptTime > DEBOUNCE_DELAY) {
        alertTriggered = !alertTriggered; // Toggle alert state
        lastInterruptTime = interruptTime;
    }
}

// --- Application Logic ---

unsigned long lastBlinkTime = 0;
constexpr unsigned long BLINK_INTERVAL = 500; // ms

void setup() {
    Serial.begin(115200);
    
    yellowLED.init();
    redLED.init();
    alertButton.init();
    
    // Default state
    yellowLED.on();
    redLED.off();
    
    // Attach hardware interrupt to INT0
    attachInterrupt(digitalPinToInterrupt(alertButton.getPin()), handleButtonPress, FALLING);
    
    Serial.println("System Initialized. Normal State.");
}

void loop() {
    if (alertTriggered) {
        // Alert State
        yellowLED.off(); // Turn off yellow LED during alert
        
        // Non-blocking blink for Red LED
        unsigned long currentMillis = millis();
        if (currentMillis - lastBlinkTime >= BLINK_INTERVAL) {
            lastBlinkTime = currentMillis;
            redLED.toggle();
        }
    } else {
        // Normal State
        yellowLED.on(); // Keep yellow LED on
        redLED.off();   // Ensure red LED is off
    }
}
