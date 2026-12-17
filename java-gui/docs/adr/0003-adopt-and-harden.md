# ADR 0003 — Adopt and harden the teammate's SmartPaint instead of rebuilding

- **Status:** accepted
- **Date:** 2026-12-17

## Context

A working implementation already exists in `java-gui/.tmp` (23 Java sources, ~1,950 lines, Maven build, UML, tests, Task 2 study aid). The user permitted building from scratch but preferred an inspection first. A static audit against the official spec found no critical defects, zero correctness failures of importance, and these specific gaps:

- F1 (blocking): plain click places nothing — `handleReleased` always calls `defineByDrag` on a zero-delta, which throws.
- F4 (important): the D4 evaluation paragraph and UI test evidence are unfilled.
- F2 (minor): two inline toolbar-button handlers omit the mandated try/catch/finally.
- F3 (minor): `Shape.fmt` uses `%.2f`, so tiny valid shapes serialize as `0.00` and fail to reload.
- F5 (minor): the documented test command relies on an undeclared `exec-maven-plugin`.

## Decision

Keep the existing code as the baseline. Fix F1–F5 in place, then verify build, tests, and submission evidence. Do not restructure the package layout or rewrite the shape hierarchy.

## Consequences

- Small, reviewable changes with existing tests as a safety net; the 2026-12-25 deadline is realistic.
- The plan's tasks are fixes and verification, not greenfield construction.
- Runtime confirmation of F1 and F3 is required — the audit was static only.
