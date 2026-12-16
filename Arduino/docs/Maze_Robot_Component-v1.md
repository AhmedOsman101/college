# Maze Solving Robot Car

## Components, Specifications, Connections, and Design Notes

**Document type:** University project component reference\
**Project:** 4WD Maze Solving Robot\
**Research checked:** 15 December 2026

> **Important scope note:** This document combines the parts discussed
> for the project with published specifications for representative
> component models. The exact Arduino board, motor model, battery
> brand/capacity, L298N module revision, BMS, charger, and converter
> have not all been confirmed. Where the exact model is unknown, values
> are marked **typical**, **example**, or **to be verified**. Do not
> treat an assumed value as the specification of the physical part you
> buy.

------------------------------------------------------------------------

# 1. Project overview

The planned robot is a four-wheel-drive mobile robot designed to
navigate a maze using:

-   **Left-Hand Rule** as the maze decision algorithm.
-   **PID wall-following control** to correct the robot's lateral
    distance from a wall while moving.
-   Three ultrasonic distance sensors: left, front, and right.
-   Four DC geared motors controlled through an H-bridge motor driver.

The robot's software has two different jobs:

1.  **Maze decision layer:** decides whether to turn left, move forward,
    turn right, or reverse.
2.  **Motion-control layer:** adjusts motor speeds to make the selected
    movement more stable. PID is used here; it does not replace the
    maze-solving rule.

# 2. Main components list

  -------------------------------------------------------------------------
  \#               Component             Planned quantity Status /
                                                          identification
  ---------------- ---------------- --------------------- -----------------
  1                4WD robot car                    1 set Chassis type not
                   chassis with                           confirmed
                   wheels                                 

  2                DC geared motors                     4 Exact motor model
                                                          and voltage not
                                                          confirmed

  3                H-bridge motor                       1 Assumed L298N
                   driver                                 module; verify
                                                          the board marking

  4                HC-SR04                              3 Assumed standard
                   ultrasonic                             5V HC-SR04
                   sensors                                

  5                Ultrasonic                           3 Mechanical
                   sensor holders                         holders;
                                                          dimensions must
                                                          match
                                                          sensors/chassis

  6                Arduino                              1 UNO was used in
                   controller                             the example
                                                          wiring, but board
                                                          not confirmed

  7                18650 Li-ion           2 for a 2S pack Cell brand,
                   cells                                  capacity, and
                                                          discharge rating
                                                          not confirmed

  8                2S battery                           1 Must wire two
                   holder / pack                          cells in series
                   wiring                                 if using 2S

  9                2S BMS                               1 Current rating
                   protection board                       and balancing
                                                          feature must be
                                                          checked

  10               8.4V 2S Li-ion                       1 Must be a genuine
                   charger                                2S CC/CV charger
                                                          compatible with
                                                          the BMS

  11               5V buck                              1 Recommended if a
                   converter                              regulated 5V rail
                                                          is required;
                                                          current rating to
                                                          be sized

  12               Jumper wires                  Assorted Suggested stock:
                                                          20 M-M, 20 M-F,
                                                          20 F-F

  13               Power switch                         1 DC
                                                          voltage/current
                                                          rating must suit
                                                          the battery and
                                                          motor load

  14               DC barrel jack              1 optional The connector
                   to                                     shown in the
                   screw-terminal                         conversation;
                   adapter                                size commonly 5.5
                                                          × 2.1 mm, verify
                                                          before purchase
  -------------------------------------------------------------------------

**Spare parts:** Earlier planning discussed buying spare motors,
sensors, batteries, and possibly a spare driver. These are procurement
choices, not electrical requirements. Do not double the battery cells
and connect all four as one pack unless the pack design is deliberately
changed to 2S2P and the cells are matched.

------------------------------------------------------------------------

# 3. Arduino controller

## 3.1 Identification status

The earlier example used an **Arduino UNO** pin assignment. The actual
board has not been confirmed. The following specifications apply
specifically to the official Arduino UNO Rev3, not automatically to Nano
or clone boards.

## 3.2 Arduino UNO Rev3 specifications

  Parameter                   Official UNO Rev3 specification
  --------------------------- ---------------------------------
  Microcontroller             ATmega328P
  Operating logic voltage     5V
  Recommended input voltage   7--12V
  Input voltage limit         6--20V
  Digital I/O pins            14
  PWM-capable digital pins    6
  Analog inputs               6
  DC current per I/O pin      20mA
  Clock speed                 16MHz
  Flash memory                32KB
  SRAM                        2KB
  EEPROM                      1KB
  Board dimensions            68.6 × 53.4mm
  Board weight                25g

