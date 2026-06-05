// 08_Distributed_Sensor_Network.ino
/*
 * Distributed Sensor Network
 * 
 * Demonstrates a complex I2C-connected slave node that manages a wide array of 
 * sensors and actuators, including DHT11, Ultrasonic, PIR, LCD, 7-Segment, Motor, and Buzzer.
 */

#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal.h>

// --- Pin Definitions ---
const uint8_t PIR_PIN = 2;
const uint8_t DHT_PIN = 3;
const uint8_t TRIG_PIN = 4;
const uint8_t ECHO_PIN = 5;
const uint8_t MOTOR_PIN = 6;
const uint8_t BUZZER_PIN = 7;
const uint8_t LDR_PIN = A1;

const uint8_t YELLOW_LEDS[] = {22, 23, 24, 25};
const uint8_t RED_LEDS[] = {26, 27, 28, 29};
const uint8_t SEG_PINS[] = {40, 36, 31, 33, 30, 39, 34, 32};
const uint8_t DIGIT_PINS[] = {41, 38, 37, 35};

// --- Hardware Objects ---
DHT dht(DHT_PIN, DHT11);
LiquidCrystal lcd(44, 45, 46, 47, 48, 49);

// 7-Segment Hex Map (Common Cathode)
const byte digitMap[] = {
  0b00111111, 0b00000110, 0b01011011, 0b01001111, 0b01100110,
  0b01101101, 0b01111101, 0b00000111, 0b01111111, 0b01101111
};

// --- System State ---
bool systemActive = true;
float targetTemp = 24.0; 
unsigned long motorActiveTime = 0;
unsigned long motorStartMillis = 0;

// --- I2C Communication ISR ---
void receiveI2CData(int numBytes) {
  if (Wire.available()) {
    char type = Wire.read();
    if (type == 'S') systemActive = true;
    else if (type == 'X') systemActive = false;
    else if (type == 'T' && Wire.available()) targetTemp = Wire.read();
  }
}

// --- Ultrasonic Sensor ---
long readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW); 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return duration * 0.034 / 2; // Convert to cm
}

// --- Motor Tracking ---
void startFan() { 
  digitalWrite(MOTOR_PIN, HIGH); 
  if (motorStartMillis == 0) motorStartMillis = millis(); 
}

void stopFan() { 
  digitalWrite(MOTOR_PIN, LOW); 
  if (motorStartMillis != 0) { 
    motorActiveTime += (millis() - motorStartMillis); 
    motorStartMillis = 0; 
  } 
}

unsigned long totalMotorSeconds() { 
  unsigned long currentSession = (motorStartMillis == 0) ? 0 : (millis() - motorStartMillis);
  return (motorActiveTime + currentSession) / 1000; 
}

// --- 7-Segment Multiplexer ---
void displayMotorTime(unsigned long seconds) {
  int digits[4] = {
    (int)(seconds / 1000) % 10, 
    (int)(seconds / 100) % 10, 
    (int)(seconds / 10) % 10, 
    (int)seconds % 10
  };
  
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 8; j++) digitalWrite(SEG_PINS[j], LOW); // Clear segments
    byte segments = digitMap[digits[i]];
    for (int j = 0; j < 7; j++) {
      if (segments & (1 << j)) digitalWrite(SEG_PINS[j], HIGH);
    }
    // Multiplex digit
    digitalWrite(DIGIT_PINS[i], LOW); 
    delay(2); 
    digitalWrite(DIGIT_PINS[i], HIGH);
  }
}

// --- Core Logic ---
void handleEnvironmental(bool motion) {
  float temp = dht.readTemperature();
  long distance = readUltrasonic();
  
  if (distance > 0 && distance < 20) {
    stopFan(); 
    tone(BUZZER_PIN, 1000, 100);
    lcd.setCursor(0,0); 
    lcd.print("!!! ALERT !!!   ");
  } else {
    noTone(BUZZER_PIN);
    lcd.setCursor(0,0); 
    lcd.print("MONITORING      ");
    
    // Fan Logic
    if (temp > targetTemp && motion) {
        startFan(); 
    } else {
        stopFan();
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  // I2C Setup
  Wire.begin(8);
  Wire.onReceive(receiveI2CData);
  
  dht.begin();
  lcd.begin(16, 2);
  
  // Pin Configuration
  for (int i = 0; i < 8; i++) pinMode(SEG_PINS[i], OUTPUT);
  for (int i = 0; i < 4; i++) { 
    pinMode(DIGIT_PINS[i], OUTPUT); 
    digitalWrite(DIGIT_PINS[i], HIGH); 
  }
  
  pinMode(PIR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  for(int i = 0; i < 4; i++) { 
    pinMode(YELLOW_LEDS[i], OUTPUT); 
    pinMode(RED_LEDS[i], OUTPUT); 
  }
  
  lcd.print("Sensor Node V1");
  delay(1500);
}

void loop() {
  bool motion = digitalRead(PIR_PIN);
  
  for(int i = 0; i < 4; i++) {
      digitalWrite(YELLOW_LEDS[i], motion ? HIGH : LOW);
  }
  
  if (systemActive) {
      handleEnvironmental(motion); 
  } else {
      stopFan();
      lcd.setCursor(0,0);
      lcd.print("SYSTEM OFFLINE  ");
  }
  
  displayMotorTime(totalMotorSeconds());
}
