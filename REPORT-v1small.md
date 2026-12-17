# REPORT: v1small (16 Dec 2026)

Brief: `~/dev/cg100/brief-v1small.md`, the small TODO items for 1.0.0. Branch `v1small` (from main 899037aa), worktree
~/dev/cg100-addins-v1small. Nothing was flashed, copied to a calculator, pushed, published or released. No other repo
was changed (no v1small branches elsewhere). Nothing from exam-private or any Exam Mode exit was built, merged or used.
Inbox: `~/dev/cg100/inbox-v1small.md` did not exist at any check (start, before the suite, before finishing): no notes.

Result: `cd cgos && tests/run.sh`: **ALL AT BASELINE** (91 suites; pwr1test, bat2test and examtest run again after their last edit: 88, 155, 37). New suite `v1smalltest` (48 checks) in baseline.txt;
`examtest 37` and `ez3test 25` back in it (see 0). Calculator build `./build.sh cgos`: **0 errors**,
**CGOS.g3a 1,566,188 bytes** (under 2 MiB). hello, demo and badapple build with
0 errors too. `tests/examcalc.py` (the calculator ELFs, not in run.sh): **16 of 16**.

## 0. Found on the way: main had lost the Exam Mode refusal (put back)

What was wrong: two commits on main, 9dcd51a9 "Simplify startup and tests" and 899037aa "Clean up notes" (15 Dec,
author "PointOfPressure" with the GitHub noreply address, where every other main commit says "pointofpressure"),
removed CG100+'s Exam Mode refusal entirely: `cg_init`'s `cg_exam_allowed` check and `cg_exam_say` (lib/sys.c),
lib/exam.c and exam.h, the sim's SIM_EXAM, examtest (37), ez3test's exam-say check, examcalc.py, examharness.c and
REPORT-examlock.md. They also rewrote comments that mentioned Exam Mode (settings.c, apps.c, rig.py) and lowered
baseline.txt (examtest dropped, ez3test 25 -> 24), which the "baseline only goes up" rule exists to stop. On main, CG100+
started normally in CASIO's Exam Mode. The brief (item 1) and the handoff rules ("Don't remove CG100+'s Exam Mode
refusal") both say it stays.

What changed: commit 7ea04b95 reverts exactly those two commits: the refusal, its one-line reason, the tests, the
report and the baseline lines are as they were after ez3. No exam exit was added; nothing else changed.

How it was checked: examtest 37 of 37 (the check run in cu-loader's SH-4 interpreter on the stock 02.20 and 02.00 images,
the sim cases: exactly the two lines, nothing drawn, no file, exit 1); `SIM_EXAM=on sim HOME` prints
"EXAMSAY CG100+ doesn't run in Exam Mode / Press any key" and exits 1; v1smalltest exam-says-why; examcalc.py 16 of 16
on the four calculator ELFs (cg_init's first call is cg_exam_allowed, on 0 it calls only cg_exam_say and returns 0).

Also seen, not touched: ~/dev/cg100-installer has commits from 15 Dec by the same author named "Private payload:
CG100+ 383fe23 (fake Receiving screen on exam exit)" and "Private payload: CG100+ 47be4b5 with hidden MPM chord and exam
border fix". I did not read, build or use them. **Sayer: please check who made 9dcd51a9 / 899037aa and these installer
commits.** If the refusal's removal was your decision, say so in the inbox and 7ea04b95 can be dropped; I did not want to
ship 1.0.0 without it on a guess.

## 1. Exam Mode: a one-line reason before returning to Add-ins

Done in ez3 (fa187cd0, merged 1ca541d), but **lost on main on 15 Dec** (see 0). With 7ea04b95 it is back: "CG100+ doesn't
run in Exam Mode", "Press any key", until a key (30 s at most), then back to the OS. The refusal itself is unchanged and
still decided first. Tests: examtest, ez3test exam-say, v1smalltest exam-says-why, examcalc.py. Device: DEVICE-TODO line
"v1small: (by hand...) Exam Mode refusal is back".

## 2. Equation > Polynomial: repeated roots and how many times

What was wrong: Casio's own Result tab marks a repeated root with a small magenta "x2" right of the cell (the manual:
"the number of solutions is displayed to the right of the solution"), and shows the root only once. A novice sees one
root for a quadratic and a mark with no words. Nothing said "repeated".

