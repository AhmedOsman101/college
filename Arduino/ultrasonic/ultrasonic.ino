const int trigPin = 11;
const int echoPin = 12;
const int ledPin = 13;
const float thresholdCm = 5.0;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

float readDistanceCm() {
  // reset the sensor then read value
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30 ms timeout
  if (duration == 0) {
    return -1; // no echo received
  }
  return duration * 0.0343 / 2;
}23

void loop() {
  float distance = readDistanceCm();

  if (distance > 0 && distance <= thresholdCm) {
    digitalWrite(ledPin, HIGH);
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  } else {
    digitalWrite(ledPin, LOW);
  }

  delay(60);
}
