# APPS-AUDIT (apps1, 9 Dec 2026)

Every app on OS 02.20's HOME (UK order, as CG100+ draws it) against the real OS. Sources: the code
(`cgos/src`, apps.c stubs), the sim, the real-OS frames (`emu/ref/scrape`, 4425 captures, and new
emulator captures in `cgos/tests/apps1_ref/`), KEYS-STATUS.md and each suite's score on main
(`cgos/tests/run.sh`, 9 Dec 04:07). "Not built" = apps.c's "Not built yet. HOME or BACK returns." page.

| App (badge) | Status | What CG100+ does vs the real OS |
|---|---|---|
| Calculate (1) | partial | Calculation, Vector, Matrix and List tabs, Catalog, Settings, Show Working all built (calctest 1865/2015, simtest 268/273: pixel residues). Missing: Matrix tab TOOLS > CSV > Load / Save As (menu opens, does nothing). |
| Equation (2) | complete | Simultaneous 2-6, Polynomial 2-6, Solver; FORMAT, Complex Mode (eqtest 239/239). Repeated-root multiplicity is a CG+ wish (bäsh), not an OS gap. |
| Distribution (3) | complete | All 8 distributions, every tail, result graphs, inverse (disttest 547/547, fndisttest 1815/1815). |
| Statistics (4) | partial | List editor, 1-/2-Var, 12 regressions, 21 graph types, every test/interval/χ²/ANOVA (stattest 486/488, stattest2 125/150: pixel residues). Missing: List editor TOOLS > CSV > Load / Save As (menu only); Results TOOLS > Save Function for the non-linear regressions (only ax+b, a+bx, Med-Med are written) and for LinearReg t Test; Trace on a test's distribution graph; Zoom > Box and Factors on the regression graph. |
| Graph&Table (5) | partial | Function / Graph / Table tabs, G-Solve, Trace, Zoom, Sketch, View Window, Built-In Functions, Linear Equation templates (gttest2 543/552). Missing: in Table-with-Graph, the graph side's Trace, Zoom and Sketch; Settings > Grid Space can't be typed; lists of different lengths draw nothing (OS: Dimension ERROR). Circles/tangents/normals: bäsh. |
| Num Ineq (6) | complete | Degree 2-4, all four relations, FORMAT, TOOLS (numineqtest 191/193: pixel residues). |
| Recursion (7) | complete | a(n+1), a(n+2), a(n) types, Σ display, table, Points/Joined/Web/Phase graphs (recurtest 2650/2669: pixel residues). |
| Conic Graphs (8) | missing | Not built. OS: 16 conic forms (parabola, circle, ellipse, hyperbola, general), coefficient form, Execute, graph with G-Solve/Trace/Zoom/Sketch. 124 reference frames. |
| 3D Graph (9) | missing | Not built. OS: Function tab (Z=, sphere, plane, line, cylinder templates), 3D graph with rotation, Trace, Zoom, View Window. 52 reference frames. |
| Dyna Graph (A) | missing | Not built. OS: Setup tab (built-in functions, coefficient range, speed), Function tab, animated graph. 90 reference frames. |
| Spreadsheet (B) | missing | Not built. OS: 26 columns x 999 rows, formulas, fill, sort, CATALOG > Spreadsheet functions, copy/paste, CSV, statistics/graph from cells. 159 reference frames. |
| Database (C) | missing | Not built (bäsh is doing it: save/load, Periodic Table, Physical Constants). 19 reference frames. |
| Python (D) | missing | Not built. OS: MicroPython file list, editor, shell, casioplot/turtle/matplotlib drawing. A full interpreter is out of scope for apps1 (MicroPython port: a job of its own). 27 reference frames. |
| Base-N (E) | complete | basen1 (Base-N screen, FORMAT, A-F, logic ops, its Catalog), basen1test 205/205. |
| Financial (F) | missing | Not built. OS: Simple/Compound Interest, Cash Flow, Amortization, Conversion, Cost/Sell/Margin, Days Calculation, Depreciation, Bond Calculation; Solve for, graph, Settings (Payment, Date Mode, ...). 87 reference frames. |
| Geometry (G) | missing | Not built. OS: pointer drawing, construct/transform/measure, animation. 130 reference frames. |
| Prob Sim (H) | missing | Not built. OS: Coin Toss, Dice Roll, Spinner, Marble Grab, Card Draw, Random Numbers; Setup, animated Result table + bar chart, Bias, Store, Settings. 45 reference frames (results depend on Casio's random generator, not known). |
| Memory (I) | missing | Not built. OS: Main Memory list (data groups with sizes), Storage Memory file browser, TOOLS Backup / Save As / Delete / Folder / Detail. 14 reference frames. |
| System (J) | partial | System Manager list, Display Settings (+ Full Screen, Theme), Power Properties, Battery Settings built. Missing: the 10th row (Capture Format: CG100+ lists 9 rows); Reset, Version, Language, Country, CSV Format, User Name open nothing; the list forgets its place (OS keeps it until power off). |
| Exam Mode (K) | private | Stub on main by design (Exam Mode is on branch exam1 only). |
| E-CON5 (L) | missing | Not built. A data-logger controller for Casio's EA-200 sensor kit; the emulator shows only "Not supported in this emulator", and nothing can be checked without the sensor hardware. |

Not HOME apps on OS 02.20 (named in the brief from other models): Complex (Calculate's Complex Mode, cplxtest
2578/2578), Matrix and Vector (Calculate's tabs), Inequality (= Num Ineq), Table (= Graph&Table's Table tab),
Ratio, Probability Sim (= Prob Sim), E-CONS (= E-CON5).

Order of the work in apps1 (smallest gap first): System, then the small Statistics / Graph&Table / Calculate gaps,
then whole apps (Memory, Prob Sim, Financial, Conic Graphs, Dyna Graph, 3D Graph, Spreadsheet, Geometry).
