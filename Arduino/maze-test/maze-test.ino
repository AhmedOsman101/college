/*
 * Maze-solving robot: Arduino UNO + L298N + 3x HC-SR04 + 4 DC motors   (v4)
 *
 * Layers (top of the list never touches hardware below the next one):
 *   1. Configuration
 *   2. Sensors     non-blocking, interrupt-timed, gate filtered
 *   3. Motors      single output point with front emergency interlock
 *   4. PID         corridor alignment only
 *   5. Navigation  state machine + wall-following strategy
 *   6. Commands, debug, setup, loop
 *
 * Serial Monitor: 115200 baud, line ending "Newline".
 *   g = run maze        x = STOP             s = sensor monitor
 *   c = PID corridor test (no junction decisions)
 *   l = left motors     r = right motors     f = forward    b = reverse
 *   a = turn left 90    d = turn right 90    u = turn 180
 *   v = debug on/off    p6.0 / i0.3 / k2.5 = set Kp / Ki / Kd (until reset)
 *
 * REMOVE the ENA and ENB jumpers on the L298N before wiring D9 and D10.
 * Add 10k pull-down resistors from ENA and ENB to GND: the pins float while
 * the Arduino resets, which can make the motors twitch.
 *
 * If the log timestamps jump back to 0 or "BOOT" is printed again in the
 * middle of a run, the Arduino is RESETTING (brown-out from motor current).
 * That looks exactly like "does a few moves and stops". Fix the power:
 * separate supply for the Arduino, 470-1000 uF across the L298N motor supply.
 *
 * v2 fixes: stuck timer only counts real driving, MIN_SPEED floor, turn counter
 *   reset by driving time, 2-sample emergency stop, PID on fresh samples only,
 *   differential-preserving speed clamp, active brake, state/decision log.
 * v3 fixes: PID drops a side that reads "opening" at once, watchdog for
 *   standing still in a driving state, optional start button, shorter timeout.
 *
 * v4 fixes (the robot sees and reacts too late):
 *  - Ping timing. Pings were spaced a fixed 20 ms from the TRIGGER, although a
 *    wall 10 cm away answers in 0.6 ms. Sequence F-L-F-R = 80 ms, so the front
 *    was refreshed every 40 ms and the sides every 80 ms. Now the 12 ms quiet
 *    time starts when the previous measurement ENDS, and each sensor has its
 *    own range timeout (front ~150 cm, sides ~75 cm). Front ~26 ms, sides ~52 ms.
 *  - Filter lag. The median-of-3 needed 2 NEW samples before any change showed
 *    up, so every value was 1-2 samples old (80 ms front, 160 ms sides). It is
 *    replaced by a gate filter: a normal change is used at once (zero lag), a
 *    jump bigger than GATE_CM must be seen twice in the same direction.
 *  - Opening detection waited for 2 more confirmations AFTER the filter had
 *    already confirmed (OPENING_CONFIRM 2 -> 1). ~200 ms average -> ~80 ms.
 *  - Steering authority. The wheel speeds were limited to MIN_SPEED..MAX_SPEED
 *    = 60..80, so the PID could only ever make a 20 PWM difference between the
 *    sides, however big the error. MAX_SPEED raised, clamp keeps the difference.
 *  - Stop distance raised (7 -> 9 cm) and frontBlocked() needs two close raw
 *    readings, since single-sample spikes are no longer removed by a median.
 *  - APPROACH_MS 250 -> 370: the opening is seen ~120 ms earlier, this keeps
 *    the stop position at the junction the same. Re-tune if needed.
 *  - SETTLE_MS 300 -> 150, STALE_MS 350 -> 250.
 *  - The debug line shows the real sample rate of each sensor: Hz F/L/R.
 */

#include <Arduino.h>
#include <avr/interrupt.h>

// ============================================================
// 1. CONFIGURATION
// ============================================================

// --- Fixed wiring (do not change) ---
const uint8_t PIN_IN1 = 7,  PIN_ENA = 6,  PIN_ENB = 11;
const uint8_t PIN_IN2 = 8, PIN_IN3 = 9, PIN_IN4 = 10;
const uint8_t PIN_TRIG_LEFT = 4,  PIN_ECHO_LEFT = 5;
const uint8_t PIN_TRIG_FRONT = 13, PIN_ECHO_FRONT = 12;
const uint8_t PIN_TRIG_RIGHT = 2, PIN_ECHO_RIGHT = 3;

// --- Behaviour ---
const bool AUTO_START    = true;   // true = run the maze 3 s after power-up / reset
const uint8_t START_BUTTON_PIN = 255;  // e.g. A0 with a button to GND; 255 = no button.
                                       // With a button, set AUTO_START = false.
const bool DEBUG_DEFAULT = true;
const bool RIGHT_HAND_RULE = true;  // false = left-hand rule
const bool BRAKE_ON_STOP = true;    // L298N active brake (both inputs HIGH) instead of coasting

// --- Motor orientation and balance ---
const bool LEFT_MOTOR_INVERTED  = false;
const bool RIGHT_MOTOR_INVERTED = false;
const int  LEFT_TRIM  = 0;          // PWM added to left side while driving
const int  RIGHT_TRIM = 0;

// --- Speeds (PWM 0..255). STARTING VALUES: calibrate. ---
const int BASE_SPEED = 65;
const int MIN_SPEED  = 60;
const int MAX_SPEED  = 100;         // v4: was 80. The PID steers by at most MAX_SPEED - MIN_SPEED
                                    // (80-60 = 20 PWM before). If the robot gets too fast while
                                    // correcting, lower PID_OUTPUT_LIMIT rather than MAX_SPEED.
const int TURN_SPEED = 95;

