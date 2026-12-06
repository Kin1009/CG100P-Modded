# REPORT nov0fix1: printed notation in CG+ fields (6 Dec 2026, 09:40-10:05)

Critique nov0 (AQA 7357/1 June 2024, 6/48): typing the question as printed into CG+ setup fields lost 14 marks and gave
one WRONG answer. All six items of the brief are done and replayed from HOME by `tests/nov0fix1test.py` (37/37).
Inbox: `~/dev/cg100/inbox-nov0fix1.md` did not exist at any check (start, before the suites, before the commit): no notes acted on.

## What changed

### One mechanism: `cgos/src/printed.c` (new), only in CG+ forms
`field_printed` is set only while a CG+ form's field is typed (x_eqx.c `enter`, x_formula.c `enter`). Casio's
Calculate line, Equation > Solver, its coefficient cells and the Statistics cells never set it, so they keep Casio's keys
and brackets, + on or off (tested).
- **A function's own bracket left open closes** before the next top-level +, − (binary only: `sin(−x`, `2×−x` are left
  alone), =, <, >, ≤, ≥, before the next function name (`sin 2θ cosec θ` = sin(2θ)cosec(θ); `sin cos x` stays nested),
  or at the end. A plain `(` left open closes at the end. Brackets the student closed are never moved.
- **When the field is left (EXE)** it is rewritten with those brackets, so the student sees what was read
  (`cos(4θ)+2sin(3θ)−tan(2θ)`, `sin²(x)=1`). Execute applies the same to any stored field.
- **SIN (COS, TAN, or cosec/sec/cot typed from the search) then x² or ^** gives sin² (printed "sin² x"): the field draws
  `sin²x` while typing and `sin²(x)` once left. `m2_to_ascii` reads `sin^(2)(A)` as `(sin(A))^(2)`.
- Trailing open brackets are never an ERROR any more: they are closed before the form builds its command, which is what
  broke Fixed-Point's `3−3/2 ln(x` (the open `ln(` swallowed the command's commas).

### Trig Solve: never "No Solution" for what it cannot solve (cas_trig.c, cas_cmd.c)
- sin, cos or tan of something not linear in the letter (sin x²): **Math ERROR "Can't solve: sin of x²"** (its roots are
  √(90+360k): 360 of them in 0..360°, the scan cannot list them). Calculate's trigsolve( says the same.
- A relation inside a function (`trigsolve(sin(x=1)` typed in Calculate): Syntax ERROR, not No Solution.
- The form's error filter (reasons with ':' became "Check each field") lets "Can't solve: ..." through.

### Small Angles in θ (x_eqx.c)
The form sent `smallangle(f,x)`; it now sends `smallangle(f)`, so the CAS works in the letter typed (θ, x, or the first
letter present) and answers in it: y≈−8θ²+4θ+1, Working "Small angles: sin(3θ) ≈ 3θ, cos(4θ) ≈ 1−(4θ)²/2, tan(2θ) ≈ 2θ".

### cosec, sec, cot (catalog.c, eval.c, x_eqx.c)
- The search's hint entries "cosec x = 1÷sin x", "sec x = 1÷cos x", "cot x = 1÷tan x" are gone. In their place
  `cosec()  1÷sin x`, `sec()  1÷cos x`, `cot()  1÷tan x`, which type `cosec(` (`sec(`, `cot(`), in Calculate and now
  also inside a field (fields used to show only commands, so "cosec" was No Match there).
- The CAS already read cosec/sec/cot; Calculate's evaluator now does too (cosec(30)=2, sec(60)=2, cot(45)=1; 1/0 is a
  Math ERROR). They can only be typed with + on (the search), so + off is untouched.
- Show That's Start line is drawn as typed when it holds cosec/sec/cot (`sin(2θ)cosec(θ)+cos(2θ)sec(θ)`), not the CAS's
  1/sin form.

