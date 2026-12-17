const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 7;
const int buzzerPin = 8;

const float detectionRange = 100.0;  // cm
const float closestDistance = 5.0;   // cm

const unsigned long fastestInterval = 100;
const unsigned long slowestInterval = 800;
const unsigned long beepDuration = 60;

unsigned long previousBlink = 0;
unsigned long previousBeep = 0;
unsigned long beepStarted = 0;

bool ledState = false;
bool buzzerOn = false;

// Measure distance using the ultrasonic sensor
float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return -1.0;
  }

  return duration * 0.0343 / 2.0;
}

// Closer object = faster flashing and beeping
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

void stopAlerts() {
  ledState = false;
  digitalWrite(ledPin, LOW);

  noTone(buzzerPin);
  buzzerOn = false;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(trigPin, LOW);
  stopAlerts();

  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();
  float distance = getDistance();

  if (distance < 0 || distance > detectionRange) {
    Serial.println("No object in range");

    stopAlerts();

    // Allow alerts to start promptly on detection
    previousBlink = now;
    previousBeep = now;
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.println(" cm");

  unsigned long interval = getInterval(distance);

  // Blink LED
  if (now - previousBlink >= interval) {
    previousBlink = now;
    ledState = !ledState;
    digitalWrite(ledPin, ledState ? HIGH : LOW);
  }

  // Stop beep after its short duration
  if (buzzerOn && now - beepStarted >= beepDuration) {
    noTone(buzzerPin);
    buzzerOn = false;
  }   

  // Start the next beep
  if (!buzzerOn && now - previousBeep >= interval) {
    previousBeep = now;
    beepStarted = now;

    tone(buzzerPin, 2000);
    buzzerOn = true;
  }
}