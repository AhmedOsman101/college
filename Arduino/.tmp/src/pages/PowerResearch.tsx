import { Navbar } from "../components/Navbar";
import { Footer } from "../components/Footer";
import "../styles/powerresearch.css";

const T = "#eaf2fb";
const D = "#9fb3c8";

function Label({ x, y, children, size = 13, fill = T, weight = 400 }: { x: number; y: number; children: string; size?: number; fill?: string; weight?: number }) {
  return <text x={x} y={y} textAnchor="middle" fontFamily="system-ui" fontSize={size} fontWeight={weight} fill={fill}>{children}</text>;
}

/* ---------------- full-car wiring: power (thick) + signals (thin) ---------------- */
function WiringDiagram() {
  return (
    <svg viewBox="0 0 1120 520" role="img" aria-label="Full car wiring diagram" style={{ width: "100%", height: "auto", display: "block" }}>
      {/* batteries */}
      <rect x="30" y="150" width="220" height="150" rx="12" fill="#2b1d12" stroke="#ffc857" strokeWidth="2" />
      <Label x={140} y={180} weight={700} fill="#ffc857">BATTERY PACK 2S2P</Label>
      <Label x={140} y={204} size={12} fill={D}>Carrier A: 2 cells SERIES</Label>
      <Label x={140} y={224} size={12} fill={D}>Carrier B: 2 cells SERIES</Label>
      <Label x={140} y={244} size={12} fill={D}>A ∥ B = 7.0V nom / 8.4V full</Label>
      <Label x={140} y={264} size={12} fill={D}>3.6 Ah · only if cells match</Label>
      <rect x="60" y="278" width="70" height="14" rx="3" fill="#475569" /><rect x="150" y="278" width="70" height="14" rx="3" fill="#475569" />
      <Label x={95} y={289} size={10}>CELL</Label><Label x={185} y={289} size={10}>CELL</Label>

      <rect x="300" y="165" width="110" height="120" rx="10" fill="#122a35" stroke="#7aa7ff" strokeWidth="2" />
      <Label x={355} y={195} weight={700} fill="#7aa7ff">2S BMS</Label>
      <Label x={355} y={220} size={11} fill={D}>+8.4V charger</Label>
      <Label x={355} y={242} size={11} fill={D}>balance + cut-off</Label>
      <Label x={355} y={264} size={11} fill={D}>B− · P− · fuse</Label>

      {/* power path */}
      <path d="M250 200 H300" stroke="#ff6b6b" strokeWidth="5" markerEnd="url(#pwr)" />
      <path d="M250 260 H300" stroke="#94a3b8" strokeWidth="5" markerEnd="url(#pwr)" />
      <Label x={275} y={190} size={11} fill="#fca5a5">B+</Label>
      <Label x={275} y={278} size={11} fill={D}>B−</Label>
      <path d="M410 200 H470" stroke="#ff6b6b" strokeWidth="5" markerEnd="url(#pwr)" />
      <Label x={440} y={190} size={11} fill="#fca5a5">+ via fuse</Label>
      <Label x={440} y={212} size={11} fill="#fca5a5">+ switch</Label>
      <path d="M410 260 H470" stroke="#94a3b8" strokeWidth="5" markerEnd="url(#pwr)" />

      {/* L298N */}
      <rect x="470" y="130" width="230" height="210" rx="12" fill="#1c1410" stroke="#ff6b6b" strokeWidth="2" />
      <Label x={585} y={162} weight={700} fill="#fca5a5">L298N H-BRIDGE</Label>
      <Label x={585} y={184} size={12} fill={D}>VS ← pack +</Label>
      <Label x={585} y={204} size={12} fill={D}>GND ← pack − (common)</Label>
      <Label x={585} y={230} size={12} fill={D}>OUT1/OUT2 → LEFT motors ∥</Label>
      <Label x={585} y={252} size={12} fill={D}>OUT3/OUT4 → RIGHT motors ∥</Label>
      <Label x={585} y={278} size={12} fill="#ffc857">drops 1.8–3.2V @1A → heat</Label>
      <Label x={585} y={298} size={12} fill={D}>max 2A DC / channel</Label>
      <Label x={585} y={322} size={11} fill={D}>IN1 IN2 ENA · IN3 IN4 ENB ↓</Label>

      {/* motors */}
      <rect x="800" y="70" width="290" height="110" rx="12" fill="#122a35" stroke="#69db7c" strokeWidth="2" />
      <Label x={945} y={100} weight={700} fill="#69db7c">LEFT SIDE — 2 MOTORS ∥</Label>
      <Label x={945} y={126} size={12} fill={D}>front-left + rear-left wheels</Label>
      <Label x={945} y={148} size={12} fill={D}>both wires twisted pair</Label>
      <rect x="800" y="270" width="290" height="110" rx="12" fill="#122a35" stroke="#69db7c" strokeWidth="2" />
      <Label x={945} y={300} weight={700} fill="#69db7c">RIGHT SIDE — 2 MOTORS ∥</Label>
      <Label x={945} y={326} size={12} fill={D}>front-right + rear-right wheels</Label>
      <Label x={945} y={348} size={12} fill={D}>both wires twisted pair</Label>
      <path d="M700 165 H760 V110 H800" stroke="#69db7c" strokeWidth="4" markerEnd="url(#pwr)" fill="none" />
      <path d="M700 210 H760 V150 H800" stroke="#69db7c" strokeWidth="4" markerEnd="url(#pwr)" fill="none" />
      <path d="M700 250 H760 V310 H800" stroke="#69db7c" strokeWidth="4" markerEnd="url(#pwr)" fill="none" />
      <path d="M700 295 H760 V350 H800" stroke="#69db7c" strokeWidth="4" markerEnd="url(#pwr)" fill="none" />

      {/* Arduino + USB + sensors */}
      <rect x="470" y="385" width="230" height="95" rx="12" fill="#0e2a22" stroke="#39d3b0" strokeWidth="2" />
      <Label x={585} y={412} weight={700} fill="#39d3b0">ARDUINO UNO R3</Label>
      <Label x={585} y={434} size={12} fill={D}>USB 5V from laptop ONLY</Label>
      <Label x={585} y={456} size={12} fill={D}>sensors on its 5V rail</Label>
      <path d="M470 250 V410 H470" stroke="#94a3b8" strokeWidth="3" strokeDasharray="7 5" />
      <Label x={430} y={345} size={11} fill={D}>★ single common GND</Label>
      <Label x={430} y={363} size={11} fill={D}>battery − joins Arduino GND</Label>

      <rect x="800" y="385" width="290" height="95" rx="12" fill="#2b2415" stroke="#ffc857" strokeWidth="2" />
      <Label x={945} y={412} weight={700} fill="#ffc857">3 × HC-SR04 → A0–A5</Label>
      <Label x={945} y={434} size={12} fill={D}>5V + GND from Arduino</Label>
      <Label x={945} y={456} size={12} fill={D}>45 mA total — never motors</Label>
      <path d="M700 430 H800" stroke="#ffc857" strokeWidth="2.5" markerEnd="url(#pwr)" />

      <path d="M585 340 V385" stroke="#7aa7ff" strokeWidth="2.5" markerEnd="url(#pwr)" />
      <Label x={600} y={368} size={11} fill="#7aa7ff">IN1=5 IN2=6 ENA=3 · IN3=9 IN4=10 ENB=11</Label>

      <defs>
        <marker id="pwr" markerUnits="userSpaceOnUse" markerWidth="12" markerHeight="12" refX="10" refY="6" orient="auto"><path d="M0 0 L12 6 L0 12 z" fill="#eaf2fb" /></marker>
      </defs>
      <Label x={560} y={505} size={12} fill={D}>thick red/black = motor power (short, fat wire) · dashed = common ground · thin = signals only</Label>
    </svg>
  );
}

