import { useEffect, useState } from "react";
import { Navbar } from "../components/Navbar";
import { Footer } from "../components/Footer";
import { SCENES, type Scene } from "../lib/algorithmScenes";
import "../styles/algorithm.css";

const clamp = (v: number, lo: number, hi: number) => Math.max(lo, Math.min(hi, v));
const coneOK = (wall: boolean) => (wall ? "#f87171" : "#34d399");
const boxColor = (wall: boolean) =>
  wall ? ["#f87171", "#7f1d1d"] : ["#34d399", "#0b6e6e"];

function RobotScene({ scene }: { scene: Scene }) {
  const cx = scene.x ?? 400;
  const cy = 300;
  const ang = scene.angle ?? 0;
  const fWall = scene.f < 12;
  const lWall = scene.l <= 35;
  const rWall = scene.r <= 35;

  // Geometry comes from the sensor numbers, not hand-placed rectangles.
  const sidePx = (cm: number) => (cm <= 35 ? clamp(cm * 5 + 60, 90, 300) : 420);
  const frontPx = (cm: number) => (cm < 12 ? clamp(cm * 6 + 70, 80, 220) : 320);
  const lp = sidePx(scene.l);
  const rp = sidePx(scene.r);
  const fp = frontPx(scene.f);
  const coneL = Math.min(lp, 360);
  const coneR = Math.min(rp, 360);
  const coneF = Math.min(fp, 300);
  const fc = boxColor(fWall);
  const lc = boxColor(lWall);
  const rc = boxColor(rWall);

  return (
    <svg viewBox="0 0 800 560" role="img" aria-label="Top-down view of the robot in a maze">
      <rect x="0" y="0" width="800" height="560" fill="#0d1620" />
      {Array.from({ length: 21 }, (_, k) => k * 40).map((x) => (
        <line key={`x${x}`} x1={x} y1="0" x2={x} y2="560" stroke="#16232f" />
      ))}
      {Array.from({ length: 15 }, (_, k) => k * 40).map((y) => (
        <line key={`y${y}`} x1="0" y1={y} x2="800" y2={y} stroke="#16232f" />
      ))}

      {/* Walls rotate with the robot so a 180-degree turn swaps left and right. */}
      <g transform={`rotate(${ang} ${cx} ${cy})`}>
        <rect
          x={cx - lp - 50}
          y="40"
          width="50"
          height="460"
          rx="3"
          fill="#334155"
          stroke="#64748b"
          strokeWidth="2"
        />
        <rect
          x={cx + rp}
          y="40"
          width="50"
          height="460"
          rx="3"
          fill="#334155"
          stroke="#64748b"
          strokeWidth="2"
        />
        <rect
          x={cx - 160}
          y={cy - fp - 45}
          width="320"
          height="45"
          rx="3"
          fill="#334155"
          stroke="#64748b"
          strokeWidth="2"
        />

        <polygon
          points={`${cx},${cy - 52} ${cx - Math.min(95, coneF * 0.45)},${cy - 52 - coneF} ${cx + Math.min(95, coneF * 0.45)},${cy - 52 - coneF}`}
          fill={coneOK(fWall)}
          opacity="0.16"
        />
        <polygon
          points={`${cx - 52},${cy - 30} ${cx - coneL},${cy - 95} ${cx - coneL},${cy + 95}`}
          fill={coneOK(lWall)}
          opacity="0.16"
        />
        <polygon
          points={`${cx + 52},${cy - 30} ${cx + coneR},${cy - 95} ${cx + coneR},${cy + 95}`}
          fill={coneOK(rWall)}
          opacity="0.16"
        />

        <g fill="#93c5fd">
          <rect x={cx - 77} y="260" width="26" height="76" rx="6" />
          <rect x={cx + 51} y="260" width="26" height="76" rx="6" />
        </g>
        <rect
          x={cx - 52}
          y="248"
          width="104"
          height="104"
          rx="16"
          fill="#1e3a4c"
          stroke="#7dd3fc"
          strokeWidth="2"
        />
        <g strokeWidth="2">
          <rect x={cx - 22} y="228" width="44" height="20" rx="4" fill={fc[0]} stroke={fc[1]} />
          <rect x={cx - 78} y="279" width="22" height="42" rx="4" fill={lc[0]} stroke={lc[1]} />
          <rect x={cx + 56} y="279" width="22" height="42" rx="4" fill={rc[0]} stroke={rc[1]} />
        </g>
        <text
          x={cx}
          y="305"
          textAnchor="middle"
          fontFamily="sans-serif"
          fontSize="14"
          fontWeight="700"
          fill="#e6edf3"
        >
          ROBOT
        </text>
        <path d={`M${cx},335 L${cx},315`} stroke="#fbbf24" strokeWidth="3" markerEnd="url(#ar)" />
      </g>

      <defs>
        <marker id="ar" markerWidth="8" markerHeight="8" refX="7" refY="4" orient="auto">
          <path d="M0,0 L8,4 L0,8 z" fill="#fbbf24" />
        </marker>
      </defs>
      <text x="16" y="30" fontFamily="sans-serif" fontSize="13" fill="#9aa9b8">
        cone length ≈ echo distance · red = wall close · green = open space
      </text>
    </svg>
  );
}