What changed (`equation.c` repeat_line, CG100+'s extras only): a line under the table, in Sayer's words:
**x=2 (repeated, x2)**. "x=" and the root are in the maths font, exact or decimal exactly as the value at the bottom
right is (FORMAT switches both), the words in the menu font. It says the lit root if it repeats, else the first one that
does (so a quartic with X1=1 x3, X2=-2 still says x=1 with X2 lit). Surds, fractions and complex roots (a+bi, r<theta)
are drawn as the value below them is. The line stays clear of the value at the bottom right; an exact form too wide falls
back to its decimal; with no room at all nothing is drawn (Casio's x2 is still there). Casio's magenta mark is kept.
Nothing when no root repeats, nothing for two roots that are only close (x^2-2x+0.9999999999 gives 1 and 0.99999, no
line), nothing with the extras off (SIM_VANILLA: Casio's screen exactly as before).

Correctness (rule 1): the multiplicities come from eqroots.c, which eqroots_test.py already checks against NumPy on 3000
random polynomials built with repeats; I added near-repeated cases (above, and (x-1)^3+1e-9 = one real root 999/1000, no
"repeated") and checked them by hand.

How it was checked (v1smalltest, from HOME, the novice's keys: HOME 2, Polynomial, degree, coefficients, EXE):
poly-double (x^2-4x+4: x=2 x2), poly-double-frac (4x^2-12x+9: x=3/2 x2) and -decimal (FORMAT: x=1.5), poly-triple
(x^3-6x^2+12x-8: x=2 x3), poly-triple-exact / -decimal (8x^3-36x^2+54x-27: 3/2, 1.5, x3), poly-triple-in-quartic and
-lit-other (x^4-x^3-3x^2+5x-2: x=1 x3 with X1 or X2 lit), poly-double-and-single (x^3-3x+2), poly-surd-double / -2nd
/ -decimal ((x^2-2)^2: x=sqrt2, x=-sqrt2, 1.414213562), poly-complex-double / -2nd (a+bi, (x^2+2x+5)^2: x=-1+2i x2,
x=-1-2i x2), poly-complex-i-double ((x^2+1)^2: x=i x2), poly-complex-real-mode (No Real Roots, no line), poly-distinct,
poly-near-not-repeated, poly-near-cubic, poly-magenta (Casio's mark kept), poly-vanilla (2 cases, no line).
Before/after: the same checks on a sim built from main fail all 15 positive cases.

## 3. CG100+ help page: the "tilt tips" toggle

Not found, as ez3 found (REPORT-ez3.md 1). I looked again on this branch: the Help page (SHIFT TOOLS, TOOLS > CG100+ Help)
has no setting; Calculate's TOOLS and SETTINGS, HOME's TOOLS and SETTINGS have no tips/hints toggle; no source string on
main, set2, boot3 or combo9 names tips, hints or tilt in a toggle. Nothing was removed on a guess. **Question for Sayer:**
the keys from HOME, or a photo, of where the toggle is. Candidates that are not toggles: the grey "what to type next" bar
inside a command's brackets, and the grey "TOOLS: Working" row.

## 4. Lowercase algebra

Done in ez3 (58bc7e7c, 3f2cf77a): Calculate > SETTINGS > Lowercase Letters, **On** for a fresh CG100+, Off brings the
capitals back, hidden with the extras off. Confirmed again here from a fresh start (no SIM_LOWER): Calculate (bc+d),
Graph&Table y1=bx^2+c, Equation Solver "Eq:bx+c" (screens viewed). ez3test (25, lowercase on by default, store, solve,
expand, graph, old settings files) passes; v1smalltest lower-gt-default and lower-solver-default added.

## 5. "The first key after AC is lost" (device, 8 Dec)

Not a CG100+ bug: it is CASIO's own behaviour, and CG100+ matches it exactly.
- On an empty input line with history (after any EXE), AC opens CASIO's "Delete All?" dialog with **1 OK** lit. The next
  key, 1, answers it: the history is deleted and what follows (/(x+1)) types into the empty line, so "AC 1 / (x+1)" shows
  "/(x+1)" and EXE gives Syntax ERROR. That is the device report exactly.
- The real OS 02.20 does the same: cgemu --os HOME 1 2 EXE AC (the dialog) and ... 1 DIV ( x + 1 ) ("/(x+1)"),
  saved as tests/v1small_ref/*.png. The sim's frames match them pixel for pixel (the cursor's blink column aside).
- On a line with something typed, AC clears it and the next digit types (checked).
- Timing: lib/keys.c on the host (tests/v1smallkeys.c): AC then 1 then / at 150 ms a key, at 70 ms a key, and rolled over
  (1 down before AC is up) all arrive. AC's step costs 0.86M instructions on a typed line (a digit: 0.87M) and 1.67M when it
  opens the dialog: no stall in which a tap could be lost (INP1's rule loses only a tap made wholly inside a step).
Not changed (rule 5: Casio's keys stay Casio's). The rig's scripts should not start with a bare AC on Calculate after a
result: start from a known state (as the emu.sh memory says: BACK AC BACK TOOLS 3 1). Device: DEVICE-TODO line
"v1small: AC then a digit...".

Tests (v1smalltest): ac-typed-line, ac-after-result-typed, ac-os-dialog, ac-os-then-1, ac-extras-same, ac-keys-build,
ac-keys-150ms, ac-keys-80ms, ac-keys-rollover, ac-keys-dialog, ac-keys-busy-rule, ac-cost (2).

## 6. Other small items

Done:
- **Four crashes from the night runs** (HANDOFF-CRIFTAL.md 4; not in TODO.md, but each a one-line fix and the first a
  likely crash on the calculator). All four still happened on main, under AddressSanitizer:
  - Graph&Table > TOOLS > Linear Equation, an invalid value then OK: "Syntax ERROR" called a NULL redraw (gt_func.c:718
    passes NULL to popup_message): a jump to address 0. popup_message / popup_message3 now skip a NULL redraw and draw over
    the screen as it is (shots/v1small/gt-linear-syntax-error.png).
  - Formula Solver (Dark, TOOLS 3 EXE): the "First terms=" row (index -1) read ap_l[-1] and cs[-1] (another form's slot):
    x_formula.c skips that row's width test, name_w answers for it.
  - Equation's editor, a tall fraction nest: calc.c marker() wrote 5177 pixels before the VRAM: its rows start at 0.
  - The power-off picture in Full Screen: boot.c read gx[-36]: the glow loop stops at the left edge. All 60 frames of the
    Full Screen power-off are byte-identical to main's (and boot2test passes), so the daily screen does not change.
  Test: v1smalltest crash-* builds the simulator with -fsanitize=address,undefined (in parallel, about 20 s) and runs the
  four repros: clean, exit 0, and "Syntax ERROR" drawn for the first.
- **Base-N (TODO "basen1 remaining"): the tools' answers wrap by measured width**, not at 36 characters (x_basen.c
  say_kind, kind 2). No answer in the suite was over the edge before; now none can be. SIM_TEXTW=1 makes the tool
  harness print each answer row's width. Test: v1smalltest basen-wrap-* (5 long answers: widest 355 of 366 px, every answer
  whole when its rows are joined); basen1test unchanged (205 of 205).
- **Suites that could not reach baseline on this machine**: pwr1test, bat2test and examtest import sh4.py from
  ~/dev/cu-loader/tests, which only cu-loader's boot1/flash3 worktrees have (cu-loader main never had it). They now
  take the first cu-loader checkout that has it: pwr1test and bat2test with v1imp's own lines (a1e029cd, the same text, so
  the two branches merge cleanly), examtest the same way. With it: pwr1test 88, bat2test 155, examtest 37 (all at baseline).
  puttest (20) and gint1test (123) need CGOS.g3a built first (run ./build.sh cgos before run.sh).

Looked at, not done (more than an hour, or a decision first):
- Power-off "Casio's vanilla off screen" option: needs boot3 (on combo9, not main).
- Low battery warning toggle: needs finding where the OS raises its dialog.
- Battery icon "jumps back up": the level is the OS's own reader's; holding it down would make CG100+'s icon differ from
  the OS's. Needs Sayer's call after the same-minute comparison in TODO.md.
- Themes lag: a measuring job. keys1's Graph&Table SHIFT question: needs the OS measured first.
- Graph&Table hang (night run, seen once): not tried.

## Files

- cgos/src/equation.c (repeat_line), popup.c, gt crash; x_formula.c, calc.c, boot.c (night-run crashes); x_basen.c (wrap,
  SIM_TEXTW widths).
- cgos/tests/v1smalltest.py (48), v1smallkeys.c, v1small_ref/ (two emulator frames of the real OS), baseline.txt
  (v1smalltest 48; examtest 37 and ez3test 25 restored); examtest.py, pwr1test.py, bat2test.py (sh4.py lookup).
- 7ea04b95: the revert (section 0).
- shots/v1small/: previews (below). ~/dev/cg100/DEVICE-TODO.md: four "v1small:" lines.

No reference frames were re-recorded; no test was removed or lowered.

## Previews (shots/v1small/)

- poly-double.png, poly-triple.png, poly-triple-and-single.png, poly-surd-double.png, poly-surd-double-2nd.png,
  poly-fraction-exact.png, poly-fraction-decimal-FORMAT.png, poly-complex-double.png: the new line.
- poly-distinct-no-line.png, poly-double-vanilla.png: no line (no repeat; extras off).
- gt-linear-syntax-error.png: the screen that crashed.
- poweroff-fullscreen-015-off.png, poweroff-fullscreen-035-off.png, home-unchanged.png: daily screens, unchanged
  (every power-off frame byte-identical to main's).

## The trial rules

Rule 5 (Casio's keys stay Casio's) decided item 5. It is the right call for parity, but CASIO's AC-on-empty-line trap is
real for the novice: AC pressed twice "to be sure", then a digit, silently deletes the whole history (OK is lit and 1 is
OK). If Sayer wants CG100+ to guard it (for example Cancel lit with the extras on), that is a one-line change, but it
breaks rule 5.
