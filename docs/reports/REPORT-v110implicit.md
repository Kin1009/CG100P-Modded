# REPORT v110implicit: Graph&Table plots any relation in x and y

Branch `v110implicit` (worktree `~/dev/cg100-addins-v110implicit`, from main 5d3b9542, which has not moved since).
One commit with everything and this report.

No other repo was touched, so there are no v110implicit branches anywhere else. A throwaway copy of main 5d3b9542
(`git archive` into `/tmp/v110i/main`) built main's simulator and calculator build for the A/B checks below.
Nothing was flashed, copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v110implicit.md`): looked for at the start, before each major step and before finishing.
It never existed, so there were no notes to act on.

## Read this first: size, and a merge note

* **CGOS.g3a 2,090,864 B: main 2,088,768 B + 2,096 B, 6,288 B under the 2 MiB** that gint1test, batlogtest,
  v1giactest, v101tlbtest and v101crashtest check. The feature's code is ~13.7 KB. Two things paid for it:
  * trimming my own code (Graph Solve's curve search shares Trace's `et_find`; logb, root and the hyperbolic
    functions are left to the point-by-point path);
  * **zlib for Statistics' and Equation's tab bars**, the same way v110daily packs HOME's picture (`mkpacked.py`'s
    `ZLIB` set, `assets_unpack` inflating a block whose length has its top bit set). stat_tabs goes from 9,195 to
    1,835 B and eq_tabs from 6,291 to 1,604 B. All 77 packed images decode to main's pixels and palettes (a Python
    decode of both `packed_assets.c`). On cgemu, with the real calculator build, Statistics' and Equation's first
    screens are pixel for pixel main's (`docs/shots/v110implicit/emu-zlib-tabs.png`).
* **Merge note with v110daily:** v110daily brings the same zlib code in mkpacked.py and packed_assets.c, with
  `ZLIB = {'home_sel'}`. The two branches' lines are the same apart from that set. Resolve the conflict by taking
  the union (`ZLIB = {'home_sel', 'stat_tabs', 'eq_tabs'}`, both comment lines), then run `python3 tools/mkpacked.py`
  to regenerate packed_assets.c, and take `opt1_packed.txt`'s three lines from that.
* Static RAM (.data+.bss, gcc-nm of the calculator ELF against main's): **+325 B** (`eq_txt[200]`, Trace's state,
  a few pointers). The drawing borrows 16 KB of heap for the corner cache while it draws, and ~25 KB for the
  inequality bitmaps while it shades. If there is no memory it still draws: without the cache, slower; without the
  bitmaps, unshaded. The giac build: CGOS-giac.g3a 5,178,764 B, and v1giactest (52/52) and v1hwtest (69/69) pass.

## 1. Plotting any relation: fast and right

* **What was wrong:** an Equation row (V1GRAPH: "Eq1:" rows, typed whole or from Setup > Type) was drawn by
  marching squares on a fixed 6-dot grid, from point values. On main's simulator, checked against each curve's
  own formula (`tests/v110implicittest.py`, section 1):
  * the double line (x−y)²=0 and the lone point x²+y²=0 were not drawn at all (they never change sign);
  * y−tan x=0 had 1,094 dots on false vertical lines down the poles, up to 36 dots from the curve, and gaps beside
    them;
  * sin x=cos y lost its crossings (28 points of the curve with no dot near);
  * the node of y²=x²(x+1) was broken (8 missing, 18 false);
  * xy=4, y²=x³−x, the ellipse and 1/x each had 6–16 dots off the curve by 2.1–2.7 dots;
  * x²/4+y²/9≤1 was a Syntax ERROR.
* **What changed:**
  * `eval.c`: **`ev_box`**, interval arithmetic over the line cache's compiled steps (OPT1's `ec_line_t`):
    + − × ÷, powers (odd roots such as x^(1/3) included), sin cos tan sec cosec cot, asin acos atan, √, ln, log and
    abs, in Degree, Radian or Gradian. It also says when a box goes partly outside where the text has values
    (`EV_BOX_PART`) and when it holds a pole (`EV_BOX_JUMP`). A box of zero size is a fast point value. A text it
    can't read (a long one, nCr, lists) answers −1 and is worked out point by point as before.
  * `gt_graph.c`, **the plotter**:
    * The window is split into boxes of 48 dots. A box whose interval excludes 0 is left at once. Otherwise it is
      quartered, down to boxes of 6 dots, each of which is four 3-dot leaves.
    * In a leaf, the curve is joined through the edges where the sign changes (marching squares). The corners are
      worked out once (a cache), and a saddle's middle value decides which corners join.
    * **Poles:** a sign change in a box holding a pole is halved towards the change. If the values grow (near a
      root they shrink), or a pole is still there 3/4096 of a dot away, it is a pole and is not drawn.
    * **Touching zeros** (a box whose interval only touches 0) and the edge of where the row has values are
      looked at dot by dot, in boxes of 0.9 dots. That draws (x−y)²=0, the lone point x²+y²=0 and √x+√y=2 up to
      its ends.
  * **Inequalities**: each row's region is a bitmap. An Equation row fills it from an interval quadtree (64 dots
    down to 1, a point test where the boxes can't decide). y and x rows fill it as before, column by column. Settings
    > Ineq Region Type then combines the bitmaps (Intersection: only the overlap, in the last row's colour; Union:
    each row's own), in Casio's every-other-dot pattern.
* **How it was checked** (v110implicittest, 80 checks, and `/tmp` A/B harnesses against main's simulator):

  | relation | main: false / missing dots | now | draw key, main → now (SIM_COST) |
  |---|---|---|---|
  | x²+y²=9 | 0 / 0 | 0 / 0 | 7.45 M → 4.07 M |
  | xy=4 | 6 / 0 | 0 / 0 | 5.12 M → 2.67 M |
  | y²=x³−x | 16 / 0 | 0 / 0 | 7.42 M → 3.40 M |
  | sin x=cos y | 8 / 28 | 0 / 0 | 6.71 M → 6.67 M |
  | x²/4+y²/9=1 | 12 / 0 | 0 / 0 | 10.51 M → 4.13 M |
  | (x−y)²=0 | not drawn | 0 / 0 | |
  | y²=x²(x+1) | 18 / 8 | 0 / 0 | |
  | y−tan x=0 | 1,094 / 0 | 0 / 0 | 7.54 M → 9.12 M |
  | y−1/x=0 | 8 / 0 | 0 / 0 | 6.92 M → 3.40 M |
  | folium x³+y³=2xy | 6 / 0 | 0 / 0 | 8.23 M → 4.29 M |
  | lemniscate | 10 / 0 | 0 / 0 | 11.39 M → 5.32 M |
  | x²=y² | 8 / 0 | 0 / 0 | |
  | sin(xy)=0.5 | 66 / 0 | 0 / 0 | 8.71 M → 12.60 M |
  | x^y=y^x | 10 / 2 | 0 / 0 | 11.62 M → 5.19 M |
  | y−ln x=0 | 4 / 0 | 0 / 0 | 9.26 M → 2.66 M |
  | √x+√y=2 | 2 / 112 | 0 / 0 (see below) | 10.72 M → 2.36 M |

  * "False" means a dot of the row's colour more than 2 dots from the true curve; 2 dots is the pen's own reach,
    and every curve here stays within 2.0. "Missing" means a point of the curve more than 1.5 dots from any dot.
    The truth is each curve's own formula, sampled 0.2 dots apart (in the suite), or a 0.1-dot sign-change grid.
  * √x+√y=2 shows 20 "false" dots in the grid harness. They lie on the axis near (4,0), where the true curve is
    within 0.02 dots of y=0, and the grid's row there falls just below the axis, where √y is undefined. Those dots
    are on the curve.
  * Two cases cost more than on main, and main got both wrong:
    * y−tan x=0 (9.1 M): its poles force boxes down to their smallest size. I first had 28.8 M, then cut it by
      checking a box only on every fourth halving and stopping as soon as the values grow.
    * sin(xy)=0.5 (12.6 M): its curve runs across the whole window, and the cost follows the curve's length.
    * Both are DEVICE-TODO lines to time on the calculator.
  * In Degree, y−sin(30x)=0 and y−tan(30x)=0 match their formulas too.
* Unchanged: `x²+y²≠9` in a y= row still draws its comparison's 0/1 value, exactly as main and + off do. Casio's
  graph rows don't take ≠ as a relation, and an Equation row with ≠ is a Syntax ERROR, as a second relation is.

## 2. Typing: Casio's keys pick the row's type

* **What was wrong:** `row_relation` (V1GRAPH) only made an Equation row from "=". With + on, `x²+y²<9` typed in a
  y= row drew the comparison's 0/1 value as a step (1 for −3<x<3, with Y=0), and `y>x²` (> from the CATALOG) drew a
  flat line at y=0. Both were wrong answers.
* **What changed** (`gt_func.c`): the top-level relation decides the row's type. With = < > ≤ ≥ (= is SHIFT (, the
  others are in CATALOG > All > Symbol):
  * `y op f` becomes a y row with that relation;
  * `f op y` becomes a y row with the relation turned round (x²<y is y>x²);
  * anything else becomes an Equation row with the relation (shaded if it isn't =).
  * **TOOLS > Change Symbol** now works on an Equation row too. It is Casio's list (= > < ≥ ≤) and rewrites the row's
    relation; Tools' rows below it move down one, as on a y= row.
* **How it was checked:** v110implicittest section 3:
  * x²+y²<9 → Eq1;
  * y<x² → y1< row, shaded below;
  * Change Symbol is listed with its five rows;
  * changing = to ≤ shades the disc.
  * With + on, main drew y>x² as a flat line; now it is shaded (`docs/shots/v110implicit/regions.png`).

## 3. Trace along the curve

* **What was wrong:** Trace skipped Equation rows (not `trace_row`).
* **What changed:**
  * Trace starts where the curve crosses the window's middle column, at the crossing nearest the middle row. Each
    LEFT/RIGHT is 3 dots along the tangent, then Newton's steps across the curve put it back on.
  * RIGHT keeps going the way the last RIGHT went, so it goes round a closed curve and through its upright places.
  * **It stops on the nearest key point on the way:** ROOT and Y-ICEPT, exactly on the axis, and MAX/MIN where the
    slope is 0. A point that is two at once is named "ROOT, Y-ICEPT", as v110trace's snapping does for y= rows.
  * A number key asks X: and goes to the point of the curve at that x nearest the one shown. OK keeps a mark.
  * Settings > Derivative shows dy/dx = −F_x/F_y in place of Casio's T= row, written as y= rows write it.
* **How it was checked:** v110implicittest section 4, on x²+y²=9:
  * the start is (0,3);
  * all 50 steps are on the circle (|x²+y²−9| < 1e−8);
  * the 48th RIGHT stops on ROOT with X=3, Y=0 exactly;
  * dy/dx = −x/y.

  On y²=x³−x the 10th RIGHT stops on MAX (−0.5773502692, 0.6204032394), which is −1/√3 to 10 digits.
* **Fixed on the way:** the turning point was first found from a slope taken 0.25 dots apart, whose error h²·f''' put
  x off by 2·10⁻⁵ (−0.577330222). Now the sign of the slope comes from a step of 10⁻⁷ of the window. The suite checks
  this value.

## 4. Graph Solve on Equation rows

* **What was wrong:** Graph Solve listed only y= rows, so Equation rows could not be picked.
* **What changed:**
  * Equation rows can be picked for every Graph Solve item except ∫dx: Root, Maximum, Minimum, Intersection,
    y-Intercept, x-Cal and y-Cal.
  * Crossings with a line (an axis, x-Cal's y=Y, y-Cal's x=X) go through the existing zero finder along that line.
  * Maximum and Minimum, and two Equation rows meeting, walk the curve with Trace's `et_find` (bisection between
    points of the curve, each put back on it).
  * Values are sorted by x and shown one by one with LEFT/RIGHT, as for y= rows. Graph Solve's exact values and
    Show Working are for y= rows only and are left out here.
* **How it was checked:** v110implicittest section 5, to 10 digits:
  * x²+y²=9: Root ±3; Max (0,3); Min (0,−3); y-Intercept ±3; x-Cal Y=1 ±2.828427125; y-Cal X=2 ±2.236067977;
    with y=x ±2.121320344;
  * xy=2 meets the circle at its four points ((9±√65)/2)^½;
  * y²=x³−x: Root −1, 0, 1; Max and Min at x=−1/√3.

## 5. Seamless

* **Casio's look, keys and words:** the rows, TOOLS lists, Change Symbol list, readouts (X=, Y=, ROOT, MAX, INTSECT,
  dy/dx) and shading are Casio's own. There is no new screen and no new Settings row (none was needed).
* **Found from the question's words:** a HOME search entry, "Circle, Inequality  Function tab". It is found by
  circle, ellipse, implicit, relation and inequality. Its EXE says "Graph&Table, Function tab: type / x²+y²=9,
  = SHIFT (, < CATALOG".
  * Not "region" or "shaded": nov3fix3test pins "area of the shaded region" to Area alone.
  * It is last in `screens[]`, so no other entry's id moves.
* **Help:** one line under Graph&Table in CG100+ Help (SHIFT TOOLS), for the student who never opens search.
* **+ off is the OS:** with SIM_VANILLA=1, main's and this build's screens are pixel for pixel the same. That covers
  y rows, x rows, inequalities, Intersection/Union, Trace, every Graph Solve item including ∫dx, and an Equation
  row's TOOLS. v110implicittest checks 4 of these + off frames, recorded with main's simulator.
* **Screens the job doesn't touch stay identical** with + on too: y-row Trace, Graph Solve and Change Symbol (4
  frames from main's simulator in the suite). HOME, the power-off effect and the start-up are pixel for pixel main's
  (`docs/shots/v110implicit/daily.png`).
* **Every theme and Full Screen:** drawn and shaded in Dark, Casio Unlocked, Midnight, Full Screen and Full Screen
  Dark. SIM_THEMECHECK finds nothing (suite section 8).

## Tests

* **New: `tests/v110implicittest.py`, 80/80, in run.sh and baseline.txt.** Main's simulator passes 24 of the first
  73 of its checks. It covers:
  * 11 curves against their formulas (Radian and Degree), plus the lone point;
  * 6 regions;
  * typing and Change Symbol;
  * Trace, including the cubic's MAX;
  * 11 Graph Solve values;
  * 5 speed bounds;
  * 8 frames recorded with main's simulator (`tests/v110implicit_frames/`);
  * 3 themes / Full Screen with the theme check;
  * search, its EXE, + off search, Help;
  * the novice's keys from HOME (5, type x²+y²=9 or x²+y²<9, draw, Graph Solve > Root).
* **Suites whose recorded values changed, each looked at:**
  * **ux2test:** 5 frames of Equation rows were re-recorded, all looked at side by side with the old ones:
    * eq-graph, eq-with-function: the circle's outline is a dot different;
    * eq-graph-cubic: y=1/x's pole line is gone;
    * eq-graph-tan: no lines down the poles and no gap at x=−1.4;
    * eq-tools: Change Symbol is the 2nd row, as on a y= row.
  * **opt1test:**
    * 2 screen lines (graph-circle-eq, graph-tangent-eq): only the circle's outline differs; Tangent's line, values
      and Working are the same.
    * 26 corpus lines: the search list gained "Circle, Inequality". A script compared every differing key's screen
      with main's: 20 differ only in the scrollbar's column (x 349–351). The other 6 (CL, INEQUA, INEQUALITY, …)
      show the new entry as the last row, with every row above it main's.
    * opt1_search.txt re-hashed: every list is main's plus the one new id, with no other entry moved (checked list
      by list against main's simulator).
    * 2 packed-image lines (stat_tabs, eq_tabs, the zlib bytes): pixels the same, see above.
  * **uxtest:**
    * search-circ and search-second-row re-recorded: the third row "Circle, Inequality" is the only difference.
    * "search: DOWN wraps" now presses DOWN three times for CIRC's three rows.
* `cd cgos && tests/run.sh`: **ALL AT BASELINE** (with CGOS-giac.g3a, CGOS-cmtest.g3a and hwbig built for the cgemu
  suites, go on PATH).
* Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, no new warnings
  (an uninitialised-variable warning in Trace's step was fixed).

## Pictures (`docs/shots/v110implicit/`, all looked at)

* `curves.png`: 9 relations, main's simulator beside this build's. Main shows a Syntax ERROR for ≤, broken
  crossings, pole lines, no double line and no lone point.
* `regions.png`: the Function tab typed, x²/4+y²/9≤1, Intersection, Union, y<x² typed, Ineq Region Type, an
  Equation row's TOOLS, Change Symbol, ≤ shaded.
* `trace-gsolve.png`: Trace start, ROOT stop, dy/dx, the cubic's MAX, Root, Maximum, x-Cal, Intersection with y=x,
  two Equation rows meeting.
* `themes.png`: Dark, Casio Unlocked, Midnight (Trace), Full Screen, Full Screen Dark, + off.
* `found.png`: HOME search CIRCLE, its EXE, INEQUALITY, Help, from HOME, + off search.
* `daily.png`: the power-off effect (frames 0, 30, 60, off), ON's first frame and HOME, main's and this build's, all
  "same as main".
* `emu-zlib-tabs.png`: cgemu, Statistics and Equation, main's calculator build beside this one.
* They are made by `tests/v110implicitsheets.py OUTDIR --main MAINSIM`.

## DEVICE-TODO (`~/dev/cg100/DEVICE-TODO.md`, 5 lines)

* Draw time on the calculator for the circle, tan and sin(xy)=0.5.
* Shading in Light, Dark, OLED and Full Screen on the real panel.
* Trace's step speed and Graph Solve's values.
* The zlib tab bars at a cold start.
* The giac build drawing, tracing and solving an Equation row.
