# G3: Explore, a clear graph view (branch g3)

Branch g3, from main 5a11348 (the P1 merge; the worktree was made one commit before it and was fast-forwarded).
One new thing: **Graph&Table > Graph tab > Tools > 8 Explore**. It is a CG100+ extra: with SIM_VANILLA=1 the Tools
list has Casio's seven rows and every screen suite is at its baseline.

Not tried on the calculator (I may not touch it). Two things there are only simulated here and need a look on the real
keys: a key pressed during a plot stopping the plot, and a held key repeating (see "Left").

## What it is

The graph on the whole frame (the whole panel with Full Screen on): no tab bar, no status bar.

- **Grid**: faint fine lines, darker numbered lines, axes darker still. The numbered step is 1, 2 or 5 x 10^n so that
  numbered lines are at least 56 px apart; with radians and a sin/cos/tan plotted the x step is a multiple of pi
  (pi/12 ... 50 pi, written "-3pi/2" with Casio's pi); with degrees and a trig function 15, 30, 45, 90, 180 ...
  The numbers sit by their axis; when the axis is off the screen they stay on the nearest edge.
- **Curves**: anti-aliased, 2 px (Thick 3, Thin 1), in the function's Line Color. A curve is sampled every third column
  and every column where it bends, is steep or stops. Asymptotes are not joined (each side runs off the screen the way
  it was going). Where a curve stops (the end of sqrt x, ln x's domain) the end is found to a 16th of a column and
  drawn with a dot.
- **Points of interest**, found by themselves and drawn as small grey dots: roots, y-intercepts, turning points, and
  where two plotted curves cross. (Over 40 on the screen: no dots, they can still be stepped through.)
- **Labels**: a small box by the point, "(x, y)". Exact where the CAS finds the point: (pi/2, 1), (2-2sqrt2, 5-4sqrt2),
  (-1/2, 0), (ln(2), 0), and in letters: (A, 0) for y = x(x-A)(x-6). Else 5 significant figures. The decimals show
  first, the exact form replaces them when it is ready. Labels keep clear of each other.
- **Working** for the picked point (FORMAT): the lines an examiner marks, in the Working viewer.

### Keys

| Mode | Key | Does |
|---|---|---|
| Moving (at first) | arrows | pan 36 px: the picture is shifted and only the new strip is plotted |
| | + / - | zoom in / out x2 about the centre: the old picture scaled at once, then the plot |
| | x (multiply) / divide | the same, up and down only (taller / flatter): for sin x in degrees |
| | OK | Points |
| | x (the variable key) | Trace |
| | BACK, AC, HOME | back to the Graph tab, with the View Window ended on |
| Points | LEFT / RIGHT | the next point of this curve; none on the screen that way: the view moves on; a point above or below the screen is brought on to it |
| | UP / DOWN | the other curves (its name, y2, is at the top left in its colour) |
| | OK | keeps the label (again: lets it go; 8 at most) |
| | + / - | zoom about the picked point |
| | FORMAT | the Working for the picked point |
| | BACK | Moving |
| Trace | LEFT / RIGHT | slides 2 px along the curve, "(x, y)" to 4 figures by the dot; past an edge the view moves on |
| | UP / DOWN | the other curves |
| | OK | keeps the label |
| | BACK or x | Moving |

The first screen has one line at the bottom, "OK: points   x: trace   +/-: zoom", until the first key.

### Reach it, key by key

HOME, 5 (Graph&Table), type the functions (x^2-2x-3 EXE, sin(x) EXE, 2x+1 EXE), NEXTTAB (or Draw Graph), OK if the
View Window is shown, TOOLS, UP (or DOWN seven times, or the key 8), OK.
Simulator: `SIM_APP=gt sim/build/sim XTT SQUARE MINUS 2 XTT MINUS 3 EXE SIN XTT RPAR EXE 2 XTT PLUS 1 EXE NEXTTAB OK TOOLS UP OK > out.ppm`

## Worked examples (y1 = x^2-2x-3, y2 = sin x, y3 = 2x+1, Standard window)

The 20 points it finds (cleartest --poi -v prints them):
y1: (0, -3) (-1, 0) (1, -4) (3, 0); y1 and y2: (-0.80991, -0.72423) (3.0281, 0.11324);
y1 and y3: (2-2sqrt2, 5-4sqrt2) (2+2sqrt2, 5+4sqrt2); y2: (0, 0) (-2pi, 0) (-3pi/2, 1) (-pi, 0) (-pi/2, -1) (pi/2, 1)
(pi, 0) (3pi/2, -1) (2pi, 0); y2 and y3: (-0.88786, -0.77572); y3: (0, 1) (-1/2, 0).

1. **Turning point.** OK (Points: (0, -3) is picked, the view moves down to it), RIGHT. Label **(1, -4)**. FORMAT:

       y=x^2-2x-3
       dy/dx=2x-2
       dy/dx=0: 2x-2=0
       x=1
       y=-4
       d2y/dx2=2
       d2y/dx2>0: minimum

2. **Root.** OK, LEFT, LEFT, LEFT. Label **(-1, 0)**. FORMAT: y=x^2-2x-3 / y=0: x^2-2x-3=0 / Factorise: (x+1)(x-3)=0 / x=-1.
   y = x^2-4x+1 gives (2-sqrt3, 0) with "Quadratic formula", "b^2-4ac=12", "x=2-sqrt3".

3. **Where two curves cross.** OK, LEFT, LEFT. Label **(2-2sqrt2, 5-4sqrt2)**. FORMAT:

       y=x^2-2x-3
       Equal y: x^2-2x-3=2x+1
       x^2-4x-4=0
       Quadratic formula
       b^2-4ac=32
       x=2-2sqrt2
       y=5-4sqrt2

4. **Trig, radians.** OK, DOWN (y2), RIGHT. Label **(pi/2, 1)**. FORMAT: y=sin(x) / dy/dx=cos(x) / dy/dx=0: cos(x)=0 /
   x=pi/2 / y=1 / d2y/dx2=-1 / d2y/dx2<0: maximum.

5. **Letters.** A = 2 stored, y1 = x(x-A)(x-6). OK, RIGHT, RIGHT. Label **(A, 0)**; the other roots (0, 0) and (6, 0).
   FORMAT: y=x(x-6)(x-A) / y=0: ... =0 / x=A.

6. **Trace.** x, RIGHT x3: "(0.2, -3.36)" beside the dot on y1; DOWN: y2 at the same x.

7. **Moving.** RIGHT x3, UP x4: the x numbers are on the bottom edge and the y numbers on the left edge once the axes
   are off the screen (test view axis-off). MINUS x3: steps of 5pi and 20.

8. **Back.** PLUS, RIGHT, UP, BACK: the Graph tab shows the same part of the plane (the window's scales are the
   numbered steps); TOOLS 3 (Trace) then works on it (test views back, back-trace).

## Past-paper parts

The brief names no PG number for this package. It bears on PG43 (exam sketch) only in part: PG43's own tool
(Sketch > Label All) is another package.

- **AQA 7357/1 June 2024 Q11(a) [3]** sketch y = x(x-a)(x-6), 0 < a < 6: the mark scheme's R1 is "x-axis intercepts
  correctly labelled a and 6". With A stored between 0 and 6 Explore shows the cubic and labels (0, 0), (A, 0), (6, 0).
  **Answers the labelled intercepts.** The turning points come as decimals (their exact form in A is too long for a label).
- **AQA 7357/3 June 2018 Q4 [3]** sketch y = |2x+a|: **not answered**. Catalog > Numeric Calc > Absolute Value does not
  put a working |...| into a Graph&Table formula (it leaves "()"), so the function cannot be typed. Not this package's
  code; nothing in Explore stands in the way once it can be typed (the root would be solved as 2x+A = 0).
- Any "find the coordinates of the stationary point / the points where the curve crosses the axes / where the line
  meets the curve" part with a function of x alone: the exact coordinates and the method lines above (dy/dx, = 0,
  the factorised line or the discriminant, x, y, the second derivative's sign). I did not go through the papers
  listing them one by one.
- **Not answered**: curves that are not y = f(x) (r =, parametric, X =, inequalities' shading are not drawn in
  Explore; the Graph tab still draws them); asymptotes' equations (they are drawn as gaps, not named); points of
  inflection; a touching intersection of two curves (no sign change: not found); exact forms where x is inside and
  outside a function (x + sin x: decimals); exact y in degrees for trig (the CAS works in radians: decimals, checked
  not to be wrong).

## Cost (SIM_COST: this PC's instructions + copied pixels; tests/cleartest_cost.txt)

Three graphs on, Standard window. For scale, on the Graph tab itself a pan or zoom is a whole plot: 6.2M and 5.7M (P1).

| key | cost | evaluations |
|---|---:|---:|
| Explore opens (first plot and the points) | 8.28M | 714 |
| pan RIGHT / LEFT | 0.89-0.96M | 36-51 |
| pan UP / DOWN | 0.83-0.87M | 0-4 |
| zoom + / - (scaled picture at once, then the plot: 2 frames) | 8.5-9.1M | 493-533 |
| Points: OK, next point, other curve | 0.17-0.24M (1.2-1.8M when the view has to move to the point) | 0-20 |
| Points: keep a label | 0.17M | 0 |
| Trace step | 0.25M (1.2M when the view moves) | 4 |
| tan x and 1/(x-1): pan RIGHT / UP / zoom | 1.26M / 0.89M / 8.3M | 67 / 0 / 570 |

A pan is a seventh of the Graph tab's. A zoom costs more than the Graph tab's (more samples where curves bend, and the
points are searched), but its first frame, the scaled picture, is on the screen after two copies of the picture.
The exact label's CAS work comes after the frame with the decimals: a step to a point whose label changes to a surd
is two frames and measured 0.32M (a root of x^2-4x+1) and 0.46M (the crossing in example 3).

How: the picture (grid, axes, curves) is kept in one malloc'd buffer the size of the screen (the Graph tab's own kept
picture is freed while Explore is open, so the total is as before: 177 KB), each curve's values per column (5 bytes a
column a curve), a 3.6 KB strip for the anti-aliasing, the points (7 KB). A key copies the picture and draws numbers,
dots and labels over it. Everything is on whole pixels from one fixed point, so a shifted picture plus a plotted
strip is the same picture a whole plot gives; where a kept sample changes after a pan its columns are painted again.

