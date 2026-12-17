
// Left Motor
const int ENA = 5;
const int IN1 = 2;
const int IN2 = 3;

// Right Motor
const int ENB = 11;
const int IN3 = 4;
const int IN4 = 12;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void loop() {

  // BOTH MOTORS FORWARD - 5 seconds
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  delay(5000);

  // BOTH MOTORS STOP - 2 seconds
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  delay(2000);

  // BOTH MOTORS BACKWARD - 5 seconds
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  delay(5000);

  // BOTH MOTORS STOP - 2 seconds
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  delay(2000);
}


