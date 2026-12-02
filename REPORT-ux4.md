# REPORT-ux4: the Working reads like a student's answer, fits the screen, and every result turns exact or decimal with one key

Branch `ux4` (from main d48459a). CRITIQUE-1 findings 2 and 3.
Before/after screens (left = main, right = ux4, from the simulator): `~/dev/cg100/ux4/*.png`.

## The FORMAT decision

- **FORMAT (Settings > FORMAT key = Toggle, the default)** toggles exact and decimal on every CG100+ answer in Calculate:
  lists, labelled stationary points, surds, R-forms, expressions in x and Casio's own fractions and surds. It **never opens
  the Working** now. A second press brings back the same screen.
- **The Working** moved to **TOOLS > Show Working** (TOOLS item 5 in Calculate). The Formula Solver keeps TOOLS 2 on the
  Result tab. Graph & Table Equation rows, Explore and Free Body keep their own keys.
- **With Settings > FORMAT key = Menu**, FORMAT opens a small Format menu. It holds S⇔D and, when the answer has Working,
  "Show Working".
- **Why:** Casio's Toggle mode means "one key, one format change". Putting the Working on a second press would break that, and
  it would break the "press twice and you are back" rule that the tests now check. Menu mode is the only place where Casio
  already shows a list of choices, so the Working is added there. The extras are off with SIM_VANILLA=1: there FORMAT is
  Casio's, and TOOLS has no item 5 (both tested).

## What changed, and how to see each fix

Key names are the simulator's (`cgos/sim/build/sim KEYS`). `SW` = `TOOLS 5` (Show Working). FS = `NEXTTAB TOOLS 2` (the
Formula Solver Result tab, then Show Working). Every sequence below is in `tests/worktest.py`.

### 1. The Working viewer (`working_view`, calc.c)

- **Small font.** Drawn in the Help page's menu font, so about twice as many lines fit.
  Fractions, roots and powers stay 2D, in the small maths font.
- **Fractions sit on the line.** A fraction's bar is level with the middle of the text around it (`WV_FRAC_DROP`). On its own
  the small maths font puts a fraction 13 rows higher, which is right for an exponent but wrong here.
- **A tighter decimal point.** The menu font's '.' has wide sides, so it is drawn 2 px closer: 9.8, not 9 .8.
- **Long lines wrap** at the best place: after ", ", then before an operator, then after a space. The rest of the line is
  indented.
- **Keys.** UP/DOWN move one line. PGDOWN/PGUP move a page (PGUP makes the top row the last one shown, so PGDOWN then PGUP
  goes back exactly). There is a scrollbar. Any other key closes the viewer.
- **The title row** says what is being worked:
  - "Working: trigsolve" when a command wraps the whole line;
  - "Working: solve" for an equation solved by EXE;
  - the form's name in the Formula Solver ("Working: Moments");
  - "Working: Explore" and "Working: Free Body" in those apps;
  - "Assumptions" for the Formula Solver's notes.
- Keys: `SIN 2 XTT RPAR DIV SIN XTT RPAR PLUS COS 2 XTT RPAR DIV COS XTT RPAR SHIFT LPAR 3 EXE TOOLS 5` (Deg), then PGDOWN.
  The 12-row trig Working ends within 10 DOWN presses (16 before). Screens `1-trig-working-deg.png` and
  `1-trig-working-deg-page2.png`.

### 2. Working lines in the student's form

**Formula Solver.** Every form has a taught table: each equation's name and its form as written in a textbook, then the same
line with the numbers put in, then the answer with its unit.
- Before (t05, forces on a slope): `Use: R−mg cos(θ)=0 / Substitute: −98+5R=0 / R=98/5 / Use: F−μR=0 / Substitute: ...`
- After:
  ```
  θ=0°, m=2, g=9.8, μ=0.3, a=0.5
  Resolve perpendicular to the slope: R = mg cos θ
  R = 2×9.8 cos 0°
  R = 19.6 N
  Friction (limiting): F = μR
  F = 0.3×19.6
  F = 5.88 N
  Newton II along the slope: P - F - mg sin θ = ma
  P - 5.88 - 2×9.8 sin 0° = 2×0.5
  P = 6.88 N
  ```
  Keys: Equation app, `TOOLS 1 3 0 EXE 2 EXE DOWN DOT 3 EXE DOWN 0 DOT 5 EXE NEXTTAB TOOLS 2` (Deg). Screen `5-forces-working.png`.
