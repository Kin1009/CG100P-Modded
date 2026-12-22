# REPORT v1solve2: Solve a Question, the rest

Branch v1solve2 in ~/dev/cg100-addins-v1solve2, from main 905fcfd5 (Merge branch 'v1solve'). Part of 1.0.0.
Nothing was flashed, copied to a calculator, pushed, published or released. No other repository was changed and
no v1solve2 branch was made anywhere else (the giac build links the existing ~/dev/khicas-cg100-v1giac library,
read only).

## Inbox

~/dev/cg100/inbox-v1solve2.md did not exist at the start, before each item, or at the end (last read 17 Dec,
20:20, just before this report). No inbox notes were acted on.

## Result

- `cd cgos && tests/run.sh`: **ALL AT BASELINE**. New suite **v1solve2test 79 79** (run.sh and baseline.txt);
  v1solvetest stays 127 127.
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**,
  cgos/CGOS.g3a 1,900,908 B (under 2 MiB; batlogtest checks it).
- giac build (tools/build-giac.sh): builds, v1giactest 50 50 (it starts in cgemu); its static RAM ends at
  0x0817a7e0, **6,176 B** below 0x0817C000 (v1solve: 6,880 B; the carry store is the difference).
- SIM_VANILLA=1: Casio's screens are unchanged (every real-OS frame suite passes; docs/shots/v1solve2/03-home-plus-off.png).

The rules were v1solve's: no language model; every type checked on a real AQA question against its mark
scheme (minus signs checked on the page image, as pdftotext drops them); where a type cannot be sure, it says so
instead of answering.

## 1. Parts that are another type carry the last answer forward

**What was wrong.** Each type started empty. AQA 7357/2 Jun22 Q19: (a) is Forces on a Slope and finds a = 1.2
from the givens, (b)(i) is constant acceleration with that a; the student had to retype it, and had no hint that
it carried.

**What changed.** x_solve.c keeps a small carry store (24 named values, `xs_carry_*`): each solution leaves its
givens and its answers under shared names (the mechanics types share s, u, v, a, t, m, μ, g; Stationary Points,
Tangent and Area share the curve, Tangent's line goes to Area's "Line y="; the Binomial types share n and p, the
Normal ones μ and σ). A type opened after another fills the fields with those names and draws them in **blue**
until changed (x_eqx.c `carried[]`). A given is not overwritten by an answer. The store is cleared when Solve
a Question is left, and when a solution fails.