Source: Arduino official product specification \[1\].

## 3.3 Role in the robot

The Arduino:

-   Reads the three ultrasonic sensors.
-   Determines whether walls are present.
-   Runs the Left-Hand Rule decision logic.
-   Calculates PID correction when wall-following.
-   Sends direction and PWM commands to the H-bridge.

**Power note:** The 20mA figure is the UNO's specified current per I/O
pin; it is not the board's total current consumption. Do not power the
motors from Arduino I/O pins or the 5V pin. Motor power must come from a
suitable motor supply through the driver.

------------------------------------------------------------------------

# 4. Ultrasonic distance sensors

## 4.1 Planned model and quantity

**Model assumed:** HC-SR04\
**Quantity:** 3\
**Placement:** one facing left, one facing forward, and one facing
right.

## 4.2 Standard HC-SR04 specifications

  Parameter                     Published typical specification
  ----------------------------- -------------------------------------
  Operating voltage             5V DC
  Working current               15mA
  Ultrasonic frequency          40kHz
  Minimum measuring distance    2cm
  Maximum measuring distance    400cm
  Advertised ranging accuracy   Up to 3mm under suitable conditions
  Measuring angle               Approximately 15°
  Trigger pulse                 At least 10µs HIGH
  Interface pins                VCC, TRIG, ECHO, GND
  Module dimensions             Approximately 45 × 20 × 15mm

Source: ElecFreaks HC-SR04 datasheet \[2\].

## 4.3 Estimated sensor power budget

For one sensor:

\[ P = V `\times `{=tex}I = 5 `\times 0.015`{=tex} =
0.075`\text{ W}`{=tex} \]

For three sensors:

\[ I\_{`\text{3 sensors}`{=tex}} = 3 `\times 15`{=tex} =
45`\text{ mA}`{=tex} \]

\[ P\_{`\text{3 sensors}`{=tex}} = 5 `\times 0.045`{=tex} =
0.225`\text{ W}`{=tex} \]

These are estimates based on the cited nominal working-current figure.
Confirm the actual sensor version because HC-SR04-compatible modules can
vary.

## 4.4 Distance equation

The ultrasonic pulse travels to the object and returns, so divide the
total travel distance by two:

\[ d = `\frac{c \times t}{2}`{=tex} \]

Where:

-   \(d\) = one-way distance in metres.
-   \(c\) = speed of sound in metres per second.
-   \(t\) = measured echo time in seconds.

A commonly used HC-SR04 approximation is:

\[ d\_{`\text{cm}`{=tex}} = `\frac{t_{\mu s}}{58}`{=tex} \]

The speed of sound changes with air temperature, so this is an
approximation.

## 4.5 Wiring

Each sensor has four connections:

  Sensor pin   Connect to
  ------------ ---------------------------------
  VCC          Regulated 5V
  GND          Common ground
  TRIG         Separate Arduino digital output
  ECHO         Separate Arduino digital input

The three sensors share the 5V and GND rails, but each needs its own
TRIG and ECHO signal pins.

**Measurement note:** Trigger the sensors sequentially rather than
simultaneously to reduce ultrasonic cross-talk. Allow sufficient time
for an echo to return or time out before triggering the next sensor.

------------------------------------------------------------------------

# 5. H-bridge motor driver

## 5.1 Assumed model: L298N module

The previous wiring discussion assumed a common red L298N module with a
heatsink. Check the IC/module label before using this section.

The L298 is a dual full-bridge driver. It can control two brushed DC
motor channels independently, or one bipolar stepper motor. It has
separate motor and logic supplies and enable inputs. Source:
STMicroelectronics \[3\].

## 5.2 L298 IC specifications

  -----------------------------------------------------------------------
  Parameter                           Manufacturer information
  ----------------------------------- -----------------------------------
  Device type                         Dual full-bridge motor driver

  Motor supply operating range        Up to 46V (IC limit; not a
                                      recommendation for this robot)

  Total DC output current             Up to 4A across the device, subject
                                      to thermal and operating conditions

  Logic supply                        5V nominal

  Logic input HIGH threshold          2.3V minimum under specified
                                      conditions

  Protection                          Overtemperature protection

  Motor outputs                       Two full-bridge channels
  -----------------------------------------------------------------------

