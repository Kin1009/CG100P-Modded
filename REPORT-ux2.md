# UX2: Sayer's handwritten list (ux-requests.jpg)

Branch ux2, from main 4a51de4. Not installed; the calculator and main were not touched.
All seven items are done. CGOS.g3a 965,620 → **979,820 bytes** (+14,200).

Where "match Casio" was asked, the real OS (the TR emulator, OS 02.20) was pressed first. What it does differs from the
brief in two places, and the real behaviour was built:
- History lines are not copied down to be edited: they are **edited where they are** (item 6).
- AC already has a dialog on the OS: **"Delete All?"**, the same one as Tools > Delete All (item 4).

## 1. Graph Solve gives exact values (extra)

Graph&Table > Graph tab > TOOLS > Graph Solve > Root, Maximum, Minimum, Intersection, y-Intercept, x-Cal, y-Cal.
A row in blue above Casio's own decimals: `X=-√2  Y=0`, `X=(1-√5)/2  Y=(3-√5)/2`, `X=-3π/2  Y=1`, `X=3/2  Y=9/4`.
- Worked out by the CAS the way Explore's labels are (gt_exact_point at the end of gt_clear.c; it reuses Explore's
  pick / exact_text). Shown only when it says more than the decimal (a root at 3 has no extra row).
- x-Cal and y-Cal: the typed number is read as a fraction when it is one (1.5 = 3/2).
- The values are worked out once when the results are found, so LEFT / RIGHT between results cost what they did.
- If the exact row would run into the name on the right (INTSECT), the name moves up one row.
- Vanilla: nothing changes (tested).

## 2. Graph&Table: an Equation type (extra)

