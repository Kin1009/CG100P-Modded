# REPORT wk1: Working for every AS2 question (3 Dec 2026, 20:34-21:02)

Sayer: "the point of CG+ is not just the answer but the METHOD". AS2-QUESTIONS.md now: **89/89 right+exact (unchanged),
Working for all 89: 83 in Calculate's TOOLS > Show Working, 6 in the app's own Working** (was 61 + 6, 22 with none).

## One mechanism
Every new page is logged with `cas_work` / `cas_work_text` (the same Working lines, look and TOOLS > Show Working as the other
tools). New file `cgos/src/cas_wk1.c`; commands registered in cas_cmd.c and the catalog (search + TOOLS > Algebra / Calculus):

| Questions | Command | Working |
|---|---|---|
| T16 | `cosrule(a,b,C)` | c² = a²+b²-2ab cos C, substituted, 49+64-56, c² = 57, c = √57, 7.55 (3 s.f.) |
| T20 | `cosrulea(a,b,c)` | largest angle opposite the longest side, cos C = (a²+b²-c²)/2ab substituted, obtuse, C = cos⁻¹(..) |
| T19 | `trisin(a,b,C)` | Area = ½ab sin C, substituted, sin 120° = √3/2, area, 3 s.f. |
| T15 | `trigexact(cos x=5/6)` | sin²x+cos²x = 1, sin x = √(11/36) (acute), tan = sin/cos (also from sin or tan) |
| Q10 | `quadtp((p,q),(x,y))` | y = a(x-p)²+q, through the point, 36a+18 = 0, a, y expanded |
| D13 | `gradpt(f,k)` | dy/dx, dy/dx = k, x, y, the point |
| D11 | d²/dx² template | dy/dx, d²y/dx², at x = 4 (calc.c deriv_tangent: the evaluator rewrites deriv2( to a slot, read back) |
| D5 | (route only) | the d/dx template already had tangent + normal; the table's route ran TOOLS twice |
| E13, E14 | `linmodel(1 or 2, gradient, intercept)` | log y = log a + n log x (x log b), n / b = 10^m, a = 10^c, the model |
| V1, V3, V6 | `vmag(a)`, `vmag(A,B)`, `vmag(a,L)` | √(3²+(-4)²) = √25 = 5, unit vector; AB = OB-OA; L/|a| × a |
| V4 | `vratio(A,B,m,n)` | AB, AP = m/(m+n) AB, OP = OA + ¼AB |
| V5, V8 | `vpar(u,v)` | ratios equal (or "no j part, so ... = 0"), K, check u = λv |
| V7 | `vpgram(A,B,C)` | AD = BC, OD = OA + BC |
| V2 | `vangle(a,(1,0))` (existing) | a.b, |a|, |b|, cos θ |
| P1, P5 | `cexample(f)` | N = 1, 2, ... (P = primes when the letter is P): first 5 cases, "6 to 39: all prime", the failing value = its factors |
| P2, P4 | `nproof(f)` | expand; every coefficient shares g: "= 3(N+1): a multiple of 3"; else N(N+1) even (when it applies) and the cases N = 2M, 2M+1 as 2(..)+1 / 2(..): Always Odd / Always Even |

Vectors also got a home with the existing vector setups: Calculate > Vector tab > TOOLS > Lines & Planes now lists
Magnitude, Unit Vector / Distance AB / Divide AB in m:n / Parallel Vectors: Find k / Parallelogram: 4th Corner (x_eqx.c forms;
Result tab + its Working).

Honest limits: nproof only for polynomials in N with whole-number coefficients (multiple-of-g, or odd/even by parity cases);
cexample tests "is prime" only, N up to 2000; trigexact for an acute angle; vpar uses the first two parts (2D, or 3D by those).

## Also fixed
- catalog.c: the hint bar kept the help row in an int8_t; 136 rows now, so rows past 127 (intform, meanval, rmsval, deprop...,
  smallangle) lost their hint. int16_t.
- Search collisions avoided (names/labels/keywords chosen so AREA still finds integrate, TANGENT the sketch, SEC sec x).

## Tests
- New `tests/wk1test.py` 39/39: every new Working page (text drawn), the five Vector setups' Working, two error reasons.
- All suites at baseline (tests/run.sh). Updated, after looking: homes2 popup frame (10 items, scrollbar), ux2 help frames and
  pfix1 search-ANGLE (scrollbar thumb only: longer lists), ux6 hints (new commands; linmodel's P/Q notes), uxtest BAD case
  linmodel(1,2,3) is now valid (gradient/intercept) so linmodel(1,(1,2)); uxtest diff() expectation (as2 gave diff an order).
- as2/runall.py: all 89 re-run; the 67 untouched routes give the same screens as as2's after.txt; screens in as2/after-wk1.txt.
- ./build.sh cgos: CGOS.g3a 1,355,204 B.