The IC's headline current limits do **not** mean every inexpensive L298N
module can continuously deliver 2A per channel without thermal problems.
Module PCB layout, heatsink, airflow, supply voltage, and load all
matter. Check the module documentation and test temperature/current.

## 5.3 L298N module terminals

  -----------------------------------------------------------------------
  Terminal                            Function
  ----------------------------------- -----------------------------------
  OUT1, OUT2                          Motor channel A

  OUT3, OUT4                          Motor channel B

  IN1, IN2                            Direction control for channel A

  IN3, IN4                            Direction control for channel B

  ENA                                 Enable / PWM speed control for
                                      channel A

  ENB                                 Enable / PWM speed control for
                                      channel B

  Motor supply input (often labelled  Motor supply positive; label does
  +12V)                               not mean the supply must be 12V

  GND                                 Common ground

  5V logic terminal                   Logic supply or onboard regulator
                                      output depending on jumper
                                      configuration
  -----------------------------------------------------------------------

On many L298N modules, removing the ENA/ENB jumper allows Arduino PWM
control on those pins. The 5V regulator jumper arrangement varies by
module. Read the board markings and documentation before powering it. A
module-specific guide is available from the University of Massachusetts
Physical Computing Makerspace \[4\].

## 5.4 Direction truth table

Assuming the motor wires are connected with the expected polarity:

  ---------------------------------------------------------------------------------
  IN1         IN2         Channel A        IN3         IN4         Channel B
  ----------- ----------- ---------------- ----------- ----------- ----------------
  HIGH        LOW         One direction    HIGH        LOW         One direction

  LOW         HIGH        Opposite         LOW         HIGH        Opposite
                          direction                                direction

  LOW         LOW         Coast/disabled   LOW         LOW         Coast/disabled
                          state                                    state

  HIGH        HIGH        Brake state on   HIGH        HIGH        Brake state on
                          typical L298                             typical L298
                          logic                                    logic
  ---------------------------------------------------------------------------------

The physical meaning of "forward" depends on motor orientation and
wiring. If one side turns the wrong way, swap that side's motor leads or
invert its software direction.

## 5.5 Important four-motor limitation

The L298N has **two** motor channels, not four independent channels. The
proposed arrangement is:

-   Left-front and left-rear motors in parallel on channel A.
-   Right-front and right-rear motors in parallel on channel B.

For two identical motors in parallel:

\[ I\_{`\text{channel}`{=tex}} = I\_{`\text{motor 1}`{=tex}} +
I\_{`\text{motor 2}`{=tex}} \]

If the motors are identical:

\[ I\_{`\text{channel}`{=tex}} `\approx 2`{=tex}
I\_{`\text{motor}`{=tex}} \]

Use each motor's **stall current** to check the worst-case channel
current. If the combined stall current of a pair exceeds the driver's
safe capability, do not use one L298N for that pair. Choose a suitably
rated driver or a different motor arrangement. Also account for the
L298's relatively large voltage drop and heat dissipation.

------------------------------------------------------------------------

# 6. DC geared motors and wheels

## 6.1 Exact motor model is not confirmed

The project has four DC geared motors, but no motor label, part number,
rated voltage, or datasheet has been supplied. The yellow TT motor is
only an example and must not be assumed to be the actual motor.

## 6.2 Example only: common TT 1:48 gearbox motor

A published SunFounder TT motor reference gives the following example
specifications \[5\]:

  Parameter               Example TT motor specification
  ----------------------- -------------------------------------
  Rated voltage range     3--6V DC
  Gear ratio              1:48
  No-load current         150mA ±10%
  Minimum speed at 3V     90 ±10% RPM
  Minimum speed at 6V     200 ±10% RPM
  Stall torque at 3V      0.4kg·cm
  Stall torque at 6V      0.8kg·cm
  Motor body dimensions   70 × 22 × 18mm
  Weight                  30.6g
  Encoder                 No built-in encoder in this example

These numbers are **not** the confirmed specifications of the project's
motors.

## 6.3 Required motor data before final power design

Record these values from the actual motor datasheet or measurements:

-   Rated voltage.
-   No-load current.
-   Rated/load current.
-   Stall current.
-   No-load RPM.
-   Gear ratio.
-   Stall torque.
-   Shaft diameter and wheel compatibility.

