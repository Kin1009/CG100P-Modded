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
| Statistics (4) | partial | List editor, 1-/2-Var, 12 regressions, 21 graph types, every test/interval/χ²/ANOVA (stattest 486/488, stattest2 125/150: pixel residues). **apps1 added:** Save Function for every regression and LinearReg t Test (as the OS writes them); graph Zoom > Box, In / Out with a centre picked, In/Out Factors (apps1test). Still missing: List editor TOOLS > CSV > Load / Save As (menu only); the Two-Way ANOVA Interaction Plot's Trace and View Window. |
| Graph&Table (5) | partial | Function / Graph / Table tabs, G-Solve, Trace, Zoom, Sketch, View Window, Built-In Functions, Linear Equation templates (gttest2 543/552). **apps1 added:** Dimension ERROR for lists of different lengths; a function not selected drawn as the OS (empty box); long rows cut with the blue arrow; Tools > Select keeps its popup (apps1test). Still missing: in Table-with-Graph, the graph side's Trace, Zoom and Sketch. (Grid Space is a Geometry setting, not Graph&Table's: no gap here.) Circles/tangents/normals: bäsh. |
| Num Ineq (6) | complete | Degree 2-4, all four relations, FORMAT, TOOLS (numineqtest 191/193: pixel residues). |
| Recursion (7) | complete | a(n+1), a(n+2), a(n) types, Σ display, table, Points/Joined/Web/Phase graphs (recurtest 2650/2669: pixel residues). |
| Conic Graphs (8) | complete | **v110conic built it:** the 30 forms (Cartesian and Polar), Setup, the View Window prompt, the graph with G-Solve, Trace, Zoom, Sketch, Modify, Pan and Fade (v101conictest 1054/1182 on frames of OS 02.20: pixel residues; v110conictest 106/106). |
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
| System (J) | complete | **apps1:** 10 rows (Capture Format added), the list keeps its place; Reset, Version, Language, Country, CSV Format, Capture Format and User Name pages as the OS (frames 0 px apart, apps1test). Where CG100+ cannot do what the OS does (another language or country, a storage reset, OS Update) it says so plainly. |
| Exam Mode (K) | missing | Not built; stays a stub on main. |
| E-CON5 (L) | missing | Not built. A data-logger controller for Casio's EA-200 sensor kit; the emulator shows only "Not supported in this emulator", and nothing can be checked without the sensor hardware. |

Not HOME apps on OS 02.20 (named in the brief from other models): Complex (Calculate's Complex Mode, cplxtest
2578/2578), Matrix and Vector (Calculate's tabs), Inequality (= Num Ineq), Table (= Graph&Table's Table tab),
Ratio, Probability Sim (= Prob Sim), E-CONS (= E-CON5).

Order of the work in apps1 (smallest gap first): System, then the small Statistics / Graph&Table / Calculate gaps,
then whole apps (Memory, Prob Sim, Financial, Conic Graphs (built in v110conic), Dyna Graph, 3D Graph, Spreadsheet, Geometry).

apps1 stopped at a clean point after System and the small Statistics / Graph&Table gaps (REPORT-apps1.md);
what is left, with rough sizes, is in ~/dev/cg100/TODO.md under "apps1 remaining".
