# REPORT v101sheet: the Spreadsheet app (1.0.1)

Branch `v101sheet` (worktree ~/dev/cg100-addins-v101sheet), from main 1de8755c, with main (59862cb3, v101merge) merged in before the final runs, as the inbox asked.

HOME's Spreadsheet (badge B, FRAC) opened the "Not built yet" page. It is now CG100+'s own app, matched to OS 02.20 screen for screen. What is not built yet is listed under "Not built yet" below and is in ~/dev/cg100/brief-v101sheet2.md ("v101sheet2 high" is the first line of chain-queue.txt).

## What was built

| Item | What changed | How it was checked |
|---|---|---|
| The grid | New `cgos/src/sheet.c`. It draws 4 columns x 5 rows of the 26 x 999 sheet: the file name in the top left cell ("SHEE"), column letters, row numbers, the cells in the small maths font, the 3 px cursor frame and the edit box. The status bar and tabs are cut from the OS (`assets/sheet_status.png`, `sheet_tabs.png`). | v101sheettest: the scrape's 159 Spreadsheet frames are all at 0 px. |
| Cell entry | Constants are worked out on entry and only the value is kept. A constant typed with the fraction template shows 1⌟3 in the edit box; one typed with ÷ shows 0.3333333333 (measured). A formula (=...) is kept and recalculated. Text starts with a quote and is drawn left-aligned after a bar, with the OS's proportional letter spacing. A formula error shows its popup over the line (no cursor, the cell not yet changed), then the cell shows ERROR. A constant's error goes back to the line. | Emulator frames c0-c3, d0-d3, i0-i3, q0-q2, r0-r1, u0, v0-v2 (cgemu, OS 02.20). |
| References and functions | New `cgos/src/sheet_calc.c`, the engine. Cells are kept in a sorted, sparse array. References (A1, $A$1, A1:B3) are rewritten for the evaluator. CellSum, CellProd, CellMean, CellMedian, CellMin, CellMax and CellIf are registered with ev_register. Recalculation follows dependencies; a cell that uses itself gives Circular ERROR. An empty cell counts as 0; text used in a formula is a Syntax ERROR. | 21 sums in v101sheettest (`v101sheet_sums.json`), read from the simulator's new "CELL A1 text" log lines. |
| Selection | SHIFT 0 starts a range. Its first cell gets a black-white-black double frame and every other cell its own 3 px frame. LEFT from column A takes the row, UP from row 1 the column, both take the sheet; their header cells are framed too, and the top left cell stays white (measured). | Emulator frames h0-h2, j0-j3. |
| TOOLS | Fill and Sequence (forms with a Cell Range / 1st Cell dialog; the OS's results), Copy & Paste and Cut & Paste (the source keeps a double frame; the status bar says "[OK]: Paste"), Edit > Cell / Jump / Sort Ascending / Sort Descending, Delete > All / Row / Column, Insert > Row / Column (references move with the cells), Clear, CSV > Load / Save As (csvio.c), Recalculate. BACK in a submenu goes back to Tools on its item (measured). | Emulator frames l0-l1, m0-m1, o0-o1, s0-s1, t0-t3, w0-w2, the scrape's TOOLS frames, and sums (fill, sequence, copy, $ reference, insert, delete, sort, delete all). |
| Settings, Variable, Catalog | The shared Settings (Auto Recalculation, Edit Box Shows, Cursor Moves), VARIABLE menu and the Catalog's Spreadsheet list. | The scrape's survey and survey2 frames. |
| Setup tab | The Select Type popup (Statistics' left-titled list, with its check column) over the Setup bar and its chevron. | Emulator frames n0, q2. |
| Edit box in CG100+'s own mode | The edit box drew a formula's references in lower case (=a1×2), because CG100+ draws letters small by default. References are now drawn as capitals, as they are typed. | docs/shots/v101sheet/6-fill-done.png |
| Saving | The cells are saved in CG100P.VAR as app record 14 (`VA_APP_SHEET`). Each cell is stored with its kind, value, exact p/q and its formula or text bytes. Opening the app from HOME puts the cursor back on A1, as the OS does. | Sum "saved": the simulator is turned off with SIM_STORE and restarted; A1 = 42 and its formula cell are back. Sum "kept across HOME". |

Other changes outside the new files:
- `apps.c`: the sheet_run stub is gone.
- `vars.h`: VA_APP_SHEET = 14.
- `math2d.c/.h`: m2_small_ink(), the columns a small-font glyph inks, for the proportional text.
- `popup.c`, `os.h`: popup_input_right. It right-aligns the value over a short underline (312 - 30 per character to 326, measured).
- `sim.c`: sim_cell_log(), the "CELL A1 text" lines under SIM_TEXTLOG.
- `v101apptest.py`: the Spreadsheet is no longer checked as a stub. Its page checks now look for the app itself, and BACK stays on the grid (measured on the OS). This takes the suite from 86 to 87 checks.

## Tests

- New suite **v101sheettest**, added to baseline.txt: 244 of 247. It covers 159 scrape frames, 66 emulator frames (`cgos/tests/v101sheet_ref/`, keys in keys.json), 21 sums and the saving check.
- The 3 not at 0 px:
  - os/n1 and os/n2: the statistics form, which is not built yet.
  - os/u0: 19 px. The OS draws a text cell's bar wider behind a formula's Syntax ERROR popup.
- Every suite in `tests/run.sh` is ALL AT BASELINE on the merged branch. The first full run left seven suites below baseline only because CGOS-giac.g3a was missing. After `tools/build-giac.sh` they were run again and all reached baseline: v1giactest 52/52, v1hwtest 69/69, onbtest 154/154, v101boottest 14/14, v101settest 96/96, v101darktest 18/18, v101tlbtest 42/42.
- Calculator builds: `./build.sh cgos` and `tools/build-giac.sh` both finish with 0 errors. CGOS.g3a is 1,974,524 B (main's was 1,947,196 B).

## Not built yet (v101sheet2)

These show "Not built yet.":
- Setup's Calculate Statistics and Draw Statistics Graph.
- TOOLS > File (New, Open, Save As, Delete).
- View Window, Color.
- Memory > Store / Recall.

The brief for them is ~/dev/cg100/brief-v101sheet2.md.

## Shots (docs/shots/v101sheet/)

1-grid.png, 2-formula-typing.png, 3-range.png, 4-tools.png, 5-fill.png, 6-fill-done.png, 7-sequence.png, 8-sequence-done.png, 9-error.png, 10-text-and-numbers.png, 11-select-type.png, 12-settings.png (CG100+'s default mode, not vanilla).

## Inbox notes acted on

- 19 Dec 02:05, merge main: done. baseline.txt kept every line. The giac build, the codemap test build and hwbig were built, and the suites were run on the merged result.

## Real calculator checks

There are four lines in ~/dev/cg100/DEVICE-TODO.md:
- saving across an off;
- the small-font cells in Full Screen;
- recalculation speed with about 200 formulas;
- a CSV round trip.

## Other repos

None. No other repository was changed.
