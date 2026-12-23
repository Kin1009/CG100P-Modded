# v110fmpure: Further Maths Core Pure (CG100+ 2.0.0)

Branch `v110fmpure`, from main (up to v200snap), main merged back in. OCR B (MEI) H645, paper Y420, sat with the calculator
only: start at HOME, search the question's own words, type what it prints, press only what the screen says. A step that needs
maths knowledge scores nothing. Marked from the mark scheme alone.

**Nothing here has run on a real calculator.** Everything is from the PC simulator and, for the start-up times, Casio's OS in an
emulator. Nothing was flashed, copied to a calculator, pushed or published. There was no inbox note. No other repo was changed.

## Scores

| paper | first | after the fixes |
|---|---|---|
| June 2023, sat before any code was read | **16/144** | 142/144 |
| June 2024, unseen: nothing had been fixed for it | **86/144** | about 142/144 |
| June 2025, unseen: nothing had been fixed for it | **93/144** | about 141/144 |

**The honest score for a new paper is about 90/144.** The right-hand column is a paper after its own faults were fixed, so it says the
fixes work and no more. I marked all of it myself: another marker could differ by a few marks. Marks for a drawing (2023 Q5(b)
and Q13(a), 2024 Q6) are counted when the screen gives everything to draw: centre, radius, points, which side to shade.

![before and after](../shots/v110fmpure/before-after.png)

## What changed

**A Further group in Solve a Question: 23 types**, all named "Further: ...". They are listed after every A-level type and ranked
below A-level matches in both searches, unless the words typed belong only to Further ("hyperbolic", "invariant", "argand").
There is no new app, key or Settings row, and with the + off none of it is there.

![the forms](../shots/v110fmpure/forms.png)

| Question | Was | Now | Checked in |
|---|---|---|---|
| Complex numbers | with letters, Conjg(a+bi) gave 0: **a wrong answer**; no lines | x+iy, conjugate, modulus and argument, with the multiplying line; letters stay letters | 2023 Q1, 2024 Q2, 2025 Q15(a) |
| Complex equations | "No Real Roots" | z^n = w with every root, equations in z and z*, a known root | 2023 Q5, 2025 Q1 |
| Loci | no route | circle, bisector or half-line, side to shade, where two meet | 2023 Q13, 2024 Q6 |
| Regular polygons | no route | corners as powers of w, their equation and sum, side, area | 2025 Q9 |
| Matrices | products only | both orders and whether they commute, named transformation, invariant lines, (MN)⁻¹, image of a shape, letters allowed | 2023 Q6, 2024 Q8, 2025 Q4, Q14 |
| Three planes | right point, wrong method for the question | determinant with a letter, by the inverse, the one value of k, sheaf or prism | 2023 Q14, 2024 Q15 |
| 3D lines and planes | the angle with the normal given for a plane (**69° for 20.9°**) | angles, distances, meeting points, one or two unknown letters | 2023 Q2, Q16, 2024 Q11, 2025 Q2, Q11 |
| Vector product | no lines | unknown letters, sin θ, triangle | 2024 Q5 |
| Polar curves | no route | zeros, inner loop, r < 0, area of a loop, from a Cartesian equation | 2023 Q7, 2024 Q9, 2025 Q6 |
| Induction | refused 8ⁿ-3ⁿ | divisibility, sums, matrix powers, sequences, nth derivatives, with the closing sentence | 2023 Q8, 2024 Q8(c), 2025 Q8 |
| Series | partial fractions only | method of differences with its terms, standard results, C+iS | 2023 Q3, 2024 Q1, Q13, 2025 Q3, Q15 |
| Maclaurin | "cannot come from binomial expansion" | derivatives at 0, validity, estimate, why a value is not valid | 2023 Q4, 2024 Q10 |
| Roots of polynomials | no route | sums and products, new equation, roots from a relation | 2023 Q10, 2024 Q3, 2025 Q5, Q12 |
| Differential equations | "Not separable" | integrating factor, second order, conditions, long run, value at a time | 2023 Q11, 2024 Q14, Q17, 2025 Q13, Q17 |
| dx/dt and dy/dt | one number, no lines | one equation in x, both solutions, values and times | 2023 Q17 |
| Integrals | "Standard integral" was the whole working | completing the square, the formula with a and u, improper, mean, RMS, volume | 2023 Q9, Q15, 2024 Q4, Q7, Q16, 2025 Q7, Q10, Q16 |
| de Moivre, hyperbolics | no route | powers and multiple angles; exponential form, identities, ln answers | 2023 Q12, 2024 Q12, 2025 Q14 |

