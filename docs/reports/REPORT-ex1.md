# REPORT ex1: exact e and ln from the integral and derivative templates

Job (Sayer, 4 Dec, on the real calculator): "exact ln and e doesn't always work: with an integral it gave a rational
number instead of e^2". Branch ex1, from main 62ddbc2. No inbox notes arrived (~/dev/cg100/inbox-ex1.md was missing
at every check).

## What was wrong
- Casio's integral template (CATALOG > Function Analysis > ∫), d/dx and d²/dx² at a point are worked numerically
  by the evaluator (eval.c). With + on, the answer stayed Casio's decimal: ∫₀² eˣ dx = 6.389056099, ∫₁⁴ 1/x dx =
  1.386294361, ∫₀¹ e^(2x) dx = 3.194528049, d/dx e^(2x) at 1 = 14.7781122, even though TOOLS > Show Working on the
  same line already showed the exact F(b)-F(a) = -1+e². The setting Exact ln and e could not help, because its CAS
  parser does not read the template. "A rational number instead of e²" is most likely this terminating decimal.
- Behind the decimal was a fraction fit that guessed. The evaluator turned a calculus result into p/q whenever p/q
  was within 1e-9 × |value| for any q up to 10000. Above about 5 that window almost always holds some fraction:
  e³-1 = 19.0855369 is 83003/4349 to that tolerance, (e⁴-1)/2 is 52151/1946, and (e¹²-1)/4 is 6632217/163. In
  192 template integrals and derivatives I replayed on main's simulator, none came out as a fraction, because the
  numeric error pushed each one just outside the window. The calculator's own numbers can land on the other side;
  I could not test that on the real calculator. d²/dx² at a point (fn_solve.c) fits fractions and surds the same way.
- Search "area" listed parea() (Parametric Area) first, because "area" sits inside its name. A novice with "find
  the area under y = eˣ" picked the wrong tool. integrate() came second.

## What changed
- `calc.c exact_calc` (+ on): a Calculate line holding the ∫ template, d/dx or d²/dx² at a point (alone or inside a
  bigger line, e.g. 2∫₀¹eˣdx+1) with no other letters is worked exactly by the CAS. Each integral goes through
  cas_defint and each derivative through cas_diff then the point, in radians as the evaluator does (UX7). The line
  is then put back together and simplified. This result replaces the evaluator's number only when it is a number
  with no decimal, no letter and no sin/cos/tan left, and its value agrees with the evaluator's to 1e-6. So a
  fraction appears only when the CAS itself says the value is rational. FORMAT toggles to the decimal of the exact
  value (∫₀¹ 1/√x gives 2, not the OS's 1.999999995) and back. The area line ("Area (crosses at ...)") follows
  FORMAT as before (PFIX3). This reverses PFIX3/PFIX4's "Casio's value stays the answer" for + on, on purpose: the
  brief puts the CAS answer first.
- `eval.c`: with + on, ∫ and d/dx results are never fitted to a fraction (exact_calc supplies the exact form).
  With + off (plain Casio), the fit is tight: within 1e-10 × |v|, q ≤ 1000, |p| ≤ 10⁶. ∫₀¹x²dx = 1/3 and
  ∫₀⁴√x dx = 16/3 still come out as fractions; e³-1 and the others above no longer could. The fraction fit behind
  the default FORMAT toggle (0.1+0.2 → 3/10) now needs 1e-13. That change is defensive only: I found no route that
  reaches it with an e or ln decimal.
- `fn_solve.c` d²/dx²: with + on no fit (exact_calc does it). + off unchanged.
- `catalog.c` search: a small table puts the tool for a question's word first. Typing "are" or "area" lists
  integrate() before parea(). Only + on items are touched (an item hidden by + off stays hidden).

## Key by key (what a student presses)
From HOME, Degree (a fresh CG100+), + on:
- The template: 1 (Calculate), CATALOG, 2 (Function Analysis), 3 (∫), the eˣ key, x, RIGHT RIGHT, 0, RIGHT, 2,
  EXE gives **-1+e²**. FORMAT gives 6.389056099 and FORMAT again gives -1+e². TOOLS 5 (Show Working) shows
  Standard integral, F(x)=eˣ, F(b)-F(a)=-1+e².
  - ∫₁ᵉ 1/x dx = **1**; ∫₁⁴ 1/x dx = **2ln(2)**; ∫₀¹ e^(2x) dx = **(-1+e²)/2**; ∫₁³ 2/x dx = **2ln(3)** (= ln 9);
    ∫ from ln2 to ln5 of eˣ = **3**; ∫₀² e^(2x) dx = **(-1+e⁴)/2**; ∫₁² x ln x dx = **(-3+8ln(2))/4**;
    ∫₀^(π/3) sin x dx = **1/2** with "Calculus: x in radians"; ∫₀¹ e^(x²) dx = 1.462651746 (no closed form: decimal).
- d/dx: CATALOG, 2, 1, e^(2x), RIGHT, 1, EXE gives **2e²** (the tangent row as before); x eˣ at 1 = **2e**;
  x² ln x at e = **3e**; eˣ at ln3 = **3**.
- d²/dx²: CATALOG, 2, 2: ln x at 2 = **-1/4**; e^(2x) at 1 = **4e²**.
- Search: SHIFT CATALOG, A R E A gives integrate() first. EXE opens "integrate( function, if you like:
  variable, from, to)". eˣ , ln 2 ) , ln 5 ) EXE gives 3. "integral" also lists integrate() first, as before.
