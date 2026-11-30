# P1: menu and key-press speed, whole OS

Branch p1, from main 6f9d860. No screen changed: every suite is at its baseline, and every frame of every suite, of
costtest's sequences and of the last 51,000 random key sequences is the same pixel for pixel with the new fast paths and with
everything drawn again on every key (`SIM_SLOW=1`).

## What was slow, and what it is now

Cost = this PC's instructions between taking a key and asking for the next one, plus one per pixel copied from a kept
picture (`SIM_COST=1`, `cgos/tests/costtest.py`). The simulator is not the calculator, but the ratios carry over.
Every key of every sequence, before and after: `cgos/tests/costtest_before_after.txt` (424 keys).

| key press | before | after | after/before | evaluations before -> after |
|---|---:|---:|---:|---|
| Graph tab: TOOLS (menu opens over the graph) (gt-tools 1: TOOLS) | 17.65M | 1.22M | 7% | 381 -> 0 |
| Tools: DOWN (highlight moves one row) (gt-tools 2: DOWN) | 17.66M | 0.16M | 1% | 381 -> 0 |
| Tools: DOWN (the list scrolls) (gt-tools 6: DOWN) | 17.65M | 0.35M | 2% | 381 -> 0 |
| Tools: OK on Graph Solve (submenu opens) (gt-tools 13: OK) | 17.70M | 1.26M | 7% | 381 -> 0 |
| BACK to the graph (gt-tools 20: BACK) | 14.69M | 0.14M | 1% | 381 -> 0 |
| Graph tab: SETTINGS (gt-graph-settings 1: SETTINGS) | 18.05M | 1.33M | 7% | 381 -> 0 |
| Settings: DOWN (gt-graph-settings 3: DOWN) | 18.05M | 0.20M | 1% | 381 -> 0 |
| Tools: 1 (View Window form) (gt-tools-vwin 2: 1) | 17.38M | 1.11M | 6% | 381 -> 0 |
| View Window: a digit typed in a value (gt-tools-vwin 6: 7) | 19.13M | 0.36M | 2% | 381 -> 0 |
| Tools: 3 (Trace starts) (gt-trace 2: 3) | 14.91M | 0.49M | 3% | 382 -> 1 |
| Trace: RIGHT (pointer moves) (gt-trace 3: RIGHT) | 14.94M | 0.52M | 3% | 382 -> 1 |
| Trace: LEFT (gt-trace 6: LEFT) | 14.94M | 0.52M | 3% | 382 -> 1 |
| Graph Solve: 1 Root (pick-a-graph screen) (gt-gsolve 3: 1) | 14.96M | 2.99M | 20% | 381 -> 127 |
| Root: OK (roots found) (gt-gsolve 6: OK) | 36.10M | 7.67M | 21% | 808 -> 427 |
| Root: RIGHT (next root) (gt-gsolve 7: RIGHT) | 15.02M | 0.47M | 3% | 381 -> 0 |
| Sketch Tangent: RIGHT (gt-sketch 4: RIGHT) | 15.10M | 0.61M | 4% | 384 -> 3 |
| Graph tab: RIGHT (pan 36 px, new window) (gt-pan 1: RIGHT) | 14.55M | 6.23M | 43% | 381 -> 381 |
| Tools Pan: RIGHT (arrow moves) (gt-pan 8: RIGHT) | 14.67M | 0.26M | 2% | 381 -> 0 |
| Pan: RIGHT while holding the picture (gt-pan 12: RIGHT) | 3.84M | 0.94M | 25% | 0 -> 0 |
| Zoom In: OK (new window) (gt-zoom 4: OK) | 14.04M | 5.71M | 41% | 381 -> 381 |
| first plot of the three graphs (gt-graph-first 2: OK) | 14.94M | 6.43M | 43% | 381 -> 381 |
| Function tab: TOOLS (gt-func 4: TOOLS) | 4.70M | 2.82M | 60% | 0 -> 0 |
| Function Tools: DOWN (gt-func 5: DOWN) | 4.70M | 0.16M | 3% | 0 -> 0 |
| Catalog over the Function tab: DOWN (gt-func-catalog 2: DOWN) | 4.32M | 0.88M | 20% | 0 -> 0 |
| Table tab: DOWN (cell moves) (gt-table 1: DOWN) | 1.76M | 1.51M | 86% | 12 -> 12 |
| Calculate: TOOLS (calc-menus 1: TOOLS) | 3.86M | 2.30M | 60% | 0 -> 0 |
| Calculate Tools: DOWN (calc-menus 2: DOWN) | 3.85M | 0.14M | 4% | 0 -> 0 |
| Calculate Settings: DOWN (calc-menus 12: DOWN) | 4.26M | 0.18M | 4% | 0 -> 0 |
| Calculate Catalog: DOWN (calc-catalog 2: DOWN) | 3.90M | 0.88M | 23% | 0 -> 0 |
| Catalog: OK (a category opens) (calc-catalog 9: OK) | 3.90M | 0.88M | 23% | 0 -> 0 |
| Variable menu: DOWN (calc-variable 2: DOWN) | 3.81M | 0.79M | 21% | 0 -> 0 |
| Calculate history: UP (calc-history 1: UP) | 1.47M | 1.47M | 100% | 0 -> 0 |
| Statistics list: UP (stat-list 1: UP) | 1.36M | 1.36M | 100% | 0 -> 0 |
| Statistics: TOOLS (stat-list 14: TOOLS) | 4.09M | 2.20M | 54% | 0 -> 0 |
| Statistics Tools: DOWN (stat-list 15: DOWN) | 4.09M | 0.14M | 3% | 0 -> 0 |
| Distribution: SETTINGS (dist 6: SETTINGS) | 4.24M | 2.35M | 55% | 0 -> 0 |
| Distribution Settings: DOWN (dist 7: DOWN) | 4.24M | 0.16M | 4% | 0 -> 0 |
| Equation: TOOLS (Formula Solver list) (equation 8: TOOLS) | 4.45M | 2.56M | 58% | 0 -> 0 |
| Formula Solver list: DOWN (equation 9: DOWN) | 4.45M | 0.18M | 4% | 0 -> 0 |
| Formula Solver form Tools: DOWN (formula-solver 5: DOWN) | 3.71M | 0.09M | 2% | 0 -> 0 |
| Free Body Tools: DOWN (free-body 4: DOWN) | 3.81M | 0.14M | 4% | 0 -> 0 |
| Matrix dimensions form: DOWN (matrix 4: DOWN) | 4.14M | 0.80M | 19% | 0 -> 0 |
| Matrix form: a digit typed (matrix 8: 3) | 5.10M | 0.27M | 5% | 0 -> 0 |
| Recursion Tools: DOWN (recur 5: DOWN) | 4.24M | 0.07M | 2% | 0 -> 0 |
| HOME: RIGHT (next icon) (home 1: RIGHT) | 2.77M | 0.30M | 11% | 0 -> 0 |
| HOME: DOWN (the page scrolls) (home 8: DOWN) | 2.77M | 2.77M | 100% | 0 -> 0 |

