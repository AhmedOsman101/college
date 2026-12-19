# Maze Layout — 4 × 4 LHR Robot Course

**Purpose:** physical build spec for a 4 × 4 grid maze that the `assignment-2.ino`
robot can actually solve with PD wall-following plus Left-Hand Rule (LHR).
The sketch is the authority for every threshold quoted here.

---

## 1. Why these dimensions

The robot has three HC-SR04 sensors (front, left, right), no rear sensor, and
makes all turns as timed blind pivots. Four sketch constants drive the geometry:

| Constant | Value | Consequence for the maze |
|---|---:|---|
| `WALL_CM` | 35 cm | A side reading **above** 35 cm counts as an opening. Below that = wall. |
| `FRONT_STOP_CM` | 12 cm | The robot stops 12 cm short of a wall ahead, then decides. |
| `JUNCTION_COUNT` | 4 | Four consecutive open-left reads (~0.5 s at ~8 Hz) before a left turn. |
| `TURN_MS` | 700 ms | One timed 90° pivot. Two of them = 180° at a dead end. |

The single most important number is the corridor width. It must satisfy two
opposite requirements at once:

1. **Inside a corridor**, both side echoes must read comfortably **below** 35 cm,
   or the robot thinks the walls vanished.
2. **At a junction**, the sideways echo looking across the perpendicular
   corridor must read comfortably **above** 35 cm, or the robot misses the
   opening and never turns.

A 35 cm corridor fails requirement 2: the across-corridor echo lands right on
the 35 cm threshold and flickers between "wall" and "open". We therefore use
**40 cm clear**, which gives roughly 40 cm across a junction and 8–15 cm to a
side wall when centred. Both are far from the threshold.

The HC-SR04 has a 2 cm blind zone. A centred 8–15 cm reading leaves plenty of
margin, so the robot never mistakes a close wall for "no echo = open space".

---

## 2. Physical dimensions

| Quantity | Value | Note |
|---|---:|---|
| Grid | 4 columns × 4 rows | 16 cells |
| Clear corridor / cell width | **40 cm** | Inside face to inside face |
| Wall thickness | **2 cm** | Foam board / plywood / rigid card |
| Cell pitch (centre to centre) | **42 cm** | 40 + 2 |
| Overall outer footprint | **170 cm × 170 cm** | 1.7 m square, measured outer face to outer face |
| Recommended wall height | **25 cm** | 15 cm absolute minimum; taller is safer |
| Turns | square 90° | Timed pivots assume square corners, not rounded |
| Start cell | **(col 0, row 0)** — top-left | Green marker |
| Goal cell | **(col 3, row 3)** — bottom-right | Red marker |

### Cell centre coordinates

Measured from the **outer face** of the top/left boundary wall. Column and row
indices run 0–3 left-to-right and top-to-bottom.

| Index | 0 | 1 | 2 | 3 |
|---|---:|---:|---:|---:|
| Centre (cm) | 22 | 64 | 106 | 148 |

Cell `(c, r)` spans `x = 2 + 42c … 42(c+1)` and `y = 2 + 42r … 42(r+1)`.

Vertical grid lines sit at `x = 0–2` (outer left), `42–44`, `84–86`,
`126–128`, `168–170` (outer right).
Horizontal grid lines sit at the same values in `y`.

---

## 3. The maze

`S` = start, `G` = goal, `*` = the unique solution path.

```
+----+----+----+----+
| S    *  |         |
+----+    +----+    +
| *    *  | *    *  |
+    +----+    +    +
| *  |      *  | *  |
+    +----+    +    +
| *    *    *  | G  |
+----+----+----+----+
```

**Solution path (cell coords, 13 cells):**

```
(0,0) → (1,0) → (1,1) → (0,1) → (0,2) → (0,3) → (1,3)
      → (2,3) → (2,2) → (2,1) → (3,1) → (3,2) → (3,3)
```

**Dead-end cells:** `(0,0)`, `(2,0)`, `(1,2)`, `(3,3)` — four of them.
Two are genuine wrong turns off the solution path: `(2,0)` and `(1,2)`.
The start and goal are also one-exit corners. The robot starts facing east
with a wall on its left, which is what the PD controller expects on the first loop.

**Topology check:** 16 cells, 15 internal passages, fully connected, zero
cycles. That is a spanning tree — a *perfect* maze.

