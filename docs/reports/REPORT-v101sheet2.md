# REPORT v101sheet2: the Spreadsheet app, finished (1.0.1)

Branch `v101sheet2` (worktree ~/dev/cg100-addins-v101sheet2), from main 606a520e (v101sheet merged). No other repo was touched, so there are no other v101sheet2 branches. Nothing was flashed, copied to a calculator, pushed or published.

The Spreadsheet's Setup tab, TOOLS > File, View Window, Color and Memory showed "Not built yet." They are now built and matched to OS 02.20 in cgemu (`cgemu --os`, 19 Dec 2026), frame by frame. The leftovers from v101sheet (os/u0, the Sequence exponent) are fixed.

## What was built

| Item | What was wrong | What changed | How it was checked |
|---|---|---|---|
| Setup > Calculate Statistics | "Not built yet." (os/n1, os/n2 differed) | Statistics' own form, calculations and Results tab run on cell ranges, with nothing copied. In `stat.c`, a "list" id of 100 or more is a cell range (`SR_BASE`). `gather()` reads the cells: an empty cell is No Data, text is a Syntax ERROR, ranges of unequal length are a Dimension ERROR, a negative frequency is a Math ERROR, and a 2-D range is a Range ERROR. In sheet mode the form shows the OS's labels (1VarXCell, 1VarFreq, 2VarXCell, 2VarYCell, 2VarFreq, colon at x 180). XCell/YCell open the "Cell Range:" dialog, and Freq offers 1 or Cell Range. Select Type opens until a type has been chosen (measured). The Spreadsheet keeps its own form state, saved with the sheet and swapped with Statistics' state on entry and exit. | Emulator frames os/s2-n*, x*, y*, z*, r*: 0 px. A sum: A1:A5 = 2 4 4 5 7 gives x̄ 4.4, Σx 22, Σx² 110, σx 1.62480768, sx 1.81659021 (also worked by hand). |
| Setup > Draw Statistics Graph | Not built | Statistics' graphs from cell ranges, through the same `plot_graph`. Sheet-mode differences, all measured: XCellRange/YCellRange labels, a pie's Data and Category from cells (slice names from the Category cells), percentages right-aligned, "Outl Color", "Box Inside" with a half-tone swatch, the box plot's window and the histogram's grid and labels. EXE or NEXTTAB on a box plot, histogram or broken line shows its 1-Variable results on a new "Graph \| Results" tab (row 9 of `stat_tabs.png`, cut from the OS). | Emulator frames g0-ga, h0-h5, w0x-w5x: 0 px except g8 and h0 (see Known differences). |
| TOOLS > File | Not built | New, Open, Save As and Delete, with up to 16 sheet files. Each is a blob of cells and formats inside the sheet's record (VA_APP_SHEET, now version 2; version 1 is still read). The name shows in the top-left cell (letters at ink + 2, digits in 12 px cells, cut at x 45) and in the status bar (the OS's own status-bar glyphs, `sheet_sfont.h`). Measured behaviours: New with an existing name opens that sheet; Save As over an existing name asks "Already Exists / Overwrite OK?" over the dimmed dialog; Open lists the files sorted, with the file icon; deleting the open sheet opens the next one, or a new empty SHEET. | Emulator frames f0-fm: 0 px except fl. A new check in v101sheettest, "sum/files saved": B (5) and D (7) are saved, the simulator is turned off (SIM_STORE), and D opens with 7; Open gives B 5, D 7 and SHEET 5. |
| TOOLS > View Window | Not built | Graph&Table's View Window popup (`gt_view_window`) over the grid, with the OS's whole-frame dim. | Frames v0, v1: 0 px. |
| TOOLS > Color | Not built | Color Select with Char Color, Area Color (8 colours, White included) and Paint Style (Normal or Lighter, Lighter being the default). The swatches and Paint Style icons are measured. A choice applies at once to the selection; for whole rows, columns or the sheet it applies to the cells that hold something. Clear > Format (and Clear > All) removes the colours. Formats move with Insert and Delete, and are saved. Inside the cursor's frame the fill is inset by 2 px (measured). | Frames c0-cl: 0 px. |
| TOOLS > Memory > Store / Recall | Not built | Store copies cells to a Variable (Alpha), List, File n, Matrix or Vector. Empty and text cells become 0, as on the OS. Recall copies a List, File, Mat or Vct into the cells from 1st Cell. The OS's titles and form behaviour are used (after a dialog, the cursor moves to the next line unless that line is Execute). | Frames me0-me4, ma-mx: 0 px. Two new sums: List 1 round trip (D1 2 ... D5 7) and Mat round trip of A1:B5 into D1:E5. |
| os/u0 (leftover) | The text cell's bar was 19 px off behind a Syntax ERROR | The text bar is drawn 2 px narrower inside the selection (bar x+2..x+6) and full height outside it, as measured. | os/u0, mr and the new tb0-tb5 frames: 0 px. |
| Sequence exponent (leftover) | The brief said the OS draws an exponent 3 px lower. In fact the OS's Sequence lines are linear text: x² is the ² character and ^ is a caret (A^3, not a raised 3). | In the Sequence form only, x² types the ² character (0xE5C2) and ^ types a caret (`keypad_flat` in calc.c, on while the form runs). The evaluator already reads both, so A^3+1 is (A^3)+1 as on the OS. | New frames sq0-sq6: 0 px (sq0's cursor is masked). Two new sums: A^3+1 for A = 1..3 gives 2 9 28, and 2A² gives 2 8 18. The OS gave the same in cgemu (frames sq5, sq6). |
| Form scrollbar | x 381-383; the OS's is at 380-382 | Not changed. The brief says to keep the rule. | none |