Results: [June 2023](../shots/v110fmpure/june-2023.png), [June 2024](../shots/v110fmpure/june-2024.png),
[June 2025](../shots/v110fmpure/june-2025.png). Themes and Full Screen: [themes](../shots/v110fmpure/themes.png). Search:

![search](../shots/v110fmpure/search.png)

### Also changed, outside Further

- **Integrate and dsolve** show the formula used, with a and u, where they said "Standard integral". A value alone under a root has no
  second pair of brackets.
- **Solve a Question's search is faster:** each key scored every type 48 times, now once. The slowest key measured went from 22.4 to
  10.2 million instructions, with 23 more types and the same rows.
- **The start:** the new text first made ON after a long off 25 ms slower (845 ms; the test allows 840). Solve's text is no longer kept
  packed, and the start is back under the limit. CGOS.g3a is 2,530,108 B (main 2,359,780 B, limit 3 MiB).

## How it was checked

- `tests/v110fmpuretest.py` (new, 154): 70 parts of the three papers keyed from HOME, with the scheme's answer and method
  lines; 25 Further searches; 15 A-level searches that must not start with Further; a letter where only a number will do; nothing of it with the + off.
- `tests/v110fmpure_check.py` (new): 115 of the answers that suite expects, worked out again from the questions with SymPy. All agree.
- Speed: all 579 keys of `costtest.py` compared with main's simulator: 172 are over its old baseline on both.
- Re-recorded, each compared with main first: three frames (homes3test, ux7test) and 15 lines of cqtest, all because of the
  integral's new lines. Three tests that count types from the end of the list, or page through it, now allow for the 23 new ones.
- Full run, with the giac and test builds: all suites at baseline. v1giactest and v1pwrtest ran out of time while everything ran at once and passed on
  their own (52 of 52, 46 of 46).

## What still loses marks, most first

1. **About 50 marks on a paper nobody fixed for.** Each unseen paper had question shapes no form took: June 2025 lost most on Q9 polygons
   (10), Q11 lines with two letters (11), Q6 Cartesian to polar (9), Q8 nth derivative (7) and Q14 image of a shape (7). Those are
   done, but the next paper will have its own. Sitting another one is worth more than polishing these three.
2. **Setting up from words** (2025 Q17(a)(i), 1 mark): "the rate is proportional to (20-h)" has a form in Equation, but Solve a Question does not
   lead there.
3. **Comparing with a claim** (2025 Q17(a)(iv), (b)(iii), about 2 marks): the value at 5 years is given; that it should be half of the
   greatest height is left to the student.
4. **A polar sketch** (2024 Q9(a), 1 mark): the angles, the greatest r and where r < 0 are listed, but no curve is drawn. The Graph app
   draws it without the broken line for r < 0.
5. **2024 Q13(a)** (1 mark), one line of the series argument.
6. **Two marks in June 2023**, for wording.

Some answers are wider than the screen (▷ scrolls them), mostly long general solutions.

## For Criftal

Nothing found in the Edexcel, GCSE or science parts, and nothing there was changed. One test of theirs, v110edexceltest, pages further
down the longer list of types.

## On a real calculator

Added to the device list: the start after a long off, typing in Solve a Question's search, and the slowest solve (a polar curve).