// --- PID. STARTING VALUES for tuning, not universal constants. ---
const float KP_DEFAULT = 6.0f;      // PWM per cm
const float KI_DEFAULT = 0.3f;      // PWM per (cm*s)
const float KD_DEFAULT = 2.5f;      // PWM per (cm/s)
const float PID_OUTPUT_LIMIT   = 50.0f;
const float PID_INTEGRAL_LIMIT = 20.0f;   // max PWM the I term may add
const float PID_ERROR_LIMIT    = 8.0f;    // cm
const float PID_D_FILTER       = 0.6f;    // 0 = none, 0.9 = heavy
const float PID_DT_NOMINAL     = 0.05f;   // s, used for the first step after a reset

// --- Geometry: assumes 35 cm corridor, robot 15 cm wide x 26 cm long ---
const float TARGET_WALL_CM  = 10.0f;  // (corridor - robot width) / 2
const float WALL_PRESENT_CM = 19.0f;  // side below this = wall
const float OPENING_CM      = 25.0f;  // side above this = opening
const float FRONT_STOP_CM   = 9.0f;   // stop and decide (v4: was 7)
const float FRONT_CLEAR_CM  = 20.0f;  // front counts as a usable path
const float FRONT_SLOW_CM   = 22.0f;  // start slowing down
const float EMERGENCY_CM    = 6.0f;   // two consecutive close readings: immediate stop (v4: was 5)
const float EXIT_CLEAR_CM   = 40.0f;  // front distance that counts as "outside"
const uint8_t OPENING_CONFIRM = 1;    // extra samples to change wall state. The sensor filter
                                      // already needs 2 samples for a jump; raise to 2 only if
                                      // you get false openings.
const uint8_t EXIT_CONFIRM    = 2;    // all-open entries in a row = exit

// --- Timing (ms). Turn times MUST be calibrated. ---
const uint16_t TURN_RIGHT_90_MS = 450;
const uint16_t TURN_LEFT_90_MS  = 450;
const uint16_t TURN_180_MS      = 900;
const uint16_t MAX_TURN_MS      = 2000;  // hard cap on any turn
const uint16_t APPROACH_MS      = 370;   // opening seen -> robot centre in junction
const uint16_t ENTRY_MS         = 600;   // drive into the new corridor
const uint16_t SETTLE_MS        = 150;   // stand still before deciding
const uint16_t START_DELAY_MS   = 3000;
const uint16_t TEST_DURATION_MS = 1500;
const uint16_t STUCK_MS         = 3000;  // driving forward with front distance frozen
const uint16_t WAIT_LIMIT_MS    = 2500;  // standing still in a driving state
const uint16_t PROGRESS_MS      = 400;   // driving this long resets the turn counter
const uint8_t  MAX_TURNS_WITHOUT_PROGRESS = 5;

// --- Sensors ---
const uint32_t SENSOR_GUARD_US   = 12000UL;  // quiet time AFTER a measurement ends, before the next ping.
                                             // Too many phantom short readings? raise to 15000-20000.
const uint32_t TIMEOUT_FRONT_US  = 9000UL;   // ~154 cm range for the front sensor
const uint32_t TIMEOUT_SIDE_US   = 4500UL;   // ~77 cm range for the side sensors (only <25 cm matters)
const float    GATE_CM       = 6.0f;         // bigger jumps must be seen twice in the same direction
const uint8_t  MIN_SAMPLES   = 3;            // samples needed after a reset before a sensor is "ready"
const float    MIN_VALID_CM = 2.0f;
const float    MAX_VALID_CM = 150.0f;        // also means "nothing in range"
const uint8_t  FAULT_LIMIT  = 8;             // consecutive failures -> ERROR
const uint16_t STALE_MS     = 250;
const uint16_t DEBUG_INTERVAL_MS = 1000;

// ============================================================
// TYPES (all declared before any function: Arduino IDE needs this)
// ============================================================

enum SensorId : uint8_t { LEFT = 0, FRONT = 1, RIGHT = 2 };

struct Sensor {
  uint8_t  trigPin, echoPin;
  uint32_t timeoutUs;          // range limit of this sensor
  uint8_t  count;              // samples since the last reset (saturates at MIN_SAMPLES)
  int8_t   pendingDir;         // direction of an unconfirmed big jump, 0 = none
  float    rawCm, filteredCm, prevRawCm;
  uint8_t  faultStreak;
  bool     lastWasFar;
  uint32_t lastGoodMs, lastTrigMs;
  uint16_t sampleNo;
};

struct WallTracker {
  bool     known, present;
  uint8_t  streak;
  uint16_t seenSample;
};

enum WallMode : uint8_t { WALLS_NONE, WALLS_BOTH, WALL_LEFT, WALL_RIGHT };

struct Pid {
  float    kp, ki, kd;
  float    error, pTerm, iTerm, dTerm, dFiltered, output, previousError;
  bool     hasPrevious;
  WallMode mode;
  uint32_t lastUs;
  uint16_t seenSamples;
};

enum RobotState : uint8_t {
  INITIALIZING, MOVING_FORWARD, FOLLOWING_LEFT_WALL, FOLLOWING_RIGHT_WALL,
  APPROACHING_INTERSECTION, DECIDING, TURNING_LEFT, TURNING_RIGHT,
  DEAD_END, ENTERING_OPENING, STOPPED, ERROR_STATE
};

enum RunMode : uint8_t { MODE_IDLE, MODE_MAZE, MODE_CORRIDOR, MODE_MONITOR, MODE_TEST };

enum Action : uint8_t { ACT_NONE, ACT_FORWARD, ACT_LEFT, ACT_RIGHT, ACT_UTURN };

