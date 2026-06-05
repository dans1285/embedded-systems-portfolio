// 07_Ultrasonic_Proximity_Alarm.ino
/*
 * Motion Proximity Alarm
 * 
 * Demonstrates digital sensor integration (PIR Motion Sensor)
 * with a non-blocking visual alert system.
 */

#include <Arduino.h>

// --- Hardware Abstraction ---
class MotionSensor {
private:
    uint8_t pin;
public:
    MotionSensor(uint8_t digitalPin) : pin(digitalPin) {}
    
    void init() {
        pinMode(pin, INPUT);
    }
    
    bool isMotionDetected() const {
        return digitalRead(pin) == HIGH;
    }
};

class AlertLED {
private:
    uint8_t pin;
    bool isOn;
    unsigned long lastToggleTime;
    unsigned long blinkInterval;

public:
    AlertLED(uint8_t digitalPin, unsigned long interval = 500) 
        : pin(digitalPin), isOn(false), lastToggleTime(0), blinkInterval(interval) {}

    void init() {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }

    void update(bool trigger) {
        if (trigger) {
            unsigned long currentMillis = millis();
            if (currentMillis - lastToggleTime >= blinkInterval) {
                lastToggleTime = currentMillis;
                isOn = !isOn;
                digitalWrite(pin, isOn ? HIGH : LOW);
            }
        } else {
            // Turn off immediately if no trigger
            if (isOn) {
                isOn = false;
                digitalWrite(pin, LOW);
            }
        }
    }
};

// --- System Configuration ---
const uint8_t PIR_PIN = 2;
const uint8_t LED_PIN = 13;

MotionSensor pirSensor(PIR_PIN);
AlertLED alarmLight(LED_PIN, 250); // Blink every 250ms when triggered

// --- State Variables ---
bool previousState = false;

void setup() {
    Serial.begin(115200);
    pirSensor.init();
    alarmLight.init();
    
    Serial.println("Proximity Alarm System Initialized.");
}

void loop() {
    bool currentMotion = pirSensor.isMotionDetected();
    
    // Non-blocking LED update
    alarmLight.update(currentMotion);

    // State change detection for serial logging
    if (currentMotion && !previousState) {
        Serial.println("ALERT: Motion detected!");
        previousState = true;
    } else if (!currentMotion && previousState) {
        Serial.println("STATUS: Motion has stopped.");
        previousState = false;
    }
}
