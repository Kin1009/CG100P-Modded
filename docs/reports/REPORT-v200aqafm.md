# REPORT v200aqafm: AQA A-level Further Maths (7367), part of CG100+ 2.0.0

Branch v200aqafm. No other repo was touched, nothing was flashed, copied to a calculator, pushed or published. Everything here was done in the
PC simulator, and some of it again in the emulator of the calculator's processor. **None of it was run on a real calculator.**

## A better path first: Further Maths has to be a part

**The CGOS.g3a that people install can't be built from this branch yet: it is 131,668 bytes too large.** The code is 3,736,148 bytes, the loader copies
at most 3,604,480 to RAM, and main was full before this job began. So `./build.sh cgos` compiles everything and stops at the last step, the link.

- Nothing was left out to make it smaller, and there is no switch to leave Further Maths out. Squeezing can't find that much.
- It has to become a part in storage, which is what the v200core job is for. It is ready for that: all of the solver for Further Maths is in
  `x_further*.h`, `x_aqafm*.h`, `x_fstats*.h` and `x_fmech*.h`, called from one switch each (t_further, t_fstats, t_fmech). The core has to keep the
  forms' names, their search words and their pictures, so that HOME's search still finds them. The solver uses the CAS and the working's text
  helpers of x_solve.c, so those stay in the core, or a part may call them.
- **The build with giac, which runs from flash, has all of it today and builds** (`tools/build-giac.sh`).

## 1. The short version, for Sayer

Further Maths for AQA is now covered nearly to the end of the specification: 135 of the 139 points of Core, Mechanics and Statistics work, three
are awkward and one only gets part of the way (section 3). Type the question's own word on HOME, EIGENVALUES, REDUCTION FORMULA, TYPE ERROR, and the right
page is first. Everyday A-level words still open the A-level pages first.

| Paper | Before | After | Keys a mark |
|---|---|---|---|
| **7367/1 June 2022, unseen: the honest score** | not sat | **62** of 100 | 15 |
| **7367/2 June 2022, unseen: the honest score** | not sat | **61** of 100 | 14 |
| 7367/1 June 2023 | 45 | about 87 | |
| 7367/2 June 2023 | 54 | about 88 | |
| 7367/1 June 2024 | 64 | not counted again: nearly all the lost parts are right now | |
| 7367/2 June 2024 | 46 | the same | |
| 7367/3 Mechanics June 2024 (of 50) | 37 | about 49 | |
| 7367/3 Statistics June 2024 (of 50) | 31 | about 48 | |

How far to trust these:
- **62 and 61 are the numbers to believe.** Those two papers were sat once, near the end, and marked before anything they showed was fixed. What they
  showed is fixed since; the same two would now be about 91 and 89, but that only says the fixes work.
- "After" for the older papers is worked out from the parts that were lost and are right now. They were not sat again from the start.
- One marker, the same helper that made the fixes. A stranger will get less.
- The keys were not counted when the papers were sat before the fixes, so there is no before and after for whole papers. For 30 everyday tasks
  there is: **13 of them could not be done at all before**, and all 30 now take 1,055 keys, 35 each, words of the search included.

**What AQA needed that the MEI work (Y420 to Y432) didn't have**