/* ---------------- chassis top + side view ---------------- */
function ChassisDiagram() {
  return (
    <svg viewBox="0 0 1120 430" role="img" aria-label="Chassis layout top and side view" style={{ width: "100%", height: "auto", display: "block" }}>
      <Label x={280} y={16} weight={700} fill="#ffc857">TOP VIEW — where everything sits</Label>
      {/* wheels */}
      {([[60, 90], [60, 300], [430, 90], [430, 300]] as [number, number][]).map(([x, y], i) => (
        <g key={i}>
          <rect x={x} y={y} width="34" height="86" rx="10" fill="#334155" stroke="#94a3b8" strokeWidth="2" />
          <circle cx={x + 17} cy={y + 43} r="10" fill="#64748b" />
        </g>
      ))}
      <Label x={77} y={205} size={11} fill={D}>FL</Label><Label x={447} y={205} size={11} fill={D}>FR</Label>
      <Label x={77} y={395} size={11} fill={D}>RL</Label><Label x={447} y={395} size={11} fill={D}>RR</Label>
      {/* motors inside, shafts out to wheels */}
      <rect x="120" y="105" width="26" height="56" rx="6" fill="#1e3a4c" stroke="#69db7c" strokeWidth="2" /><path d="M94 133 H120" stroke="#eaf2fb" strokeWidth="4" />
      <rect x="120" y="315" width="26" height="56" rx="6" fill="#1e3a4c" stroke="#69db7c" strokeWidth="2" /><path d="M94 343 H120" stroke="#eaf2fb" strokeWidth="4" />
      <rect x="414" y="105" width="26" height="56" rx="6" fill="#1e3a4c" stroke="#69db7c" strokeWidth="2" /><path d="M440 133 H464" stroke="#eaf2fb" strokeWidth="4" />
      <rect x="414" y="315" width="26" height="56" rx="6" fill="#1e3a4c" stroke="#69db7c" strokeWidth="2" /><path d="M440 343 H464" stroke="#eaf2fb" strokeWidth="4" />
      <Label x={133} y={245} size={10} fill="#69db7c">ML</Label><Label x={427} y={245} size={10} fill="#69db7c">MR</Label>
      {/* chassis plate */}
      <rect x="110" y="70" width="340" height="340" rx="14" fill="none" stroke="#ffc857" strokeWidth="3" strokeDasharray="10 6" />
      <Label x={280} y={400} size={12} fill="#ffc857">chassis plate (motors bolt UNDER / INSIDE it)</Label>
      {/* electronics */}
      <rect x="200" y="180" width="160" height="80" rx="10" fill="#0e2a22" stroke="#39d3b0" strokeWidth="2" />
      <Label x={280} y={212} weight={700} fill="#39d3b0" size={13}>ARDUINO</Label><Label x={280} y={234} size={11} fill={D}>USB at rear</Label>
      <rect x="200" y="285" width="160" height="62" rx="10" fill="#1c1410" stroke="#ff6b6b" strokeWidth="2" />
      <Label x={280} y={312} weight={700} fill="#fca5a5" size={13}>L298N</Label><Label x={280} y={332} size={11} fill={D}>cables short</Label>
      <rect x="170" y="85" width="220" height="52" rx="10" fill="#2b1d12" stroke="#ffc857" strokeWidth="2" />
      <Label x={280} y={108} weight={700} fill="#ffc857" size={13}>2× 18650 carriers</Label><Label x={280} y={128} size={11} fill={D}>low, centred = balance</Label>
      {/* front sensors */}
      <rect x="150" y="38" width="46" height="22" rx="4" fill="#7aa7ff" /><Label x={173} y={53} size={10} fill="#08111a" weight={700}>L</Label>
      <rect x="257" y="38" width="46" height="22" rx="4" fill="#7aa7ff" /><Label x={280} y={53} size={10} fill="#08111a" weight={700}>F</Label>
      <rect x="364" y="38" width="46" height="22" rx="4" fill="#7aa7ff" /><Label x={387} y={53} size={10} fill="#08111a" weight={700}>R</Label>
      <Label x={280} y={34} size={11} fill="#7aa7ff">FRONT ↑ · A0/A1 · A2/A3 · A4/A5</Label>

      <Label x={790} y={28} weight={700} fill="#ffc857">SIDE VIEW — stack height</Label>
      <line x1="600" y1="330" x2="1020" y2="330" stroke="#64748b" strokeWidth="2" />
      <rect x="640" y="150" width="340" height="16" rx="4" fill="#ffc857" />
      <Label x={810} y={142} size={12} fill="#ffc857">chassis plate</Label>
      <rect x="670" y="166" width="90" height="42" rx="8" fill="#1e3a4c" stroke="#69db7c" strokeWidth="2" /><Label x={715} y={192} size={11} fill={D}>MOTOR</Label>
      <path d="M715 208 V230" stroke="#eaf2fb" strokeWidth="6" /><circle cx="715" cy="280" r="50" fill="#334155" stroke="#94a3b8" strokeWidth="2" /><circle cx="715" cy="280" r="14" fill="#64748b" />
      <rect x="850" y="118" width="110" height="32" rx="6" fill="#2b1d12" stroke="#ffc857" strokeWidth="2" /><Label x={905} y={139} size={11} fill="#ffc857">BATTERIES</Label>
      <Label x={905} y={185} size={11} fill={D}>keep low + centred</Label>
      <Label x={810} y={395} size={12} fill={D}>wheels touch ground · motors bolt to plate · batteries must not touch ground</Label>
      <Label x={810} y={415} size={12} fill={D}>wire routing: motors → L298N short runs along each side</Label>
    </svg>
  );
}

