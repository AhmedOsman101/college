import type { ReactNode } from "react";

export function Footer({ children }: { children?: ReactNode }) {
  return (
    <footer>
      {children ?? (
        <>
          Source of truth:{" "}
          <a href="../../docs/Maze_Robot_Component-v1.md">spec v1</a> and{" "}
          <a href="../../docs/Maze_Robot_Component-v2.md">spec v2</a>. Sketch:{" "}
          <a href="../../assignment-2/assignment-2.ino">assignment-2.ino</a>. Battery research:{" "}
          <a href="../../docs/BATTERY_MOTOR_POWER_RESEARCH.md">battery / motor power</a>.
        </>
      )}
    </footer>
  );
}
