/**
 * Project: Smart Parking System using Ultrasonic Sensors
 * Target Microcontroller: ESP32 / Arduino UNO Compatible
 * Author: Embedded Systems Project Showcase
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// Initialize I2C LCD (Address 0x27 or 0x3F, 16 Columns, 2 Rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo Object
Servo gateServo;

// Pin Definitions
#define SERVO_PIN   18
#define BUZZER_PIN  19

#define NUM_SLOTS 4

struct SensorPins {
  int trig;
  int echo;
};

struct LEDPins {
  int green;
  int red;
};

// Ultrasonic Sensor Pin Definitions
const SensorPins sensors[NUM_SLOTS] = {
  {5, 17},   // Slot 1
  {16, 4},   // Slot 2
  {27, 26},  // Slot 3
  {25, 33}   // Slot 4
};

// Indicator LED Pin Definitions
const LEDPins leds[NUM_SLOTS] = {
  {12, 2},   // Slot 1: Green, Red
  {14, 13},  // Slot 2: Green, Red
  {32, 23},  // Slot 3: Green, Red
  {15, 34}   // Slot 4: Green, Red
};

// Thresholds & Variables
const float DISTANCE_THRESHOLD_CM = 15.0; // Vehicles detected below 15cm
bool slotStatus[NUM_SLOTS] = {false};     // false = Free, true = Occupied
int availableSlots = NUM_SLOTS;

// Function Declarations
float measureDistance(int trigPin, int echoPin);
void updateSlotLogic();
void updateDisplaysAndIndicators();
void handleGateMechanism();

void setup() {
  Serial.begin(115200);
  
  // Pin Initialization
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  for (int i = 0; i < NUM_SLOTS; i++) {
    pinMode(sensors[i].trig, OUTPUT);
    pinMode(sensors[i].echo, INPUT);
    digitalWrite(sensors[i].trig, LOW);

    pinMode(leds[i].green, OUTPUT);
    pinMode(leds[i].red, OUTPUT);
    digitalWrite(leds[i].green, HIGH); // Default: Free
    digitalWrite(leds[i].red, LOW);
  }

  // Servo Setup
  gateServo.attach(SERVO_PIN);
  gateServo.write(0); // Barrier Gate closed initially

  // LCD Initialization
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  lcd.setCursor(0, 1);
  lcd.print("System Init...");
  delay(2000);
  lcd.clear();
}

void loop() {
  updateSlotLogic();
  updateDisplaysAndIndicators();
  handleGateMechanism();
  delay(200); // System cycle latency
}

/**
 * Measures distance using HC-SR04 Ultrasonic Sensor with outlier handling
 */
float measureDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999.0;               // Return out-of-bounds on timeout

  // Distance calculation: Speed of sound = 0.0343 cm/us
  float distance = (duration * 0.0343) / 2.0;
  return distance;
}

/**
 * Reads all sensors and evaluates free/occupied status per bay
 */
void updateSlotLogic() {
  int currentOccupiedCount = 0;

  for (int i = 0; i < NUM_SLOTS; i++) {
    float dist = measureDistance(sensors[i].trig, sensors[i].echo);
    
    // Evaluate occupancy
    if (dist > 0 && dist < DISTANCE_THRESHOLD_CM) {
      slotStatus[i] = true; // Occupied
      currentOccupiedCount++;
    } else {
      slotStatus[i] = false; // Free
    }

    // Update LED visual indicators per slot
    digitalWrite(leds[i].green, slotStatus[i] ? LOW : HIGH);
    digitalWrite(leds[i].red, slotStatus[i] ? HIGH : LOW);
  }

  availableSlots = NUM_SLOTS - currentOccupiedCount;
}

/**
 * Updates LCD Display and outputs status over Serial Monitor
 */
void updateDisplaysAndIndicators() {
  // Serial Monitor Output
  Serial.print("Slots: ");
  for (int i = 0; i < NUM_SLOTS; i++) {
    Serial.print("S"); Serial.print(i + 1); Serial.print(":");
    Serial.print(slotStatus[i] ? "OCC " : "FREE ");
  }
  Serial.print("| Available: "); Serial.println(availableSlots);

  // LCD Line 1: Per Slot Overview
  lcd.setCursor(0, 0);
  lcd.print("S1:"); lcd.print(slotStatus[0] ? "O " : "F ");
  lcd.print("S2:"); lcd.print(slotStatus[1] ? "O " : "F ");
  lcd.print("S3:"); lcd.print(slotStatus[2] ? "O " : "F ");

  // LCD Line 2: Slot 4 & Free Count Summary
  lcd.setCursor(0, 1);
  lcd.print("S4:"); lcd.print(slotStatus[3] ? "O " : "F ");
  
  if (availableSlots == 0) {
    lcd.print(" |FULL!  ");
    digitalWrite(BUZZER_PIN, HIGH); // Alarm full status
  } else {
    lcd.print(" |Free:");
    lcd.print(availableSlots);
    lcd.print(" ");
    digitalWrite(BUZZER_PIN, LOW);
  }
}

/**
 * Controls Barrier Gate Actuation
 */
void handleGateMechanism() {
  // If parking is available, open gate barrier automatically
  if (availableSlots > 0) {
    gateServo.write(90); // Open gate
  } else {
    gateServo.write(0);  // Close gate
  }
}