// 4WD maze-solving robot — wall following + Left-Hand Rule.
// Target: Arduino UNO R3 + L298N + 3x HC-SR04.
// Pin map and component data: docs/Maze_Robot_Component-v2.md
// Maze this is tuned for: docs/Maze_Layout.md (5x5, 40 cm corridors).
// Start facing east in cell (0,0). There is no goal sensor: the robot
// drives through the goal cell and turns on — stop it when it arrives.
// DEBUG BUILD: heavy Serial logging + reduced speeds for bench testing.

#include <NewPing.h>

// ---- Wiring --------------------------------------------------------------
// Matches the working sample exactly — all digital pins, no A* constants.
// ENA/ENB must be PWM pins (6 and 11 on the Uno). Remove the L298N jumpers.
const int TRIG_LEFT  = 4, ECHO_LEFT  = 5;
const int TRIG_FRONT = 13, ECHO_FRONT = 12;
const int TRIG_RIGHT = 2, ECHO_RIGHT = 3;
const int ENA = 6, IN1 = 7, IN2 = 8, IN3 = 9, IN4 = 10, ENB = 11;

// ---- Settings ------------------------------------------------------------
const int MAX_CM         = 100;  // HC-SR04: use 2-200 cm; 0 = no echo
const int WALL_CM        = 35;   // side reading above this means an opening
const int FRONT_STOP_CM  = 12;   // stop this far (from the front sensor) ahead of a wall
const int FRONT_CONFIRM  = 2;    // front-wall reads in a row before a turn decision
const int JUNCTION_COUNT = 12;   // open-left reads at creep speed before a junction turn
const long SETTLE_MS     = 300;  // no new decision just after a maneuver

const int BASE_SPEED      = 90;   // PWM 0-255 — lowered for bench testing
const int TURN_SPEED      = 60;   // pivot speed; also creep speed past a left opening
const int MAX_CORRECTION  = 60;   // steering limit; must stay below BASE_SPEED so
                                  // neither wheel reverses during PD steering
const int MAX_ERROR_CM    = 40;   // cap the side difference fed to PID
const long TURN_MS        = 700;  // timed 90-degree pivot — calibrate on the car
const long REVERSE_MS     = 500;  // timed backing-up at a dead end

const float Kp = 4.0, Ki = 0.0, Kd = 0.3;
const float INTEGRAL_LIMIT = 50.0;  // anti-windup; Ki is 0, so PD for now
const float MAX_DTERM = 25.0;       // cap on the derivative's share of the correction

// Wall following when only one side has a wall (e.g. crossing a junction):
// hold this distance from that wall instead of using the open side. The cap
// stops a far-off wall from demanding a violent lane-change turn.
const int TARGET_CM          = 12;  // sensor-to-wall distance wanted
const int SINGLE_WALL_MAX_ERR = 10; // cm; bounds the single-wall error above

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
int openLeftCount  = 0;
int frontWallCount = 0;
bool turnAfterReverse = false;  // dead end: back up, then turn around

unsigned long loopCount = 0;

// ---- Debug logging -------------------------------------------------------
void debugState(const char* what) {
  Serial.print("DBG ");
  Serial.print(loopCount);
  Serial.print(" mode=");
  Serial.print(mode == FOLLOW ? "FOLLOW" : mode == PIVOT_LEFT ? "PIVOT_L" :
               mode == PIVOT_RIGHT ? "PIVOT_R" : "BACK_UP");
  Serial.print(" olc=");
  Serial.print(openLeftCount);
  Serial.print(" fwc=");
  Serial.print(frontWallCount);
  Serial.print(" | ");
  Serial.println(what);
}

void debugSensors(int f, int l, int r, const char* what) {
  Serial.print("DBG ");
  Serial.print(loopCount);
  Serial.print(" f=");
  Serial.print(f);
  Serial.print(" l=");
  Serial.print(l);
  Serial.print(" r=");
  Serial.print(r);
  Serial.print(" openL=");
  Serial.print(l > WALL_CM ? 1 : 0);
  Serial.print(" openR=");
  Serial.print(r > WALL_CM ? 1 : 0);
  Serial.print(" frontWall=");
  Serial.print(f < FRONT_STOP_CM ? 1 : 0);
  Serial.print(" | ");
  Serial.println(what);
}

