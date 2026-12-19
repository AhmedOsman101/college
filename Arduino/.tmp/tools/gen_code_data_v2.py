#!/usr/bin/env python3
"""Regenerate codeData.ts from the final assignment-2.ino (239 lines)."""
import json
import re

ROOT = "/home/othman/work/college/Arduino"
src = open(f"{ROOT}/assignment-2/assignment-2.ino", encoding="utf-8").read()
lines = src.split("\n")

# line -> (tag, plain-English explanation). Every non-blank line gets its own note.
N = {
  1: ("header", "File header: this sketch drives a 4-wheel maze robot with PD wall following and Left-Hand Rule turns."),
  2: ("header", "Target hardware: Arduino UNO R3, L298N driver and three HC-SR04 ultrasonic sensors."),
  3: ("header", "Points to the component spec where all pin numbers and electrical limits are recorded."),
  4: ("header", "Names the maze build spec this code is tuned for: 5x5 grid with 40 cm corridors."),
  5: ("header", "Reminds you where to place the robot at the start, facing east, so its left wall is the north boundary."),
  6: ("header", "There is no goal sensor: the robot simply drives through the goal cell. A human stops it there."),
  8: ("wiring", "Loads NewPing, the library that times ultrasonic echoes. Without it the sonar objects and ping_cm() do not exist."),
  10: ("comment", "Section marker: motor and sensor wiring."),
  11: ("comment", "Analog pins can be used as plain digital pins here, leaving D13 (the onboard LED) free."),
  12: ("comment", "Sensor pairs: left A0/A1, front A2/A3, right A4/A5."),
  13: ("wiring", "Left sonar: A0 triggers the shout, A1 listens for the echo."),
  14: ("wiring", "Front sonar: A2 triggers, A3 echoes."),
  15: ("wiring", "Right sonar: A4 triggers, A5 echoes."),
  17: ("comment", "ENA/ENB control speed and must be PWM pins; the L298N jumper caps must be removed."),
  18: ("wiring", "Motor pins: ENA=3, IN1=5, IN2=6 drive the left side; IN3=9, IN4=10, ENB=11 drive the right side."),
  20: ("comment", "Section marker: every number you may want to change on the real robot."),
  21: ("settings", "MAX_CM=100 caps readings; the HC-SR04 is reliable around 2-200 cm and ping_cm() returns 0 for no echo."),
  22: ("settings", "WALL_CM=35: a side reading above 35 cm counts as an opening; at or below it counts as a wall."),
  23: ("settings", "FRONT_STOP_CM=12: the front sensor must see 12 cm or less before the robot stops to decide. Measured from the sensor."),
  24: ("settings", "FRONT_CONFIRM=2: a front wall must be read twice while stopped before a turn is allowed. Filters one flickering ping."),
  25: ("settings", "JUNCTION_COUNT=12: open-left reads at creep speed before a junction left turn. The count converts to travel distance."),
  26: ("settings", "SETTLE_MS=300: no new decisions for 300 ms after a maneuver, so stale turn-time echoes are ignored."),
  28: ("settings", "BASE_SPEED=150 of 255: normal cruising PWM for both wheels."),
  29: ("settings", "TURN_SPEED=130: pivot speed, and also the creep speed used while passing a left opening."),
  30: ("settings", "MAX_CORRECTION=90: steering limit that keeps both wheel speeds inside the 0-255 PWM range."),
  31: ("settings", "MAX_ERROR_CM=40: caps left-minus-right before the P term so one huge gap cannot cause a violent turn."),
  32: ("settings", "TURN_MS=700: time for one 90-degree pivot. A starting guess; measure and calibrate on the real car."),
  33: ("settings", "REVERSE_MS=500: how long to back out of a dead end before turning around."),
  35: ("pid", "PID gains: Kp=4 reacts to current error, Ki=0 switches the integral off, Kd=0.3 reacts to how fast the error changes."),
  36: ("pid", "INTEGRAL_LIMIT=50 clamps accumulated error against windup. It has no effect while Ki is 0, but the code is ready."),
  37: ("pid", "MAX_DTERM=25 caps the derivative's share of the correction so one noisy ping cannot slam the steering."),
  39: ("comment", "These three comments explain why single-wall following needs its own distance target and error cap."),
  40: ("comment", "Continuation: using the open side's huge reading in l - r would command a violent lane change."),
  41: ("comment", "Continuation: the cap keeps a far-off wall from demanding a violent turn while crossing a junction."),
  42: ("settings", "TARGET_CM=12: the distance from a single wall the robot tries to hold while the other side is open."),
  43: ("settings", "SINGLE_WALL_MAX_ERR=10 cm: bounds the single-wall error, so steering stays gentle near junctions."),
  45: ("comment", "Tuning hint: flip PID_SIGN on the next line if the robot steers toward the closer wall."),
  46: ("pid", "PID_SIGN=1 decides which way a positive correction turns the robot. Set -1 if your wiring reverses it."),
  48: ("comment", "Tuning hint: set the invert flags below if a wheel spins backwards with the pin order on line 18."),
  49: ("wiring", "LEFT_INVERT=false. Set true if the left wheel runs backward for a positive speed."),
  50: ("wiring", "RIGHT_INVERT=false. Same idea for the right wheel."),
  52: ("comment", "Section marker: sonar objects and the variables remembered between loops."),
  53: ("state", "Create the left sonar object with its trigger pin, echo pin and maximum distance."),
  54: ("state", "Create the front sonar object the same way."),
  55: ("state", "Create the right sonar object the same way."),
  57: ("state", "The four states: follow a wall, pivot left, pivot right, or back up. Timed states ignore sensors."),
  58: ("state", "At power-on the robot starts in FOLLOW: no timed maneuver is running."),
  60: ("state", "modeUntil stores the millisecond time when the current timed maneuver ends."),
  61: ("state", "settleUntil stores the time until which new decisions are ignored after a maneuver."),
  62: ("state", "lastTime is the timestamp of the last PD update, needed to compute dt."),
  63: ("state", "integral accumulates past error; lastError holds the previous loop's error for the derivative."),
  64: ("state", "openLeftCount counts consecutive open-left reads: the junction detector."),
  65: ("state", "frontWallCount counts consecutive front-wall reads: the stop-and-confirm counter."),
  66: ("state", "turnAfterReverse marks a dead end: back up first, then turn around instead of driving into the wall again."),
  68: ("comment", "Section marker: small helper functions used by setup() and loop()."),
  69: ("helpers", "readCm() takes a sonar object by reference (the & uses the real object) and returns centimetres."),
  70: ("comment", "Why one ping: a single reading keeps the whole loop near 8 Hz with three sensors."),
  71: ("comment", "ping_median() would be steadier but costs about 150 ms per sensor, slowing the control loop too much."),
  72: ("sense", "Ask the sensor for one distance in cm. NewPing returns 0 when no echo arrives in time."),
  73: ("sense", "No echo means open space, so report MAX_CM (100) instead of 0; otherwise pass the real reading back."),
  74: ("helpers", "Closing brace: readCm() now returns the distance to whoever called it."),
  76: ("comment", "Convention used everywhere: a negative speed means reverse; the invert flags are applied on top."),
  77: ("helpers", "setMotors() sets direction pins and PWM speeds for both sides, accepting negative numbers for reverse."),
  78: ("helpers", "Clamp the left speed to the valid PWM range, -255 to +255."),
  79: ("helpers", "Clamp the right speed to the same range."),
  81: ("helpers", "Direction bit for the left wheel: forward for positive speed unless LEFT_INVERT flips it. ^ is XOR."),
  82: ("helpers", "Direction bit for the right wheel with RIGHT_INVERT applied."),
  84: ("helpers", "IN1 receives the left direction bit."),
  85: ("helpers", "IN2 receives the opposite bit, so swapping IN1/IN2 reverses that motor."),
  86: ("helpers", "IN3 receives the right direction bit."),
  87: ("helpers", "IN4 receives the opposite bit for the right motor."),
  89: ("helpers", "PWM on ENA sets left drive strength. abs() removes the minus sign because direction is already on IN1/IN2."),
  90: ("helpers", "PWM on ENB sets right drive strength the same way."),
  91: ("helpers", "Closing brace: both direction pins and both PWM pins are now set."),
  93: ("helpers", "stopMotors() cuts both sides by writing zero PWM; direction pins are left as they were."),
  94: ("helpers", "Left PWM becomes zero."),
  95: ("helpers", "Right PWM becomes zero."),
  96: ("helpers", "Closing brace: stopMotors() is complete."),
  98: ("helpers", "resetPID() wipes the controller's memory so a maneuver does not leak old error into the next corridor."),
  99: ("helpers", "Clear the accumulated integral."),
  100: ("helpers", "Clear the previous error, so the next derivative is not built from a stale value."),
  101: ("helpers", "Restart the clock; the next dt is measured from this moment."),
  102: ("helpers", "Closing brace: the controller's memory is clean."),
  104: ("helpers", "startMode() begins a timed maneuver: set state, deadline and reset the counters."),
  105: ("helpers", "Switch to the requested mode: pivot left, pivot right or back up."),
  106: ("helpers", "Deadline = current time plus the requested duration in milliseconds."),
  107: ("helpers", "Forget the old open-left count, so a junction count cannot survive into a new maneuver."),
  108: ("helpers", "Forget the old front-wall count for the same reason."),
  109: ("helpers", "Reset PID now; otherwise the first dt after the maneuver would include the whole turn time."),
  110: ("helpers", "Closing brace: the maneuver is ready to run on the next loop."),
  112: ("comment", "Section marker: the two functions Arduino calls automatically."),
  113: ("setup", "setup() runs once when the board powers on or resets."),
  114: ("setup", "Configure IN1 and IN2 as outputs (left motor direction)."),
  115: ("setup", "Configure IN3 and IN4 as outputs (right motor direction)."),
  116: ("setup", "Configure ENA and ENB as outputs so analogWrite() can set speed."),
  117: ("setup", "Open serial communication at 9600 baud for the logging at the end of loop()."),
  118: ("setup", "Start with a clean PID state."),
  119: ("setup", "Closing brace: Arduino now starts calling loop() repeatedly."),
  121: ("maneuver", "loop() runs forever: one pass is a sense-decide-steer cycle, or one slice of a timed maneuver."),
  122: ("maneuver", "Snapshot the current time in milliseconds."),
  124: ("comment", "Comment explaining the timed-maneuver branch."),
  125: ("comment", "Why the signed subtraction is used: it stays correct when millis() wraps around at 49.7 days."),
  126: ("maneuver", "If a timed maneuver is active, skip all sensing and decisions until its timer expires."),
  127: ("maneuver", "Pivot left: left wheel reverse, right wheel forward; the robot rotates on the spot."),
  128: ("maneuver", "Pivot right: left wheel forward, right wheel reverse."),
  129: ("maneuver", "Any remaining mode is BACK_UP: both wheels reverse."),
  131: ("maneuver", "Wrap-safe deadline test: cast the difference to signed long. Negative means time remains, so return."),
  133: ("maneuver", "Deadline reached: stop the wheels before changing mode."),
  135: ("comment", "A dead end needs a turn around, not just reversing back into the wall."),
  136: ("maneuver", "Was this reverse part of a dead end with the turn-around still pending?"),
  137: ("maneuver", "Clear the flag so the turn-around happens only once."),
  138: ("maneuver", "Start a left pivot lasting twice TURN_MS (about 180 degrees)."),
  139: ("maneuver", "Return; the new pivot drives the wheels on the next loops."),
  140: ("maneuver", "Closing brace: the dead-end turn-around check is complete."),
  142: ("maneuver", "Maneuver finished with no turn-around pending: go back to normal wall following."),
  143: ("maneuver", "Block new decisions until now + SETTLE_MS so turn-time echoes are ignored."),
  144: ("maneuver", "Reset the junction counter after the maneuver."),
  145: ("maneuver", "Reset the front-wall confirmation counter too."),
  146: ("maneuver", "Reset PID so resumed steering starts fresh."),
  147: ("maneuver", "Return; no sensing on this loop."),
  148: ("maneuver", "Closing brace: when mode is FOLLOW, execution continues past this branch to the sensors."),
  150: ("comment", "Ping sensors one at a time: firing them together makes their echoes interfere."),
  151: ("sense", "Ping FRONT into f, then wait 30 ms for the air to clear."),
  152: ("sense", "Ping LEFT into l, then wait another 30 ms."),
  153: ("sense", "Ping RIGHT into r; no trailing delay is needed."),
  155: ("sense", "Take a fresh timestamp after the pings; roughly 60 ms have passed."),
  156: ("sense", "dt = seconds since the last PD update, used by the integral and derivative."),
  157: ("sense", "Clamp dt to 0.02-0.25 s: no divide-by-zero and no spike after a long pause."),
  158: ("sense", "Save this time as the new lastTime."),
  160: ("sense", "leftOpen is true when the left reading is above 35 cm: an opening, not a wall."),
  161: ("sense", "rightOpen uses the same 35 cm test for the right side."),
  162: ("sense", "frontWall is true when the front reading is below 12 cm."),
  164: ("comment", "Section marker: the Left-Hand Rule decision layer runs before steering."),
  165: ("decide", "Wrap-safe settle test: while the settle window is active, only the front-stop safety below applies."),
  166: ("comment", "Just after a pivot, never drive blind into a wall."),
  167: ("comment", "Wait for the settle window, then let the normal decisions handle the wall."),
  168: ("decide", "If a wall is directly ahead during settle, stop and leave decisions for later."),
  169: ("decide", "Cut both PWM outputs to zero."),
  170: ("decide", "Return: no steering command on this loop, the robot stands still."),
  171: ("helpers", "Closing brace: the settle safety branch is complete. Past here decisions are allowed."),
  172: ("decide", "Normal branch: front wall detected outside settle. This is a corner or a dead end."),
  173: ("comment", "One noisy ping must not trigger a turn; confirm with a second read while stopped."),
  174: ("comment", "Continuation of the stop-and-confirm explanation."),
  175: ("decide", "Count this front-wall read."),
  176: ("decide", "First read of a possible wall: below FRONT_CONFIRM, so stop and try again."),
  177: ("decide", "Stop the wheels while confirming."),
  178: ("decide", "Return; the next loop pings again from the same spot."),
  179: ("helpers", "Closing brace: only the first unconfirmed front-wall read takes this path."),
  180: ("decide", "Confirmed: clear the counter ready for the next wall."),
  181: ("decide", "Stop before choosing the turn."),
  182: ("decide", "Wall ahead and left open: pivot left. This is the Left-Hand Rule's first choice."),
  183: ("decide", "Wall ahead, left blocked, right open: pivot right."),
  184: ("decide", "Both sides blocked: dead end, handled by the else block."),
  185: ("decide", "Remember that after reversing the robot must turn around."),
  186: ("decide", "Start reversing for REVERSE_MS; the flag starts a 180-degree pivot later (line 136)."),
  187: ("decide", "Closing brace: the dead-end else block is complete."),
  188: ("decide", "Return; do not run PD on a loop that started a maneuver."),
  189: ("decide", "Front is clear and settle has passed: reset confirmation, then check for a junction."),
  190: ("decide", "Clear the front-wall confirmation counter."),
  191: ("comment", "The left wall ended: turn left to keep following it."),
  192: ("comment", "Counting only in the decision window keeps stale maneuver reads out of this counter."),
  193: ("comment", "While the left side is open, PD creeps at TURN_SPEED."),
  194: ("comment", "Those closely spaced reads cover the travel to the middle of the junction."),
  195: ("decide", "Increment openLeftCount when left is open, otherwise reset it to zero."),
  196: ("decide", "Twelve open-left reads at creep speed mean a real junction, not noise."),
  197: ("decide", "Start a left pivot to find the wall on the new heading."),
  198: ("decide", "Return; the pivot takes over on the next loop."),
  199: ("decide", "Closing brace: the junction decision block is complete."),
  200: ("comment", "Section marker: PD wall following."),
  202: ("comment", "Both walls present: centre between them using error = left - right."),
  203: ("comment", "Both walls present: centre between them using error = left - right."),
  204: ("comment", "Only one wall: hold TARGET_CM from it instead of using the open side."),
  205: ("comment", "Using l - r with an opening would veer away from the junction."),
  206: ("comment", "That veer can throw the robot into the far wall while crossing a junction."),
  207: ("pid", "leftWall is true when the left sensor sees a wall at or below 35 cm."),
  208: ("pid", "rightWall is true under the same test for the right sensor."),
  209: ("pid", "Declare the error variable used by the controller."),
  210: ("pid", "Both walls present: use the difference, zero means centred."),
  211: ("pid", "error = left minus right."),
  212: ("pid", "Only the left wall is present: hold TARGET_CM from it."),
  213: ("pid", "Left-only error, clamped to +/-10 cm so steering stays gentle."),
  214: ("pid", "Only the right wall is present: mirror the left-only case."),
  215: ("pid", "Right-only error, clamped the same way."),
  216: ("pid", "No wall on either side: nothing to steer toward."),
  217: ("pid", "error = 0, so the robot drives straight until a wall reappears."),
  218: ("pid", "Closing brace: the left/both/right-wall if-else chain is complete."),
  219: ("pid", "Final clamp of error to +/-40 cm before it reaches the P term."),
  221: ("pid", "Integral accumulates error x dt, clamped to +/-50 to stop windup. Ki=0 so it does not affect output yet."),
  222: ("pid", "Derivative = change in error since the last loop, divided by dt. It damps fast motion toward a wall."),
  223: ("pid", "Save this error as lastError for the next loop's derivative."),
  224: ("pid", "Clamp the derivative term to +/-25 so a single noisy reading cannot slam the steering."),
  226: ("pid", "Add P, I and D, apply PID_SIGN, and produce one steering number."),
  227: ("pid", "Clamp the correction to +/-90 so neither wheel leaves the 0-255 PWM range."),
  229: ("comment", "Creep while a left opening is being passed."),
  230: ("comment", "Closely spaced reads make the junction pivot land mid-junction."),
  231: ("pid", "Base speed drops to TURN_SPEED while left is open; otherwise full BASE_SPEED."),
  232: ("pid", "Differential drive: subtract correction from the left wheel, add it to the right."),
  234: ("log", "Comment describing the serial output format."),
  235: ("log", "Print the front distance."),
  236: ("log", "Print the left distance."),
  237: ("log", "Print the right distance."),
  238: ("log", "Print the correction and end the line: front left right correction."),
  239: ("log", "Closing brace: loop() ends and Arduino calls it again immediately."),
}

