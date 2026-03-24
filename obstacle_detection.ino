#include <Arduino.h>

// Pin definitions
#define TRIG_PIN       7
#define ECHO_PIN       8
#define BUZZER_PIN     6
#define VIBRATION_PIN  5
#define EMERGENCY_BTN  2

// Distance thresholds in cm
#define DANGER_DIST    50
#define WARNING_DIST   100

volatile bool emergencyPressed = false;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATION_PIN, OUTPUT);
  pinMode(EMERGENCY_BTN, INPUT_PULLUP);

  // Interrupt for emergency button
  attachInterrupt(digitalPinToInterrupt(EMERGENCY_BTN), triggerEmergency, FALLING);

  Serial.println("Smart Mobility Stick Ready");
}

void loop() {
  if (emergencyPressed) {
    handleEmergency();
    emergencyPressed = false;
  }

  long distance = measureDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= DANGER_DIST) {
    // Danger zone - rapid buzzing and strong vibration
    alertUser(3, 100, 100);
  } else if (distance > DANGER_DIST && distance <= WARNING_DIST) {
    // Warning zone - slow buzz
    alertUser(1, 200, 300);
  } else {
    // Clear path
    noTone(BUZZER_PIN);
    digitalWrite(VIBRATION_PIN, LOW);
  }

  delay(100);
}

long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999; // no obstacle detected

  return duration * 0.034 / 2;
}

void alertUser(int beeps, int onTime, int offTime) {
  for (int i = 0; i < beeps; i++) {
    tone(BUZZER_PIN, 1000);
    digitalWrite(VIBRATION_PIN, HIGH);
    delay(onTime);
    noTone(BUZZER_PIN);
    digitalWrite(VIBRATION_PIN, LOW);
    delay(offTime);
  }
}

void triggerEmergency() {
  emergencyPressed = true;
}

void handleEmergency() {
  // Signal to the Python script via serial to send WhatsApp message
  Serial.println("EMERGENCY");

  // Alert pattern
  for (int i = 0; i < 5; i++) {
    tone(BUZZER_PIN, 2000);
    digitalWrite(VIBRATION_PIN, HIGH);
    delay(300);
    noTone(BUZZER_PIN);
    digitalWrite(VIBRATION_PIN, LOW);
    delay(200);
  }
}
