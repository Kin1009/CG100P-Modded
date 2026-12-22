# GT4: function memories as functions, and Graph&Table's missing inputs

Branch gt4 (from main b5d3a7d). Nothing pushed, calculator and main untouched.
Five commits: 6eb549c (part 1, the earlier run), 6bc305f (parts 2 and 4), 8d295bd (part 3), dceed9c (part 5), and this report.

**CGOS.g3a: 1,036,544 B (main b5d3a7d, built from a clean export) -> 1,054,508 B** (+17,964; 11 new packed images included).

Everything below was pressed on the real OS first (the TR emulator, OS 02.20, US region as found; 1 Dec 2026) and every
screen listed as done was compared with a real frame that is now in `cgos/tests/gt4_ref/` (index.json: app, keys, allowed pixels).
The allowances are the pixels known to differ for reasons outside this package: 19 = the y axis's top end label, 43 = that plus the
Trace pointer's blink, 9 = the label under a popup. Anything else is named below.

## 1. y1 as a function (the earlier run, 6eb549c)
- `y1(2)`, `y1(A+1)`, bare `y1` (the current x), `y1(y2(x))`, r / Xt / Yt / X= memories worked out in their own variable;
  6 nested calls or a memory that uses itself give **Stack ERROR** (measured: 5 nested are fine). DEL on y1 takes the 1 (measured:
  the OS's y1 is two characters, not one token).
- Calculate: VARIABLE > Function > y1 types it; the 41 scrape frames of that flow (`Calculate/tab0/variable/1:Function...`) replay
  at **0 px** (checked again in this run).
- Graph&Table rows use the rows being edited; Stack ERROR over the graph, BACK goes to the Function tab (measured).
- Code: `src/fn_fnmem.c` (evx_fnmem), the italic y is "\`y" in m2_to_ascii; `sim --eval` takes `@y1=expr`.

## 2. Row forms: domain, parameter list, list in the formula (6bc305f)
Keys (SIM_APP=gt, Function tab): `XTT SQUARE COMMA SHIFT 4 0 COMMA 2 SHIFT 5 EXE` = `y1=x², [0,2]`;
`ALPHA XTT XTT SQUARE MINUS 1 COMMA SHIFT 4 ALPHA XTT SHIFT LPAR 1 COMMA 2 COMMA 3 SHIFT 5 EXE` = `Ax²-1, [A=1,2,3]`;
`CATALOG` + 12 DOWN `OK 1` then `1 COMMA 2 COMMA 3 RIGHT XTT SQUARE EXE` = `{1,2,3}x²` (lists are on main: lst1).
- A domain draws only inside it. A family draws one curve per member: the row's colour, then the next ones of the colour cycle
  (measured blue, red, green). `Ax²-1(A=1)` works too. Lists of different lengths: nothing drawn (the OS says Dimension ERROR: not built).
- Trace on a family: UP / DOWN go through the members, DOWN from the last goes round to the first (measured).
- The Table of a domain or family row: **Invalid Graph Type** over the tab it came from, then the Function tab (measured).
- How: `gt_eval` rewrites the row's text for `gt_member` (row_form in gt_graph.c); the text is still made once per curve, not per point.

## 3. Tools > Linear Equation (templates) (8d295bd)
Keys: Function tab on an empty row: `TOOLS 2` (the picker), `OK` or `DOWN OK`; type a value, `EXE` to the next, `EXE`/`OK` on Execute.
- The full-screen picker (its two pictures and the template text cut from the OS: `assets/gt_lin_*.png`), the coefficient screen
  (a, b, c / m, x₁, y₁; 0 at first; a typed value replaces; the pencil on the lit row; Execute), the row's `1:Line` with the values on
  lines, OK on it opens the values again, and the graph: **0 px on 10 of 14 frames**; the row's small `x+` / `y+` / `y-` / `(x-` glyphs
  are 16 px off (the OS's glyphs for x and y there are not the menu font's).
- b=0 makes an X= row (manual), so its Table is Invalid Graph Type.
- The row keeps its formula in e (y1 in Calculate gives its value: checked `y1(3) = -2` for x+2y+1=0) and `template,v1,v2,v3` in e2,
  which the shared store already saves: it comes back after a restart (checked with SIM_STORE).

## 4. r=, Param and X= beyond drawing (6bc305f)
- **Trace** along r= and Param rows: T (θ) from the View Window's minimum in steps of its pitch; readouts `r=` / `θ=` on the bottom
  row, or `T=` above `X=` / `Y=`; labels `r1=1+cos(θ)`, `f1=cos(T),sin(T)`; the point's coordinates cut to 6 characters (measured).
  Keys: `UP OK 1 2 DOWN 1 PLUS COS XTT RPAR EXE NEXTTAB 1 TOOLS 3` then LEFT / RIGHT.
- **Tables**: r= rows give `θ` and `r1` columns, Param rows `T`, `Xt1`, `Yt1` (both in the row's colour); the selected cell's label
  is the row's (measured, 0-4 px).
- **Invalid Graph Type** for a Table with an X= row on (measured).
- **Graph Solve on r=** (each item pressed on the OS with r=1+cos θ): Root, Maximum, Minimum, Intersection and y-Intercept do nothing
  (the graph again); **x-Cal asks `r:`** and gives each θ where r is that (RIGHT the next), **y-Cal asks `θ:`** and gives r; both built.
  On X= rows Root does nothing (measured, built). ∫dx on r= and every item on Param rows: not pressed (see NOT VERIFIED).

## 5. Settings > Table with Graph (dceed9c)
Keys: `SETTINGS 2 BACK PREVTAB` (the split Table tab), `TOOLS 1` Switch Active Window, then `TOOLS 2` Graph-Link.
- The graph window in the left half (the View Window in 186 columns, rows to 167, the whole window's grid), the table on the right
  with one y column; nothing drawn until Switch Active Window, which plots the table's points (3 x 3 dots) and makes the graph window
  active (no cell lit, the window down to the tabs). Tools lists for both windows as the OS's. Graph-Link: the pointer at the table
  cursor's point, the formula, X= / Y=, no tab bar, UP / DOWN move both (measured, 9-43 px = the known labels).
- How: `GX1` is `GX0 + gt_gw` (GW everywhere else), so draw_graph draws the half window itself; Recursion's split (recur_graph.c) has
  its own window and data, so nothing of it could be called, and nothing was copied.
- **Graph Simultaneously**: CG100+ shows a finished picture after every key (the graphs are not animated one by one), so On and Off already
  look the same when done; nothing changed. NOT VERIFIED on the emulator.

## Tests
- New suite rows: **gt4test 109 of 109** (baseline 47 -> 109): 76 real-OS frames (14 from the earlier run + 62 from this one) and 33 values
  through `sim --eval` (y1 nesting, Stack ERROR at 6, circular pairs, r/Xt/X= memories, Degrees). The new frames went into gt4test, not
  gttest2 (gttest2 keeps the earlier run's 4 frames: 543 of 552, unchanged).
- vartest 107 (earlier run: a function typed in Graph&Table gives y1(3) in Calculate).
- `cgos/tests/run.sh`: ALL AT BASELINE (25 suites). tooltest 340, formtest 255 + 402, fbtest 130; the CAS suites were not touched.
- costtest: 470 keys, 0 slower; 3 new sequences (gt-linear, gt-twg, gt-family-trace); `costtest gt --check` 263 frames the same;
  `cleartest --check` 264 the same. The Linear Equation entry redraws its whole screen per key (about 6.5 M instructions here).
- Calculator build: no " error".

## NOT VERIFIED (no real frame)
- y1 in Equation's Solver and in Recursion: they evaluate through m2_to_ascii, so y1 reads the shared store there; no frame taken.
- Graph Solve on Param rows; ∫dx on r= rows; G-Solve on a family (it works on the first member).
- Trace on a domain row outside its domain; typing a number in r= / Param Trace (asks `θ:` / `T:`).
- Table with Graph: Graph Points (Joined) in the half window, a table with several functions, r= / Param rows there.
- Graph Simultaneously (above).

## Known differences left
- Function tab of r= / Param / X= rows (there before this package): the header still says "Type: y=" (a fixed picture), the labels are
  not bold, Param has no empty Yt row under the empty Xt row.
- T / θ readout after the first step: 0.0628318531 here, 0.062831853 on the OS (the other readouts match).
- A long row being typed scrolls sideways on the OS (`Ax²-1,[A=1,2,3]`: 1485 px), not here (math2d).
- A Line row's Tools menu still has Change Symbol (the OS's has not).
- Table with Graph: Trace, Zoom and Sketch in the half window do nothing; BACK there does not hide the tabs.
- Lists of different lengths in a row: the OS's Dimension ERROR is not shown.

## Lines added outside the package
- `cgos/src/gt.h`: the GT4 declarations (gt_member, gt_members, gt_has_form, gt_member_col, gt_table_invalid, gt_lin_kind, GT_SPLIT_W,
  gt_split_*), and **one line changed**: `#define GX1 (GX0 + GW)` -> `(GX0 + gt_gw)` with `extern int gt_gw;` above it.
- `cgos/tools/mkpacked.py`: one NAMES line (11 gt_lin images); `cgos/src/packed_assets.c` regenerated by it (+55 lines).
- `cgos/assets/fxconv-metadata.txt`: a `gt_lin_*.png: custom-type: skip` block; `cgos/assets/gt_lin_*.png` (11 crops of real frames).
- `cgos/tests/costtest.py`: 3 SEQ lines; `costtest_baseline.txt`: 40 lines appended (nothing else rewritten).
- `cgos/tests/baseline.txt`: gt4test line.
- Earlier run (6eb549c): `sim/sim.c` (@y1= in --eval, +15), `eval.c` (Stack ERROR text, ev_inner, +14), `eval.h` (EV_STACK),
  `evext.c` (PKG(evx_fnmem) and its call), `math2d.c` (the italic y in m2_to_ascii, +3), `tests/vartest.py` (+16), `tests/gtref`.

## Emulator
It was frozen at the start (keys ignored); reloaded with open_embed.js + trpage.js click 17 289 while holding the lock. It needs about
0.7 s between keys since. Left in the US region as found; Settings > Table with Graph put back Off; its Graph&Table rows now hold y1=x²-1.
