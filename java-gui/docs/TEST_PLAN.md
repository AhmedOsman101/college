# SmartPaint test plan (criterion 1.9 / D4)

**How to use:** rows marked **AUTO** are run by `smartpaint.tests.LogicTests` (12 of 12 passed on 2026-12-17; T13 is added in Task 4).
Rows marked **UI** must be done by you in the running window: fill in "Actual", tick Pass/Fail and paste a screenshot.
The assignment asks for a screenshot for every row — the screenshot column is empty for you to fill.

Run the automated tests:

```bash
mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests
# or: mask test
```

## Normal cases

| # | Type | Input / action | Expected result | Actual result | Pass/Fail | Screenshot |
|---|------|----------------|-----------------|---------------|-----------|------------|
| T1 | AUTO | Create each of the 5 shape types and size it with a drag | Correct type, area > 0 (line area = 0) | All 5 created (circle, rectangle, line, triangle, ellipse) | Pass | ______ |
| T2 | AUTO | Two overlapping rectangles, click in the overlap | Top-most (last drawn) shape is selected; empty spot returns null | Front shape returned; empty spot null | Pass | ______ |
| T3 | AUTO | `moveBy(15, -10)` on a shape at (100, 100) | Shape is at (115, 90) | (115, 90) | Pass | ______ |
| T4 | AUTO | Resize circle (r = 10) by 2, set fill red | r = 20, area x4, fill red | r = 20, area x4, red | Pass | ______ |
| T5 | AUTO | Save 5 shapes, then open the file | Same 5 shapes, no problems | 5 identical shapes | Pass | ______ |
| T6 | AUTO | `Layer<CircleShape>` from a mixed drawing; `TextLabel.moveBy` | Layer holds only circles; label moves | Layer size 2; label moved | Pass | ______ |
| T7 | UI | Draw circle, rectangle, line, triangle, ellipse with the mouse | 5 shapes appear in drawing order | | | ______ |
| T8 | UI | Select tool: click a shape; Move tool: drag it | Dashed blue outline; shape follows the mouse | | | ______ |
| T9 | UI | Select a shape, Resize tool, factor 2, click canvas | Shape twice as big | | | ______ |
| T10 | UI | Select a shape, choose colours, Recolor tool, click it | Fill and outline change | | | ______ |
| T13 | AUTO | Tiny circle (radius 0.004 after repeated `resize(0.1)`): save then open | Line keeps `0.004`; reopened shape has same radius | | | ______ |
| N1 | UI | Shape tool, single click (press + release, no movement) | Default-size shape added at click point | | | ______ |
| N1b | UI | Shape tool, 1 px drag | Default-size shape added (same as N1) | | | ______ |

## Error cases

| # | Type | Input / action | Expected result | Actual result | Pass/Fail | Screenshot |
|---|------|----------------|-----------------|---------------|-----------|------------|
| E1 | AUTO | Zero-size drag (click without moving) / negative radius | `InvalidShapeException`, message about size | "Invalid size: radius must be greater than zero (got 0)." | Pass | ______ |
| E2 | AUTO | Resize factor 0.05, 11, 0, -2, NaN | All rejected, shape unchanged; 0.1 and 10 accepted | 5 of 5 rejected | Pass | ______ |
| E3 | AUTO | `getSelected()` / delete with nothing selected | `ShapeNotSelectedException`, nothing deleted | Both thrown, shape count still 1 | Pass | ______ |
| E4 | AUTO | Open a damaged file (bad number, unknown type, missing value, bad colour, negative radius) | Program continues; good lines loaded; bad lines reported with line number and cause | 2 shapes loaded, 5 problems ("Line 2: ... NumberFormatException" etc.) | Pass | ______ |
| E5 | AUTO | Open a file that does not exist | `DrawingFileException` chaining the `IOException` | Cause = `NoSuchFileException` | Pass | ______ |
| E6 | AUTO | Save to an impossible path | `DrawingFileException`, program keeps running | Message returned, cause is an IOException | Pass | ______ |
| E7 | UI | Resize tool, factor box contains `abc` | Red status message "must be a number..." | | | ______ |
| E8 | UI | Click Delete / Move / Resize / Recolor with nothing selected | Red status message "No shape is selected..." | | | ______ |

## Evaluation paragraph (D4) — write in your own words

Points to make: every event handler has `try/catch/finally`; the status bar shows a clear message and the program never closes by itself;
`finally` always resets the cursor and redraws; Save and Open use try-with-resources, so the file is closed even when an exception happens
(a `finally { out.close(); }` would also work but is longer and easy to forget); a damaged line is skipped instead of stopping the whole Open;
the original `IOException` / `NumberFormatException` is kept with exception chaining. Limits to mention honestly: a file with
broken text encoding is rejected as a whole; messages are in English only.

Console evidence for M4: run `mask demo` (`smartpaint.demo.ErrorDemo`) and screenshot the output (`getMessage()` and `getCause()`).
