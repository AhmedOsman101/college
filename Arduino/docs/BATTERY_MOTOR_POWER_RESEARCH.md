# Battery / Motor Power Research — 4WD Maze Robot

**Question researched:** With 4× DoublePow ICR18650 "3.5V 1800mAh" cells in two 2-cell carriers, 4 DC motors, one L298N driver (left pair on channel A, right pair on channel B), and an Arduino UNO R3 powered separately by laptop USB, with 3× HC-SR04 on Arduino 5V: what is the safest/optimal battery wiring — series or parallel inside each carrier, and how to combine the two carriers? Also: over/under voltage, whether experimenting is dangerous, and whether "remaining voltage" after the driver can power anything.

**Document type:** Research report only. No code or wiring changes made.
**Checked:** 15 December 2026.
**Workdir:** `/home/othman/work/college/Arduino`

---

## 1. Scope and source conflicts

- This report covers the **motor supply architecture** only. It does not redesign the sketch or the React files.
- **Conflict 1 — cells.** The question specifies **4× DoublePow ICR18650, labelled 3.5 V, 1800 mAh, in two 2-cell carriers**. The existing project docs describe **10× generic 18650, "3.7 V (listed)", "1850 Amp" → interpreted as 1850 mAh**, and plan a 2S pack ([`docs/Maze_Robot_Component-v2.md`](Maze_Robot_Component-v2.md), §1 and §2 C-07; [`docs/Maze_Robot_Component-v1.md`](Maze_Robot_Component-v1.md), §7). I treat the **4 cells in the question as the actual hardware** and flag the docs as out of date.
- **Conflict 2 — nominal voltage.** "ICR18650" is a cobalt-blended Li-ion format normally rated **3.6 V or 3.7 V nominal, 4.20 V full** ([S8], [S9]). A **3.5 V** marking is atypical for an ICR cell and I found **no manufacturer datasheet for the DoublePow part** (search engines were unavailable/unreliable during this research — see §11). All voltages below are therefore calculated from the label **and** from the standard 3.6/3.7 V convention; **measure the actual cells before building**.
- **Conflict 3 — motor data.** No motor label, rated voltage, or stall current is supplied. Local docs explicitly mark the yellow TT 1:48 motor (3–6 V, 150 mA no-load) as an **example only**, not the confirmed motor ([S13], [local v1 §6], [local v2 §C-02]).

---

## 2. Source list (primary sources first)

