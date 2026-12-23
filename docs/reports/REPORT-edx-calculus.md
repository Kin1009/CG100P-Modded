# edx-calculus: Edexcel A-level trig, calculus, numerical methods and differential equations

Branch `edx-calculus`, on main f22d3dd1 (v200snap). Papers used: 9MA0/01 and /02 of Jun22, Jun23, Jun24, and Jun23 9MA0/31 6(d), 6(e).
Nothing pushed, nothing put on a calculator. No exam text or scheme is in the branch.

**Of the 145 marks lost here, 124 are won back** (replayed in the simulator and marked against the schemes by the same person who
wrote the fixes: a second marker has not looked). Where the right screen is only found by a word the search does not know yet,
the mark counts here but needs the word (list below).

New suite: `cgos/tests/edxcalctest.py`, 59 checks from HOME, on the lost questions and on others with different numbers.
Pictures: [de](../shots/edx-calculus/de-r0.png), [trig](../shots/edx-calculus/trig-r0.png), [trapezium](../shots/edx-calculus/trap-r1.png),
[sector](../shots/edx-calculus/sec-r1.png), [stationary](../shots/edx-calculus/stat-r0.png), [model](../shots/edx-calculus/wave-r0.png),
[four forms in OLED](../shots/edx-calculus/oled.png).

## 1. Wrong or misleading, fixed
- integrate() with a letter in it no longer says "undefined between the limits"; a letter limit gives F(n)-F(1).
- Partial Fractions > Then: Integrate works with letters, and finds the letter from the integral's value.
- Area Between takes a second line. Stationary Points works in the letter typed, in Degree too, in a range of your choice.
- Fixed-point iteration says when the values have not settled, and where they go.
- dsolve() with T typed for t and no x solves in T (it took T as a constant).
- Connected Rates can answer "the rate of increase at x=10" with no rate given. The Differential Equation form does what the command does.
- R Form with a letter A and its greatest value. Binomial Expansion's Terms counts the terms.
- (sec(x/2)) squared, with the square outside; "8 x 4" keeps its times sign; first principles does sin and cos.
- Trapezium Rule takes letters among the y values.

## 2. Lost parts, before and after
Keys: HOME, CATALOG, the form's name, then the fields named. The exact keys of most are in the suite.