Whole sequences (sum of their keys):

| sequence | keys | before | after | after/before | evaluations |
|---|---:|---:|---:|---:|---|
| gt-func | 23 | 91.1M | 28.1M | 31% | 0 -> 0 |
| gt-func-catalog | 12 | 48.0M | 16.6M | 35% | 0 -> 0 |
| gt-viewwindow | 26 | 161.9M | 48.9M | 30% | 381 -> 381 |
| gt-graph-first | 2 | 19.6M | 9.4M | 48% | 381 -> 381 |
| gt-tools | 20 | 350.3M | 7.1M | 2% | 7620 -> 0 |
| gt-tools-zoom | 19 | 332.8M | 9.2M | 3% | 7239 -> 0 |
| gt-tools-vwin | 10 | 176.6M | 14.4M | 8% | 3823 -> 394 |
| gt-graph-settings | 13 | 230.2M | 6.3M | 3% | 4953 -> 0 |
| gt-trace | 11 | 166.6M | 6.1M | 4% | 4201 -> 10 |
| gt-gsolve | 17 | 322.5M | 41.5M | 13% | 7991 -> 2276 |
| gt-sketch | 8 | 125.5M | 6.1M | 5% | 3063 -> 15 |
| gt-pan | 16 | 210.1M | 43.5M | 21% | 4953 -> 2286 |
| gt-zoom | 11 | 211.3M | 36.4M | 17% | 5328 -> 2280 |
| gt-table | 18 | 43.4M | 24.4M | 56% | 216 -> 180 |
| stat-list | 31 | 86.0M | 31.4M | 37% | 0 -> 0 |
| dist | 16 | 38.2M | 22.0M | 58% | 0 -> 0 |
| equation | 21 | 71.1M | 22.8M | 32% | 0 -> 0 |
| formula-solver | 8 | 20.7M | 8.3M | 40% | 0 -> 0 |
| free-body | 8 | 23.3M | 7.1M | 31% | 0 -> 0 |
| calc-history | 14 | 20.6M | 20.6M | 100% | 0 -> 0 |
| calc-menus | 23 | 73.9M | 21.7M | 29% | 0 -> 0 |
| calc-catalog | 19 | 71.7M | 18.9M | 26% | 0 -> 0 |
| calc-variable | 9 | 32.0M | 12.6M | 39% | 0 -> 0 |
| matrix | 22 | 93.2M | 28.7M | 31% | 1 -> 1 |
| recur | 13 | 42.9M | 13.8M | 32% | 0 -> 0 |
| numineq | 7 | 11.3M | 11.3M | 100% | 0 -> 0 |
| home | 19 | 54.7M | 18.1M | 33% | 0 -> 0 |
| system | 8 | 11.3M | 11.3M | 100% | 0 -> 0 |