---

## 4. Wall cut list

Four outer strips run the full 170 cm. Nine internal segments are 40 cm
long each (measured from the outer face of the top/left boundary).

**Outer strips (4):**

| ID | Runs | Length |
|---|---|---:|
| O1 | left, `x = 0…2`, `y = 0…170` | 170 cm |
| O2 | right, `x = 168…170`, `y = 0…170` | 170 cm |
| O3 | top, `y = 0…2`, `x = 0…170` | 170 cm |
| O4 | bottom, `y = 168…170`, `x = 0…170` | 170 cm |

**Internal segments (9):**

| ID | Orientation | Position | Span | Between cells |
|---|---|---|---|---|
| W01 | V | `x = 42…44` | `y = 86…126` | (0,2)/(1,2) |
| W02 | V | `x = 84…86` | `y = 2…42` | (1,0)/(2,0) |
| W03 | V | `x = 84…86` | `y = 44…84` | (1,1)/(2,1) |
| W04 | V | `x = 126…128` | `y = 86…126` | (2,2)/(3,2) |
| W05 | V | `x = 126…128` | `y = 128…168` | (2,3)/(3,3) |
| W06 | H | `y = 42…44` | `x = 2…42` | (0,0)/(0,1) |
| W07 | H | `y = 42…44` | `x = 86…126` | (2,0)/(2,1) |
| W08 | H | `y = 84…86` | `x = 44…84` | (1,1)/(1,2) |
| W09 | H | `y = 126…128` | `x = 44…84` | (1,2)/(1,3) |

**Total wall stock:** 4 × 170 cm + 9 × 40 cm = **1040 cm** of 2 cm-thick
stock, plus offcuts. Add 10 % for mitres and mistakes.

---

## 5. Start and finish markers

- **Start** `(0,0)`: green floor tape or a green card in the corner. Place the
  robot facing **east** (towards column 1) so its left wall is the north
  boundary — that is what the PD controller expects on the first loop.
- **Goal** `(3,3)`: red floor tape, a red card, or a chequered target. The
  sketch has no goal sensor; "solved" means the robot physically reaches this
  cell. Add a physical finish tray or just watch the run.
- Keep both markers flat on the floor. Anything standing up inside a corridor
  is an obstacle the front sensor will treat as a wall.

---

## 6. Why Left-Hand Rule reaches the goal

A perfect maze is a tree: exactly one route between any two cells, no loops.
Keeping one hand on the left wall is a depth-first traversal of that tree. It
visits **every** cell, backtracks out of every dead end, and eventually returns
to the start. The goal cell is on that walk, so it is reached with certainty.

On this maze the shortest path is 13 cells, but the LHR walk takes 18 moves
because it is pulled into two dead ends and backs out of each one:

```
(0,0) → (1,0) → (1,1) → (0,1) → (0,2) → (0,3) → (1,3)
      → (2,3) → (2,2) → (1,2)* → (2,2) → (2,1) → (3,1)
      → (3,0) → (2,0)* → (3,0) → (3,1) → (3,2) → (3,3)
```

`*` marks a dead end that was entered and reversed out of: `(1,2)` and `(2,0)`.
This is the behaviour the layout is built to demonstrate: the robot reaches a
closed pocket, runs `BACK_UP` for 500 ms, spins 180° blind, then tries the next
option. It still reaches the goal with certainty because the tree walk visits
every cell before it can return to the start.

**Never add loops.** In a maze with a cycle, LHR follows the outside of the
loop forever and can pass the goal repeatedly without ever stopping. A loop is
not a shortcut here — it is a trap. Keep the maze a tree.

---

## 7. No rear sensor — dead ends and blind pivots

The robot cannot see behind itself. It detects a dead end only when all three
conditions hold at once:

```
frontWall  (f < 12)  AND  left blocked (l <= 35)  AND  right blocked (r <= 35)
```

Then it runs a fixed sequence: `BACK_UP` for 500 ms, then `PIVOT_LEFT` for
`2 × TURN_MS` = 1400 ms. Both moves are dead-reckoned; there is no sensor
feedback during either.

Geometry needed to keep that safe:

- **Runway behind the robot:** at least one full cell (40 cm). The 500 ms
  reverse at `TURN_SPEED = 130` covers roughly 10–15 cm depending on the
  motors, so a 40 cm cell gives ample room. Every dead end in this layout has
  a full cell behind it.