struct Robot {
  RobotState state;
  RunMode    mode;
  Action     decision;
  char       test;
  uint32_t   stateStartMs;
  uint32_t   drivenMs;          // time actually spent driving in this state
  uint32_t   lastLoopMs;
  uint32_t   stuckDrivenMs;     // driving time with the front distance unchanged
  uint32_t   progressMs;        // driving time since the last turn
  uint32_t   waitMs;            // time standing still although the state wants to drive
  float      stuckRefCm;
  uint8_t    turnsWithoutProgress;
  uint8_t    openCount;
  const __FlashStringHelper *reason;
};

// Forward declarations (defined in section 6, used earlier)
const __FlashStringHelper *stateName(RobotState s);
const __FlashStringHelper *actionName(Action a);
void printSensor(const __FlashStringHelper *label, uint8_t id);

// ============================================================
// GLOBAL OBJECTS
// ============================================================

Sensor sensors[3] = {
  { PIN_TRIG_LEFT,  PIN_ECHO_LEFT,  TIMEOUT_SIDE_US  },
  { PIN_TRIG_FRONT, PIN_ECHO_FRONT, TIMEOUT_FRONT_US },
  { PIN_TRIG_RIGHT, PIN_ECHO_RIGHT, TIMEOUT_SIDE_US  }
};
WallTracker leftWall, rightWall;
Pid   pid = { KP_DEFAULT, KI_DEFAULT, KD_DEFAULT };
Robot robot;
int   pwmLeftNow = 0, pwmRightNow = 0;
bool  debugEnabled = DEBUG_DEFAULT;

// Shared with the interrupt routine
volatile uint8_t  echoMask = 0;
volatile uint32_t echoRiseUs = 0, echoWidthUs = 0;
volatile bool     echoRose = false, echoDone = false;

// ============================================================
// 2. SENSORS
// ============================================================

// D3, D5 and D7 are all on PORTD, so one pin-change interrupt times them all.
ISR(PCINT2_vect) {
  uint32_t now = micros();
  bool high = (PIND & echoMask) != 0;
  if (high && !echoRose) {
    echoRiseUs = now;
    echoRose = true;
  } else if (!high && echoRose && !echoDone) {
    echoWidthUs = now - echoRiseUs;
    echoDone = true;
  }
}

// Gate filter. A reading close to the current value is used IMMEDIATELY (no lag
// while a wall is approached smoothly). A jump bigger than GATE_CM is held back
// until the next sample jumps the same way: one spike is rejected, a real
// opening or wall is accepted after two samples.
void storeSample(Sensor &s, float cm) {
  s.prevRawCm = s.rawCm;
  s.rawCm = cm;

  float diff = cm - s.filteredCm;
  if (s.count == 0 || fabs(diff) <= GATE_CM) {
    s.filteredCm = cm;
    s.pendingDir = 0;
  } else {
    int8_t dir = (diff > 0) ? 1 : -1;
    if (s.pendingDir == dir) {          // second big jump in the same direction
      s.filteredCm = cm;
      s.pendingDir = 0;
    } else {
      s.pendingDir = dir;               // first sight: wait for confirmation
    }
  }

  if (s.count < MIN_SAMPLES) s.count++;
  s.faultStreak = 0;
  s.lastWasFar = (cm >= MAX_VALID_CM);
  s.lastGoodMs = millis();
  s.sampleNo++;
}

void storeFault(Sensor &s) {
  if (s.faultStreak < 255) s.faultStreak++;
  s.lastWasFar = false;
}

void resetSensorFilters() {
  for (uint8_t i = 0; i < 3; i++) {
    sensors[i].count = 0;
    sensors[i].pendingDir = 0;
  }
  leftWall  = WallTracker();
  rightWall = WallTracker();
}

