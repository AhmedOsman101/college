# SmartPaint Hardening Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use /subagent-driven-development (recommended) or /executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the existing teammate SmartPaint project fully satisfy Assignment II — working click-or-drag placement, complete spec-compliant handlers, lossless save/open, and finished evidence — then verify and package it for the 2026-12-25 hand-in.

**Architecture:** Keep the existing JavaFX `Canvas` + `GraphicsContext` design: `Shape` subclasses own their geometry and rendering, `Drawing` holds `ArrayList<Shape>` in z-order, `ShapeType`/`Tool` enums drive the toolbar, and all operations go through `Shape`/interface references. Changes are local fixes in the UI handlers, serializer, POM and documents, not a redesign.

**Tech Stack:** Java 21, OpenJFX 21.0.5, Maven 3.9.16, `exec-maven-plugin:3.6.3` (already in local `~/.m2`).

**Spec:** `docs/SPEC.md` (authoritative summary); official PDF at `~/Documents/Semester-1/Java Programming II/Assignments/Assignment 2/Assignment II JAVA II 2027 .pdf`. Baseline audit: `docs/adr/0003-adopt-and-harden.md`.

## Global Constraints

- Hand-in **2026-12-25**; handout 12-12-2026.
- Target **JDK 21**, OpenJFX **21.0.5**; compiler `release` may remain 17 (JDK 17+ is allowed) but consistency with JDK 21 is preferred.
- Exactly **4 required shapes** (circle, rectangle, line, triangle) + **1 extra** (`EllipseShape`; decision D4 in `docs/SPEC.md`, gesture in ADR 0002).
- Tools enum has exactly `DRAW, SELECT, MOVE, RESIZE, RECOLOR`; toolbar buttons built from `values()`.
- Resize factor valid range **0.1–10 inclusive**; zero/negative size and out-of-range factor throw `InvalidShapeException`.
- **`try`/`catch`/`finally` in every event handler**; `finally` resets cursor and redraws; catch writes a status message.
- `findShapeAt(x, y)` iterates `ArrayList<Shape>` **from the end** (top-most wins).
- Save/Open use **try-with-resources**; line format `TYPE;params;fill;stroke;width`, e.g. `CIRCLE;120;80;40;#FF0000;#000000;2`.
- Damaged file lines: report **line number**, skip bad line, keep app running.
- No `if`/`instanceof` chain on concrete shape type in application logic.
- Task 2: **8 answers, ≤6 lines each, handwritten**; typed answers not accepted.
- Test plan: **≥8 cases, ≥4 error cases**, each with input / expected / actual / pass-fail / screenshot.
- `mvn -o clean` is broken in this environment (local `maven-clean-plugin:3.2.0` lacks `org.apache.maven.shared.utils.Os`); use `mvn -o compile`. Do not add `clean` to verification commands.

## Review Focus

These five inputs are not covered by the existing 12 automated tests but are likely to break the app. Each is pinned to a task below.

1. Zero-delta click on a shape tool → must add a default-size shape, not show "Drag to draw a shape." (Task 2, test N1)
2. 1–2 px drag → must add a default-size shape, not a 1–2 px shape. (Task 2, test N1b)
3. Sub-0.005 shape after repeated `resize(0.1)` → save/open must preserve it, not turn it into `0.00` and reject it. (Task 4, test T13)
4. Select/Move/Resize/Recolor with no selection → `ShapeNotSelectedException` caught, red status, no crash. (Task 3, test E3)
5. Damaged file with good lines on both sides of the bad line → bad line reported with its number, good shapes still load. (Task 5, test E4)

---

### Task 1: Establish a green baseline and pin the test runner

**Files:**

- Modify: `.tmp/pom.xml` (plugins block, around L26–37)
- Modify: `.tmp/docs/TEST_PLAN.md` (run command near L9)

**Interfaces:**

- Consumes: `smartpaint.tests.LogicTests.main(String[])` — existing 12 assertions.
- Produces: `mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests` running offline without relying on Maven prefix resolution.