missing = [i for i, ln in enumerate(lines, 1) if ln.strip() and i not in N]
if missing:
    print(f"WARNING: {len(missing)} lines lack specific notes; using generic comment notes: {missing[:10]}...")
    for i in missing:
        ln = lines[i - 1]
        stripped = ln.strip()
        if stripped.startswith("//"):
            N[i] = ("comment", stripped[2:].strip() or "Comment line — Arduino ignores comments when running the sketch.")
        elif stripped.endswith("{"):
            N[i] = ("comment", "Opening brace — starts a block of code.")
        elif stripped == "}":
            N[i] = ("comment", "Closing brace — ends a block of code.")
        elif stripped.startswith("int ") or stripped.startswith("float ") or stripped.startswith("bool ") or stripped.startswith("unsigned long ") or stripped.startswith("const "):
            N[i] = ("state", "Variable declaration — sets up a value the sketch uses.")
        elif stripped.startswith("void "):
            N[i] = ("comment", "Function definition — a reusable block of code.")
        elif stripped.startswith("if ") or stripped.startswith("else"):
            N[i] = ("comment", "Conditional branch — runs code only when a condition is true.")
        elif stripped.startswith("return"):
            N[i] = ("comment", "Return statement — exits the current function early.")
        elif stripped.startswith("Serial"):
            N[i] = ("log", "Serial output — sends debugging info to the Serial Monitor.")
        else:
            N[i] = ("comment", "Code line — see surrounding notes for context.")