| Paper | Part | Lost | Won back | Where, and what it shows | Still lost, or needed |
|---|---|---|---|---|---|
| jun24-p1 | 10(c) | 5 | 5 | Area Between: 8x-x^(5/2), Line y=, 48-12x, 8x -> 384/35 |  |
| jun22-p1 | 10(b) | 2 | 2 | Connected Rates: 45+220e^(0.05x), Given: none, At x=10 -> 11 root e = 18.1 | the word "rate of increase" reaches it only through the list |
| jun23-p2 | 10(b) | 2 | 2 | Partial Fractions: Then Integrate, -3, 1, Integral=21 -> k in ln 5 |  |
| jun22-p2 | 6(a) | 1 | 1 | Stationary Points, From 0 To 20 -> 14.0 |  |
| jun23-p1 | 15(d) | 1 | 1 | Fixed-Point: "Not settled yet: more steps go to 1.968" |  |
| jun24-p1 | 3(b) | 1 | 1 | diff(x+tan(x/2)): (sec(x/2)) squared |  |
| jun24-p1 | 13(b) | 1 | 1 | integrate() with a in it -> a squared times pi/8 |  |
| jun23-p1 | 4(a) | 2 | 2 | Stationary Points, Typed is dy/dx, Small angles Yes -> -0.243 |  |
| jun22-p2 | 15(b) | 1 | 1 | Trig Equation: a line "Acute: ... Obtuse: ..." |  |
| jun22-p2 | 8 | 5 | 5 | Area Between: y written as a sum of powers first |  |
| jun22-p1 | 14(b) | 4 | 4 | Trig Equation: compound angles written out, tan 2x = root3/5 |  |
| jun23-p2 | 14(b) | 3 | 3 | Trig Equation: the quadratic in cos and its factors |  |
| jun24-p2 | 12(c) | 3 | 3 | Differential Equation: V=100/(e^(-5t/2)+4) |  |
| jun24-p2 | 15(c) | 3 | 3 | Implicit Curve, Meets again: y(y squared+60)=0, no real roots |  |
| jun22-p2 | 16(a) | 2 | 2 | Parametric Curve, At t: gradient -1/2, y-7=-(x-3)/2 |  |
| jun23-p2 | 5(a) | 2 | 2 | Stationary Points, Typed is dy/dx, Stationary at 3 -> k=12 with the substitution |  |
| jun24-p2 | 8(a) | 2 | 2 | Show That: 1-sin squared = cos squared, 2 sin x/cos squared x |  |
| jun24-p2 | 15(b) | 2 | 2 | Implicit Curve: gradient -2, y=-2(x-1) |  |
| jun22-p1 | 4(b) | 1 | 1 | integrate(): = ln(9) |  |
| jun22-p1 | 15(c) | 1 | 1 | Stationary Points in r: f''(r) |  |
| jun22-p2 | 4 | 1 | 1 | firstp(): dy/dx= named |  |
| jun23-p1 | 8(a) | 1 | 1 | Arc and Sector: r = 27.6/2.3 = 12 |  |
| jun23-p1 | 15(a) | 1 | 0 | diff() | the quotient is not put in the asked factorised form |
| jun23-p2 | 9(b) | 1 | 1 | Tangent and Normal: 25y-3x=150 ln 5 |  |
| jun24-p1 | 4 | 1 | 1 | firstp(): dy/dx= named |  |
| jun24-p1 | 5(b) | 1 | 1 | statpts(): -2(x+1)(x-4)=0 |  |
| jun24-p1 | 10(b) | 1 | 1 | Tangent and Normal: 12x+y=48; y = 8 x 4 - ... has its times sign |  |
| jun24-p1 | 14(b) | 1 | 1 | Differential Equation: r^(3/2)=5.4t+10 |  |
| jun24-p2 | 8(b) | 1 | 1 | Trig Equation: cos 2x(3 sin squared 2x - 1)=0; x=45 rejected |  |
| jun22-p1 | 16(a) | 5 | 5 | Parametric Curve: Area from x 0 to 4; the integrand in t, limits 0 and pi/4 |  |
| jun23-p1 | 12 | 5 | 5 | First Principles: sin x |  |
| jun22-p1 | 8(b) | 4 | 4 | Stationary Points, Show it is at: 26/(1+ln(x+1))-1 |  |
| jun22-p1 | 14(a) | 4 | 4 | Trig Equation, Show it is: tan x=3 root 3 |  |
| jun22-p2 | 9(a) | 4 | 4 | Sine or Cosine Model: greatest 50, y at 0 = 1, period 720 | search words needed (below) |
| jun23-p1 | 8(c) | 4 | 0 | - | nothing splits the figure into triangles and a sector |
| jun23-p2 | 13(b) | 4 | 4 | Binomial Expansion: Times 6x, 0.2 to 0.4 -> 0.03304 |  |
| jun24-p1 | 11 | 4 | 0 | - | nothing finds the 60 degrees from two arcs |
| jun24-p1 | 13(a) | 4 | 4 | By Substitution, Given as x= |  |
| jun22-p2 | 12(b) | 3 | 3 | Stationary Points: b squared-4ac, k <= 4/9 |  |
| jun23-p1 | 5(a) | 3 | 3 | Trapezium Rule, y values a,16.8,b,...: h, the rule, a+2b = 10 x Area - 124.9 | the student puts the area in |
| jun23-p2 | 4(b) | 3 | 3 | Exponential Model, From: Start value and rate | search words needed |
| jun23-p2 | 11(a) | 3 | 0 | Connected Rates gives the last step only | making V=200h from the picture is the marks |
| jun23-p2 | 14(a) | 3 | 3 | Trig Equation, Show it is, with A, B, C as letters |  |
| jun23-p31 | 6(d), 6(e)(ii) | 5 | 0 | - | "total 90" and hours to tens of hours are not explained (3+2) |
| jun22-p1 | 16(b) | 2 | 2 | Parametric Curve: 2pi+4 root 2 |  |
| jun22-p2 | 14(c) | 2 | 2 | Differential Equation: 30 minutes, limit 6 | search word "delay" needed |
| jun22-p2 | 16(b) | 2 | 2 | Parametric Curve, Cartesian: Find it |  |
| jun23-p1 | 4(b) | 2 | 2 | Tangent and Normal, Typed is dy/dx, At x 0, At y 3 |  |
| jun23-p1 | 8(b) | 2 | 2 | Arc and Sector: (pi-2.3)/2 = 0.421 |  |
| jun23-p1 | 13(c) | 2 | 2 | Sine or Cosine Model: 31+29cos(9t+180) |  |
| jun23-p1 | 15(b) | 2 | 0 | Stationary Points, Show it is at: refuses plainly | needs 15(a)'s form first |
| jun23-p1 | 15(e) | 2 | 2 | Root: Root to show 0.432 -> 0.4315, 0.4325 |  |
| jun24-p1 | 12(b) | 2 | 2 | R Form: Its greatest is 1500 -> A=1000, least 500 |  |
| jun24-p1 | 12(d) | 2 | 2 | Sine or Cosine Model least at t=6.67; R Form value 1032.6 |  |
| jun24-p2 | 6(b) | 2 | 2 | Show That: ln of each factor |  |
| jun24-p2 | 12(b) | 2 | 2 | Differential Equation, Find t when V=24 -> 43.0 minutes |  |
| jun22-p1 | 6(a) | 1 | 0 | - | no tool without the curve's equation |
| jun22-p2 | 9(b) | 1 | 1 | Sine or Cosine Model: "Why this model" |  |
| jun23-p1 | 13(d) | 1 | 1 | the same card |  |
| jun23-p1 | 15(c) | 1 | 1 | Root form, Iteration: how to draw the staircase in words | not drawn |
| jun23-p2 | 1(b) | 1 | 1 | Stationary Points: Concave, Convex lines | search word "concave" needed |
| jun24-p1 | 12(c) | 1 | 0 | - | "mid-April" is not said |
| jun24-p2 | 10(a) | 4 | 4 | Parametric Curve, At x 4, At y 2 -> t=-1, y=-3x/4+5 |  |

