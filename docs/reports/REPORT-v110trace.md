# REPORT v110trace: graphs that find the important points for you

Branch `v110trace` (worktree `~/dev/cg100-addins-v110trace`, from main cff9bf9c; main c76a760d, v103theme2, merged
in at 4f52005a before the A/B checks). Commits: 5993688d (everything, Residual Plot and the regression Trace stops
included), d20d7bb5 (cut to fit the add-in's 2 MiB, suites at baseline), and this report.

No other repo or branch was used, so there are no v110trace branches elsewhere. A throwaway detached worktree of
main c76a760d (`/tmp/v110t/main`) built main's simulator, CGOS.g3a and giac build for the comparisons below; it has
been removed. Nothing was flashed, copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v110trace.md`): looked for at the start, before each major step and before finishing. It
never existed, so there were no notes to act on.

## Read this first: the 2 MiB

The first full build was **CGOS.g3a 2,103,192 B, over the 2 MiB (2,097,152 B)** that gint1test, batlogtest,
v1giactest, v101tlbtest and v101crashtest check (cu-loader's fixed RAM map). Main was 2,086,764 B: only 10,388 B
were left for all of 1.1.0. -Os is already on; `#pragma GCC optimize("Oz")` over the new code changed nothing.
The SH-4 has no FPU, so every double operation in the searches is a libgcc call, and numeric code is big.

To fit, I took out what an AQA student loses least (all of it is still in **5993688d** to bring back when there
is room):

| taken out | bytes | why it was the one to go |
|---|---|---|
| Statistics: Residual Plot (brief item 3) | ~1.8 KB | residuals are not in AQA 7357; the student tube is AQA only |
| Statistics: Trace stops on a regression curve | ~2.8 KB | the brief's "(and Statistics graphs ...)"; roots or turning points of a fitted curve are never asked |
| Key Points' point browser (LEFT/RIGHT, foot readouts, TOOLS > Show Working) | ~0.8 KB | Trace stops on the same points with the same names and exact values; Graph Solve gives the working |
| the exact x of a vertical asymptote (`gt_exact_asym`) | ~0.5 KB | decimals stay right (x=1.570796327, label x=1.5708); rational asymptotes are whole numbers anyway |

Now: **CGOS.g3a 2,096,676 B, 476 B under 2 MiB (+9,912 B on main).** The next 1.1.0 merge that adds code will
not fit without something giving way. Static RAM in the giac build: 505,616 B against main's 505,520 B (+96 B).
The key-point tables live on the heap while Trace or Key Points is open, as the giac build's notes ask.

## 1. Smart Trace (Graph&Table > Graph > TOOLS > Trace, + on)

* **What was wrong:** Casio's Trace moves 3 dots a key, so it never lands on a root or a turning point. Next to
  the minimum of x^3-x it reads X=0.6, Y=-0.384. A student wanting the minimum had to leave Trace for Graph
  Solve > Minimum, one kind of point at a time.
* **What changed:** LEFT and RIGHT stop on every key point they pass:
  * roots, MAX and MIN;
  * the y-intercept;
  * crossings with the other y= graphs that are on;
  * vertical asymptotes.

  The stop shows Graph Solve's name at the right above X= and Y= ("MIN", "ROOT, Y-ICEPT", "INTSECT", "ASYMPTOTE")
  and its exact values in blue (Graph Solve's `gt_exact_one`, which checks each exact value against the
  decimals). Between points the 3-dot steps are Casio's, unchanged. On an asymptote its line is drawn dashed and
  Y=ERROR shows. A number typed to jump also lands on a point when it is one. The search runs once, when Trace
  opens (or the graph changes), after the first frame is already on screen.

  The points come from Graph Solve's own searches (`find_turns`, `find_zeros`) plus an asymptote finder (in
  `gt_graph.c`, "V110TRACE"):
  * a pole is found by golden section on |1/f| with the 1e9 value cap lifted, then checked to run off
    (`near_asymptote_raw`, Graph Solve's check before its rounding);
  * a domain edge (ln x at 0) is found by halving to the edge, then checked that the values keep growing;
  * a turning point within 2 columns of an asymptote is not one;
  * a MAX or MIN must have the slope rise then fall (or the reverse), so tan's jump is rejected.

  Not in the half-window Trace (it goes by the table's rows), not on r= or Param rows (T steps), no crossings
  for families.
* **How it was checked** (`tests/v110tracetest.py`, in run.sh, 159/159). 26 graphs (polynomials, 1/x, 1/x^2,
  rationals, tan, ln, sin, cos, e^x, xe^-x, sqrt, a hole, two pairs of graphs) are checked against SymPy:
  * every point is a real root, turning point, crossing, intercept or asymptote: none wrong at 1e-7 relative,
    and none either when tightened to 5e-11;
  * none is missed away from the window's edge columns;
  * every exact value equals SymPy's to 1e-12;
  * the horizontal asymptotes match SymPy's limits.

  A sweep of each graph (LEFT to the left edge, RIGHT across) checks that every Trace stop is one of those
  points. Other checks:
  * the stop names and exact rows (MIN (sqrt3)/3, the asymptote of 1/(x-1), tan at pi/2, the sin/cos crossing
    at pi/4, sqrt2/2);
  * steps between stops stay Casio's columns, and LEFT comes back the same way;
  * the number key jump;
  * the other graph with UP/DOWN;
  * Full Screen and Dark;
  * from HOME;
  * + off is Casio's Trace, frame for frame.
* **Speed** (sim instructions for the key, main / branch):

  | key | main | branch |
  |---|---|---|
  | x^3-x, Trace opens (TOOLS 3) | 345,944 | 2,806,798 |
  | tan x, Trace opens | 351,115 | 5,761,239 |
  | x^3-x, RIGHT | 381,522 | 382,120 |
  | tan x, RIGHT | 413,447 | 414,083 |
  | x^3-x, RIGHT onto the MIN (exact values worked out) | 382,656 | 675,425 |
  | x^3-x, Graph Solve > Root (for scale) | 3,031,617 | 3,056,745 |

  The search costs about one Graph Solve, once, behind a frame that is already drawn. Every key after that
  costs what Casio's does.

## 2. Graph Solve > Key Points (the labelled sketch)

* **What was wrong:** a "sketch the curve" question needs every intercept, turning point and asymptote. On
  Casio that is one Graph Solve item per point, and there is nothing for asymptotes.
* **What changed:** Graph Solve's list gets a 10th row, **Key Points** (+ on; + off keeps Casio's 9). It draws
  the graph with every key point:
  * each point is a dot labelled "(x,y)", exact where the small font can show it (fractions, sqrt, minus),
    otherwise 5 significant figures (1.5708, not the OS label's cut 1.5707);
  * each vertical asymptote is a dashed line with "x=..." at the top;
  * each horizontal asymptote is a dashed line with "y=...". These are the CAS's limits at +-infinity
    (`cas_limit_inf`, new `gt_exact_hasym`), each checked by value at +-1e6 and +-1e7 and drawn only then.

  Labels go in free room: 12 places round a point, clear of the dots, other labels, the axes' O and the top
  row. With two y= graphs, "Select graph" comes first. With nothing in the window: Not Found. BACK, AC and HOME
  leave. Reuses Graph Solve's searches and exact values and the Trace engine above. The decimals frame shows
  before the exact values are worked out.
* **How it was checked:** v110tracetest:
  * every point and asymptote of the 26 graphs against SymPy, as above (the SIM_KPLOG list);
  * the labels of x^3-x, exactly ((-sqrt3)/3, (2sqrt3)/9) etc.;
  * (2x+1)/(x-3): x=3, y=2, (-1/2,0), (0,-1/3);
  * two graphs, Not Found, BACK;
  * Full Screen, Dark, OLED;
  * from HOME.

  The sheets show 13 screens.

## 3. Residual Plot (Statistics): built, checked, taken out

Built as one item after Comment in a regression's Results > TOOLS (Comment kept its 3). It showed the residual
plot and the residual standard deviation sqrt(SS_res / (n - number of constants)). Checked against SymPy's least
squares: 0.7766431633 for ax+b and 0.8047478162 for ax^2+bx+c on the same lists. Then taken out for the 2 MiB
(above); it is in 5993688d (`residuals()`, `resid_draw()`, `residual_plot()` in stat.c, and its tests in
that commit's v110tracetest). Noticed, not changed: Casio's own "Save Residuals in List" in a regression's
Tools does nothing, in both of stat.c's menus.

## Other graphs the brief named

* **Statistics graphs:** Trace on a regression graph stopping on the fit's roots, turning points and
  y-intercept was built and checked against SymPy's fits (quadratic, linear, cubic; turning points by bisection
  on the fit's own derivative, to 10 digits). Taken out for the 2 MiB; in 5993688d. v110tracetest checks that
  Statistics' Trace is Casio's, + on and + off.
* **Conic Graphs:** not built in CG100+ (a LATER stub in apps.c), so there is nothing to trace.
* **Recursion:** its Trace already goes term by term (every stop is a term); there is no curve between to snap
  to.

## Seamless

* **Words, keys, look:**
  * Graph Solve's names, readouts and exact row are its own (`exact_row`, split out of `show_result` with
    identical pixels);
  * the pointer is Graph&Table's;
  * Key Points has the graph's own status bar;
  * Casio's menu badges (0 on the 10th row).
* **Found where a student looks:** Trace's stops need no finding. Key Points is the last row of Graph Solve. The
  search lists "Key Points  Graph Solve" for KEY, SKETCH, LABEL, TURNING and ASYMPTOTE, and EXE says where it
  is. It is one `screens[]` entry in catalog.c, which both HOME's search (CATALOG on HOME: KEY lists it first)
  and Calculate's SHIFT CATALOG read. The v110search branch has no commits yet (it is at cff9bf9c), so there is
  no separate index of its own to add to. Not "stationary":
  statpts() already answers that, and uxtest's frame stays.
* **Help:** two lines under Graph&Table: Trace's stops, and Key Points.
* **No tour line and no Settings row:** the + switch (System > CG100+) is the choice. SIM_VANILLA=1 is Casio's
  Trace and Graph Solve, frame for frame (checked).
* **Light untouched:** `tests/v110traceab.py` runs 40 screens from HOME, + on and + off, on main's sim and the
  branch's. 77 of 80 runs are identical; the three that differ are the ones the job changes on purpose (+ on):
  * Graph Solve's list;
  * the Trace start (x=0 is a key point, so it is named);
  * Help's first page (the scroll mark of a longer page).

  The daily screens (power-off, the black, ON, HOME) are pixel-identical to main's.
* **Themes and Full Screen:** checked in Dark, OLED and Full Screen (sheets). In Full Screen the exact row
  stands where Graph Solve's does on main.

## Suites

`cd cgos && tests/run.sh` (go on PATH; CGOS.g3a, CGOS-giac.g3a, CGOS-cmtest.g3a and HwBig built): **every suite at baseline**. The last full run scored all of them but v101tlbtest, which hit run.sh's 900 s cap while everything else ran beside it (exit 124, no score). Alone it passed 42/42 in 10 min 43 s, and `score.py` said ALL AT BASELINE. It passed inside the cap in the run before, and it tests the code-map build, not this job's screens.
v110tracetest added (baseline 159). The calculator build `./build.sh cgos` has 0 errors.

Frames re-recorded, each because the job changes that screen on purpose (each looked at against main's sim):

| frame | why |
|---|---|
| ux2_frames/help-graph.png | the two new Help lines |
| onb_ref/help-first.png | Help's scroll mark (a longer page) |
| homes4_frames/graph-solve-list.png | Graph Solve's 10th row, Key Points |
| ux7_frames/trace-dy-dx-deg.png | Trace starts on (0,0) of sin x: "ROOT, Y-ICEPT" above dy/dx |
| opt1_screens.txt, opt1_search.txt | see below |

ux2test's `--update` also rewrote 16 frames that differ only in the scroll strip the suite masks; they were put
back to main's.

opt1 compares against main's screen hashes, so the first full run gave 308/396. Every difference was traced
before re-recording:
* **Searches:** all 63 lists equal main's exactly once Key Points is taken out and the ids after it are shifted
  back (`screens[]` ids are indices, never stored). 44 runs list Key Points.
* **Key sequences:** all 25 end on main's exact final screen. The 1 to 3 keys that differ are each a search list,
  Graph Solve's list, or the Trace start.

opt1_packed.txt was not changed (`--update` had added two of main's own images).

## Shots (docs/shots/v110trace/, all looked at)

* `trace.png`:
  * x^3-x from the start (0,0), onto the MIN with its exact values, and the next 3-dot step;
  * tan x at pi/2 (dashed, ASYMPTOTE, Y=ERROR);
  * xe^-x's MAX (1, 1/e);
  * sin x and cos x crossing at pi/4;
  * Full Screen, Dark, and + off (Casio's).
* `keypoints.png`:
  * the Graph Solve list;
  * Key Points on x^3-x, (2x+1)/(x-3), tan x, ln x, 1/(x^2-4), xe^-x;
  * two graphs (Select graph, then x^2);
  * Not Found;
  * Full Screen, Dark, OLED.
* `find.png`: search KEY, its EXE, Help's Graph&Table page.
* `daily.png` / `daily-before.png`: power-off, the black, ON, HOME (branch / main: identical).

Made by `tests/v110tracesheets.py OUTDIR` and `tests/v103theme2sheets.py OUT.png 0 --daily [--sim main]`.

## For the real calculator (DEVICE-TODO.md)

Four lines (v110trace):
* Trace and Key Points speed;
* label legibility;
* no memory trouble after many uses;
* the giac build starting.