// Call every loop. Pings one sensor at a time: front, left, front, right.
// The next ping is allowed SENSOR_GUARD_US after the previous measurement ENDED
// (echo received or range timeout), not a fixed time after it started.
void serviceSensors() {
  static const uint8_t SEQUENCE[4] = { FRONT, LEFT, FRONT, RIGHT };
  static uint8_t  step = 0;
  static uint8_t  active = FRONT;
  static bool     measuring = false;
  static uint32_t trigUs = 0;      // when the current ping was sent
  static uint32_t endUs  = 0;      // when the last measurement ended

  uint32_t nowUs = micros();

  if (measuring) {
    noInterrupts();
    bool done = echoDone, rose = echoRose;
    uint32_t width = echoWidthUs;
    interrupts();

    Sensor &s = sensors[active];
    if (done) {
      float cm = width * 0.01715f;              // us -> cm, there and back
      storeSample(s, constrain(cm, MIN_VALID_CM, MAX_VALID_CM));
      measuring = false;
    } else if (nowUs - trigUs >= s.timeoutUs) {
      if (rose) storeSample(s, MAX_VALID_CM);   // sensor alive, nothing in range
      else      storeFault(s);                  // no response: NOT an open path
      measuring = false;
    }
    if (!measuring) {
      echoMask = 0;
      endUs = nowUs;
    }
    return;
  }

  if (nowUs - endUs < SENSOR_GUARD_US) return;

  active = SEQUENCE[step];
  step = (step + 1) % 4;
  Sensor &s = sensors[active];

  if (digitalRead(s.echoPin) == HIGH) {
    // The previous "nothing in range" echo of this sensor is still high
    // (original HC-SR04: 38 ms, some clones: ~200 ms). Nothing was sent,
    // so only a short pause before the next sensor.
    if (s.lastWasFar && millis() - s.lastTrigMs < 250) storeSample(s, MAX_VALID_CM);
    else storeFault(s);
    endUs = nowUs - SENSOR_GUARD_US + 2000UL;
    return;
  }

  noInterrupts();
  echoRose = false;
  echoDone = false;
  echoMask = digitalPinToBitMask(s.echoPin);
  interrupts();

  digitalWrite(s.trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(s.trigPin, HIGH);
  delayMicroseconds(10);                        // required trigger pulse
  digitalWrite(s.trigPin, LOW);

  trigUs = micros();
  s.lastTrigMs = millis();
  measuring = true;
}

// Latest filtered distances in cm. Always check sensorFailed()/sensorReady().
float readLeftSensor()  { return sensors[LEFT].filteredCm; }
float readFrontSensor() { return sensors[FRONT].filteredCm; }
float readRightSensor() { return sensors[RIGHT].filteredCm; }

bool sensorFailed(uint8_t id) { return sensors[id].faultStreak >= FAULT_LIMIT; }

bool sensorReady(uint8_t id) {
  return sensors[id].count >= MIN_SAMPLES && !sensorFailed(id) &&
         millis() - sensors[id].lastGoodMs < STALE_MS;
}

bool allSensorsReady() {
  return sensorReady(LEFT) && sensorReady(FRONT) && sensorReady(RIGHT);
}

void updateWall(WallTracker &w, uint8_t id) {
  const Sensor &s = sensors[id];
  if (s.count < MIN_SAMPLES || s.sampleNo == w.seenSample) return;
  w.seenSample = s.sampleNo;

  if (!w.known) {
    w.known = true;
    w.present = s.filteredCm < (WALL_PRESENT_CM + OPENING_CM) / 2;
    return;
  }
  bool wantsChange = w.present ? (s.filteredCm > OPENING_CM)
                               : (s.filteredCm < WALL_PRESENT_CM);
  w.streak = wantsChange ? w.streak + 1 : 0;
  if (w.streak >= OPENING_CONFIRM) {
    w.present = !w.present;
    w.streak = 0;
  }
}

void detectWalls() {
  updateWall(leftWall, LEFT);
  updateWall(rightWall, RIGHT);
}

// The gate filter uses a close reading at once, so a stop additionally needs
// the PREVIOUS raw reading to be close too: one bad sample cannot "block" the front.
bool frontBlocked() {
  const Sensor &s = sensors[FRONT];
  return sensorReady(FRONT) && s.filteredCm <= FRONT_STOP_CM &&
         s.prevRawCm <= FRONT_STOP_CM + 3.0f;
}
bool frontClear()   { return sensorReady(FRONT) && readFrontSensor() >= FRONT_CLEAR_CM; }

// Raw readings on purpose (fast), but two in a row so one EMI spike is ignored.
bool frontEmergency() {
  const Sensor &s = sensors[FRONT];
  return s.count >= 2 && millis() - s.lastGoodMs < STALE_MS &&
         s.rawCm <= EMERGENCY_CM && s.prevRawCm <= EMERGENCY_CM + 3.0f;
}

bool leftOpen()  { return leftWall.known && !leftWall.present; }
bool rightOpen() { return rightWall.known && !rightWall.present; }

// ============================================================
// 3. MOTORS
// ============================================================

void driveChannel(uint8_t pinA, uint8_t pinB, uint8_t pinEn, int speed, bool inverted) {
  if (speed == 0) {
    if (BRAKE_ON_STOP) {                 // both inputs HIGH + enable HIGH = brake
      digitalWrite(pinA, HIGH);
      digitalWrite(pinB, HIGH);
      analogWrite(pinEn, 255);
    } else {                             // coast
      digitalWrite(pinA, LOW);
      digitalWrite(pinB, LOW);
      analogWrite(pinEn, 0);
    }
    return;
  }
  int magnitude = constrain(abs(speed), 0, 255);
  bool forward = (speed > 0) != inverted;
  digitalWrite(pinA, forward ? HIGH : LOW);
  digitalWrite(pinB, forward ? LOW : HIGH);
  analogWrite(pinEn, magnitude);
}

// The ONLY function that commands the motors. Signed values: + forward.
void setMotorSpeeds(int left, int right) {
  // Emergency interlock: nothing, including PID, can drive into the wall.
  if (left > 0 && right > 0 && frontEmergency()) left = right = 0;

  left  = constrain(left,  -MAX_SPEED, MAX_SPEED);
  right = constrain(right, -MAX_SPEED, MAX_SPEED);

  driveChannel(PIN_IN1, PIN_IN2, PIN_ENA, left,  LEFT_MOTOR_INVERTED);
  driveChannel(PIN_IN3, PIN_IN4, PIN_ENB, right, RIGHT_MOTOR_INVERTED);
  pwmLeftNow = left;
  pwmRightNow = right;
}

void stopMotors()   { setMotorSpeeds(0, 0); }
void moveForward()  { setMotorSpeeds(BASE_SPEED + LEFT_TRIM, BASE_SPEED + RIGHT_TRIM); }
void moveBackward() { setMotorSpeeds(-(BASE_SPEED + LEFT_TRIM), -(BASE_SPEED + RIGHT_TRIM)); }
void turnLeft()     { setMotorSpeeds(-TURN_SPEED, TURN_SPEED); }
void turnRight()    { setMotorSpeeds(TURN_SPEED, -TURN_SPEED); }

// Positive correction steers RIGHT (left side faster).
// The slower wheel never goes below MIN_SPEED and the faster one never above
// MAX_SPEED, and the DIFFERENCE between them (the steering) is kept as long as
// it fits in MAX_SPEED - MIN_SPEED. (Before v4 each wheel was clamped on its
// own, which cut every correction to at most 20 PWM.)
void updateMotorSpeeds(float correction, int base) {
  float scaled = correction * base / BASE_SPEED;
  int diff = (int)(2.0f * scaled);                 // left minus right
  int maxDiff = MAX_SPEED - MIN_SPEED;
  diff = constrain(diff, -maxDiff, maxDiff);
  int gap  = abs(diff);

  int slow = base - gap / 2;                       // keep the average near the base speed
  if (slow < MIN_SPEED) slow = MIN_SPEED;
  int fast = slow + gap;
  if (fast > MAX_SPEED) {
    fast = MAX_SPEED;
    slow = fast - gap;
  }
  int left  = (diff >= 0 ? fast : slow) + LEFT_TRIM;
  int right = (diff >= 0 ? slow : fast) + RIGHT_TRIM;
  setMotorSpeeds(left, right);
}

int forwardBaseSpeed() {
  float d = readFrontSensor();
  if (d >= FRONT_SLOW_CM) return BASE_SPEED;
  float k = constrain((d - FRONT_STOP_CM) / (FRONT_SLOW_CM - FRONT_STOP_CM), 0.0f, 1.0f);
  return MIN_SPEED + (int)(k * (BASE_SPEED - MIN_SPEED));
}

// ============================================================
// 4. PID
// ============================================================

void resetPID() {
  pid.error = pid.pTerm = pid.iTerm = pid.dTerm = 0;
  pid.dFiltered = pid.output = pid.previousError = 0;
  pid.hasPrevious = false;
  pid.mode = WALLS_NONE;
  pid.lastUs = micros();
  pid.seenSamples = 0;
}

// Error in cm. Positive = robot is left of where it should be.
// A side is only a reference while its reading is plausible (<= OPENING_CM).
// The wall tracker needs a sample to admit an opening; in that time the
// distance already reads 30-45 cm and would be clamped into a hard steer
// toward the opening. So the PID drops such a side immediately.
WallMode computeWallError(float &error) {
  bool useLeft  = leftWall.present  && readLeftSensor()  <= OPENING_CM;
  bool useRight = rightWall.present && readRightSensor() <= OPENING_CM;

  if (useLeft && useRight) {
    error = (readRightSensor() - readLeftSensor()) / 2.0f;
    return WALLS_BOTH;
  }
  if (useLeft) {
    error = TARGET_WALL_CM - readLeftSensor();
    return WALL_LEFT;
  }
  if (useRight) {
    error = readRightSensor() - TARGET_WALL_CM;
    return WALL_RIGHT;
  }
  error = 0;
  return WALLS_NONE;
}

float calculatePID(float error, float dt) {
  pid.error = constrain(error, -PID_ERROR_LIMIT, PID_ERROR_LIMIT);
  pid.pTerm = pid.kp * pid.error;

  float rawD = pid.hasPrevious ? (pid.error - pid.previousError) / dt : 0.0f;
  pid.dFiltered = PID_D_FILTER * pid.dFiltered + (1.0f - PID_D_FILTER) * rawD;
  pid.dTerm = pid.kd * pid.dFiltered;

  // Anti-windup: clamp I, and do not push further into saturation.
  float candidate = constrain(pid.iTerm + pid.ki * pid.error * dt,
                              -PID_INTEGRAL_LIMIT, PID_INTEGRAL_LIMIT);
  float unclamped = pid.pTerm + candidate + pid.dTerm;
  bool windingUp = (unclamped >  PID_OUTPUT_LIMIT && pid.error > 0) ||
                   (unclamped < -PID_OUTPUT_LIMIT && pid.error < 0);
  if (!windingUp) pid.iTerm = candidate;

  pid.previousError = pid.error;
  pid.hasPrevious = true;
  pid.output = constrain(pid.pTerm + pid.iTerm + pid.dTerm,
                         -PID_OUTPUT_LIMIT, PID_OUTPUT_LIMIT);
  return pid.output;
}

// Counter that changes every time a sensor used by this mode has a new sample.
uint16_t pidSampleCounter(WallMode m) {
  if (m == WALL_LEFT)  return sensors[LEFT].sampleNo;
  if (m == WALL_RIGHT) return sensors[RIGHT].sampleNo;
  return (uint16_t)(sensors[LEFT].sampleNo + sensors[RIGHT].sampleNo);
}

// Runs once per FRESH side sample; the output is held between updates.
void runPID() {
  float error;
  WallMode mode = computeWallError(error);
  uint32_t nowUs = micros();

  if (mode != pid.mode) {           // new reference: reset, no derivative kick
    resetPID();
    pid.mode = mode;
    pid.seenSamples = pidSampleCounter(mode);
    if (mode != WALLS_NONE) calculatePID(error, PID_DT_NOMINAL);
    return;
  }
  if (mode == WALLS_NONE) return;   // no reference, no correction

  uint16_t seen = pidSampleCounter(mode);
  if (seen == pid.seenSamples) return;          // no new data: keep the output
  pid.seenSamples = seen;

  float dt = (nowUs - pid.lastUs) * 1e-6f;
  pid.lastUs = nowUs;
  calculatePID(error, constrain(dt, 0.02f, 0.25f));
}

// ============================================================
// 5. NAVIGATION
// ============================================================

void setState(RobotState next) {
  robot.state = next;
  robot.stateStartMs = millis();
  robot.drivenMs = 0;
  robot.stuckDrivenMs = 0;
  robot.waitMs = 0;
  robot.stuckRefCm = readFrontSensor();
  resetPID();
  if (debugEnabled && (robot.mode == MODE_MAZE || robot.mode == MODE_CORRIDOR)) {
    Serial.print(F("[")); Serial.print(millis()); Serial.print(F("] -> "));
    Serial.println(stateName(next));
  }
}

void stopRun(const __FlashStringHelper *why, bool isError) {
  stopMotors();
  robot.reason = why;
  robot.mode = MODE_IDLE;
  setState(isError ? ERROR_STATE : STOPPED);
  Serial.print(isError ? F("ERROR: ") : F("STOPPED: "));
  Serial.println(why);
  printSensor(F("  last L="), LEFT);
  printSensor(F(" F="), FRONT);
  printSensor(F(" R="), RIGHT);
  Serial.println();
}

// Has a path appeared on the side the strategy prefers?
bool detectIntersection() {
  return RIGHT_HAND_RULE ? rightOpen() : leftOpen();
}

// Pure strategy: change this function to change how the maze is solved.
Action selectNavigationAction(bool left, bool front, bool right) {
  bool preferred = RIGHT_HAND_RULE ? right : left;
  bool other     = RIGHT_HAND_RULE ? left : right;
  if (preferred) return RIGHT_HAND_RULE ? ACT_RIGHT : ACT_LEFT;
  if (front)     return ACT_FORWARD;
  if (other)     return RIGHT_HAND_RULE ? ACT_LEFT : ACT_RIGHT;
  return ACT_UTURN;
}

// Drive forward with PID. Returns false if the robot had to stay still.
bool driveCorridor() {
  if (!allSensorsReady() || frontEmergency()) {
    stopMotors();
    return false;
  }
  runPID();
  updateMotorSpeeds(pid.output, forwardBaseSpeed());
  return true;
}

// driveCorridor() plus a watchdog: standing still too long is an error,
// not an endless wait.
bool driveStep(uint32_t loopMs) {
  if (driveCorridor()) {
    robot.waitMs = 0;
    return true;
  }
  robot.waitMs += loopMs;
  if (robot.waitMs > WAIT_LIMIT_MS) {
    stopRun(F("cannot drive: sensors not ready or obstacle too close"), true);
  }
  return false;
}

// Real forward driving time since the last turn. Enough of it = progress.
void noteProgress(uint32_t loopMs) {
  robot.progressMs += loopMs;
  if (robot.progressMs >= PROGRESS_MS) robot.turnsWithoutProgress = 0;
}

// Only counts time while the motors are really driving forward, so standing
// still (emergency stop, stale sensor) can never be mistaken for a stall.
void checkStuck(uint32_t loopMs) {
  if (pwmLeftNow <= 0 || pwmRightNow <= 0) return;
  float d = readFrontSensor();
  if (d >= MAX_VALID_CM || fabs(d - robot.stuckRefCm) > 1.5f) {
    robot.stuckRefCm = d;
    robot.stuckDrivenMs = 0;
  } else {
    robot.stuckDrivenMs += loopMs;
    if (robot.stuckDrivenMs > STUCK_MS) {
      stopRun(F("driving but front distance not changing: stalled (raise MIN_SPEED / check battery)"), true);
    }
  }
}

void executeAction(Action action) {
  robot.decision = action;
  if (debugEnabled) {
    Serial.print(F("DECISION: ")); Serial.print(actionName(action));
    Serial.print(F("  Lopen=")); Serial.print(leftOpen());
    Serial.print(F(" Ropen=")); Serial.print(rightOpen());
    Serial.print(F(" F="));     Serial.println(readFrontSensor(), 1);
  }
  if (action == ACT_FORWARD) {
    setState(ENTERING_OPENING);
    return;
  }
  if (++robot.turnsWithoutProgress > MAX_TURNS_WITHOUT_PROGRESS) {
    stopRun(F("too many turns without driving forward in between"), true);
    return;
  }
  robot.progressMs = 0;
  if (action == ACT_RIGHT)     setState(TURNING_RIGHT);
  else if (action == ACT_LEFT) setState(TURNING_LEFT);
  else                         setState(DEAD_END);
}

void finishTurn() {
  stopMotors();
  resetSensorFilters();          // old readings belong to the old heading
  setState(ENTERING_OPENING);
}

// Called after driving into a new corridor.
void finishEntry() {
  bool outside = leftOpen() && rightOpen() && readFrontSensor() >= EXIT_CLEAR_CM;
  robot.openCount = outside ? robot.openCount + 1 : 0;
  if (robot.openCount >= EXIT_CONFIRM) {
    stopRun(F("open area on all sides: maze exit assumed"), false);
  } else {
    setState(MOVING_FORWARD);
  }
}

void updateRobotState() {
  uint32_t now = millis();
  uint32_t loopMs = now - robot.lastLoopMs;
  if (loopMs > 100) loopMs = 100;               // one slow loop must not skew timers
  robot.lastLoopMs = now;

  if (robot.mode != MODE_MAZE && robot.mode != MODE_CORRIDOR) return;

  if (sensorFailed(LEFT) || sensorFailed(FRONT) || sensorFailed(RIGHT)) {
    stopRun(sensorFailed(FRONT) ? F("front sensor failed")
            : sensorFailed(LEFT) ? F("left sensor failed") : F("right sensor failed"), true);
    return;
  }
  detectWalls();
  uint32_t elapsed = now - robot.stateStartMs;

  switch (robot.state) {
    case INITIALIZING:
      stopMotors();
      if (elapsed >= START_DELAY_MS && allSensorsReady()) setState(MOVING_FORWARD);
      else if (elapsed >= 2UL * START_DELAY_MS) stopRun(F("sensors not ready"), true);
      break;

    case MOVING_FORWARD:
    case FOLLOWING_LEFT_WALL:
    case FOLLOWING_RIGHT_WALL:
      if (leftWall.present || rightWall.present) robot.openCount = 0;
      if (frontBlocked()) {
        stopMotors();
        if (robot.mode == MODE_CORRIDOR) stopRun(F("corridor test reached a wall"), false);
        else setState(DECIDING);
      } else if (robot.mode == MODE_MAZE && allSensorsReady() && detectIntersection()) {
        setState(APPROACHING_INTERSECTION);
      } else if (driveStep(loopMs)) {
        // Label only: do not call setState(), which would reset PID.
        if (leftWall.present && !rightWall.present)      robot.state = FOLLOWING_LEFT_WALL;
        else if (rightWall.present && !leftWall.present) robot.state = FOLLOWING_RIGHT_WALL;
        else                                             robot.state = MOVING_FORWARD;
        noteProgress(loopMs);
        checkStuck(loopMs);
      }
      break;

    case APPROACHING_INTERSECTION:
      if (frontBlocked() || robot.drivenMs >= APPROACH_MS) {
        stopMotors();
        setState(DECIDING);
      } else if (driveStep(loopMs)) {
        robot.drivenMs += loopMs;
        noteProgress(loopMs);
      }
      break;

    case DECIDING:
      stopMotors();
      if (elapsed >= SETTLE_MS && allSensorsReady()) {
        // With no side opening, keep going until the front is really blocked.
        bool front = frontClear() || (!frontBlocked() && !leftOpen() && !rightOpen());
        executeAction(selectNavigationAction(leftOpen(), front, rightOpen()));
      } else if (elapsed > 3000) {
        stopRun(F("no fresh readings while deciding"), true);
      }
      break;

    case TURNING_RIGHT:
      if (elapsed >= min(TURN_RIGHT_90_MS, MAX_TURN_MS)) finishTurn();
      else turnRight();
      break;

    case TURNING_LEFT:
      if (elapsed >= min(TURN_LEFT_90_MS, MAX_TURN_MS)) finishTurn();
      else turnLeft();
      break;

    case DEAD_END:
      if (elapsed >= min(TURN_180_MS, MAX_TURN_MS)) finishTurn();
      else turnRight();
      break;

    case ENTERING_OPENING:
      if (elapsed < SETTLE_MS || !allSensorsReady()) {
        stopMotors();
        if (elapsed > 3000) stopRun(F("no fresh readings after turn"), true);
      } else if (frontBlocked()) {
        stopMotors();
        setState(DECIDING);
      } else if (robot.drivenMs >= ENTRY_MS) {
        finishEntry();
      } else if (driveStep(loopMs)) {
        robot.drivenMs += loopMs;
        noteProgress(loopMs);
      }
      break;

    case STOPPED:
    case ERROR_STATE:
      stopMotors();
      break;
  }
}

// ============================================================
// 6. COMMANDS, DEBUG, SETUP, LOOP
// ============================================================

void startRun(RunMode mode) {
  stopMotors();
  resetSensorFilters();
  for (uint8_t i = 0; i < 3; i++) sensors[i].faultStreak = 0;
  robot.mode = mode;
  robot.decision = ACT_NONE;
  robot.turnsWithoutProgress = 0;
  robot.progressMs = 0;
  robot.openCount = 0;
  setState(INITIALIZING);
  Serial.println(F("Starting in 3 s. Send x to stop."));
}

// Optional start button (START_BUTTON_PIN to GND). Must be released between runs.
void checkStartButton() {
  if (START_BUTTON_PIN == 255) return;
  static bool armed = true;
  static uint32_t lowSinceMs = 0;
  if (digitalRead(START_BUTTON_PIN) == HIGH) {
    armed = true;
    lowSinceMs = 0;
    return;
  }
  if (!armed || robot.mode != MODE_IDLE) return;
  if (lowSinceMs == 0) lowSinceMs = millis() | 1UL;          // never 0 while pressed
  else if (millis() - lowSinceMs > 50) {                     // debounce
    armed = false;
    startRun(MODE_MAZE);
  }
}

// Timed bench tests. Sensor failures do not block motor-only tests.
void runTest() {
  if (robot.mode != MODE_TEST) return;
  uint16_t duration = TEST_DURATION_MS;
  if (robot.test == 'a') duration = TURN_LEFT_90_MS;
  if (robot.test == 'd') duration = TURN_RIGHT_90_MS;
  if (robot.test == 'u') duration = TURN_180_MS;

  if (millis() - robot.stateStartMs >= min(duration, MAX_TURN_MS)) {
    stopRun(F("test finished"), false);
    return;
  }
  switch (robot.test) {
    case 'l': setMotorSpeeds(BASE_SPEED, 0); break;
    case 'r': setMotorSpeeds(0, BASE_SPEED); break;
    case 'f':
      if (!sensorReady(FRONT) || frontBlocked()) stopMotors();
      else moveForward();
      break;
    case 'b': moveBackward(); break;
    case 'a': turnLeft(); break;
    case 'd': case 'u': turnRight(); break;
  }
}

void handleCommand(const char *cmd) {
  char c = cmd[0];
  switch (c) {
    case 'g': startRun(MODE_MAZE); break;
    case 'c': startRun(MODE_CORRIDOR); break;
    case 's':
      stopMotors();
      resetSensorFilters();
      robot.mode = MODE_MONITOR;
      setState(STOPPED);
      debugEnabled = true;
      break;
    case 'l': case 'r': case 'f': case 'b': case 'a': case 'd': case 'u':
      stopMotors();
      robot.mode = MODE_TEST;
      robot.test = c;
      setState(STOPPED);
      break;
    case 'v': debugEnabled = !debugEnabled; break;
    case 'p': case 'i': case 'k': {
      float value = atof(cmd + 1);
      if (cmd[1] == '\0' || value < 0 || value > 100) break;
      if (c == 'p') pid.kp = value;
      if (c == 'i') pid.ki = value;
      if (c == 'k') pid.kd = value;
      resetPID();
      Serial.print(F("Kp=")); Serial.print(pid.kp);
      Serial.print(F(" Ki=")); Serial.print(pid.ki);
      Serial.print(F(" Kd=")); Serial.println(pid.kd);
      break;
    }
    default: Serial.println(F("Unknown command"));
  }
}

void readSerialCommands() {
  static char buffer[10];
  static uint8_t length = 0;
  static uint32_t lastCharMs = 0;

  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'x') {                       // stop acts immediately
      length = 0;
      stopRun(F("user stop"), false);
      continue;
    }
    if (c == '\n' || c == '\r') {
      if (length) { buffer[length] = '\0'; handleCommand(buffer); length = 0; }
    } else if (length < sizeof(buffer) - 1) {
      buffer[length++] = c;
      lastCharMs = millis();
    }
  }
  if (length && millis() - lastCharMs > 100) {   // monitor without line ending
    buffer[length] = '\0';
    handleCommand(buffer);
    length = 0;
  }
}

