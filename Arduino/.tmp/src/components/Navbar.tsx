import type { ReactNode } from "react";

export type PageKey = "roadmap" | "components" | "diagrams" | "algorithm" | "code" | "power" | "maze";

type Link = { label: string; href: string; key?: PageKey };

const LINKS: Link[] = [
  { label: "Roadmap", href: "#/roadmap", key: "roadmap" },
  { label: "Components", href: "#/components", key: "components" },
  { label: "Diagrams", href: "#/diagrams", key: "diagrams" },
  { label: "Algorithm", href: "#/algorithm", key: "algorithm" },
  { label: "Code line by line", href: "#/code", key: "code" },
  { label: "Power research", href: "#/power", key: "power" },
  { label: "Maze layout", href: "#/maze", key: "maze" },
  { label: "Build spec", href: "../../docs/Maze_Layout.md" },
  { label: "Kit docs", href: "../../docs/KIT-COMPONENTS.md" },
  { label: "UNO setup", href: "../../docs/ARDUINO-UNO-SETUP.md" },
  { label: "Spec v1", href: "../../docs/Maze_Robot_Component-v1.md" },
  { label: "Spec v2", href: "../../docs/Maze_Robot_Component-v2.md" },
  { label: "Sketch", href: "../../assignment-2/assignment-2.ino" },
  { label: "Sketch README", href: "../../assignment-2/README.md" },
];

export function Navbar({ current, brand = "MAZE ROBOT / 2026" }: { current: PageKey; brand?: string }) {
  return (
    <nav>
      <span className="brand">{brand}</span>
      {LINKS.map((link) => {
        const active = link.key === current;
        const className = active ? (current === "code" ? "here" : "active") : undefined;
        return (
          <a key={link.label} className={className} href={link.href}>
            {link.label as ReactNode}
          </a>
        );
      })}
    </nav>
  );
}
