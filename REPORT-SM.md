# CG100+: Statistics merged, Statistics and Equation in Full Screen (branch `stat-merge`)

Both jobs are done. Tested in the simulator only, not on the calculator.

Commits on top of `main` (`c33e04e`):

- `6e37f48` merges `stat`
- `0f8974d` adds Full Screen to Statistics and Equation

## Scores (Full Screen off)

| Test | Before | After merge | After Full Screen |
|---|---|---|---|
| `simtest.py` (Calculate) | 261/273 | 261/273 | 261/273 |
| `disttest.py` | 226/226 | 226/226 | 226/226 |
| `gttest2.py` | 223/238 (202 exact in colour) | same | same |
| `eqtest.py` | 239/239 | 239/239 | 239/239 |
| `stattest.py` | 473/488 on `stat` | 473/488 | 473/488 |

"Before" is a build of `main`, or of `stat` for `stattest.py`.

- **After the merge:** the output of all five tests is line for line the same
  as "before".
- **After Full Screen:** I replayed all 1464 simulator calls made by the tests
  on the merge commit's build and the final build. I compared the whole
  396 x 224 panel, black border included: **0 differ**.
- **The 15 Statistics misses** are the same as on `stat`: 13 regression menus
  (117 pixels each, in the dimmed tab label), 1 in `wf3` and 1 in `wf5`.
- **SH4 build:** `./build.sh cgos` succeeds from clean.

## The merge

- `stat_status` and `stat_tabs` are in `mkpacked.py`'s `NAMES`.
  `packed_assets.c` is regenerated, `CMakeLists.txt` is as on `main`, and
  `fxconv-metadata.txt` has `skip` entries for both.
- **`popup.c` scrollbar:** both branches had changed it. Their two formulas
  give the same pixels, so there is one now, with both notes.
- `run_framed()` is gone. Equation and Statistics (app 3) run normally.

## Full Screen layout

**Both apps:** highlight bars, chevrons, pencils, scrollbars, Execute and
Continue follow the right edge. Tab bars and the value or typing line follow
the bottom. Scrollbar tracks run to the bottom. Popups stay centred. Form and
result rows stay where they were, because there is no room for another one.

**Choices to check on the calculator:**

- **List Editor:** the four columns are 3 px wider each and the four rows 2 px
  taller each.
- **Coefficient editor:** the cells keep their size. The two gaps between the
  three columns grow by 6 px each.
- **Statistics graphs:** same scale, centred sideways. The x axis keeps its
  height above the **bottom** edge, as in Distribution (Graph&Table keeps the
  centre instead). The extra height appears at the top.
  - Curves, gridlines, axes and the extra gridline positions reach all of the
    larger plot. The OS's 3 px side margins are kept.
  - The box plot's box and the bar chart's baseline move down 8 px with that
    mapping.
- **Pie chart:** it follows the right edge and is centred vertically. The legend
  stays at the top left.
- **x-axis numbers:** one that would be cut at the right edge is moved in whole.
  I did not see a screen that needs this.
- **Equation's Unknowns/Degree screen:** `Current Number :` and its number stay
  in their text columns. I treated them as left-hand text. If they should hang
  on the right, it is a 12 px move.

## Shared code

- **`os_strip_rows()`** (new, in `popup.c`) draws one bar from a stack of tab
  bars. `os_strip()` now uses it.
- **Bug fixed, already on `main`:** with Full Screen on, the text typed into
  `popup_input()` and `popup_value()` dialogs was 6 x 4 px out of place. With
  Full Screen on, I compared the 737 Calculate, Distribution and Graph&Table
  calls with `main`. 14 differ, all inside the typed-text line (rows 120-145).

## Full Screen checks

- **By eye:** I looked at 396 x 224 contact sheets: all 16 sheets of test
  screens, 12 graphs in off/on pairs, and 22 extra scripted screens. I found no
  clipping, stretching or stripes. The 16 sheets hold the 188 screens that
  differ most from one another, out of 646 distinct ones. I did not view the
  rest.
- **Edges, by script,** on all 727 test screens (488 Statistics, 239
  Equation): 0 failures.
  - The status bar is an exact copy of the normal one, extended to the right.
  - The bottom 11 rows of the tab bar match on both sides of the gap, and
    every column in the gap passes the repeated-column check (every other
    column on dimmed screens, because of the checkerboard).
  - No black column is left at the left or right of the content.
- **AddressSanitizer and UBSan:** 1454 Statistics and Equation runs, Full
  Screen on and off, 0 failures.

**Not looked at in Full Screen:** the Solver's non-converged screen with
Continue, a complex result split over two lines, Statistics graphs after
Zoom, and the Shift/Alpha status icons.

## Where things are (`~/.cache/tmp/smsim/`)

- `build.sh CGOS_SRC TAG` builds a private simulator with copies of the tests
  in `TAG/t/`. `SIM_FULL=1` turns Full Screen on; `SIM_PANEL=1` writes the
  whole panel. I did not edit the shared `sim.c`, build scripts or tests.
- `runtests.sh TAG simtest disttest gttest2 eqtest stattest`
- `panelcmp.py` (full-panel comparison), `fsrender.py`, `extra.py`,
  `edgecheck.py`, `asanrun.py`, `fsother.py`
- Contact sheets: `fs/stat-1..8.png`, `fs/equation-1..8.png`,
  `fs/extra-1..6.png`. Off/on graph pairs: `g1.png` to `g3.png`.

## Left to do

- Try both apps on the calculator, with Full Screen on and off.
- Nothing is pushed, and `main` is not changed. `main` had no new commits when
  I finished.