Other changes:
- `popup.c`, `os.h`: `popup_input_x` (the Cell Range value at x 162), `popup_filename_title` (the taller "Spreadsheet Name:" panel) and `popup_filename_again` (the dimmed dialog behind an ask), '\x06' list labels (the file icon), a White colour row, `popup_style_icon` and `popup_ask_stretched`.
- `sheet.h`: `sheet_parse_range` is public and declares the stat_sheet_* calls.
- `assets/stat_tabs.png` gains row 9. `packed_assets.c` was regenerated (`tools/mkpacked.py`), and opt1test's record for stat_tabs (`opt1_packed.txt`) was updated to match; no other image changed.

## Tests

- **v101sheettest** went from 244 of 247 to **407 of 410**; baseline.txt is updated to 407 410. It gained 158 emulator frames (`cgos/tests/v101sheet_ref/s2-*.png`, keys in keys.json), 4 sums (`v101sheet_sums.json`) and the files-across-an-off check.
- **Known differences** (the 3 not at 0 px):
  - os/s2-g8, 563 px: the pie's slice labels sit a few pixels from the OS's. This is Statistics' own label placement, which comes before this job; the slices and percentages match.
  - os/s2-h0, 3 px: three tick pixels where a histogram bar's edge meets the x axis are blue, where the OS's are black.
  - os/s2-fl, 15 px: the corner pixels of the dimmed Save As panel behind the "Already Exists" ask are dither in the sim and black on the OS.
- Full `tests/run.sh`: ALL AT BASELINE in one run of all 121 suites (05:10, with go on PATH, after the giac, codemap-test and hwbig builds). The first full run had 8 suites below baseline. Seven only needed those builds (v1giac, v1hw, onb, v101boot, v101set, v101dark, v101tlb), as in earlier jobs. The eighth was opt1test, because stat_tabs.png changed on purpose.
- Calculator builds: `./build.sh cgos` finishes with 0 errors (CGOS.g3a is 1,989,600 B; after v101sheet it was 1,974,524 B). The only warning in the changed files is popup.c's unused `blit`, which main has too. `tools/build-giac.sh` also gives 0 errors (CGOS-giac.g3a is 5,077,504 B). Its static RAM (.bss + .data + .gint.bss) is 498,432 B, 4,352 B below the 0x7AC00 limit; the 16 sheet files and the formats added 1,664 B.

## Shots (docs/shots/v101sheet2/, CG100+'s own mode, not vanilla)

01-calc-stats-form, 02-freq-1-or-range, 03-calc-stats-results, 04-draw-graph-form, 05-scatter-from-cells, 06-box-plot-form, 07-graph-1var-results, 08-histogram, 09-histogram-setting, 10-tools-file, 11-save-as, 12-delete-sheet-ask, 13-view-window, 14-color-select, 15-char-color-list, 16-memory-store, 17-store-in-list, 18-recall-from-list, 19-sequence-linear, 20-sequence-result, 21-text-cell-bar, 22-pie (all .png).

## Inbox notes acted on

None. ~/dev/cg100/inbox-v101sheet2.md did not exist at the start, before each major step, or at the end.

## Real calculator checks

Five lines were added to ~/dev/cg100/DEVICE-TODO.md:
- sheet files saved across an off;
- colours and Lighter in Full Screen;
- a Statistics graph from cells;
- Store and Recall to List, File and Mat;
- the linear Sequence line.