- **Turning footprint:** a differential-drive pivot sweeps roughly the track
  width, about 20 cm for a typical 4WD car. A 40 cm cell comfortably contains
  it. Do not build narrow alcoves — keep every cell the full 40 cm.
- **Perpendicular walls at dead ends:** the front sensor must hit a flat wall
  at close range. A diagonal or soft surface returns a weak echo and the robot
  may not classify the dead end.

Because the 180° turn is blind, mark the dead ends clearly on the build diagram
so you can watch the behaviour: `(1,2)` and `(2,0)` are the two wrong-turn
pockets the LHR walk definitely enters before the goal.

---

## 8. Wall construction guidance

| Property | Recommendation | Why |
|---|---|---|
| Height | 25 cm (15 cm minimum) | Sensor sits low; taller walls stop echoes over the top. |
| Material | Foam board, rigid card, plywood, MDF, polypropylene | Hard, flat surfaces return a strong 40 kHz echo. |
| Avoid | Felt, fabric, open-cell foam, mesh | Soft/porous material absorbs ultrasound. |
| Thickness | 2 cm | Only flatness matters acoustically; 2 cm is rigid and easy to cut. |
| Finish | Matte paint or bare board | Fine. Gloss is not required and can cause odd corner echoes. |
| Orientation | Walls perpendicular to corridors | The 15–30° cone reflects best at near 90° incidence. |
| Joints | Square 90° corners, flush joints, taped seams | Timed pivots assume square corners; gaps produce false "open" readings. |
| Gaps | None wider than ~1 cm | A gap looks like an opening to the side sensor. |

Use a ruler and a square when assembling. A wall that is off by a few degrees
steers the cone into the next corridor and makes the robot turn at the wrong
place. The 2 cm thickness is nominal — what matters is that the echo face is
flat and continuous.

---

## 9. Tuning notes

All tuning happens in the sketch, not in the maze. Change one thing at a time.

| Symptom | Knob | Direction |
|---|---|---|
| Turns left too early at junctions | `JUNCTION_COUNT` | Increase from 4 |
| Misses left turns | `JUNCTION_COUNT` | Decrease toward 2–3 |
| Under-rotates, clips the next wall | `TURN_MS` | Increase in 20–30 ms steps from 700 |
| Over-rotates, faces the wrong way | `TURN_MS` | Decrease in 20–30 ms steps |
| Treats a wall as an opening | `WALL_CM` | Lower, e.g. 30 |
| Treats an opening as a wall | `WALL_CM` | Raise, e.g. 38–40, but stay below the 40 cm corridor width |
| Steers toward the nearer wall | `PID_SIGN` | Flip to -1 |
| One side runs backwards | `LEFT_INVERT` / `RIGHT_INVERT` | Set that side to true |

**If you change the corridor width**, keep it clearly above `WALL_CM` (40 cm
corridor for a 35 cm threshold), and re-check the across-corridor junction echo.
Then re-tune `TURN_MS`: a wider cell means the robot travels farther during the
pivot settle window and may need a slightly longer turn to line up with the new
wall. Always run a wheels-up motor test before a full maze attempt.

---

## 10. Build checklist

- [ ] Cut 4 outer strips at 170 cm, 9 internal segments at 40 cm, all 2 cm thick, ~25 cm high.
- [ ] Assemble on a flat floor; verify all corners are square.
- [ ] Confirm 40 cm clear width in every corridor with a tape measure.
- [ ] Mark start `(0,0)` green, goal `(3,3)` red; place robot facing east at start.
- [ ] Verify side echoes ≈ 8–15 cm in a corridor and ≈ 40 cm across a junction.
- [ ] Test one left corner, one right corner, one T-junction, and one dead end before a full run.
- [ ] Log `front left right correction` over serial at 9600 baud and watch for flicker.
- [ ] Tune `PID_SIGN`, `TURN_MS`, then `WALL_CM` in that order.

---

**Method:** maze generated with a seeded recursive-backtracker (seed 178),
selected so the LHR walk backtracks out of two dead ends before reaching the
goal. Verified as a connected 16-node / 15-edge tree, solution found by BFS,
and LHR traversal simulated on the cell graph. All dimensions derive from
`assignment-2.ino`.