## 6.4 Motor equations

Total current for four motors:

\[ I\_{`\text{motors}`{=tex}} = I_1 + I_2 + I_3 + I_4 \]

For two motors on one driver channel:

\[ I\_{`\text{channel}`{=tex}} = I_1 + I_2 \]

Mechanical power:

\[ P\_{`\text{mechanical}`{=tex}} =
`\tau `{=tex}`\times `{=tex}`\omega`{=tex} \]

Wheel peripheral speed (assuming no slip):

\[ v = `\frac{\text{RPM}\times \pi \times D}{60}`{=tex} \]

Where (D) is wheel diameter in metres and RPM is wheel speed.

Torque from tangential force:

\[ `\tau `{=tex}= F `\times `{=tex}r \]

Where (r) is wheel radius in metres.

**Important:** Do not select the battery or driver using no-load current
alone. Startup, turning, wheel obstruction, and stall conditions can
cause much higher current.

------------------------------------------------------------------------

# 7. 18650 lithium-ion battery system

## 7.1 Planned arrangement

The earlier design discussion proposed two 18650 cells in series (2S):

-   Nominal pack voltage: approximately 7.2--7.4V depending on the cell
    specification.
-   Fully charged pack voltage: 8.4V for cells charged to 4.2V each.
-   Pack capacity in 2S: same Ah capacity as one cell, assuming matched
    cells.

The exact cells have not been selected. "18650" describes a cell size
format, not a guaranteed capacity or current rating.

## 7.2 Series and parallel equations

For cells in series:

\[ V\_{`\text{pack}`{=tex}} = V_1 + V_2 \]

\[ C\_{`\text{pack}`{=tex}} `\approx `{=tex}C\_{`\text{one cell}`{=tex}}
\]

For two matched cells in parallel:

\[ V\_{`\text{pack}`{=tex}} `\approx `{=tex}V\_{`\text{one cell}`{=tex}}
\]

\[ C\_{`\text{pack}`{=tex}} = C_1 + C_2 \]

Do not mix different cell models, capacities, ages, or states of charge
in a pack.

## 7.3 Example cell only: Samsung INR18650-25R

This is an example of a documented high-drain 18650 cell, not a claim
that this is the cell purchased for the robot \[6\].

  -----------------------------------------------------------------------
  Parameter                           Samsung INR18650-25R example
  ----------------------------------- -----------------------------------
  Nominal voltage                     3.6V

  Standard capacity                   2500mAh

  Rated capacity under specified test 2450mAh

  Standard charge                     CC/CV to 4.20V

  Standard charge current             1.25A

  Maximum continuous discharge        20A at 25°C, under datasheet
  current                             conditions

  Discharge cut-off voltage           2.5V

  Cell size                           Approx. 18.33mm diameter × 64.85mm
                                      height

  Cell weight                         Up to 45g
  -----------------------------------------------------------------------

Different 18650 cells have different limits. Use the exact
manufacturer's datasheet for the cell actually purchased.

## 7.4 Battery energy

\[ E\_{`\text{Wh}`{=tex}} = V\_{`\text{nominal}`{=tex}}
`\times `{=tex}C\_{`\text{Ah}`{=tex}} \]

For a 2S pack made from two 2500mAh example cells:

\[ E `\approx 7.2`{=tex} `\times 2.5`{=tex} = 18`\text{ Wh}`{=tex} \]

Using a 7.4V nominal convention gives 18.5Wh. Use the cell's actual
nominal voltage from its datasheet.

## 7.5 Runtime estimate

A first approximation is:

\[ t\_{`\text{hours}`{=tex}} =
`\frac{C_{\text{usable, Ah}}}{I_{\text{average, A}}}`{=tex} \]

A better energy-based estimate is:

\[ t\_{`\text{hours}`{=tex}}
`\approx `{=tex}`\frac{E_{\text{usable, Wh}}}{P_{\text{average, W}}}`{=tex}
\]

Actual runtime is lower than the ideal estimate due to conversion
losses, motor load variation, voltage sag, temperature, and the BMS
cut-off. Measure the robot's average current during a representative
run.

------------------------------------------------------------------------

# 8. 2S BMS protection board

## 8.1 Purpose

A 2S BMS is intended for a two-cell series lithium-ion pack. Depending
on its exact design, it may provide:

-   Overcharge protection.
-   Over-discharge protection.
-   Overcurrent protection.
-   Short-circuit protection.
-   Cell balancing (only if the particular board includes balancing).

## 8.2 Specifications to verify before purchase

  -----------------------------------------------------------------------
  Parameter                           Required check
  ----------------------------------- -----------------------------------
  Cell configuration                  Must explicitly support 2S Li-ion

  Charge voltage                      Compatible with 2S, typically 8.4V
                                      for 4.2V/cell chemistry

  Continuous discharge current        Must exceed measured/estimated
                                      continuous load with margin

  Peak current                        Must tolerate motor startup current

  Overcurrent/short protection        Check thresholds and recovery
                                      behavior

  Balancing                           Confirm whether balancing is
                                      actually included

  Wiring                              Follow the exact B-, BM/B1, B+,
                                      P-/P+ labels on the board
  -----------------------------------------------------------------------

A BMS is not a substitute for a correctly rated battery, charger, fuse,
wiring, or safe assembly. BMS current ratings are model-specific; do not
assume a "10A" board can safely provide 10A continuously without
checking its datasheet and thermal conditions.

------------------------------------------------------------------------

# 9. 8.4V 2S lithium-ion charger

The charger must be designed for a **2S lithium-ion pack** and use the
correct CC/CV charging profile. For conventional 4.2V-per-cell Li-ion
chemistry, the final pack charge voltage is 8.4V.

Before purchase, verify:

-   Output voltage: 8.4V CC/CV for standard 2S Li-ion.
-   Output current: appropriate for the cell manufacturer's permitted
    charge current and pack configuration.
-   Connector polarity and size.
-   Compatibility with the BMS charging path.
-   Safety certification and reputable manufacturer.

Do not use a 5V USB supply or a single-cell 4.2V charger to charge a 2S
pack. Never connect a charger directly to an unprotected DIY pack
without understanding the BMS wiring.

------------------------------------------------------------------------

# 10. 5V buck converter and power distribution

A buck converter steps a higher DC voltage down to a regulated lower
voltage. It may be used to supply the Arduino and sensors from the
battery pack.

## 10.1 Required design checks

-   Input voltage range must include the battery pack's full operating
    range.
-   Output must be regulated to 5V.
-   Continuous output current must exceed the total 5V load with margin.
-   Thermal performance must be adequate.
-   Output polarity must be verified before connecting electronics.

## 10.2 Power budget for the three sensors

Using the HC-SR04 reference current of 15mA each:

\[ I\_{`\text{sensors}`{=tex}} = 3 `\times 15`{=tex}`\text{ mA}`{=tex} =
45`\text{ mA}`{=tex} \]

\[ P\_{`\text{sensors}`{=tex}} = 5`\text{ V}`{=tex}
`\times 0.045`{=tex}`\text{ A}`{=tex} = 0.225`\text{ W}`{=tex} \]

Add the Arduino and any other 5V loads using their actual measured or
datasheet currents to size the converter. The Arduino current should not
be guessed from its per-I/O pin current rating.

## 10.3 Common ground

The Arduino ground, sensor grounds, motor-driver logic ground,
buck-converter ground, and battery negative must share a common
reference for the control signals to work, unless a deliberately
isolated interface is used.

Keep high-current motor wiring physically separate from sensitive sensor
signal wiring where practical. Use short, suitably thick motor supply
wires and secure connections.

------------------------------------------------------------------------

# 11. Jumper wires and connectors

## 11.1 Jumper wire types

  -----------------------------------------------------------------------
  Type                    End types               Typical use
  ----------------------- ----------------------- -----------------------
  Male-to-Male (M-M)      Pin to pin              Breadboard and module
                                                  connections

  Male-to-Female (M-F)    Pin to socket           Arduino header to
                                                  module header

  Female-to-Female (F-F)  Socket to socket        Module-to-module header
                                                  connections
  -----------------------------------------------------------------------

Suggested quantity from the project planning discussion:

  Type     Suggested quantity
  ------ --------------------
  M-M                      20
  M-F                      20
  F-F                      20

These are convenience quantities, not calculated electrical
requirements. Jumper wires are generally for low-current logic/signal
connections; do not use thin Dupont jumpers for the motor current path.

## 11.2 DC barrel jack to screw terminal

The connector shown earlier appears to be a female DC barrel jack with
screw terminals. A common size is 5.5 × 2.1mm, but this must be
measured/verified. Confirm plug diameter, inner-pin size, polarity, and
current rating before using it.