const __FlashStringHelper *stateName(RobotState s) {
  switch (s) {
    case INITIALIZING:             return F("INIT");
    case MOVING_FORWARD:           return F("FORWARD");
    case FOLLOWING_LEFT_WALL:      return F("FOLLOW_L");
    case FOLLOWING_RIGHT_WALL:     return F("FOLLOW_R");
    case APPROACHING_INTERSECTION: return F("APPROACH");
    case DECIDING:                 return F("DECIDING");
    case TURNING_LEFT:             return F("TURN_L");
    case TURNING_RIGHT:            return F("TURN_R");
    case DEAD_END:                 return F("DEAD_END");
    case ENTERING_OPENING:         return F("ENTERING");
    case STOPPED:                  return F("STOPPED");
    default:                       return F("ERROR");
  }
}

const __FlashStringHelper *actionName(Action a) {
  switch (a) {
    case ACT_FORWARD: return F("forward");
    case ACT_LEFT:    return F("left");
    case ACT_RIGHT:   return F("right");
    case ACT_UTURN:   return F("u-turn");
    default:          return F("-");
  }
}

void printSensor(const __FlashStringHelper *label, uint8_t id) {
  Serial.print(label);
  if (sensorFailed(id))          Serial.print(F("FAIL"));
  else if (sensors[id].count==0) Serial.print(F("--"));
  else                           Serial.print(sensors[id].filteredCm, 1);
}