**How it was checked.** 7357/2 Jun22 Q19: slope (a) μ = 0.6934, BACK BACK, SUVAT: a = 1.2 shown in blue, t = 3.8
typed: s = 8.664 m (mark scheme: OA = 10 − 8.664 = 1.34 m). v1solve2test: carry answers, working ("v = 0 +
1.2×3.8"), the setup's blue a. Preview 18, 19.

## 2. More types (13), from each question's own words

The list now has 31 types. Each has a setup form in the question's language, its own search words, and the
answers and Working in mark-scheme order. Checked on these AQA questions (v1solve2test replays each one, answers
and Working lines):

| Type (list name) | AQA question | Mark scheme | CG100+ |
|---|---|---|---|
| Binomial Distribution | 7357/3 Jun24 Q15, B(48, 0.175) | P(X<10)=0.6742, P(X≥6)=0.8675, P(9≤X≤15)=0.4623 | same, as P(X≤k) from the cumulative tables, mean and variance |
| Correlation Hypothesis Test | 7357/3 Jun24 Q16, r = −0.45, n = 50 | cv 0.2787, reject H0 | same; the critical value is worked from n (t distribution) when not given |
| Triangle: Sine, Cosine Rule | 7356/2 Jun19 Q5 (B=25°, C=30°, a=40) | b=20.6, c=24.4, area 206 (×300: 61 900) | same at 3 s.f. |
| Arc and Sector (radians) | 7357/1 Jun19 Q3 | sector 6.4 | Arc 3.2, Sector 6.4, Segment, Chord, Perimeter |
| R sin(x+α), Max and Min | 7357/3 Jun25 Q10 | √29 sin(x+68.2°), max 19.6, min 8.8 at 21.8° | Max=19.585 at 201.8°, Min=8.815 at 21.8°; checks the expression is a sin x + b cos x and that F is monotone in it |
| Implicit Curve (tangents, stationary points) | 7357/2 Jun18 Q6, (x+y−2)² = e^y − 1 | (2, 0) | (2, 0); each point put back into the curve |
| Parametric Curve | 7357/1 Jun18 Q5 | dy/dx = −3×2^(2t)/4 | same; "No stationary points" only after a sign scan over t in −20..20 |
| Differential Equation (separable, start value) | 7357/2 Jun19 Q5; 7357/1 Jun24 Q20b | t² = (6x − 2ln x − 2)/x; h = 125e^(−3t/250) + 5 | the same forms (power form first, else solved and checked on the start values) |
| Connected Rates of Change | **not checked on an AQA question** (none replayed); the textbook case V = 4/3πr³ only | dr/dt = 1/(10π) | same, as dy/dx then the chain rule |
| Variable Acceleration (i, j) | 7357/2 Jun25 Q19b | v = 3t²i + (7t+4)j | same; c from the start values |
| Forces as Vectors: F=ma | 7356/1 Jun24 Q14 | R = 4i − j, |R| = √17 = 4.12 | same, with the angle, equilibrium force, a = R/m, v = u + at |
| Connected Particles: Pulley | 7356/1 Jun25 Q21 (buckets over a pulley); 7356/1 Jun19 Q15 (tow bar) | a = 3g/4, T = 7g/8; m = 2580 kg, T = 8856 N | same; the two equations of motion, then "Add (T cancels)" |
| Exponential Model (ln y against x) | 7356/1 Jun25 Q13c | A = 200.3, k = −0.08 | A = 200.33681, k = −0.08 |

Fixes made on the way: F=ma's u and t were read from the wrong rows (the heading row moved them), now rows
11–13; i/j vectors are written as the mark scheme does (4i − j, 3t²i + (7t+4)j, √(4²+(−1)²); no "1i", "+−3j",
"(12)i"); variable acceleration no longer shows the integrator's inner lines ("Take out 6: ∫t dx"); the pulley's
equations read 3.5a and 0.8M, not 3.5×a and M×0.8.

**A wrong-looking answer found and fixed (CAS display, cas_show.c):** a number times a power of a number was
written with nothing between them, so Parametric Curve's dy/dx −3×2^(2t)/4 showed as **−32^(2t)/4**, and
Newton-Raphson's f'(x) for 3^x + √x − 1 showed "23^x x ln 3". The × is now always written there (it was only in
the "as typed" mode before, NOV0FIX3), except before a root of a number (3√2 stays). Re-recorded: 3 opt1 screens
(nov4/q14bii#0 key 36 is that f'(x)).

## 3. The working the mark schemes give marks for

- **Partial fractions' identity and each constant** (7357/1 Nov20 Q9b, (2x²+x)/((x+1)(x+2)²)). Before: the answer
  only. Now the Working writes "2x²+x = A(x+2)²+B(x+1)(x+2)+C(x+1)", then "x = −1: 1 = A, so A = 1", "x = −2:
  6 = −C, so C = −6", "x = 0: 0 = 4A+2B+C, so B = 1", each value checked against the answer. Preview 20.
- **A quotient's d²y/dx² simplified** (statpts on e^(3x−5)/x²). Before: x^(−11)(6x⁷e^(3x−5) − 12x⁸e^(3x−5) +
  9x⁹e^(3x−5)). Now e^(3x−5)((9x²−12x+6)/x⁴): `cas_quot_tidy` (cas_alg.c) takes out the e^u of the top's first
  term and keeps the result only if it is numerically the same. Re-recorded with that reason: the cqtest line
  statpts(e^(3x-5)/x^(2)) and opt1 screens statpts key 14, nov5/q13#0 key 34. Preview 21.
- **Vectors given as columns** (7357/2 Jun25 Q14, velocity (40, 25) from 2.5 m up). Before: only U and θ, so the
  student had to type √(40²+25²) and tan⁻¹(25/40), and the answer had "No steps". Now Projectiles has
  **Across=** and **Up=** rows (the column's top and bottom numbers): across and up are worked apart as the mark
  scheme does: "Up: v² = 25²+2(−9.8)(−2.5) = 674", "Speed = √(40²+674) = 47.7 m/s" (mark scheme 47.7), with t, R
  and H. U/θ and Across/Up together say "Too Many Values". Preview 15–17.
- **Answers to the accuracy asked.** An **Accuracy:** row (All digits, 3/4/5 s.f., 1–5 d.p.) on Root, Normal
  Distribution, Constant Acceleration, Forces on a Slope, Moments, Projectiles and the new numeric types. The
  answers use it and the Working adds "name=value (3 s.f.)". Triangle Jun19 Q5 at 3 s.f.: b=20.6 (preview 25).
  The row is last on each form, so v1solvetest's key lists gained "EXE EXE" before Execute; same checks.
- **A test's conclusion in context.** The mark (E1/R1) needs the question's own words in the conclusion ("the
  proportion of faulty chargers has reduced"). Only the reader has them, and typing words on the calculator is
  not something a novice can do quickly, so the "___" stays, and the Working now says what to do: "Write ___ in
  the question's words (e.g. faulty chargers): the mark needs them" (Binomial, Normal and Correlation tests).
  Preview 24.

## 4. HOME search per type (decision for Sayer)

NORTH-STAR rule 2 (start from the question's words) says HOME search should find each type; rule 6 (less is
better) says HOME search should not grow by 31 rows that crowd out Casio's commands. What I did, as the middle
way that breaks neither: **only when HOME search finds nothing else**, it lists the Solve a Question types whose
words contain every word typed, whole words only (PULLEY, SECTOR, PROJECTILE, TOW BAR, MASS were "No Match";
INTEGER does not find "integrate"). EXE opens that type's setup, BACK goes to the types list. A search that
finds anything is exactly as before (opt1test's 1,500 search lists unchanged; two corpus screens re-recorded:
MASS and VELOCITY now list a type where they said No Match).

**The question for Sayer:** keep this fallback, or go further and list each type in every HOME search by its
words (more findable, but STATIONARY would then show the type beside statpts(), and the opt1 search lists would
all change)? My recommendation is to keep the fallback: it fixes the "No Match" dead ends, which were the real
rule-2 failures, and changes nothing else. Preview 11, 12.

## 5. Result paging

**What was wrong.** A tall answer row that did not fit was moved whole to the next page, leaving a gap that
looked like the end (Conditional Probability: (a), (b), then blank; (c), (d) only after DOWN).

**Casio's own screens** (the 28 Nov scrape of the real OS, ~/dev/cg100/emu/ref/scrape): Equation's Result is a
matrix of fixed-height cells, so it never has the problem; Calculate's history, which has rows of any height,
cuts the row at the screen edge (a tall fraction half shown at the top) rather than leaving a gap.

**What changed.** Solve a Question's Result does the same: a row that only partly fits is drawn cut at the bottom
edge (clipped, nothing over the tabs); DOWN brings it in whole. Only Solve a Question's Result (X_SOLVE): the
other Result screens are as before. Preview 22.

## Tests

- **v1solve2test.py** (new, 79 checks): 21 question-word searches for the new types; 21 AQA questions/cases,
  answers and Working (all of section 2 plus the carry, identity, d²y/dx², column-vector and context cases); no
  x^11 form; no 32^(2t); 3 s.f.; the cut row; Too Many Values; 9 HOME search checks (fallback, unchanged search,
  no match, EXE and BACK); + off TOOLS unchanged.
- **v1solvetest.py**: key lists gained the Accuracy row's two EXEs and Projectiles' two rows; NAMES lists the 31
  types (the UP-wrap check now ends on Connected Particles: Pulley). Same 127 checks.
- Re-recorded, each for the reason above: cqtest_expected.txt (1 line, d²y/dx²), opt1_screens.txt (5 sequences:
  statpts, nov5/q13#0 d²y/dx²; nov4/q14bii#0 the ×; nov4/q11b#2 MASS and nov5/q15aii#1 VELOCITY the fallback).

## Previews (docs/shots/v1solve2/, the sim, + on unless said)

01-startup.png (power-on start), 02-home.png, 03-home-plus-off.png (SIM_VANILLA), 04–07-poweroff-0..3.png (the
power-off frames: still, CRT, late, last): startup, HOME and power-off are not changed by this branch.
10-types.png (31 types), 11-home-search-pulley.png, 12-pulley-setup.png, 13-pulley-result.png,
14-pulley-working.png, 15-projectile-columns-setup.png, 16-projectile-columns-result.png,
17-projectile-columns-working.png, 18-carry-suvat-setup.png (a=1.2 in blue), 19-carry-suvat-result.png,
20-pfrac-identity-working.png, 21-statpts-d2y-working.png, 22-result-tall-row-cut.png, 23-parametric-3x2.png,
24-btest-context.png, 25-triangle-3sf.png, 26-fma-result.png, 27-varacc-result.png,
28-binomial-distribution.png, 29-rform-maxmin.png, 30-de-result.png.

## Real-calculator checks

Five "v1solve2:" lines added to ~/dev/cg100/DEVICE-TODO.md: HOME search fallback; Projectiles by columns;
the carry (Jun22 Q19); the cut row; time to result for Differential Equation and Implicit Curve, and the giac
build starting and running them.

## Files

cgos/src: x_solve.c/.h (13 types, carry, accuracy, identity, column projectiles, context hint), x_eqx.c/.h
(13 forms, Accuracy rows, Across/Up, carried fields in blue, cut row, xq_solve_at), catalog.c (search words,
HOME fallback), cas_alg.c/cas.h (cas_quot_tidy), cas_tools.c (statpts uses it), cas_show.c (the ×).
cgos/tests: v1solve2test.py (new), v1solvetest.py, baseline.txt, cqtest_expected.txt, opt1_screens.txt.
