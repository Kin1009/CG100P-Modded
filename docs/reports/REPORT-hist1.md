# HIST1: Calculate's history as on the real calculator

Branch hist1, from main 0278556. Not installed; the calculator, USB and main were not touched. Nothing pushed.
CGOS.g3a 1,002,660 → **1,007,012 bytes** (+4,352). Build clean (no error, no warning in the files touched).

ux2 had already built items 1 and 2 (edit in place, re-run the lines below, copy a result). Each of its behaviours
was pressed again on the real OS (the TR emulator, OS 02.20, still set to US) and agrees; what was wrong or missing
is below. Every rule here was measured on the real OS first; where the manual and the OS differ, the OS was built.

## What is done, and how to reach it

**1. Edit and re-run a history line** (ux2's code, checked; three fixes)
- UP to a calculation line, LEFT (cursor at its end) or RIGHT (at its start), edit, EXE: that line and every line
  below are worked out again, Ans carried down. BACK undoes the edit, AC empties the line.
- Fixed: a ×10 line run again gained a pair of brackets each time: `(((1.5×10³)))`.
- Fixed: an error in a line below the edited one now leaves the cursor where the evaluator stopped (see 4), and the
  answer above the failing line is lit behind the popup, as on the OS.
- Fixed: after EXE with a history taller than the screen, every line sat 2 rows lower than on the OS (the empty
  input line is scrolled 2 rows further, and the scrollbar's thumb is as long as for 2 rows fewer). This was most of
  calctest's old misses after an EXE: 16 more scrape frames are exact, and mattest's three `dy = 2` allowances are 0.

**2. Copy a result**: UP to a result, OK or EXE types it at the cursor; a large matrix opens its Ans window (ux2,
checked, unchanged). The OS also puts it on the clipboard: not built (the clipboard is not this package).

**3. Automatic Ans** (measured, and it is narrower than the manual says)
- `x!` picked from the Catalog first on a new line gives `Ans!` (CATALOG > Probability > Factorial).
- **nPr, nCr, the inverse ⁻¹, °, ʳ and the engineering symbols do NOT get Ans on the real OS** (each pressed), so they
  do not here either.
- Ans is put in front only straight after a result. Once something was typed (even if deleted) or the history was
  visited, an operator typed first is just the operator (`5 EXE UP DOWN +` = `+`; `5 EXE LEFT +` = `Ans+`). Before,
  ours always added Ans.

**4. The cursor after an error**: BACK, AC (any key) closes the popup with the cursor where the evaluator stopped:
- Syntax ERROR: before the thing that is wrong: `1+|×2`, `2×(3+|)+5`, `sin(1)|)+3`, `1+2.|.3`.
- Math ERROR: before whatever follows the failing operation: `1÷0|+2`, `3+(4÷(2-2)|)+9`; when nothing follows
  (the end of the line or of a box), before the last thing in it: `1÷|0`, `√-|4`, the bottom of a fraction `1/|0`,
  `ln(0|)`, and `1|+` for a line ending in an operator.
- 13 different lines compared in 33 frames (7 of them with a 9 typed after BACK, which shows the place even when the
  cursor is in its off phase, and one in a history line that failed while being run again): all exact.

**5. Tools > Prime Factorization** (TOOLS 4)
- For the highlighted result, or the last one when nothing is highlighted and the input line is empty.
- Whole numbers from 2 to 999 999 999 (9 digits; the brief said 10, the manual says "fewer than 10", the OS agrees
  with the manual). For 1, a decimal, a negative, a 10-digit number, text on the input line or a highlighted
  calculation line, nothing opens: there is no error message on the OS.
- The dialog: the number and `=`, then the factors in the maths font, powers as superscript digits one cell each
  (`2¹⁰`), underlined. 15 cells show; a longer line (223092870 = 2×3×5×7×11×13×17×19×23) moves a cell at a time with
  LEFT / RIGHT between blue markers. BACK or AC closes; OK does nothing.
- There is never a bracketed factor: trial division always finishes below 10⁹.

**6. The history is kept**: saved when Calculate is left (HOME), read the first time it opens.
- One new record in CG100P.VAR (tag 7, `T_HIST`), packed by calc.c: per line the typed calculation, the answer as
  shown, its value (so FORMAT, Ans and Prime Factorization work on it), the decimal / mixed display and the angle unit.
- A number or a symbolic answer comes back exactly as it was shown (nothing is worked out again, so `5→A` or
  `Ran#` lines do no harm). A matrix or vector answer is worked out again on start; if that fails the line is dropped.
- An old build reads the file and skips the record. Another version, another value size, a line that does not read
  back whole: the list ends there. 1,000 mangled records under the address and undefined-behaviour sanitizers: no fault.
- Since the history is there after a restart, AC on the empty line asks "Delete All?" straight away, as on the OS.

**7. SHIFT + cursor keys**: the real OS does not jump. SHIFT LEFT / RIGHT / UP / DOWN do what the plain key does
(measured in the input line, in a history line and on the history). Ours ignored them; now the same.

**Also found on the way and built (vanilla, measured)**
- **BACK empties the input line** (as AC does). Ours did nothing.
- **Nested brackets are coloured by depth**: blue, red, green, magenta, black, then round again; a function's own
  bracket counts (`sin((1))`: blue, red). Ours were all blue. This is in math2d.c, so every input line has it.

## Where the history code is (for lst1)

cgos/src/calc.c:
- `auto_ans()` and `ans_fresh` (line 713): Ans in front of an operator.
- `evaluate()` (915): one line into an entry; `hist_quiet` (no popups), `hist_err_cur` (the cursor after an error).
- `execute()`, then ux2's block "History lines: edit in place" (`leave_edit`, `start_edit`, `cancel_edit`, `rerun`,
  `edited_from`, `menu_entry`).
- The block "HIST1" (1107 on): `hist_prime_factor()`, `hist_postfix_ans()`, `hist_expr_ok()`, `hist_pack()`,
  `hist_save()`, `hist_load()`.
- In `calc_run()`: `hist_load()` at the first start, `hist_save()` before both `return GO_HOME`, Tools choice 3,
  the Catalog calls, SHIFT + cursor keys, BACK.
- A list answer (lst1) has `val.kind != 0`, so it is saved as "work out again on start" with no change.

## Tests

- `cgos/tests/run.sh`: ALL AT BASELINE, 22 suites, no baseline lowered.
  - calctest 1707 of 1907 → **1830 of 2015**: 97 real frames in `tests/hist1_ref/` (96 exact), 11 value tests
    (three dependent lines with the first edited, the middle edited, RIGHT, BACK, an error below, OK on an answer,
    `Ans!`, no Ans after a visit to the history, ×10 run again, 1.5 has no factors), and 16 more scrape frames exact.
  - vartest 89 → **104**: saved on leaving, shown after a fresh start, Ans carries on, edit and re-run after a
    restart, FORMAT on a kept answer, Delete All leaves no record, a matrix answer comes back, 7 damaged records,
    200 mangled records.
- tooltest 340, formtest 255 + 402 (alone), fbtest 130, castest 3000, inttest 84, trigtest 48, ineqtest 33,
  simulttest 12, odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8: all pass.
- costtest: 430 keys, 0 slower (new sequence `calc-primefactor`: its 6 lines added to the baseline, the other lines
  untouched); costtest --check 459 of 459.
- NOT run: costtest --fuzz, slowcheck.sh, cleartest --check. Nothing tried on the calculator.

## NOT VERIFIED

- Bracket colours inside a template's box (a fraction's top, a power) nested in brackets outside it: ours counts on
  through the box; only `√(1+(2` was pressed.