Function tab > UP to the header > OK > Type > **Equation** (the 13th row, badge C). New rows are then `Eq1:`, and the
whole equation is typed: `=` is SHIFT (, x is the x key, Y is ALPHA − (capital Y, as the OS's own X= rows use).
- Drawn on the Graph tab: `x²+Y²=9` (circle), `Y²=x³-x`, `Y=tan(x)`; an equation with no Y (`cos(x)=sin(x)`) is
  true on upright lines at its solutions, so those lines are drawn. Method: the plane sampled every 6 pixels, the
  curve joined through each cell (marching squares); a sign change across a jump (tan's poles) is not joined.
- Solved: on the row, TOOLS > **Solve** (8th item). No Y: the exact solutions (solve(, else trigsolve( over one turn),
  with the Working. With Y: Y made the subject.
- Saved with the other functions (vars: a 5th type, VF_EQ).
- Left: Trace, Graph Solve, Table and Explore skip Equation rows (they work on y= rows). The header picture still says
  "Type: y=" (it is a fixed image; it does not change for r= or Param either). The circle's Solve answer is right but
  not tidy (√(-4x²+36)/2: the CAS's form, cq1's area). About 4,000 evaluations per Equation row per plot (a y= row is
  127): expect a pause on the calculator; not timed there.

## 3. Help page (extra)

Calculate: **TOOLS > 6 CG100+ Help**, or **SHIFT TOOLS** (does nothing on the OS).
One scrolling page: UP / DOWN a row, PGUP / PGDOWN a page, LEFT / RIGHT to the part before / after, BACK closes.
Parts: typing, solving, old lines, commands, settings, Graph&Table, Equation, Statistics and Distribution, then every
CG100+ command as its signature and Catalog name (`circle3(P,Q,R) Circle Through 3 Points`), read from ux1's table
(cat_help_command in catalog.c), so a new command appears without a new line. Text is in src/help.c (help_page[]).
- Left: reachable from Calculate only.

## 4. AC asks first (Casio's own dialog)

Real OS: AC with text on the line clears the line; AC on an empty line with history opens "Delete All?" (1 OK,
2 Cancel; BACK or AC cancels). Before, ours wiped the history at once. Now the same dialog; pixel-exact against 4 real
frames. Nothing is asked when there is no history.

## 5. Fraction key order (Casio's rules, measured)

48 key sequences were pressed on the real OS; 46 of our frames are now pixel-exact, 2 differ by a known layout matter.
- **Fraction**: what is written before the cursor, back to an operator or the bracket it is inside, becomes the
  numerator, what follows the cursor the denominator; the cursor goes to the denominator. `6 FRAC` = 6/□,
  `1+6 FRAC` = 1+6/□, `2x`, `2√3`, `2²`, `2π`, `(1+2)`, `2sin(30)`, `1.5`, a fraction: all taken whole;
  `sin(30 FRAC` takes 30; `(-)6 FRAC` leaves the minus outside; `12` with the cursor after the 1 = 1/2.
- **nth root** (SHIFT √): the same, as the index: `6 SHIFT √` = ⁶√□.
- **Mixed fraction** (SHIFT fraction): whole digits before it become the whole part (`6` = 6 □/□, cursor in the
  numerator); after anything else (x, 1.5, a bracket, 2π) the OS ignores the key, and so do we.
- **Not** taking the value, as on the OS: power, x², √, log base, e^, ×10.
- **DEL at the start of a line** takes the character at the cursor (measured: `1+2`, cursor first, DEL = `+2`).
- It is in math2d.c (m2_insert_capture), so every app's input line has it (Graph&Table and the Formula Solver tested).
- The 2 inexact frames: `2x` and `(1+2)` as an nth root's index sit 1-2 pixels off (math2d's layout of a wide
  index, there before this branch).

## 6. History: edit, re-run, copy (Casio's rules, measured)

20 real frames, all pixel-exact.
- UP / DOWN highlight a line. A line of text in the input line is a line to stop on too (highlighted).
- On a highlighted **calculation**: LEFT puts the cursor at its end, RIGHT at its start, a typing key or AC empties
  it and starts it afresh; DEL and BACK do nothing; OK goes back to the input line.
- While the cursor is in it: EXE works out that line **and every line under it** again, Ans carried down; BACK puts
  the line back as it was and highlights it; AC empties it; UP / DOWN leave it as typed (not run). An error shows its
  popup and leaves the cursor in the line that failed, old answers untouched.
- On a highlighted **result**: OK or EXE types it into the input line at the cursor (a large matrix: its Ans window);
  other keys do nothing.
- Differences left (for hist1): the OS also puts the copied result on its clipboard (SHIFT . pastes it; no clipboard
  here). EXE on a highlighted calculation re-runs only if a line from there down was edited and not run (on the OS
  it cannot be told apart from going back to the input line). Not probed: an operator typed first in an emptied
  history line (no Ans is put in front here), a result that cannot be typed (Simp).
- Code, for hist1 and lst1: calc.c `evaluate()` (one line into an entry), `execute()`, and the block
  "History lines: edit in place..." (`start_edit`, `leave_edit`, `cancel_edit`, `rerun`, `edited_from`,
  `menu_entry`); `draw_typing()` draws whichever line has the cursor. `edit` = the entry being edited,
  `ACTIVE` = the line being typed in, `sel == 2*nhist` = the input line highlighted.

## 7. EXE solves an equation (extra)

Calculate: `x²-5x+6=0` EXE gives {2,3}; `2A+1=7` gives {3}; `x²=2` gives {-√2, √2}. FORMAT shows the Working.
The line is handed to solve( when it has a top-level = (or < >), a letter, no command, no → and no Ans.
- Vanilla: such a line was a Syntax ERROR and still is (tested); a line with no letter (1+1=2) is too.
- Known (not this package): `sin(x)=0.5` gives only {π/6}, solve('s trig bug in the handoff (cq1); trigsolve( is right.

## Tests

New suite `cgos/tests/ux2test.py`, in baseline.txt at **128 of 128**:
- 68 real-OS frames in `tests/ux2_ref/` (index.json: frame, keys), extras off: 48 template-key frames, 20 history / AC.
- 32 behaviours: re-run changes every line below, BACK, error, copy, AC's five ways out, key order in Graph&Table,
  and 7 that vanilla has none of the extras.
- 28 extras frames in `tests/ux2_frames/`, each looked at: 4 solve, 8 Graph Solve, 6 Help, 10 Equation type.

Checks run on the final code:
- `cgos/tests/run.sh`: ALL AT BASELINE, 21 suites, no baseline lowered.
- tooltest 340, formtest 255 + 402, fbtest 130, castest 3000, inttest 66, trig 40, ineq 24, simult 12, ode 26, pf 12,
  ser 12, bin 9, rform 8: all pass.
- costtest: 424 keys, 0 slower; costtest --check 452 of 452; costtest --fuzz 300: 5400 of 5400; cleartest --check
  264 frames, 0 different; slowcheck.sh: 7285 frames, all the same.
- Sanitizer build (address + undefined): ux2test 128, uxtest 451, and 1500 random key runs in Calculate,
  Graph&Table (with Equation rows) and Equation: no fault.
- `./build.sh cgos`: no error, no warning in the files touched.
- NOT run: stat2math_test, cleartest --poi / --fuzz, costtest_baseline not rewritten. Nothing tried on the calculator.

Files re-saved or changed in other tests, and why:
- `tests/formtest_screens.txt`: typing_tall_top and typing_tall_bottom. Their keys are `1 FRAC 2`, which now types
  ½ (it typed 1 then □/2). Both screens looked at.
- `tests/mattest.py`: three key scripts and store() pressed AC after EXE to empty the history; AC now asks, so they
  press `AC OK`. Same screens as before, 3366 of 3366.

## Lines added to shared files

- math2d.c / .h: m2_insert_capture, m2_insert_expr and their helpers (appended); m2_delete: the start-of-line case.
- calc.c: entry_t.orig; draw_typing; evaluate() split out of execute(); the history block; key handling from K_UP
  down in calc_run; Tools item 6; SHIFT TOOLS; do_action's default case.
- catalog.c / .h: cat_help_command (appended). help.c / help.h: new.
- gt_graph.c: eq_sides, eq_f, eq_curve before other_curve (one line in it); gs_xs / gs_ys and the exact row in
  show_result; the kept exact values in gt_gsolve. gt_clear.c: nice_number, gt_exact_point (appended).
- gt_func.c: row_label, the two x-key tables, setup()'s Type list, gt_eq_solve (appended). gt_setup.c: Tools item 8.
- gt.h: GT_EQ, two prototypes. vars.h / vars.c: VF_EQ and the three checks that named VF_X.

## Things to know

- The shared emulator was frozen at the start (keys ignored). Reloaded as the notes say (open_embed.js, click
  17 289); it is still set to US.
- emu.sh ends every call with AC HOME. In Calculate with history that AC now leaves "Delete All?" open, and it
  survives HOME: the next call's first `1` answers OK and wipes the history. Start a Calculate call with
  `HOME 1 BACK AC BACK TOOLS 3 1`.
- Seen, not from this branch: with a fraction line in a history taller than the screen, our lines sit 2 pixels lower
  than the OS's (calctest's known misses); the frames in ux2_ref avoid it.