/* ---- your exact 2-cell holders: cells sit opposite, so each holder is 2S ---- */
function Holder({ x, y, title }: { x: number; y: number; title: string }) {
  const w = 360;
  const h = 138;
  return (
    <g>
      <rect x={x} y={y} width={w} height={h} rx="12" fill="#111a24" stroke="#94a3b8" strokeWidth="2" />
      <line x1={x} y1={y + h / 2} x2={x + w} y2={y + h / 2} stroke="#94a3b8" strokeWidth="2" />
      <Label x={x + w / 2} y={y + h / 2 - 14} size={13} fill={D}>CELL 1</Label>
      <Label x={x + w / 2} y={y + h / 2 + 38} size={13} fill={D}>CELL 2</Label>
      <Label x={x + w / 2} y={y - 12} size={13} weight={700} fill="#ffc857">{title}</Label>
      {/* terminal polarities exactly as in your photo; labels sit above the dots so bus wires never strike them */}
      <circle cx={x} cy={y + 34} r="8" fill="#ff6b6b" /><Label x={x} y={y + 16} size={18} weight={700} fill="#fca5a5">+</Label>
      <circle cx={x + w} cy={y + 34} r="8" fill="#94a3b8" /><Label x={x + w} y={y + 16} size={18} weight={700} fill={T}>−</Label>
      <circle cx={x} cy={y + h - 34} r="8" fill="#94a3b8" /><Label x={x} y={y + h - 52} size={18} weight={700} fill={T}>−</Label>
      <circle cx={x + w} cy={y + h - 34} r="8" fill="#ff6b6b" /><Label x={x + w} y={y + h - 52} size={18} weight={700} fill="#fca5a5">+</Label>
      {/* series bridge on the right: cell1 − joins cell2 + */}
      <path d={`M${x + w} ${y + 34} H${x + w + 26} V${y + h - 34} H${x + w}`} stroke="#ff6b6b" strokeWidth="6" fill="none" />
    </g>
  );
}

