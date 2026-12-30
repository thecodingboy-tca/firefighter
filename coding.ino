/*
  SMART FIRE DETECTION ROBOT
  Arduino Uno + L298N Motor Driver

  Features:
  1. Both motors move backward continuously.
  2. Flame detection stops both motors.
  3. Gas detection stops both motors.
  4. LED and buzzer turn ON during an alert.
*/

// ---------------- MOTOR PINS ----------------

const int ENA = 5;
const int IN1 = 7;
const int IN2 = 8;

const int ENB = 6;
const int IN3 = 9;
const int IN4 = 10;

int motorSpeed = 90;

// ---------------- SENSOR PINS ----------------

// IR line sensors
const int leftIR = 2;
const int rightIR = 3;

// Flame sensors
const int leftFlame = 11;
const int rightFlame = 12;

// MQ gas sensor
const int mqSensor = A0;

// ---------------- ALERT PINS ----------------

const int LED_PIN = A2;
const int BUZZER = 13;

// Adjust after testing your MQ sensor
const int GAS_THRESHOLD = 400;

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(9600);

  // Motor pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sensor pins
  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);

  pinMode(leftFlame, INPUT);
  pinMode(rightFlame, INPUT);

  // Alert pins
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  stopMotors();

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.println("Robot Starting...");
  Serial.println("MQ Sensor Warming Up...");

  // Keep motors stopped during initial warm-up
  delay(6000);

  Serial.println("Robot Started!");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Read sensors
  int leftFire = digitalRead(leftFlame);
  int rightFire = digitalRead(rightFlame);

  int gasValue = analogRead(mqSensor);

  // Read line sensors for monitoring
  int leftLine = digitalRead(leftIR);
  int rightLine = digitalRead(rightIR);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  // Flame sensors assumed active LOW
  bool fireDetected =
    (leftFire == LOW || rightFire == LOW);

  // Gas detection
  bool gasDetected =
    (gasValue >= GAS_THRESHOLD);

  // ---------------- DANGER DETECTION ----------------

  if (fireDetected || gasDetected) {

    stopMotors();

    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER, HIGH);

    Serial.println("WARNING!");
    Serial.println("Fire or Gas Detected!");

  }

  // ---------------- NORMAL CONDITION ----------------

  else {

    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER, LOW);

    // Both motors move backward
    moveBackward();

    Serial.println("No Danger - Moving Backward");
  }

  delay(1000);
}

// ---------------- MOTOR FUNCTIONS ----------------

// Your requested backward motor code
void moveBackward() {

  // Left motor backward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // Right motor backward
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  // Set motor speed
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// Stop both motors
void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
