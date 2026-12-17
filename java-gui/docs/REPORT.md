# SmartPaint — Report

> Each section corresponds to one criterion from the Assignment II evidence map.
> Code snippets are copied from the implementation; screenshots are placeholders for you to capture.

---

## 0. Cover

- **Student name / section:** ______
- **Project:** SmartPaint (BrightKids Software), Assignment II, hand-in 2026-12-25
- **How to run:** `mvn -o compile` then `mvn javafx:run` (or open `pom.xml` in IntelliJ/NetBeans)
- **Git branch:** `java-gui/smartpaint-hardening`
- **Java version:** 21.0.12 (OpenJFX 21.0.5 via Maven)

---

## 1. P5 — Core concepts

### 1.1 Abstract class

**Snippet (Shape.java:17, 58-82):**

```java
public abstract class Shape implements Movable, Resizable, Colorable, Selectable {
    // ... fields ...
    public abstract void draw(GraphicsContext gc);
    public abstract boolean contains(double px, double py);
    public abstract void resize(double factor) throws InvalidShapeException;
    public abstract double area();
    public abstract ShapeType getType();
    public abstract double[] getParams();
    public abstract void setParams(double[] params) throws InvalidShapeException;
    public abstract void defineByDrag(double x0, double y0, double x1, double y1)
            throws InvalidShapeException;
    // concrete: moveBy, setFill, setStroke, setSelected, toString ...
}
```

**Why it cannot be instantiated:** It declares abstract methods without bodies (`draw`, `contains`, `resize`, `area`, `getType`, `getParams`, `setParams`, `defineByDrag`). The Java compiler enforces that any non-abstract subclass must implement all of them, so `new Shape(...)` is a compile-time error.

### 1.2 Polymorphism

**Snippet (SmartPaintApp.java:425-430):**

```java
private void redraw() {
    GraphicsContext gc = canvas.getGraphicsContext2D();
    gc.setFill(Color.WHITE);
    gc.fillRect(0, 0, canvas.getWidth(), canvas.getHeight());
    for (Shape shape : drawing.getShapes()) {
        shape.draw(gc);               // dynamic dispatch
    }
    if (preview != null) {
        preview.draw(gc);
    }
}
```

**Explanation:** The loop variable `shape` has static type `Shape`, but at runtime it holds a `CircleShape`, `RectangleShape`, `LineShape`, `TriangleShape`, or `EllipseShape`. The JVM chooses the **actual object's** `draw` method — this is **runtime (dynamic) method dispatch**. The same loop works for any new `Shape` subclass without changes.

### 1.3 Interface

**Snippets:**

*Movable.java:4-5*
```java
public interface Movable {
    void moveBy(double dx, double dy);
}
```

*Colorable.java:6-9*
```java
public interface Colorable {
    void setFill(Color color);
    void setStroke(Color color);
}
```

*Shape.java:17* — `Shape implements Movable, Resizable, Colorable, Selectable`

*TextLabel.java:12-13* — `public class TextLabel implements Movable, Colorable`

**Explanation:** `Movable` and `Colorable` are **capabilities** (can-do relations), not `is-a` hierarchies. `TextLabel` is **not** a `Shape`, so it cannot extend `Shape`, but it **can** implement `Movable` and `Colorable`. A `Movable` reference can point to a `Shape` or a `TextLabel`, enabling polymorphism without inheriting unwanted state (`id`, `area()`, etc.). This is why an **interface** is required — an abstract class would force single inheritance and bring in the `Shape` state.

### 1.4 Enum

**Snippet (ShapeType.java:13-17, 37-40):**

```java
public enum ShapeType {
    CIRCLE("Circle", (x, y) -> new CircleShape(x, y, 40)),
    RECTANGLE("Rectangle", (x, y) -> new RectangleShape(x, y, 80, 50)),
    LINE("Line", (x, y) -> new LineShape(x, y, 80, 0)),
    TRIANGLE("Triangle", (x, y) -> new TriangleShape(x, y, 80, 70)),
    ELLIPSE("Ellipse", (x, y) -> new EllipseShape(x, y, 50, 30)); // 5th shape

    private final String label;
    private final ShapeFactory factory;

    public Shape create(double x, double y) throws InvalidShapeException {
        return factory.make(x, y);
    }
}
```