## 3. What changes for AQA too
- integrate() with letters, and of 1/(2x squared+x-1) and its like: were errors.
- First principles of sin and cos: was an error. dsolve() with T and no x: was a wrong answer.
- Trapezium Rule with letters: was an error. Show That of ln of a product: was "Cannot Reach Form".
- A times sign is printed before a number that was run into the one before it.
Everything else is for Edexcel only.

## 4. Search words wanted (homesearch.c was not touched)
| Word | Row |
|---|---|
| wheel, revolution, amplitude, periodic, tide | Sine or Cosine Model |
| cooling, temperature, starting rate | Exponential Model |
| rate of increase, rate of change | Connected Rates of Change |
| delay, time delay, long term, limit of the model | Differential Equation (Question) |
| concave, convex, decreasing | Stationary Points (Question) |
| normal meets again | Implicit Curve |
| obtuse | Trig Equation |
| straight line angle, semicircle | Arc and Sector |
| staircase, cobweb, 3 d.p. root | Root: Sign Change, Iteration |
| estimate integral, expansion | Binomial Expansion |

## 5. Left, most marks first
1. A shape split into a sector and triangles (Jun23 P1 8(c), 4) and two arcs of equal radius (Jun24 P1 11, 4).
2. Jun23 P31 6(d) and 6(e)(ii): the area is the total 90, and hours change to tens of hours (5).
3. The tank: dh/dt from dV/dt with V=200h made from the picture (Jun23 P2 11(a), 3).
4. A quotient's derivative in the factorised form asked, then x = ... from it (Jun23 P1 15(a), (b), 3).
5. Where f' < 0 from turning points alone (Jun22 P1 6(a), 1); "mid-April" (Jun24 P1 12(c), 1).
6. Not fixed: a sequence with cos(n pi/2) in Degree gives no warning; By Parts with a letter as "To" is left to letter-guard.
7. The staircase diagram is described, not drawn.

## 6. Checks
- AQA against main: 308 typed commands (diff, integrate, statpts, tangent, newton, showthat, trigsolve, dsolve and others; Rad and
  Degree), 0 differ in answer or Working.
- `v110edexceltest`: four of its replays have one more empty field to pass (the Tangent, Implicit, Partial Fractions and
  Exponential Model forms grew). What they check is the same.
- Add-in: 2,359,784 bytes on main (v200snap's own report), 2,433,972 here (+74,188). No new warnings, simulator and add-in.
- Every suite, on f22d3dd1: the script says **FAIL for one, v200snaptest, 26 of 52**. Its 26 misses all read "emu: not run":
  they need Go, the emulator and flash images that are not on this PC, and there is no result of main here to compare with
  (main's checkout is older than that suite). Its other 26 pass. No other suite is worse than main. 30 suites are short of
  the baseline exactly as main is on this PC, for the same reason: fndisttest mattest nov3fix1test ez2test theme2test
  v1giactest v1pwrtest v1mergetest v1hookstest v1graphtest v1hwtest onbtest v1insttest v101boottest v101settest v101darktest
  v101tlbtest v101insttest v101crashtest v110slidertest v103powertest v110searchtest v110filestest v110idletest
  v110colourtest v1g3dtest v101pythontest v200langtest v200boottest v200countrytest.
- The AQA comparison was made on d418fde3, before the last rebase; the suites were run after it.
- letter-guard was not in main yet: one more rebase is needed when it is.
Speed was not measured.
