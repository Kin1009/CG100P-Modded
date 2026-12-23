# Wrong answers mended

Branch `wrong-answers`, from the repaired main. Every fault was replayed from HOME on the build before (0cafc893) and
now has a test in `cgos/tests/wronganstest.py`: 137 checks, 38 of them right on the old build (those guard what was
already right). The numbers wanted were worked by hand or with SymPy and SciPy.

## Seen while merging

1. R form: 1/(2+3sin x+4cos x) had "Max=1.3E14". It says it has no greatest or least.
2. Forces on a Slope with a letter: a number typed in R= or F= was ignored. It asks for them to be left empty.
3. Points and Shapes: a letter was found from one part only, then "Not in one line". Every part is checked first:
   "Never in one line" or "Never parallel", and no letter's value.

## The eleven of the hunt

1. Binomial: the estimate was already mended; the integral, and Times on Edexcel, still used every term. They use the
   terms asked, and the over- or underestimate is said for a whole power too.
2. Range of k, Discriminant: a value of k that takes x^2 away is looked at by itself (5=0 has no roots, 4x+3=0 has one).
3. R form with "x stands for": the greatest and least are the model's, not the expression's.
4. An integral or area across an asymptote is refused (`cas_pole`). Integrals that have a value still give it.
5. Differential Equation: y keeps the sign it starts with.
6. A tank that empties stays empty: "y=0 (from x=50)".
7. A solution is not followed past an asymptote: "No value: it stops at x=1", and no limit is given for it.
8. Connected Particles held by friction: the working ends at T = m2 g.
9. `transf(F(X),F(2X-4))` typed with ALPHA X.
10. Correlation: r equal to the critical value does not reject; equal only as rounded, more figures and a word.
11. ABCD typed out of order: "ABCD crosses itself", and the order that does not.

Messages: e^(x-y) and sqrt(xy) separate; the Trapezium Rule in Degree says x is in radians, and says so when the curve
crosses the axis; a beam with a negative reaction tips, and about which support.

## Not changed

- Casio's own integral on a plain line: across an asymptote its decimal is as it was, but with + on CG100+ no longer
  offers a Working under it.
- The rest of the hunt's "Misleading words", such as a tow bar's braking force or a projectile below the ground.
- `v101pythontest` counts 1718 here against 1719: its missing check needs `CGOS-giac.g3a`, the 2 MB build, which was
  not built. Nothing fails.

## Cost and suites

`CGOS.g3a` 3,240,980 bytes: 9,872 more than 0cafc893, over the 6,000 aimed for. Fixed RAM 994,624: 1,584 more.
51 warnings, as before. 30 older suites are at their baselines. `v101pythontest`, `v110searchtest` 366 of 368,
`v200snaptest` 26 of 52, `v101crashtest` 39 of 54, `v1giactest` 9 of 33 and `v200langtest` 27 of 27 are below theirs on
this machine, each with the score it had on 0cafc893. `v101tlbtest` was not run (no score here). The hunt's cases, against 0cafc893: AQA 994 plays, 16 differ;
Edexcel 938, 30 differ. Every difference was read, and each is one of the faults above.
