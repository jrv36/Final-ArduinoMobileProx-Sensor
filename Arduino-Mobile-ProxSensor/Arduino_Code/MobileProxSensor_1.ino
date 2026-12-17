
// ==========================================
// ARDUINO MOBILE PROXIMITY ALARM ROBOT
// Forward + Pause + Reverse + LED + Buzzer
// ==========================================

// Ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;

// LED and buzzer
const int ledPin = 7;
const int buzzerPin = 8;

// L298N motor driver - Left motor
const int ENA = 5;
const int IN1 = 2;
const int IN2 = 3;

// L298N motor driver - Right motor
const int ENB = 11;
const int IN3 = 4;
const int IN4 = 12;

// Distance settings
const float detectionRange = 100.0;
const float detectionDistance = 8.0;
const float reverseClearDistance = 30.0;
const float closestDistance = 5.0;

// Alarm settings
const unsigned long fastestInterval = 100;
const unsigned long slowestInterval = 800;
const unsigned long beepDuration = 60;

// Motor speed
const int motorSpeed = 180;

// Timing
const unsigned long pauseDuration = 1000;

// Timing variables
unsigned long previousBlink = 0;
unsigned long previousBeep = 0;
unsigned long beepStarted = 0;
unsigned long pauseStarted = 0;

// Robot states
bool ledState = false;
bool buzzerOn = false;
bool obstacleDetected = false;
bool reversing = false;


// ==========================================
// DISTANCE MEASUREMENT
// ==========================================

float getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return -1.0;
  }

  return duration * 0.0343 / 2.0;
}


// ==========================================
// ALARM SPEED
// ==========================================

unsigned long getInterval(float distance) {

  distance = constrain(
    distance, closestDistance, detectionRange
  );

  float fraction =
    (distance - closestDistance) /
    (detectionRange - closestDistance);

  return (unsigned long)(
    fastestInterval +
    fraction * (slowestInterval - fastestInterval)
  );
}


// ==========================================
// STOP ALARM
// ==========================================

void stopAlerts() {

  ledState = false;
  digitalWrite(ledPin, LOW);

  noTone(buzzerPin);
  buzzerOn = false;
}


// ==========================================
// FORWARD MOVEMENT
// ==========================================

void moveForward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}


// ==========================================
// REVERSE MOVEMENT
// ==========================================

void moveBackward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}


// ==========================================
// STOP BOTH MOTORS
// ==========================================

void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}


// ==========================================
// LED AND BUZZER
// ==========================================

void runAlerts(unsigned long interval,
               unsigned long now) {

  // Flash LED
  if (now - previousBlink >= interval) {

    previousBlink = now;
    ledState = !ledState;

    digitalWrite(ledPin, ledState);
  }

  // Stop buzzer after beep duration
  if (buzzerOn &&
      now - beepStarted >= beepDuration) {

    noTone(buzzerPin);
    buzzerOn = false;
  }

  // Start next beep
  if (!buzzerOn &&
      now - previousBeep >= interval) {

    previousBeep = now;
    beepStarted = now;

    tone(buzzerPin, 2000);
    buzzerOn = true;
  }
}


// ==========================================
// SETUP
// ==========================================

void setup() {

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(trigPin, LOW);

  stopMotors();
  stopAlerts();

  Serial.begin(9600);
}


// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  unsigned long now = millis();

  float distance = getDistance();

  // Invalid sensor reading
  if (distance < 0) {

    stopMotors();
    stopAlerts();

    obstacleDetected = false;
    reversing = false;

    Serial.println("Sensor error - stopped");
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | ");


  // ========================================
  // OBSTACLE DETECTION
  // ========================================

  if (distance <= detectionDistance &&
      !obstacleDetected &&
      !reversing) {

    obstacleDetected = true;
    pauseStarted = now;

    stopMotors();

    Serial.println("Obstacle detected - stopping");
  }


  // ========================================
  // PAUSE FOR 1 SECOND
  // ========================================

  if (obstacleDetected) {

    stopMotors();

    Serial.println("PAUSED");

    if (now - pauseStarted >= pauseDuration) {

      obstacleDetected = false;
      reversing = true;

      Serial.println("Reversing now");
    }
  }


  // ========================================
  // REVERSE UNTIL GREATER THAN 30 CM
  // ========================================

  if (reversing) {

    if (distance > reverseClearDistance) {

      reversing = false;

      stopMotors();

      Serial.println("Path clear - forward");
    }

    else {

      moveBackward();

      Serial.println("REVERSING");
    }
  }


  // ========================================
  // NORMAL FORWARD MOVEMENT
  // ========================================

  if (!obstacleDetected && !reversing) {

    moveForward();
  }


  // ========================================
  // PROXIMITY ALARM
  // ========================================

  if (distance <= detectionRange) {

    unsigned long interval = getInterval(distance);

    runAlerts(interval, now);
  }

  else {

    stopAlerts();
  }
}
