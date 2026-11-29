# S2: Statistics tests and intervals

Branch `s2`. Nothing pushed. No USB or calculator touched. The calculator build succeeds but has **not been run on a calculator**.

## Read first: the shared emulator is now a US unit
At the start, `emu.sh` ignored every key (even a real mouse click in its page). I reloaded it with the steps in
`~/dev/cg100/brief-scrape2.md` (`open_embed.js`, then `trpage.js click 17 289`), holding the shared lock.
**It did not keep its state: it came back as US (was UK), with empty lists.** HOME order changed too: Statistics is
now key **3** (was 4). `emu.sh` says never to change Country, so I left it. Other helpers should look at HOME
before pressing an app number. Setting it back to UK is your call.
All my captures come from this US unit. Every older UK Statistics test frame still passes against the new code.
The emulator's lists now hold my sample data (one accidental `AC` + OK cleared my own lists once; I retyped them).

## Done
- **Hypothesis tests:** 1-/2-sample Z, 1-/2-prop Z, 1-/2-sample t (pooled or not), linear regression t, chi-squared
  GOF, chi-squared two-way, 2-sample F, one-way and two-way ANOVA. `Data: List` and `Data: Variable` forms.
- **Intervals:** all six.
- **Results:** the OS's rows, its rounding (9 significant digits, 8 if negative, cut to 10 characters) and its small
  `x10` power form. Values are shared between forms as observed (`n` is also `n1`, `x` is `x1`). List runs write back.
- **Screens:** the ANOVA table; Z, t, chi-squared and F graphs; Calculate Z/T/CHI/F Value and P Value; the two-way
  ANOVA Interaction Plot; Save Result in List; Save Residuals; the OS's new popups.
- **Errors** (with `ev_reason` set): Out of Domain, Math ERROR, Not Enough Elements, Data is in use.
- **Real-OS quirk copied:** the F **graph** uses n1 and n2 as degrees of freedom (fits two real curves).
  p and the tails use n-1.
- **CG100+ extra** (only with `os_extras`): chi-squared submenu, third item "chi2 GOF: Expected Model". Uniform,
  Binomial, Poisson or Ratios; p or lambda given or estimated (df loses 1 more); open end cells; optional pooling
  to E>=5, with the pooled cells named; stock result lines plus "df=.. (.. estimated)"; contributions go to CNTRB;
  TOOLS > Show Expected & Cells gives O, E and (O-E)^2/E per cell.
  Pooling rule: join the smallest cell under 5 to its smaller neighbour, until none is left.
  An open end cell counts at its end value when p or lambda is estimated.

## Checks
| Check | Result |
|---|---|
| `tests/run.sh` (all suites) | all at baseline, before and after |
| `stattest` | 486/488 before, 486/488 after |
| `stattest2` (new, pixels against 110 real frames) | **85/110 exact** |
| `stat2math_test.py` (new, scipy + real-OS numbers) | **14123/14123** |
| ASan + UBSan, random keys over tests/intervals | 3614 runs, 0 failures (before the last Full Screen edit) |
| `CGOS.g3a` | 639,652 -> **668,628 bytes (+28,976)** |

- The 25 inexact `stattest2` screens are all **test graphs** (including menus and value read-outs over them).
  Forms, popups, results, errors and tables match. On the graphs, window, grid, labels and pointer match, but some
  curve pixels differ: up to 566 of 82,944 per screen.
- In the `savedlg` frame the text cursor's box is masked (it blinks).
- Calculate F Value: for the lower F the OS shows 0.9047598287. The exact value, which we show, is 0.9047619048.
- The manual shows its test examples only as pictures, so the "known answers" are numbers read off the real OS.
  The ANOVA, two-way and model cases are checked against scipy.
- scipy was not installed. Run the harness with a venv holding `scipy numpy` (I used a throwaway one in `/tmp`).
- `stattest2` is not in `baseline.txt` (not my file). To add it, append `stattest2 85 110`.

## NOT VERIFIED (no real screen)
- Two-way chi-squared **results and graph**: no way to enter a matrix on this branch. I ran them with a temporary
  simulator patch (reverted); the numbers match scipy. Guessed: the `Expected:Mat B` line and the Mat A-Z picker.
- Variable forms for 2-sample Z (row order taken from the manual) and the 1-sample t **test**.
- Results of the 2-prop Z **interval** (only its Out of Domain error was seen).
- One-sided (< and >) graph shading.
- Chi-squared graph windows: rule measured at df 1, 2, 6, 10 and 114 only. The F window at (7,7) and (3,20) only.
- "Data is in use" text is real, but the OS draws it over the Save dialog; ours is over the results.
- Which error appears for sigma=0, a bad C-Level or a bad p0 (we show Out of Domain). Unbalanced two-way ANOVA
  (we show Out of Domain). ANOVA save starting past list 22.
- Whether sigma and sigma1 are one value (assumed yes).
- Save Residuals (value checked against scipy, no real screen).
- All the CG100+ extra's screens (no real equivalent), and Full Screen versions of the new screens.

## Left to do
- Chi-squared two-way needs matrix **input** (c5's work). It already reads `vars_mat()` and writes the Expected matrix.
- **Input Descriptions:** TOOLS did nothing on a test form on this emulator. The old menu item still does nothing.
- View Window on test graphs, Trace on the Interaction Plot, and LinReg t > Save Function do nothing.
- The last curve pixels on the test graphs.
- **Seen, not changed** (existing `stat.c` screen): the real List Editor cuts a cell to 6 characters
  (`-0.836`); ours shows 8.

## Shared-file changes: `cgos/src/stat.c` only
No changes to `eval.c`, `CMakeLists.txt`, the sim or any image.
- Include `stattests.h`. `go_home` is now `stat_go_home` (via a `#define`). `tlevel` and `tdata_tail` are no longer static.
- Removed: the old test variables and field codes, `test_type_popup`, `interval_type_popup`, `test_run`.
- Form hooks: `form_lines`, `form_value`, `form_line`, `edit_value`, `key_form`, the Setup tab choice in
  `draw_form_at`, and its field array (16 -> 20).
- Results hooks: `O_TGRAPH`, `draw_out`, `key_out`, `out_tools`, `execute`, the Results tab choice;
  `rline_t` keeps each line's number; `calculate` calls `st_note_one`.
- `pick` has two extra panel styles (set only through `stat_pick`). "Select List No." takes a title and background.
- `digits` and the axis names are split into `digit_art` and `axis_marks` so graphs can share them.
- New block "What stattests.c uses": the `stat_*` functions declared in `stattests.h`.

**Visible changes to earlier CG100+ extras:** the Binomial Test's result tab now reads "Setup | Results" (it showed
a Graph tab with no graph). The 1-sample results with the Level lines now use the OS's rounding and power form.

## New files
`src/stattests.[ch]` (screens), `src/statdist.[ch]` (maths), `tests/stattest2.py` + `tests/stat2_frames/` (524 KB, tests
only), `tests/stat2math_test.py` + `tests/stat2harness.c`.
