// 06_Environmental_Monitor.ino
/*
 * Environmental Monitor
 * 
 * Demonstrates sensor data acquisition, smoothing, and multiplexed
 * 7-segment display control using the SevSeg library.
 */

#include "SevSeg.h"
#include <math.h>

// --- Hardware Abstraction ---
class Thermistor {
private:
    uint8_t pin;
    float seriesResistor;
    // Steinhart-Hart coefficients
    float c1 = 1.009249522e-03;
    float c2 = 2.378405444e-04;
    float c3 = 2.019202697e-07;

public:
    Thermistor(uint8_t analogPin, float resistor = 10000.0) 
        : pin(analogPin), seriesResistor(resistor) {}

    void init() {
        pinMode(pin, INPUT);
    }

    float readCelsius() {
        int adcValue = analogRead(pin);
        if (adcValue == 0) return -999.0; // Error

        float resistance = seriesResistor * (1023.0 / (float)adcValue - 1.0);
        float logR = log(resistance);
        
        // Steinhart-Hart Equation
        float tempK = (1.0 / (c1 + c2 * logR + c3 * logR * logR * logR));
        float tempC = tempK - 273.15;
        
        return tempC;
    }
};

// --- System Configuration ---
SevSeg sevseg;
Thermistor tempSensor(A0);

// --- State Variables ---
unsigned long lastReadingTime = 0;
unsigned long lastDisplayTime = 0;
int readingCount = 0;
float temperatureSum = 0;
float displayTemp = 0.0;

const unsigned long SENSOR_INTERVAL = 100; // ms between readings
const unsigned long DISPLAY_INTERVAL = 1000; // ms between display updates

void setup() {
    tempSensor.init();

    // Configure 4-digit 7-segment display
    byte numDigits = 4;
    byte digitPins[] = {22, 23, 24, 25}; // D1, D2, D3, D4
    byte segmentPins[] = {26, 27, 28, 29, 30, 31, 32, 33}; // A, B, C, D, E, F, G, DP
    bool resistorsOnSegments = true;
    byte hardwareConfig = COMMON_CATHODE;
    
    sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments, false, false, false);
    sevseg.setBrightness(90);
}

void loop() {
    unsigned long currentMillis = millis();

    // Sensor Polling & Data Smoothing
    if (readingCount < 10 && (currentMillis - lastReadingTime >= SENSOR_INTERVAL)) {
        lastReadingTime = currentMillis;
        
        temperatureSum += tempSensor.readCelsius();
        readingCount++;
    }

    // Display Update
    if (readingCount >= 10 && (currentMillis - lastDisplayTime >= DISPLAY_INTERVAL)) {
        displayTemp = temperatureSum / 10.0; // Calculate average
        temperatureSum = 0;
        readingCount = 0;
        lastDisplayTime = currentMillis;
    }

    // Must run continuously to multiplex the digits
    sevseg.setNumber(displayTemp, 2);
    sevseg.refreshDisplay(); 
}
