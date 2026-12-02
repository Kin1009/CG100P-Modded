# REPORT-pfix1: show-that lines (PAPER-1 Q8, Q10a, Q17a; Q9b(i) tidied)

Branch pfix1 (from main bbf2972). AQA 7357/1 June 2025, as in ~/dev/cg100/PAPER-1.md. A student who knows no maths
copies the screen, so a mark counts only when the screen shows the line the mark scheme asks for.

## Marks, before and after (from HOME, the keys as a student presses them)

| Part | Before | After | Keys (from HOME) | What the screen now shows | Frames (cgos/tests/pfix1_frames/) |
|---|---|---|---|---|---|
| Q8 small angles | **0**/5 (Maclaurin: 1+3x, a Working of one line) | **5**/5 expected | 36: EXE, TOOLS, DOWN×6, EXE (Expansions), DOWN×3, EXE (Small Angles), f(x) as a fraction, EXE, NEXTTAB | Result **y≈3x+1** and the blue "Calculus: x in radians" under Deg. TOOLS > Show Working: "Small angles: sin(5x) ≈ 5x, cos(2x) ≈ 1−(2x)²/2, tan(x) ≈ x" / Substitute: (4+5x−3(1−(2x)²/2))/(1+2x) / One fraction: (6x²+5x+1)/(2x+1) / Factorise: (2x+1)(3x+1)/(2x+1) / Cancel: 3x+1 / y ≈ 3x+1 | small-angles-result-Q8, small-angles-working-Q8, small-angles-working-Q8-down (before: ~/dev/cg100/paper1/q08-d-res, q08-g-working) |
| Q10a ln of both sides | **0**/3 ("Cannot Reach Form") | **3**/3 expected | 46: EXE, TOOLS UP UP EXE, EXE (Show That), Start θ=21−Ae^(−KT), Target ln(21−θ)=−KT+ln A, NEXTTAB | Shown / Start: θ=21−ae^(−kt) / Rearrange: ae^(−kt)=21−θ / Take ln of both sides: ln(Ae^(−KT)) = ln(21−θ) / Log laws: ln A + ln e^(−KT) = ln(21−θ) / ln A − KT = ln(21−θ) / Rearrange: ln(21−θ)=ln(a)−kt / As required | show-that-Q10a-result, -down, -end (before: paper1/q10a-b-st-res) |
| Q17a constant | **4**/5 (no +c on integrating) | **5**/5 expected | 31: EXE, TOOLS DOWN×5 EXE, EXE (By Substitution), f(x)=e^(2x)/(eˣ+1), u=eˣ+1, NEXTTAB, TOOLS EXE | Working: Integrate: u−ln\|u\|+c / Back in x: eˣ−ln(eˣ+1)+1+c / = eˣ−ln(eˣ+1)+k, where k=c+1 (the "The number goes into C" line is gone) | by-substitution-Q17a-working (before: paper1/q17a-c-sub-work) |
| Q9b(i) (already 2/2) | 2/2, ended "60/(−r²+r)"; FORMAT showed r(−1r+1) | 2/2 | 34 | Shown / Start: 60/(r(1−r)) / One fraction: **60/(r−r²)** / As required (no second "Rearrange" line: it would print the same thing). FORMAT keeps whole numbers: no "−1r" | show-that-Q9b(i)-result, -end, -FORMAT-no-1r (before: paper1/q09b-h-st-work, q09b-i-st-down) |

Paper total: 51 → **60**/100 expected (+5 Q8, +3 Q10a, +1 Q17a). "Expected": the lines are the ones the brief quotes from the
mark scheme; I did not re-read the mark-scheme PDF myself.

## What changed

### 1. Small angles (Calculate > TOOLS > Expansions > Small Angles; typed: smallangle(f[, x]))
- **New form** (x_eqx.c X_SMALL): one field, f(x)= (Input Description: "with sin, cos, tan of kx, e.g. (4+sin 5x−3cos 2x)/(1+2tan x), (x small, in radians)").
  The Expansions popup is now Binomial, One Term, Maclaurin, **Small Angles**, From Known Results (put 4th, not last, so
  UP from Binomial still reaches From Known Results as before). Result: "y≈" and the answer.
- **cas_smallangle** (cas_series.c): sin u ≈ u, tan u ≈ u, cos u ≈ 1 − u²/2 for u = kx (any letter: x, θ...).
  Working: the approximations used, in the question's angles and order (top first, then bottom); the substituted line in
  the question's own shape (brackets where a cos or a coefficient needs them: 3(1−(2x)²/2), −(1−(2x)²/2)); one fraction;
  factorised (only when it factorises); "Cancel:" only when a factor of the bottom really went; "y ≈ …". When the result
  is not a polynomial after cancelling it stops at the simplest fraction and adds "To first order: y ≈ 1−x" and
  "To second order: y ≈ 1−x+x²/2" (the result is the first order).
  Honest errors: "No sin, cos or tan of x to replace", "Small angles: sin, cos, tan of kx only" (sin(x+1)).