- [ ] **Step 1: Record the baseline** — run the documented command as-is:

```bash
cd /home/othman/work/college/java-gui/.tmp
mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests
```

Expected: PASS — **12 passed / 0 failed** (verified in this environment on 2026-12-17). `exec:3.6.3` is resolved from local `~/.m2` even though the POM does not declare it; warnings about missing install/deploy plugins are harmless.

- [ ] **Step 2: Pin the plugin** in `.tmp/pom.xml`: add `org.codehaus.mojo:exec-maven-plugin:3.6.3` to `<plugins>` (version already in local `~/.m2`). No configuration is needed; `-Dexec.mainClass` selects the class. Do not change any other plugin.

- [ ] **Step 3: Run tests again**

Run: `mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests`
Expected: PASS — still 12/0, no plugin-prefix warning for `exec`.

- [ ] **Step 4: Update `.tmp/docs/TEST_PLAN.md`** to use this exact command so the documented way to run tests matches the POM.

- [ ] **Step 5: Commit** `pom.xml` and `TEST_PLAN.md`.

---

### Task 2: Restore click-to-place while keeping drag-to-size

**Files:**

- Modify: `.tmp/src/main/java/smartpaint/ui/SmartPaintApp.java:248-264` (`handleReleased`), and `172-178` / `221-224` only if needed
- Modify: `.tmp/docs/TEST_PLAN.md` (add rows N1, N1b)

**Interfaces:**

- Consumes: `ShapeType.create(x, y)` (default-size shape), `Shape.defineByDrag(x1,y1,x2,y2) throws InvalidShapeException`, `Drawing.add(Shape)`, `Drawing.select(Shape)`, `showError(String)`, `showInfo(String)`, `resetCursorAndRedraw()`, fields `preview`, `startX`, `startY`.
- Produces: `handleReleased(MouseEvent e)` adds the default-size `preview` unchanged when pointer movement is under 2 px, otherwise applies `defineByDrag`; both paths keep try/catch/finally.

- [ ] **Step 1: Add the failing manual cases** to `TEST_PLAN.md`:

| # | Input / action | Expected result |
| --- | --- | --- |
| N1 | Shape tool, single click (press + release, no movement) | Default-size shape added at click point; status shows success |
| N1b | Shape tool, 1 px drag | Default-size shape added (same as N1) |

- [ ] **Step 2: Verify they fail before the fix** — run `mvn -o compile && mvn javafx:run`, click once on the canvas with the Circle tool.
Expected: FAIL — status says "Drag to draw a shape.", no shape appears (audit F1).

- [ ] **Step 3: Implement the click branch** in `handleReleased`: compute `hypot(e.getX()-startX, e.getY()-startY)`; when it is `< 2.0` and `preview != null`, call `drawing.add(preview)` and `drawing.select(preview)`, set `preview = null`, and report success. Leave the existing `defineByDrag` branch for real drags. Keep the exception handling and `finally` intact.

- [ ] **Step 4: Run both cases again** — expected: N1 and N1b PASS, and a normal long drag still draws to the dragged bounds.

- [ ] **Step 5: Capture screenshots** for N1 and N1b into `.tmp/docs/screenshots/` and link them from `TEST_PLAN.md`.

- [ ] **Step 6: Commit**.

---

### Task 3: Put try/catch/finally on the two toolbar-button handlers

**Files:**

- Modify: `.tmp/src/main/java/smartpaint/ui/SmartPaintApp.java:104-110` (shape buttons) and `124-128` (tool buttons)

**Interfaces:**

- Consumes: `Tool.values()`, `ShapeType.values()`, `showInfo(String)`, `showError(String)`, `resetCursorAndRedraw()` (L412–418), current tool/shape-type fields.
- Produces: named handlers `handleShapeButton(ShapeType type)` and `handleToolButton(Tool tool)`, each with `try`/`catch (Exception e)`/`finally` → `resetCursorAndRedraw()`; lambdas delegate to them.

