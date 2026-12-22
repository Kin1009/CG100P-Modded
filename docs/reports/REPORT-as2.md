# AS2: Sayer's AS Double Maths check (3 Dec 2026)

89 exam-style questions (Sayer's homework styles first: inbox note 18:10) played on the simulator as key routes,
every answer checked with SymPy. Right and exact: **82/89 on main → 89/89 on as2**. Details:
~/dev/cg100/AS2-QUESTIONS.md (every question: keys, screen, Working, key count), ~/dev/cg100/AS2-ROUTES.md (the
phone sheet). Harness: ~/dev/cg100/as2/ (routes.py, keys.py, runall.py, before.txt / after.txt).

## Fixes
- CAS, Degree: sin/cos/tan of a number with an exact value are exact (cos 60 = 1/2), so the cosine rule typed with an
  unknown side solves exactly ({-3, 8}); before, surds containing cos(60) (cas_trig.c cas_trig_exact_values, cas_cmd.c).
- solve: a^(px+q) = b^(rx+s) by ln of both sides, exact (2^x = 3^(x-1): ln3/ln(3/2)); was a decimal (cas_alg.c ln_side).
- solve: hidden quadratics a^(kx+c) with a constant in the exponent (3^(2x+1) - 10 3^x + 3) are a quadratic in a^x
  (exp_unit / rewrite_exp); was a sign-change search costing 309M instructions on one key.
- diff(f, x, n): n-th derivative (was Argument ERROR); catalog hint shows "order" (tools/mkcatalog.py, catalog_data.h).
- integrate(f, x, a, K) with a letter limit: F(K) - F(a); and Casio's integral template inside an equation
  (cas.c parses integ(f, a, b)): the integral from 1 to K of 2x+1 = 18 gives {-5, 4} (was Syntax ERROR).
- factor(whole number): prime factors as a line (1681 = 41^2, 2047 = 23x89, "89 is Prime") for counter-examples.
- showthat for trig equations: tan = sin/cos, multiply by the bottom, sin^2 = 1 - cos^2 (or cos^2 = 1 - sin^2), divide
  by the constant, factorise (HW10 2a: 3 sin tan = 5cos - 2 to (4cos-3)(2cos+1) = 0); was Cannot Reach Form.
- Working rows for solve: "Take ln of both sides", "Let U = 2^x / A quadratic in U / Factorise / U =", "Let U = x^2"
  (x^4 - 5x^2 + 4), "Undo the log: 2x+1 = e^3"; the integral template keeps its Working (term by term, F(x),
  F(b) - F(a)) on every integral, not only when the curve crosses (calc.c integ_area).
- sim: SIM_MATHLOG=1 logs every expression drawn (m2_draw wrapped, sim/sim.c + build.sh): key-route tests read results.

## Tests
- New tests/as2test.py 43/43 (in baseline.txt). Updated: cqtest_expected (added Working rows only, each checked to be
  an addition), ux6test_hints (866: diff's order hint), tok_frames/diff-typed.png and ux2_frames/help-commands.png
  (the diff hint).
- tests/run.sh: every suite at baseline except puttest 19 of 20, which is 19 on main too (baseline stale).
  castest 3000/3000, cqsweep 298/298 (SIM_RAD), trigtest, tooltest, inttest, ineqtest, simulttest, odetest, pftest,
  sertest, rformtest all pass. formtest 481/486, the same on main.
- CGOS.g3a 1,337,268 B (./build.sh cgos).

## Not fixed
- tan(cos^-1(5/6)) is a decimal on the plain keys (the route types sqrt(1 - cos^2)/cos instead: sqrt 11/5).
- Vectors stay coordinate-by-coordinate in Calculate; proof by exhaustion by hand.