- Before (t07, moments): `Use: 2Wp+2pW₁+2pW₂+2qR₂−LW−2pR₂−2W₁d₁−2W₂d₂=0 / Make R₂ the subject: R₂=LW/(2q−2p)...`.
  The second load W₂ was not on the screen.
- After (W and W₁ typed as 10G and 5G):
  ```
  L=6, W=10g, p=1, q=5, W₁=5g, d₁=2
  Moments about p: R₂(q - p) = W(½L - p) + W₁(d₁ - p)
  R₂(5 - 1) = 10g(½×6 - 1) + 5g(2 - 1)
  R₂ = 25g/4
  Resolve vertically: R₁ + R₂ = W + W₁
  R₁ + 25g/4 = 10g + 5g
  R₁ = 35g/4
  ```
  The W₂ term is an optional part: it is left out while W₂ is the 0 the form started with.
  Keys: `TOOLS 1 5 6 EXE 1 0 ALPHA COMMA EXE 1 EXE 5 EXE 5 ALPHA COMMA EXE 2 EXE NEXTTAB TOOLS 2`. Screen `7-moments-g-working.png`.
- **Normal (t16, find μ and σ)**, worked as a student does: inverse normal for each z, standardise, subtract, σ before μ.
  ```
  Inverse normal: P(Z < z₁) = 0.6, so z₁ = 0.25335
  Inverse normal: P(Z < z₂) = 0.8, so z₂ = 0.84162
  Standardise: x₁ = μ + σz₁, x₂ = μ + σz₂
  5.9 = μ + 0.25335σ
  6.1 = μ + 0.84162σ
  Subtract: 6.1 - 5.9 = (0.84162 - 0.25335)σ
  σ = 0.33998
  μ = 5.8139
  ```
  Before, there was no Working for the Normal forms at all.
- **suvat, a negative root rejected:** `t = −2.0203 s / Rejected: t < 0 / t = 2.0203 s`.
- **G typed for g is shown as g**, in the first row too.

**Trig equations** (trigsolve, and equations solved by EXE in Calculate or in Graph & Table). The lines follow this order:
1. the identity used ("Use the double angle formulae", "Use sin²=1-cos²", "Divide by cos(x)");
2. the equation in one function, or factorised;
3. its roots ("So cos(x) = −¼ or cos(x) = 1");
4. for each root, its principal value;
5. the rule for the others ("360° minus it; add or take away 360°"), in π when in radians;
6. "In the range: x = ...";
7. any rejected values, with the reason.

- Before (t01, Deg):
  ```
  Every root in 0≤x≤360 / Solve sin(x)=√15/4 / Principal value: ...
  ```
  It gave no identity, no equation in one function, and nothing rejected.
- After:
  ```
  Every root in 0≤x≤360
  Double angles, then sin²=1-cos²
  In one function: 4cos(x)²-3cos(x)-1=0
  So cos(x) = −¼ or cos(x) = 1
  cos(x) = −¼: principal value x = 104.4775122°
  The others: 360° minus it; add or take away 360°
  In the range: x = 104.4775122, 255.5224878
  cos(x) = 1: principal value x = 0°
  The others: 360° minus it; add or take away 360°
  Rejected: x = 0, 360
  A denominator is 0 there: sin(x)=0
  ```
- trigsolve(sin 2x = cos x, x, 0, 360):
  - before: `Solve sin(2x)=√3/2 / Principal value: 2x=60 / Also 180-it; add 360n ...`
  - after: `Use the double angle formulae / Factorise: cos(x)(2sin(x)-1)=0 / So cos(x) = 0 or sin(x) = ½ / ...`.
  Screen `1-trigsolve-working.png`.

**statpts:**
- before: `dy/dx=0 at x=−1 / y=10 / d²y/dx²<0: maximum, d²y/dx²=−12 ... Holds: x<−1 / Fails: ...`
- after:
  ```
  dy/dx = 3x²-6x-9
  dy/dx = 0: x = −1 or x = 3
  d²y/dx² = 6x-6
  x = −1: y = 10, d²y/dx² = −12 < 0: maximum
  x = 3: y = −22, d²y/dx² = 12 > 0: minimum
  Increasing (dy/dx > 0): x<−1 or x>3
  Decreasing (dy/dx < 0): −1<x<3
  ```
  Screen `2-statpts-working.png`.

