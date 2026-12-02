# REPORT-pfix3: numbers that answer the question asked (PAPER-1 Q14, Q15b, Q15c)

Branch pfix3 (from main 648e5e1). Measure: marks a student who knows no maths earns by writing what the screen shows.

## What changed, key by key

### 1. Area when the curve crosses the x-axis (Q14)
Casio's value stays the answer everywhere (−2π, −6.283185307). With + on, when f changes sign strictly between the
limits, a line is added and the Working gets the mark scheme's lines.

- **Calculate, typed** (the paper's route, 24 keys to the answer): `HOME 1 SHIFT CATALOG A R E A DOWN EXE 4 XTT SIN 2 XTT RPAR
  COMMA XTT COMMA 0 COMMA SHIFT 7 EXE`. Under −2π: **"Area (crosses at π/2) = 4π"** (in Deg the blue "Calculus: x in
  radians" stays under it, on its own row). FORMAT: "Area (crosses at 1.570796327) = 12.56637061" with the decimal answer.
  TOOLS > Show Working (+2 keys, DOWN ×9 to the end): by parts as before (u, v, F(x)=−2xcos(2x)+sin(2x), F(b)−F(a)=−2π), then
  "Crosses the x-axis at x = π/2", "So the area is in 2 parts:", "[F(x)] from 0 to π/2 = π", "[F(x)] from π/2 to π = −3π",
  "Area = π + |−3π| = 4π". Frames `tests/pfix3_frames/Q14-integrate-typed-*.png`.
- **Calculate, Casio's ∫ template** (`CATALOG 2 3` 4x sin(2x) RIGHT 0 RIGHT π EXE, 16 keys): −6.283185307 as before, and the
  same area row; FORMAT toggles the area row to decimals with the answer; TOOLS > Show Working now has the CAS Working
  (it had none). Only when the ∫ is alone on the line. + off: Casio's value alone (`integral-template-off-Casio-only.png`).
- **Calculate > TOOLS > Integration Methods > By Parts / By Substitution with From/To**: the Result gets the area row under
  "Integral=−2π"; the Working ends with the same five lines (By Substitution: the parts in x, e.g. 2x(x²−1)³ from 0 to 2:
  "Area (crosses at 1) = 41/2").
- **Graph&Table > Graph Solve > ∫dx** (+ on): both pieces stay shaded (Casio's shading already covers each piece); two rows
  at the top: **"Crosses at x=1.570796327"** and **"Area=3.1415926+9.4247779=12.56637"** (more than 2 crossings: the list
  cut to what fits and the total only). LOWER/UPPER/∫dx are Casio's. With + on SHIFT also opens the bound entry, so π can be
  typed (before, SHIFT was ignored and 7 typed 7). + off: unchanged (area code and the SHIFT key are behind `os_extras`).
  `Q14-Graph-Solve-integral-dx-*.png`.
- Not a crossing: touching the axis ((x−1)², 0..3), no sign change, limits the wrong way round, letters in f: no lines.

### 2. Newton-Raphson iteration formula (Q15b)
Equation > Numerical Methods > Newton-Raphson > Result > TOOLS > Show Working: after "f'(x)=6x²−4" and "Each step: new x = x −
f(x)/f'(x)", three new rows exactly as the mark scheme prints them:
"xₙ₊₁ = xₙ − (2xₙ³−4xₙ−3)/(6xₙ²−4)", "= (xₙ(6xₙ²−4) − (2xₙ³−4xₙ−3))/(6xₙ²−4)", "= (4xₙ³+3)/(6xₙ²−4)", then the numbers. The
one-fraction rows are left out when f or f' has x under a fraction bar (ln x − 1/x: only the first row). Typed newton( gets the
same rows. Frames `Q15b-Newton-Raphson-working-*.png`.
Fixed-Point Iteration: "Iterate: xₙ₊₁ = g(xₙ)" with g put in (2+1/x → 1/xₙ+2), then each value from the one before
("x₁ = g(1) = 3", ...) before Casio's g' / converges / staircase lines. Sign Change keeps its sentence (checked).

### 3. x₀ or x₁ (Q15c)
Newton-Raphson and Fixed-Point have a 4th row **"Start as: x₁"** (F_CHOICE x₀ | x₁, EXE opens the list, as Form a DE's rows).
The start row is named from it (x₀= / x₁=), the Result rows are x₀, x₁, x₂, x₃ (or x₁…x₄), the Working's number rows too,
and the Working's first row says "Start as: x₀". Steps = how many new values (descriptions say so). The choice stays while
CG100+ runs (fields are not saved to the file, like every other field). Default x₁ (the old behaviour; AQA uses both).
Q15c route: `HOME 2 DOWN×6 EXE DOWN EXE 2 XTT POW 3 RIGHT MINUS 4 XTT MINUS 3 EXE 3 EXE 3 EXE EXE UP EXE NEXTTAB` (29 keys, 3 more
than before): x₀=3, x₁=2.22, x₂=1.828840847, **x₃=1.709452022** (`Q15c-Newton-Raphson-from-x0-x3-1.709452022.png`).
**Why the row is last, not above the start value (NOT LOCKED IN):** above it, every key script and every student who types
f EXE value EXE steps EXE lands on a list instead of the value; at the bottom the typing order is unchanged and the row is seen
before Execute. Recursion's u₀/u₁ Table Start: already done by ux6 (First Term u₁ moves Table Start to 1), not changed.
Sign Change and Trapezium have no numbered values.

## PAPER-1 parts (before → after; "after" is my reading of the mark scheme against the new screens, not re-marked)
| Part | Before | After | Keys | Frames before → after |
|---|---|---|---|---|
| Q14 | 4/8 (−2π, k=−2) | 8/8 expected: π/2, F(x), π and −3π, 4π all on screen | 24 to the answer + 11 for the Working (35, as before) | q14-a-integrate, q14-h-int-work → Q14-integrate-typed-*.png |
| Q15b | 1/4 | 4/4 expected: the general step, substituted, one fraction (4x³+3)/(6x²−4) | 29 + 6 | q15-f-work → Q15b-Newton-Raphson-working-*.png |
| Q15c | 1/2 (x₃=1.829) | 2/2: x₃=1.709 labelled from x₀ | 29 | q15-d-res → Q15c-Newton-Raphson-from-x0-*.png |
Expected total: 51 → 59/100 from these parts.

## Functions changed (for the other pfix jobs: small, local)
- cas_int.c: new `sign_changes()` (the scan moved out of `cas_defint`, same code), `cas_defint` (calls it; calls the area check at
  the end, finite limits and no |..|), new `cas_area_check()` + `cas_area_n/_x/_val`; `#include <stdio.h>`.
- cas_cmd.c: new `unbracket()`, `area_note()`, `cas_area_note[_dec]`; `cas_line` (reset, area_note after the command);
  `put_taught` ('|' counts as a separator: |−3π| without brackets); OP_NEWTON / OP_FIXEDPT pass `cas_iter_first`.
- cas_tools.c: `cas_newton` (arg `first`, general-step rows, labels), `cas_fixedpt` (arg `first`, Iterate rows), new `x_sub`,
  `as_xn`, `no_x_below`, `cas_iter_first`; `cas_intsub` / `cas_intparts` call `cas_area_check` with limits.
- cas_show.c: `main_symbol` orders by the xₙ slot (S_F0+14) when nothing else.
- calc.c: entry_t `area/area_dec/area_alt`, the area row drawn above the note, `note_h`, new `integ_area()` (∫ template alone on a
  line → the CAS's integrate( between the same limits; Ans kept), FORMAT toggles the area row.
- gt_graph.c: new `area_parts()`, `integral_of()` rows, `integral()` SHIFT starts the bound entry (+ on).
- x_eqx.c: forms X_NEWTON / X_FIXED (4 rows), `ch` initialiser, new `fname()` (used for the field label, "Fill in", the Working's
  question row), the command (Start as → `cas_iter_first` around `run_cmd`), Result row labels, the area row in calcx Results.
  Not the field editor, not the result view.
- sim/sim.c: `--cas` prints "area: ..." when SIM_WORK is set. tests/castest.c: the new signatures.

## Tests
- tests/pfix3test.py (new): **72 of 72** — 16 sim --cas cases word for word (+ on and + off), 28 key scripts from HOME with
  their words and frame hashes. Added to baseline.txt (pfix3test 72 72).
- ux7test 109/109, homes4test 364/364, tooltest 340/340, calctest 1858/2015 (= baseline), gt4test 109/109,
  castest 3000/3000 (venv python), tpl1test 141/141.
- tests/run.sh: **ALL AT BASELINE** (every suite; uxtest needed the sim's area line behind SIM_WORK, rerun 459/459).
- Calculator build: `./build.sh cgos` 0 errors, no warnings from the files touched (CGOS.g3a 1290052 bytes).
- Frames changed in other suites, each only because of this job (updated under run.sh's env, looked at):
  - ux7test `int deg`, `int rad` (∫₀^{π/2} x sin 4x crosses at π/4: the new row "Area (crosses at π/4) = π/4");
    `graph solve integral deg/rad` (x sin 4x on 0..3.5 crosses: the two top rows).
  - tpl1test `newton setup`, `newton steps out of range` (the Start as row on the setup), `newton descriptions`,
    `fixed point descriptions` (the new row's description, Steps' text), `newton working` (Start as in the question row,
    the general-step rows).

## NOT VERIFIED
- Emulator: Casio's Graph Solve ∫dx > Root / Mixed with + off were not driven in the emulator this time. They are unchanged by
  construction (`area_parts` returns 0 and SHIFT is not a start key without `os_extras`), and gt4test (those screens against
  the real-OS frames) is at baseline.
- Whether SHIFT opens the bound entry on the real OS (+ off keeps the old rule).
- The marks "after" are my reading of the official mark scheme, not a re-mark by the paper tester.
- Not run on the calculator (no device touched).

## Left
- Graph&Table draws trig graphs in the angle setting while ∫dx works in radians (UX7): in Deg the shaded graph of 4x sin 2x is
  the degree curve; the area rows are the radian answer.
- ∫ template area row only when the ∫ is alone on the line and the CAS finds F exactly (no numeric fallback); Graph Solve gives
  decimals only (no exact π/2, 4π there).
- Graph Solve ∫dx Intersection (area between two curves that cross) is not split; more than 2 crossings: total only.
- Fixed-Point shows g in its own term order (1/xₙ+2 for 2+1/x); g is not derived from f (no "show the rearrangement" of f=0).
- The Start as choice is not saved across restarts (no field of these forms is).