| ID | Source | URL | What it establishes |
|---|---|---|---|
| **S1** | STMicroelectronics, **L298 datasheet, DS0218 Rev 5, Oct 2023** | https://www.st.com/resource/en/datasheet/l298.pdf | Motor supply range, logic supply range, logic thresholds, per-channel current limits, voltage drop, thermal limits |
| **S2** | STMicroelectronics, **L298 product page** | https://www.st.com/en/motor-drivers/l298.html | Confirms the device is ST's "L298", a dual full-bridge driver in volume production; official datasheet link |
| **S3** | Arduino, **UNO Rev3 official store page — Tech Specs + Power** | https://store.arduino.cc/products/arduino-uno-rev3/ | Operating voltage 5 V, input 7–12 V recommended / 6–20 V limit, 20 mA per I/O, 50 mA at 3V3, 500 mA USB polyfuse, VIN/5V pin rules |
| **S4** | Arduino, **UNO R3 documentation** | https://docs.arduino.cc/hardware/uno-rev3/ | Board overview: ATmega328P, 14 DIO (6 PWM), 6 analog, USB and power jack |
| **S5** | ElecFreaks, **HC-SR04 Ultrasonic Ranging Module datasheet** (SparkFun mirror) | https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf | 5 V DC, 15 mA working current, 40 kHz, 2 cm–4 m, ≥10 µs trigger, >60 ms cycle, connect GND first |
| **S6** | Samsung SDI, **INR18650-25R cell specification**, rev 1.0, 2016-04-15 | https://docs.telitpower.com/pdf/li-ion/INR18650-25R.pdf | Example 18650: 3.6 V nominal, 2500 mAh, CC/CV 4.20 V charge, 2.5 V cut-off, 20 A continuous. **Example only — not your cell** |
| **S7** | Battery University (Cadex), **BU-302: Series and Parallel Battery Configurations** | https://batteryuniversity.com/article/bu-302-series-and-parallel-battery-configurations/ | Series adds voltage / same Ah; parallel adds Ah / same voltage; matching rules; parallel-first for Li-ion; tapping warning; shorted-cell fire hazard |
| **S8** | Battery University, **BU-303: Confusion with Voltages** | https://batteryuniversity.com/article/bu-303-confusion-with-voltages/ | Li-ion nominal 3.60 V; some makers label 3.70 V "for marketing advantage"; both 3.6/3.7 V variants charge to 4.20 V; end of discharge 2.8–3.0 V |
| **S9** | Battery University, **BU-409: Charging Lithium-ion** | https://batteryuniversity.com/article/bu-409-charging-lithium-ion/ | 4.20 V/cell ±50 mV for cobalt-blended Li-ion; no trickle; overcharge above 4.30 V → lithium plating, CID, vent with flame |
| **S10** | Battery University, **BU-411: Charging from a USB Port** | https://batteryuniversity.com/article/bu-411-charging-from-a-usb-port/ | USB 1.0/2.0 = 5 V / 500 mA; USB 3.0 = 5 V / 900 mA |
| **S11** | Battery University, **BU-305: Building a Lithium-ion Pack** | https://batteryuniversity.com/article/bu-305-building-a-lithium-ion-pack/ | 18650 is a mature, common pack cell; protection circuits are needed; reputable makers avoid uncertified assemblers |
| **S12** | Battery University, **BU-803a: Cell Matching and Balancing** | https://batteryuniversity.com/article/bu-803a-cell-matching-and-balancing/ | Mismatch causes weak cells to be overrun in discharge and overcharged in charge; balancing and matched cells matter |
| **S13** | SunFounder, **TT Motor component documentation** | https://docs.sunfounder.com/projects/sf-components/en/latest/component_tt_motor.html | Example TT 1:48 motor: 3–6 V, 150 mA ±10 % no-load, 90/200 RPM, stall **torque** only — no stall current given |
| **S14** | Pololu, **391:1 Metal Gearmotor 20Dx46L 12V CB, item 3496** | https://www.pololu.com/product/3496 | Manufacturer spec showing **80 mA no-load vs 1.6 A stall extrapolation** at 12 V — evidence stall current is far above no-load |
| **L1** | Local project docs (secondary, not primary) | `docs/Maze_Robot_Component-v1.md`, `docs/Maze_Robot_Component-v2.md`, `docs/KIT-COMPONENTS.md`, `assignment-2/README.md` | Local assumptions, wiring map, pre-power checklist, and the observed 3–6 V / "about 2 V drop" claims that this report checks against datasheets |

**NewPing:** no primary library URL could be verified during this research (searches failed; both attempted mirrors 404). It is **software only** and does not change the HC-SR04 electrical limits, so no NewPing claim is used here. The HC-SR04 electrical source is [S5].

---

## 3. Exact component facts (with sources)

### 3.1 L298 / "L298N" driver

ST calls the IC **L298** ([S2]); the common red module is the L298N carrier of that IC family. Exact module revision and regulator jumper are **not verified** ([L1] v2 §C-03).

From the official datasheet [S1]:

- **Features:** "Operating supply voltage up to 46 V"; "Total dc current up to 4 A"; "Low saturation voltage"; "Overtemperature protection".
- **Absolute maximum ratings (Table 1):** `VS` power supply **50 V**; `VSS` logic supply **7 V**; input/enable voltage −0.3 to 7 V; **peak output current per channel**: 3 A non-repetitive (t = 100 ms), 2.5 A repetitive (80 % on / 20 % off, t_on = 10 ms), **2 A DC operation**; `Vsens` −1 to 2.3 V; `Ptot` 25 W at t_case = 75 °C; junction operating −25 to 130 °C; storage/junction −40 to 150 °C.
- **Electrical characteristics (Table 4, at VS = 42 V, VSS = 5 V, Tj = 25 °C):** `VS` operative condition **min = VIH + 2.5 V**, max 46 V; **`VSS` logic supply 4.5 / 5 / 7 V (min/typ/max)**; `VIH` input high **min 2.3 V**; `VIL` input low **max 1.5 V**; enable high min 2.3 V.
- **Voltage drop (Table 4, "VCEsat Total drop", sense pins to GND):** **3.2 V max at IL = 1 A**, and **4.9 V listed at IL = 2 A** (at IL = 1 A the table also shows 1.80 V as the minimum). The module is a **bipolar (BJT) bridge, not a regulated supply** — the output is the motor supply minus this drop, and the drop is dissipated as heat.
- Thermal resistance: Multiwatt15 `Rth j-amb` max 35 °C/W (PowerSO-20 13 °C/W on aluminium substrate) [S1, Table 2].

