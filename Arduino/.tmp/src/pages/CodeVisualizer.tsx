import { useEffect, useMemo, useRef, useState, type ReactNode } from "react";
import { Navbar } from "../components/Navbar";
import { LINES, NOTES, SCENARIOS } from "../lib/codeData";
import { buildTrace, type Vars } from "../lib/codeTrace";
import "../styles/codevisualizer.css";

const TAGS = [
  "wiring",
  "settings",
  "state",
  "helpers",
  "setup",
  "maneuver",
  "sense",
  "decide",
  "pid",
  "log",
  "comment",
  "header",
  "blank",
];

type Note = { txt: string; tag: string };

const NOTE_MAP: Record<number, Note> = {};
for (const note of NOTES) {
  for (let n = note.a; n <= note.b; n++) NOTE_MAP[n] = { txt: note.txt, tag: note.tag };
}

function noteFor(n: number): Note {
  return (
    NOTE_MAP[n] ??
    (LINES[n - 1]?.trim() === ""
      ? { txt: "Blank line — separates related pieces of the sketch so it is easier to read. Arduino ignores it.", tag: "blank" }
      : { txt: "Comment — explains the code nearby. Arduino ignores comments when running the sketch.", tag: "comment" })
  );
}

const countTag = (tag: string) => Object.values(NOTE_MAP).filter((n) => n.tag === tag).length;

const TOKEN =
  /(\/\/[^\n]*)|('(?:[^'\\]|\\.)*')|\b(const|int|long|float|bool|void|if|else|return|for|while|enum|true|false|HIGH|LOW|OUTPUT|A0|A1|A2|A3|A4|A5)\b|\b(\d+(?:\.\d+)?)\b|([A-Za-z_]\w*)(?=\s*\()/g;

function highlight(code: string): ReactNode {
  const out: ReactNode[] = [];
  let last = 0;
  let match: RegExpExecArray | null;
  TOKEN.lastIndex = 0;
  while ((match = TOKEN.exec(code))) {
    if (match.index > last) out.push(code.slice(last, match.index));
    const cls = match[1]
      ? "com"
      : match[2]
        ? "str"
        : match[3]
          ? "kw"
          : match[4]
            ? "num"
            : "fn";
    out.push(
      <span className={cls} key={match.index}>
        {match[0]}
      </span>,
    );
    last = match.index + match[0].length;
  }
  if (last < code.length) out.push(code.slice(last));
  return out;
}

function VarChips({ vars }: { vars: Vars }) {
  return (
    <>
      {Object.entries(vars).map(([key, value]) => (
        <span className="var" key={key}>
          {key}: {String(value)}
        </span>
      ))}
    </>
  );
}

