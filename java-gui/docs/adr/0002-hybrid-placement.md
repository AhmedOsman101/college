# ADR 0002 — Click-to-place plus press-drag-to-size

- **Status:** accepted
- **Date:** 2026-12-17

## Context

`ShapeType.create(x, y)` takes only a point, and `Tool` has a separate `MOVE` value. Lecture 1 says the user clicks to draw; paint programs conventionally drag out a shape. The user wants both behaviours.

## Decision

A shape-tool **single click** (press and release at the same point) creates a default-size shape at that point. A **press-drag-release** with movement defines the shape from the drag bounds. `MOVE` remains a separate tool for moving existing shapes.

## Consequences

- `Shape` subclasses need a default-size constructor and a way to redefine geometry from two points (e.g. `defineByDrag(x1,y1,x2,y2)`), plus `getParams()`/`setParams()` for file round-trip.
- Drag definition must reject zero/negative size with `InvalidShapeException`.
- UI hint for students: "click = quick shape, drag = choose size".