- [ ] **Step 1: Add the failing review-focus case E3** to `TEST_PLAN.md`: with no selection, choose Resize, enter `2`, click the canvas → status shows `ShapeNotSelectedException` message and app keeps running. Also click every shape/tool button and confirm the status label updates.
Expected before fix: E3 already passes (its handler is compliant), but the toolbar-button clicks have no try/catch/finally and no redraw — mark evidence incomplete.

- [ ] **Step 2: Replace the two inline lambdas** with calls to the named handlers above. Match the pattern of `handleDelete()` (L284–295); do not change which field each button sets.

- [ ] **Step 3: Verify** — run `mvn -o compile && mvn javafx:run`, click every shape and tool button, then run E3, E1 and E2.
Expected: no crash, status message in each case, cursor reset and redraw after each click.

- [ ] **Step 4: Capture screenshots** for E3 and for one toolbar click, link from `TEST_PLAN.md`.

- [ ] **Step 5: Commit**.

---

### Task 4: Make numeric serialization lossless

**Files:**

- Modify: `.tmp/src/main/java/smartpaint/model/Shape.java:221-226` (`fmt`), `158-169` (`toFileLine`)
- Modify: `.tmp/src/main/java/smartpaint/io/DrawingFileManager.java:98-124` if parsing assumes two decimals
- Test: `.tmp/src/main/java/smartpaint/tests/LogicTests.java`

**Interfaces:**

- Consumes: `Shape.toFileLine()`, `abstract Shape.setParams(double[])`, `DrawingFileManager.save(Drawing, Path)` / `open(Path)` returning `LoadResult`, `Shape.resize(double)`.
- Produces: `toFileLine()` emits `Double.toString(value)` for geometric fields and stroke width; `parseLine` accepts the same text; status/display text may keep `%.2f`.

- [ ] **Step 1: Write the failing test T13** in `LogicTests.java`:

```java
static void t13TinyRoundTrip() throws Exception {
    Shape tiny = ShapeType.CIRCLE.create(100, 100);          // radius 40
    for (int i = 0; i < 4; i++) tiny.resize(0.1);             // radius 0.004, still valid
    String line = tiny.toFileLine();
    report("T13 precision", line.contains("0.004"), "line: " + line);
    Drawing d = new Drawing();
    d.add(tiny);
    Path f = Files.createTempFile("sp-tiny", ".txt");
    DrawingFileManager.save(d, f);
    LoadResult back = DrawingFileManager.open(f);
    double r = ((CircleShape) back.shapes().get(0)).getRadius();
    report("T13 round trip",
           back.problems().isEmpty() && back.shapes().size() == 1 && Math.abs(r - 0.004) < 1e-9,
           "radius after reload: " + r + ", problems: " + back.problems());
}

Register t13TinyRoundTrip(); in main next to t5SaveOpenRoundTrip().
```

- [ ] **Step 2: Run the test suite** (Task 1 command).
Expected: FAIL — current `fmt` produces `0.00`, so `line.contains("0.004")` is false.

- [ ] **Step 3: Change serialization** so file lines use `Double.toString(...)` (lossless) instead of `%.2f`; leave `fmt` for human-readable status text only if it is used there. Verify `setParams`/`setStrokeWidth` still reject `<= 0`.

- [ ] **Step 4: Run the suite again**.
Expected: PASS — all previous tests plus T13; a file written by the app can be reopened by the app.

- [ ] **Step 5: Commit**.

---

### Task 5: Complete the D4 evidence and evaluation

**Files:**