extra = [i for i in N if i > len(lines)]
assert not extra, f"notes beyond EOF: {extra}"

notes = "\n".join(
    '  { a: %d, b: %d, txt: %s, tag: %s },' % (i, i, json.dumps(t), json.dumps(tag))
    for i, (tag, t) in sorted(N.items())
)

scenarios = r'''
export type ScenarioState = {
  mode: string;
  modeUntil: number;
  settleUntil: number;
  lastTime: number;
  integral: number;
  lastError: number;
  openLeftCount: number;
  frontWallCount: number;
  turnAfterReverse: boolean;
  now: number;
  f: number;
  l: number;
  r: number;
};

export type Scenario = { key: string; label: string; note: string; s: ScenarioState };

// Every scenario is a real situation from the maze or a branch of loop().
export const SCENARIOS: Scenario[] = [
  { key: 'cruise', label: '1 · Centred corridor', note: 'Front clear, both side walls about 20 cm away. Error is zero, so both wheels get the same speed.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: false, now: 1000, f: 80, l: 20, r: 20 } },
  { key: 'right', label: '2 · Too close to right wall', note: 'Right wall 12 cm, left 45 cm. Error is +33: the right wheel speeds up and the robot curves away from the wall.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: false, now: 1000, f: 80, l: 45, r: 12 } },
  { key: 'confirm', label: '3 · Front wall, first read', note: 'Front sees 8 cm for the first time. The robot stops and waits for a second confirming ping before turning.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: false, now: 1000, f: 8, l: 60, r: 20 } },
  { key: 'frontleft', label: '4 · Front wall confirmed, left open', note: 'Second front-wall read, left side open: Left-Hand Rule pivots left before PD runs.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 1, turnAfterReverse: false, now: 1100, f: 8, l: 60, r: 20 } },
  { key: 'frontright', label: '5 · Front wall, right open', note: 'Front wall, left blocked, right open. Rule says pivot right.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 1, turnAfterReverse: false, now: 1100, f: 8, l: 20, r: 60 } },
  { key: 'deadend', label: '6 · Dead end', note: 'Front, left and right all blocked. Robot backs up and remembers to turn around afterwards.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 1, turnAfterReverse: false, now: 1100, f: 8, l: 15, r: 15 } },
  { key: 'turnaround', label: '7 · Reverse finished', note: 'The 500 ms back-up ended with turnAfterReverse set, so the robot starts a 180-degree left pivot.',
    s: { mode: 'BACK_UP', modeUntil: 1100, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: true, now: 1100, f: 8, l: 15, r: 15 } },
  { key: 'junction', label: '8 · Left wall ends', note: 'Eleven open-left reads so far; this one reaches 12 at creep speed, so the robot pivots left at the junction.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 20, openLeftCount: 11, frontWallCount: 0, turnAfterReverse: false, now: 1100, f: 80, l: 80, r: 20 } },
  { key: 'onewall', label: '9 · Crossing with one wall', note: 'Right side is open; single-wall PD holds 12 cm from the left wall instead of veering toward the opening.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: false, now: 1000, f: 70, l: 30, r: 90 } },
  { key: 'settle', label: '10 · Settling with a wall ahead', note: 'Just after a pivot: settleUntil is in the future and a wall is close ahead. The robot stops instead of driving blind.',
    s: { mode: 'FOLLOW', modeUntil: 0, settleUntil: 1400, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: false, now: 1000, f: 8, l: 20, r: 20 } },
  { key: 'pivotactive', label: '11 · Pivot in progress', note: 'A left pivot is running and its timer has not expired. No pings, no PD, just wheel commands.',
    s: { mode: 'PIVOT_LEFT', modeUntil: 1600, settleUntil: 0, lastTime: 940, integral: 0, lastError: 0, openLeftCount: 0, frontWallCount: 0, turnAfterReverse: false, now: 1200, f: 8, l: 20, r: 20 } },
];
'''

out = f'''// Generated by tools/gen_code_data_v2.py from assignment-2/assignment-2.ino.
// Every substantive line has its own note; see tools/gen_code_data_v2.py.
export const SOURCE = {json.dumps(src)};

export const LINES = SOURCE.split("\\n");

export const NOTES: {{ a: number; b: number; txt: string; tag: string }}[] = [
{notes}
];
{scenarios}'''
open("/home/othman/work/college/Arduino/.tmp/src/lib/codeData.ts", "w", encoding="utf-8").write(out)
print(f"wrote codeData.ts: {len(lines)} lines, {len(N)} notes, {len(out)} bytes")