**Snippet (Tool.java:5-9):**

```java
public enum Tool {
    DRAW("Draw", "Drag on the canvas to draw the chosen shape"),
    SELECT("Select", "Click a shape to select it"),
    MOVE("Move", "Drag the selected shape"),
    RESIZE("Resize", "Click: apply the factor box once; drag or scroll to resize"),
    RECOLOR("Recolor", "Click: apply the fill and outline colours to the selected shape");
    // ...
}
```

**Explanation:** Each enum constant holds a label (shown on toolbar buttons) and a behaviour (factory or hint). The toolbar is built by looping `ShapeType.values()` and `Tool.values()` — adding a 6th shape or tool means adding **one constant only**.

---

## 2. P6 — Shape hierarchy, interfaces, enums, ArrayList

### 2.1 Shape fields + concrete methods

**Snippet (Shape.java:28-34, 88-116, 152-156):**

```java
protected final int id;
protected double x;
protected double y;
protected Color fillColor;
protected Color strokeColor;
protected double strokeWidth;
protected boolean selected;

// concrete methods shared by all shapes
@Override public void moveBy(double dx, double dy) { this.x += dx; this.y += dy; }
@Override public void setFill(Color color) { this.fillColor = color; }
@Override public void setStroke(Color color) { this.strokeColor = color; }
@Override public void setSelected(boolean selected) { this.selected = selected; }

@Override public String toString() {
    return String.format(Locale.ROOT, "%s #%d at (%.0f, %.0f), area %.1f",
        getType().getLabel(), id, x, y, area());
}
```

### 2.2 Interface + implements

**Snippet (Shape.java:17):**

```java
public abstract class Shape implements Movable, Resizable, Colorable, Selectable { ... }
```

**Snippet (TextLabel.java:12):**

```java
public class TextLabel implements Movable, Colorable { ... }
```

### 2.3 Enums with factory

**Snippet (ShapeType.java:38-40):**

```java
public Shape create(double x, double y) throws InvalidShapeException {
    return factory.make(x, y);
}
```

**Snippet (Tool.java:5-9, 19-25):**

```java
public enum Tool {
    DRAW("Draw", "Drag on the canvas to draw the chosen shape"),
    SELECT("Select", "Click a shape to select it"),
    MOVE("Move", "Drag the selected shape"),
    RESIZE("Resize", "Click: apply the factor box once; drag or scroll to resize"),
    RECOLOR("Recolor", "Click: apply the fill and outline colours to the selected shape");

    private final String label;
    private final String hint;
    // getLabel(), getHint()
}
```

### 2.4 Drawing's ArrayList and findShapeAt

**Snippet (Drawing.java:14, 85-92):**

```java
private final ArrayList<Shape> shapes = new ArrayList<>();

public Shape findShapeAt(double px, double py) {
    for (int i = shapes.size() - 1; i >= 0; i--) { // reverse = top-most wins
        if (shapes.get(i).contains(px, py)) {
            return shapes.get(i);
        }
    }
    return null;
}
```

**Why reverse loop matters:** The list order is the drawing order (z-order). The last element was drawn last and is visually on top. Searching from the end returns the shape the user *sees* at that point.

### 2.5 Screenshots (placeholders)

| Shape | Screenshot |
|-------|------------|
| Circle | `docs/screenshots/circle.png` |
| Rectangle | `docs/screenshots/rectangle.png` |
| Line | `docs/screenshots/line.png` |
| Triangle | `docs/screenshots/triangle.png` |
| Ellipse (5th) | `docs/screenshots/ellipse.png` |

---

## 3. M3 — Generic class and polymorphism

### 3.1 Layer\<T extends Shape>

