# REPORT v1apps: the rest of the apps for 1.0.0

Branch v1apps (from main 1f8e235). Job brief: ~/dev/cg100/brief-v1apps.md. Not chemistry or physics apps;
Database is job v1db's (next in the chain), Exam Mode stays private (branch exam1).

## 1. What CG100+ still has stubbed, partial or missing vs OS 02.20

Sources: `cgos/src/apps.c` (the weak "Not built yet" stubs), APPS-AUDIT.md (apps1, 9 Dec), KEYS-STATUS.md (keys1:
6 rules missing, 218 not checked, 324 n/a in apps not built), TODO.md "keys1 remaining" / "apps1 remaining",
REPORT-gt4.md and REPORT-s2.md "known differences", the real-OS captures in ~/dev/cg100/emu/ref/scrape.

Estimate: S = under half a job, M = about one job, L = one to two jobs, XL = three jobs or more (a job = one
chain helper run like this one). "Met" = how often a student meets it (A-level/GCSE, Casio's own manual order):
daily, often, sometimes, rarely.

### Built apps: tabs and menus still missing

| # | App > where | What the real OS does / what CG100+ does | Met | Est. |
|---|---|---|---|---|
| 1 | HOME > SETTINGS key | OS opens the full-screen "Get Started" / Website page (text "Website", "ID: xxxxxxxx", a QR code on the right; LEFT/RIGHT set the brightness, BACK returns). CG100+ does nothing. KEYS.md L47-49, L111. | often (the key is on HOME) | S-M |
| 2 | Calculate > Matrix tab > TOOLS > CSV > Load / Save As | OS: picks a CSV file in Storage with a file list, loads it into the highlighted matrix; Save As asks a file name and writes it (System > CSV Format's separators). CG100+: the menu opens, does nothing. KEYS.md L181-182. | sometimes | M (shared with 3) |
| 3 | Statistics > List editor > TOOLS > CSV > Load / Save As | Same as 2 for a list (Load fills from the selected list; Save As writes the list). CG100+: menu only. | sometimes (data from a teacher / PC) | S once 2 exists |
| 4 | Graph&Table > Table with Graph | Half-window graph: Trace, Zoom and Sketch do nothing; BACK there does not hide the tabs (REPORT-gt4.md). | sometimes | M |
| 5 | Statistics > two-way ANOVA / test graphs | Interaction Plot: Trace does nothing; View Window on test graphs does nothing (REPORT-s2.md). | rarely | S |
| 6 | Graph&Table > Function tab, r= / Param / X= rows | Header still "Type: y=" (a fixed picture), labels not bold, Param lacks its empty Yt row; a Line row's Tools still has Change Symbol; long typed rows don't scroll sideways (REPORT-gt4.md). | sometimes (parametric is A-level) | S-M |
| 7 | Graph&Table: SHIFT/ALPHA then a key that types nothing | CG100+ drops the SHIFT; not measured on the OS (TODO.md keys1). | rarely | S |
| 8 | Every built app: KEYS-STATUS "open" rules | 218 rules of Casio's manual not yet checked key by key (TODO.md "keys1 remaining", by section). Most are expected to hold; each needs a sim check and, where wrong, a fix. | (mixed) | L (check only), more for fixes |

### HOME apps not built ("Not built yet. HOME or BACK returns.")

| # | App (badge) | What the OS has | Met | Est. |
|---|---|---|---|---|
| 9 | Memory (I) | Main Memory list (data groups, sizes), Storage Memory file browser, TOOLS Backup / Save As / Delete / Folder / Detail. 14 reference frames. Its Storage browser is the same list CSV Load (2, 3) needs. | sometimes (freeing space, deleting a file) | M |
| 10 | Prob Sim (H) | Coin Toss, Dice Roll, Spinner, Marble Grab, Card Draw, Random Numbers; Setup, animated result table and bar chart, Bias, Store, Settings. 45 frames. Casio's random generator unknown (results can't match the OS number for number; the screens can). | sometimes (GCSE probability, experimental vs theoretical) | M-L |
| 11 | Conic Graphs (8) | 16 conic forms (parabola, circle, ellipse, hyperbola), coefficient form, Execute, graph with G-Solve / Trace / Zoom / Sketch. 124 frames. Circles (A-level 7357 3.?): Graph&Table already draws them since v1graph. | sometimes (circles) | L |
| 12 | Spreadsheet (B) | 26 x 999 cells, formulas, fill, sort, CATALOG spreadsheet functions, copy/paste, CSV, statistics and graphs from cells. 159 frames. | sometimes (GCSE/A-level data, iteration tables) | XL |
| 13 | Financial (F) | Simple / Compound Interest, Cash Flow, Amortization, Conversion, Cost/Sell/Margin, Days, Depreciation, Bond; solve-for, graph, Settings. 87 frames. | rarely (GCSE compound interest is done in Calculate / Recursion) | L |
| 14 | Dyna Graph (A) | Setup tab (built-in functions, coefficient range, speed, Looping), Function tab, animated graph (KEYS.md L95-96). 90 frames. | rarely (teacher demos) | M-L |
| 15 | 3D Graph (9) | Function tab (Z=, sphere, plane, line, cylinder templates), 3D graph with rotation, Trace, Zoom, View Window. 52 frames. | rarely (not in AQA 7357) | L |
| 16 | Geometry (G) | Pointer drawing, construct / transform / measure, animation. 130 frames. | rarely | XL |
| 17 | Python (D) | MicroPython file list, editor, shell, casioplot / turtle / matplotlib. 27 frames. A MicroPython port is a job of its own (size and licence). | sometimes (GCSE CS students) | XL |
| 18 | Database (C) | Job **v1db** (next in the chain): not in this job. | | (v1db) |
| 19 | Exam Mode (K) | Private by design (branch exam1); stays a stub on main. | | n/a |
| 20 | E-CON5 (L) | Needs Casio's EA-200 sensor kit; the emulator shows only "Not supported in this emulator". Cannot be checked. | never (no sensor) | n/a |

### Order of the work (most-met first, the brief's two named items at the top)
1. Matrix CSV Load / Save As, with the Storage file list it needs (2), and the same for Statistics lists (3).
2. HOME > SETTINGS Website page with the calculator ID and QR (1).
3. Then by how often a student meets them: Memory (9, reuses the file list), Table with Graph tools (4), Prob Sim (10),
   Conic Graphs (11), Spreadsheet (12), Function-tab r=/Param fixes (6), Financial (13), Dyna Graph (14), 3D Graph (15),
   Statistics small gaps (5, 7), Geometry (16), Python (17), the 218 open KEYS rules (8).

What this job finishes and what goes to briefs v1apps2 / v1apps3 is in section 3 (filled in at the end).
