# SmartPaint — test plan skeleton (criterion 1.9 / D4)

Fill **Actual result**, **Pass/Fail** and **Screenshot** yourself while running the app. At least 8 cases, at least 4 error cases, each with a screenshot.

Run the app: `cd java-gui && mvn -o compile && mvn javafx:run` (or open `pom.xml` in your IDE).

## Normal cases

| # | Input / action | Expected result | Actual result | Pass/Fail | Screenshot |
| --- | --- | --- | --- | --- | --- |
| N1 | Click Circle tool, single click on empty canvas | Default-size circle appears at click point | | | |
| N2 | Choose Rectangle tool, press-drag-release over an area | Rectangle spans the dragged bounds | | | |
| N3 | Draw Line and Triangle; redraw occurs | All appear in drawing order; line area = 0 | | | |
| N4 | Draw two overlapping shapes, Select tool, click overlap | Top-most (last drawn) shape is selected | | | |
| N5 | Move tool, drag selected shape | Shape follows pointer; `x`,`y` update | | | |
| N6 | Resize tool, factor `2`, click selected shape | Shape doubles; area scales as expected | | | |
| N7 | Recolor tool, pick fill + outline, click shape | Fill and outline change to picked colours | | | |
| N8 | Save to a file, Open it again | All shapes return with geometry and colours intact | | | |

## Error cases

| # | Input / action | Expected result | Actual result | Pass/Fail | Screenshot |
| --- | --- | --- | --- | --- | --- |
| E1 | Zero-size drag / click with no movement | `InvalidShapeException`; status message; no shape added | | | |
| E2 | Resize factor `0.05`, `11`, `0`, `abc` | All rejected with clear status; shape unchanged | | | |
| E3 | Click Delete / Move / Resize / Recolor with no selection | `ShapeNotSelectedException`; red status; no crash | | | |
| E4 | Open a damaged file (bad number, unknown type, missing field, bad colour) | Good lines load; each bad line reported with its line number | | | |
| E5 | Open a non-existent path | `DrawingFileException` wrapping `IOException`; status message | | | |
| E6 | Save to an impossible path | `DrawingFileException`; status message; app keeps running | | | |
| E7 | Clear selection, then redraw | No stale selection outline remains | | | |
| E8 | Press-drag outside canvas then release | No shape added or shape clamped; no crash | | | |

## Evaluation paragraph (fill after running)

How gracefully does the program handle errors? Does every handler catch and keep running? Does `finally` always reset the cursor and redraw? Are files closed even on failure (try-with-resources vs `finally`)? What remains imperfect?