**Snippet (Layer.java:12-15, 21-26, 53-56):**

```java
public class Layer<T extends Shape> implements Iterable<T> {
    private final String name;
    private final ArrayList<T> items = new ArrayList<>();

    public void add(T item) { items.add(item); }
    public T get(int index) { return items.get(index); }
    public List<T> getAll() { return Collections.unmodifiableList(items); }
    public double totalArea() { /* sum of item.area() */ }

    @Override public Iterator<T> iterator() { return items.iterator(); }
}
```

**Usage (Drawing.java:100-109):**

```java
public <T extends Shape> Layer<T> layerOf(Class<T> type, String layerName) {
    Layer<T> layer = new Layer<>(layerName);
    for (Shape s : shapes) {
        if (type.isInstance(s)) {
            layer.add(type.cast(s)); // no unchecked cast warning
        }
    }
    return layer;
}
```

### 3.2 Polymorphic operations

| Operation | Code | Explanation |
|-----------|------|-------------|
| Redraw | `for (Shape s : shapes) s.draw(gc);` | Each shape paints itself |
| Select | `Shape hit = drawing.findShapeAt(x, y);` | `contains` is abstract, called on `Shape` ref |
| Move | `Movable m = drawing.getSelected(); m.moveBy(dx, dy);` | Through `Movable` interface |
| Resize | `Resizable r = drawing.getSelected(); r.resize(factor);` | Through `Resizable` interface |
| Recolor | `Colorable c = drawing.getSelected(); c.setFill(...);` | Through `Colorable` interface |

**No `if`/`instanceof` chain:** The type-specific logic lives inside each subclass (`CircleShape.contains`, `RectangleShape.resize`, etc.). The application code only uses the supertype/interface references.

### 3.3 Screenshots (placeholders)

| Operation | Before | After |
|-----------|--------|-------|
| Select | `docs/screenshots/select-before.png` | `docs/screenshots/select-after.png` |
| Move | `docs/screenshots/move-before.png` | `docs/screenshots/move-after.png` |
| Resize (drag) | `docs/screenshots/resize-before.png` | `docs/screenshots/resize-after.png` |
| Recolor | `docs/screenshots/recolor-before.png` | `docs/screenshots/recolor-after.png` |

---

## 4. D3 — Extensibility (fifth shape)

### 4.1 Changed files

| File | Change |
|------|--------|
| `src/main/java/smartpaint/model/EllipseShape.java` | **New file** — implements `Shape` for ellipses |
| `src/main/java/smartpaint/model/ShapeType.java:17` | Added `ELLIPSE("Ellipse", (x, y) -> new EllipseShape(x, y, 50, 30))` |

No other files changed — `Drawing`, `DrawingFileManager`, `SmartPaintApp` all work through `Shape`/`ShapeType` abstractions.

### 4.2 Screenshot

`docs/screenshots/ellipse.png` — Ellipse drawn on the canvas.

### 4.3 Explanation

**Extensibility:** Adding `EllipseShape` required **one new class + one enum constant**. The toolbar, save/open, select, move, resize, recolor all work automatically because they operate on `Shape` references and `ShapeType.values()` loops.

**Maintainability:** Each shape's geometry is localised to its own class. Changing how a circle is hit-tested or resized does not touch any other file.

**Reusability:** The four interfaces (`Movable`, `Resizable`, `Colorable`, `Selectable`) are implemented by `Shape` **and** by `TextLabel` (a non-shape). The generic `Layer<T extends Shape>` works for any shape type without casting. The Open/Closed Principle is satisfied: open for extension (new shapes), closed for modification (existing code untouched).

---

## 5. P7 — Exception hierarchy

```text
Throwable
└── Exception
    ├── InvalidShapeException   (checked)
    ├── DrawingFileException    (checked, holds cause)
    └── RuntimeException
        └── ShapeNotSelectedException (unchecked)
```

**Source snippets:**