// Also prints the real update rate of each sensor (Hz F/L/R). Expected with
// the default settings: roughly 35-45 / 18-22 / 18-22. The old code gave 25/12/12.
void printDebugInformation() {
  static uint32_t lastMs = 0;
  static uint16_t lastN[3] = { 0, 0, 0 };
  uint32_t now = millis();

  if (!debugEnabled || robot.mode == MODE_IDLE) {     // keep the rate baseline fresh
    lastMs = now;
    for (uint8_t i = 0; i < 3; i++) lastN[i] = sensors[i].sampleNo;
    return;
  }
  if (now - lastMs < DEBUG_INTERVAL_MS) return;
  uint32_t dt = now - lastMs;
  lastMs = now;

  printSensor(F("L="), LEFT);
  printSensor(F(" F="), FRONT);
  printSensor(F(" R="), RIGHT);
  Serial.print(F(" | e="));  Serial.print(pid.error, 1);
  Serial.print(F(" P="));    Serial.print(pid.pTerm, 1);
  Serial.print(F(" I="));    Serial.print(pid.iTerm, 1);
  Serial.print(F(" D="));    Serial.print(pid.dTerm, 1);
  Serial.print(F(" out="));  Serial.print(pid.output, 1);
  Serial.print(F(" | pwm=")); Serial.print(pwmLeftNow);
  Serial.print(',');          Serial.print(pwmRightNow);
  Serial.print(F(" | Hz="));
  const uint8_t order[3] = { FRONT, LEFT, RIGHT };
  for (uint8_t k = 0; k < 3; k++) {
    uint8_t id = order[k];
    uint16_t n = sensors[id].sampleNo - lastN[id];
    lastN[id] = sensors[id].sampleNo;
    Serial.print(n * 1000UL / dt);
    if (k < 2) Serial.print('/');
  }
  Serial.print(F(" | "));     Serial.print(stateName(robot.state));
  Serial.print(F(" > "));     Serial.println(actionName(robot.decision));
}

