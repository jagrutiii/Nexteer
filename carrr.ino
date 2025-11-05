#include <Arduino.h>
#include <ESP32Servo.h>

#define IR_SENSOR 34       // IR analog pin (A0)
#define TRIG_PIN 25        // Ultrasonic trigger
#define ECHO_PIN 26        // Ultrasonic echo (use voltage divider)
#define SERVO_PIN 14       // Servo signal pin

Servo steeringServo;

long duration;
int distance;
int irValue;

void setup() {
  Serial.begin(115200);
  pinMode(IR_SENSOR, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  steeringServo.attach(SERVO_PIN);
  steeringServo.write(90); // straight

  Serial.println("=== System Initialized ===");
  Serial.println("IR + Servo + Ultrasonic Test Mode (No Motor)");
  Serial.println("--------------------------------------------");
}

// ---- Ultrasonic distance measurement (in cm) ----
int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);
  int dist = duration * 0.034 / 2;
  return dist;
}

void loop() {
  irValue = analogRead(IR_SENSOR);
  distance = getDistance();

  Serial.print("IR: ");
  Serial.print(irValue);
  Serial.print(" | Distance: ");
  Serial.println(distance);

  // ---- LANE DETECTION (white detection fixed) ----
  if (irValue < 1500) {  // Now: lower value → white surface
    Serial.println("🟢 White line detected → Servo turning right (40°)");
    steeringServo.write(130);
    delay(500);
    steeringServo.write(90);
  }

  // ---- OBSTACLE DETECTION ----
  if (distance < 20 && distance > 0) {
    Serial.println("🔴 Object ahead → Would slow down motor");
  } else {
    Serial.println("⚪ Path clear → Would run motor normally");
  }

  delay(500);
}