**sumseries:**
- before: `Geometric: first term √2/4 / ratio √2/2`
- after: `Geometric: a = √2/4, r = √2/2, n = 8 / Sum of n terms: S = a(1−rⁿ)/(1−r) = ...`
  Screen `10-sumseries-working.png`.

There is no caret text in any Working (worktest checks each row). There are no "=0" forms of a taught equation, and no
doubled equations.

### 3. Exact ↔ decimal everywhere

- FORMAT toggles every kind of result in Calculate (worktest checks each one):
  - a list from EXE;
  - a trig list in radians;
  - quadratic surds;
  - statpts' labelled points;
  - sumseries' surd;
  - binomial's expression;
  - rform;
  - integrate's fraction;
  - Casio's own fraction and surd.
  Screens `2-statpts-format.png`, `3-trig-list-format.png`, `11-rform-format.png`.
- In decimals a number leads its product: 4.123105626cos(x+75.96375653), not cos(x+75.96375653)4.123105626. The same fix
  gives linmodel's Y=3X² (main showed Y=X²3) and complex roots as 0.96+0.16i (main showed 0.96+i0.16).
- **Formula Solver fields keep exact values.** √2/4 stays √2/4. A value is exact when:
  - it is typed with no decimal point and no function (so 10 sin 15 is a decimal);
  - and, if it is a fraction, its denominator has a prime other than 2 and 5, or it was typed with a fraction bar.
  The Result tab is exact when the inputs are, and FORMAT toggles it.
  Geometric Series a = √2/4, r = √2/2, n = 8 gives:
  - Term n = 1/32
  - Sum n = 15(1+√2)/32
  - S∞ = (1+√2)/2
  Keys: `TOOLS 3 2 SQRT 2 RIGHT FRAC 4 EXE SQRT 2 RIGHT FRAC 2 EXE 8 EXE NEXTTAB`, then FORMAT. Screens
  `10-geometric-result*.png`. Main showed only decimals.

### 4. Tidy results

| | keys | before (main) | after |
|---|---|---|---|
| sumseries rationalised | `CATALOG EXP DOWN×4 OK` √2/4(√2/2)^(x−1), x, 1, 8 | −30√2/(−128+64√2) | **15(1+√2)/32** |
| simplest inverse trig | trigsolve(cos x = −¼, x, 0, 2π) | (π+2sin⁻¹(¼))/2, (3π−2sin⁻¹(¼))/2 | **cos⁻¹(−¼), 2π−cos⁻¹(−¼)** |
| | trigsolve(3 sin x = 4 cos x, x, 0, 2π) | sin⁻¹(4/5), π+sin⁻¹(4/5) | **tan⁻¹(4/3), π+tan⁻¹(4/3)** |
| statpts labelled | `CATALOG EXP DOWN×9 OK` x³−3x²−9x+5 | {{−1,10},{3,−22}} | **max (−1, 10)  min (3, −22)** |
| binomial "terms 3" | `CATALOG EXP DOWN×2 OK` (1+x)^½, x, 3 | 1+x/2−x²/8+x³/16 (four terms) | **1+x/2−x²/8** |
| G typed for g | moments, W = 10G | W=10G and G in the lines | **10g** everywhere |

Screens `2-statpts-answer.png`, `10-sumseries-answer.png`, `19-binomial-3-terms.png`. The binomial catalog hint now
says "how many terms (1 to 12)". series keeps "powers up to this (1 to 12)", because series(e^x,x,3) gives powers up to x³.

## The rule for Working lines (for tpl1 to follow)

1. **One taught line per equation**, written once in the form's table as `"Name|equation"`. The table has one string per
   equation, in the form's equation order. Field letters go in braces: `"Moments about p|{S}({Q} - {P}) = {W}(½{L} - {P})"`.
   The name is how a mark scheme says it: "Resolve vertically", "Newton II along the slope", "Cosine rule",
   "Work-energy", "Sum of n terms". The equation is the textbook form, in the same letters as the fields on screen.
2. **Then the same line with the numbers put in.** Each `{X}` becomes the field's value as typed: exact stays exact, × goes
   between two numbers, a symbol value such as 10g is written without ×, and ° follows an angle.
3. **Then the answer:** "field = value unit" (`R = 19.6 N`). A value outside the range is followed by "Rejected: t < 0",
   then the kept value.
