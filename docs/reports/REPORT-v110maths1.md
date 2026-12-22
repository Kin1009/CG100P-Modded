# REPORT v110maths1: AQA A-level Maths Paper 1 (7357/1, pure) for CG100+ 2.0.0

Branch v110maths1. No other repo was touched, so there are no v110maths1 branches elsewhere. Nothing was flashed, copied to a
calculator, pushed or published. All sittings and tests are in the PC simulator: **none of this was run on a real calculator**.

## 1. Scores

Played as a student with no maths: start at HOME, type what the question prints, pick only what shares a word with the question or the
screen, press only what the screen says. A step that needs maths knowledge scores nothing. Marked from the mark scheme only.

| Paper | Before | After |
|---|---|---|
| June 2018 Paper 1 (sat before any source was read) | 38/100 | 91/100 |
| **AQA practice set 2, Paper 1: the honest score**, sat after the June 2018 fixes, nobody had fixed for it | **28/100** | 91/100 |

- The 28 is on an unseen paper with the June 2018 fixes already in. The two 91s are on papers that were fixed for. A third unseen
  paper would show how far all the fixes carry over; it was not sat.
- Every part before and after: [June 2018](../shots/v110maths1/june2018-before-after.png),
  [practice set 2](../shots/v110maths1/practice2-before-after.png).

## 2. What changed

All new screens: [new-forms.png](../shots/v110maths1/new-forms.png). In Dark, a light colour theme and Full Screen:
[themes-fullscreen.png](../shots/v110maths1/themes-fullscreen.png).

### Finding the tool

| What was wrong | What changed |
|---|---|
| PERCENTAGE ERROR, DIAMETER, SEQUENCE DEFINED BY, PROVE BY CONTRADICTION, MAXIMUM AREA, CONVEX, DOMAIN found nothing or the wrong tool | The search on HOME and in Solve a Question reads what a question's words mean, and puts that tool first |
| Signs such as Σ, \|x\|, >, ≥, ∫ can't be typed into a search | An empty search starts with nine signs, each with its name; every command follows, as before |
| fnrange() was called "Range on Interval" and didn't give a domain | "Domain and Range"; its Working has the domain |

### New types in Solve a Question

- **Largest or Smallest**: twelve shapes (rectangle in a circle, cylinders, boxes...), or your own two formulas. Gives the model in one
  letter, dy/dx = 0, the second derivative, the value.
- **Circle**: from an equation, a centre and radius, or three points; right angle, diameter, inside or outside; the chord, angle and
  segment where it cuts an axis.
- **Sequence**: p and q from three terms and the limit; or the nth term from Sₙ, and why it is arithmetic or geometric.
- **First Principles** and **Percentage Error**.

### Fuller answers in tools that were there

| Tool | Now also |
|---|---|
| Arithmetic Series | sums as printed, S₃₆=(S₆)², two answers with the smallest one named |
| Geometric Series | from any two terms, exactly; the sum from the nth term on. Rows renamed "nth term", "Sum Sₙ" |
| Exponential Model | y=c+Ae^(-kx); a time in hours and minutes; the limits of a model |
| Binomial Expansion | powers of x in the bracket; the integral of the expansion; too big or too small; why a value is not valid |
| Show That | rearranging to an iteration, ln on its own, sin(A-B) from sin(A+B), inequalities by contradiction |
| Parametric to Cartesian | (x-3)(y+5)=12, a circle's centre and radius; x and y in lower case |
| Tangent and Normal | the triangle with the axes |
| Sign Change | an end where f has no value is moved in, and said |
| Locate a Root | an iteration from g(x) alone |
| Trapezium Rule | the rectangles' totals, after the main method |
| Area Between, integrals | like terms first; (x+1)e^(x/2) by parts |
| Trig equations | sin, cos and tan of each root, exact, acute or obtuse. Not when the question has 2x in it |
| Trig Solve, 3x or 2x+30 in the bracket | the new range (0≤3x≤1080), every value of 3x in it, then "÷ 3" or "Subtract 30, then ÷ 2", then x |
| Trig Solve, tan with sin or cos | 2tan x=3cos x had no method lines. Now tan=sin/cos, the quadratic in sin x, the value that has no solution. tan x=2sin x is factorised, so sin x=0 is not lost |
| Recursion | "Period 4" under a table that repeats |

