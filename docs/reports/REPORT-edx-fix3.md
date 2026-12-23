# EDXFIX3: what lost marks in Edexcel 9MA0/02 October 2021

Branch `edx-fix3`, from 1d009d25. The blind sitting scored 63 of 100. Suite: `cgos/tests/edxfix3test.py`, 56 cases from HOME
or through the command line; 52 of them fail on 1d009d25.

## A. Wrong or misleading

| Question | Fault | Now |
|---|---|---|
| 9 | Geometric Series called (3/4)^n cos(180n) "Not geometric" | sin, cos and tan of whole half-turns of n are a sign or a constant: ratio -3/4, sum 9/28. 180n in Radian says which setting to change |
| 14(b), (c) | 1200 dh/dt = 24-5h lost the 1200; the long-time section could vanish | a box "Times dh/dt="; the limit is found for slow exponentials too; "h never reaches 5" |
| 2(b) | no gf(value) | gf(value) and gf(x) |
| 5(b) | an x in "Show it is at" gave Math ERROR | it is put in and shown to be stationary, or not |
| 11(a) | Key Points drew k = 0, a peak on the origin | a letter that holds 0 is drawn with 1, "Drawn with k=1" at the bottom; the stored value is not changed |
| 11(c) | Image of a Point refused (3k/2, k) | letters are taken |
| 15(b) | the model with 0.5t "not made from the expression" | the common angle is found |
| 15(d) | "improve the model" gave advice about ropes | Assumptions opens on "Refine, improve a model"; the mechanics choice is named "(pulleys)" |

## B. No tool, or not far enough