void debugPID(float error, float dTerm, float correction, int baseSpeed, const char* what) {
  Serial.print("DBG ");
  Serial.print(loopCount);
  Serial.print(" error=");
  Serial.print(error, 1);
  Serial.print(" dTerm=");
  Serial.print(dTerm, 1);
  Serial.print(" corr=");
  Serial.print(correction, 1);
  Serial.print(" base=");
  Serial.print(baseSpeed);
  Serial.print(" L=");
  Serial.print(baseSpeed - (int)correction);
  Serial.print(" R=");
  Serial.print(baseSpeed + (int)correction);
  Serial.print(" | ");
  Serial.println(what);
}

void debugMotors(int left, int right, const char* what) {
  Serial.print("DBG ");
  Serial.print(loopCount);
  Serial.print(" motors L=");
  Serial.print(left);
  Serial.print(" R=");
  Serial.print(right);
  Serial.print(" | ");
  Serial.println(what);
}

// ---- Helpers -------------------------------------------------------------
int readCm(NewPing &sonar) {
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
  frontWallCount = 0;
  resetPID();  // prevents a dt spike when following resumes
  const char* name = m == FOLLOW ? "FOLLOW" : m == PIVOT_LEFT ? "PIVOT_LEFT" :
                     m == PIVOT_RIGHT ? "PIVOT_RIGHT" : "BACK_UP";
  Serial.print("DBG ");
  Serial.print(loopCount);
  Serial.print(" startMode=");
  Serial.print(name);
  Serial.print(" until=");
  Serial.print(modeUntil);
  Serial.println();
}

// ---- Setup and loop ------------------------------------------------------
void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  Serial.begin(9600);
  resetPID();
  Serial.println("DBG setup done");
}