Target check: a highlight move in a list popup is 0.14-0.16M: under 1% of what it cost over a graph, 3-4% of the
3.9-4.7M it cost over a plain screen (the list scrolling by a row: 0.35M, 7%). No menu key, Trace step, Graph Solve
step or Sketch step plots a graph that is on the screen (evaluations 0, or the 1-3 the readout needs).

## Causes found, and the fix for each

1. **The key wait itself (calculator only; not a drawing cost).** `lib/keys.c` `key_wait_release()` stops until no key
   is down, then 30 ms more. Every popup calls it before it draws and again before it returns. So a menu did not
   appear, and a choice was not acted on, until the finger was off the key: 0.1-0.2 s per menu whatever the drawing
   costs. A key pressed before the last one was let go (TOOLS then quickly 2) was lost. Fix: `cgos/src/keywait.c`
   (os.h turns key_wait / key_wait_timeout / key_wait_release into its versions, calculator build only): "release" only
   notes that the held key must not count again; the next key_wait drops that key's auto-repeat and takes the next
   fresh press. Nothing waits. `cgos/tests/keytest.sh` runs it against lib/keys.c on a made-up keyboard: with lib's
   own wait, TOOLS at 0 ms (held 500 ms) then "2" at 200 ms gives "released at 630 ms" and the 2 lost; now the 2 is
   taken at 202 ms, a held arrow still repeats, key_wait_timeout still times out.
   **NOT TESTED ON THE CALCULATOR** (I may not touch it). If keys double or misbehave there: `#define OS_KEYS_WAIT 1`
   in os.h brings the old waiting back; nothing else depends on it.
2. **(a) the screen behind redrawn on every key.** `popup_list` (nearly every menu: Tools, Settings, Format, forms)
   called behind() + dim + the whole panel + all rows per key; over the graph that is a full plot (381 evaluations)
   per highlight move. Fix, in the shared place (popup.c `draw_rows`): the screen behind is drawn once when the popup
   opens; a move draws the two rows that changed (a white band, then the row) and the dotted line of the row above
   each; a scroll draws the five rows and the scroll bar. No buffer is used: the panel is white inside.
   The other popups draw the screen behind once too (`popup_under`): popup_input, popup_value, popup_ask, Catalog,
   Variable (`popup_keep_under`), Statistics' own menus and questions, Distribution's small popups, Calculate's
   questions, Recursion's Store, Graph&Table's Out of Drawing Range, the Matrix/Vector forms and their value box.
