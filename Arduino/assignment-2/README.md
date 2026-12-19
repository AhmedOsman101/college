# Maze robot sketch

Target: Arduino UNO R3, L298N, 3 × HC-SR04, 4 DC motors.
Full component data: [Maze_Robot_Component-v2.md](../docs/Maze_Robot_Component-v2.md).

## Wiring

| Signal | Pin | Signal | Pin |
|---|---|---|---|
| Left TRIG / ECHO | A0 / A1 | ENA | D3 (PWM) |
| Front TRIG / ECHO | A2 / A3 | IN1 / IN2 | D5 / D6 |
| Right TRIG / ECHO | A4 / A5 | IN3 / IN4 | D9 / D10 |
| | | ENB | D11 (PWM) |

Connect each sensor VCC to regulated 5 V and every GND to a common ground.
Remove the L298N ENA/ENB jumpers. Motor power comes from the pack, not the
Arduino 5 V pin.

## What the sketch does

1. Pings front, left, right in sequence (30 ms apart) so the sensors do not
   interfere.
2. Runs a PD controller to centre the robot: `error = left_cm - right_cm`
   when both side walls are present. When only one side has a wall (crossing
   a junction), it holds `TARGET_CM` from that wall and ignores the open
   side instead of veering away from the opening.
3. Uses the Left-Hand Rule at corners and junctions: left, then forward,
   then right, then reverse and turn around at a dead end. A front wall
   must read twice in a row (robot stopped) before the turn decision, and
   past a left opening the robot creeps at `TURN_SPEED` so the junction
   pivot lands mid-junction.
4. Logs `front left right correction` over serial at 9600 baud.

Tuned for the 5×5 maze in [Maze_Layout.md](../docs/Maze_Layout.md): start
in cell (0,0) facing east. There is no goal sensor — the robot drives
through the goal cell and turns on, so stop it when it arrives.

## Values to set on the real robot

- `LEFT_INVERT` / `RIGHT_INVERT` — set `true` if that side spins backwards.
- `PID_SIGN` — set to `-1` if the robot steers toward the nearer wall.
- `TURN_MS` — time for a 90 degree pivot. Start at 700 ms, then calibrate:
  mark a start heading on the floor, run one pivot, measure the angle, and
  scale `TURN_MS` by 90 / measured. Repeat until a pivot is square.
- `REVERSE_MS` — time to back away from a dead end.
- `WALL_CM` — reading above this counts as an opening. Adjust to the maze.
- `FRONT_STOP_CM` — trigger distance is measured from the front **sensor**,
  not the car centre. If your front sensor sits well ahead of the centre,
  lower this so the pivot still happens at the junction centre.
- `FRONT_CONFIRM` — front-wall reads (while stopped) required before a
  corner/dead-end decision. Raise if single flickering pings cause turns.
- `JUNCTION_COUNT` — open-left reads at creep speed before a junction left
  turn. Set it from measurement: `count ≈ 25 cm / (travel per loop)`, where
  travel-per-loop is measured by creeping past a left opening along a taped
  distance and counting serial lines over a timed run. Raise it if the robot
  turns left before reaching the junction, lower it if it misses left turns.
  If travel-per-loop is under ~1.2 cm, a pivot exit can false-trigger.
- `TARGET_CM` / `SINGLE_WALL_MAX_ERR` — standoff distance and error cap for
  following a single wall while the other side is open.
- `Kp`, `Ki`, `Kd` — start with `Ki = 0`; raise `Kp` until it weaves, back
  off, then add a small `Kd`. `MAX_DTERM` caps the derivative's share so a
  single noisy ping cannot slam the steering.

## Build

```bash
arduino-cli compile -b arduino:avr:uno ./assignment-2
PORT=$(arduino-cli board list | awk '/ttyACM|ttyUSB/{print $1; exit}')
arduino-cli upload -p "$PORT" -b arduino:avr:uno ./assignment-2
arduino-cli monitor -p "$PORT" --config 9600
```