**Consequence:** the local claim "output voltage is roughly 2 V below supply" ([L1] v2 §C-03) is **optimistic**. At 1 A it can be up to 3.2 V; at 2 A the datasheet lists 4.9 V.

**Consequence:** with 5 V Arduino logic, the datasheet's operative minimum `VS ≥ VIH + 2.5 V` implies **VS ≥ ≈7.5 V** when the applied logic high is 5 V (even the absolute threshold gives 2.3 + 2.5 = 4.8 V). A single 18650 cell (≤4.2 V full) is therefore **outside the documented operating condition**.

### 3.2 Arduino UNO R3

From the official store page [S3]:

- **Operating Voltage 5 V**; **Input Voltage (recommended) 7–12 V**; **Input Voltage (limit) 6–20 V**; **DC Current per I/O Pin 20 mA**; **DC Current for 3.3V Pin 50 mA**; 14 digital I/O (6 PWM), 6 analog, 32 KB flash, 2 KB SRAM, 16 MHz.
- Power section: "The board can operate on an external supply from 6 to 20 volts. If supplied with less than 7V, however, the 5V pin may supply less than five volts and the board may become unstable. If using more than 12V, the voltage regulator may overheat and damage the board. The recommended range is 7 to 12 volts."
- `Vin`: "The input voltage to the Arduino board when it's using an external power source (as opposed to 5 volts from the USB connection or other regulated power source)."
- `5V`: "This pin outputs a regulated 5V from the regulator on the board. The board can be supplied with power either from the DC power jack (7 - 12V), the USB connector (5V), or the VIN pin of the board (7-12V). **Supplying voltage via the 5V or 3.3V pins bypasses the regulator, and can damage your board. We don't advise it.**"
- USB: "a resettable polyfuse that protects your computer's USB ports from shorts and overcurrent… If more than 500 mA is applied to the USB port, the fuse will automatically break the connection" [S3].
- USB standard power is **5 V / 500 mA on USB 1.0/2.0, 900 mA on USB 3.0** [S10].

The board is an ATmega328P UNO with USB and a power jack [S4]. In this project it is **powered only by laptop USB**, so its 5 V rail comes from USB through the onboard protection, not from the battery.

### 3.3 HC-SR04 sensors

From the ElecFreaks datasheet [S5]: **Working Voltage DC 5 V**, **Working Current 15 mA**, working frequency 40 kHz (the burst is 8 cycles at 40 kHz), 2 cm–4 m range, ≥10 µs TTL trigger, and "we suggest to use over 60ms measurement cycle". The datasheet also warns to connect **GND first** when powering the module.

Three sensors: `3 × 15 mA = 45 mA` at 5 V, i.e. `5 × 0.045 = 0.225 W` (arithmetic from [S5]; same figure in [L1] v2 §C-04). This is a modest load for USB, but **it is a 5 V logic load, not a motor load**.

### 3.4 Cells

