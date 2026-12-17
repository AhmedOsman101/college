# ADR 0001 — Canvas + GraphicsContext instead of JavaFX Shape nodes

- **Status:** accepted
- **Date:** 2026-12-17

## Context

Lecture 1 describes a Swing drawing app storing an array of `MyShape` objects; Lecture 5 teaches JavaFX nodes. The official Assignment II spec mandates `abstract class Shape` with `draw(GraphicsContext gc)`, a `Canvas` in the centre of a `BorderPane`, and an `ArrayList<Shape>` in drawing order.

## Decision

Use a single `Canvas` with immediate-mode rendering. `Shape` subclasses implement `draw(GraphicsContext)`; the model is `ArrayList<Shape>`; no JavaFX `Shape`/`Node` objects represent drawing shapes.

## Consequences

- Hit-testing must be implemented by each shape's `contains(px, py)` — JavaFX hit-testing is not available.
- Selection highlighting and redraw are explicit (`gc` calls + clear-rectangle, then one loop over shapes).
- Satisfies the spec literally and keeps polymorphism visible in the redraw loop.
- Trading away scene-graph conveniences (CSS, binding, automatic redraw) is acceptable for this assignment.
