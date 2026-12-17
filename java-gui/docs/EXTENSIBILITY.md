# Criterion 1.8 / D3 - Adding a fifth shape (EllipseShape)

The fifth shape was added by writing **one new subclass and one new enum constant**.

## Files changed

| File | Change |
|------|--------|
| `model/EllipseShape.java` | **NEW** - subclass of `Shape`, implements `draw`, `contains`, `resize`, `area`, `getType` (+ `getParams`, `setParams`, `defineByDrag`) |
| `model/ShapeType.java` | **ONE new line** - the constant `ELLIPSE("Ellipse", (x, y) -> new EllipseShape(x, y, 50, 30))` |

## Files that did NOT change (and why)

| File | Why no change was needed |
|------|--------------------------|
| `Shape.java`, interfaces | Ellipse just inherits / implements them. |
| `Drawing.java` | Works with `Shape` references, so it accepts any new subclass. |
| `SmartPaintApp.java` | The toolbar loops over `ShapeType.values()`, so the new button appears automatically; redraw/select/move/resize/recolor use `Shape` and interface references only. |
| `DrawingFileManager.java` | Reads the type name with `ShapeType.fromName(...)` and the number of size values from `shape.getParams()`, so Ellipse is saved and opened automatically. |

## Justification (use in your own words in the report)

* **Extensible** - open for extension, closed for modification: new behaviour = new class, not edits in old code (Open/Closed principle).
* **Maintainable** - each shape keeps its own maths in one class; a bug in the triangle can only be in `TriangleShape`.
* **Reusable** - `Movable` / `Colorable` are used by `Shape` and by the non-shape `TextLabel`; `Layer<T extends Shape>` works for every shape type.