- The cursor after an error from a CG100+ command (solve( and the rest), a Catalog function that takes its first
  value as text (Σ, d/dx, SolveN), or a ×10 exponent that is too long: the cursor stays where it was.
- After a Math ERROR in a fraction the OS shows no cursor at all in 6 frames out of 6; a typed 9 lands at the start
  of the bottom, which is where ours is, drawn.
- Which answer is lit behind the error popup when the failing line is two or more below the edited one (measured
  one below).
- A Prime Factorization of the history's own highlighted result keeps the highlight (measured); on a highlighted
  calculation line the highlight goes (measured once).
- One frame of the 97 is 1 pixel off (`pf3_3`: the scrollbar thumb's top with four lines of history).
- 39 of the 55 scrape frames taken straight after EXE are still not exact (most by 1 pixel of the thumb, some by
  layout that was wrong before this branch).

## Lines added to shared files (outside the package)

- `src/eval.c`: `ev_err_p`, `ev_err_inner`, `ERR_AT`, `ev_error_at()` before `var_index`; one `ERR_AT(...)` line in
  `postfix`, `implied` (two), `infix_level`, `term`, `sum`, `ev_line` (and `ev_err_p = NULL` there).
  `src/eval.h`: the prototype of `ev_error_at`.
- `tests/mattest.py`: three `dy` values 2 → 0. `tests/ux2test.py`: line 99 expects the cursor before `=`.
- `tests/costtest.py`: the `calc-primefactor` sequence; `costtest_baseline.txt`: its 6 lines.
- `tests/tok_frames/` expand-typed, limit-typed, seriesx-typed and `tests/ux_frames/hint-second-point.png`: written
  again for the bracket colours, each looked at. `tests/baseline.txt`: calctest and vartest. `tests/README.md`: a section.
- In the package: `calc.c`; `math2d.c` / `.h` (`bracket_depth` in `glyph1` and `m2_draw`; `ascii_slots`,
  `ascii_locate`, `m2_ascii_cursor` appended); `vars.c` / `.h` (`T_HIST`, `vars_set_hist`, `vars_hist`, one line each
  in `image` and `take`); `calctest.py`, `vartest.py` (two existing checks adjusted: the reload check no longer
  presses AC, and record (7, 0) may change between saves).

## What is left

- The clipboard (SHIFT 0 / SHIFT .), and with it the OS's "copy the result line to the clipboard".
- Changing π√ Result clears the history (FEATURES.md, MISSING).
- The history is written only when Calculate is left with HOME (as every other record); a crash loses it.
- A result that had an exact ln / e form and was shown as a decimal when saved comes back without the exact form.
- The emulator is still set to US: its Catalog order differs from the UK scrape (Engineer Symbol is 11 DOWN there).
