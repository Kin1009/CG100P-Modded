# FB1: Free Body (PG03), report

Branch `fb1` (from main 3a95174), 29 Nov 2026. Built and tested on the simulator and with a
calculator build. No calculator or USB touched, nothing pushed. Worked alone.

## What it is

**Free Body** is a new entry in Equation > TOOLS > Formula Solver > Mechanics (CG100+ extras only).
The student lists the points, the forces and the equations a mark scheme would write. Each
equation is one numbered line written as a student writes it, and the CAS solves them exactly,
letters left as letters.

    M(A): T sin 30°×4=5G×2
    R(↑): T sin 30°+Y=5G

New files: `cgos/src/x_freebody.c` / `.h` (engine, then the screens), `cgos/tests/fbtest.c`
(host harness), `fbtest.py`, `fbtest_expected.txt`, `fbtest_screens.txt`.

Lines changed in `x_formula.c` (the menu hook, nothing else):
- line 11: `#include "x_freebody.h"`
- in `x_formula_menu`: `popitem_t it[XF_NFORMS + 1];`
- line 1411: `if(c == 0) it[n] = (popitem_t){ "Free Body", NULL, 0 };`
- `popup_list(title_of[c], it, n + (c == 0), ...)`
- line 1416: `if(r == n) return x_freebody();`

## How to reach it and the keys

Equation app, **TOOLS**, **1** (Mechanics), then the **B** badge (the fraction key) or UP, EXE.

The screen is one list in the Solver's style (blue title, black lit row, Execute button,
Setup/Result tabs):

    A (0, 0)                 points
    + Point
    5G ↓ at C                forces
    R ↑, F → at A, µ=1/2
    + Force
    1. M(A): ...             equations as written, numbered
    + Equation
    [Execute]

- UP/DOWN move. EXE/OK on a "+" row adds one; on an existing row it edits it (an empty line
  keeps the old value); DEL removes it. LEFT/RIGHT slide a long lit row.
- NEXTTAB or Execute solves. On the result: UP/DOWN scroll, LEFT/RIGHT slide wide rows,
  FORMAT (or TOOLS/EXE) shows the Working, BACK returns.
