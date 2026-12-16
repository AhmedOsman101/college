# Maze Solving Robot — Component Spec Sheet (Companion)

**Document type:** Project component reference, companion volume\
**Project:** 4WD Maze Solving Robot\
**Main reference:** [Maze_Robot_Component-v1.md](Maze_Robot_Component-v1.md)\
**Checked:** 15 December 2026

> This is the second documentation file. The first file is the
> components-and-specifications reference. This file gives one spec card
> per component in a uniform format: specifications, role, wiring,
> governing numbers, and checks. It also records the differences between
> the reference document and the parts actually listed for this project.
>
> **Status legend**
>
> - **CONFIRMED** — taken from the project's own parts list or setup docs.
> - **TYPICAL** — published value for the assumed model; not verified on
>   the physical part.
> - **TO VERIFY** — the exact part is unknown; measure or read the label.
>
> Never treat a TYPICAL value as the specification of the part you buy.

---

## 1. Component index

| ID | Component | Qty | Status | Spec source |
|---|---|---:|---|---|
| C-01 | 4WD chassis + wheels | 1 set | TO VERIFY | Chassis type not confirmed |
| C-02 | DC geared motors | 4 | TO VERIFY | No label or datasheet supplied |
| C-03 | L298N H-bridge driver | 1 | TYPICAL | Assumed common red module |
| C-04 | HC-SR04 ultrasonic sensor | 3 | TYPICAL | ElecFreaks HC-SR04 datasheet |
| C-05 | Ultrasonic sensor holders | 3 | TO VERIFY | Must match sensor and chassis |
| C-06 | Arduino UNO Rev3 | 1 | CONFIRMED | Official UNO Rev3 specification |
| C-07 | 18650 Li-ion cells | 10 | PARTIAL | Size format confirmed; capacity assumed 1850 mAh |
| C-08 | Cell holder / pack wiring | 1 | TO VERIFY | Must match chosen pack layout |
| C-09 | 2S BMS protection board | 1 | TO VERIFY | Model and current rating unknown |
| C-10 | 8.4 V 2S Li-ion charger | 1 | TO VERIFY | Genuine 2S CC/CV charger required |
| C-11 | 5 V buck converter | 1 | TO VERIFY | Current rating to be sized |
| C-12 | Jumper wires | assorted | CONFIRMED | 20 M-M, 20 M-F, 20 F-F suggested |
| C-13 | DC barrel jack, screw terminal | 1 | TO VERIFY | Commonly 5.5 × 2.1 mm |
| C-14 | Power switch | 1 | TO VERIFY | Must suit pack voltage and load |
| S-01 | PID wall-following module | 1 | CONFIRMED | Implemented in `assignment-2.ino` |
| S-02 | Left-Hand Rule decision module | 1 | PLANNED | Not yet implemented |

---

## 2. Component spec cards

### C-01 — 4WD chassis with wheels

| Property | Value | Status |
|---|---|---|
| Driven wheels | 4 | CONFIRMED |
| Wheel diameter | Unknown | TO VERIFY |
| Chassis mass | Unknown | TO VERIFY |
| Material | Unknown | TO VERIFY |

**Role:** Carries the controller, battery, driver, and sensors. Provides
four wheel contact lines for differential drive.

**Why the missing numbers matter:** Wheel diameter enters the speed
equation `v = RPM × π × D / 60`. Chassis mass and wheel radius enter the
torque requirement `τ = F × r`. Without them the robot's speed and
acceleration cannot be calculated.

**Checks:** Measure wheel diameter with a ruler. Weigh the assembled
chassis. Check that the sensor holders can be mounted at the front, left,
and right without the wheels blocking the acoustic cone.

---

### C-02 — DC geared motors (4)

| Property | Example TT 1:48 motor | Status |
|---|---|---|
| Rated voltage range | 3–6 V DC | TYPICAL only |
| Gear ratio | 1:48 | TYPICAL only |
| No-load current | 150 mA ±10% | TYPICAL only |
| No-load speed | 90 RPM at 3 V; 200 RPM at 6 V | TYPICAL only |
| Stall torque | 0.4 kg·cm at 3 V; 0.8 kg·cm at 6 V | TYPICAL only |
| Built-in encoder | No | TYPICAL only |

