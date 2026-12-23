# gcse-final: GCSE Maths, what was built and what still loses marks

Branch `gcse-final`: gcse-num2 (aef033c3), then gcse-slim (887e6ca9 and 9a5ada44) merged. The geometry's own part is in REPORT-gcse-all.md.

## The scores

| Papers (four Higher papers a session, calculator) | Marks | How they were sat |
|---|---|---|
| June 2022, 2023, 2024 | 269 of 960 | before the GCSE forms were built |
| November 2022 | 243 of 320 | blind, with the forms |
| November 2023 | 274 of 320 | blind, after November 2022's losses were mended |

- The June papers were read to build the forms, so they were not sat again: that number would flatter.
- The marks are our own, by the mark schemes. The two November sessions are different papers, so not all of 243 to 274 is the tools' getting better.
- After the mends below no paper was sat again. That a lost question has a case now says the tool answers it once it is filled in, not that a student finds it.

## What was built

- **The board**: GCSE is a third Exam Board. Its forms, pages and formulae show only with it; HOME's search puts its forms first.
- **The forms**: number, ratio, proportion, bounds; algebra, graphs, sequences, iteration; geometry, trigonometry, vectors; probability and statistics. Each answers with its Working, and refuses in
  words what it can't do.
- **After November 2023** (this branch):
  - Wrong before: Iteration's row said how many, now "Values after it". Tank and rate units. Best Buy with offers and 1/6 off. Average rate in the unit asked for. x from a root of y² is
    3y/5, and x : y is given.
  - New answers: codes not allowed, Pairs of Numbers with two numbers only, "packs", "boxes" and "same number of each" find HCF and LCM, 5.2 h is said as 5 h 12 min.
  - Cumulative Frequency's values are "about", and it says that a printed curve is read first. Compare Two Groups names no standard deviation with GCSE.
  - Map Scale takes lengths and names Scale Drawing, Map for an area. "Root Between, Rearrange" was cut off: "Root and Rearrange".

## Slimming, nothing removed

| Step | CGOS.g3a |
|---|---|
| polynomials by address, g_ln and g_fail for lines and refusals | 6,328 less on this branch |
| 15 forms of number and statistics with the sums in their lines (`%{a*b}`), one writer for numbers and fractions | 2,760 less in size3-gcse, with the mends since a22447cc in it |
| Solve a Question: part_head() and pval() for two calls each | 3,308 less in size3-gcse |

- By itself this branch is over the limit (ROM_K 3520); it fits only joined with size3, where packs hold the code.
- A form on such lines gave about 200 to 300 bytes, not the 26 % geometry had: number and statistics do most of their work in loops. So the largest (triple, growth, priced, counters) were left.
- Texts that are nearly the same: 782 bytes at most, and most of those are different rules. Left.
- `%{p}` is pi: a value must not be kept under the letter p. The random fillings found that once.

## Tests

On 10358f00 (gcse-slim merged), on this PC:

- Whole: scitest 10874, scitabletest 1764, gcseboardtest 280, gcsestattest 65, gcsealgtest 54, gcsecardtest 121, searchtest 692, homesearchtest 48, edxsearchtest 1334, solveidtest 132, latetest 1073,
  lettertest 3222, nov1fix2test 36. v110searchtest 366 of 368, as main here: two need counters this PC lacks. v200langtest ran 27 checks of its 9797, all right: the rest need files that aren't here.
- Boards 0 and 1 against main b8798861: 2,075 plays, each board on every one of them: 0 differ.
- GCSE against 8d7a9c1c, 1,313 plays: 420 differ. In the number, algebra and statistics forms looked at, by what is listed above and the new title, which stands in the list of forms; the rest are
  geometry's forms, whose changes a33 checked.
- part_head and pval, before the last merge (80e8105a): 27 suites of Solve a Question and Calculate, 5,977 plays on the old and the new simulator: 6 differed, all with saved settings the two shared.
  The four tried again without them were the same.
