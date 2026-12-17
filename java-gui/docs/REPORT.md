# SmartPaint — Report skeleton

> Fill each section in your own words. Paste code snippets and screenshots where marked. The examiner checks the evidence map in `SPEC.md` §7; keep one section per criterion, in this order.

## 0. Cover

- Student name / section: ______
- Project: SmartPaint (BrightKids Software), Assignment II, hand-in 2026-12-25
- How to run: `mvn -o compile` then `mvn javafx:run` (or open `pom.xml` in IntelliJ/NetBeans)

## 1. P5 — Core concepts (code snippets + explanation)

Explain, with an example taken from **your** code and a short snippet for each:

- Abstract class — snippet from `Shape` (abstract methods); why it cannot be instantiated.
- Polymorphism — snippet of the redraw loop over `Shape`; which `draw()` runs and why.
- Interface — snippet from `Movable` / `Colorable`; how `Shape` and `TextLabel` both use it.
- Enum — snippet from `ShapeType` or `Tool`; what the constants represent.

## 2. P6 — Shape hierarchy, interfaces, enums, ArrayList

- Snippet: `Shape` fields + concrete `moveBy` / `setFill` / `setStroke` / `toString`.
- Snippet: one interface and `implements` clause.
- Snippet: both enums, including `ShapeType.create(x, y)`.
- Snippet: `Drawing`'s `ArrayList<Shape>` and `findShapeAt`.
- Screenshots: drawing **each** of the four required shapes (4 images).

## 3. M3 — Generic class and polymorphism

- Snippet: `Layer<T extends Shape>` and how it is used.
- Snippet: redraw loop, `findShapeAt`, `resize`, recolor through `Shape`/interface references.
- Explain why no `if`/`instanceof` chain on shape type is needed.
- Screenshots: select, move, resize, recolor **before/after** pairs.

## 4. D3 — Extensibility (fifth shape)

- Changed files: ______ (must match the diff; aim for one new subclass + one enum constant).
- Screenshot of `EllipseShape` on the canvas.
- Explain extensibility, maintainability, reusability in your own words (Open/Closed, localised maths, interfaces reused by `TextLabel`, generic `Layer`).

## 5. P7 — Exception hierarchy

```text
Throwable
└── Exception
    ├── InvalidShapeException   (checked)
    ├── DrawingFileException    (checked, holds cause)
    └── RuntimeException
        └── ShapeNotSelectedException (unchecked)
```

- Explain `try` / `catch` / `finally` and where `finally` resets the cursor and redraws.

## 6. P8 — Exception handling in handlers

- List the handlers (`setOnMousePressed`, `setOnMouseDragged`, `setOnMouseReleased`, and button handlers) with the line where each exception is caught.
- Screenshots: status bar for non-numeric resize factor; Delete/Move/Resize/Recolor with no selection.

## 7. M4 — Custom exceptions and chaining

- Snippets: all three exception classes, especially `DrawingFileException(String, Throwable)`.
- Console output showing `getMessage()` and `getCause()` for a damaged file.
- Explain what the cause is (`NumberFormatException` / `IOException`).

## 8. D4 — Testing and evaluation

- Completed table from `TEST_PLAN.md` (≥8 rows, ≥4 error rows, screenshots filled).
- Evaluation paragraph: graceful failure, resource cleanup with try-with-resources vs `finally`, known limits.

## 9. Task 2

Handwritten in the assignment PDF, one answer per box, ≤6 lines, typed answers not accepted. Use `docs/Task2_study_notes.md` / `.tmp/Task2_Answers.pdf` only as a study aid and verify each answer before copying.
