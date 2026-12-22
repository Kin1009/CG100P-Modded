# REPORT-ux3: no wrong answers, honest errors (crit1 finding 1)

Branch ux3 (from main 78f4dc8), worktree ~/dev/cg100-addins-ux3. All 8 items of brief-ux3 done, in the order 1, 2, 5, 3, 7, 4, 6, 8.
Before/after screens (left = main, right = ux3): `~/dev/cg100/ux3/*.png`.

## What changed, item by item

### 1. Casio's ∫ template: Math ERROR on ln (vanilla regression) — `src/eval.c`
- **Cause:** ∫, d/dx and Σ "skipped" their first argument by working it out once with x's stored value (0), so ln 0 or 1/0 gave
  Math ERROR before the integral ever started. Also the Simpson rule worked out f at both ends (ln 0 at ∫₀¹ ln x).
- **Fix:** `skip_fn()` drops a Math/Non-Real error raised while skipping (a Syntax ERROR still stands) and skips the text to
  the comma; ∫ is now adaptive Gauss-Kronrod (G7/K15, as Casio's: the ends are never worked out; budget of 400 splits).
- **Keys:** `1 CATALOG 2 3 XTT SHIFT EXP XTT RPAR RIGHT 1 RIGHT 3 EXE` (also SIM_VANILLA=1). Before: Math ERROR. After: **2.943755299**
  (the real OS's value, critique1/emu-int.png). Screen: `1-integral-ln-vanilla.png`.
- Checked on the emulator 1 Dec: ∫₀¹√(1−x²) = 0.7853981634 (main gave 0.7853981633: Simpson stopped short), ∫₀¹ ln x = −1,
  ∫₀¹ x ln x = −0.25, ∫₀¹ 1÷√x = 1.999999995, ∫₁² 1÷x² = ½, ∫₀¹ √x = 0.6666666667. ux3 matches the first three.
- **Test:** fntest +18 cases (ln, e^, √, 1/x, tan, sec, ln sin, sin⁻¹, ranges touching the domain edge; d/dx and Σ of ln and 1/x);
  values from the emulator or mpmath-exact forms. fntest 1852 → **1870**; ux2test frame `ux3-integral-ln`.

### 2. Trig roots where the equation is undefined — `src/cas_trig.c` (+ `cas_tools.c`, `cas_alg.c`)
- **Cause:** a float test: sin 360° = −2.4e−16, so sin2x/sinx came out as 2 there and 360 "solved" the equation.
- **Fix:** `cas_undefined_at(f, x, root)`: every root of trigsolve, solve (cas_solve_more) and the sign-change solver is put back
  into the equation AS TYPED; each bottom of a fraction, tan's cos, ln's argument and each even root's argument is worked out
  **exactly** (cas_simplify of the substitution; degrees turned into radians inside), with a 1e−9 test only for decimal roots.
  1/tan u is treated as cot u (0, not undefined, where cos u = 0). A rejected root goes in the Working:
  "Rejected (undefined): x=360" / "There a bottom is 0: sin(x)=0" (also "There tan is undefined: cos(x)=0", "There ln of 0 or a
  negative: …", "There a square root of a negative: …"). The kernel-value search skips tan at its asymptote (1/tan x = 0 gave
  π + tan⁻¹(5443746451065123)).
- **Keys (Degree):** `SIN 2 XTT RPAR DIV SIN XTT RPAR PLUS COS 2 XTT RPAR DIV COS XTT RPAR SHIFT LPAR 3 EXE`.
  Before {104.4775122, 255.5224878, **360**}; after {104.4775122, 255.5224878}. Rad: 2π dropped the same way. Screen `2-trig-deg.png`.
- **Tests:** trigtest +7 equations × (Rad, Deg) = 48 → **62** (sec/cosec/tan/cot at range ends: tan x/sin x = 1 → none,
  tan x cos x = 1 → none, sin x/(1−cos x) = 0 → {180}, cos x/sin x = 0, 1/tan x = 0 → {90, 270}, 1/cos x + 1 = 0); cqtest cases.
  The old 48 lines are unchanged. cqsweep's SymPy checker had the same float blind spot (it called 360 a missing root): it now
  makes a scanned root exact (nsimplify with π) and drops it when the equation has no value there.

### 5. binomtest's tail — `src/cas_cmd.c`, `tools/mkcatalog.py` (hint)
- **Tail numbers are now Statistics > Binomial Test's p row: 1 p≠p0, 2 p<p0, 3 p>p0.** Without a tail, the side is taken from x
  against np0 and the first Working line says so: "x = 21 > np = 17.5: testing H1: p>0.7" (x = np: two-tailed).
- **Keys:** `binomtest(21,25,0.7,0.025)`. Before: p=0.96676, CR: X≤12 (a silent lower-tail test). After: **p=0.090472, CR: X≥23**,
  the same as the Statistics form (Prob 0.0905, CR X≥23).
- Hint: "tail: 1 ≠ 2 < 3 > as Statistics; none: from x". Errors name the bad value ("x must be a whole number from 0 to n",
  "Tail: 1 for p≠, 2 for p<, 3 for p>", ...) instead of the usage line.
- **CHANGED MEANING — old lines with a tail now test another side:**
  | typed | before ux3 | after ux3 |
  |---|---|---|
  | binomtest(x,n,p,a,1) | H1: p < p0 | H1: p ≠ p0 |
  | binomtest(x,n,p,a,2) | H1: p > p0 | H1: p < p0 |
  | binomtest(x,n,p,a,3) | H1: p ≠ p0 | H1: p > p0 |
  | binomtest(x,n,p,a) | H1: p < p0 always | the side of x against np0 |
  No suite or saved data used a tail (grep: only uxtest's argument-count case). A history line saved on the calculator with a tail
  will give the other test when re-run.
- **Tests:** cqtest cases (no tail both sides, x = np, tails 1 and 3, tail 4 refused).

### 3. statpts on e^u/xⁿ — `src/cas_tools.c`, `src/cas_ineq.c`, `src/cas_alg.c`
- **Cause:** after e^x was divided out, dy/dx = 0 became x² − x = 0, and the root x = 0 (from the cancelled xⁿ) was worked out in f:
  division by zero → "Math ERROR (for example a division by zero)".
- **Fix:** roots where f is undefined are dropped (`cas_undefined_at`, with the reason in the Working). The sign table:
  pieces outside the domain are left out (ln x/x no longer lists "Fails: x<0"); e^±1000 under/overflowing no longer gives fake
  critical values (x ≈ −1490 …) or a refused piece: sample values that are exactly 0 or NaN inside a piece are ignored, and the
  numerator's never-zero factors (e^u, numbers) are dropped before its roots are found; the sign-change solver ignores runs of
  exact zeros (e^x underflow).
- **Keys:** `statpts(e^(3x-5)/x^(2))` (AQA 7357/1 Jun19). Before: Math ERROR. After: **{{2/3, 9/(4e³)}}**, minimum, increasing
  x<0 and x>2/3, decreasing 0<x<2/3. `statpts(e^(x)/x)` → {{1, e}}. `statpts(ln(x)/x)`: table from 0.
- Side effect, better: `statpts(x*e^(x))` used to list 25 fake critical values near −1490 in its Working (it was in the golden
  file); `statpts(x^(2)e^(~x))` now has its Decreasing line.
- **Tests:** cqtest (SymPy-checked; the checker now confirms a scanned stationary point with Newton before calling it missing).

### 7. Honest errors — `src/cas_cmd.c`, `src/cas.c`, `src/cas.h`
- The catch-all "The expression has no value (for example a division by zero)" is gone. A cause is given only when it is known:
  `cas_why` is set where the CAS meets 1/0, 0⁰, ln of 0 or less, tan where cos = 0, and it is shown only when that happened while
  reading what was typed ("It divides by 0" for `expand(1/0)`). Otherwise the message says what failed and the other route:
  - solve / EXE on an equation: "Can't solve this exactly: / Equation > Solver gives a decimal"
  - with i in Real mode: "It has i: set Complex Mode / to a+bi in SETTINGS, then EXE" (critique1/t13-c-eq.png)
  - integrate: "No exact integral. A decimal: / CATALOG > Function Analysis > ∫"
  - statpts: "Can't solve dy/dx=0 exactly: / Graph Solve finds turning points"; dsolve: "Can't solve this differential / equation exactly"
  - zsolve when Z was used: "zsolve does z and z* equations. / For z to a power = w: EXE, a+bi" (the old "Use Z for z" only
    when there is no Z or W; critique1/t13-k-zsrun.png); anything else: "Can't work this out exactly".
- **A wrong answer found on the way:** `solve(x^(x)=4)` said **No Solution** (x = 2). Now "No Solution" is only given when a
  sign-change search over x from about −1500 to 1500 also finds nothing; here: {2} "Found by a sign change search, then checked exactly".
- eval.c's own reasons were read: none guesses (they name the operation that failed).
- **Tests:** cqtest now runs with SIM_REASON, so every ERROR line in its golden file carries its reason; ux2test frame `ux3-reason-has-i`.

### 4. dsolve: the integrating factor lost |U| — `src/cas_ode.c`
- **Fix:** k ln|g| → gᵏ takes g's sign from the condition point x0 (else x = 0): ln|x²−4| at x0 = 0 gives (4−x²)ᵏ, real there.
  With a condition, the answer is written as one fraction over the integrating factor when that is a root (else the shorter of
  the expanded and the simplified forms).
- **Keys:** `dsolve((1+xY)/(4-x^(2)),0,1)` (OCR Y420 Jun22 Q12). Before: Math ERROR "Not separable or linear in Y" (IF √(x²−4)).
  After: **Y = (sin⁻¹(x/2)+2)/√(4−x²)**, IF √(4−x²) in the Working.
- **Tests:** odetest 26 → **35**: the OCR question plus 8 first-order linear DEs of the A-level kinds ((1+x²)y'+2xy=1,
  xy'+2y=x² with and without y(1)=1, xy'+y=1, y'+y tan x=cos x with y(0)=2, an IF of √(1−x²), (x−3)⁻², x³); every explicit
  answer checked by SymPy (dY/dx − f = 0). PAPER-COVERAGE.md has no first-order linear DE beyond PG14/PG45's references
  (y420 nov20 Q16b names an integrating factor without the equation), so the rest are standard forms, not paper items.

### 6. Complex roots — `src/cas_tools.c` (cas_csolve, cas_complex_count), `src/cas_cmd.c`, `src/calc.c`
- **a+bi mode** (SETTINGS 2 2): EXE on an equation / solve( of
  - zⁿ = w (n ≥ 3, or w with i; any complex w): de Moivre. Working: "Write it as x³=8i", "Modulus |w|= 8", "Argument arg w= π/2",
    "Each root has modulus 2", "Arguments (arg w + 2πk)/n: {π/6, 5π/6, −π/2}", one "Root:" line each. A root is exact a+bi when its
    angle is a multiple of π/6 or π/4 and its modulus a surd; otherwise a decimal a+bi with a "Root (modulus, argument):" line.
    Arguments are written between −π and π, in degrees in Degree mode.
  - polynomials with complex coefficients up to degree 4: every root by Durand-Kerner, then exact where p/q or ±√(p/q) parts fit
    AND the root makes the polynomial exactly 0 ("Every root found numerically, then checked exactly"), else decimals.
- **Keys:** `SETTINGS 2 2 BACK XTT POW 3 RIGHT SHIFT LPAR 8 SHIFT 9 EXE` (OCR Y420 Jun22 Q11b). Before: Math ERROR "(for example a
  division by zero)". After: **{i+√3, i−√3, −2i}**. Screen `6-z3-8i-abi.png`.
- **Real mode** (extras only): when an EXE-solve / solve( of a polynomial (real coefficients, degree 2-12) leaves complex roots
  out, one line under the result: **"+2 complex roots (Complex Mode: a+bi)"** (entry_t.note, small menu font, right-aligned;
  not saved with the history). Keys: `XTT POW 3 RIGHT SHIFT LPAR 8 EXE` → {2} + the line. Screen `6-x3-8-real.png`.
  Not shown for non-polynomials (e^x+e^−x=1 has infinitely many complex solutions).
- `SIM_ABI=1` sets a+bi for `sim --cas`; cqtest takes an "abi: " prefix and checks every complex root with SymPy (each root makes
  lhs−rhs 0 to 1e−7, and as many roots as the degree).
- **Tests:** cqtest 11 abi cases (z³=8i, z³=1+i, z⁴=−16, z²=2i, z⁶=−64, z⁵=1, z³=8, three complex polynomials incl. a double root)
  + Real-mode notes; ux2test frames `ux3-complex-note`, `ux3-complex-abi`.

### 8. SHIFT EXE on an equation line — `src/calc.c`, `src/cas_cmd.c`
- **The real OS shows 0 too** (emulator 1 Dec, `5^(x−2)=71570` SHIFT EXE; frame added as `tests/ux2_ref/ux3-shiftexe.png`): an
  equation line is a relation there (cplxtest notes EXE gives 0/1). Vanilla CG100+ already gave the same 0 and still does.
- With extras on, CG100+ showed 0 for a different reason: SHIFT EXE ran the EXE-solve, then replaced the symbolic answer with
  h->val (not its value). Now SHIFT EXE after a symbolic answer shows its numbers as decimals (`cas_line_decimal`): **{8.945549862}**.
  Letters and non-real parts stay as they are.
- **Keys:** `5 POW XTT MINUS 2 RIGHT SHIFT LPAR 7 1 5 7 0 SHIFT EXE`. Screens `8-shift-exe.png` (extras) and
  `8-shift-exe-vanilla.png` (unchanged 0).
- **Tests:** ux2test: the real-OS frame (vanilla; the result row is compared: the typed line is 1 px apart after the exponent, a
  math2d difference outside this brief) and the extras frame `ux3-shiftexe-equation`. ux2test 128 → **134**.

## Test counts
| suite | before | after |
|---|---|---|
| run.sh | ALL AT BASELINE | **ALL AT BASELINE**; baseline raised: fntest 1852 → 1870, cqtest 367 → 397, ux2test 128 → 134 |
| castest | 3000/3000 | 3000/3000 |
| inttest | 84/84 | 84/84 |
| trigtest | 48/48 | **62/62** |
| odetest | 26/26 | **35/35** |
| ineqtest, pftest, rformtest, sertest, simulttest, bintest | 33, 12, 8, 12, 12, 9 | same |
| tooltest | 340/340 | 340/340 |
| formtest | 255/255 + 402/402 | same |
| fbtest | 130/130 | 130/130 |
| binomcheck (run from cgos/) | 400/400 | 400/400 |
| numineqvals_test, recurvalues | 6744, 2411 | same |
| costtest | — | 470 keys, **0 slower**; --check 502 of 502 frames the same |
Not run (numpy missing in both pythons on the TR, before and after): eqroots_test.py, stat2math_test.py.

## CGOS.g3a
Before (main 78f4dc8): **1,054,508 B**. After: **1,066,812 B** (+12,304). Build clean: no " error"; the same 3 warnings as main
(cas_trig.c 'a'/'b' maybe-uninitialized, popup.c unused blit). No star in a printf format, no float printf (binomtest's np is
written with ev_num_text).

## NOT VERIFIED
- Nothing was run on the calculator (brief: no calculator, no USB). Speed of the new ∫ on the device: worst cases (endpoint
  singularities such as ∫₀¹ 1÷√x) take about 1800 evaluations of f, Simpson took up to 2¹⁸; not timed on the calc.
- Casio's exact ∫ numbers at singular ends are not reproduced: the real OS gives ∫₀¹ 1÷√x = 1.999999995, ux3 gives 2 (true value);
  ∫₀¹ x ln x: the OS shows −0.25, ux3 shows −¼; ∫₀¹ √x: the OS 0.6666666667, ux3 ⅔ (the rationalise rule was already looser than
  Casio's before ux3).
- The note line under a result was checked in the simulator only (font, position, scrolling with many lines).
- Complex Mode r∠θ (ev_complex 2) is not given the new route (only a+bi); EXE-solve in r∠θ mode behaves as before.
- Degree-mode arguments in the complex Working were checked by eye only.

## Left / for later briefs
- Forms (ux4): complex roots show as i+√3 (the CAS puts i first), the trig Rad answer is still π−sin⁻¹(√15/4), linear DE answers
  without a condition stay expanded, ∫ results rationalise more than Casio does.
- solve's safety net searches x in about ±1500 only; a trig equation the exact route misses would list roots outside one turn.
- Formula Solver's "No Solution" with no reason (x_formula.c) is ux5's; the binomtest/dsolve hint wording beyond the tail is ux6's.
- statpts "Rejected (undefined): x=0" is shown for the cancelled xⁿ factor; a student would cancel it silently — ux4 may restyle.
