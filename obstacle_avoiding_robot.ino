/*
  Autonomous Obstacle-Avoiding Robot
  Board:   Arduino Uno
  Sensor:  HC-SR04 ultrasonic sensor
  Driver:  L298N motor driver + 2 DC motors

  Logic: drive forward; if an obstacle is closer than STOP_DISTANCE_CM,
  stop, reverse briefly, turn right, then continue forward.
*/

// ---------- Pin connections ----------
const int TRIG_PIN = 9;    // HC-SR04 Trig
const int ECHO_PIN = 10;   // HC-SR04 Echo

const int ENA = 3;         // L298N enable A (PWM) - left motor speed
const int IN1 = 5;         // L298N IN1 - left motor
const int IN2 = 6;         // L298N IN2 - left motor
const int IN3 = 7;         // L298N IN3 - right motor
const int IN4 = 8;         // L298N IN4 - right motor
const int ENB = 11;        // L298N enable B (PWM) - right motor speed

// ---------- Settings (tune these while testing) ----------
const int STOP_DISTANCE_CM = 20;   // obstacle threshold
const int MOTOR_SPEED = 150;       // 0-255 PWM speed
const int TURN_TIME_MS = 450;      // how long to turn
const int REVERSE_TIME_MS = 300;   // how long to back up

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);   // for checking sensor readings in Serial Monitor
  stopMotors();
  delay(1000);          // short pause before starting
}

void loop() {
  int distance = getDistanceCm();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < STOP_DISTANCE_CM) {
    // Obstacle detected: stop, back up, turn, then continue
    stopMotors();
    delay(200);
    moveBackward();
    delay(REVERSE_TIME_MS);
    turnRight();
    delay(TURN_TIME_MS);
    stopMotors();
    delay(100);
  } else {
    moveForward();
  }

  delay(50);
}

// ---------- Distance measurement ----------
int getDistanceCm() {
  // Send a 10 microsecond pulse to trigger the sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure how long the echo pulse stays HIGH (timeout 30 ms)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1;  // no echo received
  }

  // Sound travels about 0.034 cm per microsecond; divide by 2 for round trip
  return duration * 0.034 / 2;
}

// ---------- Motor control ----------
void moveForward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnRight() {
  // Left motor forward, right motor backward
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
