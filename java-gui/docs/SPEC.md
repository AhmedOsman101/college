# SmartPaint — Specification

**Status:** agreed (source of truth: official Assignment II PDF)
**Date:** 2026-12-17
**Hand-in:** 2026-12-25

## 1. Source precedence

1. **Binding:** `~/Documents/Semester-1/Java Programming II/Assignments/Assignment 2/Assignment II JAVA II 2027 .pdf` (6 pages; Task 1 + Task 2).
2. **Binding user decisions:** see §2.
3. **Context only:** Lecture 1 (Swing `JDesktopPane`/`JInternalFrames`, array of `MyShape`, separate controls window, click-to-draw) — explicitly **not valid** as written; only behaviours that map to JavaFX were considered, and the official spec supersedes them. Lecture 5 (JavaFX, `Canvas`, event handlers).
4. **Not a source of truth:** the textbook.

## 2. Settled decisions

| ID | Decision |
| --- | --- |
| D1 | One JavaFX program. Swing structure from Lecture 1 is not used. |
| D2 | JavaFX `Canvas` + `GraphicsContext` immediate-mode rendering; no JavaFX `Shape` nodes. |
| D3 | Maven project (`pom.xml`) with OpenJFX 21, JDK 21; importable into IntelliJ or NetBeans; zip at submission. |
| D4 | Fifth shape = `EllipseShape`, added as one subclass + one `ShapeType` constant. |
| D5 | Hybrid placement: single click places a **default-size** shape; press-drag-release defines the shape's bounds/size. |
| D6 | This session produces specs/plans/document skeletons only; implementation and handwritten Task 2 are done later. |
| D7 | Single window: `BorderPane` (toolbar / canvas / status). No MDI, no multiple documents, no separate controls window. |
| D8 | Adopt and harden the teammate's `.tmp` project (ADR 0003); do not rebuild from scratch. |

## 3. Goal

Build **SmartPaint** for BrightKids Software: a safe educational paint program where a user draws four (later five) shapes on a canvas, and selects, moves, resizes, recolors and deletes them, with save/open to a text file and clear, non-crashing error handling. The design must demonstrate inheritance, interfaces, enums, generics, an `ArrayList`, polymorphism and custom exceptions.

## 4. Functional requirements

**FR-1 — Shape hierarchy [P5, P6].** `abstract class Shape` with `protected` fields `id`, `x`, `y`, `fillColor`, `strokeColor`, `strokeWidth`, `selected`. Concrete methods: `moveBy(double dx, double dy)`, `setFill(Color)`, `setStroke(Color)`, `toString()`. Abstract methods: `draw(GraphicsContext gc)`, `contains(double px, double py)`, `resize(double factor) throws InvalidShapeException`, `area()`, `getType()`. Concrete subclasses, each calling `super(...)` and overriding all abstract methods: `CircleShape`, `RectangleShape`, `LineShape`, `TriangleShape`, plus `EllipseShape` (D4).

**FR-2 — Interfaces and non-shape implementor [P6, M3].** Interfaces `Movable`, `Resizable`, `Colorable`, `Selectable`, implemented by `Shape`. `Resizable.resize(double)` declares `throws InvalidShapeException`. At least one non-shape class implements an interface (`TextLabel implements Movable, Colorable`). One generic class `Layer<T extends Shape>` that stores and returns shapes.

**FR-3 — Enums [P6].** `ShapeType { CIRCLE, RECTANGLE, LINE, TRIANGLE }` with a `label` field, constructor, `create(double x, double y)` returning a new shape, and a name-lookup used by the file reader. `Tool { DRAW, SELECT, MOVE, RESIZE, RECOLOR }`; toolbar buttons for tools are built by looping over `Tool.values()` (shape buttons likewise over `ShapeType.values()`).

**FR-4 — Drawing model [P6].** `class Drawing` holds `ArrayList<Shape>` in drawing order (= z-order). Methods `add`, `remove`, `clear`, `getSelected()`, `findShapeAt(double x, double y)`; `findShapeAt` iterates **from the end** so the top-most shape wins.

**FR-5 — Polymorphism [M3].** Redraw is one loop calling `draw(gc)` on every `Shape` reference. Select / move / resize / recolor operate through `Shape` or interface references only — **no `if`/`instanceof` chain on concrete shape type** in application logic.

**FR-6 — UI [P6/P8].** `BorderPane`: top `HBox` toolbar, center `Canvas`, bottom status `Label`. Toolbar: shape buttons, tool buttons, two `ColorPicker`s (fill and outline), resize `TextField` (factor), `Delete`, `Save`, `Open`. Mouse handlers: `setOnMousePressed`, `setOnMouseDragged`, `setOnMouseReleased`.

