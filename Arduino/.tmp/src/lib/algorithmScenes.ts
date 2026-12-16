export type Scene = {
  title: string;
  f: number;
  l: number;
  r: number;
  x?: number;
  prev?: number;
  angle?: number;
  counter?: string;
  maneuver?: "PIVOT_LEFT" | "PIVOT_RIGHT" | "PIVOT_180" | "BACK_UP";
  rule: string;
  action: string;
  baby: string;
};

// Teaching examples. Distances are centimetres; prev is the previous loop's error.
export const SCENES: Scene[] = [
  {
    title: "1. Happy in the middle",
    f: 80,
    l: 20,
    r: 20,
    prev: 0,
    angle: 0,
    rule: "Left wall and right wall are the same distance → no turn needed.",
    action: "DRIVE STRAIGHT",
    baby:
      "The left and right echoes come back the same. That means the robot sits in the middle of the corridor. Both wheels turn at the same speed, so it goes straight. Easy.",
  },
  {
    title: "2. Too close to the right wall",
    f: 70,
    l: 32,
    r: 8,
    x: 434,
    prev: 0,
    angle: 0,
    rule: "Left echo far, right echo close → steer away from the right wall.",
    action: "TURN LEFT",
    baby:
      "The right echo comes back fast. That means a wall is close on the right. The robot makes the right wheel fast and the left wheel slow. Fast wheel on the right pushes it left, away from the wall.",
  },
  {
    title: "3. The turn calms down",
    f: 75,
    l: 25,
    r: 15,
    x: 414,
    prev: 24,
    angle: 0,
    rule:
      "The error is getting smaller → the 'drift' part pushes back so it does not wobble.",
    action: "STRAIGHTEN OUT",
    baby:
      "Now it is nearly in the middle again. The 'how fast am I drifting' part says ease off the turn. That stops the robot from swinging side to side like a pendulum.",
  },
  {
    title: "4. Wall straight ahead",
    f: 10,
    l: 90,
    r: 18,
    prev: 0,
    angle: 0,
    maneuver: "PIVOT_LEFT",
    rule:
      "Front wall? YES. Left side open? YES → turn left, like keeping your left hand on a wall.",
    action: "TURN LEFT (pivot)",
    baby:
      "The forward echo hit a wall right in front. The left side is open. The robot stops and spins left to follow the new wall. This is the Left-Hand Rule.",
  },
  {
    title: "5. A fresh corridor",
    f: 60,
    l: 22,
    r: 19,
    prev: 0,
    angle: 0,
    rule: "Left wall is back → keep following it with small nudges.",
    action: "FOLLOW LEFT WALL",
    baby:
      "After the spin the controller starts fresh. Both walls are almost the same distance, so only a tiny nudge is needed. Small nudges, not big swings.",
  },
  {
    title: "6. The left wall ends",
    f: 80,
    l: 90,
    r: 20,
    prev: 0,
    angle: 0,
    maneuver: "PIVOT_LEFT",
    counter: "4 / 4",
    rule:
      "Left side open for 4 readings in a row → left-hand rule says turn left to find the wall again.",
    action: "TURN LEFT (junction)",
    baby:
      "The left wall vanished. The robot counts: one, two, three, four times open. Then it turns left to put its hand back on the wall. That is how it chooses at a junction.",
  },
  {
    title: "7. Dead end",
    f: 8,
    l: 10,
    r: 12,
    prev: 0,
    angle: 0,
    maneuver: "BACK_UP",
    rule:
      "Front blocked AND left blocked AND right blocked → back out of the dead end.",
    action: "BACK UP",
    baby:
      "All three echoes come back fast. Walls everywhere. The robot cannot turn yet, so it reverses a little to make room.",
  },
  {
    title: "8. Turn all the way around",
    f: 8,
    l: 10,
    r: 12,
    prev: 0,
    angle: 180,
    maneuver: "PIVOT_180",
    rule:
      "After backing up → spin 180 degrees and go back the way it came.",
    action: "TURN AROUND (180°)",
    baby:
      "Now there is room. The robot spins half a circle. It goes back down the corridor it came from, because that is the only way out.",
  },
  {
    title: "9. Back in business",
    f: 70,
    l: 18,
    r: 22,
    prev: 0,
    angle: 180,
    rule: "Left wall closer than right → nudge right.",
    action: "FOLLOW WALL",
    baby:
      "The left wall is closer now, so the robot nudges right. That is all PID does: tiny nudges to stay off the walls while the other part picks the turns.",
  },
];