function SensorRow({ name, value, wall }: { name: string; value: number; wall: boolean }) {
  return (
    <div className="sensor">
      <div className="sname">{name}</div>
      <div className="sval">{value} cm</div>
      <div className="bar">
        <span className={wall ? "b-wall" : "b-open"} style={{ width: `${clamp(value, 0, 100)}%` }} />
      </div>
      <div className={`badge ${wall ? "wall" : "open"}`}>{wall ? "WALL" : "OPEN"}</div>
    </div>
  );
}

function TermBox({ label, value, color }: { label: string; value: number; color: string }) {
  return (
    <div className="term">
      <div className="lbl">{label}</div>
      <div className="num" style={{ color }}>
        {value >= 0 ? "+" : ""}
        {value.toFixed(1)}
      </div>
      <div className="bar">
        <span style={{ width: `${clamp(Math.abs(value), 0, 100)}%`, background: color }} />
      </div>
    </div>
  );
}

function MotorBox({ label, pwm }: { label: string; pwm: number }) {
  const v = clamp(Math.abs(pwm), 0, 255);
  return (
    <div className="motor">
      <div className="lbl">{label}</div>
      <div className="num">{pwm < 0 ? `reverse ${v}` : String(v)}</div>
      <div className="bar">
        <span style={{ width: `${(v / 255) * 100}%` }} />
      </div>
    </div>
  );
}

