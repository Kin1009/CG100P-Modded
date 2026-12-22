# v1graph: Graph&Table for 1.0.0 (circles, tangents and normals, speed)

Branch `v1graph` (worktree ~/dev/cg100-addins-v1graph), from main bb443154. Sayer's list of 8 Dec: "plotting circles and
finding normals/tangents is buggy and laggy". No other repo was touched: **no branches in other repos**. The timing tool
used below (cgtime, a small Go driver for cgemu) lives in /tmp/v1g only and is not committed. Nothing was flashed,
copied to a calculator, pushed or published.

**Inbox:** ~/dev/cg100/inbox-v1graph.md did not exist at any check (05:03, 05:46, 06:45 and before finishing), so no
notes were acted on.

How things were checked, throughout: the real OS 02.20 in cgemu (Sayer's dump; screenshots kept in a mode-700
/tmp dir, only OS screenshots committed as test references, as gt5_ref/ already does), the sim with SIM_VANILLA=1 for
every Casio screen, cgtime for emulated milliseconds per key on the calculator build, and perfbench for sim
instruction counts. "Measured" in the code and here means seen on the OS in cgemu.

## 1. Circles

**What was wrong (main).**
- A circle drawn as two halves, y1=√(4−x²) and y2=−√(4−x²), stopped short of x=±2: a gap at each end that the OS
  does not have (79 px off the OS's picture).
- Trace at x=2 and x=2.1, Root, Max on the halves: wrong screens (140 to 24,756 px off the OS). At x=2.1, where there
  is no value, the OS writes "Y=ERROR"; main wrote something else.
- G-Solve on one graph still asked which graph (the OS goes straight to the answer); Not Found then stayed in the Graph
  tab (the OS goes on to the Function tab with the next key); Min on y=x³ gave MIN (0,0) (the OS: Not Found).
- A row that can't be read (2+, or x²+y²=4 typed in y1) is a Syntax ERROR in the OS, then the Function tab. Main drew
  something else (28,172 px off).
- With + on, x²+y²=4 typed in y1 was taken as a y= row. Sketch > Tangent on it read X=0 Y=0 "Line: y=0": a wrong answer.

**What changed.**
- The ends of a half are drawn to the axis, as the OS does (gt_graph.c: sample x cleaned to 12 digits of the window
  width, gt_clean / frac_col_x, so x=2 really is 2).
- Trace shows Y=ERROR where there is no value (ev_value_err).
- One graph means no graph pick, for Root, Max, Min, Intersection, x-Cal, y-Cal and ∫dx (all measured).
- Not Found goes on to the Function tab (gt_gsolve_none).
- Min/Max now look for turning points one column at a time (find_turns): x³ at 0 is Not Found, as the OS; Max on a
  semicircle works y out once per column (main worked it out twice).
- Syntax ERROR popup, then the Function tab (gt_func.c).
- With + on, a row with both x and y is an equation row "Eq1:" (row_relation), drawn as an implicit curve
  (gt_sketch.c eq_points: a quadratic in y is solved exactly, anything else sampled every 3 px with halving).

**How it was checked.** v1graphtest part 1: 21 OS frames, each allowed at most the pixels listed in the test (0–8,
apart from tan10 below); main fails all of them.

## 2. Tangent and normal at a point (Sketch > Tangent / Normal)

**What was wrong (main), all with + on unless said.**
- Tangents to circles were wrong. Nov20 Q6b, x²+y²+10x−4y−71=0 at x=1, read Y=0 "Line: y=0"; the answer is (1,10),
  3x+4y−43=0. SQP Q11b and Jun18 Q2 were wrong in the same way.
- No upright tangent: the semicircle's end x=2 read "Y=" with no line.
- In Degree, sin x at 0 gave "Line: y=x". The gradient there is π/180: y=0.01745329x.
- No Working for circles, surds or Param graphs.
- With + off, the screens were 150–410 px off the OS's (the pointer, Y=0 at the end with no line, Y=ERROR at 2.1).

**What changed** (gt_sketch.c, the tangent section rewritten).
- The point: y= rows; with + on also Param rows (T typed) and Eq rows. UP/DOWN steps between the Eq points at this
  x, top first.
- The gradient: exact where the CAS can get it.
  - y= rows: dy/dx factored.
  - Param rows: dy/dt ÷ dx/dt (cas_paramdiff_at).
  - Circles: through the centre and radius, with "Gradient of radius = …", then the tangent's gradient or "The normal
    is along the radius".
  - Other Eq curves: implicit differentiation.
  - Trig in a non-Radian mode is left numeric.
- The exact value is checked against the numbers before it is used.
- The answer line on screen ("Line:"):
  - y=mx+c when m and c are whole or end as decimals.
  - ax+by+c=0 in whole numbers when a fraction would not end (1/3).
  - The decimals for surds; the exact surd line is in the Working.
  - Upright: "x=…" (with + on, a one-sided steep end counts as upright).
- TOOLS > Show Working, in NOV2FIX1's format:
  - "At x=…: dy/dx = …", then "y − y₁ = m(x − x₁)", "y = …" and the whole-number form.
  - Circles: "Circle:", "Centre (…), radius …", "Point (…)".
  - The header copies the row as the list shows it (lowercase y, t).
- Readouts as the OS has them:
  - "Y=ERROR" where there is no point.
  - Sketch's pointer is open in the middle (measured at x=0, 1, 2).

**AQA worked examples (all in v1graphtest part 2, Radian unless said):**

| question | answer on screen / in the Working |
|---|---|
| 7356/2 Nov20 Q6b, tangent at (1,10) | Line: y=−0.75x+10.75; Working: radius method, 3x + 4y − 43 = 0 |
| SQP Q11b, tangent at (5,−1) | y=2x−11 |
| Jun18 Q2, tangent at the origin | 2x−3y=0; DOWN: (0,−6), 2x+3y+18=0 |
| 7357/1 Jun22 Q5, (x−2)⁴ | y=−32x+16; normal y=0.03125x+16 |
| 7356/1 Jun22 Q10, √2/x² at x=2 | Working: y=−√2x/4+3√2/4 |
| Jun25 Q13b, Param x=4(4t+1)², y=e^(−4t), t=0 | y=−0.125x+1.5 (x+8y−12=0); normal y=8x−31 |
| semicircle at x=2 | tangent x=2, normal y=0 |
| circle x²+y²=4 at x=−2; at the top | upright x=−2; normal x=0 |
| sin x at 0 | Degree y=0.01745329x; Radian y=x |

**How it was checked.**
- v1graphtest part 2: 22 TEXTLOG/WORK cases (main fails 17).
- part 1's Sketch frames against the OS: tan0, tan10, tan20, tan21, nor20.
- nov2fix1test, gt4test and gttest2 unchanged.

## 3. Graph Solve ∫dx, labels, pointers (found while comparing with the OS)

All of these are + off (Casio) screens that differed from the OS on main.
- **∫dx on one graph:**
  - No graph pick: TOOLS 2 5 1 goes straight to "Select lower bound".
  - An upper bound equal to the lower one is refused: the pointer moves there and "Select upper bound" stays (measured:
    0 then 0 EXE; 2 then 2 EXE EXE). Main took it and gave ∫dx=0.
  - The solid line at the lower bound goes under the readouts, the dashed line at the pointer goes over them, and the
    dashed line is drawn in the upper stage too (main had none there).
  - The pointer is open in the middle.
  - Under 0.01 the value is in Norm1's form, "9E-03" (main showed 0.009).
- **Labels:** a fraction is written as the OS writes it, "60⌟(x−x²)", "1⌟x", "(x+1)⌟(x−1)", "2⌟(3x)"; main wrote
  "(60)÷(x−x²)". There is a new m2_to_label, so the sim's MATH/SHOWN logs and every other caller are unchanged.
- **q09, y=60/(x−x²), Min:**
  - + off: the OS gives MIN X=0.5, Y=240. Main gave a false turn next to the asymptote (X=−1.2588E−5), and pfix2test
    expected that value; it was never the OS's.
  - + on keeps its "No maximum in this window (asymptote at x = 0)". The new turn search no longer trips over the
    asymptote, so window_asymptote looks for one when nothing is found.
- **Trace's pointer** is open in the middle, as Sketch's; G-Solve's is not (both measured). The inside of every pointer
  is (248,248,248), not the page white (measured).
- **Coordinates label (OK after a result):**
  - It may cross the y axis (measured: ROOT on x²−2 at −1.414, label right of the pointer).
  - The x axis clashes up to 3 px above the text (gttest2's INTSECT at (−0.887,−0.775) goes left, as the OS).

**How it was checked.**
- v1graphtest frames int1, int2, inteq, intres, frac1–4, q09min, trc (OS refs added to v1graph_ref/; at most 1–23 px
  each; main 71–2,969 px).
- pfix2test's q09 cases now expect the OS's values.

## 4. Speed

No key takes longer than the OS's. Emulated ms per key in cgemu (cgtime), final calculator build against OS 02.20:

| action | OS | main | v1graph |
|---|---:|---:|---:|
| draw (two semicircles) | 940 | 283 | 293 |
| TOOLS 3, Trace's first frame | 220 | 288 | 181 |
| a Trace step | 100 | – | 16–26 |
| Sketch > Tangent steps | 99 | – | 57–69 |
| Tangent OK | 542 | – | 68 |
| Max on sin x (no pick now) | 464 | – | 431 |
| Root on x²−2 | 533 | – | 398 |
| ∫dx: 1, then 0 EXE, 1 EXE | 520, 102+598, 155+545 | – | 191, 41+143, 51+441 |
| pans L/R/U/D | 681–714 | 290 | 174–192 |

- Full Screen on: the first Trace after the draw takes the kept picture. It was redrawn before (298 ms), because the
  tab-bar flag was part of the kept picture's key.
- The same window drawn again (Trace, Sketch, G-Solve, a popup closed) reuses the kept values.
- A held pan's quick values are never reused: the frame after it works every one out again (EZ2).
- Typing an ∫dx bound no longer works out the area under the entry box. That was the one key over the OS's time
  (161 ms vs 155).

perfbench (sim instructions, main → v1graph; --runs 1):

| sequence | before (M) | after (M) | after/before | frames before | after | worst key before (M) | after |
| graph-draw | 28.48 | 28.51 | 100% | 19 | 19 | 2.57 | 2.61 |
| graph-pan | 16.44 | 15.28 | 93% | 7 | 7 | 2.36 | 2.40 |
| graph-gsolve | 25.40 | 23.94 | 94% | 17 | 17 | 8.78 | 8.82 |
| graph-trig | 9.29 | 12.75 | 137% | 7 | 7 | 4.91 | 4.64 |
| graph-trace | 4.74 | 4.73 | 100% | 9 | 9 | 1.21 | 1.21 |
| graph-circle | 23.47 | 23.52 | 100% | 15 | 15 | 3.35 | 3.39 |
| graph-circle-eq | 19.37 | 22.88 | 118% | 14 | 14 | 3.67 | 7.16 |
| graph-tangent | 7.95 | 8.37 | 105% | 9 | 9 | 1.23 | 1.24 |
| graph-tangent-eq | 9.86 | 12.44 | 126% | 12 | 12 | 1.37 | 1.47 |
| graph-maxmin | 32.28 | 26.33 | 82% | 10 | 10 | 12.56 | 12.23 |
| graph-full-trace | 6.64 | 4.99 | 75% | 6 | 6 | 3.55 | 1.89 |

Notes on the table:
- graph-trig is higher because, in Degree, Not Found now goes on to the Function tab as the OS does. Main stayed in
  the graph.
- graph-circle-eq and graph-tangent-eq are not comparable: on main the Eq row is not an equation, and the answers were
  wrong (§1, §2).
- graph-tangent (+5%) works out the exact gradient and checks it. Its keys still take 57–69 ms on the calculator,
  against the OS's 99.
- v1graphtest part 3 checks: the first Full Screen frame costs < 0.7 × the draw and is the same picture as SIM_SLOW;
  Max uses < 600 evaluations (main 762).

## 5. Tests

- **New:** tests/v1graphtest.py (61 checks; in run.sh and baseline.txt: `v1graphtest 61 61`). OS references are in
  tests/v1graph_ref/ (31 PNGs). Main's sim passes 12 of 61.
- **perfbench:** sequences graph-circle, graph-circle-eq, graph-tangent, graph-tangent-eq, graph-maxmin,
  graph-full-trace.
- **opt1test** baseline 382 → 388 (the 6 new perfbench sequences).
- **Final `tests/run.sh`:** ALL AT BASELINE (98 suites). gttest2 543 of 552: the same 9 fail on main.

**Keys changed in existing suites** (the OS has no graph pick with one graph, measured):
- gt5test labels/gsolve-root-initialize: TOOLS 2 1, not TOOLS 2 1 OK.
- ux2test gsolve-root, -root-coords, -min-whole, -max-pi, -ycal, -xcal, -max-fraction: the OK / pick dropped.
- pfix3test and ux7test ∫dx: TOOLS 2 5 1 0 EXE, not TOOLS 2 5 1 EXE 0 EXE.
- pfix2test q09 / 1/x Max and Min: no EXE after the menu number. q09 + off now expects MIN X=0.5 Y=240 (the OS's).

**Frames re-recorded, and why:**

| suite | frames | why |
|---|---|---|
| ux2test | gsolve-root, -root-coords, -min-whole, -max-pi, -intersection, -ycal, -xcal | the pointer's inside (68 px), measured |
| ux2test | gsolve-max-fraction | the pointer's inside, and the label 1⌟3 (was (1)÷(3)), measured |
| ux7test | trace dy/dx deg, deg vanilla | the pointer's inside and Trace's open middle, measured |
| pfix2test | x²−2 minimum + on | the pointer's inside |
| pfix2test | q09 minimum + off / + on | the OS's MIN (0.5, 240) (+ off), the label 60⌟(x−x²) |
| pfix2test | q12b inverse draw | the inverse curve now reaches the axis at its end (§1's ends), 23 px |
| pfix4test | 4 Sketch Tangent frames | the pointer's inside; Sketch's open middle (69 px) |
| perf2test | 7 frames (isect, ∫ intersection, root trig) | the pointer's inside (68 px) |
| opt1test | graph-gsolve, graph-trig, graph-trace + the 6 new sequences | the measured changes above (Degree Not Found → Function tab; Trace's pointer) |

Every one of these was diffed pixel by pixel against its old frame. Nothing changed beyond the reason given.

## 6. Still different from the OS (not fixed)

- Grid dots under the axis letter "y" (2 px on most graph screens), and under the "Tangent" label: as main.
- The tangent line's 3-px steps sit one column off the OS's on steep lines (tan10, 64 px).
- A leading "−" in the function list is 4 px wider than the OS's (root5b).
- A few curve pixels next to an asymptote (frac1 11 px, frac4 23 px).
- The ∫dx equal-bounds screen: 12 px of the line where the two bounds coincide.
- Not measured, so left as they were:
  - EXE in the x-Cal/y-Cal and ∫dx result screens (they still leave). The main G-Solve result now stays on EXE, as
    measured.
  - The pointer's middle on r= and Param Trace (made open like y= Trace).
  - Modify > Copy's list writes fractions the old way.

## 7. Previews (docs/shots/v1graph/)

Casio OS (cgemu) left, CG100+ with + off right:
os-vs-cg-circle-halves.png, os-vs-cg-root-at-2.png, os-vs-cg-max-semicircle.png, os-vs-cg-min-x3-not-found.png,
os-vs-cg-not-found-one-graph.png, os-vs-cg-syntax-error.png, os-vs-cg-trace-x2.png, os-vs-cg-trace-x2.1-error.png,
os-vs-cg-trace-pointer-open.png, os-vs-cg-tangent-x1.png, os-vs-cg-tangent-end-x2.png, os-vs-cg-tangent-x2.1-error.png,
os-vs-cg-normal-end-x2.png, os-vs-cg-integral-lower-bound.png, os-vs-cg-integral-upper-bound-9E-03.png,
os-vs-cg-integral-equal-bounds-refused.png, os-vs-cg-integral-result.png, os-vs-cg-fraction-label.png,
os-vs-cg-q09-min-60-over-x-x2.png.

CG100+ with + on: plus-eq-circle-drawn.png, plus-eq-circle-tangent-x1.png, plus-eq-circle-tangent-x1-lower.png,
plus-eq-circle-working-1.png, plus-eq-circle-working-2.png, plus-nov20-q6b-tangent.png, plus-nov20-q6b-working-1.png,
plus-nov20-q6b-working-2.png, plus-q5-tangent.png, plus-surd-jun22-q10-working.png,
plus-semicircle-upright-tangent-x2.png, plus-param-jun25-q13b-working.png, plus-sin-degree-tangent-x0.png.

## 8. Calculator build and device checks

`PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, no warnings in the changed files
(cgos/CGOS.g3a, 17 Dec 06:53; that build was the one timed above).

~/dev/cg100/DEVICE-TODO.md, lines starting "v1graph":
- Halves with no gap.
- Timings by eye against Casio's app.
- Full Screen's first Trace.
- The pointers' grey inside and open middles.
- + on Eq circle tangent.
- The ⌟ label glyph and q09's MIN.
- The ∫dx flow (no pick, 9E-03, equal bounds refused).
