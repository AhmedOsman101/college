// Motor test: forward 1s, pause 1s, backward 1s, pause 1s. Repeat.
// Same L298N pin map as assignment-2/assignment-2.ino. No sensors, no logic.

const int ENA = 3, IN1 = 5, IN2 = 6, IN3 = 9, IN4 = 10, ENB = 11;

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
}

void loop() {
  // Forward
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, 255); analogWrite(ENB, 255);
  delay(1000);

  // Stop
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  delay(1000);

  // Backward: flip both channels
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255); analogWrite(ENB, 255);
  delay(1000);

  // Stop
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  delay(1000);
}