------------------------------------------------------------------------

# 12. Example wiring plan (verify against the actual boards)

The following is the earlier proposed Arduino UNO + L298N pin
assignment. It is an example only and must be checked for conflicts with
the final sketch and actual hardware.

## 12.1 Motor wiring

  L298N connection   Motor connection
  ------------------ -----------------------------------------------
  OUT1 / OUT2        Left-front and left-rear motors in parallel
  OUT3 / OUT4        Right-front and right-rear motors in parallel

If one motor on a side spins opposite to the other due to physical
mounting, reverse that motor's two wires so both wheels drive the robot
in the intended direction.

## 12.2 Arduino-to-L298N control wiring

  L298N pin   Example Arduino UNO pin
  ----------- -------------------------
  ENA         D3 (PWM)
  IN1         D5
  IN2         D6
  IN3         D9
  IN4         D10
  ENB         D11 (PWM)

Remove ENA/ENB jumpers only if using Arduino PWM on those pins. Confirm
the L298N board's 5V regulator jumper configuration before connecting
logic power.

## 12.3 Three HC-SR04 sensors

  Sensor   TRIG   ECHO   VCC   GND
  -------- ------ ------ ----- -----
  Left     D2     D4     5V    GND
  Front    D7     D8     5V    GND
  Right    D12    D13    5V    GND

This uses six Arduino digital pins. It is an example mapping, not a
mandatory assignment.

## 12.4 Power wiring concept

-   Battery pack positive/negative feed the motor-driver motor-supply
    input through suitable protection and switching.
-   A regulated 5V converter supplies the Arduino and sensors, if this
    is the selected power architecture.
-   All control-system grounds are common.
-   The motor supply must be within the motor's rated voltage and the
    driver/module's supported range.
-   Do not connect the 2S pack directly to 5V-only sensors.
-   Do not assume the L298N onboard 5V regulator can safely power the
    Arduino and all sensors; check the module's regulator/jumper design
    and thermal limits.

**Critical motor-voltage warning:** A 2S Li-ion pack reaches 8.4V when
fully charged. If the actual motors are 3--6V TT motors, do not apply
the raw 2S pack directly to them. Use a suitable motor-voltage solution
or select motors rated for the supply. Also remember that L298N output
voltage is lower than its motor-supply voltage due to driver voltage
drop.

------------------------------------------------------------------------

# 13. Core engineering equations

## 13.1 Electrical

Ohm's law:

\[ V = I R \]

Electrical power:

\[ P = V I \]

Electrical energy:

\[ E = P t \]

Resistive voltage drop:

\[ V\_{`\text{drop}`{=tex}} = I R \]

Resistive power loss:

\[ P\_{`\text{loss}`{=tex}} = I\^2 R \]

Converter efficiency:

\[ `\eta `{=tex}= `\frac{P_{\text{out}}}{P_{\text{in}}}`{=tex} \]

## 13.2 Battery

Series voltage:

\[ V\_{`\text{series}`{=tex}} = `\sum `{=tex}V_i \]

Parallel capacity for matched cells:

\[ C\_{`\text{parallel}`{=tex}} = `\sum `{=tex}C_i \]

Battery energy:

\[ E\_{`\text{Wh}`{=tex}} = V\_{`\text{nominal}`{=tex}}
C\_{`\text{Ah}`{=tex}} \]

Ideal runtime estimate:

\[ t\_{`\text{hours}`{=tex}} =
`\frac{C_{\text{usable, Ah}}}{I_{\text{average, A}}}`{=tex} \]

## 13.3 Motor and robot motion

Wheel speed (no slip):

\[ v = `\frac{\text{RPM}\pi D}{60}`{=tex} \]

Torque:

\[ `\tau `{=tex}= F r \]

Differential-drive linear speed:

\[ v = `\frac{v_R + v_L}{2}`{=tex} \]

Differential-drive angular speed:

\[ `\omega `{=tex}= `\frac{v_R-v_L}{L}`{=tex} \]

Where (L) is the distance between the left and right wheel contact
lines.

## 13.4 Ultrasonic distance

\[ d = `\frac{c t}{2}`{=tex} \]

Approximate HC-SR04 conversion:

\[ d\_{`\text{cm}`{=tex}} `\approx `{=tex}`\frac{t_{\mu s}}{58}`{=tex}
\]