- **Your cells:** 4× DoublePow ICR18650, label "3.5 V 1800 mAh", two carriers of 2 cells each (given in the question). **No manufacturer datasheet verified** — the 3.5 V figure is a vendor label, not a verified cell specification (§1).
- **Standard ICR behaviour:** Li-ion nominal is **3.60 V**, and some makers print **3.70 V** "for marketing advantage… higher voltage boosts the watt-hours on paper" [S8]. Both 3.6 V and 3.7 V cobalt-based cells use **4.20 V max charge** and roughly **2.8–3.0 V end of discharge** [S8]. "Li-ion with the traditional cathode materials of cobalt, nickel, manganese and aluminum typically charge to 4.20V/cell. The tolerance is +/–50mV/cell" [S9].
- **Example documented 18650 (not yours):** Samsung INR18650-25R: **3.6 V nominal**, min 2500 mAh, "Standard charge CCCV, 1.25A, 4.20V, 125mA cut-off", "Max. continuous discharge 20A (@ RT)", "Discharge cut-off voltage 2.5V" [S6]. Use this only to show what a real cell datasheet specifies — your 1800 mAh cell's discharge rating is **unknown**.
- **Pack rules:** "Batteries achieve the desired operating voltage by connecting several cells in series; each cell adds its voltage potential… Parallel connection attains higher capacity by adding up the total ampere-hour (Ah)" [S7]. "It is important to use the same battery type with equal voltage and capacity (Ah) and never to mix different makes and sizes. A weaker cell would cause an imbalance… a battery is only as strong as the weakest link in the chain" [S7]. "With Li-ion, the parallel strings are always made first; the completed parallel units are then placed in series" [S7]. Mismatch makes weak cells get overrun on discharge and overcharged on charge [S12]. A shorted parallel cell "drains energy from the other cells, causing a fire hazard" [S7].
- **BMS/charger:** Li-ion "cannot accept overcharge"; charge must terminate, and there is "absence of trickle or float charge at full charge" [S9]. Protection circuits are needed for 18650 packs [S11]. A 2S pack needs a **2S BMS and an 8.4 V (2 × 4.2 V) CC/CV charger**; a 5 V USB supply or a 4.2 V single-cell charger cannot charge it (deduced from [S9] + [S7]; the local docs also state this in [L1] v1 §8–9 and v2 §C-09/C-10).

### 3.5 Motors

- **Confirmed:** four DC geared motors, two paralleled per L298 channel, but **no model, rated voltage, or stall current** supplied ([L1] v1 §6, v2 §C-02; question).
- **Example only:** SunFounder TT 1:48: **3–6 V**, **150 mA ±10 % continuous no-load**, 90 RPM at 3 V, 200 RPM at 6 V, stall **torque** 0.4 kg·cm at 3 V / 0.8 kg·cm at 6 V — **no stall current listed** [S13].
- **Why stall matters:** a manufacturer motor spec lists **80 mA no-load vs 1.6 A stall extrapolation** at 12 V — roughly 20× [S14]. Sizing a driver or battery from no-load current alone is therefore invalid.
- Two parallel motors draw the **sum** of their currents: `I_channel = I_1 + I_2`; if identical, `≈ 2 × I_motor` ([L1] v1 §5.5; arithmetic). With the example TT no-load figure, a channel is ~300 mA no-load and all four ~600 mA no-load — but **stall is unknown and can be many times higher** ([S14]).

---

## 4. Candidate configurations — calculations

Assumptions for arithmetic: `V_cell,nom = 3.5 V` from your label; also shown `3.6/3.7 V` standard ICR convention [S8]. `V_cell,full = 4.20 V` **if** these are standard Li-ion [S8][S9] — **must be measured**. `C_cell = 1.8 Ah`. Energy per cell = 3.5 × 1.8 = **6.3 Wh** (or 3.6 × 1.8 = 6.48 Wh; 3.7 × 1.8 = 6.66 Wh). Total four-cell energy is the same in every layout: **25.2 Wh** (label basis) — layout changes **voltage and current capability**, not total energy.

