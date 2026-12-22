# REPORT cq1: the CAS on ordinary A-level questions

Branch cq1 (from main 159ede6), 1 Dec 2026. Two commits: 377fde2, cf28ef7 (+ this report).

## What is done

All six items of the brief, and the sweep.

1. **solve( on a trig equation** (the unknown inside sin/cos/tan/sec/cosec/cot, no other letter) is handed to the trigsolve
   engine over one turn from 0 in the angle unit. solve(sin(x)=0.5) {pi/6, 5pi/6}; solve(cos(2x)=0.5) four roots;
   solve(tan(x)=1) {pi/4, 5pi/4}; solve(sin(x)^(2)=0.25) four roots; solve(2sin(x)cos(x)=1) {pi/4, 5pi/4}; Degrees: {30,150}.
   The Working starts "Every root in 0<=x<=2pi" (or 360). EXE alone on the equation gives the same (it runs solve().
   No roots in the turn: "No Solution" (an empty {} from any solve( now says No Solution too).
2. **factorthm** takes the factor as printed: x-1, x+3, 2x-1, 3x+2 (value b/a), and still the bare number. Working:
   Factor: x-1 / Put x=1 / f(1)=0 / "f=0, so by the factor theorem this is a factor: x-1"; f(-1/2)=25/2 when it is not.
3. **Numeric fall-back**: when no exact method works, solve( scans x from about -1500 to 1500 (close steps near 0) for sign
   changes, bisects, and writes each root exactly when p/q or a square root fits exactly, else to 10 figures.
   solve(e^(x)=x+2) {-1.84140566, 1.146193221}; solve(ln(x)=x-2) {0.1585943396, 3.146193221}; Working: "No exact method.
   Numerical: sign change search" (or "Found by a sign change search, then checked exactly" when every root came out exact,
   as solve(abs(x-2)=2x+1) {1/3}). Also exact now: a x^n + c = 0 (cube root of 2 instead of 1.2599), sinh/cosh/tanh
   equations through e^x (solve(2cosh(x)+sinh(x)=2) {-ln(3), 0}).
4. **Inequalities**: abs(x)>abs(x-2) {x>1}; sqrt(x)<x-2 {x>4}; abs(2x-1)<=x+3 {-2/3<=x<=4}; sin(x)>0.5 {pi/6<x<5pi/6}
   (one turn, Working line "One turn: 0<=x<=2pi", tan's jumps are critical values); e^(x)>3 {x>ln(3)} (it refused: the
   sign test read e^1000 as "no value"). Critical values come from the equation (1 and 3), then cas_ineq.c's sign test.
5. **Forms**: diff of a quotient is one fraction over the factorised bottom (diff((x+1)/(x-1)) = -2/(x-1)^2,
   diff(ln(x)/x) = (1-ln(x))/x^2, diff(cos(x)/(1+sin(x))) = -1/(sin(x)+1)); logs of whole numbers in one sum are shown as
   one log (diff(log(x)) = 1/(x ln(10)), solve(3^(x)=20) = ln(20)/ln(3), (ln 3 - ln 2)/2 = ln(3/2)/2); definite
   integrals tidy |number| and ln of roots and fractions (integrate(tan(x),x,0,pi/4) = ln(2)/2; sinh(ln 2) worked out);
   simplify( rationalises a surd or complex bottom (1/(sqrt(3)-1) = (1+sqrt(3))/2, 1/(1+i) = (1-i)/2), gives
   sqrt(x^(2)) = |x|, and tries trig identities one and two deep, keeping a result only when it is shorter
   (sin(2x)/sin(x) = 2cos(x), tan(x)cos(x) = sin(x), sec^2 - tan^2 = 1, cosh^2 - sinh^2 = 1).
6. **Integrals**: sqrt(a^2-x^2), sqrt(x^2+-a^2) and any sqrt(quadratic); cosh^2, sinh^2, sin^4, cos^4 (even powers by the
   double angle); x*sec(x)^(2), x*cosec(x)^(2) (parts); 1/(e^(x)+1) and any function of e^x (U = e^x); 1/(x^2 sqrt(x^2-1)),
   x^2/sqrt(a^2-x^2). Between limits: |f| is split where its inside is 0 (integrate(abs(x),x,-1,2) = 5/2, Working: the
   split, each part, Total); an infinite limit is the limit of F(x) (1/x^2 from 1: 1; e^(-x) from 0: 1; 1/(1+x^2) from
   0: pi/2), "Diverges" when F(x) grows (1/x, 1/sqrt(x), e^x), Working "As x->inf, F(x)-> 0". Every definite answer over
   a range of 200 or less is compared with Simpson's rule and refused if it disagrees. limit( also takes infinity and,
   when no rule fits, the values either side (limit(x*ln(x),x,0) = 0).

## The sweep (tests/cqsweep.py, 298 inputs against SymPy)

Run after fixes 1 and 2 and before the rest: 250 right, 1 wrong, 43 refused, 4 not checked (the checker's own fault).
Now: 296 right, 0 wrong, 0 refused, 2 "Diverges" (checked in cqtest).

Wrong answers found (all fixed):
- statpts(sin(x)): only {pi/2, 1} (3pi/2 missing). Now both, in Radians.
- (the brief's own: the four trig solves, factorthm with x-1 / x+3.)
- found by my own new tests while building: integrate(abs(sin(x)),x,0,2pi) gave 0 in the first version of the split
  (breakpoints came from the principal root only); solve(ln(x-2)<0) gave 2<=x<3 after my first change to the sign test (ineqtest caught it before any commit).

Refused, now answered (43): solve of abs(x-2)=2x+1, abs(x)=abs(x-2), abs(3x+1)=abs(x-5), log(x)+log(x+3)=1, e^(x)=x+2,
ln(x)=x-2, x*e^(x)=1, e^(-x)=x, x^(2)=2^(x), 2cosh(x)+sinh(x)=2; the inequalities abs(x)>abs(x-2), sqrt(x)<x-2, sin(x)>0.5,
abs(2x-1)<=x+3, e^(x)>3, abs(x-1)<abs(2x+1), cos(x)<=0, tan(x)>1; the integrals of 1/(1+e^(x)), sqrt(1-x^(2)),
sqrt(4-x^(2)), sqrt(x^(2)+1), cosh(x)^(2), sinh(x)^(2), sin(x)^(4), x*sec(x)^(2), 1/(x^(2)sqrt(x^(2)-1)), x^(2)/sqrt(1-x^(2)),
abs(x) and abs(x^(2)-1) between limits, sqrt(1-x^(2)) from 0 to 1, the eight with an infinite limit; limit(x*ln(x),x,0).

Forms changed after reading the sweep's answers: the list in 5, plus solve(x^(3)-2=0) exact.

## How to reach each thing, key by key (Calculate, extras on)

- Trig equation with EXE alone: SIN XTT RPAR SHIFT LPAR 0 DOT 5 EXE -> {pi/6, 5pi/6}; FORMAT opens the Working.
- solve(: CATALOG SQUARE (Algebra) > Solve Exact, the equation or inequality, EXE.
- factorthm(: CATALOG SQUARE > Factor Theorem, polynomial COMMA x-1, EXE (FORMAT: the Working).
- Derivative, simplify: CATALOG EXP (Calculus) > Derivative f'(x); CATALOG SQUARE > Simplify.
- Integral with an infinite limit: CATALOG EXP DOWN OK 1 DIV XTT SQUARE COMMA XTT COMMA 1 COMMA 1 EXP10 9 9 EXE -> 1
  (1E99 or more is infinity, as the OS's own distribution lists use; FORMAT: "As x->inf, F(x)-> 0").
- sim: SIM_WORK=1 SIM_CASTEXT=1 sim/build/sim --cas "solve(sin(x)>0.5)" (SIM_DEG=1 for Degrees).

## Tests

- tests/cqtest.py: 367 of 367 (new; cqtest_cases.txt / cqtest_expected.txt; golden + every answer checked by value
  against SymPy; line added to baseline.txt, where it runs golden-only because run.sh's python3 has no SymPy).
  Also run once on a simulator built with -fsanitize=address,undefined: 367 of 367.
- tests/cqsweep.py + cqsweep_cases.txt: the sweep (298).
- trigtest 40 -> 48 (4 cases added, radians and degrees), ineqtest 24 -> 33, inttest 66 -> 84. The old lines of the two
  expected files are unchanged (checked by script); the new lines were read by hand.
- Unchanged counts: tooltest 340 of 340 (one golden line updated: cpdf K*x^(2) on 0..3, the median is now exact
  (3/2)*2^(2/3) = 2.3811015779..., the decimal it had), fbtest 130, formtest 255 + 402, castest 3000, simulttest 12,
  odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8.
- cgos/tests/run.sh: ALL AT BASELINE (no number lowered; cqtest 367 367 added). costtest: 424 keys, 0 slower.
- Calculator build: no " error". CGOS.g3a 979,820 -> 1,002,660 bytes (+22,840).

## Lines added to files outside the package

- cgos/src/cas.h: after cas_rform's declaration: cas_angle_unit, cas_trig_half, cas_has_trig, cas_trig_radians,
  cas_solve_trig, cas_solve_turn, cas_solve_numeric, cas_tidy, cas_simplify_more, cas_one_fraction (10 lines with their
  comment); after cas_partfrac: cas_defint, cas_limit_inf, cas_limit_num (4 lines).
- cgos/src/cas_tools.c outside factorthm: `#include <stdio.h>` above cas_factorthm; in cas_statpts one line changed:
  `cx sol = cas_angle_unit ? cas_solve(g, s) : cas_solve_turn(g, s);` (the sweep's wrong answer).
- cgos/sim/sim.c: 5 lines in the --cas branch (SIM_CASTEXT: the answer in SymPy syntax on stderr).
- cgos/tests/README.md: the section "CQ1" appended. cgos/tests/baseline.txt: the line "cqtest 367 367".
- calc.c, eval.c, math2d.c and every screen file: untouched.

## Design notes for whoever is next in these files

- cas_solve is unchanged for trig (principal value). Putting the one-turn rule inside it changed three Formula Solver
  Working screens (vertical circle), so the rule lives in cas_solve_turn / cas_solve_trig, called by solve( (cas_cmd.c),
  cas_ineq.c, cas_statpts and cas_defint.
- cas_simplify is unchanged; simplify( calls cas_simplify_more (cas_alg.c). The engines still use cas_simplify.
- The joined log is display only (cas_show.c put_sum / put_factor, a stand-in symbol S_F0+14): trees and cas_text keep
  ln 2 + ln 5.

## NOT VERIFIED

- Nothing was run on the calculator. The numeric fall-back costs about 4000 evaluations of the equation plus 90 per
  root, the trig simplify up to 30 simplify passes on expressions of 80 nodes or less, Simpson's check 2000 evaluations:
  instant in the simulator, not timed on the real machine.
- Screens looked at as pictures: sin(x)=0.5 EXE and its Working, the 1E99 integral and its Working (three pages), a
  --cas sheet of seven results (ln(10), ln(20)/ln(3), the trig inequality). With SIM_VANILLA=1 the same keys give Syntax
  ERROR as before. Every other Working was read as text only (cqtest_expected.txt), not as a picture.
- The infinity glyph (7F 53) cannot be typed today: no key or Catalog row has it, and the line form (math2d.c, not
  mine) writes any such glyph as "?". integrate( and limit( accept the raw bytes, a lone "?", "oo", and a number of
  1E99 or more; only the 1E99 way was typed through keys.
- The papers and mark schemes under ~/dev/cg100/papers and PAPER-COVERAGE.md were not opened: the forms follow the
  brief's list and ordinary mark-scheme practice, not named questions.
- Gradians: only by reasoning (same code path as Degrees).

## What is left

- solve(cosh(x)=2) answers +-cosh^-1(2), not ln(2+-sqrt(3)); solve(2^(x)=6) answers 1+ln(3)/ln(2), not ln(6)/ln(2).
- simplify(sin(x)^(2)/(1-cos(x))) stays (wants 1+cos(x)); 1+tan^2 shows as 1/cos^2 (the CAS has no sec to show).
- diff(tan(x)/x) comes out as (x-cos^2 tan)/(x^2 cos^2); a quotient's top is not factorised (x e^x - e^x, not e^x(x-1)).
- The numeric fall-back misses roots that only touch the axis, and anything beyond about +-1500; with another letter in
  the equation there is no fall-back.
- A trig equation with another letter, and statpts in Degrees, still use the principal value.
- trigsolve-style intervals for solve( (solve(sin(x)=0.5, x, -pi, pi)) are not taken: use trigsolve(.
- limit( at infinity is found from values (exact only for 0, p/q, a part of pi, atan and tanh ends).
- A Catalog row or key for the infinity glyph, and its line-form name, belong to catalog / math2d (not this package).
- Integrals still refused: odd powers of sec, sqrt(quadratic) times x^n beyond the two forms above, general trig
  substitutions, tan^n for n>2.
