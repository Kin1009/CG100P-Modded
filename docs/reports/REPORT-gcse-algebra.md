# GCSE Maths: algebra, sequences, graphs, iteration (branch gcse-algebra)

Database > GCSE Maths has four more groups: Algebra; Equations, Proof; Functions, Sequences; Graphs. 22 forms and 5 pages of notes.
The code is `cgos/src/sci_gcse_alg.inc`; it uses the CAS that was there (`cas_*`), not a second one.

## Lost parts, before and after

148 marks were lost in 68 parts (`[algebra` in GCSE-CAUSES-before.txt); 2 now. Marked by me, against the mark schemes, by putting each question's numbers
through its form: the screen has to give the method lines and the answer. I made the forms and knew where to look, so an outside marking would be a fairer
count and will find fewer. Where a scheme wants a drawing, the form gives what to draw.
Keys: CATALOG, the word, the form; then the rows as the question names them. The numbers are in `cgos/tests/sci_gcse_alg_cases.py`.

| Paper, part | Lost | Now lost | Word > form |
|---|---|---|---|
| aqa-jun24-3H 19(a), 19(b) | 6 | 0 | fg > Functions f, g, fg |
| aqa-jun23-2H 18 | 3 | 0 | make the subject > Change the Subject |
| edx-jun22-2H 5 | 3 | 0 | Ratio on a Line (gcse-geometry) |
| edx-jun24-2H 14(a) | 3 | 0 | acceleration > Curve: Gradient, Area (two points of the tangent) |
| aqa-jun23-2H 8 | 2 | 0 | identity > Identity: Find a and b; Identity Check and verify( too |
| aqa-jun24-3H 15(b) | 2 | 0 | perpendicular > Straight Line, 2nd line At right angles |
| edx-jun22-2H 1(c) | 2 | 0 | factorise > Factorise; factor( too |
| edx-jun22-3H 2(b) | 2 | 0 | make the subject > Change the Subject |
| edx-jun24-2H 21 | 2 | 0 | reflection > Move a Graph (the moves and each point; the drawing is the student's) |
| edx-jun24-3H 16(b), 16(c) | 3 | 0 | fg > Functions f, g, fg |
| aqa-jun22-3H 22 | 1 | 0 | fg > Functions f, g, fg |
| edx-jun22-2H 21(a), edx-jun23-2H 21(b) | 2 | 0 | reflection > Move a Graph |
| edx-jun23-3H 15(a) | 1 | 0 | Factorise; factor( too |
| edx-jun24-2H 13 | 1 | 0 | shade > Inequalities: Region, TOOLS > Graph |
| edx-jun24-3H 17 | 1 | 0 | iteration > Iteration, Next Term (the first is x1) |
| aqa-jun22-3H 24 | 3 | 0 | exponential > Letters from Points |
| aqa-jun23-2H 16 | 2 | 0 | parallel > Straight Line, 2nd line Another |
| aqa-jun23-3H 18(a) | 3 | 0 | fg > Functions f, g, fg, Show that |
| aqa-jun24-2H 19(a) | 3 | 0 | algebraic fraction > Algebraic Fractions |
| edx-jun23-2H 14 | 3 | 0 | algebraic fraction > Algebraic Fractions |
| edx-jun23-3H 12, edx-jun22-3H 14(b) | 5 | 0 | expand > Expand Brackets, Show that |
| aqa-jun23-2H 25, edx-jun22-3H 19 | 4 | 0 | algebraic fraction > Algebraic Fractions |
| edx-jun23-2H 11 | 2 | 0 | simultaneous equations > Two Equations |
| aqa-jun23-2H 26(b), 26(c) | 2 | 0 | reflection, translation > Move a Graph |
| aqa-jun23-3H 20(a) | 1 | 0 | Letters from Points |
| aqa-jun24-2H 20 | 1 | 0 | Solve an Equation (d, e and f are named) |
| aqa-jun24-3H 20, aqa-jun23-3H 20(b), edx-jun24-2H 12 | 13 | 0 | Direct and Inverse (gcse-number) |
| edx-jun22-3H 3 | 5 | 0 | counters > Total with x |
| edx-jun24-3H 20(b) | 5 | 0 | geometric sequence > Sequence with Letters |
| aqa-jun23-2H 19, edx-jun23-2H 15 | 7 | 0 | quadratic sequence > nth Term of a Sequence |
| aqa-jun24-2H 17 | 4 | 0 | Total with x, value 180 |
| edx-jun22-3H 20 | 4 | 0 | iteration > Iteration, Next Term, 2nd term given |
| edx-jun23-2H 5 | 4 | 0 | perimeter > Shapes with x |
| aqa-jun22-3H 19(a), 19(b) | 4 | 0 | Shapes with x, Show the equation; Solve an Equation, positive answer |
| aqa-jun22-3H 23 | 3 | 0 | Two Equations, both at x=5 |
| aqa-jun23-3H 19, edx-jun23-3H 13 | 6 | 0 | consecutive > Algebraic Proof |
| edx-jun23-3H 17(a), 17(b) | 4 | 0 | Curve: Gradient, Area; represent > What Graphs Mean |
| edx-jun24-3H 10 | 3 | 0 | Total with x |
| aqa-jun22-2H 25 | 2 | 0 | inverse function > Functions f, g, fg |
| aqa-jun23-2H 13 | 2 | 0 | Words to Algebra (x an hour is x/60 a minute); Algebraic Fractions |
| aqa-jun24-3H 13 | 2 | 0 | represent > What Graphs Mean |
| edx-jun22-2H 21(b) | 2 | 0 | translation > Move a Graph, a point and where it goes |
| edx-jun23-2H 4(a), 4(b) | 3 | 0 | integer, number line > Inequality |
| edx-jun23-3H 15(b) | 2 | 0 | Factorise |
| aqa-jun22-2H 3 | 1 | 0 | triangular > Special Sequences |
| aqa-jun22-2H 4 | 1 | 0 | represent > Inequality Signs |
| aqa-jun24-2H 3(a) | 1 | 0 | represent > What Graphs Mean |
| aqa-jun24-2H 5(b) | 1 | 0 | turning point > Quadratic Graph, where it crosses |
| aqa-jun24-2H 14(b) | 1 | 1 | only a general line about values between points |
| aqa-jun24-3H 1(a) | 1 | 1 | the next picture is the student's |
| edx-jun22-2H 22 | 1 | 0 | Inequality, And |
| edx-jun22-3H 8(b) | 1 | 0 | represent > What Graphs Mean |
| edx-jun23-2H 17(a) | 1 | 0 | Root Between, Rearrange |
| edx-jun23-2H 21(a) | 1 | 0 | translation > Move a Graph |

The old tools still answer the old way if a student opens them: Composite gf(x) works out g after f, Solver takes an unfilled letter as 0,
the perpendicular in Lines and Points is the bisector, Constant Acceleration takes any three numbers.

## What an AQA A-level user sees differently

- `factor(` with several letters: factorised (`factor(A²-B²)` is (A-B)(A+B), `factor(x²-A²)` too) where it came back unchanged; if nothing can be done, "It does not factorise".
- Identity Check and `verify(`: letters that make it an identity are found (a=8, b=6) where it said "Not an identity".
- `solve(` with -4<2x+1≤9: answered, with working; it was a Syntax ERROR. Two inequalities, or x² in the middle: a message in words in place of the Syntax ERROR.
- Database > GCSE Maths is longer, and its forms come after the old results in a search.

## Only for GCSE students: gcse_on()

`cgos/src/gcse_on.h` has `gcse_on()`, which is false for now. With true:
- `cas_cmd.c`: `solve(` with two inequalities names GCSE Maths > Inequality.
- `cas_tools.c`: after a translation's vector, "Write it as a column, the 1st number on top".
- `recur.c`: Recursion opens with u1 as its first term.
- `x_eqx.c`: Composite gf(x) says "fg(x) is g first, then f: swap the two rows".
The vector line and u1 were tried with true; the other two only build.

## Search words wanted (homesearch.c, catalog.c)

The forms are found by their own words, but under the A-level tools. For GCSE these should come first:
fg, inverse function: Functions f, g, fg. number line, inequality: Inequality. region, shade: Inequalities: Region. turning point: Quadratic Graph.
completing the square, quadratic formula: Solve an Equation. gradient of a curve, acceleration: Curve: Gradient, Area. simultaneous: Two Equations.
quadratic sequence, nth term: nth Term of a Sequence. expand: Expand Brackets. identity: Identity: Find a and b. iteration: Iteration, Next Term.
per hour, per minute: Words to Algebra. graph shapes: Graph Shapes. inversely proportional: Direct and Inverse. angles on a straight line: Angles with x.
All of these are in the list already, below up to a dozen A-level results.

## Size: over the budget

CGOS.g3a 3,096,060 B; branch gcse 2,992,904 B: **+103,156 B, where +60 KB was allowed**. 49,668 B are left under 3 MiB.
About 80 KB is code and the rest text. Code by form (what forms share is not counted):

| Form | Bytes of code |
|---|---|
| Inequality | 5,156 |
| Quadratic Graph | 4,196 |
| Straight Line | 4,056 |
| Two Equations | 3,864 |
| Solve an Equation | 3,744 |
| Letters from Points | 3,676 |
| Inequalities: Region | 3,528 |
| Algebraic Proof | 3,504 |
| nth Term of a Sequence | 3,348 |
| Change the Subject | 3,100 |
| Move a Graph | 2,564 |
| Functions f, g, fg | 2,444 |
| Iteration, Next Term | 2,004 |
| Sequence with Letters | 1,932 |
| Factorise | 1,908 |
| Total with x | 1,896 |
| Root Between, Rearrange | 1,828 |
| Circle, Tangent | 1,792 |
| Algebraic Fractions | 1,684 |
| Identity: Find a and b | 1,532 |
| Curve: Gradient, Area | 1,248 |
| Shapes with x | 1,216 |
| factor( with letters | 904 |

Shorter calls and shared helpers saved only 3 KB; what is left is calls and their addresses. To get to +60 KB, forms have to go. Least marks for their size
in these papers: Inequalities: Region (1 mark), Quadratic Graph (1), Letters from Points (4), Root Between, Rearrange (1), Circle, Tangent (0).
Those are common questions in other years, so I left the choice to the lead.

## Tests

scitest 2800 of 2800 (2496 before); gcsealgtest (new) 44 of 44; cqtest 398 of 398 with one line re-recorded (`factor(x²-A²)`).
Short of baseline because files or counters are not on this PC: v1giactest, nov3fix1test, v200langtest, v110searchtest (its two time tests).
Speed on a calculator is not measured. Nothing was run on one.

## Left

- The two marks above. Graph drawing by hand and reading values off a printed graph stay with the student.
- Inequality takes < and ≤ or > and ≥ one or two at a time; `solve(` takes a double one only with < and ≤.