| Config | How built | V_nom (label / 3.6 / 3.7 V) | V_full | Capacity | Energy | L298 motor supply | Motor output after drop [S1] | Arduino | Verdict |
|---|---|---:|---:|---:|---:|---|---|---|---|
| **1S4P** | Each carrier's 2 cells in parallel; carriers paralleled | 3.5 / 3.6 / 3.7 V | 4.2 V | 7.2 Ah | 25.2 Wh | **Below documented operative range**: `VS ≥ VIH+2.5 V` (≈7.5 V with 5 V logic) [S1] | 4.2 − 1.8…3.2 = **1.0–2.4 V** even at full charge [S1] | VIN needs ≥6 V, recommended 7–12 V [S3]; 4.2 V into VIN is out of spec | **Reject** |
| **2S2P** (recommended) | Each carrier = 2 cells in **series**; the two 2S carriers paralleled | 7.0 / 7.2 / 7.4 V | **8.4 V** | **3.6 Ah** | 25.2 Wh | 7.0–8.4 V, inside L298's 46 V range and above the ≈7.5 V operative floor when charged [S1] | At 1 A: 8.4 − (≤3.2) ≈ **5.2 V**; typical ~5.8–6.4 V. At 2 A: 8.4 − 4.9 ≈ **3.5 V** [S1] | USB powers Arduino; motor rail **never** into 5V/VIN [S3] | **Best** — if cells are matched |
| **4S1P** | Each carrier = 2S; carriers placed **in series** | 14.0 / 14.4 / 14.8 V | **16.8 V** | 1.8 Ah | 25.2 Wh | L298 IC can tolerate it (≤46 V) [S1], but… | 16.8 − (1.8…4.9) ≈ **11.9–15 V** — far above a 3–6 V example motor [S13] | 16.8 V is within 6–20 V **absolute** but above the 7–12 V recommended range [S3] | **Reject** (motors, and needs 4S BMS/16.8 V charger) |
| **Two separate 2S1P packs** (one carrier per channel) | Each carrier = 2S, kept isolated; one feeds each L298 channel | 7.0 / 7.2 / 7.4 V each | 8.4 V each | 1.8 Ah each | 12.6 Wh each | Each pack is in range [S1] | Similar to 2S2P per channel [S1] | Grounds must still be common for logic | **Works but not recommended**: two BMSs/chargers, and left/right voltages drift as packs discharge → asymmetric drive |
| **2S1P** (one carrier only) | One carrier = 2S; other kept as matched spare | 7.0 / 7.2 / 7.4 V | 8.4 V | 1.8 Ah | 12.6 Wh | In range [S1] | Same as 2S2P [S1] | Same | **Safe fallback** if the four cells are not matched |

### 4.1 Series vs parallel inside a carrier — why it matters here

- **Inside each 2-cell carrier:** choose **series** (2S) → ~7 V nominal, 8.4 V full. This is above the L298's documented operative floor and, after the bridge drop, lands in the example motor's 3–6 V band ([S1], [S13]). Parallel inside the carrier (1S) gives ≤4.2 V, which is **below** the L298 operative condition and leaves almost nothing for the motors ([S1]).
- **Between the two carriers:** if the four cells are genuinely matched (same model, capacity, age, state of charge), **parallel** the two 2S strings → **2S2P**. Li-ion practice is to "make the parallel strings first; the completed parallel units are then placed in series", and cells in multi-packs "must be matched" ([S7]). Paralleling doubles Ah and available current while keeping 2S voltage ([S7]).
- **If the cells are not matched** (different age/SoC/capacity — quite possible with loose carriers), **do not parallel them**. Use one 2S1P carrier and keep the other as spare; mismatch causes weak cells to be overrun and overcharged ([S7], [S12]). Measure each cell's rested voltage first.
- **Do not tap the midpoint** of a 2S string to get a lower rail: tapping a series string "creates a cell imbalance as one side… is loaded more than the other" ([S7]), and the midpoint is not a regulated 5 V.

---

## 5. Voltage and current implications

### 5.1 Over-voltage

- **Driver:** ST's absolute maximum `VS` is **50 V** and the operative upper limit **46 V**; `VSS` logic absolute max **7 V** [S1]. A 2S/4S pack is far below these, so the **driver** is not the over-voltage risk here.
- **Motors:** no confirmed rating exists. If the motors are the 3–6 V example [S13], a raw 8.4 V 2S pack is above their range; the L298 drop reduces it, but the drop is **not a regulated limit** ([S1], [L1] v1 §12.4). Verify actual motor voltage at OUT1/2 and OUT3/4 with a multimeter.
- **Cells:** charging a 4.20 V cell above 4.30 V "will plate metallic lithium on the anode… the cell might eventually vent with flame" [S9]. A **2S** pack therefore requires an **8.4 V CC/CV 2S charger**, not a 12 V supply, not a 4.2 V single-cell charger ([S9], [S7]).

### 5.2 Under-voltage