## Tests

- cgos/tests/run.sh: **ALL AT BASELINE** (simtest 265, disttest 547, gttest2 539, eqtest 239, stattest 486,
  evaltest 20067, calctest 1707, fndisttest 1815, vartest 89, catalogtest 655, settingstest 293, mattest 3366,
  fntest 1852, stattest2 85, numineqtest 191, recurtest 2650) plus the new line **cleartest 23 23**.
- tooltest 149 of 149, formtest 167 of 167 and 237 of 237, fbtest 130 of 130, ineqtest 24, trigtest 40, simulttest 12,
  odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8: as before. costtest (P1): 424 keys, 0 slower.
- New, tests/cleartest.py (how to run: tests/README.md, "Explore (G3)"):
  - 23 views by frame hash (I looked at each as a PNG) and 25 keys by cost.
  - --check: 264 frames, every prefix of every view the same with the fast paths and with everything plotted again
    on every key (SIM_SLOW=1), and every view with its keys pressed during the plot before ("!KEY"): 0 different.
  - --fuzz: 1,200 random key sequences in 6 function sets (one in Full Screen), fast against full: 0 different. On an
    address+undefined sanitizer build of the final code: 600 fuzz sequences, the check, --poi (every label through
    the CAS) and 720 of P1's costtest --fuzz sequences (which now reach Explore from Tools): clean. P1's costtest
    --check (452 frames) and --fuzz 150 (2,700 sequences) on the normal build: all the same. The fuzz found three real faults, fixed: a point
    just off an edge kept on one path and not the other, a steep piece off the screen not sampled finely enough
    (an asymptote's line could be missing after a pan), and a jump seen only after a pan not repainted.
  - --poi: 20 function sets against SymPy (polynomials, trig in radians and degrees, exponentials, ln, rational
    functions with asymptotes, sqrt, two-curve intersections): **20 of 20**, every root, turning point, y-intercept
    and crossing within 1e-6 and none extra; **112 exact labels, all 112 equal to the point** when read back by SymPy.
- Simulator additions (sim.c): `!KEY`, SIM_DEG, SIM_VARS, SIM_POI, SIM_ST.

## CGOS.g3a

**868,212 bytes before** (main 5a11348, built here) **-> 895,264 after (+27,052)**. Build output has no " error".
gt_clear.c's object is 24.2 KB of code (already -Os); the rest is library code it pulls in. It is the price of the
anti-aliased line, the sample cache, the point search and the label/Working code; I found nothing big to cut.

## Left

- **On the calculator**: (1) hold RIGHT: it should pan smoothly; (2) press + three times quickly: each press should
  show the scaled picture at once and only the last be plotted; (3) OK then RIGHT x5 through the points. If keys
  misbehave during a plot the cause is key_poll() at the top of gt_clear.c (it calls keys_update() itself, every
  16 evaluations).
- Only y = f(x) rows are drawn. r =, parametric and X = curves, and inequality shading, are not.
- Line Style Broken and Dot are drawn as a plain line.
- Asymptotes are gaps, not dotted lines with their equations; no points of inflection; touching curves not found.
- Exact turning points in letters when the answer is long; exact trig y in degrees.
- The absolute value cannot be typed into a formula from the Catalog (see Q4 above).
- **Second item of the brief (Graph&Table leftovers, gttest2's 9 misses): not done.** I looked: three are G-Solve
  Maximum's X readout, where the real OS shows -4.712389083 for -3pi/2 (true -4.71238898: its search stops early, and
  matching it means copying its method), two are 2 pixels of the integral's boundary and four are 1-2 pixels of the
  Tangent line's rasterising. None is a quick fix and none changes an answer.

## Files

- cgos/src/gt_clear.c (new), gt.h (gt_explore), gt_func.c (the Tools row, extras only)
- cgos/sim/sim.c (!KEY, SIM_DEG, SIM_VARS)
- cgos/tests/cleartest.py, cleartest_expected.txt, cleartest_cost.txt, baseline.txt (+ cleartest 23 23), README.md
