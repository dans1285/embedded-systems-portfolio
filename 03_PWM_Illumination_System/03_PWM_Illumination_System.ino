// 03_PWM_Illumination_System.ino
/*
 * PWM Illumination System
 * 
 * Demonstrates mathematical light dimming (sine wave) across multiple channels
 * using Pulse Width Modulation (PWM) and non-blocking timers.
 */

#include <Arduino.h>
#include <math.h>

const uint8_t LED_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
const uint8_t NUM_LEDS = sizeof(LED_PINS) / sizeof(LED_PINS[0]);

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 10; // ms

int degree = 0;
int direction = 1; // 1 for increasing, -1 for decreasing

void setup() {
    for (uint8_t i = 0; i < NUM_LEDS; i++) {
        pinMode(LED_PINS[i], OUTPUT);
    }
}

void loop() {
    unsigned long currentMillis = millis();

    if (currentMillis - lastUpdate >= UPDATE_INTERVAL) {
        lastUpdate = currentMillis;

        // Calculate sine value: sin((PI * degree) / 180)
        float sinVal = sin((PI * degree) / 180.0);
        int pwmVal = (int)(sinVal * 255.0);

        for (uint8_t i = 0; i < NUM_LEDS; i++) {
            analogWrite(LED_PINS[i], pwmVal);
        }

        // Update degree for next iteration
        degree += direction;
        
        if (degree >= 180) {
            degree = 180;
            direction = -1; // Reverse
        } else if (degree <= 0) {
            degree = 0;
            direction = 1;  // Forward
        }
    }
}