### Equations as printed in Sign Change and Newton-Raphson (cas_cmd.c, x_eqx.c)
L=R is taken as f(x)=L−R, shown as the first result line (the mark scheme's M1): `f(x)= x³−e^(−2x+6)`, f(0)=−403.4287935,
f(4)=63.86466472, "a root lies in 0<x<4". Newton-Raphson: `f(x)=` row, then x₁.. (1.977357764). signchange( and newton(
typed in Calculate: the same, with `f(x)=` as the Working's first line (was "Math ERROR f has no value at a or b").

### Recursion uₙ (recur.c)
ALPHA U ALPHA N still types U×N (rule 5). Under a Table with an ERROR cell whose formula holds U and N, one line:
**`uₙ: CATALOG > Recursion`** (+ on only). Not shown when the formula uses uₙ.

### Small-font fractions in CG+ setup fields (math2d.c, x_eqx.c)
A field drawn wholly small (a fraction in it) put its own line at the denominator's height (Casio's exponent rule, measured
with 8^(2/3)), so `3−3/2 ln(x)` read as 3/(3−2 ln(x)) and `−1/4` as 1/(−4). In CG+ setup fields only (flag
`m2_small_mid`, set by x_eqx.c while measuring/drawing those rows), the bar now sits at the middle of the line. Casio's own
small results (Calculate's, the Solver's) and exponents keep the measured rule.

### Test tool
`cgos/sim`: `SIM_FIELDLOG=1` logs every expression drawn in a colour (setup fields) as `FIELD x y text`, so a test can
check how a field is drawn after it is left.

## Key by key (novice paths, from HOME, + on, Degree)
| Question | Keys | Now |
|---|---|---|
| Q5 sin²x=1 | `2 DOWN DOWN DOWN EXE SIN SQUARE XTT SHIFT LPAR 1 EXE EXE EXE EXE` | field `sin²(x)=1`; Every root in 0≤x≤360°: x=90°, x=270° |
| Q5 as "sin x²" | `... SIN XTT SQUARE SHIFT LPAR 1 EXE EXE EXE EXE` | Math ERROR "Can't solve: sin of x²" (was No Solution, WRONG) |
| Q9a | `1 SHIFT CATALOG MUL 7 XTT RPAR RPAR EXE COS 4 SHIFT 2 PLUS 2 SIN 3 SHIFT 2 MINUS TAN 2 SHIFT 2 EXE EXE` | field `cos(4θ)+2sin(3θ)−tan(2θ)`; y≈−8θ²+4θ+1; TOOLS 1: Small angles / Substitute / Expand lines |
| Q14c(i) | `2 DOWN×6 EXE 3 3 MINUS 3 FRAC 2 RIGHT SHIFT EXP XTT EXE 4 EXE EXE EXE EXE` | x₂=0.9205584583, x₃=3.12416216, x₄=1.291250792 (was Argument ERROR) |
| Q15a | `1 SHIFT CATALOG MUL SIN 9 3 EXE`, Start: `SIN 2 SHIFT 2` + cosec `SHIFT CATALOG SQRT 9 MUL SQUARE SQRT EXE` + `SHIFT 2 PLUS COS 2 SHIFT 2` + sec `SHIFT CATALOG MUL SQUARE SQRT EXE` + `SHIFT 2 EXE`; Target: `4 COS SHIFT 2 MINUS` + sec + `SHIFT 2 EXE EXE` | Shown; Start: sin(2θ)cosec(θ)+cos(2θ)sec(θ); Compound and double angles: 3cosθ − sin²θ/cosθ; Use sin²=1−cos²: (4cos²θ−1)/cosθ; Expand: 4cosθ − 1/cosθ; As required |
| Q14a | `2 DOWN×6 EXE 1 XTT POW 3 RIGHT SHIFT LPAR EXP 6 MINUS 2 XTT RIGHT EXE 0 EXE 4 EXE EXE` | f(x)=x³−e^(−2x+6), f(0)=−403.4287935, f(4)=63.86466472, Sign change and f continuous: a root lies in 0<x<4 |
| Q12a | `critiques/nov0/q12a.keys` first path | 3, ERROR, ERROR, ERROR and the line `uₙ: CATALOG > Recursion` |

The search keys for cosec/sec are as short as the novice's: COSEC (5 letters) gives `cosec()` first; SEC gives `sec()` first.

## Tests
- New `tests/nov0fix1test.py` **37/37**, added to baseline.txt: each novice path above (answer + method lines), how the
  fields are drawn after EXE (FIELD log), sin²x while typing, cos²x=¼ (60, 120, 240, 300), the wrong-answer guard
  (sin x² as printed and sin(x²) closed: never No Solution), trigsolve(sin(x=1) Syntax ERROR, the plain cases with brackets
  typed (sin(x)²=1; cos(4θ)+... closed; Q14c closed; Q9a in x), search COSEC/SEC in a field, cosec/sec/cot in Calculate,
  Newton L=R, signchange( Working, Q12a with and without the line, and Casio's own lines with + on and + off
  (SIM_VANILLA=1): Calculate `sin(30+60` = 1 and `SIN x² 30` as Casio's sin((30)²); Solver `SIN x²` stays Casio's and
  `2(x+1=8` keeps its open bracket.
- `tests/run.sh`: **ALL AT BASELINE** (every suite, puttest 20/20 with the built CGOS.g3a; without it 19/19 on main too).
- Reference frames re-recorded, each proved by replaying every call of the four suites on a main build and on this branch
  (/tmp/nf_main, last-screen text compared): exactly 10 screens differ, all intended:
  - tpl1 "trig syntax error": the field now reads `sin(x)=` (drawn with the bracket read); still Syntax ERROR.
  - perf2 "trig solve fraction stored" (and tpl1's same keys), homes3 "solve it: First Order filled in" (−N/20),
    pfix4 "Q13c Cartesian setup" (For T from=−1/4): the small-font fraction's bar at the line's middle (y 67→54,
    115→102); −1/4 no longer reads as 1 over −4.
  - pfix4 search COT / COT EXE / SEC / TANGENT: the new entries (`cot()  1÷tan x`, EXE types `cot(`).
  pfix4's three COT/SEC cases rewritten to check the new entries and that the old hint text is gone (same count, 106).
- Calculator build: `./build.sh cgos` 0 errors, CGOS.g3a 1,359,640 B.

## NOT VERIFIED
- Nothing was run on the real calculator (sim only; no device needed for input reading). DEVICE-TODO: none added.
- The centred small fraction in setup fields is a CG+ screen (no OS reference); Casio's own small results are unchanged.
- Q15a's Working gives "Compound and double angles:" then 3cosθ − sin²θ/cosθ; it does not print the identities
  sin 2θ = 2 sinθ cosθ and cos 2θ = 2cos²θ − 1 as separate lines (the brief allowed the compound/double angle line).

## Left
- Q15a: the two identity lines themselves (sin 2θ = 2 sin θ cos θ, cos 2θ = 2cos²θ − 1) in Show That's Working.
- Small Angles in θ still prints Calculate's note "Calculus: x in radians" (UX7) under the answer: it names x.
- Trig Solve with a non-linear angle (sin x²) is refused plainly, not solved (not on the AQA spec).
- The Working's small-font fractions (TOOLS > Show Working, result rows) still use the exponent rule; only setup fields changed.
- Q9a's Working is still behind TOOLS 1 (nov0fix3's job).

## Rules
Rule 5 held: the Recursion fix is a line under Casio's table, not a change to ALPHA U. Printed notation is a CG+ field
behaviour only; Casio's Calculate line and Solver keep their open brackets exactly (tested + on and off).
