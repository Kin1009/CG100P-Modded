# REPORT-st3: Statistics graph tools that did nothing

Branch `st3`, worktree ~/dev/cg100-addins-st3. Worked alone, about 70 minutes (05:43–06:55).
Commits: 15fa875 (item 1), eadf0a3 (item 4), 6194c7e (item 2), plus this report.

## Done

**1. Trace, View Window, pan, zoom, the Zoom items and y-Cal on statistics graphs** (stat.c, block "ST3: Trace, y-Cal, pan, zoom and the View Window")
- Trace on Scatter, xyLine, the regressions and Box (the box readouts name / "=" / value as the OS). LEFT and RIGHT step; UP and DOWN go to the next graph and keep the place; BACK leaves the trace on the full-screen graph.
  - Costtest checks that a step does not plot the graph again: it copies the kept picture.
- The full-screen graph: the arrows pan 36 px, + and − zoom ×2 and ÷2 about the centre, and the Tools menu goes over it (`gt_full_peek`).
- Zoom items: In, Out, Auto, Original, Square, Round, Integer (see NOT VERIFIED).
- View Window: Graph&Table's form (`gt_view_window`). The Statistics window goes in and out through the `gt_*` globals, which are then put back.
- y-Cal: the "X:" box (`gt_ask_number`), then the X= / Y= readout on the graph. EXE asks again; BACK leaves.

**2. From a graph to its numbers** (block "ST3: from a graph to its numbers")
- Graph tab → NEXTTAB opens "Select Type of Statistics", with all 13 calculations and a check on the current one, then shows Results.
- Results → NEXTTAB opens the "Regression Graph" tab: the data graph with the regression drawn over it.
- The Regression Graph tab's Tools menu has 7 items. Draw Regression Graph lists the 11 regressions and redraws with the one picked.
- Results > Tools > Save Function, and the calculation tab's Tools item 1, show the "Save Function" menu (y1:…y20:). This writes a·x+b, a+b·x or the Med-Med line into Graph&Table's function, in GT's colour cycle.

**4. Statistics result variables in Calculate** (new fn_stat.c / fn_stat.h)
- 28 variables are set after every Statistics calculation: x̄, σx, sx, n, Σx, Σx², minX, maxX, ȳ, Σy, Σy², Σxy, σy, sy, minY, maxY, a, b, c, d, e, r, r², MSe, Q1, Med, Q3, Mod.
- `evx_stat` registers them with the evaluator as `(@S<name>())`, and the Catalog's Variable Data > Statistics items type them.
- They are kept in CG100P.VAR (record `VA_APP_STATV`), so they survive a restart.

## How to reach each thing (keys as the simulator names them; on the US emulator Statistics is badge 3)
- Lists: in the List Editor type List 1 = 1…8 and List 2 = 2 4 5 4 5 7 8 9.
- Graph: NEXTTAB (Setup "Draw Statistic Graph", Graph1 Scatter) then NEXTTAB to the Graph tab.
- Trace: on the Graph tab, TOOLS 2 (Box: TOOLS 1). Then LEFT / RIGHT / UP / DOWN, and BACK.
- Pan and zoom: after Trace's BACK, RIGHT (pan), PLUS, MINUS.
- Zoom menu: TOOLS 3 on the full-screen graph. View Window: TOOLS 4.
- y-Cal: on a LinearReg graph, TOOLS, DOWN ×5, OK (Graph Solve), OK (y-Cal), 3 EXE.
- Select Type: Graph tab NEXTTAB → popup → 2 (Linear Reg) → Results.
- Regression Graph: on Results, NEXTTAB; TOOLS 1 (Draw Regression Graph) 1; TOOLS (its Tools); PREVTAB back to Results.
- Save Function: on Results, TOOLS 2 → y1:…y20:.
- Variables: run a calculation in Statistics, then in Calculate use CATALOG > Variable Data > Statistics > x̄ (or any other) EXE.

## Tests (all from `cgos/tests/run.sh`: ALL AT BASELINE)
- stattest2: 85 of 110 → **125 of 150**.
  - 40 new `st3_*` cases, each a real-OS frame (emulator, OS 02.20) in stat2_frames/, every pixel compared in RGB565.
  - One mask: the blinking cursor in y-Cal's "X:" box.
- statvartest (new): **84 of 84**. 3 data sets × the 1-Variable, 2-Variable and LinearReg variables are read back through `sim --eval` and checked against numpy and statistics.
- stattest 486 of 488 (unchanged), recurtest 2650 of 2669 (unchanged).
- Golden suites, counts kept: tooltest 340/340, castest 3000/3000, inttest 84/84, trigtest 62/62, ineqtest 33/33, simulttest 12/12, odetest 35/35, pftest 12/12, sertest 12/12, bintest 9/9, rformtest 8/8.
  - formtest 312/486 and fbtest 31/130 are the same counts as the base commit f55c0b9.