**Critical:** The yellow TT motor is an **example**, not the confirmed
motor. Record the actual label, rated voltage, no-load current, load
current, stall current, RPM, gear ratio, and shaft diameter before power
design.

**Role:** Four motors, two per side. The two motors on one side are
driven in parallel by one H-bridge channel.

**Governing numbers:**

- Four-motor current: `I_motors = I1 + I2 + I3 + I4`
- One channel (two identical motors): `I_channel ≈ 2 × I_motor`
- Mechanical power: `P = τ × ω`

**Checks:** Use **stall current**, not no-load current, to size the
driver and battery. If a pair's combined stall current exceeds the
driver's safe capability, do not use one channel for that pair.

---

### C-03 — L298N H-bridge motor driver

| Property | Value | Status |
|---|---|---|
| Device type | Dual full-bridge driver | TYPICAL |
| Motor supply range | Up to 46 V (IC absolute limit) | TYPICAL |
| Total DC output current | Up to 4 A (device limit) | TYPICAL |
| Logic supply | 5 V nominal | TYPICAL |
| Logic HIGH threshold | 2.3 V minimum | TYPICAL |
| Protection | Overtemperature shutdown | TYPICAL |
| Channels | 2 (not 4) | TYPICAL |

**Role:** Reverses motor polarity and sets speed by PWM. One channel
drives the two left motors in parallel, the other drives the two right
motors.

**Terminals:** OUT1/OUT2 = channel A, OUT3/OUT4 = channel B, IN1/IN2 =
direction A, IN3/IN4 = direction B, ENA/ENB = PWM enable A/B,
`+12V` = motor supply positive (the label does not require 12 V), GND =
common ground, `5V` = logic rail or regulator output depending on jumper.

**Direction truth table:**

| IN1 | IN2 | Channel A | IN3 | IN4 | Channel B |
|---|---|---|---|---|---|
| HIGH | LOW | One way | HIGH | LOW | One way |
| LOW | HIGH | Opposite way | LOW | HIGH | Opposite way |
| LOW | LOW | Coast | LOW | LOW | Coast |
| HIGH | HIGH | Brake | HIGH | HIGH | Brake |

The physical meaning of "forward" depends on wiring. Reverse a motor's
two leads if that wheel turns the wrong way.

**Voltage drop:** The L298 is a bipolar driver. Its output voltage is
below its motor-supply voltage by roughly 2 V at moderate current, and
more at higher current. With a fully charged 8.4 V pack the motors see
about 6.4 V, not 8.4 V. Check the datasheet at your actual current.

**Checks:** Read the IC marking. Confirm the ENA/ENB jumpers are removed
if Arduino PWM controls speed. Confirm the 5 V regulator jumper setting.
Watch driver temperature during the first run.

---

### C-04 — HC-SR04 ultrasonic sensors (3)

| Property | Published typical value | Status |
|---|---|---|
| Operating voltage | 5 V DC | TYPICAL |
| Working current | 15 mA | TYPICAL |
| Ultrasonic frequency | 40 kHz | TYPICAL |
| **Minimum range** | **2 cm** | TYPICAL |
| **Maximum range** | **400 cm** | TYPICAL |
| Advertised accuracy | Up to 3 mm | TYPICAL |
| Measuring angle | About 15° cone | TYPICAL |
| Trigger pulse | ≥10 µs HIGH | TYPICAL |
| Signal pins | TRIG (output), ECHO (input) | TYPICAL |
| Module size | About 45 × 20 × 15 mm | TYPICAL |

**Range answer used in the project:** 2–400 cm by datasheet. Use
2–200 cm for dependable readings. Below 2 cm the reading is invalid.
Beyond about 200 cm dropouts become common. Soft, dark, or angled
surfaces give weak echoes. The beam is a cone of about 15°, so the
sensor reports the nearest object inside that cone, not only the object
directly in front.

