# Equation app (package E1, plus the Solver as captured)

28 November 2026, branch `eq`. Tested in the simulator and by an SH4 build. **Not run on the calculator.**

## Results

| Check | Result |
|---|---|
| `emu/eqtest.py`, all scraped Equation screens | **239 of 239 exact** (194 of 194 distinct frames), 0 differing pixels. In the typing frames the blinking cursor is masked, as in `disttest.py` |
| `emu/eqmanual.py`, screenshots from Casio's manual | 6 of 7 have 0 differing pixels (the manual's pictures are black and white, so shape only). The seventh differs only in its blue heading: it sits left of where OS 02.20 draws it, and the scrape agrees with CG100+ |
| `cgos/tests/eqroots_test.py`, against NumPy | 6036 polynomials and 3000 linear systems, 0 failures. Every case built from integer, fraction, surd or complex roots came back in exact form |
| Random keys under AddressSanitizer and UBSan | 1204 runs on the final code (and 1169 on an earlier version), no failures. 32 scripted sequences with leak checking: nothing from the new files |
| `simtest.py` / `disttest.py` / `gttest2.py` | 261/273, 226/226, 223/238: unchanged. Run on my private simulator build with copies of the scripts pointed at it |
| `./build.sh cgos` | succeeds, no warnings from the new files, `CGOS.g3a` 503,860 B |

**How `eqtest.py` replays the keys.** The scrape did not restart the app between sections, so the script assumes starting states. I worked them out from the frames:
- The `tab0` key lists leave out the OK that opens the Unknowns list.
- The `wf` run starts with Polynomial lit and 2 unknowns already chosen.
- `survey` starts with the 2-unknown fraction example entered.
- The Solver frames need x = 67.6.

The details are in the script's header.

## What works
- **Type, Unknowns (2–6) and Degree (2–6)**, including the scrolling lists.
- **Editor:** typing any expression, Syntax ERROR, cursor moves, horizontal scrolling (and vertical with 6 unknowns), Tools > Edit and Delete All. Choosing the same size again keeps the coefficients. A new size clears them.
- **Results:** exact fractions and surds, complex roots in a+bi, the discriminant for quadratics, repeated roots, "No Real Roots", and FORMAT switching between exact and decimal. Table cells are cut to 6 characters, not rounded. SETTINGS is ignored here, as on the real OS.
- **Exact answers** need rational coefficients. This includes cubic to degree-6 equations that split into rational linear and quadratic factors. Anything else is shown in decimals.
- **Settings:** Angle (shared with Calculate), Complex Mode (kept inside Equation) and √π Result work.
- **Solver:** every variable in the equation gets a value line, plus Solve for, Lower, Upper, Execute, Lft/Rgt and Continue.

**One departure from Casio:** the manual says the Solver uses Newton's method. When Newton fails, CG100+ also searches outwards for a change of sign. This finds roots such as x³−2x+2 starting from 0, where Newton loops for ever. The real calculator may show something else there. To remove it, delete the `bisect` call in `execute()` in `solver.c`.

## Not verified (no OS 02.20 capture)
- **Messages:** "No Solution", "Infinitely Many Solutions", Math ERROR when the leading coefficient is 0, "No Real Roots." above degree 2, and the Solver's "Can't Solve!", "Variable ERROR" and "Range ERROR". Their wording and layout are partly guessed.
- **Repeated-root "×3":** colour and form are from the manual's small figure; the position is approximate.
- **Type screen with Polynomial or Solver lit:** the other highlight states of the icons are made by recolouring the captured ones, and "Degree" and "Setup" on the tab bar are drawn in the OS font.
- **r∠θ mode,** including its status-bar label.
- **Layouts:** very large or small table cells (E notation), complex values too wide for one line (split over two), the result table with 6 rows (scrolls like the editor), and a negative or fraction value at the bottom of the editor.
- **Buttons and dialogs:** the lit Execute button (taken from Distribution), where Continue sits (its picture is from the manual), the "Delete All?" dialog and what Tools > Edit fills in.
- **Solver scrolling** with several variables: it matches the one manual figure; other positions are inferred.

## Missing
- **Display (Fix, Sci, Norm, Engineer), Fraction Result, ×10 Key, Show Option Numbers, FORMAT Key:** the lists appear but change nothing (package P3).
- **Variable submenus and Solver Tools > Recall** do nothing (package P2). There is no Catalog menu and no Variable Data > Equation.
- **Solver Tools** shows only the captured Recall and Delete. The manual also lists Edit and Delete All.
- **Nothing is saved** when CG100+ closes.
- **Irrational coefficients** (√2, π) give decimal answers, even where Casio might show an exact one. I have not checked what the real OS does with cubic or quartic roots that have no rational factor.
- **DEL on an editor cell** does nothing.

## Files
**New:** `cgos/src/equation.c`, `eqroots.c`, `solver.c`, `equation.h`, `eqapp.h`, five `cgos/assets/eq_*.png`, `cgos/tests/eqharness.c` and `eqroots_test.py`. The Solver is in its own `solver.c`, the file package E2 was due to own.

**Lines changed in shared files:**
- `src/main.c`: one line, adding `(app == 1) ? eq_run() :` to the dispatch.
- `src/os.h`: two added lines, a comment and `os_next_t eq_run(void);`.
- `tools/mkpacked.py`: five names added to `NAMES`.
- `src/packed_assets.c`: regenerated. After merging other branches, run `python3 cgos/tools/mkpacked.py` again; do not merge it by hand.

**Outside the worktree, new files only, not in this branch:** `~/dev/cg100/emu/eq-build.sh`, `eqtest.py` and `eqmanual.py`. The build script works on private copies of `sim.c` and `mkassets.py`, so the shared simulator is untouched. Its output goes to `~/.cache/tmp/eqsim`.

**To rerun:** `~/dev/cg100/emu/eq-build.sh && python3 ~/dev/cg100/emu/eqtest.py && python3 ~/dev/cg100/emu/eqmanual.py && python3 cgos/tests/eqroots_test.py`
