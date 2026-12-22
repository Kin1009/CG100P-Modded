# REPORT-ux8: one field editor with the Catalog, one EXE flow, f(x) typed once

Branch `ux8` (from main 2486602). CRITIQUE-2 finding 3. Simulator, the TR emulator of the real OS (CDP 9335) and the
calculator build; nothing was put on a calculator.

## 1. The real OS first (TR emulator, US unit; frames in `cgos/tests/ux8_ref/`)

| Casio field | CATALOG | SHIFT CATALOG | VARIABLE |
|---|---|---|---|
| Equation > Solver, Eq: line (idle and typing) | opens the Catalog; OK types the item (Numeric Calc > 1 typed `|□|` after a 3) | nothing | opens Variable |
| Equation > Polynomial coefficient cell (idle and typing) | opens the Catalog | (not tried) | opens Variable |
| Distribution number field (x; idle and typing) | nothing | (not tried) | nothing |
| Statistics List Editor cell (idle) | opens the Catalog | (not tried) | (not tried) |

The simulator had no Catalog in the Solver line or the coefficient cells (`catalog_run` listed Equation as an app
whose CATALOG does nothing) and no VARIABLE in the Solver line. Both are fixed; with + off (SIM_VANILLA) the simulator
now draws the real OS's frames: Polynomial CATALOG 3 px off (the tab bar), VARIABLE 0, typing + CATALOG 36 px off
(the dimmed typed digit), Solver VARIABLE 0, Solver SHIFT CATALOG 0 (ux8test part 1). Distribution's fields still take
neither key, as on the OS. Graph&Table and Recursion rows already had the Catalog and Variable; Statistics cells had
them idle.

Opening a filled field on the OS: Distribution's Numtrial with EXE opens it for typing with its 1 kept (the bar goes,
the value stays). The cursor wasn't caught (blink), so "cursor at the end" is from the simulator's Casio code, not
seen on the OS.

The emulator froze once (keys ignored) after typing in the Solver line. It was reloaded the documented way
(`open_embed.js` + `trpage.js click 17 289` on CDP 9335). It came back US, as before. Left as found: Equation on its
Type list (Simultaneous lit), Polynomial all 0, the Solver line empty, Distribution on its Select list, Statistics'
lists empty.

## 2. One field editor (`field_type`, calc.c, declared in catalog.h)

Every setup field now takes keys through one function, `field_type(cursor, key, behind)` in `cgos/src/calc.c`
(after `keypad_type`):
- CATALOG opens Calculate's Catalog, and OK (or the item's number) types the item at the cursor.
- SHIFT CATALOG opens the search with + on. A search started from a field offers only commands and Catalog items,
  never the screens PFIX4 added, which would open on top of the field. With + off it does nothing, as on the OS.
- VARIABLE opens the Variable menu (Alpha A-Z, Function, Vector, Matrix, List).
- Every other key is Calculate's line (`keypad_type`): SHIFT/ALPHA, templates, ALPHA FORMAT = Ans, cursor keys, DEL.

On a lit field that isn't open, CATALOG, VARIABLE, SHIFT CATALOG and ALPHA FORMAT start the typing as a typed key does
(`field_starts`). A popup closed with nothing picked leaves the field as it was.

**clip1:** CLIP/PASTE belong in `field_type` (calc.c); every field editor below calls it, so one change there
reaches them all.

Where it is used:
- `x_eqx.c` (the form engine): Trig Solve, Simultaneous (Curves), Circle, Numerical Methods (4), the three DE screens
  and Form a DE, Calculate > TOOLS forms (Integration Methods, Expansions, R Form, Show That, Complex Series),
  Vector > Lines & Planes, Polynomial TOOLS, Matrix With Letters, Graph&Table Transformation / Range / Param,
  Recursion Series Sum / Induction, Statistics Linearise, Distribution Discrete (Table) cells, Continuous pdf,
  Least n, r-th Success.
- `x_formula.c`: the Formula Solver's fields.
- `stat.c`: the CG100+ Binomial Test form only (Distribution > Binomial > TOOLS > Hypothesis Test). Casio's own test
  forms are unchanged; the OS ignores VARIABLE there (checked by an earlier job).
- `equation.c`, `solver.c`: Casio's coefficient cells and the Solver's Eq: line, as measured on the OS above.

