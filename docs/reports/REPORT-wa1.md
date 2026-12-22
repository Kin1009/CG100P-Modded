# REPORT wa1: live wrong answers, and a sweep that checks answers against their input

Branch wa1 (from main 48608bc). Every change is in cgos/.

## What changed, key by key

### 1. R Form gives an answer equal to the input, whatever the signs (src/cas_trig.c cas_rform)
Calculate > TOOLS > R Form (a=, b=, Form:, EXE) and the rform( command run the same code.

- For each form the code now works out R cos α and R sin α from a and b:
  R sin(x+α): (a, b); R sin(x−α): (a, −b); R cos(x+α): (b, −a); R cos(x−α): (b, a).
  - **Both ≥ 0:** R sin/cos(x ± α), with 0 ≤ α ≤ 90°.
  - **Both ≤ 0:** the signed form a mark scheme accepts. For example, rform(−3sin x − 4cos x, x, 1) gives −5sin(x+53.13°). In Radian, rform(3sin x − 4cos x, x, 3) gives −5cos(x+tan⁻¹(3/4)).
  - **Opposite signs** (no acute α): Math ERROR, with the reason in plain words, naming the two forms that do fit. Example: "No acute α for this form. Fits: R sin(x+α) or R cos(x−α)" for 3sin x + 4cos x with form 2 or 3. When only one R>0 form fits, the other one named is the −R form.
  - **a = 0 or b = 0:** α = 0 or 90° (4cos x as form 4 is 4cos(x)). Before this, a = 0 or b = 0 was refused.
- The three answers from the 2 Dec live-bug table now come out as follows:
  - rform(3sin x+4cos x, x, 2) and rform(3sin x+4cos x, x, 3) are refused and name the forms that fit.
  - rform(3sin x−4cos x, x, 3) gives −5cos(x+tan⁻¹(3/4)).
- Form 0 (Catalog with no form) still picks R>0 first, sin first when a>0. When no form fits with R>0 (a and b both < 0) it picks a −R form. Before, it gave an obtuse α.
- **Working** (Result > Working): the expansion of the chosen form ("R cos(x+α)=R cosα cos x−R sinα sin x"), then R cosα=, R sinα=, R=, tanα=, α=, Max R when, Min −R when.
  - A −R answer opens with "No R>0 fits: write it as −(R form)", and its max and min are swapped.
  - tanα is left out when α is 0 or 90°.
- **Setup screen hint for Form:** "the one the question asks for, α acute". It used to say "R>0", which a −R answer would contradict. It now fits the popup without scrolling.
- Result screen: answer, R=, α=, Max at, Min at, as before.

### 2. tests/wa1test.py: the guard
- **Coverage:** 603 inputs. That is 587 CAS commands through sim --cas (cas_line, the same path Calculate takes) plus 16 evaluator lines through sim --eval.
- **How it checks:** every check works on values: answers are compared with their own input at sample points, never with stored strings. The checks for each command are in the file's docstring. In brief:
  - rform: value equality at points, Degree and Radian. The Working's R cos α, R sin α, R and α must agree with each other, with α in [0, 90°]. A refusal passes only when the form truly has no acute α.
  - transf: the transformation named in the Working is applied to f and must give g.
  - expand, factor, simplify, partfrac, compsq: value equality.
  - binomial, series: each coefficient against the k-th derivative at 0; the stated |x| range against the radius.
  - integrate: d/dx of the answer equals the integrand; a definite integral is checked against Simpson's rule.
  - solve, trigsolve:
    - every root is substituted back;
    - the roots are compared with a dense scan of the range (one turn for trig). The scan finds sign changes and touching minima, and drops points where f is undefined;
    - with a letter, a value is put in for the letter first;
    - in Degree, every angle is read in degrees, including sin⁻¹(A).
  - statpts: f′ = 0 at each point, y is right and read in the unit, max/min/inflection is judged by the sign of f′ either side, and no point is missed.
  - dsolve: a general answer is checked by eliminating the constant (C or A) and showing d/dx of it along dY/dx = f is 0. That covers implicit answers like Y²/2 = x²/2 + C. A particular answer is checked by substitution plus the condition. dsolve2 is checked by substitution.
  - diff: against SymPy's derivative.
  - evaluator: exact expected results (the item 4 cases).
- **Inputs by command:**

  | Command | Radian | Degree |
  |---|---|---|
  | rform | 84 | 86 |
  | solve | 71 | 24 |
  | trigsolve | 2 | 4 |
  | statpts | 18 | 7 |
  | integrate | 60 | |
  | transf | 36 | |
  | expand | 32 | |
  | factor | 30 | |
  | binomial | 23 | |
  | compsq | 22 | |
  | partfrac | 22 | |
  | simplify | 18 | |
  | dsolve | 17 | |
  | series | 12 | |
  | diff | 11 | |
  | dsolve2 | 8 | |
  | eval | 16 | |

  The hand-picked inputs are past-paper style: 3sin x+4cos x, sin x+√3cos x, 5cos x−12sin x, 24/7, √3 sin x−cos x, 8cos x−15sin x, 2sin²x = sin x, 3sin x+4cos x = 2, and so on. The random ones use a fixed seed.
- **Refusals:** a refusal counts as a failure unless it is listed in REFUSE_OK (empty now). Mismatches that are not fixed go in KNOWN with the reason (also empty).
- python3 tests/wa1test.py [-v] [word]. With system python3 it re-runs itself under ~/dev/cg100/venv, which has SymPy, so tests/run.sh can run it. It takes about 20 s on the TR, and it is in tests/baseline.txt as "wa1test 603 603".
- **What the first run found** (all fixed below):
  - the 16 letter-trig and Degree-statpts misses;
  - Stretch (x) never found: sin x→sin 4x, ln x→ln 2x and cos x→cos 2x all said "Not Found";
  - statpts(x²ln x) refused;
  - statpts in Degree gave x in radians, e.g. statpts(sin 2x) gave max at x=π/4;
  - solve(sin x = x) gave {0, 0.00105, 0.00209}: two of those are not roots.

### 3. Missing roots
- **A trig equation with another letter** (cas_trig.c solve_trig_letter, called from cas_solve_trig): this covers fn(kx+c) = V with V holding the letters (sin x = A, A sin x = 1, sin 2x = A, cos x = A/2, sin x + A = 0, 2cos x = B).
  - Every value in one turn of x is built from the principal value p:
    - sin: p and π−p;
    - cos: p and 2π−p;
    - tan: p and p+π.
  - Each is then moved by whole periods of x (sin 2x = A gives 4 values).
  - The values are chosen as if the letters were positive. A line under the answer says "A value below 0: add a whole turn" (Degree: "add 360").
  - The Working shows: Solve, Principal value, In the range.
  - Example: solve(sin(x)+A=0,x) in Degree gives {sin⁻¹(A)+180, 360−sin⁻¹(A)}.
- **statpts in Degree (and Grad)** (cas_tools.c cas_statpts):
  - When x appears only inside sin/cos/tan, the calculus is done in radians and each x is given in degrees at the end. The Working says "Calculus in radians, x in degrees at the end" and ends "In degrees: x = 45, 135, 225, 315". A y that still holds sin/cos is shown as a decimal, because the radian form would be read in degrees.
  - Otherwise the angles are made radians, with one turn of x being 0 to 360 (cas_turn_hi).
  - Examples: statpts(sin x cos x) in Degree gives max (45, ½), min (135, −½), max (225, ½), min (315, −½); it used to give Math ERROR. statpts(3sin x−4cos x) gives max at 143.13°, min at 323.13°.
- **statpts on a product** (cas_tools.c):
  - Each factor of dy/dx is solved on its own. This fixes statpts(x²ln x): min (e^(−½), −1/(2e)).
  - zero_part now also takes a common x out of a non-polynomial top: x + 2x ln x becomes x(1+2 ln x).
- **The numeric fall-back** (cas_alg.c cas_solve_numeric) now finds roots that only touch the axis:
  - A golden-section search runs on |f| at each small local minimum.
  - The result is sharpened where f′ (by central differences) changes sign, so 1.000000016 snaps to 1.
  - A touching point where f is undefined is dropped silently, e.g. tan x cos x = 1 at 90°.
  - snap_root now also tries p/q·e and p/q·π.
  - Examples: solve(e^x=ex) gives {1}, solve(e^(x−1)=x) gives {1}, solve(ln x = x/e) gives {e}.
- **trigsolve's "small value" rule** (cas_trig.c): a point is added only if it is the smallest of its run, so solve(sin x = x) gives {0}.
- **transf** (cas_tools.c): the x-stretch pass solves at x = 1/10, so b·x stays within the principal range. A root that is a small fraction (of π) is made exact, so (10/7)sin⁻¹(sin(7/5)) becomes 2. sin x→sin 4x, ln x→ln 2x and cos x→cos(x/2) are now Stretch (x).

### 4. Evaluator
- **Overflow mid-way** (eval.c v_pow): a power whose value reaches 10^100 from finite inputs is Math ERROR ("The answer is 10^100 or more"). So 5÷e^(e^8), 1÷10^(10^3) and e^700÷e^700 are Math ERROR, not 0 or 1. The manual's error table says an intermediate or final result out of range is Math ERROR.
- **Relation characters get their own ASCII** (math2d.c m2_to_ascii):
  - ≠ is written "<>", and the store → is written "`>".
  - eval.c:
    - "!" is always n!, so "3! = 4" is 0 and "3! = 6" is 1;
    - "<>" is not-equal (registered in fn_cplx.c);
    - ">" before a variable is the relation, so "B > A" no longer stores;
    - the store is "`>". A plain ">" is still read as the store only before List, Mat, Vct or Dim(: no relation is written that way, and other apps' ASCII uses it.
  - cas.c: "!" is always factorial, and "<>" (and "!=", kept for typed ASCII) is not-equal.
  - fn_list.c: an unclosed list before "`>" ({1,2,3→List 1) still works.
- **∠ typed first** on an empty line straight after a result puts Ans in front (Ans∠3), as the OS does. This is the only calc.c change: 0x7F54 was added to auto_ans's operator list.

### 5. Untidy forms
- solve(cosh(x)=2) gives {ln(2−√3), ln(2+√3)}; solve(sinh(x)=1) gives {ln(1+√2)}; solve(tanh(x)=0.5) gives {ln(3)/2}. This applies when the value is a number (cas_alg.c solve_expr); with a letter it stays cosh⁻¹.
- solve(2^(x)=6) shows ln(6)/ln(2), and 2^(x+1)=5 shows ln(5/2)/ln(2). The display (cas_show.c ln_joined) now counts a number next to ln a/ln b as k ln b/ln b. The tree is unchanged.
- diff of a quotient takes a common e^u or x^n out of the top (cas_alg.c cas_top_common):
  - diff(e^x/x) gives e^x(x−1)/x²;
  - diff(xe^x/(x+1)) gives e^x(x²+x+1)/(x+1)²;
  - diff(x²/(x+1)) gives x(x+2)/(x+1)².

## Tests
- **wa1test:** 603 of 603.
- **The suites named in the brief:**
  - cqtest 397 of 397 (5 expected lines updated for item 5: sinh, cosh, tanh, diff(e^x/x), diff(e^(2x)/(x+1)); each read above);
  - rformtest 8 of 8;
  - cplxtest 2578 of 2578 (was 2576; +2 cases);
  - calctest 1858 of 2015 (baseline);
  - evaltest 20067 of 20076 (baseline; the 9 failures are the old sin π ones).
- **tests/run.sh:** all 35 suites ALL AT BASELINE, with wa1test added and the cplxtest baseline raised to 2578. Other harness tests: ineqtest 33/33, odetest 35/35, pftest 12/12, sertest 12/12, bintest 9/9, inttest 84/84.
- **fbtest 31/130 and formtest 312/486:** the same numbers on a clean export of HEAD 48608bc (built in /tmp), so those failures are not from wa1.
- **Frames changed, none of them a menu:**
  - homes4 r-form-descriptions: the new Form hint (checked by eye: two lines, no scroll bar);
  - homes4 r-form-working: the new Working lines (R sin(x+α)=…, R cosα=3, R sinα=4, R=5, tanα=4/3);
  - worktest t11: the same Working lines in Degree.

  All three change on purpose, for item 1.
- **Test files changed** to the new ASCII (the store is "`>", not-equal is "<>"), each read:
  - cplxtest.py: the relation cases, plus B>A as a relation;
  - evaltest.py: 3`>A;
  - gt4test.py: 4`>A and 3`>x;
  - listtest.py: {1,2}`>A;
  - mattest.py: [[1,2][3,4]]`>A;
  - fndisttest.py: @P= is fed as `>P;
  - ineqtest_cases.txt: <> for not-equal.
- **Calculator build:** PATH=…/toolchain/bin:$PATH ./build.sh cgos gives 0 errors and CGOS.g3a of 1,249,472 bytes. cas_alg.c needed M_PI / M_E defined for the cross compiler.

## NOT VERIFIED
- Nothing was tried on the calculator or on the TR emulator (CDP 9335 was not touched). The OS behaviours relied on come from:
  - intermediate overflow: the manual's error table;
  - ∠ → Ans∠: cx1's OS note;
  - "3! = 4" giving 0: cx1's note.
- The line under a letter-trig answer ("A value below 0: add a whole turn") is checked in sim --cas text only, not on a screen frame.
- The −R wording in the R Form Working ("No R>0 fits: write it as −(R form)") and the Degree statpts Working wording are my own; no mark scheme was checked for them.

## Left
- **Letter trig:** only the linear form fn(kx+c) = V is handled. Quadratics in the function with a letter (2sin²x = A sin x) still give principal values only.
- **Numeric fall-back:** it still searches only about ±1500.
- **transf:** a stretch combined with a translation that is not trig (x³ → 2(x+1)³−4) is still "Not Found". It is a refusal, not a wrong answer.
- **statpts in Degree:** when x also appears outside the trig, the Working shows dy/dx with π/180 factors.
- **R Form refusal message:** it names the forms with x even when the angle is 2x.
- **FEATURES live bug 5, still open:** ∫sec³x and tanⁿx (n>2), and limits at infinity.
- **Unit conversions (evx_units):** not in this brief.