**Placement:** one facing left, one forward, one right.

**Distance equation:** The pulse travels out and back, so divide by two:

```
d = (c × t) / 2
d_cm ≈ t_us / 58
```

The speed of sound changes with temperature, so this is an
approximation. At 100 cm the echo time is about 5800 µs.

**Power budget:**

```
I_sensors = 3 × 15 mA = 45 mA
P_sensors = 5 V × 0.045 A = 0.225 W
```

**Wiring:** VCC to regulated 5 V, GND to common ground, and a **separate**
TRIG and ECHO pin for each sensor. The three sensors share only the
power rails.

**Measurement rules:**

1. Ping the sensors one after the other, never at the same time.
   Ultrasonic cross-talk gives false readings.
2. Leave at least 29 ms between pings; the prototype uses 30 ms.
3. The current sketch uses one `ping_cm()` per sensor per loop to keep the
   loop near 8 Hz. `ping_median(5)` rejects bad readings but costs about
   150 ms per sensor, so use it only if the readings prove noisy.
4. Treat `ping_cm() == 0` as "no echo". The prototype maps 0 to
   `MAX_CM` (100 cm), meaning "far away".

**Checks:** Verify each sensor at 10 cm, 30 cm, and 100 cm against a
ruler. Check that a wall at an angle still returns a stable value.

---

### C-05 — Ultrasonic sensor holders (3)

| Property | Value | Status |
|---|---|---|
| Quantity | 3 | CONFIRMED |
| Fit | Must match HC-SR04 body and chassis | TO VERIFY |

**Role:** Holds each sensor at a fixed angle: left 90°, front 0°, right
90° relative to the robot's forward axis.

**Checks:** A holder that tilts even a few degrees moves the cone and
changes which wall the sensor sees. Confirm the mount is rigid and that
no wheel or wire enters the cone.

---

### C-06 — Arduino UNO Rev3

| Parameter | Official UNO Rev3 specification |
|---|---|
| Microcontroller | ATmega328P |
| Operating logic voltage | 5 V |
| Recommended input voltage | 7–12 V |
| Input voltage limit | 6–20 V |
| Digital I/O pins | 14 |
| PWM-capable pins | 6 (D3, D5, D6, D9, D10, D11) |
| Analog inputs | 6 |
| DC current per I/O pin | 20 mA |
| Clock speed | 16 MHz |
| Flash memory | 32 KB |
| SRAM | 2 KB |
| EEPROM | 1 KB |
| Board size | 68.6 × 53.4 mm |

**Role:** Reads sensors, runs the Left-Hand Rule decision module, runs
the PID correction, and sends direction and PWM signals to the driver.

**Power note:** 20 mA is the per-pin limit, not the board's total draw.
Do not power motors from an I/O pin or from the 5 V pin. Motor power
comes from the pack through the driver.

**Checks:** D0 and D1 are reserved for USB serial. A4/A5 are I²C. PWM is
only on D3, D5, D6, D9, D10, D11. RAM (2 KB) is the tighter limit, not
flash.

---

### C-07 — 18650 Li-ion cells (10)

| Property | Value | Status |
|---|---|---|
| Quantity on hand | 10 | CONFIRMED |
| Nominal cell voltage | 3.7 V (listed) | CONFIRMED |
| Capacity | "1850 Amp" listed; read as **1850 mAh** | ASSUMED |
| Chemistry | Li-ion, 4.2 V full charge (typical) | TYPICAL |
| Exact brand/model | Unknown | TO VERIFY |

**Correction to the parts list:** "1850 Amp" cannot be an ampere rating
for an 18650 cell; 1850 A is physically impossible. The intended value
is **1850 mAh**. Confirm the marking on the cell before use.

**Important difference from the reference document:** The reference
plans **2 cells in series**. You have **10 cells**. The extra cells do
not have to be used. Choose one layout deliberately:

| Layout | Cells used | Nominal | Full charge | Capacity | Energy |
|---|---:|---:|---:|---:|---:|
| 2S1P | 2 | 7.4 V | 8.4 V | 1.85 Ah | 13.69 Wh |
| 2S5P | 10 | 7.4 V | 8.4 V | 9.25 Ah | 68.45 Wh |
| 1S10P | 10 | 3.7 V | 4.2 V | 18.5 Ah | 68.45 Wh |

- For this robot, **2S is the correct voltage family**: it feeds the
  L298N motor supply and a 5 V buck converter for the logic rail.
- **Do not use 1S10P**: 3.7 V cannot feed a 5 V buck converter, and the
  L298's roughly 2 V drop leaves about 1.7 V for the motors.
- **Do not build 10S1P** (37 V nominal). It would destroy the motors,
  the driver, and the 5 V electronics.
- For 2S5P, all five cells in each parallel group must be the same
  model, capacity, age, and state of charge. Match their voltages before
  connecting them in parallel.
- A parallel group raises capacity and available current, not voltage.

**Governing numbers:**

```
Series:     V_pack = V1 + V2;  C_pack ≈ C_one_cell
Parallel:   V_pack ≈ V_one_cell;  C_pack = C1 + C2 + ...
Energy:     E_Wh = V_nominal × C_Ah
Runtime:    t_hours ≈ E_usable_Wh / P_average_W
```

The ideal runtime is always optimistic. Losses, voltage sag, motor load
changes, temperature, and the BMS cut-off reduce it. Measure the
robot's average current on a real run.

**Checks:** Use genuine, undamaged, matched cells. Insulate exposed
terminals. Never short a cell. Never charge unattended. Do not use
swollen or damaged cells.

---

### C-08 — Cell holder / pack wiring

| Property | Value | Status |
|---|---|---|
| Configuration | Must match chosen 2S1P or 2S5P layout | TO VERIFY |

**Role:** Holds the cells and makes the series/parallel connections to
the BMS.

**Checks:** Use wire thick enough for the measured stall current. Label
the pack polarity. Check the wiring with a multimeter before connecting
the BMS. Thin Dupont jumper wires are not suitable for the pack current
path.

---

### C-09 — 2S BMS protection board

| Parameter | Required check |
|---|---|
| Cell configuration | Must explicitly support 2S Li-ion |
| Charge voltage | 8.4 V for standard 4.2 V/cell chemistry |
| Continuous discharge current | Must exceed measured load with margin |
| Peak current | Must tolerate motor startup / stall current |
| Overcurrent and short protection | Check thresholds and recovery |
| Balancing | Confirm whether the board actually includes it |
| Wiring | Follow the board's B-, B1/BM, B+ and P-/P+ labels |

**Role:** Protects the pack against overcharge, over-discharge,
overcurrent, and short circuit. Balancing is optional and must be
confirmed on the exact board.

**Checks:** A "10 A" label is not proof of 10 A continuous capability.
Check the datasheet and thermal behaviour. A BMS does not replace a
correctly rated pack, charger, fuse, or wiring.

---

### C-10 — 8.4 V 2S Li-ion charger

| Parameter | Requirement |
|---|---|
| Output | 8.4 V CC/CV for standard 2S Li-ion |
| Output current | Within the cell maker's allowed charge current |
| Connector | Correct size and polarity |
| Charging path | Compatible with the BMS wiring |
| Safety | Reputable maker and safety certification |

**Role:** Charges the 2S pack through the correct CC/CV profile.

**Do not use** a 5 V USB supply or a single-cell 4.2 V charger on a 2S
pack. Do not charge an unprotected DIY pack directly.

---

### C-11 — 5 V buck converter

| Parameter | Requirement |
|---|---|
| Input range | Must cover the pack's full voltage range (about 6–8.4 V for 2S) |
| Output | Regulated 5 V |
| Output current | Above total 5 V load, with margin |
| Thermal | Adequate at the expected current |
| Polarity | Verified before connecting electronics |

**Role:** Supplies the Arduino and the three sensors from the battery
pack.