A stored variable in a number field means its value in the forms whose number fields only take numbers (Trig Solve,
Circle 3 points, Numerical Methods, Vectors, Integration Methods, Linearise). Elsewhere a letter stays a letter,
because Series Sum's To r=N, Complex Series' n=N and the DE letters are symbols there. Ans works everywhere: the CAS
knows Ans.

The CAS was given what the four proofs need:
- **x!** of a letter is a symbolic factorial (`F_FACT`). It shows as k!, (k+1)!; a whole number gives its value.
- In the induction step, (k+c)! is written as (k+m)!(k+m+1)…(k+c), so that (k+1)!(k+2) meets (k+2)!.
- **nCr / nPr** (`\`C`, `\`P` after fn_prep) parse as n!/(r!(n−r)!) and n!/(n−r)!.
- Series Sum falls back to adding term by term when the sum formulas don't cover the term and both limits are whole
  numbers (at most 201 terms).

The four proofs (ux8test):
- **Induction Σ R×R! = (N+1)!−1: proved** (OCR Y420 Nov20 Q7, CRITIQUE-2 task 14, a dead end before). Working:
  n=1: 1 = 1; assume (k+1)!−1; sum to k+1 = (k+1)!−1+(k+1)(k+1)! = 2(k+1)!+k(k+1)!−1; formula at k+1: (k+2)!−1
  = (k+1)!(k+2)−1; equal. (N+1)! without the −1: not proved.
- **|x| in Trig Solve:** Eq: |sin x| = 1/2 (CATALOG 4 1), 0 to 360°: 30, 150, 210, 330 (the frame of sin²x = 1/4).
- **nCr in Series Sum:** Term = 5CR (CATALOG 3 3), r = 1 to 5: Sum = 31.
- **Ans in a Newton-Raphson x₁:** ALPHA FORMAT on the lit x₁, with Ans = 1 and f = x²−2: x₂ = 1.5, … 1.414213562 (the
  frame of x₁ = 1).
- Also: VARIABLE > Alpha > A in Trig Solve's To (A = 180): sin x = 0 gives 2 roots, not 3.

## 3. One EXE flow (every x_eqx.c form, the Formula Solver)

| Key on a lit field (not typing) | Before | Now |
|---|---|---|
| EXE | opened the field (a field showing a default opened **empty**: Trig Solve's From) | moves down; on the last field to Execute |
| EXE on Execute | runs | runs |
| OK / RIGHT | opened the field | opens it with its value, defaults too (From=0, To=360, Steps=4), cursor at the end; AC clears; a default left unchanged stays a default |
| EXE on a choice row (Start as:, Form:, Model:, Rate:…) | opened its list | moves down; OK / RIGHT open the list |
| a typed key, CATALOG, VARIABLE, ALPHA FORMAT | typing key: a new line | the same, and the popup keys too |
| EXE while typing | confirms, moves down (the last field: to Execute) | unchanged |

ux8test checks 14 setup screens (Trig Solve, Simultaneous (Curves), Circle 3 points, Sign Change, Newton-Raphson,
Fixed-Point, Trapezium, By Substitution, Mean Value, Binomial Expansion, R Form, Series Sum, Induction, Linearise).
On each, EXE from the first field lands on Execute after exactly one EXE per field, and EXE on Execute is NEXTTAB.

**Choice rows (my call; NOT LOCKED IN):** EXE moves past a choice row like every other row, and OK/RIGHT open its list.
Casio's own Tail row opens on EXE, so a student who knows Distribution may press EXE there. I kept one rule for
every row of a CG100+ form: then EXE always means "this is right, next", including on Newton-Raphson's last row
(Start as:), the case the critique named. The pencil on the lit row shows it can be opened. If Sayer prefers
Casio's Tail behaviour on choice rows, change one line in `run_form` (x_eqx.c).

Distribution's Discrete (Table): EXE on a cell moves on as after typing it (x, then P(X=x), then the next row, then
Execute); OK opens the cell.

Key counts (crit2's counting where it applies):
- **Trig Solve,** Eq typed then run: before, EXE on From opened it empty, so the student had to know NEXTTAB. Now
  EXE ×3 + EXE (or NEXTTAB) runs, and From/To keep 0/360.
- **Newton-Raphson** after x₁: before, EXE opened Steps. Now EXE EXE EXE (Steps, Start as, Execute) runs.

## 4. f(x) typed once

Sign Change, Newton-Raphson and Trapezium Rule share one f(x). Integration Methods' five screens (By Substitution,
By Parts, Match a Form, Mean Value, RMS Value) share theirs. A screen opens showing the last f(x) typed in any of
its family; AC or DEL on it clears it for the family.