**FR-7 — Interaction (D5).**
- Shape tool + single click → `ShapeType.create(x, y)` with default size.
- Shape tool + press-drag-release → shape defined by drag bounds (start point + current point).
- `SELECT`: click → `findShapeAt` selects top-most, shows selection state; clicking empty space clears selection.
- `MOVE`: drag a selected shape → `moveBy(dx, dy)`.
- `RESIZE`: factor from `TextField`, applied via `shape.resize(factor)`; valid range **0.1–10 inclusive**.
- `RECOLOR`: apply the two `ColorPicker` values via `setFill` / `setStroke`.
- `Delete`: remove selected shape.
- Status label reports successes and all errors.

**FR-8 — Exceptions [P7, P8, M4].**
- `InvalidShapeException` — **checked**, thrown for zero/negative size and resize factor outside 0.1–10.
- `ShapeNotSelectedException` — **unchecked**, thrown when Move/Resize/Recolor/Delete has no selection.
- `DrawingFileException` — **checked**, with `(String message, Throwable cause)` constructor, wrapping the original `IOException` or `NumberFormatException`.
- Every event handler uses `try`/`catch`/`finally`; `catch` writes a clear message to the status label; `finally` resets the cursor **and** redraws the canvas.
- Resize `TextField` validates input and catches `NumberFormatException`.
- A damaged file never crashes: bad lines are skipped/reported **with their line number**.

**FR-9 — File I/O [P6, P8, M4].** Save/Open use try-with-resources (`PrintWriter` / `Scanner` or `BufferedReader`). One line per shape, semicolon-separated, canonical form:

```
TYPE;geometric fields;fill;#stroke;width
CIRCLE;120;80;40;#FF0000;#000000;2
RECTANGLE;x;y;w;h;fill;stroke;width
LINE;x1;y1;x2;y2;fill;stroke;width
TRIANGLE;x;y;side;fill;stroke;width
ELLIPSE;cx;cy;rx;ry;fill;stroke;width
```

The exact per-type field layout must match the implementation's `toFileLine()` / `setParams()` pair and round-trip every shape.

**FR-10 — Extensibility [D3].** Adding a fifth shape must require only a new `Shape` subclass and one new `ShapeType` constant. Report must list **every changed file** and show a screenshot of the new shape.

**FR-11 — Testing [D4].** Test plan with at least **8** cases, at least **4** error cases, each with input, expected result, actual result, pass/fail and screenshot.

## 5. Deliverables

- Zipped NetBeans/IntelliJ project that compiles and runs without errors.
- UML class diagram: abstract class, subclasses, interfaces, enums, generic class, exception classes.
- Report with one section per criterion and the required evidence from the assignment's evidence map (P5, P6, M3, D3, P7, P8, M4, D4).
- Live 5-minute demonstration + questions on the code.
- Task 1 code + Task 2 **handwritten** answers (≤6 lines each; typed answers are not accepted).

## 6. Out of scope

Brush/freehand, undo/redo, multiple documents or internal frames, save formats other than the specified text file, PNG export, networking.

## 7. Criterion → requirement → evidence trace

| Criterion | Requirements | Evidence |
| --- | --- | --- |
| P5 | FR-1, FR-5 | Code snippets + own-words explanation of polymorphism/abstract/interface/enum |
| P6 | FR-1, FR-2, FR-3, FR-4 | Shape code, one interface, enums, `ArrayList<Shape>`; screenshots of 4 shapes drawn |
| M3 | FR-2, FR-5 | Generic class + polymorphic redraw/select/resize; before/after screenshots |
| D3 | FR-10 | Changed-file list + screenshot of 5th shape |
| P7 | FR-8 | Exception hierarchy diagram + try/catch/finally explanation |
| P8 | FR-6, FR-8 | Handler catch sites + status-message screenshots |
| M4 | FR-8, FR-9 | `getMessage()` / `getCause()` console output for a damaged file |
| D4 | FR-11 | Completed test table + evaluation paragraph |

## 8. Known environment facts

- JDK 21.0.12 default; JDK 17 also installed. OpenJFX 21.0.5 artifacts are already in `~/.m2`.
- `mvn -o compile` works in the teammate project; `mvn -o clean` currently fails because the local `maven-clean-plugin:3.2.0` is missing `org.apache.maven.shared.utils.Os`. Use `mvn -o compile`, or repair the local plugin before relying on `clean`.
- The teammate's `Task2_Answers.pdf` is a typed **study aid only**; Task 2 must be copied by hand into the assignment PDF, and its answers should be verified before copying.