3. **The graph plotted again whenever anything was drawn over it.** Opening a menu, each Trace step, each Graph Solve
   step, each Sketch pointer move, closing a menu: a full plot each. Fix (gt_graph.c): the graph's picture (frame,
   grid, axes, numbers, curves) is kept in ONE malloc'd buffer the size of the screen while the Graph tab is open,
   with a 32-bit number made from everything it was drawn from (window, settings, every formula's text and style,
   the letters' values, shading). draw_graph copies it back while that number is the same, then draws what moves on
   top: the picked graphs' highlight, guide lines, sketches, kept points, tab bar, pointer, readouts. The variables a
   plot leaves behind (x at the last column) are put back too, so a typed "7x" in Trace reads what it read before.
   Not kept: the table's points and Modify (new on every key). malloc fails: it plots as before.
4. **The evaluator's name lookup.** `ext_find` (eval.c) compared every registered name (strncmp) at every character
   and priority level of every evaluation: 45% of a plot. Fix: a 32-byte map of the bytes that start a name; most
   characters are turned away at once. A plot of the three test graphs: 14.9M -> 6.4M. This speeds every evaluation
   in the OS (tables, Calculate, solvers), not only graphs. A curve's formula is also turned to text once per curve,
   not once per point.
5. **(c) the popup panel unpacked a pixel at a time** from 2-bit data, with a bounds check per pixel (2-3M per popup:
   more than the screen behind it). Fix: `PANEL_WHITE4` (os.h), one line in each of the eight unpack loops: a byte
   of four white pixels is stored at once. Opening a popup over a plain screen: 3.9-4.7M -> 2.3-2.9M; Catalog and
   Variable moves 3.8-4.3M -> 0.8-0.9M.
6. **HOME** drew all twelve icons per move. Now two cells while the page does not scroll (2.77M -> 0.30M).
7. **Pan** (holding the picture) copied the picture a pixel at a time through a bounds check: now a row at a time
   (3.84M -> 0.94M).
8. Checked and not a cause: (b) images are unpacked once at start (packed_assets.c `assets_unpack`), not per redraw;
   (d) no key pushes more than one frame (costtest prints "N frames" if one does: none); (e) the Catalog's list is
   rebuilt per key but that is small beside the drawing (its move is now 0.88M, nearly all panel and rows).
   The main screens (Calculate history, Statistics list, tables, Equation, Distribution, System): a key costs one
   plain redraw, 1.3-1.8M here, over half of it the two full-screen fills and the two bar images that gint does with
   fast fills on the calculator. Nothing is plotted or measured twice there. Left as they are.

Also fixed on the way (found by the random-key check under the address sanitizer): Sketch > Text used an expression
after freeing it when an arrow key came after a fraction (gt_sketch.c `text_tool`: the cursor was not put back on
the cleared line). It crashed the simulator; on the calculator it would have been a freeze or worse.

## Memory

- Graph tab: one buffer of 396 x 224 x 2 = 177,408 bytes from malloc, from the first plot until the tab or the app is
  left (`gt_graph_keep(false)` frees it). If malloc gives NULL every key plots as before.
- Popups: none (rows are cleared with white, the panel covers the rest).
- Unchanged: Tools > Pan already took its own picture (about 150 KB) while the picture is held; with the kept graph
  that is about 330 KB at that moment. If that is too much on the calculator, Pan's malloc fails safely (it then
  plots on every move, as it did before it had a picture).

## CGOS.g3a

864,448 bytes before (main 6f9d860, built here) -> 868,212 after (+3,764). Build output has no " error".

## Tests

- cgos/tests/run.sh: ALL AT BASELINE (simtest 265, disttest 547, gttest2 539, eqtest 239, stattest 486, evaltest 20067,
  calctest 1707, fndisttest 1815, vartest 89, catalogtest 655, settingstest 293, mattest 3366, fntest 1852,
  stattest2 85, numineqtest 191, recurtest 2650). baseline.txt untouched.
- tooltest 149 of 149, formtest 167 of 167 and 237 of 237, fbtest 130 of 130, ineqtest 24, trigtest 40, simulttest 12,
  odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8: all as before.
- New: costtest.py (424 keys, baseline in costtest_baseline.txt; fails on a key 15% slower), costtest.py --check
  (452 frames the same), costtest.py --fuzz (random keys in 18 starting screens, fast against full redraw: about
  90,000 sequences run over this work; the 51,000 since the last fix show no difference, 7,200 of them in Full
  Screen and 8,600 on an address+undefined sanitizer build, clean), slowcheck.sh (all 5,701 frames of the screen suites the same both ways), keytest.sh.
  How to run them: cgos/tests/README.md, "Speed (P1)".
- The fuzz earned its keep. It found four places where skipping a redraw changed something, all fixed: the SHIFT/ALPHA
  mark in the status bar behind an input box; a fraction typed in an input box running over the panel's edge; the
  value of x a plot leaves behind (above); a menu whose title is drawn by its row hook
  ("... > Pre-set Windows > Square": `popup_art_whole`).

## Still slow, and why