The f(x) is saved with the app state as SAVE1 does: a new record `VA_APP_XEQX`, written when it changes. ux8test
checks it survives a new run with SIM_STORE.

**Fixed-Point's g(x) is not shared (deviation from the brief's "four screens").** It is a different function: x = g(x)
is a rearrangement of f(x) = 0, e.g. g(x) = ∛(2x+5) for x³−2x−5. If it started from f(x), Execute would iterate
f(x) itself and give wrong numbers.

- **CRITIQUE-2 task 3** (AQA 7357/1 Nov20 Q14, Sign Change then Newton-Raphson): the 10 keys of 3ˣ√x−1 are no longer
  retyped. Newton-Raphson goes from 23 to 13 keys by crit2's count; I didn't re-run crit2's exact key script.

## Tests

- `tests/ux8test.py` (new): **114 of 114**, added to baseline.txt. It covers the real-OS comparisons; the Catalog,
  search, Variable and typing + CATALOG in 7 x_eqx field kinds, the Formula Solver, the Binomial Test, Least n,
  r-th Success, the Solver line, Polynomial and Simultaneous cells, and Distribution's Casio fields (nothing);
  the four proofs; the EXE flow on 14 screens plus OK/AC/defaults; the shared f(x) and its save.
- **Asked-for suites, all pass:** eqtest 239/239, tpl1test 141/141, homes2test 248/248, homes3test 335/335,
  homes4test 364/364, formtest 486/486, disttest 547/547, recurtest 2650/2669 (= baseline), catalogtest 655/657
  (= baseline).
- **`tests/run.sh`:** every suite at baseline; puttest 20/20 once CGOS.g3a exists. calctest is 1864/2015 against a
  baseline of 1858. That gain is not from this job: main's own simulator (git archive main, built in /tmp) also
  scores 1864. I left the baseline alone.
- **Frames that changed, and why.** No reference frame changed. 15 key strings in the tests opened a choice row or an
  idle field with EXE; under the new flow EXE moves on, so their EXE became OK at that spot. With that one key
  changed, every frame hash is the same as before:
  - homes3test: Form a DE Proportional's increasing/decreasing row, the Rate row, Forces' Write as row (6 key strings).
  - homes4test: R Form's Form row, Linearise's Model row, Transformation's From row.
  - ux7test: R Form's Form row.
  - pfix3test: Newton-Raphson / Fixed-Point Start as row (X0).
  - formtest: ux5_exe_on_unknown_types, now `OK 5`.
- **Calculator:** `./build.sh cgos` builds with 0 errors (the warnings are old ones in statmath.h, popup.c,
  cas_series.c); CGOS.g3a is 1,322,608 B.

## NOT VERIFIED
- Nothing was run on a real calculator. The emulator checks are listed in part 1.
- SHIFT CATALOG and VARIABLE in Polynomial/Simultaneous cells were seen for VARIABLE only. Simultaneous cells weren't
  tried on the OS; they use the same editor code as Polynomial.
- The Solver's other lines (variable values, Lower/Upper) still use the old keys; the OS was only tried on the Eq: line.
- Statistics List Editor cells while typing: the simulator ignores CATALOG there; the OS wasn't tried while typing.
- On the OS, the cursor position when a filled field is opened (blink).
- The search from a field offering no screens is checked by the absence of "Formula Solver" in one search only.

## Left
- **Induction Working:** the step line shows 2(k+1)!+k(k+1)!−1 before (k+2)!−1 = (k+1)!(k+2)−1. A line collecting the
  factorial, (k+2)(k+1)!−1, would read better.
- **nCr / x!** in the CAS use 64-bit whole numbers: n! for n > 20 (so 30C2) is a Math ERROR in the CAS route (Series
  Sum, Induction). The numeric evaluator, Calculate's own nCr, is unaffected.
- **A stored variable in a number field** of the symbolic forms (Series Sum To r, Complex Series n, DEs) stays a
  letter, by design (see part 2).
- **Fields on other screens:** Graph&Table and Recursion's own rows open the Catalog and Variable (they already did)
  but not the search; Matrix cells and Num Ineq keep their own editors. Routing them through `field_type` is one line
  each.
- **Graph&Table's lit y1 as the start of Numerical Methods' f(x)** (CRITIQUE-2's "Better structure") is not done.
- `sim` gained `SIM_ANS=<number>` (Ans before the app starts), used by ux8test.
