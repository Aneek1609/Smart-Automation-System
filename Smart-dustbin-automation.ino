// ========================================
// Smart Dustbin Line Follower Robot
// IR Sensors:  Left = 11, Right = 12
// L298N:       ENA=3, IN1=5, IN2=6
//              IN3=7, IN4=8, ENB=10
// HC-SR04:     Trig=2, Echo=A1
// Servo:       Signal=A0
// Library:     SoftwareServo (install from Library Manager)
// ========================================

#include <SoftwareServo.h>

// IR Sensor Pins
#define IR_LEFT   11
#define IR_RIGHT  12

// L298N Motor Driver Pins
#define ENA  3   // Left motor PWM
#define IN1  5
#define IN2  6
#define IN3  7
#define IN4  8
#define ENB  10  // Right motor PWM — works now since SoftwareServo doesn't use Timer1

// Ultrasonic Sensor Pins
#define TRIG_PIN  2
#define ECHO_PIN  A1

// Servo Pin
#define SERVO_PIN A0

// Distance threshold (cm)
#define DETECT_DISTANCE  20

// Speed Settings (0-255) — now BOTH motors are controlled, tune these together
#define SPEED_NORMAL  80  // same for both motors
#define SPEED_TURN     40

// Lid angles
#define LID_CLOSED  0
#define LID_OPEN    90

// Lid open duration (ms)
#define LID_OPEN_DELAY 3000

SoftwareServo lidServo;

void setup() {
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(LID_CLOSED);

  Serial.begin(9600);
}

void loop() {
  SoftwareServo::refresh(); // Keep servo signal alive

  long distance = getDistance();
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");

  if (distance > 0 && distance <= DETECT_DISTANCE) {
    stopMotors();
    openLid();
    closeLid();
    delay(500);
    return;
  }

  int leftSensor  = digitalRead(IR_LEFT);
  int rightSensor = digitalRead(IR_RIGHT);

  Serial.print("L:"); Serial.print(leftSensor);
  Serial.print(" R:"); Serial.println(rightSensor);

  if (leftSensor == 0 && rightSensor == 0) {
    moveForward();
  }
  else if (leftSensor == 0 && rightSensor == 1) {
    turnLeft();
  }
  else if (leftSensor == 1 && rightSensor == 0) {
    turnRight();
  }
  else {
    stopMotors();
  }
}

// -------- Ultrasonic --------

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;

  return duration * 0.034 / 2;
}

// -------- Servo --------

void openLid() {
  lidServo.write(LID_OPEN);
  Serial.println("Lid OPEN");
  for (int i = 0; i < LID_OPEN_DELAY / 20; i++) {
    SoftwareServo::refresh();
    delay(20);
  }
}

void closeLid() {
  lidServo.write(LID_CLOSED);
  Serial.println("Lid CLOSED");
  for (int i = 0; i < 300 / 20; i++) {
    SoftwareServo::refresh();
    delay(20);
  }
}

// -------- Motor Functions --------

void moveForward() {
  analogWrite(ENA, SPEED_NORMAL);
  analogWrite(ENB, SPEED_NORMAL); // Both motors same speed now!
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  analogWrite(ENA, 0);
  analogWrite(ENB, SPEED_NORMAL);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, SPEED_NORMAL);
  analogWrite(ENB, 0);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}