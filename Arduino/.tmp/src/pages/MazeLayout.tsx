import { useEffect, useState } from "react";
import { Navbar } from "../components/Navbar";
import { Footer } from "../components/Footer";
import {
  CELLS, CM, DEAD_ENDS, GOAL, GRID, LHR_WALK, PX, SOLUTION, START, cellCenter,
  type Coord,
} from "../lib/mazeData";
import "../styles/maze.css";

type WallRect = { key: string; x: number; y: number; w: number; h: number };

function buildWalls(): WallRect[] {
  const out: WallRect[] = [];
  for (let j = 0; j <= GRID; j++) {
    for (let r = 0; r < GRID; r++) {
      const present = j === 0 || j === GRID || CELLS[r]![j - 1]!.E;
      if (present) {
        out.push({
          key: `v${j}-${r}`,
          x: PX.originX + PX.pitch * j,
          y: PX.originY + PX.wall + PX.pitch * r,
          w: PX.wall,
          h: PX.cell,
        });
      }
    }
  }
  for (let k = 0; k <= GRID; k++) {
    for (let c = 0; c < GRID; c++) {
      const present = k === 0 || k === GRID || CELLS[k - 1]![c]!.S;
      if (present) {
        out.push({
          key: `h${k}-${c}`,
          x: PX.originX + PX.wall + PX.pitch * c,
          y: PX.originY + PX.pitch * k,
          w: PX.cell,
          h: PX.wall,
        });
      }
    }
  }
  return out;
}

const WALLS = buildWalls();

function pathPoints(path: Coord[]): string {
  return path.map(([c, r]) => cellCenter(c, r).join(",")).join(" ");
}