- Radians always: smallangle( joins UX7's list, so under Deg the result carries "Calculus: x in radians" (blue); none in Rad.
- **Search**: catalog item smallangle() "Small Angles" (CG100+'s Calculus list, last) with keywords small angle
  approximation approx sin cos tan theta. SHIFT CATALOG SMALL, ANGLE and APPROX each list "smallangle()  Small Angles"
  (APPROX was No Match; SMALL gave only leastn).
- **Maclaurin's Working**: one line per factor's series, and per sin/cos/... inside a sum, before the product
  ("sin(5x) = 5x+…", "cos(2x) = 1+…", "sin(5x)−3cos(2x)+4 = 5x+1+…", "1/(2tan(x)+1) = −2x+1+…",
  "Multiply the factors' series: 1+3x") instead of the single bare line.

### 2. Show That with equations (cas_showthat, cas_tools.c)
- When the two equations are not multiples of each other (the old route, unchanged), **showthat_logs**:
  - the target has k·ln(P) (ln, or log = ln/ln 10): the start is rearranged to P = Q (a letter alone on one side is
    put into P, else solved for a letter of P), "Take ln (log) of both sides", "Log laws:" ln of each factor, then each
    simplified (ln e^u = u, ln xⁿ = n ln x, ln bˣ = x ln b), "Rearrange:" the target, "As required". The result is
    checked symbolically before any line is written; a target that does not follow gives "Cannot Reach Form", never "Shown".
  - the start has k·ln(P): "Take e (10) to the power of both sides", the power split (e^(ln A)e^(−KT)), simplified
    (Ae^(−KT)), "So 21−θ = Ae^(−kt)", "Rearrange:" the target (checked: the same equation up to a constant factor).
  - Covered: Q10a both ways, y=axⁿ ↔ log y = log a + n log x, y=abˣ ↔ ln y = ln a + x ln b (and log), base-10 lines
    written as "log", not ln/ln 10.
- **Every Show That line leads with a positive term** (cas_show_posfirst, set for showthat's Working and the Show That
  form's rows): 21−θ, not −θ+21; ln A − KT; and Ae^(−kt) is kept as typed in Show That (not a/e^(kt)).
- **Fractions in any Working row lead with a positive term** (cas_show_work, set by cas_render_work / cas_work_row_text
  and the Show That / Identity / Induction / Transformation rows): 60/(−r²+r) is 60/(r−r²), and −60/(r²−r) is
  60/(r−r²) (the sign goes into a bottom that has a negative term). The expression route's last "Rearrange:" is
  skipped when it would print the same as the line before.
- **No unit coefficients on FORMAT**: cas_to_decimal keeps whole numbers exact, so r(−1r+1) / r²−1r cannot appear
  (also on every other FORMAT: Inverse with letters now shows −1/(2x−3) with the sign in front of the fraction, see frames below).
- Taught Working lines (put_taught): a value alone on a fraction's top or bottom gets no brackets ((2x+1) was
  "(2x+1)"), and a value after "≈" is treated like one after "=".

### 3. Constant of integration
- By Substitution (cas_intsub): "Integrate: u−ln|u|+c", "Back in x: eˣ−ln(eˣ+1)+1+c", then "= eˣ−ln(eˣ+1)+k, where
  k=c+1" (k=c−… for a negative number). Between limits: no c, as before.
- By Parts (cas_intparts): "Integral: … +c" (indefinite only).
- integrate( / every indefinite integral: a last Working line "= F+c" (OP_INTEGRATE). Between limits: no c.
- integrate( takes a number out in the Working when it is the first step: "Take out 4: ∫x sin(2x) dx" before
  "By parts: u= x" (integ() in cas_int.c; not for ±1, so DE Working is unchanged). Q14's integral between limits shows it too.

### Functions changed (for the other pfix jobs and ux8/ux9)
- cas_series.c: product_series (top flag, per-factor lines, top factors before bottom), series_ (the Multiply line), new
  series_line, cas_smallangle and its sa_* helpers.
- cas_tools.c: cas_showthat (equation branch → showthat_logs; last Rearrange), new ln_side, ln_term, ln_name, neg_lead,
  lt_put/lt_ref, log_take, exp_take, showthat_logs; cas_intsub (Integrate / Back in x / k lines); cas_intparts (Integral line).
- cas_int.c: integ() (constant-factor branch: Take out).
- cas_cmd.c: OP_SMALLANGLE + "smallangle(" in cmds; OP_INTEGRATE indefinite "+c" line; UX7 radian-note list;
  put_taught (fraction slots, ≈); cas_work_row_text and cas_render_work (set the two display flags); to_dec (whole numbers).
- cas_show.c: put_sum (positive term first), put_term (fraction bottoms; e^(−u) in Show That), put_signed_term (sign
  into the bottom); flags cas_show_posfirst, cas_show_work (cas.h).
- x_eqx.c: enum X_SMALL, forms[X_SMALL], the command builder, xq_calc's Expansions popup, the result rows (case X_SMALL),
  show() (sets the two flags for X_SHOW / X_VERIFY / X_INDUCT / X_TRANSF rows). No change to the field editor or result view code.
- tools/mkcatalog.py + regenerated src/catalog_data.h (465 items).

## Tests
- New **tests/pfix1test.py: 67 of 67** (in baseline.txt): 26 sim --cas cases with the Working lines checked word for
  word (+ on Deg with the note, Rad without, + off: SIM_VANILLA has no note and the same lines), 21 key scripts from HOME
  with the words drawn and 21 frame hashes (pfix1test_frames.txt, PNGs in tests/pfix1_frames/), including + off:
  TOOLS has no Expansions / Show That / Small Angles.
- tooltest 340/340, homes4test 364/364, ux7test 109/109, castest 3000/3000 (venv python), calctest 1858/2015 (= baseline).
- tests/run.sh: **ALL AT BASELINE** (37 suites). Better: toktest 463→469, uxtest 451→455, ux6test 848→854 (the new
  catalog item adds checks; baseline.txt updated).
- Frames/goldens that changed, each because of this job (old | new compared side by side):
  - homes4 expansions-popup: the fifth item, Small Angles.
  - ux2 help-commands, help-end: the help page lists smallangle (longer list: scrollbar; the end shows the new line).
  - tpl1 newton-working: x₂ = 2 − (−1)/10 is now 2 − −1/10 (no brackets on a value alone in a fraction's top).
  - homes2 inverse-FORMAT: the entry (−1)/(2x−3) keeps the whole number −1 exact, so it is drawn −1/(2x−3) with the sign in front.
  - homes3 second-order-with-conditions-FORMAT: −2eˣ keeps the whole number −2, so the terms sort
    0.5x+1.25e^(2x)−2eˣ+0.… (was 0.5x−2eˣ+1.25e^(2x)+0.…); same value.
  - cqtest_expected.txt: 73 lines, each the old line plus the new last Working line "= F+c" (checked by script:
    every new line starts with the old one and adds only "= …+c"). Updated under SIM_VANILLA=1 SIM_RAD=1.
  - ux6test_hints.txt: three new hint lines for smallangle(.
- Calculator build: PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos: 0 errors, no warnings in the files
  I changed (the statmath.h / popup.c unused-function warnings are old). CGOS.g3a 1266348 bytes.

## NOT VERIFIED
- The marks "after" are from the lines the brief quotes from the mark scheme; I did not re-read aqa-73571-ms-jun25.pdf.
- Not checked on the real calculator (no USB, as briefed) or the emulator (nothing of Casio's own changed: + off frames
  and every suite at baseline).
- Show That form: text lines ("Take ln of both sides: …") are drawn in the Result view's small blue linear text in
  capitals (Ae^(−KT)), while the expression rows are lower case (ae^(−kt)). Readable, but not one style; the Result
  view is ux9's.
- The Geometric Series form (Formula Solver > Pure): its Working's S∞ line is rendered through cas_render_work so the
  fraction rule applies, but the student's exact Q9b route there (S∞ asked) was not replayed key by key.
- Q8 with tan in the top and sec/cosec/cot (powers of cos/sin) were tried only through the CAS tests listed, not every shape.

## Left
- Show That by a power of both sides (square both sides of a root equation, y = √… ↔ y² = …): not done.
- "Ends on the target's own form" is done for sign/order of fractions and a positive leading term; the order of terms
  in a sum still follows the CAS (ln(21−θ) = ln(a)−kt for the typed −kt+ln A). Writing the target exactly as typed needs
  the typed text kept, not the canonical tree.
- log base other than e and 10 in Show That (log₂ …): Cannot Reach Form.
- intparts( keeps the 4 in dv/dx = 4 sin(2x) (correct; the mark scheme's u = 4x would be another choice).
