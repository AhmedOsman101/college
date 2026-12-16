// 4WD maze-solving robot — wall following + Left-Hand Rule.
// Target: Arduino UNO R3 + L298N + 3x HC-SR04.
// Pin map and component data: docs/Maze_Robot_Component-v2.md

#include <NewPing.h>

// ---- Wiring --------------------------------------------------------------
// The analog pins work as digital pins, so D13 (onboard LED) stays free.
// A0/A1 = left, A2/A3 = front, A4/A5 = right.
const int TRIG_LEFT  = A0, ECHO_LEFT  = A1;
const int TRIG_FRONT = A2, ECHO_FRONT = A3;
const int TRIG_RIGHT = A4, ECHO_RIGHT = A5;

// ENA/ENB must be PWM pins. Remove the L298N enable jumpers.
const int ENA = 3, IN1 = 5, IN2 = 6, IN3 = 9, IN4 = 10, ENB = 11;

// ---- Settings ------------------------------------------------------------
const int MAX_CM         = 100;  // HC-SR04: use 2-200 cm; 0 = no echo
const int WALL_CM        = 35;   // side reading above this means an opening
const int FRONT_STOP_CM  = 12;   // stop this far from a wall ahead
const int JUNCTION_COUNT = 4;    // consecutive open-left reads before a turn
const long SETTLE_MS     = 300;  // no new decision just after a maneuver

const int BASE_SPEED      = 150;  // PWM 0-255
const int TURN_SPEED      = 130;
const int MAX_CORRECTION  = 90;   // keeps both wheels inside 0-255
const int MAX_ERROR_CM    = 40;   // cap the side difference fed to PID
const long TURN_MS        = 700;  // timed 90-degree pivot — tune on the car
const long REVERSE_MS     = 500;  // timed backing-up at a dead end

const float Kp = 4.0, Ki = 0.0, Kd = 0.3;
const float INTEGRAL_LIMIT = 50.0;  // anti-windup; Ki is 0, so PD for now

// Set to -1 if the robot steers toward the nearer wall.
const int PID_SIGN = 1;

// Set true if that side spins backwards with the pin order above.
const bool LEFT_INVERT  = false;
const bool RIGHT_INVERT = false;

// ---- Objects and state ---------------------------------------------------
NewPing sonarLeft (TRIG_LEFT,  ECHO_LEFT,  MAX_CM);
NewPing sonarFront(TRIG_FRONT, ECHO_FRONT, MAX_CM);
NewPing sonarRight(TRIG_RIGHT, ECHO_RIGHT, MAX_CM);

enum Mode { FOLLOW, PIVOT_LEFT, PIVOT_RIGHT, BACK_UP };
Mode mode = FOLLOW;

unsigned long modeUntil   = 0;
unsigned long settleUntil = 0;
unsigned long lastTime    = 0;
float integral = 0, lastError = 0;
int openLeftCount = 0;
bool turnAfterReverse = false;  // dead end: back up, then turn around

// ---- Helpers -------------------------------------------------------------
int readCm(NewPing &sonar) {
  // Single ping keeps the loop fast (about 8 Hz with three sensors).
  // ping_median() is more stable but takes ~150 ms per sensor.
  int cm = sonar.ping_cm();
  return (cm == 0) ? MAX_CM : cm;  // no echo = open space
}

// A negative speed means reverse for that side.
void setMotors(int left, int right) {
  left  = constrain(left,  -255, 255);
  right = constrain(right, -255, 255);

  bool lf = (left  >= 0) ^ LEFT_INVERT;
  bool rf = (right >= 0) ^ RIGHT_INVERT;

  digitalWrite(IN1, lf ? HIGH : LOW);
  digitalWrite(IN2, lf ? LOW  : HIGH);
  digitalWrite(IN3, rf ? HIGH : LOW);
  digitalWrite(IN4, rf ? LOW  : HIGH);

  analogWrite(ENA, abs(left));
  analogWrite(ENB, abs(right));
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void resetPID() {
  integral  = 0;
  lastError = 0;
  lastTime  = millis();
}

void startMode(Mode m, long durationMs) {
  mode = m;
  modeUntil = millis() + durationMs;
  openLeftCount = 0;
  resetPID();  // prevents a dt spike when following resumes
}

// ---- Setup and loop ------------------------------------------------------
void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  Serial.begin(9600);
  resetPID();
}

void loop() {
  unsigned long now = millis();

  // A timed maneuver runs until its timer expires.
  if (mode != FOLLOW) {
    if      (mode == PIVOT_LEFT)  setMotors(-TURN_SPEED,  TURN_SPEED);
    else if (mode == PIVOT_RIGHT) setMotors( TURN_SPEED, -TURN_SPEED);
    else                          setMotors(-TURN_SPEED, -TURN_SPEED);  // BACK_UP

    if (now < modeUntil) return;

    stopMotors();

    // A dead end needs a turn around, not just reverse into the wall again.
    if (mode == BACK_UP && turnAfterReverse) {
      turnAfterReverse = false;
      startMode(PIVOT_LEFT, 2 * TURN_MS);
      return;
    }

    mode = FOLLOW;
    settleUntil = now + SETTLE_MS;
    openLeftCount = 0;
    resetPID();
    return;
  }

  // Ping one sensor at a time. Simultaneous pings interfere with each other.
  int f = readCm(sonarFront); delay(30);
  int l = readCm(sonarLeft);  delay(30);
  int r = readCm(sonarRight);

  now = millis();
  float dt = (now - lastTime) / 1000.0;
  if (dt < 0.001) return;   // no divide by zero
  if (dt > 0.25)  dt = 0.25;  // ignore long gaps
  lastTime = now;

  bool leftOpen  = l > WALL_CM;
  bool rightOpen = r > WALL_CM;
  bool frontWall = f < FRONT_STOP_CM;

  openLeftCount = leftOpen ? openLeftCount + 1 : 0;

  // ---- Left-Hand Rule decisions ------------------------------------------
  if (now >= settleUntil) {
    if (frontWall) {                       // corner or dead end
      stopMotors();
      if (leftOpen)       startMode(PIVOT_LEFT,  TURN_MS);
      else if (rightOpen) startMode(PIVOT_RIGHT, TURN_MS);
      else {
        turnAfterReverse = true;
        startMode(BACK_UP, REVERSE_MS);
      }
      return;
    }
    // The left wall ends: turn left to keep following it.
    if (openLeftCount >= JUNCTION_COUNT) {
      startMode(PIVOT_LEFT, TURN_MS);
      return;
    }
    // Front open and left wall present: keep following (also the correct
    // behaviour at a crossroad under the Left-Hand Rule).
  }

  // ---- PID wall following ------------------------------------------------
  float error = constrain(l - r, -MAX_ERROR_CM, MAX_ERROR_CM);
  integral = constrain(integral + error * dt, -INTEGRAL_LIMIT, INTEGRAL_LIMIT);
  float derivative = (error - lastError) / dt;
  lastError = error;

  float correction = PID_SIGN * (Kp * error + Ki * integral + Kd * derivative);
  correction = constrain(correction, -MAX_CORRECTION, MAX_CORRECTION);

  setMotors(BASE_SPEED - (int)correction, BASE_SPEED + (int)correction);

  // Serial log: front left right correction
  Serial.print(f); Serial.print(' ');
  Serial.print(l); Serial.print(' ');
  Serial.print(r); Serial.print(' ');
  Serial.println((int)correction);
}