void loop() {
  loopCount++;
  unsigned long now = millis();

  // ---- MANEUVER BRANCH ----------------------------------------------------
  // A timed maneuver runs until its timer expires.
  // The signed subtraction stays correct when millis() wraps around.
  if (mode != FOLLOW) {
    if      (mode == PIVOT_LEFT)  setMotors(-TURN_SPEED,  TURN_SPEED);
    else if (mode == PIVOT_RIGHT) setMotors( TURN_SPEED, -TURN_SPEED);
    else                          setMotors(-TURN_SPEED, -TURN_SPEED);  // BACK_UP

    debugMotors(mode == PIVOT_LEFT ? -TURN_SPEED : mode == PIVOT_RIGHT ? TURN_SPEED : -TURN_SPEED,
                mode == PIVOT_LEFT ? TURN_SPEED : mode == PIVOT_RIGHT ? -TURN_SPEED : -TURN_SPEED,
                "maneuver driving");

    if ((long)(now - modeUntil) < 0) {
      Serial.print("DBG ");
      Serial.print(loopCount);
      Serial.print(" maneuver not done, now=");
      Serial.print(now);
      Serial.print(" until=");
      Serial.print(modeUntil);
      Serial.println();
      return;
    }

    Serial.print("DBG ");
    Serial.print(loopCount);
    Serial.println(" maneuver expired -> stop");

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
    frontWallCount = 0;
    resetPID();
    Serial.print("DBG ");
    Serial.print(loopCount);
    Serial.print(" settleUntil=");
    Serial.println(settleUntil);
    return;
  }

  // ---- SENSE --------------------------------------------------------------
  // Ping one sensor at a time. Simultaneous pings interfere with each other.
  int f = readCm(sonarFront); delay(30);
  int l = readCm(sonarLeft);  delay(30);
  int r = readCm(sonarRight);

  now = millis();
  float dt = (now - lastTime) / 1000.0;
  dt = constrain(dt, 0.02, 0.25);  // no divide-by-zero, no spike after a pause
  lastTime = now;

  bool leftOpen  = l > WALL_CM;
  bool rightOpen = r > WALL_CM;
  bool frontWall = f < FRONT_STOP_CM;

  debugSensors(f, l, r, "sensed");

  // ---- DECIDE -------------------------------------------------------------
  // ---- Left-Hand Rule decisions ------------------------------------------
  if ((long)(now - settleUntil) < 0) {  // wrap-safe, same idiom as the maneuver expiry
    // Just after a pivot: never drive blind into a wall. Wait for the
    // settle window to pass, then let the normal decisions below handle it.
    Serial.print("DBG ");
    Serial.print(loopCount);
    Serial.print(" settling (until ");
    Serial.print(settleUntil);
    Serial.print("), now=");
    Serial.print(now);
    if (frontWall) {
      Serial.println(" frontWall during settle -> stop");
      stopMotors();
    } else {
      Serial.println();
    }
    return;
  } else if (frontWall) {
    // Corner or dead end. One noisy ping must not trigger a turn, so the
    // robot stops and confirms with a second read before deciding.
    frontWallCount++;
    Serial.print("DBG ");
    Serial.print(loopCount);
    Serial.print(" frontWall count=");
    Serial.print(frontWallCount);
    Serial.print(" / ");
    Serial.print(FRONT_CONFIRM);
    if (frontWallCount < FRONT_CONFIRM) {
      Serial.println(" -> wait for confirmation");
      stopMotors();
      return;
    }
    frontWallCount = 0;
    stopMotors();
    Serial.println(" -> front wall confirmed, deciding");
    if (leftOpen)       startMode(PIVOT_LEFT,  TURN_MS);
    else if (rightOpen) startMode(PIVOT_RIGHT, TURN_MS);
    else {
      turnAfterReverse = true;
      startMode(BACK_UP, REVERSE_MS);
    }
    return;
  } else {
    frontWallCount = 0;
    openLeftCount = 0;  // not at a front wall — no false junction accumulation
  }

  // ---- PD wall following ---------------------------------------------------
  // With both walls present, centre between them (error = l - r).
  // With only one wall, hold TARGET_CM from that wall and ignore the open
  // side — using l - r there would veer away from the opening and can
  // throw the robot into the far wall while crossing a junction.
  // When the LEFT side is open we are crossing a junction: keep parallel to
  // whatever wall is still present (usually the right wall) so the robot
  // approaches the pivot square-on. The junction count, not the PD, decides
  // when to turn. If both sides are open (crossroads), drive straight.
  bool leftWall  = l <= WALL_CM;
  bool rightWall = r <= WALL_CM;
  float error;
  if (leftWall && rightWall) {
    error = l - r;
  } else if (leftWall) {
    error = constrain(l - TARGET_CM, -SINGLE_WALL_MAX_ERR, SINGLE_WALL_MAX_ERR);
  } else if (rightWall) {
    error = constrain(TARGET_CM - r, -SINGLE_WALL_MAX_ERR, SINGLE_WALL_MAX_ERR);
  } else {
    error = 0;
  }
  error = constrain(error, -MAX_ERROR_CM, MAX_ERROR_CM);

  integral = constrain(integral + error * dt, -INTEGRAL_LIMIT, INTEGRAL_LIMIT);
  float derivative = (error - lastError) / dt;
  lastError = error;
  float dTerm = constrain(Kd * derivative, -MAX_DTERM, MAX_DTERM);
  // While crossing a junction (left side open) the sudden opening makes the
  // derivative spike and slam the steering. The junction count decides the
  // turn here, so kill the derivative term and let the PD just hold course.
  if (leftOpen) {
    dTerm = 0;
  }

  float correction = PID_SIGN * (Kp * error + Ki * integral + dTerm);
  correction = constrain(correction, -MAX_CORRECTION, MAX_CORRECTION);

  debugPID(error, dTerm, correction, 0, "computed");

  // Creep while a left opening is being passed, so junction reads are
  // spaced closely in distance and the pivot lands mid-junction.
  int baseSpeed = leftOpen ? TURN_SPEED : BASE_SPEED;
  setMotors(baseSpeed - (int)correction, baseSpeed + (int)correction);

  debugMotors(baseSpeed - (int)correction, baseSpeed + (int)correction, "PD driving");

  // Serial log: front left right correction
  Serial.print(f); Serial.print(' ');
  Serial.print(l); Serial.print(' ');
  Serial.print(r); Serial.print(' ');
  Serial.println((int)correction);
}