**Load to size for:** 45 mA for the sensors plus the Arduino's measured
draw plus any other 5 V loads. Do not guess the Arduino current from
its per-pin rating.

**Checks:** Measure the output with a multimeter and set it to 5 V
**before** connecting the Arduino. All grounds must be common.

---

### C-12 — Jumper wires

| Type | Suggested quantity | Use |
|---|---:|---|
| Male-to-male | 20 | Breadboard and module headers |
| Male-to-female | 20 | Arduino header to module header |
| Female-to-female | 20 | Module to module |

**Role:** Low-current signal and logic connections only.

**Checks:** Do not use thin Dupont wires for motor or pack current.
Keep signal wires away from the motor supply wires where practical.

---

### C-13 — DC barrel jack with screw terminal

| Property | Value | Status |
|---|---|---|
| Connector | Female barrel jack | CONFIRMED |
| Common size | 5.5 × 2.1 mm | TYPICAL |
| Polarity | Usually centre positive; verify | TO VERIFY |

**Role:** Provides a detachable pack connection to the power
distribution board or driver.

**Checks:** Measure plug diameter, inner pin diameter, polarity, and
current rating before use. The screw terminal must accept the chosen
wire gauge.

---

### C-14 — Power switch

| Property | Value | Status |
|---|---|---|
| Type | DC switch | CONFIRMED |
| Voltage and current rating | Must suit pack and load | TO VERIFY |

**Role:** Disconnects the pack from the robot.

**Checks:** Place the switch in the pack positive line. Confirm its
rating exceeds the maximum expected current. A switch that is too small
will heat up under motor stall.

---

### S-01 — PID wall-following module

| Parameter | Prototype value | Status |
|---|---|---|
| Error signal | `left_cm − right_cm` | CONFIRMED |
| Kp | 4.0 | CONFIRMED |
| Ki | 0.0 (integral disabled) | CONFIRMED |
| Kd | 0.3 | CONFIRMED |
| Integral clamp | −50 to +50 | CONFIRMED |
| Base speed | 150 (PWM 0–255) | CONFIRMED |
| Front stop distance | 12 cm | CONFIRMED |

**Role:** Keeps the robot centred in a corridor. It is a motion-control
layer, not the maze algorithm.

**Equation:**

```
error     = left_cm − right_cm
integral += error × dt                 (clamped)
derivative = (error − lastError) / dt
correction = Kp×error + Ki×integral + Kd×derivative
left_pwm   = BASE_SPEED − correction
right_pwm  = BASE_SPEED + correction
```

With `Ki = 0` the module is a PD controller. Add Ki only if a steady
offset remains. Keep Kd small because ultrasonic readings are noisy.
Always reset the integral when the robot stops at a wall.

**Checks:** Verify the sign by test. If the robot steers toward the
nearer wall instead of the open side, swap the sign of the correction.
Guard against `dt = 0` if the loop timing changes.

---

### S-02 — Left-Hand Rule decision module

| Property | Value | Status |
|---|---|---|
| Algorithm | Left-Hand Rule | PLANNED |
| Input | Three ultrasonic readings | CONFIRMED |
| Output | forward / turn-left / turn-right / reverse | PLANNED |

**Role:** Chooses the direction at each junction. The PID module then
stabilises the chosen move.

**Basic rule:** Prefer left, then forward, then right, then reverse.
Follow the left wall when possible.

**Sensor limitation:** There is no rear sensor. A dead end is detected
when the front sensor is blocked and both side sensors are blocked.
Junction detection depends on the front and side readings only.

**Checks:** Tune the "wall present" threshold from measured data. Test
at a T-junction, a left corner, a right corner, and a dead end before
running the full maze.

---

## 3. Recommended pin map

The reference document's example map is valid, but it uses D13 as an
ECHO pin. D13 also drives the onboard LED, which loads the pin. Analog
pins A0–A5 can be used as digital pins, so a cleaner map is:

| Signal | Arduino pin | Note |
|---|---|---|
| Left TRIG / ECHO | A0 / A1 | Digital use of analog pins |
| Front TRIG / ECHO | A2 / A3 | Digital use of analog pins |
| Right TRIG / ECHO | A4 / A5 | Digital use of analog pins |
| ENA | D3 | PWM |
| IN1 | D5 | Direction |
| IN2 | D6 | Direction |
| IN3 | D9 | Direction |
| IN4 | D10 | Direction |
| ENB | D11 | PWM |

This leaves D2, D4, D7, D8, D12, and D13 free. D0 and D1 stay reserved
for USB serial.

**NewPing timer note:** D3 and D11 are PWM pins driven by Timer2.
NewPing's `ping_timer()` methods also use Timer2 and can conflict with
PWM on those pins. Plain `ping_cm()` and `ping_median()` do not use the
timer, so the map above is safe for this project.

**Note:** `NewPing` can use one pin for both TRIG and ECHO, but that
does not help here: the savings do not remove the need for separate
sensor channels, and cross-talk control is simpler with separate pins.

---

## 4. Power architecture

```
2S Li-ion pack (7.4 V nominal, 8.4 V full)
   │
   ├── BMS ── switch ── L298N motor supply (+12V terminal)
   │                       └── OUT1/2 left pair, OUT3/4 right pair
   │
   └── BMS ── 5 V buck converter ── Arduino 5 V + sensor VCC
```

**Rules:**

1. The Arduino 5 V pin must never feed a motor.
2. Do not connect the raw 2S pack to 5 V sensors.
3. All grounds must be common: pack negative, BMS, driver logic, buck
   converter, Arduino, and sensors.
4. Keep high-current motor wires separate from sensor signal wires.
5. A fully charged 2S pack is 8.4 V. If the motors are rated 3–6 V, do
   not apply the raw pack directly to them. The L298N's roughly 2 V drop
   helps but is not a regulated limit.

---

## 5. Differences from the reference document

| # | Reference says | This project's reality | Action |
|---|---|---|---|
| 1 | 2 cells for a 2S pack | 10 cells are on hand | Choose 2S1P or 2S5P deliberately; keep the rest as matched spares |
| 2 | "1850 Amp" | Physically impossible; means 1850 mAh | Read the cell marking; confirm capacity |
| 3 | Example map uses D13 for ECHO | D13 also drives the onboard LED | Use A0–A5 for sensors |
| 4 | L298N motor supply shown as pack voltage | Driver drops about 2 V | Check real motor voltage at the output terminals |
| 5 | Three sensors only see front and sides | No rear sensor | Dead end = front blocked + both sides blocked |
| 6 | PID gains listed as fixed | Sign depends on wiring | Verify direction in a corridor test |

Most other values in the reference document are correct and are reused
here unchanged.

---

## 6. Open items before final design

- Exact Arduino board (UNO, Nano, or clone).
- Exact motor label, stall current, and rated voltage.
- Wheel diameter, chassis size, and mass.
- Exact 18650 brand, capacity, and discharge rating.
- BMS model, continuous and peak current, and balancing feature.
- Buck converter model and 5 V output-current capability.
- Exact L298N module revision, jumper layout, and thermal limits.
- Target runtime for one maze attempt.

Do not claim a final runtime or a final battery count until these are
known.

---

## 7. Pre-power checklist

- [ ] Measure pack voltage and polarity with a multimeter.
- [ ] Confirm the exact motor rated voltage.
- [ ] Confirm motor stall current and driver channel limit.
- [ ] Check that two motors per channel stay within driver limits.
- [ ] Confirm the BMS is for the correct 2S chemistry and wiring.
- [ ] Confirm the charger is a genuine 8.4 V 2S CC/CV unit.
- [ ] Set and measure the buck converter output at 5 V.
- [ ] Connect all required grounds.
- [ ] Separate motor wiring from sensor wiring.
- [ ] Test one motor pair at a time with the wheels lifted.
- [ ] Stop at once if the driver, cells, wires, or connectors get hot.

---

**Document status:** Companion spec sheet. Update with photographs,
exact part numbers, and manufacturer datasheets when the purchased
hardware is confirmed.