function MazeSvg({ path, showDeadEnds, showLHR }: {
  path: Coord[];
  showDeadEnds: boolean;
  showLHR: boolean;
}) {
  const [sx, sy] = cellCenter(START[0], START[1]);
  const [gx, gy] = cellCenter(GOAL[0], GOAL[1]);
  const tip = path.length ? cellCenter(path[path.length - 1]![0], path[path.length - 1]![1]) : null;
  const right = PX.originX + PX.overall;

  return (
    <svg viewBox="0 0 940 680" role="img" aria-label="Dimensioned 4 by 4 maze layout with solution path">
      <rect x="0" y="0" width="940" height="680" fill="#0d1620" />

      {/* faint construction grid, like the reference sample */}
      {Array.from({ length: GRID + 1 }, (_, j) => (
        <line key={`gx${j}`} x1={PX.originX + PX.pitch * j + PX.wall / 2} y1={PX.originY}
          x2={PX.originX + PX.pitch * j + PX.wall / 2} y2={PX.originY + PX.overall}
          stroke="#1c2b3a" strokeWidth="1" />
      ))}
      {Array.from({ length: GRID + 1 }, (_, k) => (
        <line key={`gy${k}`} x1={PX.originX} y1={PX.originY + PX.pitch * k + PX.wall / 2}
          x2={right} y2={PX.originY + PX.pitch * k + PX.wall / 2}
          stroke="#1c2b3a" strokeWidth="1" />
      ))}

      {/* actual LHR wall-follow route: detours into dead ends, then backs out */}
      {showLHR && (
        <polyline points={pathPoints(LHR_WALK)} fill="none" stroke="#22d3ee"
          strokeWidth="5" strokeDasharray="9 7" strokeLinecap="round"
          strokeLinejoin="round" opacity="0.85" />
      )}

      {/* shortest solution path under the walls, fat and soft */}
      {path.length > 1 && (
        <>
          <polyline points={pathPoints(path)} fill="none" stroke="#7f1d1d" strokeWidth="22"
            strokeLinecap="round" strokeLinejoin="round" opacity="0.45" />
          <polyline points={pathPoints(path)} fill="none" stroke="#f87171" strokeWidth="12"
            strokeLinecap="round" strokeLinejoin="round" opacity="0.92" />
        </>
      )}

      {/* wall panels */}
      {WALLS.map((w) => (
        <rect key={w.key} x={w.x} y={w.y} width={w.w} height={w.h} rx="1"
          fill="#334155" stroke="#64748b" strokeWidth="1.2" />
      ))}

      {/* dead-end markers */}
      {showDeadEnds && DEAD_ENDS.map(([c, r], i) => {
        const [x, y] = cellCenter(c, r);
        if (c === START[0] && r === START[1]) return null;
        return (
          <g key={`de${i}`} stroke="#fbbf24" strokeWidth="2.5" opacity="0.9">
            <line x1={x - 7} y1={y - 7} x2={x + 7} y2={y + 7} />
            <line x1={x - 7} y1={y + 7} x2={x + 7} y2={y - 7} />
          </g>
        );
      })}

      {/* start: green dot + entry arrow */}
      <path d={`M${sx},26 L${sx},${sy - 26}`} stroke="#34d399" strokeWidth="3"
        markerEnd="url(#arrowGreen)" />
      <circle cx={sx} cy={sy} r="17" fill="#34d399" stroke="#064e3b" strokeWidth="3" />
      <text x={sx} y={sy + 5} textAnchor="middle" fontSize="15" fontWeight="800" fill="#052e24">S</text>
      <text x={sx} y="20" textAnchor="middle" fontSize="13" fill="#6ee7b7" fontFamily="sans-serif">START (0,0)</text>

      {/* goal: red dot + exit arrow */}
      <circle cx={gx} cy={gy} r="17" fill="#f87171" stroke="#7f1d1d" strokeWidth="3" />
      <text x={gx} y={gy + 5} textAnchor="middle" fontSize="15" fontWeight="800" fill="#450a0a">G</text>
      <path d={`M${gx},${gy + 26} L${gx},648`} stroke="#f87171" strokeWidth="3"
        markerEnd="url(#arrowRed)" />
      <text x={gx} y="668" textAnchor="middle" fontSize="13" fill="#fca5a5" fontFamily="sans-serif">GOAL (3,3)</text>

      {/* moving head while the path plays */}
      {tip && path.length > 1 && (
        <circle cx={tip[0]} cy={tip[1]} r="7" fill="#60a5fa" stroke="#bfdbfe" strokeWidth="2" />
      )}

      {/* overall dimension line */}
      <g stroke="#64748b" strokeWidth="1.5">
        <line x1={PX.originX} y1="612" x2={PX.originX} y2="628" />
        <line x1={right} y1="612" x2={right} y2="628" />
        <line x1={PX.originX} y1="620" x2={right} y2="620" markerStart="url(#tick)" markerEnd="url(#tick)" />
      </g>
      <text x={(PX.originX + right) / 2} y="638" textAnchor="middle" fontSize="13" fill="#9aa9b8" fontFamily="sans-serif">
        {CM.overall} cm overall = 4 × {CM.corridor} cm clear + 5 × {CM.wall} cm walls
      </text>

      {/* callouts on the right */}
      <g fontFamily="sans-serif" fontSize="14" fill="#9aa9b8">
        <text x="625" y="130" fontWeight="700" fill="#e6edf3">BUILD NUMBERS</text>
        <text x="625" y="158">clear corridor   {CM.corridor} cm</text>
        <text x="625" y="182">wall thickness   {CM.wall} cm</text>
        <text x="625" y="206">cell pitch       {CM.pitch} cm</text>
        <text x="625" y="230">wall height      25 cm</text>
        <text x="625" y="254">corners          square 90°</text>
      </g>
      <g fontFamily="sans-serif" fontSize="13" fill="#9aa9b8">
        <text x="625" y="310" fontWeight="700" fill="#e6edf3">SKETCH LIMITS</text>
        <text x="625" y="336">WALL_CM        35 cm</text>
        <text x="625" y="358">FRONT_STOP_CM  12 cm</text>
        <text x="625" y="380">JUNCTION_COUNT 4 reads</text>
        <text x="625" y="402">TURN_MS        700 ms</text>
        <text x="625" y="424">rear sensor    none</text>
      </g>
      <g fontFamily="sans-serif" fontSize="13">
        <circle cx="633" cy="478" r="8" fill="#34d399" />
        <text x="650" y="483" fill="#9aa9b8">start cell</text>
        <circle cx="633" cy="504" r="8" fill="#f87171" />
        <text x="650" y="509" fill="#9aa9b8">goal cell</text>
        <line x1="625" y1="534" x2="641" y2="534" stroke="#fbbf24" strokeWidth="3" />
        <text x="650" y="539" fill="#9aa9b8">dead end</text>
        <line x1="625" y1="562" x2="641" y2="562" stroke="#f87171" strokeWidth="8" opacity="0.9" />
        <text x="650" y="567" fill="#9aa9b8">shortest solution</text>
        <line x1="625" y1="590" x2="641" y2="590" stroke="#22d3ee" strokeWidth="3" strokeDasharray="5 4" />
        <text x="650" y="595" fill="#9aa9b8">LHR route (backtracks)</text>
      </g>

      <defs>
        <marker id="arrowGreen" markerWidth="9" markerHeight="9" refX="7" refY="4.5" orient="auto">
          <path d="M0,0 L9,4.5 L0,9 z" fill="#34d399" />
        </marker>
        <marker id="arrowRed" markerWidth="9" markerHeight="9" refX="7" refY="4.5" orient="auto">
          <path d="M0,0 L9,4.5 L0,9 z" fill="#f87171" />
        </marker>
        <marker id="tick" markerWidth="8" markerHeight="8" refX="4" refY="4" orient="auto">
          <path d="M4,0 L4,8" stroke="#64748b" strokeWidth="1.5" />
        </marker>
      </defs>
    </svg>
  );
}