- costtest: 0 slower. New sequences `stat-trace` (Trace steps, pan, zoom) and `stat-reggraph` (the Regression Graph tab's menus).

## CGOS.g3a
- Before (f55c0b9): **1,148,952 B**.
- After: **1,159,372 B** (+10,420). Built with `./build.sh cgos`, no " error".

## NOT VERIFIED / known differences
- Histogram: the emulator now draws a grid and labels that the S1 histogram code does (probably a Settings difference). Checked by eye only.
- View Window form: the panel's bottom-right corner differs by 132 px.
- The f2 popup differs by 6 px in the dimmed scroll bar behind it.
- Vertical pan step: 36 px is assumed (only the horizontal step was measured).
- Zoom Square, Integer and Round are guessed. Zoom Box and Zoom Factors are not done.
- The Manual View Window's default values are guessed. The real OS may share one View Window between Statistics and Graph&Table; ours is Statistics' own.
- Trace is not done on Pie, NPP, Normal distribution or Bar. Draw Function and Sketch on the Regression Graph tab do nothing.
- Save Function only builds a·x+b, a+b·x and Med-Med; the other regressions save nothing. Save Residuals and LinearReg t Test > Save Function are not done.
- A Statistics variable that was never set reads 0 (the real OS's answer is not known).
- BACK in the Select Type popup stays on the Results tab.

## Item 5 (CATALOG in Statistics): measured, then NOT committed
Measured on the real OS:
- On a List Editor cell, CATALOG opens the full Catalog (History…All) over the list, and the pick starts the entry line.
- On a list name, the pick starts a list-formula entry (needs item 3).
- On a test form's value field CATALOG does nothing, including while a value is being typed (1-Prop Z Test, p0).
- On Distribution's value fields CATALOG also does nothing; catalog.c's app filter already says so.
  So the brief's "do the same for Distribution" and "the form fields" would break Vanilla: the old behaviour of doing nothing is the right one.

I built the List Editor part: `catalog_run(&c, 3)` on a cell, in the entry line and on SUB, with the old `catalog_menu` / `arrow_list` removed. Its "pick" frame matched the real OS pixel for pixel. It was reverted because **stattest fell from 486 to 471**, for two reasons outside stat.c:
1. The survey frames `Statistics/survey/tab0/catalog/0-4` were scraped on a unit whose Catalog History had entries ("›"). The sim has an empty History ("No Data"). That needs a History file (CG100P.CAT) in the test's state.
2. catalog.c's own popup panel leaves two pixels of the tab bar, (353,196) and (354,197), showing outside its bottom-right corner over the List Editor. The real OS and stat.c's `menu()` have them black. That needs a fix in catalog.c (shared), checked against Calculate's Catalog frames.

## Lines added to files outside the package
- `cgos/src/gt_graph.c`: `void gt_full_peek(void) { full_peek_mark(); }` (exported wrapper).
- `cgos/src/catalog.c`:
  - `#include "fn_stat.h"`.
  - In `cat_token_ascii`: `if(!own) { … own = stat_token_ascii(item_label(it)); }`.
  - The insert line gained `&& !stat_token_ascii(s)`.
- `cgos/src/vars.h`: enum value `VA_APP_STATV` (before `VA_APPS`, still under 16).
- Tests:
  - `baseline.txt`: stattest2 85 110 → 125 150; new line `statvartest 84 84`.
  - `costtest.py`: 2 SEQ entries. `costtest_baseline.txt`: 26 lines appended.
  - `stattest2.py`: ST3L prefix, cases and one mask.
  - New `statvartest.py` and 40 frames.

## New functions in stat.c (for stw1)
- Item 1: `st3_reset`, `st3_view_apply`, `st3_take`, `st3_zoom_by`, `st3_zoom_item`, `st3_graph_key`, `st3_view_window`, `st3_picture` / `st3_drop_picture` / `st3_traceable`, `st3_load`, `st3_label`, `st3_xy`, `st3_point`, `st3_trace_screen`, `st3_trace`, `st3_ycal`, `st3_ycal_screen`.
- Item 2: `st3_rg_extra`, `st3_pick_calc`, `st3_reg_graph`, `st3_overlay`, `st3_draw_rgraph`, `st3_open_rgraph`, `st3_rgraph_key`, `st3_rgraph_tools`, `st3_put_number`, `st3_save_function`.
- Hooks in existing code: `frame`, `draw_graph`, `draw_out`, `graph_tools`, `key_out`, `result_tools`, `calculate` (`stat_vars_*`) and `stat_pack`.

## Left
- Item 5: the two blockers above, then the List Editor CATALOG patch (about 30 lines).
- Item 3 (List Editor):
  - batch entry and list formulas;
  - Sort/Jump dialogs;
  - 6-character cells;
  - Tools > View Window.
- Item 6:
  - Input Descriptions;
  - Condition ERROR;
  - the Pie tools.
- The rest of item 2:
  - Save Function for the other regressions;
  - Save Residuals;
  - LinearReg t Test > Save Function;
  - Draw Function and Sketch.
- Trace on Pie, NPP, Normal and Bar; Zoom Box and Zoom Factors.

The emulator was left as found: Statistics Setup "Draw Statistic Graph", Graph1 Scatter, Distribution Binomial Tail (X≤). List 1 and List 2 hold the test data above (they were empty before).