- Equations with e and ln (EXE solves) were already exact: ln(2x+1)=3 gives {(-1+e³)/2}; eˣ=7 gives {ln(7)};
  3e^(2x)-4=0 gives {ln(4/3)/2}. They are now tested.
- + off: Casio's decimals as before (∫₀² e^(2x) dx = 26.79907502), and fractions only where truly rational.

## Tests
- New `tests/ex1test.py`: **57 of 57** (added to baseline.txt). The same suite on main's simulator: 38 of 57 (19
  fail: every exact template case, the derivatives, search "area", and FORMAT back to exact).
- `tests/run.sh`: **ALL AT BASELINE**, 48 suites including ex1test (calctest 1864/2015, simtest 267/273 and
  evaltest 20067/20076 unchanged).
- Calculator build: `./build.sh cgos`: 0 errors, CGOS.g3a 1357312 bytes.
- Reference frames re-recorded (each viewed before and after; the only change is the answer turning exact):
  - ux2 `ux3-integral-ln` (+ on, Rad): ∫₁³ x ln x dx: 2.943755299 → (-4+9ln(3))/2.
  - ux7 `int-deg`, `int-rad`: ∫₀^(π/2) x sin 4x dx: decimal → -π/8. The note and the area line are unchanged.
  - pfix3 `Q14 integral template` (area line, rad, FORMAT twice): -6.283185307 → -2π. The area line is unchanged.
  - pfix3test.py: Q14 "typed the paper's way" searched AREA then pressed DOWN to reach integrate(). integrate() is
    now first, so the route is SHIFT CATALOG AREA EXE, one key fewer. The case count is unchanged (72).
- puttest showed 19/20 before the calculator build and 20/20 after: its last case needs CGOS.g3a.

## NOT VERIFIED
- Nothing was run on the real calculator. The emulator has no CAS, so this rests on the simulator, which builds
  the same calc.c / eval.c / cas*.c. Device check (DEVICE-TODO): ∫₀² eˣ dx from CATALOG 2 3 shows -1+e², and
  FORMAT gives 6.389056099.
- I could not reproduce the exact "rational number" Sayer saw. The tightened + off fit and the + on CAS-first path
  cover both possible readings: a terminating decimal, or a fitted fraction.
- Speed on the calculator: exact_calc runs one CAS pass per calculus call on EXE. In the simulator it is quick,
  and the CAS already ran on that line for the Working (integ_area), but I did not time it on the device.

## Left
- Graph&Table G-Solve ∫dx and dy/dx, and Equation > Solver, still give Casio's decimals. I did not check them
  for an exact route.
- A calculus line with a stored letter (A, B ...) or Ans stays numeric (a decimal with + on, no fit).
- ∫₁³ 2/x dx shows 2ln(3), not ln 9. Both earn the mark, but a question that asks for ln k needs logcombine.
- PFIX3's area line in decimals (FORMAT on Q14) is wider than the screen and loses its start. This was already
  true before this job (looks).
- The novice route to Casio's ∫ template is CATALOG > Function Analysis. A student searching "area" or
  "integral" gets integrate(), which gives the same exact answer and Working.

## Rules trial
Rule 2 (one obvious way) and rule 1 (question words) worked here: the "area" fix is one line in a table, and the
template and the search route now give the same exact answer. No rule made things worse.