export function MazeLayout() {
  const [step, setStep] = useState(LHR_WALK.length - 1);
  const [playing, setPlaying] = useState(false);
  const [showDeadEnds, setShowDeadEnds] = useState(true);
  const [showLHR, setShowLHR] = useState(true);

  useEffect(() => {
    if (!playing) return;
    const timer = setInterval(() => setStep((s) => Math.min(s + 1, LHR_WALK.length - 1)), 340);
    return () => clearInterval(timer);
  }, [playing]);

  useEffect(() => {
    if (playing && step >= LHR_WALK.length - 1) setPlaying(false);
  }, [step, playing]);

  const path = step < 0 ? [] : LHR_WALK.slice(0, step + 1);

  return (
    <div className="maze">
      <Navbar current="maze" brand="MAZE ROBOT / LAYOUT" />
      <div className="wrap">
        <header className="hero">
          <h1>A 4 × 4 maze the robot can actually solve</h1>
          <p>
            One unique path, square corners, 40 cm corridors. Built for the three-sensor
            wall follower in <code>assignment-2.ino</code> — no loops that can strand the
            Left-Hand Rule, no narrow pockets that break the blind 180° turn.
          </p>
          <div className="steps3">
            <div className="step3"><b>PERFECT MAZE</b>16 cells, 15 passages, zero cycles.</div>
            <div className="step3"><b>40 CM CLEAR</b>Side echoes stay well under WALL_CM = 35.</div>
            <div className="step3"><b>LHR WINS</b>Wall following visits every cell, so it must hit the goal.</div>
          </div>
        </header>

        <section>
          <div className="stagebar">
            <div className="title">Dimensioned layout</div>
            <div className="counter">
              4 × 4 cells · 4 dead ends · {CM.overall} × {CM.overall} cm footprint
              {step >= 0 ? ` · showing ${path.length}/${SOLUTION.length} path cells` : " · path hidden"}
            </div>
          </div>
          <MazeSvg path={path} showDeadEnds={showDeadEnds} showLHR={showLHR} />
          <div className="controls">
            <button className="primary" onClick={() => { setStep(0); setPlaying(true); }}>▶ Walk the path</button>
            <button onClick={() => { setPlaying(false); setStep(SOLUTION.length - 1); }}>Show full path</button>
            <button onClick={() => { setPlaying(false); setStep(-1); }}>Clear path</button>
            <label className="toggle">
              <input type="checkbox" checked={showDeadEnds}
                onChange={(e) => setShowDeadEnds(e.target.checked)} /> dead ends
            </label>
            <label className="toggle">
              <input type="checkbox" checked={showLHR}
                onChange={(e) => setShowLHR(e.target.checked)} /> LHR route
            </label>
          </div>
        </section>

        <div className="cols">
          <section>
            <h2>Physical dimensions <small>all in centimetres</small></h2>
            <table>
              <tbody>
                <tr><td>Clear corridor</td><td>{CM.corridor} cm</td></tr>
                <tr><td>Wall thickness</td><td>{CM.wall} cm</td></tr>
                <tr><td>Cell pitch</td><td>{CM.pitch} cm</td></tr>
                <tr><td>Outer footprint</td><td>{CM.overall} × {CM.overall} cm</td></tr>
                <tr><td>Wall height</td><td>25 cm (15 min)</td></tr>
                <tr><td>Corners</td><td>square 90°</td></tr>
                <tr><td>Cell centres</td><td>22 / 64 / 106 / 148</td></tr>
              </tbody>
            </table>
            <p className="note">
              Cell centres are measured from the outer face of the top/left wall.
              The full cut list — 4 outer strips and 9 internal segments — is in the build doc.
            </p>
          </section>

          <section>
            <h2>Why Left-Hand Rule reaches the goal <small>the actual reason</small></h2>
            <p>
              A perfect maze is a tree. Keeping your left hand on the wall is a depth-first
              walk of that tree: it visits every cell, backs out of every dead end, and
              returns to the start. The goal cell is on that walk, so it <b>must</b> be reached.
            </p>
            <p>
              Here the LHR walk takes 18 moves against a 13-cell shortest path. The dashed
              cyan route shows the real behaviour: the robot is pulled into two dead ends
              — (1,2) and (2,0) — backs out of each with a 500 ms reverse and a blind 180°
              pivot, then reaches the goal. That is the decision-making on display.
            </p>
            <div className="rule">
              Do <b>not</b> add loops. A cycle lets LHR circle forever and pass the goal
              repeatedly without ever stopping. A loop here is a trap, not a shortcut.
            </div>
          </section>
        </div>

        <section>
          <h2>Wall material and tuning <small>from the build doc</small></h2>
          <div className="cols">
            <div>
              <p><b>Build it:</b> rigid foam board, card, plywood or MDF, 2 cm thick and about
                25 cm tall. Keep faces flat and perpendicular to the corridor; tape every seam
                shut. Felt, fabric and open-cell foam swallow the 40 kHz echo.</p>
            </div>
            <div>
              <p><b>Tune it:</b> under-rotating into a wall? raise <code>TURN_MS</code> in 20–30 ms
                steps. Turning too early? raise <code>JUNCTION_COUNT</code>. Walls reading as
                openings? lower <code>WALL_CM</code>. Changing corridor width? keep it clearly
                above <code>WALL_CM</code> and re-check the across-corridor junction echo.</p>
            </div>
          </div>
        </section>

        <Footer>
          Full build spec, cut list and verification checklist:{" "}
          <a href="../../docs/Maze_Layout.md">docs/Maze_Layout.md</a>. Sketch:{" "}
          <a href="../../assignment-2/assignment-2.ino">assignment-2.ino</a>.
        </Footer>
      </div>
    </div>
  );
}

export default MazeLayout;
