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
2. Runs a PD controller on `error = left_cm - right_cm` to centre the robot.
3. Uses the Left-Hand Rule at corners and junctions: left, then forward,
   then right, then reverse and turn around at a dead end.
4. Logs `front left right correction` over serial at 9600 baud.

## Values to set on the real robot

- `LEFT_INVERT` / `RIGHT_INVERT` — set `true` if that side spins backwards.
- `PID_SIGN` — set to `-1` if the robot steers toward the nearer wall.
- `TURN_MS` — time for a 90 degree pivot. Start at 700 ms and adjust.
- `REVERSE_MS` — time to back away from a dead end.
- `WALL_CM` — reading above this counts as an opening. Adjust to the maze.
- `Kp`, `Ki`, `Kd` — start with `Ki = 0`; raise `Kp` until it weaves, back
  off, then add a small `Kd`.

## Build

```bash
arduino-cli compile -b arduino:avr:uno ./assignment-2
PORT=$(arduino-cli board list | awk '/ttyACM|ttyUSB/{print $1; exit}')
arduino-cli upload -p "$PORT" -b arduino:avr:uno ./assignment-2
arduino-cli monitor -p "$PORT" --config 9600
```
