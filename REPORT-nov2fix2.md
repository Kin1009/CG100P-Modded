# REPORT nov2fix2: given terms, and the method lines "show"/"prove" questions need

Branch nov2fix2, from main 9db314a (main already had nov1fix1-3, so no merge was needed: `git merge-base --is-ancestor nov1fix3 main` passed).
Critique: ~/dev/cg100/critiques/nov2.md (AQA 7357/1 June 2022). Inbox ~/dev/cg100/inbox-nov2fix2.md: missing at every check, so no notes acted on.

## What changed, key by key (SIM_APP=os, + on, Degree)

### 1. Arithmetic Series takes the terms the question prints (Q9a 3, Q9c 4)
- New optional top row **First terms=** (x_formula.c, Arithmetic Series only). The form now opens on it. Terms go in with commas; letters are allowed.
- With a letter, EXE on the row works it out and fills a and d. Execute then shows the lines as the result:
  `5x+1-(2x+5)=6x+7-(5x+1)`, `3x-4=x+6`, `x=5 (the only solution)`, `Terms: 15, 26, 37`, `a=15, d=11`.
  - No value: "No value makes the differences equal". Two values: both are listed and a, d are not filled.
- With numbers only: `d=7-3=4`, `a=3, d=4`. Unequal differences give "Not arithmetic: the differences are not equal".
- One number typed in the row is the first term a, and the cursor goes on to d. So nov0's Q10a keys and the old worktest keys still run unchanged.
- When n solved from a Sum is not whole, a line goes under the results and at the end of the Working: `S₁₃₃=98553<100000<S₁₃₄=100031, so N=133`. Today's lines (S=n/2(2a+(n-1)d), n<0 rejected, n=133.98) stay.
- **Every Formula Solver result screen** gets the grey "TOOLS: Working" row (as Calculate and Equation > Solver have), and its TOOLS list opens on Show Working. So TOOLS EXE reads the method on every screen (rule 4).
- The terms lines and the N line are drawn small and wrapped (as the Solver's extra lines). Nothing is cut off.
- The Working's first row shows "First terms: 2x+5,5x+1,6x+7, S=100000" (what was given).
- Keys Q9a: `1 SHIFT CATALOG {arithmetic sequence} EXE 2 XTT PLUS 5 COMMA 5 XTT PLUS 1 COMMA 6 XTT PLUS 7 EXE EXE EXE EXE EXE EXE EXE` gives x=5 with the lines above.
- Keys Q9c: the same first row, then `DOWN DOWN DOWN DOWN 1 0 0 0 0 0 EXE EXE TOOLS EXE` gives the Working, ending "so N=133".

### 2. integrate on a product with ln: by parts, and the area below the axis (Q14b)
- cas_int.c: a polynomial sum times ln(…) is now done by parts as a whole. Before, it was expanded and integrated term by term. **"Integrate term by term" is gone for these.**
- The Working lines are now:
  - By parts: `u=ln(x)`, `dv/dx=2x-8`, `du/dx=1/x`, `v=x²-8x`;
  - `uv - ∫v(du/dx)dx=(x²-8x)ln(x)-∫(x-8)dx`;
  - `F(x)=(x²-8x)ln(x)+8x-x²/2`;
  - `F(4)-F(1)=(24-16ln(4))-15/2=33/2-32ln(2)`;
  - `F(b)-F(a)=(33-64ln(2))/2`;
  - `Negative: the region is below the x-axis, so Area=32ln(2)-33/2`.
- The du/dx line and the "uv - ∫…dx=…" form apply to every u=ln/inverse-trig by-parts integral (x² ln x, atan x, asin x: cqtest goldens updated).
- The below-the-axis line is only added when the definite integral is negative and the curve is on or under the axis all the way. It is in the Working only; nothing new goes under the answer.
- Keys: `1 SHIFT CATALOG {area} EXE LPAR 2 XTT MINUS 8 RPAR SHIFT EXP XTT COMMA XTT COMMA 1 COMMA 4 EXE TOOLS EXE` (DOWN ×6 for F(x) onwards).

### 3. factorthm with a letter (Q11a)
- cas_tools.c: a coefficient with a letter is shown factorised, as typed: `2(B+2)(-2)`, not `(2B+4)(-2)`.
- A new line follows the substituted one, with the powers worked out: `=-8+4(B+2)-4(B+2)+8=0`. Numeric polynomials get it too, e.g. `=1-7+6=0` and `=-1/2+2-11/2+4=0`, which is the scheme's "numerical evaluation" step.
- When a letter remains and f(a)=0, the last line is `f(-2)=0 for every B, so (x+2) is a factor for all values of B`.
- Keys: `1 SHIFT CATALOG {factor theorem} EXE XTT POW 3 RIGHT PLUS LPAR ALPHA FRAC PLUS 2 RPAR XTT SQUARE PLUS 2 LPAR ALPHA FRAC PLUS 2 RPAR XTT PLUS 8 COMMA XTT PLUS 2 EXE TOOLS EXE` (DOWN ×4 for the last line).

### 4. Small Angles: the x² term and the binomial step (Q6b)
- The headline is now the second-order approximation, in ascending powers: `y≈1+4x-x²/4`.
  - It was `y≈4x+1`. The second order is what the small-angle forms give.
  - "To first order" and "To second order" stay as lines.
- The Small Angles screen and smallangle( in Calculate both show rising powers (A+Bx+Cx²). This also changes nov0's and pfix1's strings: `1+4θ-8θ²` and `1+3x`. Their values are unchanged.
- "Expand:" is dropped when it expands nothing: a root of 1+u is left and the substituted line has as many terms.
- The real step replaces it: `Expand: √(1-x²/2)=(1+u)^(1/2), u=-x²/2: ≈ 1+u/2=1-x²/4`. The u² term is added when u has an x term.
- Keys: `1 SHIFT CATALOG {small} EXE SIN 4 XTT PLUS SQRT COS XTT EXE EXE`.

### 5. diff(cosec θ) and Show That with a derivative (Q15a(ii))
- cas_cmd.c: after "dy/dx = dy/du × du/dx", a power of u now gets these lines: `y=(sin(θ))^-1`, `dy/du=-u^-2`, `dy/dθ=-(sin(θ))^-2cos(θ)`.
  - If the line typed had cosec/sec/cot, they end with `=-cos(θ)/sin(θ) × 1/sin(θ)=-cosec(θ)cot(θ)` (sec gives `sec(x)tan(x)`).
- **"Calculus: x in radians" is removed under diff answers.** It is said once, as the last Working line, naming the letter: "Calculus: θ in radians".
- Show That's Start now takes diff(…), as nov1fix3 made it take integrate(…). It shows diff's lines, then "= target" and "As required", or "The derivative is …, not …".
- Keys: `1 SHIFT CATALOG {dy} EXE SHIFT CATALOG {cosec} EXE SHIFT 2 COMMA SHIFT 2 EXE TOOLS EXE`, and `1 SHIFT CATALOG {prove} EXE SHIFT CATALOG {dy} EXE SHIFT CATALOG {cosec} EXE SHIFT 2 COMMA SHIFT 2 EXE MINUS SHIFT CATALOG {cosec} EXE SHIFT 2 SHIFT CATALOG {cot} EXE SHIFT 2 EXE EXE` gives Shown.

## Tests
- New suite **tests/nov2fix2test.py: 35/35**. It replays every path above from HOME, plus the old a/d route, numbers only, not arithmetic, one term, Geometric Series TOOLS EXE, a positive by-parts integral, numeric factorthm, a wrong Show That target and diff of sin²θ. Added to baseline.txt (35 35).
- tests/run.sh (all suites): **ALL AT BASELINE**.
  - puttest was 19/20 until `./build.sh cgos` made CGOS.g3a, then 20/20, as the memory note says.
  - homes4test reported 368/368 against a baseline of 367/367 (one case more, not mine; baseline left alone).
- castest 3000/3000, inttest 84/84 (venv python with SymPy).
- cqtest 397/397 after `--update` (SymPy checked; 13 goldens changed). The changes are diff(sec x), diff(cosec x) and diff(sin³x) (the power lines), x²ln x, atan x and asin x (du/dx and the new uv line), and 7 factorthm cases (the evaluated-powers line).
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos` gave 0 errors (CGOS.g3a 1,396,972 bytes).

### Suites rewritten (same case counts)
- nov0fix2test Q10a Working: `TOOLS DOWN EXE` became `TOOLS EXE`, because the result's TOOLS list now opens on Show Working (rule 4).
- nov0fix1test (4 strings), nov0fix3test (2), pfix1test (2): the Small Angles results are now in rising powers (`1+4θ-8θ²`, `Expand: 1+4x`, `Cancel: 1+3`). The pfix1 cas case for cos x/(1+sin x) now returns the second order `1-x+x²/2`.
- nov1fix1test Jun24 Q13a [W]: one DOWN added, and it now also checks the new `=…+2-…+4=0` line (the evaluated-powers line pushed f(-1/2)=0 one row down).

### Reference frames re-recorded (SIM_VANILLA=1 SIM_RAD=1, as run.sh), each for a proven reason
- pfix4 `search-ARITH-EXE-the-form-opens`: the new "First terms=" top row.
- homes2 `factor-yes`, `factor-no`, `factor-working`: the new evaluated-powers line (`=27-18-15+6=0`). I checked factor-working by eye.
- pfix1 `small-angles-result-Q8`, `…-Q8-rad`, `small-angles-working-Q8-down`: the result `y≈1+3x` in rising powers (was `3x+1`). Viewed.
- No Casio screen frame changed; all vanilla suites are at baseline.

## NOT VERIFIED
- Nothing was run on the real calculator (not touched, as briefed). All checks are sim, TEXTLOG/MATHLOG and screenshots.
- The Q14b, Q11a and Q15 Working screens were read through the logs. I looked at screenshots of Q9a, Q9c, Q14b (F(x) part) and Q6b.
- Show That with diff was tested with cosec only. The sec ending is only checked in Calculate's golden (cqtest).
- The exact Casio look of `(1+u)^(1/2)` (a fraction exponent drawn as a template) was not compared with any Casio screen; it is a CG+ Working line.

## Left
- Arithmetic result: "Last term=1477.77012" is still cut at the right edge (seen in the critique; not in this brief).
- Geometric Series "nth term=" / "n from=" rows and solving a letter inside r (Q12b) belong to nov2fix1 and problem 1. Not done here.
- diff(cosec θ): the answer row is still `-cos θ/sin²θ`; the asked form `-cosec θ cot θ` is the Working's last line. cot θ (a quotient) does not end in cosec² yet.
- Q14b: the answer row stays `(33-64ln 2)/2` (ACF); `33/2-32ln 2` is in the Working. F(4) is written `(24-16ln(4))` because cas_show sorts sums (the scheme writes `-16 ln 4 + 24`).
- Small Angles: the Substitute line is now shown in rising powers too (`√(1-x²/2)+4x`), which puts the root first.
- "Calculus: x in radians" still shows under the other calculus commands (dsolve, meanval, series, paramdiff, implicit, …). Only diff and integrate were asked.

## On the rules (trial)
- Rule 4 (one route to the Working) meant the Formula Solver's result TOOLS list now opens on Show Working. One old test walked it with DOWN, and that had to change. Worth it: TOOLS EXE now works on every result.