- **Driver:** `VS` must be at least `VIH + 2.5 V` to operate, and `VSS` must be 4.5–7 V [S1]. A 1S cell fails this; the bridge may not switch correctly even if the motors twitch.
- **Motors:** low voltage means low speed and less torque; a stalled motor still draws its stall current ([S14]) and can overheat the driver rather than "protecting" it.
- **Cells:** end of discharge around 2.8–3.0 V/cell [S8] (Samsung example: 2.5 V cut-off [S6]). A BMS must disconnect before cells are driven low; cell reversal in a series string under heavy load is a known failure mode [S7][S12].
- **Arduino:** below 7 V on VIN, "the 5V pin may supply less than five volts and the board may become unstable" [S3]. In your setup the Arduino is USB-powered, so this only matters if you later feed the pack into VIN.

### 5.3 Current

- Per-channel driver limit: **2 A DC absolute maximum**, 2.5 A repetitive, 3 A for 100 ms [S1]. Total device headline is 4 A [S1], but the module's heatsink/PCB thermals are unverified ([L1] v1 §5.2).
- No-load current of the example motor is 150 mA [S13], but real stall can be ~20× no-load in a documented motor [S14]. **Two stalled example-like motors could approach or exceed the 2 A DC per-channel maximum** — this is the single most important number to measure.
- Cell discharge capability is **unknown** for a DoublePow 1800 mAh cell. A documented 18650 can do 20 A [S6], but that is a high-drain example and cannot be assumed. Size BMS continuous and peak current, switch, connector, and wire gauge to the **measured stall current**, not to 45 mA sensors or a guessed motor current ([L1] v1 §8, §11; [S14]).

### 5.4 Grounds and USB

- All control grounds must be common: battery negative/BMS, L298 logic ground, sensor grounds, and the UNO's GND (the UNO GND pins are the reference for its 5 V logic [S3]). The HC-SR04 datasheet requires a 0 V Ground connection and advises connecting GND first [S5]. Without a shared reference, TRIG/ECHO and IN/ENA logic levels are meaningless.
- Keeping the laptop USB connection means the UNO is referenced to the laptop's USB ground; **join that ground to the battery negative** as well. Do not make the motor current flow through the Arduino GND pin or USB cable — USB is limited to 500 mA by the UNO polyfuse [S3], and USB 2.0 nominal is 500 mA [S10].
- Sensor budget: 45 mA [S5] plus the UNO's own draw fits comfortably within USB 500 mA [S3][S10] — **motors must never be on that rail**.

---

## 6. Is experimenting dangerous?

**Yes, if done wrong; manageable if done in a controlled sequence.** Specific hazards with sources:

1. **Wrong charger / overcharge** → lithium plating, CID operation, venting with flame [S9]. Use a genuine 8.4 V CC/CV 2S charger and a correct 2S BMS ([S9], [S7], [L1] v1 §9).
2. **Paralleling mismatched cells** → large equalisation currents, weak cell overrun/overcharge, shorted cell fire hazard [S7][S12].
3. **Short circuits / improvised packs** → "reputable battery manufacturers do not supply Li-ion cells to uncertified battery assemblers" because of inadequate protection circuits [S11]; loose cells in a metal box or pocket can short [S7].
4. **Overcurrent in the driver** → L298 absolute max 2 A DC per channel [S1]; stall current can be ~20× no-load [S14]; excessive junction temperature damages the IC (Tj operating max 130 °C, Ptot 25 W at t_case = 75 °C [S1]).
5. **Thin jumper wires in the motor path** → local docs explicitly warn they are for signals only ([L1] v1 §11, v2 §C-12).

**Safer test procedure** (consistent with the local pre-power checklist [L1] v1 §15, v2 §7): measure every cell's rested voltage and pack polarity; confirm the motor's rating and stall current; verify BMS and 8.4 V charger match 2S; use a fuse in the pack positive line; set any 5 V buck to 5 V with a multimeter before connecting electronics; join all grounds; power from a current-limited supply initially if available; test **one motor pair at a time with wheels lifted**; stop immediately if driver, cells, wires, or connectors get hot.

---

## 7. "Remaining/leftover voltage" — what it really means, and why never feed it to Arduino 5V/VIN