4. **Optional parts:** `\x0e … \x0f` around a term that is dropped while its field is the 0 the form started with
   (W₂ in moments, the gravity term on a level slope).
5. **Never** an "=0" rearrangement, an equation written twice, a field name that is not on the screen, or caret text (^).
   Use 2D marks in `cas_work_text`: \x01 starts a fraction, \x02 moves to its denominator, \x03 ends it, \x04 is a power,
   \x05 a square root and \x06k a value.
6. **The first row** is what was given ("m=2, θ=30°, ..."). Letters in values are lower case, as in the lines.
7. **Trig, in this order:** the identity, the equation in one function (or factorised), "So K = a or K = b", then for each
   root its principal value, the rule for the others, "In the range: ...", and "Rejected: ..." with the reason. If a value is
   out of reach: "No solution (cos is between -1 and 1)".
8. Words an A-level student writes. No [ ], no programmer names. Each line short enough that it wraps at most once in
   the viewer.

## Tests

| suite | main | ux4 |
|---|---|---|
| **worktest (new)** | 25 of 87 (main's sim) | **87 of 87** |
| run.sh | ALL AT BASELINE | **ALL AT BASELINE** (worktest added at 87 87; no number lowered) |
| castest / inttest / trigtest / odetest | 3000 / 84 / 62 / 35 | 3000 / 84 / 62 / 35 |
| tooltest / formtest (engine + screens) / fbtest | 340 / 255 + 402 / 130 | 340 / 255 + 402 / 130 |
| pftest / rformtest / sertest / ineqtest / simulttest / bintest | 12 / 8 / 12 / 33 / 12 / 9 | 12 / 8 / 12 / 33 / 12 / 9 |
| costtest | | 470 keys, **0 slower** |
| calculator build | | clean: no " error", no warnings, no star in a printf format (titletest 40/40) |

**worktest** (`tests/worktest.py`) has these parts:
- golden Working text (SIM_TEXTLOG=1) for 21 cases:
  - CRITIQUE-1 tasks 1, 2, 5, 6, 7, 10, 11, 16 and 19;
  - two forms from each Formula Solver section (suvat, AP, triangle, slope, vertical circle, and three Normal);
- no caret and no "=0" form in any row;
- FORMAT changes the screen and a second press restores it, for 11 result kinds;
- the exact Formula Solver field and result, and g in place of G;
- the viewer's title, DOWN, PGDOWN and PGUP, UP at the top, closing, press counts and 10 frames;
- with the extras off, nothing new appears.

**Goldens updated, each looked at:**
- uxtest_expected: linmodel Y=3X² (main showed Y=X²3).
- cqtest_expected: the new trig Working, and complex decimals in a+bi order.
- trigtest_expected: the cos⁻¹ and tan⁻¹ forms.
- toktest_expected and tok_frames/statpts-answer: the labelled statpts.
- formtest_screens and fbtest_screens: the new viewer.
- ux2_frames (eq-solve-*, help-*, solve-working): the new viewer and the help text. ux2test's 'solve-working' now opens with
  TOOLS 5.
- cleartest_expected 'working': Explore's Working in the new viewer.
- formtest.c: two work_has labels.

**CGOS.g3a:** 1,066,812 B before (main d48459a, the same toolchain), 1,092,476 B after (+25,664 B: the taught tables, the
trig method and the viewer).

## NOT VERIFIED

- Not run on a real calculator, and not in the emulator. Everything above is from the simulator, so the menu-font metrics,
  the tight dot and the fraction drop are as the simulator draws them.
- How the Format menu (Settings > FORMAT key = Menu) looks next to Casio's own Format menu was not compared.
- The CG100+ size caps (installer and cable) were not re-checked for the +25 KB.

## What is left

- An exact Formula Solver result shows no unit column.
- The two-solution triangle Working runs the second solution on with no "or" heading. The vertical-circle Working puts v in
  as a long expression.
- binomial's Working shows no expansion terms. The Calculate quadratic Working has no "x = 2 or 3" line.
- dy/dx of e^(3x−5)/x² is shown with x⁻⁵. 22.5° shows as 45/2 (both were in main already).
- statpts in decimals wraps awkwardly in the history. A negative imaginary part shows as "+−0.75i" (both were in main).
- Formula Solver projectile with letters: the Working's "−0 = ..." line and "Rejected: t = 0" read badly (not looked into).