Trig Solve before and after: [trig-new-range.png](../shots/v110maths1/trig-new-range.png).

From the three earlier fix briefs (June 2019): points with a letter, sums with a letter limit in solve(), signs in the empty search,
DECIMAL PLACES leading to Casio's Display setting, exact ratios of a root.

### Wrong or broken, found on the way

- Circle: an equation typed with a small x gave "Not a circle in X and Y".
- By-parts Working showed "21(1+0)" for 2×1(1+0).
- Largest or Smallest: a cylinder with a known volume gave an error. It now shows r³=60/π, then r. All ten checked shapes agree with SymPy.
- Cube roots: 2×∛3×∛5 is now 2×∛15.
- Percentage Error ran off its row, so the number couldn't be seen.

## 3. How it was checked

- **v110maths1test** (new, 118 checks): questions from both papers replayed from HOME, against the mark scheme's answers and lines; ten
  shapes against SymPy; 26 searches from HOME and from Solve a Question; seven trig equations with 3x, 2x+30, 2x-40, x/2 or tan; + off shows none of it.
- The final frame of every part of both papers was looked at, before and after.
- `tests/run.sh`: all 155 suites at baseline, on this branch with main merged in, with the giac, HwBig and code map builds made here. v110filestest ran against a fresh build of the installer (`CU_INSTALLER`): the shared debug build it normally finds was rebuilt without `fromcalc`, so without that setting the suite fails on any branch.
- costtest: the same as main. Both have 145 keys over its old baseline, and the listed keys cost the same to within 0.1%.
- `./build.sh cgos`: 0 errors, 2,293,396 bytes (limit 3 MiB). The giac build also builds.

### Screens re-recorded

69 of the changed screens were compared side by side by eye, old and new. The rest changed for the same reasons.

| Suites | Why |
|---|---|
| worktest, nov2fix1test, nov2fix2test | Geometric Series: new row names, two more rows |
| homes2, homes3, homes4, pfix1, pfix3, tpl1, v101index | a small fraction in a Working line sits level with its text |
| ux2, ux7, pfix4, homes4 | x and y in lower case |
| pfix2, ux6, uxtest, toktest | "Domain and Range"; Show That's target can be left out |
| tpl1 | Trapezium Rule: rectangles |
| cqtest, v101worktest | exact ratios of a root; the new trig lines. All 49 changed cases have the same answers as before, and SymPy agrees with cqtest's |
| v110edexcel | Exponential Model has one more row; fractions |
| opt1test | search lists follow the new order; three Trig Solve screens. Recorded from this build, so it only guards later changes |

One nov3fix1 case goes past the two new rows of Geometric Series. One uxtest case changed: showthat(x) with one value is no longer an error, so the test uses showthat() instead.

## 4. What still loses marks, ranked

| Marks | Question | Why |
|---|---|---|
| 4 | Jun18 Q8a | show θ=2sin θ from two equal areas: Arc & Sector takes numbers only, nothing sets one area equal to another |
| 4 | Set 2 Q5a | sketch a curve and a line and shade the region: nothing the question's words lead to draws it |
| 4 | Jun18 Q14a, b, c | explain where a proof's steps come from (a printed diagram) |
| 2 | Set 2 Q13c(iv) | draw the cobweb on the printed graph |
| 1 each | Jun18 Q11a(iii); Set 2 Q7, Q9d, Q10a | one sentence of reasoning |

Start with the first two: they are whole question types. The third unseen paper should come before either, to find what is missing
more widely.

**For the student it is slower in one place:** Geometric Series and Exponential Model have more rows to go past before Execute.

## 5. Notes

- Inbox, 22 Dec 13:36 (Edexcel, GCSE and science are someone else's now): acted on. No work was done there, and edits in shared files
  were kept small.
- Inbox, 22 Dec 14:30 (Trig Solve's lines for 3x and 2x+30): done, for sin, cos and tan, in degrees and radians, with a test each.
- **For Criftal**: the forms count rows, so tests that reach Execute with DOWN need two more in Geometric Series and one more in
  Exponential Model and Circle. A new meaning for a search word goes in means[] in catalog.c. No faults were seen in the Edexcel, GCSE or
  science tools; they were not looked at.
- Two checks need a real calculator: how long Largest or Smallest takes, and how fast the empty search opens.