- TOOLS: Diagram, Solve For (ticks), g=9.8 (off: G stays a letter), Two Bodies, New Problem.
- Letters with ALPHA; θ is SHIFT 2; "=" is SHIFT (. G is g. The problem is kept while CG100+ runs.

**+ Point** (named A, B, C ... in order; rename by editing):
1. Coordinates (x, y)
2. On a Rod: Distance Along (rod from, rod to, distance)
3. Distance and Angle (from a point, distance, angle to the horizontal)

**+ Force** (each asks "Acts At", then its size; with Two Bodies on, also Body 1 / Body 2 / Joins 1 and 2):
1. Weight (down)
2. Force: direction → ↑ ← ↓, an angle from it, anticlockwise or clockwise
3. Contact: normal reaction (default letter R), which way the normal points (floor, wall,
   slope at an angle), then Smooth or friction either way (shown as arrows), its letter
   (default F) and µ (empty: unknown)
4. Towards a Point (a string; "Joins 1 and 2" makes it pull both ends)
5. At Right Angles to a Rod (a peg; the two sides shown as arrows)
6. Components X, Y (a hinge; numbers give a force in i, j)
7. Couple (anticlockwise is positive)
8. Vertical (Plan View): for a lamina on supports, the points being a plan

**+ Equation**:
1. Resolve Horizontally, 2. Resolve Vertically, 3. Moments About a Point, 4. F=µR at a Contact,
5. Resolve Along a Slope, 6. Resolve at Right Angles to It, 7. Type an Equation,
8. Total Contact Force (size given: an equation R²+F²=70²; empty: its size and direction are found),
9. Total Moment (a couple: size given, or found with its sense in words),
0. Condition ≥0 (a range), A. Slide or Topple, B. Show That (the printed result),
C/D. Moments About a Line Along x / y (plan view).

**Solve For**: with nothing ticked the unknowns are the forces named by one letter (not G, M, W)
and the unknown µ; then, while there are more equations than unknowns: a letter typed as µ, the
angle letters, W or M as a force, other letters (x first). Only letters that are in the chosen
equations. Up to 6 unknowns.

## What the engine does

- Every force becomes exact components; beside them the text a student writes ("T sin 30°", "5G").
  An equation's positive terms go on the left, negative on the right. Signs are read at sample
  values of the letters (positive, angles acute).
- Moments are written force × distance: "W×A cos θ" along a rod placed by its angle, "N×3" for a
  force at right angles to the rod, "15×(4 cos θ-sin θ)" from coordinates.
- Solving: an equation with the fewest unknowns is solved for one it is linear in and the result
  put in the others (each kept as one fraction); a quadratic takes its non-negative root; an
  angle left last is found from a sin θ + b cos θ = 0 as tan θ (exact), else numerically.
- Answers are tidied to the mark schemes' forms: common factors cancelled, sin/cos as tan,
  surd bottoms made rational, exact value then " =decimal" (5 figures).
- After the unknowns: at each rough contact without F=µR the tool gives least µ ("F≤µR: µ≥..."),
  or the check with numbers, or a range for the one letter left (for an angle: where the sign
  changes between 0° and 90°, with the exact tan); Slide or Topple compares F with
  µR at the point of toppling; a couple is given with its sense in words; Total Contact Force gives
  size and direction; Show That says "As printed:" when its own answer equals the typed result, or
  when the typed equation is one of the chosen lines rearranged.

## Worked examples (output of tests/fbtest.py -v; the same lines appear on screen)

**1. Rod hinged at a wall, held by a string at 30° (hinge reaction).**
Keys after entering: points `EXE 1 0 EXE 0 EXE`, `EXE 1 4 EXE 0 EXE`, `EXE 1 2 EXE 0 EXE`, `DOWN`;
weight `EXE 1 3 5 ALPHA , EXE`; string `EXE 2 2 ALPHA ÷ EXE 3 3 0 EXE 2`; hinge `EXE 6 1 EXE EXE`;
`DOWN`; `EXE 3 1` (moments about A), `EXE 1`, `EXE 2`, `EXE 8 EXE` (total force at the hinge); NEXTTAB.

    1. M(A): T sin 30°×4=5G×2
    2. R(→): X=T cos 30°
    3. R(↑): T sin 30°+Y=5G
    From 1: T=5G      From 2: X=5√3G/2      From 3: Y=5G/2
    T=5G =49    X=5√3G/2 =42.435    Y=5G/2 =24.5
    Total force=5G =49
    30° to horizontal, up and to the right

**2. Ladder, smooth wall, rough ground (least µ), letters.**

    1. M(A): N×2A sin θ=W×A cos θ
    2. R(↑): R=W
    3. R(→): F=N
    R=W   F=W/(2tan θ)   N=W/(2tan θ)
    F≤µR: µ≥1/(2tan θ)

**3. y421 jun19 Q13a, step-ladder (two bodies, moments on each, show T).**

    1. Body 2 M(A): S×4A sin θ=T×A cos θ
    2. Body 1 M(A): W×2A sin θ+4W×(4A-x) sin θ+T×A cos θ=R×4A sin θ
    3. R(↑): R+S=W+4W
    T=W(A+2x) tan θ/A
    As printed: T=W(1+2x/A) tan θ

**4. y421 jun23 Q11a, prism against a wall, friction at both contacts (show P).**

    1. R(→): F+N=P      2. R(↑): R=15+H      3. F=R/2      4. H=N/2
    5. M(A): 15×(4 cos θ-sin θ)+P×3 cos θ+H×12 cos θ=N×12 sin θ
    P=(95 sin θ+40 cos θ)/(16 sin θ-13 cos θ)        As printed

**5. y431 Nov20 Q5c, limiting friction, find θ.**

    1. M(A): T cos θ×6A/5 cos 60°+T sin θ×6A/5 sin 60°=3GM×A cos 60°+GM×2A cos 60°
    2. R(→): F=T sin θ     3. R(↑): T cos θ+R=3GM+GM     4. F=3R/4
    From 4: tan θ=3/(4(18√3-25))
    θ=6.923°

**6. y431 Nov21 Q2, ladder with the contact forces given (W, µ, θ).** No Solve For step needed.

    1. R(→): F=20   2. R²+F²=70²   3. R(↑): R=W   4. F=µR   5. M(A): 20×2A sin θ=W×A cos θ
    R=30√5 =67.082   F=20   µ=2√5/15 =0.29814   W=30√5 =67.082   θ=59.193°

**7. y421 jun19 Q1, three forces form a couple.**

    1. R(→): 1+K=4          K=3
    M(O)=2×3-K×4            M(O)=-6        Couple: 6 clockwise

**8. Block pushed at the top: slide or topple.**

    1. M(A): 20=P×4   2. R(→): P=F   3. R(↑): R=20
    P=5  R=20  F=5     About to topple: F=5, µR=8     F<µR: topples first
    (with letters: "It topples first if µ>B/H")

**9. Others in the test file:** beam on two supports with letters (R=W(5L-4X)/(2L)), lamina on
three supports (P=Q=W/4, S=W/2), a couple balancing two forces ("Couple: 15 anticlockwise"),
rod hinged at a wall with a string to a wall point (T(3/5)×2=40; hinge 100/3 N at 36.87°), block on
a rough slope (R(perp): R=5G cos 30°; R(along): P+F=5G sin 30°), rod on a smooth peg, smooth ring
with the same tension, plank range from R≥0 ("R≥0: X≤13/3"), block on a floor ("F≤µR: does not
slide"), A-frame with hinge force.

## Past-paper parts

Answered (each is a case in tests/fbtest.py, values checked against the mark scheme):

| Part | Marks | What the tool gives |
|---|---|---|
| y421 jun19 Q13a | 7 | both moments lines, R(↑), T, "As printed" |
| y421 jun23 Q11a | 8 | R(→), R(↑), F=µR twice, M(A), P in the printed form |
| y431 Nov20 Q5c | 7 | the four lines, tan θ exact, θ=6.923° (scheme 6.92) |
| y431 Nov21 Q2 | 7 | W=30√5, µ=2√5/15, tan θ=3√5/4, θ=59.193° |
| y421 jun19 Q1a, Q1b | 2+3 | k=3; 6 clockwise |
| y421 jun24 rod on a peg (a), (b) | 3+5 | N=15.014; µ≥0.4018 (scheme 15.0, 0.402) |
| y421 jun25 rod and string (b), (c) | 2+4 | T=9.449; total contact force 24.424 (scheme 9.45, 24.4) |
| y421 nov20 forces forming a couple (a), (b) | 4+3 | F=i-3j, √10, direction; couple 5 anticlockwise |
| y421 nov20 Q9 (a), (b) | 4+6 | T=2W/sin θ, µ≥2/(3tan θ); with the 2.4a figure µ=1/2 (scheme 0.5) |
| y431 jun22 Q4 (b), (c) | 4+4 | the M(B) line, "As printed: 25R+3675x-16T=19110"; x=4.3061 at T=720 (scheme 4.3061) |
| y431 jun24 Q6a | 2 | x=4.4 |
| y431 jun24 Q6c (i), (ii) | 5+2 | the scheme's three lines, both F=µR, "As printed: U²-6U+1=0", U=3-2√2 =0.17157 (µ typed as the letter U so the printed equation can be typed) |
| y421 jun23 Q11b, first half | 2 of 4 | Condition ≥0 on P: "P≥0: θ>39.094°", "where tan θ=13/16" |
| y421 jun22 square lamina on two planes (b), (c) | 5+2 | M(A) line, "As printed: (4+2√3) sin θ-2 cos θ=1", θ=22.435° (scheme 22.4); (a) gives N at B = W/2 from R(→), R(↑) |
| y431 jun19 Q6d | 3 | tan θ=5/12, θ=22.62°, "F>µR: slides first" |

The first five rows are the brief's named parts; their key sequences are in the screen tests
(step_*, q11_*, q5_*, nov21_*, couple_*), so the whole flow runs on the simulator.

Not answered, or only partly:
- y421 jun23 Q11b, second half (θ below 76°, from the centre of mass being over the base): a
  geometry argument, not an equation of the forces.
- y421 jun19 Q13b, c (elastic rope, maximum of x): not statics lines.
- In y431 jun22 Q4b the moments line is written with the rope's two components
  (T(7/25)×48/25 ... T(24/25)×64/25), not the scheme's T sin θ(3.2); it is the same equation and
  the printed form is confirmed.
- Radial F=ma, Eliminate as a menu item, step-edge contact with a shared µ picked from a list,
  three-dimensional problems: not built. A step edge can be entered as a contact with its normal
  at right angles to the rod.
- The other parts of PG03's 67 were not tried one by one.

## Tests

- `tests/fbtest.py`: **130 of 130**: 29 problems (answers compared with SymPy/hand values at random
  letter values, plus the lines that must appear), the full Working text against
  `fbtest_expected.txt`, 99 screen hashes (each screen was looked at) and the SIM_VANILLA check.
  `--engine` runs the host part only.
- `tests/fbtest.py --fuzz`: 3000 random problems (half with wrong point and force numbers and
  broken texts) through the address/undefined sanitizer build: 12 of 12 runs clean. It found
  and fixed three out-of-range reads; a problem that cannot be worked now ends in "Syntax ERROR",
  "Math ERROR", "Memory ERROR" or "No Solution".
- `tests/run.sh`: ALL AT BASELINE (simtest 265, disttest 547, gttest2 539, eqtest 239, stattest 486,
  evaltest 20067, calctest 1707, fndisttest 1815, vartest 89, catalogtest 655, settingstest 293,
  mattest 3366, fntest 1852, stattest2 85, numineqtest 191, recurtest 2650). baseline.txt unchanged.
- formtest 237 of 237 (one hash updated after looking: the Mechanics list's scroll bar is shorter
  with the new row), tooltest 149 of 149, ineqtest 24, trigtest 40, simulttest 12, odetest 26,
  pftest 12, sertest 12, bintest 9, rformtest 8: all as before.
- `tests/fbtest.py --keys`: 400 random key sequences on the screens (from an empty problem and
  from three filled-in ones) with a sanitizer build of the simulator: 400 of 400 clean.
- Calculator build: no errors or warnings. **CGOS.g3a 816,272 -> 864,448 bytes (+48,176).**

## Things to know

- The Working lines are kept in the tool's own list (fb_row: text, CAS expression, tail), not in
  cas_work: a written moments line is longer than cas_work's 71 bytes and a problem has more than
  24 lines. They are shown with the same viewer (working_view).
- G is always g. With g=9.8 on (the default) the lines keep "5G" and the answers add the value.
  Do not name a force G; M and W are taken as givens unless ticked in Solve For.
- Typed angles are in degrees; a letter is an angle as it stands. Numbers inside sin( ) in a typed
  distance are degrees too (1.5/sin(25)).
- Signs on a line are read with letters positive, angles about 30° and later letters a little
  smaller than earlier ones (so 4A-x is positive). An unusual figure can put a term on the other
  side; the equation solved is still exact.
- A friction force drawn the wrong way comes out negative.
- Answers holding sin 25° are shown as their value only; with a found angle the other answers
  become decimals (T=3.4679GM).
- The Working viewer uses the large font (20 characters a row), so a numbered line is broken
  after "M(A):" and before an = or a +, as it would be written on two rows.
- The list's rows and the equations' lines are made once when the problem changes (two CAS
  passes), not on every key press. Solving a five-unknown problem with angles has not been timed
  on a calculator.
- A tall fraction typed in a popup draws over its underline (popup_input's own behaviour).
- µ cannot be typed in an equation: to confirm a printed equation in µ, give the contacts a
  letter for µ (U above) and type the equation in that letter.
- A typed fraction needs the fraction key first (FRAC 1 DOWN 2), as everywhere in the OS.

## What is left

1. Eliminate as a chosen step; the solving steps are the tool's own order, not always the scheme's.
2. Radial F=ma, a step-edge contact kind, a shared-µ picker, Vector tab > Resultant > At Points.
3. Assumptions text for this screen (PG04), and a saved problem across restarts.
4. The diagram is a sketch: labels can overlap on crowded figures, no walls or floors are drawn.
5. Size: +48.2 KB; the screens' wizards and the text printer are the bulk and could be tabled further.
