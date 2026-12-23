# EDXFIX5: what lost marks in Edexcel 9MA0/01 October 2020, and x taken for granted

Branch `edx-fix5`. The blind sitting scored 72 of 100. Suite: `cgos/tests/edxfix5test.py`, 175 cases; 39 of its 54 fixed cases and
most of the t against x comparisons fail on main bffa0b66.

## A. Wrong or misleading

| Where | Fault | Now |
|---|---|---|
| Partial Fractions, Binomial, First Principles, Transformations, Area, Factor Theorem, Implicit, Tangent (AQA: Stationary Points too) | a question in t or u: the letter was a constant, an answer 0, "no point", or a refusal | one place (`in_x`, x_solve.c) puts x for the letter, works the question, and shows the letter again. An x typed as well: as before |
| Further: pdf | f(t)=2t: t was a constant to find | t is the variable; any other letter alone is still a constant (f(x)=k) |
| diff( | diff(U^2) was 0 | its own letter, and "d/dU" says so |
| implicit( | X typed by ALPHA was a constant | it is x |
| 10(b) | "k ln(a): a=7/6, k=2" for ln a | 2ln(7/6) and ln(49/36), in both integration forms and Partial Fractions; logcombine( gives one ln |
| 16 | factor(4p^2-q^2) came back unchanged | the GCSE branch's `cas_factor_letters`, word for word; "It does not factorise" |
| 11(b) | "Perimeter=26.35" was one sector's | "26.35 (one sector)" |
| 14(a) | derates( said NOT for -k/R^2 | "As required if K is a new constant, not the K above, for K/(4pi)"; +k/R^2 says that the sign differs; a known 3 in -3/R^2 is NOT it |
| vangle( | degrees with Angle on Radian | the typed command follows Angle; the Working has both, the note has the unit. Angle Between Vectors in Calculate stays in degrees, as its rows say |
| 12(b) | "The expression is too large to work on" | f(A)=f(B), with a common factor: that factor is 0, or the angles are equal but for the turns, exact and checked against the number search |

## B. Missing (Edexcel only)

| Question | Now |
|---|---|
| 11 | Arc and Sector: "Other circle r=", "Centres apart=": both angles by the cosine rule, "Outline" of the two and "Overlap" |
| 16 | Proof: the whole left side in Bracket 1; it is factorised, then every pair of factors |
| 4(b) | the line with every term times the small bottom |
| 13 | what order 2 and 3 mean, and why the value with every term the same is not it |
| 15(a) | dy/dx in x alone where y is only in one tan y, sin y or cos y. No stationary points found no longer hides dy/dx |
| 15(b) | "Points of inflection": d2y/dx2 = 0 and its sign on each side |
| 1(b), 10(a), 12(a) | the root from the estimate; the integral with du, its bottom factorised; cos x cot x as cos x times cos x/sin x |

## AQA screens that change

1. Partial Fractions, Binomial Expansion, First Principles, Transformations, Area Between, Factor Theorem, Implicit Curve, Tangent
   and Normal, Stationary Points: a question in another letter. Further: pdf in t.
2. By Substitution, By Parts, Partial Fractions with limits: a second row, =ln(49/36), and "As one ln(a)".
3. Arc and Sector: "(one sector)" after the perimeter.
4. diff(, implicit(, factor(, logcombine(, derates(, vangle( in Radian or Gradian, trigsolve( and solve( as in A.

## Checked at random

In the suite (SEED= for other questions): 48 questions in t against the same in x, text for text; 30 products of brackets in two
letters multiplied out and factorised; 40 equations f(ax+b)=f(cx+d) with every root worked out separately. Seven seeds: no fault.

118 suites: none worse than main. The keys of oct20-p1 and the four oct21 papers were run on main and on this branch (136 parts):
16 differ, all in oct20-p1 (11) and oct21-p2 (5). In the parts looked at that are not in the tables above, the differences are more lines further down the
Result or Working, and Edexcel's new row "Points of inflection". The paper was open while this was written: not a blind mark.

## Room

With main 7c69c13c merged in: CGOS.g3a 3,350,536 bytes, 3,216 over it (3,347,320); fixed memory 582,288, 568 over it; 53 compiler
warnings, as main.
New code is about 10 KB (3.6 of it the GCSE branch's factor code, which that branch has too). Paid for in Solve a Question's files:
`part_head`, `val_p`, `val_l`, `answer_p`, `sm_div`, `sm_ex` for pairs of calls that go together, twins in shortcall.h for the four
usual error titles, c_rat, c_mul(c_int(n), ..), cas_simplify(c_div(..)) and cas_simplify(cas_subst(..)), and -fno-tree-fre.
Differential Equation, Circle, Sequence, R Form, Sine Model, Trig Equation's form and Tangent are as in main, for edx-fix6.

## Left

- 6(c), 13.23 hours as 13:14 (R Form), and 8, N=Ae^(kt) after ln|N|=kt+C (Differential Equation): both forms are edx-fix6's now.
- In x alone: one tan y, sin y or cos y only.
- Further: Maclaurin still asks for x; the Working of integrate( and By Parts says dx and F(x) for any letter.
- Not measured: speed on the calculator.
