// 4x4 perfect maze generated with a seeded recursive-backtracker (seed 178).
// 16 cells, 15 passages, connected, no cycles. Verified by BFS + LHR simulation.
// The LHR walk detours into two dead ends before reaching the goal, so the
// robot's back-up + 180-degree pivot decision is exercised even on a small grid.
// Source of truth for dimensions: docs/Maze_Layout.md and assignment-2.ino.

export type Cell = { N: boolean; E: boolean; S: boolean; W: boolean };
export type Coord = [col: number, row: number];

export const GRID = 4;

// Row-major: CELLS[row][col]. true = wall present.
export const CELLS: Cell[][] = [
  [{ N: true, E: false, S: true, W: true }, { N: true, E: true, S: false, W: false }, { N: true, E: false, S: true, W: true }, { N: true, E: true, S: false, W: false }],
  [{ N: true, E: false, S: false, W: true }, { N: false, E: true, S: true, W: false }, { N: true, E: false, S: false, W: true }, { N: false, E: true, S: false, W: false }],
  [{ N: false, E: true, S: false, W: true }, { N: true, E: false, S: true, W: true }, { N: false, E: true, S: false, W: false }, { N: false, E: true, S: false, W: true }],
  [{ N: false, E: false, S: true, W: true }, { N: true, E: false, S: true, W: false }, { N: false, E: true, S: true, W: false }, { N: false, E: true, S: true, W: true }],
];

export const START: Coord = [0, 0];
export const GOAL: Coord = [3, 3];

// Unique shortest path (BFS). 13 cells; crosses most of the grid.
export const SOLUTION: Coord[] = [
  [0, 0], [1, 0], [1, 1], [0, 1], [0, 2], [0, 3], [1, 3],
  [2, 3], [2, 2], [2, 1], [3, 1], [3, 2], [3, 3],
];

// Simulated left-hand wall follow from START to GOAL. 18 moves: detours into
// dead ends (1,2) and (2,0), backs out of each, then reaches the goal.
export const LHR_WALK: Coord[] = [
  [0, 0], [1, 0], [1, 1], [0, 1], [0, 2], [0, 3], [1, 3],
  [2, 3], [2, 2], [1, 2], [2, 2], [2, 1], [3, 1], [3, 0],
  [2, 0], [3, 0], [3, 1], [3, 2], [3, 3],
];

// Dead ends the LHR walk enters before reaching the goal.
export const LHR_DEAD_ENDS: Coord[] = [[1, 2], [2, 0]];

export const DEAD_ENDS: Coord[] = [
  [0, 0], [2, 0], [1, 2], [3, 3],
];

export const CM = {
  corridor: 40,
  wall: 2,
  pitch: 42,
  overall: 170,
} as const;

// SVG scale: 1 cm = 2.5 px. Maze outer face starts at (60, 70).
export const PX = {
  scale: 2.5,
  originX: 60,
  originY: 70,
  cell: 100,      // 40 cm * 2.5
  wall: 5,        // 2 cm * 2.5
  pitch: 105,     // 42 cm * 2.5
  overall: 425,   // 170 cm * 2.5
} as const;

export function cellCenter(c: number, r: number): [number, number] {
  return [PX.originX + PX.wall + PX.cell / 2 + PX.pitch * c,
          PX.originY + PX.wall + PX.cell / 2 + PX.pitch * r];
}
