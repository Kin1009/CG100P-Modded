# PERF2: speed of Graph Solve, trig and leaving apps; fields that scroll; exact roots

Branch perf2, from main b78c0c6. These are Sayer's notes from the real calculator (2 Dec), items 1–6.
Every suite is at or above its baseline. calctest went from 1858 to 1864, because the y value of a trig result in Degree is now exact.
`costtest --check` gave 629/629, `--fuzz` 5400/5400 and `slowcheck.sh` 11116 frames, all the same.
The calculator build (`./build.sh cgos`) is clean: CGOS.g3a is 1,331,640 B, against 1,326,980 B on main (+4,660 B).

## 1. Speed

Cost = this PC's instructions between taking a key and asking for the next one, plus the copied pixels (`SIM_COST=1`).
There is a new column, *written*: the bytes written to storage files during the key, which is a flash write on the calculator.
Every key, before (main) and after: `cgos/tests/costtest_perf2_before_after.txt`. The new costtest sequences are
trig-plot, trig-view, trig-isect, trig-root and trig-solve, plus os-calc … os-sys, which go HOME → open the app → HOME in the new `SIM_APP=os` mode.

| sequence (whole) | before | after | after/before |
|---|---:|---:|---:|
| trig-isect: sin x and cos x, Degree, Intersection, then the next one | 105.3M | 29.5M | 28% |
| trig-root: Root of a trig graph and the next ones | 40.8M | 13.5M | 33% |
| trig-solve: Equation > Trig Solve, typed and solved | 36.0M | 28.1M | 78% |
| os-calc (HOME, open, HOME) | 9.8M | 7.3M | 74% |
| os-gt | 15.2M | 12.5M | 83% |
| the other os-* | 9.3–10.1M | 6.8–7.6M | 73–75% |
| trig-plot / trig-view | 7.5M / 18.1M | 7.4M / 18.1M | 99–100% |
| the 36 sequences already there | | | 98–100% |

| key | before | after | |
|---|---:|---:|---|
| Intersection: the first result shown (main: after picking two graphs) | 96.55M | 17.73M | 18% |
| Intersection: the next result (RIGHT) | — | 7.66M | |
| Root: OK, the first root shown | 35.27M | 7.94M | 23% |
| Trig Solve: the result tab | 16.35M | 8.38M | 51% |
| HOME → open Calculate | 4.23M | 1.75M | 41% |
| HOME → open Graph&Table | 9.60M | 7.00M | 73% |
| app → HOME: bytes written before HOME is drawn | 798–2334 B | 0 B | |

What was slow, and what was done about it:
- **Graph Solve worked out the exact form of every result before showing the first one.** Each result ran a 6000-step
  `cas_trigsolve`, even for x values it would never show. Now (gt_graph.c, gt_clear.c):
  - a result's exact values are worked out when it is shown, and kept;
  - pick() keeps the exact roots per equation and period, so the next result of the same graph does no new scan;
  - the CAS session is kept between results while nothing else has reset it (`cas_gen`);
  - the decimals are drawn first when a trig solve is coming.
- **cas_trigsolve worked out F twice.** The values from the scale loop are now kept and used again by the scan (cas_trig.c).
  The results are bit-identical. F() now resets only the last variable it set.
- **Leaving an app saved first, then drew HOME.** main.c saved at the top of every loop, so HOME waited for a whole-file
  write (on the calculator, a flash write). Now HOME is drawn first, and keywait's 1.5 s idle save writes the file.
  There is still a save on load and on leaving the OS.
- **HOME's badge key redrew the whole screen.** It now draws the two cells that change (home.c). This and the deferred
  save make opening an app from HOME cost 1.7–2.0M where it was 4.2–4.5M.
- Found along the way: in Degree (and Gradian), Graph Solve and Explore never showed an exact y for a trig result. Main
  spent the 96M and then showed nothing exact. The value is now worked out with the angles in radians (`value_at`), so
  sin and cos at x=-315 shows Y=√2/2.

## 2. Intersection with two graphs needs no picking

With exactly two y= graphs drawn, Intersection goes straight to the first intersection, as Casio's does. So do
∫dx Intersection and Mixed. With three or more it asks "Select first graph" and "Select second graph" as before.
ux2test's two-graph intersection keys were changed to match.

## 3. Long input scrolls sideways

`field_line()` (calc.c) draws a one-line field between two x limits. It works like Calculate's line:
- it scrolls 24 px at a time to keep the cursor in view;
- it shows the blue ◀ ▶ arrows when there is more text to that side;
- it never draws past the field.

It is used by:
- Trig Solve and the other x_eqx forms;
- the Formula Solver (x_formula.c);
- Casio's Solver equation and value lines;
- the Polynomial and Simultaneous cells, Number Inequality, and Statistics' bottom-line editors.

## 4. Tall templates in a field

A fraction or another tall template being typed makes the row taller, and the rows under it move down. Nothing is
painted over them. A small template such as x² still fits the row, as before.
Once stored, a fraction is drawn in the small font inside its row.

## 5. The cursor

The cursor is drawn by field_line after every key. perf2test checks it:
- after a template;
- at the start and end of a long line;
- after DEL;
- after CATALOG / VARIABLE are closed with BACK;
- while the row is taller.

## 6. Exact roots with + on

These are only shown with + on. With + off the screens are unchanged (perf2test checks they still match).
- **Equation > Solver:** a blue `x=<exact>` row is shown above the decimal (x²=2 gives x=√2) when the CAS finds a root
  within 1e-9 of the numeric one. It is skipped when the root is a whole number equal to the decimal.
  - It works only for the letter being solved for.
  - With trig, only in Radian.
  - It is cached by equation, target and result, and a tall form uses the small font.
- **Calculate's SolveN:** the exact roots are shown first (x²+x−1 gives the (−1±√5)/2 pair), and FORMAT toggles to the
  decimals and back, as for any exact result. There is no exact row when the CAS can't solve the equation exactly (x³−3x+1).

## Tests

- **perf2test.py (new, 48 checks):**
  - 34 screens, with PNGs in tests/perf2_frames/;
  - text checks for picking and no picking;
  - + on and + off pairs;
  - a check that leaving an app writes 0 bytes before HOME is drawn, and the idle pause then saves.
- **costtest.py:**
  - 14 new sequences (above), and the baseline was updated with them (579 keys);
  - the *written* column;
  - `SIM_APP=os`, and the sim's COST line has an 11th number, bytes written.
- **Updated:** cleartest_expected.txt and cleartest_cost.txt (the Degree frame now has its exact y), ux2test.py, and
  baseline.txt (calctest 1864, perf2test 48).

## Notes / left as is

- The save on leaving an app is now deferred to the 1.5 s idle (or the next load/exit). If the batteries are pulled
  within 1.5 s of leaving an app, that app's last change is lost.
- The Graph&Table function list doesn't scroll sideways. It cuts the line as the OS does.
- The Solver setup's x² clipping is already on main.
- Six keys show as SLOWER against the 30 Nov costtest baseline. They are the same on main.