function BatteryHolders() {
  return (
    <svg viewBox="0 0 1120 440" role="img" aria-label="Wiring for the two 2-cell holders shown in the photo" style={{ width: "100%", height: "auto", display: "block" }}>
      <Holder x={120} y={46} title="HOLDER A — make it 2S" />
      <Holder x={120} y={246} title="HOLDER B — make it 2S" />

      {/* series-link callout */}
      <rect x="512" y="58" width="236" height="66" rx="10" fill="#2b171b" stroke="#ff6b6b" strokeWidth="2" />
      <Label x={630} y={84} size={13} weight={700} fill="#fca5a5">RED LINK = SERIES</Label>
      <Label x={630} y={106} size={12} fill={D}>right side: top-cell − → bottom-cell +</Label>
      <path d="M506 65 H512" stroke="#ff6b6b" strokeWidth="3" />

      {/* outputs: left column is pack + (top cell +) and pack − (bottom cell −) */}
      <path d="M120 80 H44 V28 H856" stroke="#ff6b6b" strokeWidth="5" fill="none" markerEnd="url(#pwr2)" />
      <path d="M120 154 H44 V230 H856" stroke="#94a3b8" strokeWidth="5" fill="none" markerEnd="url(#pwr2)" />
      <path d="M120 280 H44 V340 H856" stroke="#ff6b6b" strokeWidth="5" fill="none" markerEnd="url(#pwr2)" />
      <path d="M120 354 H44 V412 H856" stroke="#94a3b8" strokeWidth="5" fill="none" markerEnd="url(#pwr2)" />
      <Label x={70} y={20} size={12} fill="#fca5a5">+ bus</Label>
      <Label x={70} y={425} size={12} fill={D}>− bus</Label>

      <rect x="856" y="120" width="210" height="170" rx="12" fill="#122a35" stroke="#7aa7ff" strokeWidth="2" />
      <Label x={961} y={152} size={16} weight={700} fill="#7aa7ff">2S BMS</Label>
      <Label x={961} y={180} size={13} fill={D}>B+ ← + bus (both holders)</Label>
      <Label x={961} y={204} size={13} fill={D}>B− ← − bus (both holders)</Label>
      <Label x={961} y={232} size={13} fill="#ffc857">→ P+ via fuse/switch</Label>
      <Label x={961} y={256} size={13} fill={D}>→ L298N VS / GND</Label>
      <Label x={961} y={280} size={12} fill={D}>8.4V CC/CV charger only</Label>

      <defs>
        <marker id="pwr2" markerUnits="userSpaceOnUse" markerWidth="12" markerHeight="12" refX="10" refY="6" orient="auto"><path d="M0 0 L12 6 L0 12 z" fill="#eaf2fb" /></marker>
      </defs>

      <Label x={630} y={205} size={12} fill="#fca5a5">⚠ DO NOT tap the red series link — it is the middle of the pack,</Label>
      <Label x={630} y={225} size={12} fill="#fca5a5">not a spare output. Using it unbalances the cells.</Label>
      <Label x={630} y={430} size={12} fill={D}>result: 2S ∥ 2S = 2S2P · 7.0V nominal · 8.4V full · 3.6Ah</Label>
    </svg>
  );
}