| Question | Now |
|---|---|
| 6 | Arc and Sector takes r, the angle, arc, sector area or perimeter in letters. "Pair beside" adds two equal sectors that fill the straight line: total area and perimeter |
| 8(b) | Implicit Curve: "Its normal", "Its tangent" find one or two letters in the curve |
| 10(c) | Exponential Model says what its constants mean |
| 11(b) | solve( with one positive constant, when x and the constant scale together. The answer says "for k>0"; any other two-letter case is still refused |
| 12 | u = a (root of a straight line) + b, with the lines of the change of variable; a failure says what is wrong |
| 14(a) | Rates of Change takes V=24h and forms 1200dh/dt = 24-5h |
| 15(c) | R Form: "Time below" a level, both times and the difference |

Words for HOME's search on Edexcel: refine/improve model, below or under water, water level, flow, value or meaning of a constant.
AQA's recorded lists are the same (edxsearchtest).

## AQA screens that change

1. Geometric Series: terms with sin, cos or tan of half-turns.
2. Differential Equation: the box "Times", and its limit.
3. R Form: the model typed with its own angle.
4. Key Points: a letter that holds 0.
5. Further: Explain, Mechanics: the choice "Improve the model (pulleys)".
6. By Substitution (and Integration Methods): u with a root works; a message that names the fault.

## The paper again (not blind: the fixes were made with it open)

The keys of every part were run on both builds. Parts that had full marks show the same text, but for 2(a), 2(c): the Find list
of Functions f and g has two more rows, so those keys pick another row; the answers are still there (edxalgebratest). The 37 lost
marks are answered with the lines the scheme asks for: 100 of 100 by my own marking. In 14(a) the student still has to read V=24h
and the rate in minus out from the question; in 6 he has to see which sector is the middle one.

## Size, tests

CGOS.g3a 3269408 bytes (main 3,248,264). Fixed memory +6176 bytes (.gint_bss and .bss).

Tests whose keys moved because a form has a new row: edxcalctest, edxalgebratest, wronganstest, lettertest, v110maths2test,
v1solve2test. lettertest's recorded frames change for
Edexcel's Exponential Model (new lines) and are new for the added questions; its count is 3180, was 3182: Edexcel's Arc and Sector
takes letters, so the checks that it refuses them are gone.

## Left

- solve( with a constant that does not scale with x, such as |x-2k|<3, is refused.
- x=(u-1)^2 typed as "x=..." with a root in f is refused; u=1+root x works.
- "Pair beside" gives a perimeter only when one radius is a number times the other.
- Not measured: speed on the calculator.
- The sum template with + on still takes x in radians, as main does on purpose (0f41e097): under Deg, Q9 typed there gives 0.0378 with
  "Calculus: x in radians". The Geometric Series form gives 9/28. A change to it was taken out of this branch.

## Joined with edx-fix2

edx-fix2 (97eacc0f, with main 815472da) is merged in. Exponential Model has both sides' new lines (two models equal; what the constants
mean): four of lettertest's frames were recorded again for that. The words REPORT-edx-fix2.md asks for are in homesearch.c, Edexcel's
table only, with cases in edxsearch_words.txt; "n up to" alone is too general and was left out.

Joined: CGOS.g3a 3,382,152 bytes (815472da built here: 3,336,880; limit 3,584,000), fixed memory +2,352 bytes over it. 53 suites near
the changes: none worse than main. The lost parts of 9MA0/01 give the same answers and lines as on edx-fix2 (99 of 100, 10(b) lists
0 and 180 too), and those of 9MA0/02 all give the lines the scheme asks for. Not blind.

## Geometric Series against plain Python

tests/seriestest.py finds each of a, r, n, term, sum and sum to infinity from the others on the simulator and checks every value shown:
372 fixed cases (288 geometric, 84 arithmetic), 5 seconds; `-s seed` makes about 290 more by chance (25 seeds run). Arithmetic
Series had no wrong answer. Geometric Series did (AQA and Edexcel alike: these are the AQA screens that change):

- n with a negative ratio: "No Solution", or n=? when typed as fractions. Now n by logs of the sizes, then the sign. No whole n:
  "No Solution" with the terms (sums) each side of it in size, or the term's own sign. r=-1, r=0, a=0: which n fit, or none.
- r=1: n=? or "No Solution". Now the sum is na.
- r from a (or the term), n and the sum: r=1 was listed though it does not fit, with a sum to infinity of 1x10^10; r=1.08 was lost beside
  it; and where r=1 does fit it was left out.
- Sum to infinity given with |r|>=1 (a=3, S=1 gave r=-2), or shown for r=-1: now "No Solution", "it diverges".
- n and the sum to infinity with a term: r=1.04 for -1/3. Now every r between -1 and 1.
- Fractions, r>0, a whole n: 5ln(2/3)/(ln(2)-ln(3)) is now 5, and its Working has the log lines.

## Slimmer

b169f447 was 3,397,132 bytes, 35,812 over main b72221cc (3,361,320). Then 3,379,760: 17,372 less, 18,440 over that main. With PR 158
merged: 3,383,832, 18,432 over main 4cf36737 (3,365,400); fixed memory 580,664, 3,352 over it. Nearly all of the saving is code: the
LATE files' code is stored as it is (their texts are deflated).

- Solve a Question, Mechanics, the algebra types: 10,208. shortcall.h sends calls with a usual constant (a buffer's size, a small
  whole number, false) to twins with fewer arguments, no call rewritten; x_solve.c's inliner left to itself chose 9 KB worse
  (-fno-ipa-sra); -fno-guess-branch-probability for the LATE files. Outside x_solve.c's own files the twins save nothing.
- Geometric Series: 7,164. The Working's lines of term and sum, r>0 and r<0, numbers and exact are one table; the messages one
  formatter; every r one bisection between the points where the sum turns. One line more in one Working (a/(1-r) with its numbers).

Could go next (not done):

- "next_part(); head(...)" and "S->value(plab(...))" as one call each: 3,054 bytes, nothing lost, but 370 lines of x_*.h that other
  branches change too: after they are in.
- "Below a level for how long in each turn" (r_below) and "Refine the model" (r_middle), 9MA0/02 Oct21 Q15c, d: 3,352 bytes.
- The normal's equation given, find p and q (e_given_line), Q8b: 2,204. Sectors in letters (sector_letters), Q6: 2,096.

## Joined with edx-fix4

edx-fix4's ad291fc8 merged: 3,402,440 bytes, 20,272 over it (3,382,168); fixed memory 581,624. 54 compiler warnings, as main.

- Edexcel's extra rows: one list, MORES (x_eqx.c). The build stops if ef[] can't hold them, or if one of its types has a form of its own
  in eforms[] (its rows would never show). Both were tried. ef[] is 135, what they take (it was 141). This branch's rows stay in eforms[]:
  those forms are Edexcel's own from the first row (Assumptions differs in its only row), so there was nothing to move.
- One set of helpers: edx-fix4's nb (a number into text) and sy (a line of Working). shortcall.h's twin of num is gone; 39 pairs of
  snprintf and line are now sy. Both branches changed only t_model and t_btest in x_solve.c, in different lines, and no function of
  x_solve_in.h or x_paper2.h.
- lettertest reads MORES; 3,220 checks (main 3,198, this branch 2 fewer, edx-fix4 24 more).
- Seen in the replay: "number was the same" and "interpret" list one more row; the tool used is where it was. "Improve the model" in Explain,
  Mechanics is "Improve the model (pulleys)", as on this branch before.

The compiler flags change how the same code is laid out and what is inlined, not what it does: -fno-guess-branch-probability on the
packed files, -fno-ipa-sra and -fno-inline-functions-called-once on x_solve.c. They were worth 17 KB of x_solve.c on this branch alone;
edx-fix4's noinline helpers do most of that now, and they save 1.4 KB there. The suites test the simulator, which is not built with them,
so they don't check the flags. The calculator's speed was not measured. On this PC, with the packed files built -Os with and without the
first two: opening Solve a Question takes 0.9 % fewer instructions, 9MA0/31 Oct21 Q6(a) 0.6 % more.

Tests on the join: 117 suites, none worse than main; edxhunttest 166. All 104 key sequences of the four October 2021 papers give the same
solutions as on the branch that mended them. The full run was not done.
