#!/usr/bin/env python3
"""Swap the generated per-page nav/footer for the shared React components."""
import re

PAGES = {
    "src/pages/Roadmap.tsx": (
        "roadmap",
        "Source of truth: <a href=\"../../docs/Maze_Robot_Component-v1.md\">Maze_Robot_Component-v1.md</a>"
        " and <a href=\"../../docs/Maze_Robot_Component-v2.md\">Maze_Robot_Component-v2.md</a>.",
    ),
    "src/pages/Components.tsx": (
        "components",
        "Full text: <a href=\"../../docs/Maze_Robot_Component-v2.md\">Maze_Robot_Component-v2.md</a>.",
    ),
    "src/pages/Diagrams.tsx": (
        "diagrams",
        "Diagrams match <a href=\"../../docs/Maze_Robot_Component-v2.md\">Maze_Robot_Component-v2.md</a>"
        " and the <a href=\"#/roadmap\">project roadmap</a>.",
    ),
}

for path, (key, footer) in PAGES.items():
    text = open(path, encoding="utf-8").read()
    text = re.sub(r"<nav>.*?</nav>", f'<Navbar current="{key}" />', text, count=1, flags=re.S)
    text = re.sub(r"<footer>.*?</footer>", f"<Footer>{footer}</Footer>", text, count=1, flags=re.S)
    imports = (
        'import { Navbar } from "../components/Navbar";\n'
        'import { Footer } from "../components/Footer";\n'
    )
    text = text.replace('import "../styles/', imports + 'import "../styles/', 1)
    open(path, "w", encoding="utf-8").write(text)
    print("wired", path)