- **There is no usable "leftover voltage" tap.** The L298 is a pair of switches, not a regulator. Its output is the PWM-chopped motor supply minus the bridge's saturation voltage: up to **3.2 V at 1 A and 4.9 V at 2 A** ([S1], Table 4 "Total drop"). That voltage is **dissipated as heat** in the driver (25 W max package dissipation, 35 °C/W junction-ambient for Multiwatt15 [S1]). You cannot collect it from another pin.
- **A 2S pack's "extra" volts over the motor's rating are not a resource to redirect** — they are dropped across the driver as heat, or delivered to the motor as extra speed/current. The only correct way to obtain a 5 V rail is a **proper regulated 5 V converter** sized for the load, with its ground common to the system ([L1] v1 §10, v2 §C-11). In your build the Arduino already gets regulated 5 V from USB, so no converter is needed for the logic rail.
- **Never feed motor-pack voltage into Arduino `5V`:** the pin expects a **regulated 5 V** and "supplying voltage via the 5V or 3.3V pins bypasses the regulator, and can damage your board. We don't advise it" [S3]. An 8.4 V (or 16.8 V) motor rail applied there would overvoltage the ATmega328P, the USB 16U2, and every sensor on the 5 V rail.
- **Never feed motor-pack voltage into Arduino `VIN` "because it can take 6–20 V":** 6–20 V is an **absolute limit**, not a recommended operating range; recommended is **7–12 V**, and above 12 V "the voltage regulator may overheat and damage the board" [S3]. An 8.4 V 2S pack is inside the absolute limits but the motor rail is electrically noisy (PWM switching, brush noise, ground bounce); it must not be the logic supply when a clean USB 5 V rail already exists. A 16.8 V 4S pack is above the recommended range [S3].
- **Do not try to derive 5 V by tapping one cell of a 2S pack:** tapping a series string causes imbalance and reduced life [S7], and a cell's voltage (3.0–4.2 V [S8]) is neither 5 V nor regulated.
- **Common ground is mandatory but it is not a power feed:** joining battery negative to Arduino GND gives a reference for logic signals [S3][S5]; the motor current still flows only through the driver and the battery wires, not through the Arduino or USB cable (500 mA polyfuse [S3]).

---

## 8. Recommendation

1. **Inside each carrier: wire the two cells in SERIES (2S).** ~7 V nominal, 8.4 V full if standard Li-ion ([S8], [S9]; label says 3.5 V → 7.0 V nominal). This is above the L298 operative floor and gives useful motor voltage after the bridge drop ([S1]).
2. **Between carriers: parallel the two 2S strings → 2S2P (3.6 Ah)**, **only if all four cells are verified matched** in model, capacity, age, and state of charge ([S7], [S12]). Build the parallel groups first, then place them in series [S7].
3. **If the four cells are not matched, use one 2S1P carrier only** and keep the other as a spare. Half the runtime, but no imbalance risk ([S7], [S12]).
4. **Do not use 1S4P** (below L298 operative range; motors get ~1–2 V [S1]) and **do not use 4S1P** (motors see ~12–15 V, above a 3–6 V example motor [S13], and it needs a 4S BMS/16.8 V charger).
5. **Use a 2S BMS and an 8.4 V CC/CV 2S charger**, rated above measured motor stall current; no USB or 4.2 V charger ([S9], [S7], [S11]).
6. **Keep Arduino on USB 5 V only.** Join battery negative, BMS ground, L298 logic ground, sensor grounds, and UNO GND. Never put pack voltage on `5V` or `VIN`, and never tap the 2S midpoint ([S3], [S7]).
7. **Measure before finalising:** rested cell voltages, full-charge voltage, motor rated voltage and stall current, BMS continuous/peak ratings. The local docs' "about 2 V drop" should be replaced by the datasheet figures ([S1]; [L1] v2 §C-03).

---

## 9. Decision table

