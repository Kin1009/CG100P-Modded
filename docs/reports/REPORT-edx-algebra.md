# REPORT edx-algebra: Edexcel A-level algebra, functions, sequences, lines and circles, models, proof

Branch edx-algebra, on edx-mech 90d3dbba (letter-guard, statistics and mechanics are under it). Nothing pushed or put on a calculator. Papers: Edexcel Jun22, Jun23, Jun24, Pure 1 and 2.
These parts lost 144 marks when the papers were sat. Marked again by the same schemes they lose 10: **134 marks won**.
I marked my own work, on questions I had seen. oct20 and oct21 were not opened: they are the fair test.

## Wrong answers put right (both boards)

- **factorthm( with a letter** said "Not a factor". It now sets f to 0 and gives the letter (K=-17).
- **Circle with 6kx**: x beside a letter was read as another letter, so the centre was wrong. Now (-3k, k), radius √(10k²-7).
- **transf(F(x), 3F(-x)+5)** read F as a number. It now names the moves of f.
- **fnrange( and inverse( with a domain**: x>2 is strict, so f(x)>3 and not ≥3. inverse(f, x>2) picks the branch and gives the domain.
- **Inequalities with two letters** said "No Solution", which was false. They now say what they can't do.
- **Show That** takes an inequality, and says "Shown if x<0" when it needs that.
- **simult(**: no more a=3.55e-15 for 0; a one-letter equation is solved first; equal models work.
- **Numbers put in for x** lost their fraction or sign: √(4-91) is now √(4-9×1/9).
- **rootpat( with a cubic** read an equation that was never set: it crashed here, and could on main. Now set.

## What an AQA user sees differently

No new types, rows or notes: those are Edexcel only. 89 typed commands were compared with the edx-mech build, AQA set; 23 differ.

| Where | Before | Now |
|---|---|---|
| Tangent and Normal, Binomial Expansion, Working | "3+22=7", "1+91", "Exact: (1+31)³" | "3+2×2=7", "1+9×(1/10)", "(1+3×(1/10))³" |
| Circle form with 6kx | centre (0, k) | (-3k, k) |
| circle( with the x key | refused | answers |
| factorthm( with a letter | "Not a Factor" | the letter's value |
| fnrange(5/(2X-9)) | refused | answers |
| fnrange( with x>2 or 0≤x<3 | refused | answers, the end left out |
| inverse( with a domain or a value | Syntax ERROR | answers |
| transf( with F(x) | wrong moves | the right ones |
| solve( of an inequality with two letters | "No Solution" | says it can't |
| simult( with an equation in one letter | rows with 3.55e-15 | exact, that equation first |
| simult( with two equal exponential models | refused | answers |
| pcart( with tan and sec² | y=4sec(tan⁻¹(x/3))² | y=4x²/9+4 |
| Show That, one inequality from another | refused | shown, "if x<0" when needed |
| Show That with letters to find in the target | "Not an Identity" | A=3, B=-2 |
| Show That with COSEC, COT typed as letters | read as letters multiplied | read as the functions |
| rootpat( of a cubic | could crash | does not |

The first row changes any Working that puts a number in for x.

## New in Solve a Question (Edexcel only)

| Type | What it does |
|---|---|
| Image of a Point | where a point goes under 3f(-x)+5, \|f(x)\| ... |
| Functions f and g | value, composite, range, inverse, each with its domain |
| Model: Find Its Constants | any given equation, or a quadratic or cubic, from points and turning points; compares with a real value |
| Range of k: Crossings | k for no, one or two points: line, curve, \|x\|, part of a curve, two circles |
| Sequence: Terms in k | three terms in k or θ: the equation, k, r, sum to infinity |
| Recurrence: Find k | u₁, u₂, u₃ in k and the equation; without a letter, the line with the numbers in |
| Logs in Terms of a and b | log laws, and an integral of logs from another's value |
| Proof | pq even, n² even, √2, primes, both series sums, no whole-number solutions, an inequality, two curves meet |

Also Edexcel only: Exponential Model takes points read off the log graph, says what a and b mean and when an estimate is reliable.
Arithmetic Series shows the quadratic in n and which root to drop. circle( gives the furthest and nearest point from O.
Binomial Expansion says too big or too small without decimals. solve( gives set notation with ∪.

## Marks

Before and after are marks LOST. The keys for each new type are in cgos/tests/edxalgebratest.py, from HOME.

| Paper | Part | Before | After | Where |
|---|---|---|---|---|
| jun22-p1 | 1(a) | 1 | 0 | Image of a Point |
| jun22-p1 | 1(b) | 1 | 0 | Image of a Point |
| jun22-p1 | 1(c) | 2 | 0 | Image of a Point |
| jun22-p1 | 11(a) | 1 | 0 | Proof, Two curves meet |
| jun22-p1 | 13(i) | 3 | 0 | Proof, arithmetic sum |
| jun22-p1 | 13(ii)(a) | 1 | 0 | Arithmetic Series |
| jun22-p1 | 13(ii)(c) | 1 | 0 | Arithmetic Series |
| jun22-p1 | 15(a) | 4 | 4 | Lost: no tool for the surface of a sector prism with letters |
| jun22-p1 | 2 | 3 | 0 | factorthm( |
| jun22-p1 | 3(b) | 2 | 0 | circle( |
| jun22-p1 | 5(a) | 4 | 0 | Model: Find Its Constants |
| jun22-p1 | 5(b) | 2 | 0 | the same, with the real value |
| jun22-p1 | 6(b) | 2 | 0 | Model: Find Its Constants |
| jun22-p1 | 6(c) | 3 | 0 | Model: Find Its Constants |
| jun22-p1 | 7(i) | 3 | 0 | Proof, pq even |
| jun22-p1 | 7(ii) | 2 | 0 | Proof, One inequality from another |
| jun22-p2 | 10(a) | 2 | 0 | Functions f and g |
| jun22-p2 | 10(c) | 1 | 0 | Functions f and g |
| jun22-p2 | 10(d) | 2 | 0 | Functions f and g |
| jun22-p2 | 15(a) | 3 | 0 | Sequence: Terms in k |
| jun22-p2 | 15(c) | 5 | 0 | Sequence: Terms in k |
| jun22-p2 | 16(c) | 5 | 0 | Range of k: Crossings, From and To |
| jun22-p2 | 5(b) | 3 | 0 | Logs in Terms of a and b |
| jun22-p2 | 7(b) | 1 | 0 | Binomial Expansion, Estimate at x |
| jun23-p1 | 10(a) | 3 | 0 | Circle |
| jun23-p1 | 10(b) | 6 | 0 | Range of k: Crossings |
| jun23-p1 | 11(a) | 2 | 0 | Exponential Model, Points on the log graph |
| jun23-p1 | 11(b) | 3 | 0 | Exponential Model, Points on the log graph |
| jun23-p1 | 11(c) | 2 | 1 | Lost: the model gives 313; the comparison with the real value and the conclusion are not on that screen |
| jun23-p1 | 13(a) | 3 | 0 | Model: Find Its Constants |
| jun23-p1 | 13(b) | 1 | 0 | the same, one more value |
| jun23-p1 | 2(a) | 2 | 0 | factorthm( |
| jun23-p1 | 2(b)(ii) | 2 | 0 | solve( with a=3/4 put in: x(4x²+5x-10)=0 |
| jun23-p1 | 5(b) | 3 | 3 | Lost: no tool for a list with letters and its total |
| jun23-p1 | 6(a) | 1 | 0 | Logs in Terms of a and b |
| jun23-p1 | 6(b) | 2 | 0 | Logs in Terms of a and b |
| jun23-p1 | 6(c) | 3 | 0 | Logs in Terms of a and b |
| jun23-p1 | 7(a) | 1 | 0 | Functions f and g, or fnrange(f,x>2) |
| jun23-p1 | 9(a) | 2 | 0 | Sequence: Terms in k |
| jun23-p1 | 9(b) | 4 | 0 | Sequence: Terms in k |
| jun23-p2 | 12(c) | 1 | 0 | solve( |
| jun23-p2 | 12(d) | 1 | 1 | Lost: nothing says when the model goes below 0 |
| jun23-p2 | 2(a) | 1 | 0 | Recurrence: Find k, no letter |
| jun23-p2 | 8(b) | 3 | 1 | Sequence: Terms in k with n=9. Lost: x is in degrees unless the calculator is in Radian |
| jun23-p2 | 9(a) | 2 | 0 | pcart( |
| jun24-p1 | 1 | 3 | 0 | factorthm( |
| jun24-p1 | 15(ii) | 4 | 0 | Proof, No whole-number solutions |
| jun24-p1 | 6(c) | 2 | 0 | Range of k: Crossings |
| jun24-p1 | 8(b) | 1 | 0 | Functions f and g |
| jun24-p1 | 8(d) | 2 | 0 | Range of k: Crossings, no points |
| jun24-p1 | 9(a) | 3 | 0 | Sequence: Terms in k |
| jun24-p1 | 9(b) | 3 | 0 | Sequence: Terms in k |
| jun24-p2 | 13(b) | 2 | 0 | Exponential Model |
| jun24-p2 | 13(d) | 1 | 0 | Exponential Model |
| jun24-p2 | 14(b) | 5 | 0 | Range of k: Crossings, two circles |
| jun24-p2 | 2(c) | 1 | 0 | Arithmetic Series |
| jun24-p2 | 3 | 4 | 0 | Image of a Point |
| jun24-p2 | 4(a) | 2 | 0 | Recurrence: Find k |
| jun24-p2 | 9(a) | 4 | 0 | Model: Find Its Constants |
| jun24-p2 | 9(c) | 2 | 0 | the same, with the real value 2.5 |

## Still lost, most marks first

1. Jun22 P1 15(a), 4 marks: surface area of a sector prism with letters.
2. Jun23 P1 5(b), 3 marks: a list with letters and its total.
3. Jun23 P2 8(b), 1 mark: the angle comes in degrees unless the calculator is in Radian.
4. Jun23 P1 11(c), 1 mark, and Jun23 P2 12(d), 1 mark: a judgement about the model.

Not done from the list: a composite typed without brackets in Graph&Table. Letters read as 0 in number fields are left to letter-guard.

## Search words wanted (homesearch.c is Chemistry's)

| Word | Row |
|---|---|
| FURTHEST, NEAREST | Circle |
| RANGE OF VALUES, POSSIBLE VALUES | Range of k: Crossings |
| MAXIMUM HEIGHT, TURNING POINTS | Model: Find Its Constants |
| INTERPRET, RELIABILITY | Exponential Model |

## Checks

- edxalgebratest: 85 of 85. Answers from the mark schemes or by hand, plus other numbers of the same types.
- lettertest has a case for each number field of the new types: stored letters are used and shown, others refused.
  Six older controls were recorded again. AQA and Edexcel Tangent, and AQA and Edexcel Binomial Expansion: the missing × above.
  Edexcel's Exponential Model, two questions: the new lines on what the constants mean.
- 49 suites (the six named by the lead and those that cover the engine): NO SUITE WORSE THAN MAIN. v200langtest, fndisttest, nov3fix1test and
  ez2test are short of the baseline here as main is. castest, which has no baseline line, passes. The full run is the lead's.
- Add-in: 2,462,288 bytes for edx-mech, 2,517,656 now (+55,368). No new compiler warnings.
- cgos/tools/langlist.txt was made again: the new texts are not translated yet.
- Not checked: a real calculator, and speed.

Pictures: docs/shots/edx-algebra (Light and OLED).
