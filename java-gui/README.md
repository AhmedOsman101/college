# SmartPaint (BrightKids Software) - JavaFX paint program

Java 17+ and JavaFX 21. Packages:

| Package                 | Content                                                                                                                                                                                                                                                |
| ----------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `smartpaint.model`      | `Shape` (abstract), `CircleShape`, `RectangleShape`, `LineShape`, `TriangleShape`, `EllipseShape` (5th), interfaces `Movable` `Resizable` `Colorable` `Selectable`, enums `ShapeType` `Tool`, generic `Layer<T extends Shape>`, `TextLabel`, `Drawing` |
| `smartpaint.exceptions` | `InvalidShapeException` (checked), `ShapeNotSelectedException` (unchecked), `DrawingFileException` (checked, chained)                                                                                                                                  |
| `smartpaint.io`         | `DrawingFileManager` - save / open (one line per shape)                                                                                                                                                                                                |
| `smartpaint.ui`         | `SmartPaintApp` - BorderPane UI and mouse handlers                                                                                                                                                                                                     |
| `smartpaint.demo`       | `ErrorDemo` - console evidence for the damaged-file / exception-chaining (M4)                                                                                                                                                                          |
| `smartpaint.tests`      | `LogicTests` - automated checks of the logic                                                                                                                                                                                                           |

Start class: `smartpaint.Main`.

## Run

**Maven (easiest, any IDE):** `mvn javafx:run`

**IntelliJ IDEA:** File > Open > choose `pom.xml` > "Open as Project". Wait for Maven to download JavaFX, then run `smartpaint.Main`.

**NetBeans:** File > Open Project > choose this folder (Maven project). Run the project.

**Without Maven:** download the JavaFX SDK from openjfx.io, then
`javac --module-path <sdk>/lib --add-modules javafx.controls -d out $(find src -name "*.java")`
`java  --module-path <sdk>/lib --add-modules javafx.controls -cp out smartpaint.Main`
(on Windows use `dir /s /b src\*.java > files.txt` and `javac ... @files.txt`)

## How to use

1. Click a shape button (Circle, Rectangle, ...), then **drag** on the canvas. The Fill / Outline colour pickers are used for new shapes.
2. **Select** - click a shape (dashed blue outline); dragging does not move it. **Move** - drag the selected shape. **Resize** - type a factor (0.1 - 10; default 1.0), press Enter to confirm it, then click the shape/canvas to apply it once (factors below 1 shrink). **Recolor** - pick colours, click the shape.
3. **Delete** removes the selected shape. **Save** / **Open** use a text file, e.g. `CIRCLE;120;80;40;#FF0000;#000000;2`.
4. Errors appear in red in the status bar at the bottom; the program keeps running.

## Run the console checks

`java --module-path <sdk>/lib --add-modules javafx.controls -cp out smartpaint.tests.LogicTests`
`java --module-path <sdk>/lib --add-modules javafx.controls -cp out smartpaint.demo.ErrorDemo`

See `docs/` for the UML diagram, the test plan and the list of files changed for the 5th shape.