| Criterion | 1S4P | **2S2P (two 2S carriers in parallel)** | 4S1P (two 2S carriers in series) | Two separate 2S1P | Single 2S1P |
|---|---|---|---|---|---|
| Pack voltage (label basis) | 3.5 V nom / 4.2 V full | **7.0 V nom / 8.4 V full** | 14.0 V nom / 16.8 V full | 7.0 V nom / 8.4 V full each | 7.0 V nom / 8.4 V full |
| Capacity / energy [S7] | 7.2 Ah / 25.2 Wh | **3.6 Ah / 25.2 Wh** | 1.8 Ah / 25.2 Wh | 1.8 Ah / 12.6 Wh each | 1.8 Ah / 12.6 Wh |
| L298 `VS ≥ VIH+2.5 V` [S1] | ❌ below | ✅ when charged | ✅ (≤46 V) | ✅ | ✅ |
| Motor voltage after drop [S1] | ❌ ~1–2.4 V | ✅ ~3.5–6.4 V (load dependent) | ❌ ~12–15 V | ✅ ~3.5–6.4 V | ✅ ~3.5–6.4 V |
| Arduino USB power unaffected [S3] | ✅ | ✅ | ✅ but 16.8 V would exceed VIN recommendation if ever used | ✅ | ✅ |
| BMS / charger simplicity [S9][S11] | 1S 4.2 V | 1× 2S BMS + 8.4 V charger | needs 4S BMS + 16.8 V charger | 2× BMS + 2× charger | 1× 2S BMS + charger |
| Cell-matching requirement [S7][S12] | all 4 matched | all 4 matched | all 4 matched | each pair matched | one pair |
| **Overall** | **Reject** | **Recommended (if matched)** | **Reject** | Acceptable, more complex | **Safe fallback** |

---

## 10. What is still uncertain (do not invent specs)

- **DoublePow ICR18650 datasheet:** not found. The "3.5 V" label is unverified; 4.20 V full-charge is an assumption based on standard ICR chemistry ([S8], [S9]). Measure rested and charged voltage.
- **Motor rated voltage and stall current:** unknown. The 3–6 V / 150 mA figures are an example only [S13]. The entire driver/battery current argument depends on the real stall current ([S14]).
- **L298N module revision, 5 V regulator jumper, and thermal capability:** unverified ([L1] v1 §5, v2 §C-03). The datasheet figures are for the ST IC, not necessarily the module's sustained capability [S1].
- **BMS and charger models:** unknown; their current ratings and balancing features must be read from their datasheets ([L1] v1 §8–9).
- **Exact cell count conflict:** local docs list 10 cells, the question lists 4 ([L1] v2 §C-07). This report uses 4.
- **NewPing:** no verified primary URL; not used as a source. Electrical sensor limits come from [S5].
- **Search limitation:** the configured web search integrations returned no results or HTTP 402, and the DuckDuckGo/Bing results were unusable; all sources above were retrieved by direct URL. Claims that could not be retrieved from a primary source are explicitly marked as unverified rather than guessed.

---

## 11. Local-doc cross-check (what the existing docs get wrong or right)

- **Right:** common ground is mandatory; motors must not be powered from Arduino 5 V; 2S voltage family; 8.4 V charger; BMS must support 2S; separate motor and sensor wiring ([L1] v1 §3, §7–12, §15; v2 §4, §7).
- **Over-optimistic:** "L298 drops roughly 2 V" ([L1] v2 §C-03) — datasheet says up to 3.2 V at 1 A and lists 4.9 V at 2 A [S1].
- **Outdated:** cell count and nominal voltage ([L1] v2 §C-07 says 10 cells, 3.7 V, 1850 mAh; question says 4 cells, 3.5 V, 1800 mAh).
- **Unverified:** the examples used for motor and BMS sizing ([L1] v1 §6, §8) must be replaced with the real part numbers before final design.

---

**Bottom line:** Build **2S inside each 2-cell carrier**, then **parallel the two carriers into one 2S2P pack (7.0 V nominal / 8.4 V full, 3.6 Ah)** *only* after confirming the four cells are matched; otherwise use a single 2S1P carrier. Keep the Arduino on USB 5 V with a shared ground, use a 2S BMS and an 8.4 V CC/CV charger, and measure the motor stall current before trusting any driver or wire gauge. Never connect the motor pack to Arduino `5V` or `VIN`, and do not look for "remaining voltage" — the L298 turns it into heat [S1][S3][S7][S9].