## 13.5 PID wall following

Error:

\[ e(t) = d\_{`\text{target}`{=tex}} - d\_{`\text{measured}`{=tex}} \]

Continuous PID:

\[ u(t)=K_p e(t)+K_i`\int `{=tex}e(t),dt+K_d`\frac{de(t)}{dt}`{=tex} \]

For a sampled implementation with sample interval (`\Delta `{=tex}t):

\[ I_k=I\_{k-1}+e_k`\Delta `{=tex}t \]

\[ D_k=`\frac{e_k-e_{k-1}}{\Delta t}`{=tex} \]

\[ u_k=K_p e_k+K_i I_k+K_d D_k \]

The sign of the motor correction depends on sensor placement and motor
polarity. Tune the PID gains experimentally and clamp the output to the
available PWM range.

------------------------------------------------------------------------

# 14. Information still required to finalize the design

The following details are needed before approving the battery, driver,
wiring gauge, or runtime:

  -----------------------------------------------------------------------
  Missing information                 Why it matters
  ----------------------------------- -----------------------------------
  Exact Arduino model (UNO, Nano,     Confirms pin availability and power
  etc.)                               details

  Exact motor model / label           Establishes rated voltage, current,
                                      RPM, and torque

  Motor stall current                 Determines driver and battery
                                      peak-current requirements

  Wheel diameter                      Needed for speed and motion
                                      calculations

  Chassis dimensions and mass         Needed for torque, acceleration,
                                      and turning estimates

  Exact 18650 brand/model             Establishes capacity, charge
                                      voltage, and discharge limits

  BMS model and continuous/peak       Must support the pack and motor
  ratings                             load

  Buck converter model                Confirms 5V output-current
                                      capability

  Exact L298N module                  Confirms jumper/regulator
                                      arrangement and thermal limits

  Target runtime                      Determines required usable battery
                                      energy
  -----------------------------------------------------------------------

Do not calculate final runtime or claim a final battery count until
these values are known.

------------------------------------------------------------------------

# 15. Pre-power safety checklist

-   [ ] Confirm the polarity and voltage of the battery pack with a
    multimeter.
-   [ ] Confirm the exact motor rated voltage.
-   [ ] Confirm motor stall current and driver channel limits.
-   [ ] Verify that the two motors on each L298N channel will not exceed
    the driver's safe current/thermal capability.
-   [ ] Confirm the BMS is for the correct 2S cell chemistry and wiring.
-   [ ] Confirm the charger is an 8.4V CC/CV charger for a conventional
    2S Li-ion pack.
-   [ ] Verify the buck converter output is 5V before connecting
    Arduino/sensors.
-   [ ] Connect all required grounds.
-   [ ] Keep motor supply wiring separate from logic/sensor wiring where
    practical.
-   [ ] Test one motor pair at a time with the wheels lifted off the
    ground.
-   [ ] Stop testing if the driver, cells, wires, or connectors become
    excessively hot.

**Lithium-ion safety:** Use genuine, undamaged, matched cells; insulate
exposed terminals; prevent short circuits; never charge unattended or
use swollen/damaged cells. If you are not experienced with assembling
lithium-ion packs, use a professionally assembled protected pack.

------------------------------------------------------------------------

# 16. References

1.  Arduino, **UNO Rev3 -- Official Technical Specifications**:
    https://store.arduino.cc/products/arduino-uno-rev3/
2.  ElecFreaks, **HC-SR04 Ultrasonic Ranging Module Datasheet**:
    https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf
3.  STMicroelectronics, **L298 Dual Full-Bridge Driver -- Product Page
    and Datasheet**: https://www.st.com/en/motor-drivers/l298.html
4.  University of Massachusetts Physical Computing Makerspace, **L298N
    Dual H-Bridge Guide**: https://make.cs.umass.edu/uc/l298n.html
5.  SunFounder, **TT Motor Component Documentation**:
    https://docs.sunfounder.com/projects/sf-components/en/latest/component_tt_motor.html
6.  Samsung SDI, **INR18650-25R Cell Specification (example cell)**:
    https://docs.telitpower.com/pdf/li-ion/INR18650-25R.pdf

------------------------------------------------------------------------

**Document status:** Preliminary component reference. Update this
document with photographs, exact part numbers, and manufacturer
datasheets once the purchased hardware is confirmed.