export function PowerResearch() {
  return (
    <div className="powerresearch">
      <Navbar current="power" />
      <main>
        <header className="hero">
          <h1>Power + wiring summary: how to wire the whole car</h1>
          <p>Short version of the research, plus the actual wiring/chassis pictures. Full cited report stays in <a href="/docs/BATTERY_MOTOR_POWER_RESEARCH.md">docs/BATTERY_MOTOR_POWER_RESEARCH.md</a>.</p>
          <span className="tag">2S2P IF MATCHED</span><span className="tag">USB FOR ARDUINO ONLY</span><span className="tag">COMMON GND</span>
        </header>

        <div className="verdict">
          <b>Wire it like this:</b> each carrier <b>series (2S)</b> → both carriers <b>parallel (2S2P)</b> → 2S BMS → fuse/switch → L298N <code>VS</code>. Left motor pair ∥ on OUT1/2, right pair ∥ on OUT3/4. Arduino stays on <b>laptop USB 5V</b>; join only its <b>GND</b> to battery −. Pack voltage never touches Arduino <code>5V</code>/<code>VIN</code>.
        </div>

        <div className="quick">
          <div><b>7.0V nom</b><span>8.4V full charge</span></div>
          <div><b>3.6Ah</b><span>2S2P total energy 25.2Wh</span></div>
          <div><b>2A / ch</b><span>L298 hard DC limit</span></div>
          <div><b>45mA</b><span>3 sensors on USB 5V</span></div>
          <div><b>~5–6V</b><span>motors after L298 drop @1A</span></div>
        </div>

        <section className="block2">
          <h2>1 · Full wiring diagram</h2>
          <p className="sub">Follow the thick wires for power. Thin/dashed wires carry signals and the shared ground reference — motor current never flows through the Arduino or USB cable.</p>
          <WiringDiagram />
          <h3 style={{ marginTop: 22 }}>Your exact holders — battery wiring, cell by cell</h3>
          <p className="sub">
            In your photo each holder has the two cells pointing in <b>opposite directions</b> (top cell <code>+</code> left / <code>−</code> right,
            bottom cell flipped). That is a series-style holder: bridge the <b>right-hand pair</b> (top-cell <code>−</code> → bottom-cell <code>+</code>) with one short red wire.
            The free left terminals become that holder's output: top-left <code>+</code> and bottom-left <code>−</code>. Do the same on holder B, then tie both holders' <code>+</code> together and both <code>−</code> together into the 2S BMS.
          </p>
          <BatteryHolders />
          <div className="cols2">
            <div className="card2">
              <h3>Why series inside, parallel between</h3>
              <ul>
                <li><b>Series (2S) per holder:</b> voltages add → ~7.0V nominal / 8.4V full. One cell alone (3.5–4.2V) is below the L298's documented operative supply (≈7.5V with 5V logic) — motors would see only ~1–2V and crawl/stall.</li>
                <li><b>Parallel between holders (2S2P):</b> voltage stays 7–8.4V, capacity doubles → 3.6Ah, more runtime and current headroom. Total energy is the same 25.2Wh either way — layout chooses voltage vs capacity.</li>
                <li><b>Not 4S:</b> stacking both holders in series gives 14–16.8V — motors/example 3–6V motors would get ~12–15V. Not 1S: see above.</li>
              </ul>
            </div>
            <div className="card2 danger">
              <h3>Before you bridge anything — verify</h3>
              <ul>
                <li>Some holders come <b>factory-wired in series inside</b>. With cells out, check continuity between the right-hand terminals: if they already connect, do <b>not</b> add the red link (short circuit).</li>
                <li>With both cells in, meter across the left <code>+</code> to <code>−</code>: expect ~7–8.4V. ~3.7V or ~0V = stop, wiring is wrong.</li>
                <li>Only parallel holders A+B if all 4 cells are matched (same model, similar rested voltage, charged to same level). Otherwise run holder A only (2S1P) and keep B as spare.</li>
                <li>Rested voltages before paralleling: measure each cell individually first.</li>
              </ul>
            </div>
          </div>
        </section>

        <section className="block2">
          <h2>2 · Chassis: where parts sit on the motors</h2>
          <p className="sub">Motors bolt to the underside/inside edges of the plate, shafts pointing out to one wheel each. Keep batteries low and centred, sensors on the front bar, USB reachable at the rear.</p>
          <ChassisDiagram />
        </section>

        <section className="block2">
          <h2>3 · Every wire you need (cut list)</h2>
          <div className="table-scroll">
            <table>
              <thead><tr><th>From</th><th>To</th><th>Wire</th><th>Notes</th></tr></thead>
              <tbody>
                <tr><td>Carrier A + / B +<br />Carrier A − / B −</td><td>2S BMS (B+ / B−)</td><td>18–20 AWG silicone, red/black</td><td>Cells <b>series</b> in each carrier, match rested voltages first; parallel carriers only if matched</td></tr>
                <tr><td>BMS P+ output</td><td>Fuse → switch → L298N <code>VS</code></td><td>18–20 AWG silicone, red</td><td>Fuse sized above stall, below wire limit; switch on positive leg</td></tr>
                <tr><td>BMS P− output</td><td>L298N <code>GND</code> ★</td><td>18–20 AWG silicone, black</td><td>★ star ground: also to Arduino GND (signal ref only)</td></tr>
                <tr><td>L298N OUT1/OUT2</td><td>Front-left + rear-left motors ∥</td><td>20–22 AWG twisted pair ×2</td><td>Keep short along left side; never thin jumper wire</td></tr>
                <tr><td>L298N OUT3/OUT4</td><td>Front-right + rear-right motors ∥</td><td>20–22 AWG twisted pair ×2</td><td>Keep short along right side</td></tr>
                <tr><td>Arduino D3/D5/D6</td><td>L298N ENA/IN1/IN2</td><td>dupont jumper (signal)</td><td>Left channel; remove ENA jumper, PWM needs D3</td></tr>
                <tr><td>Arduino D9/D10/D11</td><td>L298N IN3/IN4/ENB</td><td>dupont jumper (signal)</td><td>Right channel; remove ENB jumper</td></tr>
                <tr><td>Arduino 5V + GND</td><td>3× HC-SR04 VCC/GND</td><td>dupont jumper</td><td>45mA total, fine on USB; GND first per datasheet</td></tr>
                <tr><td>A0/A1 · A2/A3 · A4/A5</td><td>Left · Front · Right trig/echo</td><td>dupont jumper (signal)</td><td>Ping sequentially in sketch, ≥30ms apart</td></tr>
                <tr><td>Laptop USB</td><td>Arduino USB</td><td>USB cable</td><td><b>Logic power only.</b> 500mA polyfuse — motors never on this rail</td></tr>
                <tr><td>Charger</td><td>2S BMS charge port</td><td>8.4V CC/CV 2S charger</td><td>Never 12V / 5V USB / 4.2V single-cell charger</td></tr>
              </tbody>
            </table>
          </div>
          <p className="sub">Extras to buy/fit: 2S BMS rated above measured stall current · inline fuse + holder · rocker switch · XT60/JST or screw terminals for pack leads · heat-shrink · zip ties / velcro straps for carriers · spare 18AWG red+black silicone wire (cut to route + 10cm service loop per run, measure on your chassis).</p>
        </section>

        <section className="block2">
          <h2>4 · Why this config — decision in 10 seconds</h2>
          <div className="table-scroll">
            <table>
              <thead><tr><th>Config</th><th>Voltage</th><th>Motors get</th><th>Verdict</th></tr></thead>
              <tbody>
                <tr><td>1S4P (all parallel)</td><td>3.5V nom / 4.2V full</td><td>~1–2.4V — below L298 operative floor (VS ≥ VIH+2.5V ≈7.5V)</td><td><b className="no">REJECT</b></td></tr>
                <tr><td><b>2S2P (series in carrier, carriers parallel)</b></td><td><b>7.0V nom / 8.4V full, 3.6Ah</b></td><td>~3.5–6.4V depending on load</td><td><b className="yes">USE — if cells matched</b></td></tr>
                <tr><td>4S1P (carriers in series)</td><td>14V nom / 16.8V full</td><td>~12–15V — cooks 3–6V example motors</td><td><b className="no">REJECT</b></td></tr>
                <tr><td>Single 2S1P carrier</td><td>7.0V nom / 8.4V full, 1.8Ah</td><td>Same as 2S2P, half runtime</td><td><b className="yes">SAFE FALLBACK</b> if unmatched</td></tr>
              </tbody>
            </table>
          </div>
          <p className="sub">“Leftover voltage” is a myth: the L298 is a switch pair, not a regulator. The pack voltage it does not deliver (1.8V typ – 3.2V max @1A, 4.9V @2A) becomes <b>heat in the chip</b>. There is no spare tap to harvest — and tapping a 2S midpoint unbalances the pack.</p>
        </section>

        <section className="block2">
          <h2>5 · Danger rules + first-power sequence</h2>
          <div className="cols2">
            <div className="card2 danger">
              <h3>Never</h3>
              <ul>
                <li>Pack → Arduino <code>5V</code> (bypasses regulator, fries board — Arduino official warning)</li>
                <li>Pack → <code>VIN</code> as logic supply while USB exists (7–12V recommended; 16.8V overheats regulator)</li>
                <li>Parallel mismatched/uneven cells · tap 2S midpoint · charge 2S with wrong charger</li>
                <li>Thin dupont jumpers in motor-power path · run motors stalled against the 2A/ch limit</li>
              </ul>
            </div>
            <div className="card2">
              <h3>Bench sequence</h3>
              <ol>
                <li>Measure each cell rested voltage — match or use 2S1P only</li>
                <li>Continuity-check every wire before plugging anything in</li>
                <li>Power Arduino by USB alone → sensors read sane distances</li>
                <li>Connect pack → BMS → L298N, wheels lifted, one side at a time</li>
                <li>Feel driver/cells/wires after 10s run — hot = stop, find stall/current cause</li>
                <li>Only then put weight on wheels and tune <code>TURN_MS</code> in the sketch</li>
              </ol>
            </div>
          </div>
          <p className="sub">Unknowns that still need a multimeter: real motor stall current (can be ~20× no-load), DoublePow discharge rating (label “3.5V” is atypical for ICR — standard is 3.6/3.7V nom, 4.2V full), BMS rating. Measure stall before choosing fuse/BMS size.</p>
        </section>

        <p className="sources">
          Sources: ST L298 datasheet DS0218 Rev5 · Arduino UNO Rev3 official specs · HC-SR04 datasheet (ElecFreaks/SparkFun) · Battery University BU-302/303/409/803a · Samsung INR18650-25R spec (example cell). Full citations + calculations: <a href="/docs/BATTERY_MOTOR_POWER_RESEARCH.md">BATTERY_MOTOR_POWER_RESEARCH.md</a>
        </p>

        <Footer>
          Full research: <a href="/docs/BATTERY_MOTOR_POWER_RESEARCH.md">BATTERY_MOTOR_POWER_RESEARCH.md</a> · Sketch:{" "}
          <a href="/assignment-2/assignment-2.ino">assignment-2.ino</a> · Setup: <a href="/assignment-2/README.md">README.md</a>
        </Footer>
      </main>
    </div>
  );
}

export default PowerResearch;