export function Algorithm() {
  const [index, setIndex] = useState(0);
  const [playing, setPlaying] = useState(false);
  const [speed, setSpeed] = useState(3);

  useEffect(() => {
    if (!playing) return;
    const ms = [3600, 2800, 2200, 1600, 1100][speed - 1];
    const timer = setInterval(() => setIndex((i) => (i + 1) % SCENES.length), ms);
    return () => clearInterval(timer);
  }, [playing, speed]);

  useEffect(() => {
    const onKey = (e: KeyboardEvent) => {
      if (e.key === "ArrowRight") setIndex((i) => (i + 1) % SCENES.length);
      if (e.key === "ArrowLeft") setIndex((i) => (i - 1 + SCENES.length) % SCENES.length);
    };
    window.addEventListener("keydown", onKey);
    return () => window.removeEventListener("keydown", onKey);
  }, []);

  const scene: Scene = SCENES[index] ?? SCENES[0]!;
  const fWall = scene.f < 12;
  const lWall = scene.l <= 35;
  const rWall = scene.r <= 35;
  const error = clamp(scene.l - scene.r, -40, 40);

  let terms;
  let motors;
  if (scene.maneuver) {
    const turn: [number, number] =
      scene.maneuver === "PIVOT_RIGHT" ? [130, -130] : [-130, 130];
    const pair: [number, number] = scene.maneuver === "BACK_UP" ? [-130, -130] : turn;
    terms = <div className="paused">PID is paused during a turn. The robot just runs a timed move.</div>;
    motors = (
      <>
        <MotorBox label="LEFT wheel" pwm={pair[0]} />
        <MotorBox label="RIGHT wheel" pwm={pair[1]} />
      </>
    );
  } else {
    const dt = 0.1;
    const p = 4 * error;
    const integ = 0;
    const d = (0.3 * (error - (scene.prev ?? 0))) / dt;
    const correction = clamp(p + integ + d, -90, 90);
    terms = (
      <>
        <div className="term">
          <div className="lbl">error (left − right)</div>
          <div className="num">
            {error >= 0 ? "+" : ""}
            {error}
          </div>
          <div className="bar">
            <span style={{ width: `${(Math.abs(error) / 40) * 100}%`, background: "var(--blue)" }} />
          </div>
        </div>
        <TermBox label="P · how far off now" value={p} color="#fbbf24" />
        <TermBox label="I · off for how long (Ki=0)" value={integ} color="#a78bfa" />
        <TermBox label="D · how fast drifting" value={d} color="#60a5fa" />
        <TermBox label="correction (added to right wheel)" value={correction} color="#2dd4bf" />
      </>
    );
    motors = (
      <>
        <MotorBox label="LEFT wheel" pwm={150 - correction} />
        <MotorBox label="RIGHT wheel" pwm={150 + correction} />
      </>
    );
  }

  return (
    <div className="algorithm">
      <Navbar current="algorithm" brand="MAZE ROBOT / EXPLAINED" />
      <div className="wrap">
        <header className="hero">
          <h1>Maze robot, explained like you are five</h1>
          <p>
            The robot is blind. It shouts, listens for the echo, and uses three numbers to decide what to
            do. Click <b>Next</b> and watch one step at a time.
          </p>
          <div className="steps3">
            <div className="step3">
              <b>1. SHOUT</b>Send a sound out the front, left and right sensors.
            </div>
            <div className="step3">
              <b>2. LISTEN</b>Longer echo = wall is farther away. No echo = open space.
            </div>
            <div className="step3">
              <b>3. NUDGE</b>Make one wheel faster than the other. That is how it turns.
            </div>
          </div>
        </header>

        <section>
          <div className="stagebar">
            <div className="title">{scene.title}</div>
            <div className="counter">
              step {index + 1} of {SCENES.length}
              {scene.counter ? ` · left-open count ${scene.counter}` : ""}
            </div>
          </div>
          <RobotScene scene={scene} />
          <div className="controls">
            <button onClick={() => setIndex((i) => (i - 1 + SCENES.length) % SCENES.length)}>
              ← Back
            </button>
            <button className="primary" onClick={() => setIndex((i) => (i + 1) % SCENES.length)}>
              Next →
            </button>
            <button onClick={() => setPlaying((p) => !p)}>{playing ? "❚❚ Pause" : "▶ Auto-play"}</button>
            <button
              onClick={() => {
                setPlaying(false);
                setIndex(0);
              }}
            >
              ↺ Start over
            </button>
            <label className="counter">
              speed
              <input
                type="range"
                min="1"
                max="5"
                value={speed}
                style={{ verticalAlign: "middle" }}
                onChange={(e) => setSpeed(Number(e.target.value))}
              />
            </label>
          </div>
        </section>

        <div className="cols">
          <section>
            <h2>
              What the robot hears <small>big number = far away</small>
            </h2>
            <SensorRow name="FRONT" value={scene.f} wall={fWall} />
            <SensorRow name="LEFT" value={scene.l} wall={lWall} />
            <SensorRow name="RIGHT" value={scene.r} wall={rWall} />
          </section>
          <section>
            <h2>
              What it decides <small>the Left-Hand Rule</small>
            </h2>
            <div className="rule">{scene.rule}</div>
            <div className="action">{scene.action}</div>
            <div className="baby">
              <b>In baby words:</b> {scene.baby}
            </div>
          </section>
        </div>

        <section>
          <h2>
            The steering maths <small>PID, made harmless</small>
          </h2>
          <p className="counter">Error = left distance − right distance. Zero means the robot is in the middle.</p>
          <div className="nlinenow">
            <div className="dot" style={{ left: `${50 + (error / 40) * 46}%` }} />
          </div>
          <div className="terms">{terms}</div>
          <div className="motors">{motors}</div>
        </section>

        <Footer>
          Everything here matches <a href="../../assignment-2/assignment-2.ino">assignment-2.ino</a>.
          Numbers are examples for teaching. Full line-by-line notes: <a href="#/code">code page</a>.
        </Footer>
      </div>
    </div>
  );
}

export default Algorithm;