- Pure: eigenvalues and M=UDU⁻¹, a determinant factorised by rows and columns, limits (l'Hôpital and series), inequalities with fractions, cubics and
  modulus, rational functions with their range found without calculus, conics and tangents to them, arc length and surface area, reduction formulae,
  Simpson and mid-ordinate, Euler and improved Euler, damping, the sech family, new roots, sums by differences with the least n.
- Statistics: Type I and II errors and power for Poisson, binomial and Normal tests, the exponential distribution, Yates' correction, the proofs of mean and
  variance, distributions that are part discrete and part continuous.
- Mechanics was nearly all there. New: a string that is let go or pulled along a rough table, two spheres that join, rev/min, a force without a mass.

**What still has to be done by hand**, most marks first:
- a sketch: the page says where the curve crosses, its asymptotes and turning points, you draw it;
- "explain" and "criticise the model" in the question's own context: the page gives the idea, the sentence is yours;
- a proof the page has no kind for (it does induction, de Moivre, reduction formulae, volumes, means and variances, inverse functions);
- the graph of y=|f(x)| or y=1/f(x): the Graph app draws it, no page explains it;
- one-mark questions that ask for a fact, and a matrix where an eigenvalue is used twice in one line of reasoning.

![new pages](../shots/v200aqafm/new-pure.png)

![new pages, applied](../shots/v200aqafm/new-applied.png)

![before and after](../shots/v200aqafm/before-after.png)

## 2. What was wrong, what changed, how it was checked

The check of every line is a question with its own numbers in `cgos/tests/v200aqafmtest.py`, typed from HOME, and its answer is worked out again without
the program, with SymPy and mpmath, in `cgos/tests/v200aqafm_check.py`.

### Wrong answers

| Was | Now |
|---|---|
| Matrices with a letter that commute only for some values: "do not commute" | "Commute when" and the equations for the letters |
| Maclaurin of a power of 1+sin x: "no value at 0" | the series |
| The limit of (sec x-cosh x)/x⁴: "No limit found" | the limit, with series or l'Hôpital |
| Area of a polar loop with r negative on the way: 0 | the area of the loop, and why |
| Two parallel planes: an angle of 0.000001° | "Parallel planes" and the distance between them |
| The general solution alone of a first-order equation: "No solution found" | the general solution |
| -6 after ≤ written as (-6) | -6 |
| E(18X⁻³) for a table of values: Math ERROR, because it tried x=0 as well | the answer |
| Variable Force with a force in x or t: "Until x", "Until v" were ignored without a word | the speed, the place or the time then, and the work done |
| Slope 0 with a coefficient of friction in Springs: Math ERROR | the rough table |

### Missing, and there now: Core

| What | Checked by the test named |
|---|---|
| Eigenvalues, eigenvectors, M=UDU⁻¹, Mⁿ with n a letter; a letter from an eigenvector | eigenvalues; a power of a matrix |
| Determinant factorised, each row or column operation on a line | factorise a determinant |
| The matrix of a 3D or 2D transformation, and a transformation named from its matrix | the matrix of a rotation |
| Limits, with x→0, a number or infinity | a limit |
| Inequalities: fractions, cubics, quartics, modulus; the answer also in set form | an inequality with a fraction |
| Rational functions: axes, asymptotes (oblique too), range from b²-4ac, the turning points without calculus | a rational function |
| Conics: asymptotes, tangents with a letter, shifts, stretches, reflections | a tangent to an ellipse; asymptotes of a hyperbola |
| Arc length and surface area, Cartesian and parametric | arc length; area of a surface |
| Reduction formulae: found by parts, checked with numbers, then used for the n in the question | reduction formula; a power of cos |
| Simpson, mid-ordinate (too big or too small, and why), from a formula or a table | four tests |
| Euler and improved Euler, from the first step or with the first step given | two tests |
| Damping: light, critical, heavy, the letter that makes it critical, greatest speed; a mass between two springs | damped motion; two more |
| sinh to coth, and the inverse functions: definition, domain, range, graph, **the derivative and the logarithm form proved** | sech; sin⁻¹; cos⁻¹; sinh⁻¹ |
| New roots, sums of powers of roots, a complex root given | equation with new roots; cubic with a complex root |
| Sums by differences, the sum to infinity, the least n | method of differences; the least n |
| Loci: a half-line's equation, regions, the least and greatest \|z\| and arg z | \|z\| and arg z on a circle; a region |
| Polar and Cartesian both ways, the conic named | a polar curve in x and y |
| z and z* in one equation, or two equations in z and w | two tests |
| de Moivre for cot nθ too, and cos nθ=k solved; roots of unity in both ranges of θ | three tests |
| dx/dt and dy/dt together, constants in them allowed | two equations with constants |
| A point or a line reflected in a plane, the foot of the perpendicular, a letter from an angle, a plane from three points | four tests |
| The general term of a Maclaurin series | the general term |

### Missing, and there now: Mechanics and Statistics

| What | Checked by the test named |
|---|---|
| A stretched string let go on a rough table, or used to pull something: where it slips, the greatest speed | two tests |
| Two spheres that join after an oblique impact, the energy lost, the impulse on each | two spheres that join |
| Work done by a force that changes with x, the speed at a place, the place at a speed; the same for a force in t | work done by a force in x; a force in t |
| rev/min, an impulse from F(t) without a mass, an inequality for a letter | older suites, v110fmmechtest |
| Critical region, P(Type I), P(Type II) and power: Poisson, binomial, Normal | three tests |
| Exponential: f, F, mean, variance, probabilities; everything in λ with the proofs when λ is a letter | two tests |
| Discrete uniform and rectangular: mean and variance proved with letters | two tests |
| Yates' correction for a 2 by 2 table | chi-squared, Yates |
| **Part discrete, part continuous**: a letter from the total of 1, E(X), Var(X), the median (also at a jump), E(g(X)), P with the ends counted or not | two tests |
| P(X=a given X>b) for a table | given X > 2 |

### Finding and reading

| Was | Now |
|---|---|
| EIGENVALUES, SIMPSON, REFLECT PLANE and others: nothing, or a graph | the right page first |
| Type of question names in MEI's words only | AQA's words too ("mid-ordinate", "damping", "rectangular", "power of a test"); MEI's all still work |
| Titles longer than the line, cut at the edge | shorter titles |
| Answers off the right edge (an eigenvector, a range) | they fit the line |
| The reduction formula took over 6 seconds on the calculator's processor | on screen at the first look after the key |

**A-level first.** 9,487 recorded searches were compared with main. For the A-level rows their order is the same in all but one, "oth", which now finds
coth first. "conic" still opens the Conic Graphs app.

## 3. The specification, point by point

The numbers are AQA's own (specification 7367, section 3.2 to 3.4). Discrete isn't in this job (v200disc).

**Core pure**

| Points | State |
|---|---|
| A1 induction (sums, divisibility, matrices, general terms, derivatives) | works |
| B1 to B11 complex numbers | works. B1 to B3: an equation with z* on its own needs conjg( from the Catalog |
| C1 to C11 matrices | works |
| D1 to D6 roots, sums, differences, Maclaurin | works |
| D7 to D10 limits, inequalities, modulus | works |
| **D11 graphs of y=\|f(x)\| and y=1/f(x)** | **awkward**: Graph draws them, nothing says which points to mark |
| D12 to D15 rational functions, range, conics | works; the sketch is the student's |
| **D16 transformed curves** | **awkward** for y=x and y=-x: the matrix has to be typed |
| E1 to E4 improper integrals, volumes, mean value, partial fractions | works |
| E5 derivatives of the inverse trig functions | works, proved |
| E6 to E9 inverse trig integrals, arc length, surfaces, reduction formulae, limits in improper integrals | works |
| F1 to F6 vectors | works |
| **G1, G3** polar coordinates and area | works |
| **G2 polar sketch** | **awkward**: a table of points to plot; Graph draws it in polar |
| H1 to H7 hyperbolic functions | works |
| I1 to I11 differential equations | works |
| J1 to J3 numerical methods | works |

**Mechanics**

| Points | State |
|---|---|
| MA1, MA2 dimensions | works |
| MB1 to MB4 momentum, restitution, impulse, F(t) | works |
| MC1 to MC7 work, energy, Hooke, elastic energy, power | works |
| MD1 to MD6 circular motion | works. MD5: "conical pendulum two strings" lists the A-level page Hanging from Two Strings first; "conical pendulum" is right |
| ME1 to ME6 centres of mass, toppling, couples | works |

**Statistics**

| Points | State |
|---|---|
| SA1 to SA7 discrete random variables, uniform with its proof | works |
| SB1 to SB5 Poisson, its test | works |
| SC1, SC2 Type I and II, power | works |
| SD1 to SD6, SD8 continuous random variables | works. SD1 part discrete: new. With a given F(x) that jumps: type f(x) and the jumps instead |
| SD7 rectangular, proved | works |
| **SE1 to SE5** chi-squared, Yates | works. **SE4** (which cell the association comes from) is **partly there**: the largest contribution is shown, the sentence is the student's |
| SF1 to SF4 exponential, proved | works |
| SG1 one-sample t test; SH confidence intervals | works |

"Works" means that a question of that point was typed in the simulator and gave the lines a mark scheme wants. It doesn't mean that every question ever set on it does.

Also: the new pages are in English in the other five languages (their words weren't translated).

## 4. The honest score

Written before anything the two papers showed was fixed (build ea2e097dd).

| 7367/1 June 2022 | marks | got | what happened |
|---|---|---|---|
| 1-4 | 4 | 3 | an eigenvalue used twice: nothing to type it in |
| 5 | 6 | 6 | |
| 6 | 8 | 8 | sech( couldn't be typed; done with 1/cosh. Fixed since |
| 7 | 9 | 9 | |
| 8 | 11 | 3 | no equation of a half-line, no least \|z\|. Fixed since |
| 9 | 14 | 7 | the polar area of 0. Fixed since |
| 10 | 12 | 4 | a letter from an angle, parallel planes, a reflection. Fixed since |
| 11 | 19 | 13 | springs on a slope, the greatest speed. Fixed since |
| 12 | 17 | 9 | roots given with negative angles. Fixed since |
| **total** | **100** | **62** | 957 keys, 15 a mark |

| 7367/2 June 2022 | marks | got | what happened |
|---|---|---|---|
| 1-5 | 8 | 8 | |
| 6 | 3 | 0 | mid-ordinate, under or over. Fixed since |
| 7 | 8 | 6 | letters in the fraction refused. Fixed since |
| 8 | 10 | 6 | the limit. Fixed since |
| 9 | 14 | 12 | the general solution alone. Fixed since |
| 10 | 7 | 6 | asymptotes as ax+by+c=0. Fixed since |
| 11 | 9 | 7 | |
| 12 | 11 | 6 | the proof of the volume formula. Fixed since |
| 13 | 16 | 10 | |
| 14 | 14 | 0 | a constant in dx/dt, dy/dt. Fixed since |
| **total** | **100** | **61** | 836 keys, 14 a mark |

"Fixed since" means the method was added for any numbers, not that question's.

## 5. Tests

- **New: `v200aqafmtest.py`, 208 checks.** 30 everyday tasks from HOME with their answers and their key counts (one that needs more keys later fails), 53 questions on
  new or mended methods, no garbled fraction on any of those screens, A-level first for ten searches, + off. `v200aqafm_check.py` works out all 83 answers again.
- On main's build 13 of the 30 tasks and nearly all of the methods fail.
- Raised: lettertest 3190 to 3342 (letters typed in the new forms), v200qpicstest 313 to 343 (their pictures). None lowered.
- Changed because a form got more rows: the last key of some questions in v110fmpuretest, v110fmstatstest and v110fmmechtest now goes to the Result tab instead of
  counting rows; their expected answers are the same. v110auditmathstest knows the new pages. Two search frames of pfix4test have the three new commands
  sech(, cosech( and coth( in them.
- costtest: 17 keys are slower than its baseline, the same 17 as on main.

- **What was run.** `cgos/tests/run.sh` in full, on a tree a few fixes older than the last one, with the giac build standing in for the CGOS.g3a that can't be linked (the same
  source, run from flash). Of 193 suites 181 were at their baseline or above it, all the screen suites among them. The other 12 failed on the stand-in, not on
  Further Maths: v1giactest, v101crashtest, v101pythontest, batlogtest, gint1test, py129test and latetest want a file the loader copies to RAM; v101tlbtest,
  v110colourtest, v200snaptest and v200animtest want the linker's symbols of the normal build; v200boottest allows 1.0 second to come on and from flash it takes 1.03
  (1.09 with the OLED theme). In v101crashtest one more check wants the normal build's own crash record.
- **After those last fixes** the suites they touch were run again and pass. The full run is made once more on the finished tree with **no** stand-in: the suites that load
  CGOS.g3a can't pass until the parts of v200core make it fit, so "ALL AT BASELINE" is **not** reached on this branch.
- Builds: the simulator, `tools/build-giac.sh`, `tools/build-codemap-test.sh` and `CG_ROM_MIB=8 ./build.sh hwbig` pass. `./build.sh cgos` has no compile error and no new
  warning, and stops at the link.
- In the emulator, with the giac build: eigenvalues, a rational function, damping, a determinant, chi-squared, a region of |z|, cos 3θ=1/2 and a reduction formula
  gave the simulator's answers. So did the last five (part discrete, sin⁻¹, the work of a force in x, E(18X⁻³) of a table, the points of a rational function), each
  within 1.5 seconds of the last key.

## 6. For the record

- Inbox: there was no note for this job.
- For Criftal: nothing was found in Edexcel, GCSE or the science tools.
- Branches in other repos: none.
- Checks that need a real calculator are in the maintainer's DEVICE-TODO list: how long the slower pages take, the new forms' rows, and the new pages after v200core
  has made them a part.