*InvalidShapeException.java:8-16*
```java
public class InvalidShapeException extends Exception {
    public InvalidShapeException(String message) { super(message); }
    public InvalidShapeException(String message, Throwable cause) { super(message, cause); }
}
```

*ShapeNotSelectedException.java:9-13*
```java
public class ShapeNotSelectedException extends RuntimeException {
    public ShapeNotSelectedException() {
        super("No shape is selected. Click a shape with the Select tool first.");
    }
}
```

*DrawingFileException.java:8-16*
```java
public class DrawingFileException extends Exception {
    public DrawingFileException(String message) { super(message); }
    public DrawingFileException(String message, Throwable cause) { super(message, cause); }
}
```

### 5.1 try / catch / finally

Every event handler in `SmartPaintApp` follows the pattern:

```java
private void handlePressed(MouseEvent e) {
    try {
        // ... logic that may throw InvalidShapeException or ShapeNotSelectedException ...
    } catch (InvalidShapeException ex) {
        showError(ex.getMessage());
    } catch (ShapeNotSelectedException ex) {
        showError(ex.getMessage());
    } catch (RuntimeException ex) {
        showError("Something went wrong: " + ex.getMessage());
    } finally {
        resetCursorAndRedraw(); // cursor + redraw ALWAYS runs
    }
}
```

`resetCursorAndRedraw()` (SmartPaintApp.java:438-444):

```java
private void resetCursorAndRedraw() {
    canvas.setCursor(Cursor.DEFAULT);
    if (stage != null && stage.getScene() != null) {
        stage.getScene().setCursor(Cursor.DEFAULT);
    }
    redraw();
}
```

**Why this matters:** The `finally` block runs **even after `return` or an exception**. The cursor is never left as "wait", and the canvas is always refreshed to match the model.

---

## 6. P8 — Exception handling in handlers

### 6.1 Handlers and caught exceptions

| Handler | Catches | Line (SmartPaintApp.java) |
|---------|---------|---------------------------|
| `handlePressed` | `InvalidShapeException`, `ShapeNotSelectedException`, `RuntimeException` | 210-218 |
| `handleDragged` | `ShapeNotSelectedException`, `InvalidShapeException`, `RuntimeException` | 255-263 |
| `handleReleased` | `InvalidShapeException`, `RuntimeException` | 287-295 |
| `handleScrolled` | `InvalidShapeException`, `ShapeNotSelectedException`, `RuntimeException` | 328-336 |
| `handleFactorField` | `InvalidShapeException`, `RuntimeException` | 349-357 |
| `handleDelete` | `ShapeNotSelectedException`, `RuntimeException` | 363-371 |
| `handleSave` | `DrawingFileException`, `RuntimeException` | 390-394 |
| `handleOpen` | `DrawingFileException`, `RuntimeException` | 420-424 |
| `handleShapeButton` | `RuntimeException` | 165-173 |
| `handleToolButton` | `RuntimeException` | 176-184 |

### 6.2 Screenshots (placeholders)

| Scenario | Expected status | Screenshot |
|----------|-----------------|------------|
| Factor box = `abc`, press Enter | Red: "The resize factor must be a number between 0.1 and 10..." | `docs/screenshots/error-factor.png` |
| Delete with no selection | Red: "No shape is selected. Click a shape with the Select tool first." | `docs/screenshots/error-delete.png` |
| Move with no selection | Red: "No shape is selected..." | `docs/screenshots/error-move.png` |
| Resize (click) with no selection | Red: "No shape is selected..." | `docs/screenshots/error-resize.png` |
| Recolor with no selection | Red: "No shape is selected..." | `docs/screenshots/error-recolor.png` |
| Wheel scroll with no selection | Red: "No shape is selected..." | `docs/screenshots/error-wheel.png` |

---

## 7. M4 — Custom exceptions and chaining

### 7.1 Exception classes with chaining

**All three shown in §5 above.** Key point: `DrawingFileException` has a `(String, Throwable)` constructor and calls `super(message, cause)`.

