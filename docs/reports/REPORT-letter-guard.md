# REPORT letter-guard: a letter where a number is wanted

Branch letter-guard, from main d418fde3. Nothing was flashed, pushed or merged.

## The bug

A letter the question leaves in (k, a, μ, M) went into a number field and was read as the variable's value: 0 when
nothing was stored, or an old stored value. The answer said neither.

lettertest types one letter into each number field of every setup form. On main, by board (each field is tried
with the letter never stored, then stored):

| | AQA | Edexcel |
|---|---|---|
| Forms tried | 81 | 83 |
| Forms with a wrong or silent answer | **38** | **39** |
| Letter read as 0 | 162 | 163 |
| Stored value used silently | 227 | 230 |
| Wrong another way ("u2=?", "Estimate= ?", a part left out) | 13 | 13 |
| Refused, many of them with a reason that is not true | 213 | 237 |

The same 38 forms were wrong on both boards; Edexcel has one more (Normal Approximation). They are:

- **Mechanics:** Constant Acceleration, Forces on a Slope, Moments, Projectiles, Variable Acceleration (At t),
  Forces as Vectors: F=ma.
- **Statistics:** Binomial Distribution, Normal Distribution, Binomial, Normal and Correlation Hypothesis Tests.
- **Vectors:** Angle Between Vectors, Lines Meet?, Plane Through 3 Points, Point to Line Distance, Triangle From
  Vectors, Magnitude, Distance AB, Divide AB in m:n, Parallelogram.
- **Calculus and numerical methods:** Sign Change, Newton-Raphson, Fixed-Point Iteration, Trapezium Rule, Root,
  By Substitution, By Parts, Match a Form, Mean Value, RMS Value (their limits).
- **Pure:** Through 3 Points (circle), Triangle, Arc and Sector, Sequence, Partial Fractions, Binomial Expansion,
  Linearise a Model, Parametric to Cartesian (its range of t).

Outside the number fields, on both boards: FMin and FMax with a letter; the Unit Circle and Sampling popups; and false
reasons for a letter in f(x) ("undefined between the limits", "f has no value at a or b", "No Solution" for
2sin x=K, "No point at this t").

## What it does now

- **Nothing stored:** "Math ERROR / Type a number here, not a letter", with the cursor on that field.
- **Something stored:** it is used, and "K=0.2 (stored)" is the first line of the Result and of the Working.
- **Tools that carry letters exactly** still do.
- **A letter in f(x)** that a numerical method can't use: "Type a number, not the letter K".

The guard is src/letters.h: `lt_value()` in place of `ev_value()`, `lt_begin()` and `lt_note()` around a calculation.
eval.c records which variables were read from memory; a function's own variable, π, e, i and Ans are not counted.

## Decisions to check

- **FMin and FMax still give Casio's -500**, because Casio's own functions are not to change. "K=0 (nothing stored)" is now
  under the answer and in the Working.
- **integrate(Kx,0,2)** is refused with the letter named. edx-calculus makes it work exactly. Both change
  cas_cmd.c near OP_INTEGRATE. The check here runs only when the old "undefined between the limits" message comes
  back, so it should not get in the way of that branch.
- **Connected Particles** treats a letter as an unknown to solve for, so an extra one gives its own "Too many
  unknowns". Unchanged.
- **Formula Solver and Free Body** never read stored variables (found by reading the code, not by a key sweep).

## Tests

- New suite lettertest (both boards, about 10 s here with 14 jobs). It reads the forms and fields out of x_eqx.c, so a new
  field with no case fails.
- Its controls are lettertest_expected.txt, recorded with main's simulator: every question without a letter, Calculate
  and Binomial CD with and without a stored letter, and the same with the + off. All equal main's.
- One form is not covered: One Term (X_BTERM), which I found no menu for.
- One older frame was recorded again: opt1_screens.txt, nov0/q8a#1, key 24 (K typed in Binomial's Terms). It said "Range
  ERROR / Terms: a whole number 1 to 12" and now says "Type a number here, not a letter".
- All 163 suites: NO SUITE WORSE THAN MAIN (30 are short of the baseline here exactly as main is: they need files or
  counters this PC lacks).
- CGOS.g3a: 2,348,212 B before, 2,351,388 B after (+3,176). No new warnings.
- Speed was not measured (costtest reads 0 on this PC). The added work is one test per variable while an
  expression is parsed; the compiled path that graphs use is unchanged.

Pictures: docs/shots/letter-guard (refused in Light and OLED, stored in OLED, FMin in Light).