void setup() {
  const uint8_t outputs[] = { PIN_ENA, PIN_ENB, PIN_IN1, PIN_IN2, PIN_IN3, PIN_IN4,
                              PIN_TRIG_LEFT, PIN_TRIG_FRONT, PIN_TRIG_RIGHT };
  for (uint8_t i = 0; i < sizeof(outputs); i++) {
    digitalWrite(outputs[i], LOW);
    pinMode(outputs[i], OUTPUT);
  }
  pinMode(PIN_ECHO_LEFT, INPUT);
  pinMode(PIN_ECHO_FRONT, INPUT);
  pinMode(PIN_ECHO_RIGHT, INPUT);
  if (START_BUTTON_PIN != 255) pinMode(START_BUTTON_PIN, INPUT_PULLUP);
  stopMotors();

  // Pin-change interrupt for the three echo pins
  PCMSK2 |= digitalPinToBitMask(PIN_ECHO_LEFT) |
            digitalPinToBitMask(PIN_ECHO_FRONT) |
            digitalPinToBitMask(PIN_ECHO_RIGHT);
  PCICR |= _BV(PCIE2);

  Serial.begin(115200);
  Serial.println(F("BOOT: maze robot ready. g=run x=stop s=sensors"));

  robot.mode = MODE_IDLE;
  setState(STOPPED);
  if (AUTO_START) startRun(MODE_MAZE);
}

void loop() {
  readSerialCommands();
  checkStartButton();
  serviceSensors();
  updateRobotState();
  runTest();
  printDebugInformation();
}