export function CodeVisualizer() {
  const [selected, setSelected] = useState(1);
  const [active, setActive] = useState<Record<string, boolean>>(() =>
    Object.fromEntries(TAGS.map((tag) => [tag, true])),
  );
  const [scenarioIndex, setScenarioIndex] = useState(0);
  const [stepIndex, setStepIndex] = useState(0);
  const [playing, setPlaying] = useState(false);
  const [jumpValue, setJumpValue] = useState("");
  const codeScrollRef = useRef<HTMLDivElement>(null);

  const scenario = SCENARIOS[scenarioIndex] ?? SCENARIOS[0]!;
  const steps = useMemo(() => buildTrace(scenario), [scenario]);
  const shownCount = TAGS.reduce(
    (sum, tag) => sum + (active[tag] ? countTag(tag) : 0),
    0,
  );

  function selectLine(n: number, scroll = false) {
    const clamped = Math.max(1, Math.min(LINES.length, n || 1));
    setSelected(clamped);
    if (scroll) {
      codeScrollRef.current
        ?.querySelector(`[data-n="${clamped}"]`)
        ?.scrollIntoView({ block: "center" });
    }
  }

  function loadScenario(index: number) {
    setPlaying(false);
    setScenarioIndex(index);
    setStepIndex(0);
  }

  useEffect(() => {
    if (!playing) return;
    const timer = setInterval(() => {
      setStepIndex((i) => {
        if (i >= steps.length - 1) {
          setPlaying(false);
          return i;
        }
        const next = i + 1;
        const nextStep = steps[next];
        if (nextStep) selectLine(nextStep.line, true);
        return next;
      });
    }, 900);
    return () => clearInterval(timer);
  }, [playing, steps]);

  useEffect(() => {
    const onKey = (e: KeyboardEvent) => {
      if ((e.target as HTMLElement)?.tagName === "INPUT") return;
      if (e.key === "ArrowDown") {
        e.preventDefault();
        selectLine(selected + 1, true);
      }
      if (e.key === "ArrowUp") {
        e.preventDefault();
        selectLine(selected - 1, true);
      }
    };
    window.addEventListener("keydown", onKey);
    return () => window.removeEventListener("keydown", onKey);
  }, [selected]);

  useEffect(() => {
    if (location.search.includes("scroll=source")) {
      document.getElementById("source")?.scrollIntoView();
    }
  }, []);

  const selectedNote = noteFor(selected);

  return (
    <div className="codevisualizer">
      <header className="top">
        <div className="brand">MAZE ROBOT / CODE MAP</div>
        <Navbar current="code" />
      </header>

      <main>
        <div className="hero">
          <h1>assignment-2.ino, decoded line by line</h1>
          <p>
            Start with the big picture, then step through a real situation, then click any line in the
            full 189-line sketch. Every line has a plain-English note. Nothing is skipped — comments,
            blank lines, constants, helpers, decisions and the PID math all get a note.
          </p>
          <p>
            <b>Version note:</b> the source walked through below is the previous version of the
            sketch, kept so the line-by-line notes stay attached to the lines they explain. The
            current hardened sketch (front-wall confirmation while stopped, single-wall following
            past openings, creep speed while passing a left opening, junction count 12) lives at{" "}
            <a href="../../assignment-2/assignment-2.ino">assignment-2/assignment-2.ino</a> — same
            SENSE → DECIDE → STEER → MOVE shape, different constants and decision details.
          </p>
          <p>
            <b>How to use this page:</b> pick a scenario in <i>Step through one loop</i> and press
            <i>Next</i>. Then scroll to <i>The full source</i> and click a line to see what it does.
            Up/Down arrow keys move through the source.
          </p>
        </div>

        <section className="block">
          <h2>1. The whole algorithm in four boxes</h2>
          <div className="grid cards4">
            <div className="card">
              <span className="num">01 / SENSE</span>
              <b>Shout, listen, remember</b>
              <small>
                Lines 136–150. Ping front, left, right one at a time. Convert "no echo" to 100 cm.
                Decide which sides are open or blocked. Count how many loops in a row the left side was open.
              </small>
            </div>
            <div className="card">
              <span className="num">02 / DECIDE</span>
              <b>Left-Hand Rule first</b>
              <small>
                Lines 153–171. A wall ahead or a vanished left wall wins over the steering maths.
                While settling after a turn, decisions are skipped on purpose.
              </small>
            </div>
            <div className="card">
              <span className="num">03 / STEER</span>
              <b>PD keeps you off the wall</b>
              <small>
                Lines 174–182. error = left − right. P reacts now, D reacts to how fast the error is
                changing, I is switched off (Ki = 0). One number splits the two wheel speeds.
              </small>
            </div>
            <div className="card">
              <span className="num">04 / MOVE</span>
              <b>Drive or run a timed maneuver</b>
              <small>
                Lines 112–133 and 65–79. A pivot, reverse or 180° turn runs on a timer. Direction
                pins pick forward/backward; PWM pins pick speed.
              </small>
            </div>
          </div>

          <div className="panel" style={{ marginTop: 16 }}>
            <svg viewBox="0 0 940 250" role="img" aria-label="Loop flow: sense, decide, steer, move, repeat">
              <defs>
                <marker id="ar" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
                  <path d="M0 0 L10 5 L0 10 z" fill="#39d3b0" />
                </marker>
              </defs>
              <g fontFamily="system-ui" fontSize="13" fill="#eaf2fb">
                <rect x="20" y="70" width="170" height="72" rx="10" fill="#122a35" stroke="#7aa7ff" />
                <text x="105" y="99" textAnchor="middle" fill="#7aa7ff" fontWeight="700">SENSE</text>
                <text x="105" y="121" textAnchor="middle" fontSize="11">3 pings + open/blocked</text>
                <rect x="250" y="70" width="170" height="72" rx="10" fill="#2b2415" stroke="#ffc857" />
                <text x="335" y="99" textAnchor="middle" fill="#ffc857" fontWeight="700">DECIDE</text>
                <text x="335" y="121" textAnchor="middle" fontSize="11">LHR rules first</text>
                <rect x="480" y="70" width="170" height="72" rx="10" fill="#21182e" stroke="#c792ea" />
                <text x="565" y="99" textAnchor="middle" fill="#c792ea" fontWeight="700">STEER (PD)</text>
                <text x="565" y="121" textAnchor="middle" fontSize="11">error → correction</text>
                <rect x="710" y="70" width="190" height="72" rx="10" fill="#2a171b" stroke="#ff6b6b" />
                <text x="805" y="99" textAnchor="middle" fill="#ff6b6b" fontWeight="700">MOVE</text>
                <text x="805" y="121" textAnchor="middle" fontSize="11">wheels / timed turn</text>
                <path d="M190 106 L246 106" stroke="#39d3b0" strokeWidth="2" markerEnd="url(#ar)" />
                <path d="M420 106 L476 106" stroke="#39d3b0" strokeWidth="2" markerEnd="url(#ar)" />
                <path d="M650 106 L706 106" stroke="#39d3b0" strokeWidth="2" markerEnd="url(#ar)" />
                <path
                  d="M805 142 L805 205 L105 205 L105 144"
                  stroke="#39d3b0"
                  strokeWidth="2"
                  fill="none"
                  markerEnd="url(#ar)"
                />
                <text x="455" y="196" textAnchor="middle" fill="#9fb3c8" fontSize="11">
                  next loop — about 8 times a second
                </text>
                <path d="M335 142 L335 172 L335 172" stroke="#ffc857" strokeWidth="2" fill="none" />
                <rect x="250" y="172" width="170" height="46" rx="9" fill="#2b2415" stroke="#ffc857" />
                <text x="335" y="192" textAnchor="middle" fill="#ffc857" fontWeight="700" fontSize="12">
                  TIMED MANEUVER
                </text>
                <text x="335" y="208" textAnchor="middle" fontSize="10" fill="#ffc857">
                  pivot / reverse / 180°
                </text>
                <path
                  d="M420 195 L805 195 L805 144"
                  stroke="#ffc857"
                  strokeWidth="2"
                  fill="none"
                  markerEnd="url(#ar)"
                />
              </g>
            </svg>
            <p style={{ marginTop: 10 }}>
              The blue route is the normal loop. The amber route is what happens when the robot must turn:
              the steer box is skipped until the timer ends and a 300 ms settle window has passed.
            </p>
          </div>

          <div className="split" style={{ marginTop: 16 }}>
            <div className="panel">
              <h3>The rule table (decide box)</h3>
              <table>
                <thead>
                  <tr>
                    <th>Situation</th>
                    <th>Action</th>
                    <th>Lines</th>
                  </tr>
                </thead>
                <tbody>
                  <tr>
                    <td>Wall ahead, left open</td>
                    <td><code>PIVOT_LEFT</code> 700 ms</td>
                    <td>156</td>
                  </tr>
                  <tr>
                    <td>Wall ahead, right open, left blocked</td>
                    <td><code>PIVOT_RIGHT</code> 700 ms</td>
                    <td>157</td>
                  </tr>
                  <tr>
                    <td>Wall ahead, both sides blocked</td>
                    <td><code>BACK_UP</code> 500 ms, then 180° left</td>
                    <td>158–160, 122–125</td>
                  </tr>
                  <tr>
                    <td>4 loops in a row with left open</td>
                    <td><code>PIVOT_LEFT</code> 700 ms</td>
                    <td>165–166</td>
                  </tr>
                  <tr>
                    <td>Anything else</td>
                    <td>keep following with PD</td>
                    <td>174–182</td>
                  </tr>
                </tbody>
              </table>
            </div>
            <div className="panel">
              <h3>The steering maths (steer box)</h3>
              <div className="formula">
                error = clamp(left − right, −40, +40)
                <br />
                P = 4.0 × error
                <br />
                I = 0.0 × integral&nbsp;&nbsp;← switched off
                <br />
                D = 0.3 × (error − last error) / dt
                <br />
                correction = clamp(P + I + D, −90, +90)
                <br />
                left wheel&nbsp;&nbsp;= 150 − correction
                <br />
                right wheel = 150 + correction
              </div>
              <p style={{ marginTop: 10 }}>
                If the right wall is closer, <code>l − r</code> is positive, so the right wheel speeds up and
                the robot curves left, away from it. <code>PID_SIGN</code> on line 35 flips this if your
                motors are mounted the other way. <code>Ki = 0</code> means the I term is present in the
                code but does nothing yet — this is a PD controller.
              </p>
            </div>
          </div>
        </section>

        <section className="block">
          <h2>2. Step through one loop</h2>
          <p>
            These scenarios trace the <b>previous</b> sketch version (see the version note at the
            top of this page) — kept for contrast: compare how it decides with one ping against the
            current sketch's stop-and-confirm and single-wall rules.
          </p>
          <div className="panel">
            <div className="toolbar">
              {SCENARIOS.map((sc, i) => (
                <button
                  className={`btn${i === scenarioIndex ? " on" : ""}`}
                  key={sc.key}
                  onClick={() => loadScenario(i)}
                >
                  {sc.label}
                </button>
              ))}
            </div>
            <div className="split">
              <div>
                <div className="toolbar">
                  <button
                    className="btn"
                    onClick={() => {
                      setPlaying(false);
                      setStepIndex((i) => Math.max(0, i - 1));
                    }}
                  >
                    ← Prev
                  </button>
                  <button
                    className="btn"
                    onClick={() => {
                      setPlaying(false);
                      setStepIndex((i) => Math.min(steps.length - 1, i + 1));
                    }}
                  >
                    Next →
                  </button>
                  <button className="btn" onClick={() => setPlaying((p) => !p)}>
                    {playing ? "❚❚ Pause" : "▶ Auto-play"}
                  </button>
                  <span style={{ color: "var(--dim)", fontSize: 13 }}>
                    {stepIndex + 1} / {steps.length} lines executed
                  </span>
                </div>
                <div className="trace-list">
                  {steps.map((s, i) => (
                    <div
                      className={`step${i === stepIndex ? " sel" : ""}`}
                      key={`${s.line}-${i}`}
                      onClick={() => {
                        setPlaying(false);
                        setStepIndex(i);
                        selectLine(s.line, true);
                      }}
                    >
                      <span className="ln">L{s.line}</span>
                      <span>
                        <span className="t">{s.title}</span>
                        <div className="d">{s.detail}</div>
                        {Object.keys(s.vars).length > 0 && (
                          <div className="vars">
                            <VarChips vars={s.vars} />
                          </div>
                        )}
                      </span>
                    </div>
                  ))}
                </div>
              </div>
              <div>
                <h3>{scenario.label}</h3>
                <p>{scenario.note}</p>
                <div className="panel" style={{ background: "var(--panel2)" }}>
                  <h3>What the sketch remembers</h3>
                  <div className="vars">
                    <VarChips vars={scenario.s as unknown as Vars} />
                  </div>
                  <p style={{ marginTop: 12, fontSize: 13 }}>
                    Each row on the left is one line the sketch actually reaches. Click a row to jump to
                    that line in the full source below.
                  </p>
                </div>
              </div>
            </div>
          </div>
        </section>

        <section className="block" id="source">
          <h2>3. The full source, line by line</h2>
          <div className="panel" style={{ marginBottom: 12 }}>
            <div className="toolbar">
              <div className="chips">
                {TAGS.map((tag) => (
                  <span
                    className={`chip${active[tag] ? " on" : ""}`}
                    key={tag}
                    onClick={() => setActive((prev) => ({ ...prev, [tag]: !prev[tag] }))}
                  >
                    {tag} ({countTag(tag)})
                  </span>
                ))}
              </div>
              <input
                type="number"
                min="1"
                max={LINES.length}
                placeholder="line #"
                style={{ width: 92 }}
                value={jumpValue}
                onChange={(e) => setJumpValue(e.target.value)}
                onKeyDown={(e) => {
                  if (e.key === "Enter") selectLine(Number(jumpValue), true);
                }}
              />
              <button className="btn" onClick={() => selectLine(Number(jumpValue), true)}>
                Jump
              </button>
              <span style={{ color: "var(--dim)", fontSize: 13 }}>
                {shownCount} of {LINES.length} lines shown
              </span>
            </div>
            <p style={{ fontSize: 13, margin: 0 }}>
              Tick a tag to focus on one part of the sketch, or leave all tags on for the whole file.
              Click any line for its explanation.
            </p>
          </div>

          <div className="code-wrap">
            <div className="code-scroll" ref={codeScrollRef}>
              {LINES.map((line, i) => {
                const n = i + 1;
                const note = noteFor(n);
                const cls = LINE_EMPTY(line) ? "" : "code";
                return (
                  <div
                    className={`row ${note.tag} ${cls}${n === selected ? " sel" : ""}`}
                    data-n={n}
                    key={n}
                    style={{ display: active[note.tag] ? "grid" : "none" }}
                    onClick={() => selectLine(n, false)}
                  >
                    <span className="n">{n}</span>
                    <span className="dot">●</span>
                    <span>{line === "" ? "\u00a0" : highlight(line)}</span>
                  </div>
                );
              })}
            </div>
            <aside className="detail">
              <span className="badge">
                LINE {selected} · {selectedNote.tag.toUpperCase()}
              </span>
              <div className="src">{LINES[selected - 1] || "(blank)"}</div>
              <div>{selectedNote.txt}</div>
              <div className="why">
                Tip: click any other line, or press ↑ / ↓, to read the next note. Use the tag chips above
                to focus on one part of the sketch.
              </div>
            </aside>
          </div>
        </section>

        <p className="foot">
          Source: <a href="../../assignment-2/assignment-2.ino">assignment-2.ino</a> — {LINES.length} lines.
          Notes explain intent, not internals of the NewPing library. Pin map and hardware facts:{" "}
          <a href="../../docs/Maze_Robot_Component-v2.md">Maze_Robot_Component-v2.md</a>. Sketch setup:{" "}
          <a href="../../assignment-2/README.md">README.md</a>.
        </p>
        <div id="selftest">OK {LINES.length} lines</div>
      </main>
    </div>
  );
}

function LINE_EMPTY(line: string) {
  return line.trim() === "";
}

export default CodeVisualizer;