- Every form changed for size: 40,000 random fillings or more, old against new on the PC, the same to the letter; the shared number writer 8,000 a form.
- Not run: the full run.sh, and nothing was tried on a calculator.

Merged into size3-gcse (0fff1d66) in a scratch tree the add-in is 3,620,020 bytes, 13,132 under the limit of 3,633,152. Built only; its tests are size3's.

## What still loses marks, ranked

Lost in November and without a case of its own. Marks out of 640, both sessions; some may work by now, nobody has tried.

| Marks | What | Where |
|---|---|---|
| 8 | Bounds, rounding, error interval from a story: speed from km and min and s, digits cut off, a cube root that rounds to 3, area with sin C | Edexcel Nov 22 2H 23, 3H 12; AQA Nov 22 2H 7a, 3H 25 |
| 4 | Venn diagram with x in it and a conditional probability | Edexcel Nov 23 2H 21 |
| 4 | Several amounts from relations in words | Edexcel Nov 22 3H 17 |
| 4 | Loci drawn on the figure: there is a page to read now, no drawing | AQA Nov 23 2H 14 |
| 3 | Prove a sum of terms is a multiple of 3 | AQA Nov 23 2H 9 |
| 3 | Tiles without replacement with a given total: a form does it now, the words did not lead there | AQA Nov 23 3H 26 |
| 3 | Inverse of a composite function with a cube root | Edexcel Nov 22 2H 22 |
| 3 | Growth from a rule P(n+1)=1.13P(n): how long to double, and what a bigger multiplier does | Edexcel Nov 22 2H 12 |
| 2 each | Gradient from "4 more, 5 less"; added sequences; two bearings from one point; relative frequency after more spins | AQA Nov 22 |
| 1 each | Reasons and pictures: signs from a sketch, side elevation, container shape, "cannot tell", composite bar | both |

Bounds and growth had forms or options built after November 2022 (gcse-fix2, gcse-num2); the others in the list are the ones to try first.

- **Drawing, reasons in words and reading a value off a printed graph** stay the student's.
- **Working with rounded numbers** can miss by one in the last digit. Geometry evens out most sums (g_sums); number and statistics do not. A common rule would have to know which
  numbers of a line belong to a sum, and that is not cheap. Known, not mended.

## After the second hunt by hand

Eight faults that random questions did not find; each has a case that failed before.

- **Best Buy**: an offer with a number needed: full offers, and the rest at the price of one (3 for 2 at 2, 7 needed: 10). Played 3,198 times against an independent count (11 kinds of offer, 6 prices,
  1 to 12 and 17 needed). Where 2.5x2 for 3 may be a price of 2.5 or of 2 and it matters, it asks: price first, then +0. 13 differ: 3 for the price of 1
  typed with the price second, 1x2.5, reads as a price of 1. "1 alone is .." shows how the offer was read.
- **Solids**: litres are chosen with the lengths' unit, (cm) or (m), and the unit stands by the answer and over it; with several of them it says that time and rate are for one.
- **Rate**: the rate's amount can be in another unit (litres with m3, g with kg).
- **1/6 for a percentage** is 16.67 %, and said. For a sixth of one per cent, type 0.1667.
- **Circle theorems**: reflex AOC and AOC; in a semicircle the letters are the angle typed.
- **Frustum** with a hollow: the hollow is in the surface. **Prism**: the end's perimeter from the surface. **3-D**: the side face is named.
- **Stratified Sample**: says how many must go down or up.
- `a` in shape_calc is set at its start: every way to it had a value (a right angle has its own guard), the compiler could not see it.

To pay for it Best Buy, Stratified Sample, Repeated % Change, Pie Chart, Histogram, Combined Mean and Ratio, Price, Total work their numbers out in letters (g_let, g_rule, %{..}): old against new
on the PC, the same answers and working on 2,600 random fillings, but for Stratified's new line. Joined into size3-gcse (8a5cceac) the add-in grows by 892 bytes, 3,620,012 to 3,620,904.