- **A new window is a new plot**: arrow-key pan (6.2M), Zoom In/Out (5.7M), a changed View Window value, Zoom Auto
  (18M: it samples 1,518 points to find the range). That is 40% of before, all from the evaluator fix. Shifting the
  picture and plotting only the new strip was not done: the curves are sampled every third column from the window's
  edge and rounded to rows, so a shifted picture is not guaranteed to be the picture a fresh plot gives (y=x sits
  exactly between rows), and the rule here is that no pixel changes. The next real gain is in the evaluator: it
  parses the formula's text again for every point (about 13,000 instructions a point); compiling a formula once
  per plot would make plots several times faster, but that is a change to eval.c's core, not a redraw fix.
- **Graph Solve's search** (Root: 7.6M, Intersection: 12.5M, once per OK) is evaluation, not drawing. Picking the
  graph (UP/DOWN in "Select graph") redraws the one highlighted curve: 1.3-3.3M.
- **Opening a popup over a plain screen** is still one redraw of that screen plus the panel (2.3-2.9M, was 3.9-4.7M).
- **SHIFT or ALPHA inside an input box** redraws the screen behind (its status bar shows the mark).
- **Not converted** (rare, each still redraws the screen behind per key): Statistics' and Distribution's
  "List[1~26]" box, Statistics' Histogram Setting form, Distribution's description panel.
- The frame push (dupdate) is once per key everywhere and was not touched; if it is slow on the calculator it is now
  the floor under every key.

## Ten key sequences to time on the real calculator

Graph&Table with y1 = x²-2x-3, y2 = sin(x), y3 = 2x+1, Graph tab (NEXTTAB, OK on Draw). Cost before -> after here.
1. TOOLS, then hold DOWN to the bottom of the list and UP again. (17.7M a row -> 0.14-0.35M.) Before, each row was a full plot.
2. TOOLS, 2 (Graph Solve), BACK, BACK. (17.7M each -> 1.4M, 1.4M, 0.14M.)
3. TOOLS, 3 (Trace), hold RIGHT for 20 steps, UP, DOWN. (14.9M a step -> 0.5M.)
4. TOOLS, 2, 1 (Root), OK, RIGHT, LEFT. (OK: 36M -> 7.6M; RIGHT/LEFT: 15M -> 0.5M.)
5. SETTINGS on the Graph tab, DOWN ten times, BACK. (18M a row -> 0.15-0.36M.)
6. TOOLS, 1 (View Window), DOWN, DOWN, OK, AC, 7, EXE. (each digit 19M -> 0.36M.)
7. TOOLS then 2 pressed quickly, before TOOLS is let go: Graph Solve must open (before: the 2 was lost). And hold OK
   on a menu row for a second: it must act once only. This is the test of keywait.c.
8. Calculate: CATALOG, DOWN six times, OK, DOWN six times, BACK, BACK. (3.9M a row -> 0.9M.)
9. Statistics with a dozen values: TOOLS, DOWN four times, OK, DOWN, BACK, BACK; SETTINGS, DOWN six times. (4.1M -> 0.15M a row.)
10. HOME: RIGHT three times, DOWN twice (2.8M -> 0.3M); then on the graph RIGHT five times (pan: 14.6M -> 6.2M each,
    expected to be the slowest thing left).

## What is left

- Time the ten sequences on the calculator, sequence 7 first. If any key acts twice, set OS_KEYS_WAIT 1 and tell me
  which key.
- Plots themselves (pan, zoom): compile a formula once per plot instead of parsing it per point.
- The three unconverted boxes above.
- lib/keys.c is shared with the other add-ins and was not changed; they still wait for the finger.

## Files

- cgos/src: popup.c (rows-only list, popup_under, popup_keep_under, popup_art_whole, PANEL_WHITE4 uses), os.h,
  cost.h (new), keywait.c (new), gt_graph.c (kept picture, highlight as an overlay, Pan rows, formula text once per
  curve), gt_func.c, gt.h, gt_sketch.c (crash), eval.c (ext_find), home.c, catalog.c, varmenu.c, stat.c, dist.c,
  calc.c, recur.c, matrix_ui.c, math2d.c and osfont.c (counters only).
- cgos/sim: sim.c (SIM_COST, SIM_SLOW, SIM_HASHLOG, SIM_APP=home, a real drect), build.sh (home.c in, -DSIM_COST_ON).
- cgos/tests: costtest.py, costtest_baseline.txt, costtest_before_after.txt, slowcheck.sh, keytest.sh, README.md.