### 7.2 Console output from `ErrorDemo`

```
=== Opening a damaged file ===
Shapes read: 2
Problems   : 5

getMessage(): Line 2: a number is not valid (For input string: "abc")
getCause()  : java.lang.NumberFormatException: For input string: "abc"

getMessage(): Line 3: unknown shape type 'HEXAGON'
getCause()  : java.lang.IllegalArgumentException: No enum constant smartpaint.model.ShapeType.HEXAGON

getMessage(): Line 4: RECTANGLE needs 8 values but has 7
getCause()  : null

getMessage(): Line 5: a colour is not valid
getCause()  : java.lang.IllegalArgumentException: Invalid color specification

getMessage(): Line 6: Invalid size: radius must be greater than zero (got -5.0).
getCause()  : smartpaint.exceptions.InvalidShapeException: Invalid size: radius must be greater than zero (got -5.0).

=== Opening a file that does not exist ===
getMessage(): Could not read 'does-not-exist.txt'. The file is missing or damaged.
getCause()  : java.nio.file.NoSuchFileException: does-not-exist.txt
```

### 7.3 Explanation

`getCause()` returns the **original** exception that triggered the problem:
- `NumberFormatException` for bad numbers in the file
- `IllegalArgumentException` for unknown shape types or invalid colours
- `InvalidShapeException` for negative/zero sizes read from the file
- `IOException` / `NoSuchFileException` for missing/unreadable files

The chaining is preserved because every `catch` wraps the original with `new DrawingFileException(message, cause)`.

---

## 8. D4 — Testing and evaluation

### 8.1 Test table

The completed table is in `docs/TEST_PLAN.md`:
- **14 automated cases** (T1–T6, T13, E1–E6) — all pass
- **10 UI cases** (T7–T10, N1, N1b, N2–N4, E7, E8) — fill Actual/Pass/Fail/Screenshot manually

Run: `mask test` (`mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests`)

### 8.2 Evaluation paragraph

Every event handler in SmartPaint wraps its logic in `try / catch / finally`. The `catch` blocks write a clear, user-facing message to the status bar (red for errors, green for info). The `finally` block **always** resets the mouse cursor to `DEFAULT` and calls `redraw()`, so the canvas never freezes in a "wait" state and the view always matches the model — even when an exception is thrown.

Save and Open use **try-with-resources** (`PrintWriter` / `BufferedReader`). This guarantees the file is closed even if an exception happens halfway through writing or reading. A `finally { out.close(); }` would also work but is longer, easier to forget, and doesn't handle the `PrintWriter` suppression of IO errors (we check `out.checkError()` explicitly).

A damaged file never crashes the program: `DrawingFileManager.open` reads line by line; a bad line is caught, wrapped in `DrawingFileException` with its line number, added to `LoadResult.problems()`, and the loop continues. The user sees a summary like "Opened 2 shapes, skipped 5 bad lines" and the console shows each `getMessage()` / `getCause()` pair.

**Honest limits:**
- The file format assumes UTF-8 text; a binary or mis-encoded file is rejected entirely.
- All messages are in English only (no i18n).
- The wheel-resize step factor (1.1×) is a fixed constant, not user-configurable.
- The canvas size is fixed (1150×560); very large drawings may need scroll/zoom (not implemented).
- Click-to-place uses a 2-pixel threshold; a deliberate tiny drag (1–2 px) still places a default-size shape, which may feel slightly "sticky" to a user expecting exact bounds.

---

## 9. Task 2 — Handwritten answers

**Handwritten in the assignment PDF** — one answer per box, ≤6 lines each. Typed answers are **not accepted**.

Use the study aid: `Task2_Answers.pdf` (model answers, one per Q1–Q8) to verify your wording before copying. Do not copy blindly; ensure each answer matches your own code's behaviour.

---

*Report generated from the implementation on branch `java-gui/smartpaint-hardening`, commit `ac73ef1` (Task 2) through `01147f9` (Task 4).*