- Modify: `.tmp/docs/TEST_PLAN.md` (UI rows' Actual / Pass-Fail / Screenshot; evaluation paragraph at L39–45)
- Create/copy: `.tmp/docs/REPORT.md` from `docs/REPORT.md`, then fill sections 1–9

**Interfaces:**

- Consumes: all test rows from Tasks 2–4; `docs/REPORT.md` skeleton; `docs/adr/0001..0003.md` for rationale.
- Produces: ≥8 filled test rows including ≥4 error rows, each with screenshot; a written evaluation paragraph; a report with one section per criterion.

- [ ] **Step 1: Fill every Actual / Pass-Fail / Screenshot cell** in `TEST_PLAN.md` by running the cases. For E4, use a file with a bad line between two good ones and attach the console/status screenshot showing the line number.

- [ ] **Step 2: Write the evaluation paragraph in your own words** — replace the prompt at L39–45 with real text covering graceful failure, `finally` cursor reset/redraw, try-with-resources vs `finally`, and known limits.

- [ ] **Step 3: Copy `docs/REPORT.md` into `.tmp/docs/REPORT.md`** and fill each criterion section with snippets, explanations and screenshot links. Keep one section per criterion in the examiner's order.

- [ ] **Step 4: Check the count** — `grep -c '^| [NE][0-9]' .tmp/docs/TEST_PLAN.md` must be ≥8 and error rows ≥4; verify no placeholder text remains.

- [ ] **Step 5: Commit**.

---

### Task 6: Final verification and submission package

**Files:**

- Modify: `.tmp/pom.xml` only if JDK 21 consistency is chosen (`<release>21</release>`)
- Create: `SmartPaint.zip` at `java-gui/`

**Interfaces:**

- Consumes: fixed project in `.tmp`, `docs/SPEC.md`, `docs/REPORT.md`, `Task2_Answers.pdf` (study aid only).
- Produces: zipped project that compiles/runs; handwritten Task 2 in the official PDF.

- [ ] **Step 1: Compile** — `cd .tmp && mvn -o compile`
Expected: BUILD SUCCESS. (Do not use `clean`; see Global Constraints.)

- [ ] **Step 2: Run automated tests** — `mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests`
Expected: all tests PASS, including T13.

- [ ] **Step 3: GUI smoke test** — `mvn javafx:run`; draw all five shapes, select/move/resize/recolor/delete, save and reopen, open a damaged file.
Expected: no crash, status messages correct, selection and colours preserved.

- [ ] **Step 4: Handwritten Task 2** — copy the 8 answers into the assignment PDF by hand, ≤6 lines each. Verify each against `Task2_Answers.pdf` before copying; typed answers are not accepted.

- [ ] **Step 5: Check deliverables** — zipped project, UML (`docs/uml.mmd` + PNG), report with one section per criterion, test plan with screenshots, handwritten Task 2.

- [ ] **Step 6: Create the zip excluding build output**:

```bash
cd /home/othman/work/college/java-gui/.tmp
zip -r ../SmartPaint.zip . -x 'target/*'
```

Expected: `java-gui/SmartPaint.zip` contains `pom.xml`, `src/`, `docs/`, `README.md`, `Task2_Answers.pdf`, no `target/`.

- [ ] **Step 7: Commit** all plan/document changes.

---

## Verification summary

| Check | Command / evidence | Pass condition |
| --- | --- | --- |
| Compile | `mvn -o compile` | BUILD SUCCESS |
| Logic tests | `mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests` | all pass, T13 included |
| Click-to-place | manual N1/N1b + screenshots | default-size shape appears |
| Spec handlers | manual E1/E2/E3 + screenshots | status message, no crash, redraw |
| Round-trip | automated T13 + manual N8 | geometry/colours identical |
| Damaged file | manual E4 + console screenshot | line number reported, good shapes load |
| Submission | `SmartPaint.zip` listing | all deliverables present, no `target/` |

## Execution handoff

Plan complete and saved to `docs/plans/2026-12-17-smartpaint.md`. Please review it. Which execution approach would you prefer?

- **Subagent-driven** — a fresh subagent implements each task and a fresh reviewer checks it before the next starts. Most thorough; costs a fresh context per task and review.
- **Native** — implement every task in this session, then one reviewer checks the whole branch. Cheapest and fastest.

For this plan I recommend **Native**, because the tasks are small, sequential edits in one 429-line UI class plus one serializer, and the existing 12-test suite already guards regressions. Does the plan capture what you want, and which approach should we use?
