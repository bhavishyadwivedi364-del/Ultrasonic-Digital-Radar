#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// HC-SR04
#define TRIG_PIN 9
#define ECHO_PIN 10

// LEDs
#define GREEN_LED 6
#define RED_LED   7

// Buzzer
#define BUZZER_PIN 8

// Variables
float distance;
unsigned long detectionCount = 0;
unsigned long startTime = 0;
unsigned long lastBlink = 0;
unsigned long lastBuzzerTime = 0;
bool ledState = false;
bool buzzerState = false;
float alertThreshold = 20.0;

// System states
enum SystemState {
  STATE_IDLE,
  STATE_WORKING,
  STATE_ALERT
};
SystemState currentState = STATE_IDLE;

void setup() {
  Serial.begin(9600);
  startTime = millis();

  // Initialize pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Turn everything OFF initially
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   ROBOTIX");
  lcd.setCursor(0, 1);
  lcd.print("     CLUB");
  delay(2000);

  // Stay in idle state
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   ROBOTIX");
  lcd.setCursor(0, 1);
  lcd.print("     CLUB");

  Serial.println("=== ULTRASONIC RADAR STARTED ===");
  Serial.println("Time(ms),Distance(cm),Detection#,Alert");
}

float getDistance() {
  // Send trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo time
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  // Calculate distance in cm
  float dist = duration * 0.0343 / 2;
  if (dist > 400) return -1;
  return dist;
}

void updateLCD() {
  lcd.clear();

  if (currentState == STATE_IDLE) {
    lcd.setCursor(0, 0);
    lcd.print("   ROBOTIX");
    lcd.setCursor(0, 1);
    lcd.print("     CLUB");
  }
  else if (currentState == STATE_WORKING) {
    lcd.setCursor(0, 0);
    lcd.print("Dist: ");
    lcd.print(distance, 1);
    lcd.print(" cm");
    lcd.setCursor(0, 1);
    lcd.print("Detect: ");
    lcd.print(detectionCount);
  }
  else { // ALERT
    lcd.setCursor(0, 0);
    lcd.print("! ALERT !");
    lcd.setCursor(0, 1);
    lcd.print("Dist: ");
    lcd.print(distance, 1);
    lcd.print(" cm");
  }
}

void updateLEDs() {
  unsigned long now = millis();
  int blinkDelay;

  if (currentState == STATE_IDLE) {
    blinkDelay = 500;   // Slow alternating (1 Hz)
  }
  else if (currentState == STATE_WORKING) {
    blinkDelay = 250;   // Faster alternating (2 Hz)
  }
  else { // ALERT
    // Red LED blinks rapidly, Green OFF
    if (now - lastBlink >= 100) {
      lastBlink = now;
      digitalWrite(RED_LED, !digitalRead(RED_LED));
      digitalWrite(GREEN_LED, LOW);
    }
    return;
  }

  // For IDLE and WORKING: alternate both LEDs
  if (now - lastBlink >= blinkDelay) {
    lastBlink = now;
    ledState = !ledState;
    if (ledState) {
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(RED_LED, LOW);
    } else {
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(RED_LED, HIGH);
    }
  }
}

void updateBuzzer() {
  unsigned long now = millis();
  int buzzerDelay;

  // If no object detected, turn buzzer OFF
  if (currentState == STATE_IDLE) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerState = false;
    return;
  }

  // Calculate beep speed based on state and distance
  if (currentState == STATE_ALERT) {
    // Alert mode: fastest beep (80ms ON, 80ms OFF = 160ms cycle)
    buzzerDelay = 80;
  }
  else if (currentState == STATE_WORKING) {
    // Working mode: beep faster as object gets closer
    float dist = distance;

    // Clamp distance for mapping
    if (dist > 50) dist = 50;
    if (dist < 20) dist = 20;

    // Map distance 50cm→500ms, 20cm→150ms
    // Lower delay = faster beep
    buzzerDelay = map(dist, 20, 50, 150, 500);
  }
  else {
    return;
  }

  // Toggle buzzer at calculated speed
  if (now - lastBuzzerTime >= buzzerDelay) {
    lastBuzzerTime = now;
    buzzerState = !buzzerState;
    digitalWrite(BUZZER_PIN, buzzerState);
  }
}

void sendToSerial(float dist, bool alert, unsigned long detNum) {
  unsigned long t = millis() - startTime;

  if (dist > 0 && dist < 400) {
    Serial.print(t);
    Serial.print(",");
    Serial.print(dist, 1);
    Serial.print(",");
    Serial.print(detNum);
    Serial.print(",");
    Serial.println(alert ? "ALERT" : "OK");
  } else {
    Serial.print(t);
    Serial.println(",NO_OBJECT,0,IDLE");
  }
}

void loop() {
  // Get distance reading
  float dist = getDistance();
  bool objectDetected = (dist > 0 && dist < 400);
  bool alertActive = (objectDetected && dist < alertThreshold);

  // Determine system state
  if (!objectDetected) {
    currentState = STATE_IDLE;
  } else if (alertActive) {
    currentState = STATE_ALERT;
  } else {
    currentState = STATE_WORKING;
  }

  // Update detection count (avoid counting same object multiple times)
  static float lastDist = -1;
  static unsigned long lastDetection = 0;
  if (objectDetected && (lastDist < 0 || abs(dist - lastDist) > 5)) {
    if (millis() - lastDetection > 500) {
      detectionCount++;
      lastDetection = millis();
    }
  }
  lastDist = dist;
  distance = dist;

  // Update all outputs
  updateLCD();
  updateLEDs();
  updateBuzzer();

  // Send data to serial for web dashboard
  sendToSerial(dist, alertActive, detectionCount);

  delay(100);  // 10 readings per second
}
