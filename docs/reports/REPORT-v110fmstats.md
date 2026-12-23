# v110fmstats: Further Maths Statistics (CG100+ 2.0.0)

Branch `v110fmstats`, from `v110fmpure`, with main merged back in. OCR B (MEI) H645, papers Y422 (Statistics Major) and Y432 (Statistics
Minor), sat with the calculator only: start at HOME, search the question's own words, type what it prints, press only what the
screen says. A step that needs maths knowledge scores nothing. Marked from the mark scheme alone.

**Nothing here has run on a real calculator.** Everything is from the PC simulator and Casio's OS in an emulator. Nothing was
flashed, copied to a calculator, pushed or published. No other repo was changed, so there are no other branches.

## Scores

| paper | first | after the fixes |
|---|---|---|
| Y422 June 2023, sat before any code was read | **22/120** | 119/120 |
| Y422 June 2024, unseen: nothing had been fixed for it | **86/120** | 118/120 |
| Y422 June 2025, unseen: nothing had been fixed for it | **91/120** | 118/120 |
| Y432 June 2024, unseen: nothing had been fixed for it | **45/60** | 58/60 |

**The honest score for a new paper is about 75%.** The right-hand column is a paper after its own faults were fixed, so it says
the fixes work and no more. I marked all of it myself: another marker could differ by a few marks. The words of the question
("the mean mass of the bags") are the student's to write: the screen leaves a ___ for them and says the mark needs them.
While building I also used parts of Y422 June 2019, November 2020, November 2021 and June 2022, so those are not unseen any more.
The coverage notes had one-line mentions of a few parts of the 2024 and 2025 papers.

![before and after](../shots/v110fmstats/before-after.png)

## What changed

**16 more types in Solve a Question**, all named "Further: ...". They come after every A-level type and rank below A-level
matches in both searches, unless the words typed belong only to Further ("Wilcoxon", "Spearman", "association"). No new app, key or
Settings row. With the + off none of it is there.

![the forms](../shots/v110fmstats/forms.png)

| Question | Was | Now | Checked in |
|---|---|---|---|
| Confidence interval | bounds only, no lines | from data, pairs, sums or a printed ±; Normal or t and why; validity; what it says about a claimed value; n for a width | 2023 Q5, 2024 Q5, 2025 Q3 |
| Which test, and is it valid | led to a z test with σ=1 | reads the Normal plot and p-value, picks t or Wilcoxon and says why, then every line of the test | 2023 Q7, 2024 Q7, 2025 Q8 |
| Association (χ²) | No Match | hypotheses, expected, contributions, critical value, conclusion, a comment for each row and column | 2023 Q9, 2024 Q9, Y432 Q4 |
| Goodness of fit | no route | uniform, ratios, binomial, Poisson, geometric; low classes combined; degrees of freedom | 2025 Q9 |
| r and the regression line | from lists only | from the printed sums, both lines, the test on r, a residual | 2023 Q6, 2024 Q8, 2025 Q6, Q7, Y432 Q3 |
| Estimate from a printed line | No Match | value, inside or outside the data, how reliable, which line | 2023 Q2, 2024 Q8, 2025 Q6 |
| Spearman | no route | ranks, Σd², the test | 2024 Q6 |
| Totals and differences | the Normal form takes one X | A+B+C, "A less than B", one item times a number, mean of n, N, B, Po and U as printed, continuity correction, exact P for counts | 2023 Q4, 2024 Q3, Q10, 2025 Q2, Q10 |
| Uniform | no route | continuous, or whole numbers (dice, spinners); two values each side; mean of n; letters | 2023 Q8, 2024 Q11, 2025 Q1, Q5, Y432 Q2 |
| pdf and cdf | number only, F(x) never written | F(x) piece by piece, up to three letters, median and percentiles, E, Var, mode, a check to 2 d.p. | 2023 Q10, 2024 Q4, Q12, 2025 Q11 |
| Discrete X | dtable, no letters in P | letters in P, aX+b, sums, greatest and least Var(X) | 2023 Q11, 2024 Q1, 2025 Q12, Y432 Q6 |
| Poisson | found only by its name | also from "constant average rate", from n and p, from an SD, times as long; <, >, from-to | 2023 Q1, 2024 Q2, Y432 Q5 |
| Geometric, rth success | r-th Success only | first or rth success, more than, at least, find p | 2023 Q3, 2025 Q4, Y432 Q1 |
| Several people, each with tries | no route | the binomial inside a binomial | 2023 Q1 |
| Simulation | no route | P from the table, and how good it is | 2023 Q8 |
| Explain, comment | nothing | 18 short sets of sentences: conditions, random sample, bias, effect size, pairs, levels, outliers | all four papers |

Results: [June 2023](../shots/v110fmstats/june-2023.png), [June 2024](../shots/v110fmstats/june-2024.png),
[June 2025](../shots/v110fmstats/june-2025.png), [Y432 June 2024](../shots/v110fmstats/y432-june-2024.png). Themes and Full Screen:
[themes](../shots/v110fmstats/themes.png). Working:

![working](../shots/v110fmstats/working.png)

![search](../shots/v110fmstats/search.png)

## Faults of my own, found on the way

- "A less than B" added a third item instead of taking it away (2024 Q3(c)): fixed.
- A cdf with three letters stopped working when the order of its facts changed. The new suite found it: fixed, and any order is tried.
- U(0,6)+U(0,4) was called "approximately Normal", which is **wrong** for two values. It now gives E and Var and says it is not Normal; the
  Central Limit Theorem is used only for about 30 or more. A total of Poisson counts is named Poisson.

## How it was checked

- `v110fmstatstest.py`: the four papers' keys from HOME, with the scheme's answers and lines, searches, wrong input, + off.
- `v110fmstats_check.py`: 124 of its answers worked out again from the questions with SymPy and mpmath.
- Random questions against SciPy and SymPy (not in the repo), about 250 a run for tests and intervals and 194 for
  distributions. What differs: which small expected classes to combine when there is more than one way, a last digit when the value ends in
  exactly 5, and a probability under about 1E-12 shown as 0.
- Critical values for Spearman and Wilcoxon are the ones in the board's booklet; the others are calculated.
- Every new form and result was looked at on the sheets linked here.

- Speed: all 579 keys of `costtest.py` against main's simulator: none slower (171 are over its old baseline on both). A letter typed in Solve a
  Question's search costs up to 8% more, with 16 more types in the list.
- CGOS.g3a is 2,634,696 B (main 2,531,760 B, limit 3 MiB). No warnings from the new files.
- Tests changed: three count types from the end of the list or page through it, and allow for the 16 new ones. One recorded search (MASS) has
  a shorter scroll bar: a new row is last in its list; nothing else on that screen changed. One search word was taken out again, because "strong" must
  find nothing.
- Two emulator checks move with CGOS.g3a's **length**, not its code. A cold start is 2130 to 2155 ms, and SHIFT AC in a sum of 6 s switches off after 1126
  or 1734 ms (whether the save needs a sector erased first). Main's own file with zero bytes added up to this one's length gives the same 2145 and 1734 ms. Their limits
  are now above that range, 2155 and 1800 ms, with the reason next to them. They are the only limits that were raised.
- Full run, with the giac and test builds: 164 of 165 suites at baseline. The last, v1giactest, ran out of time while everything ran at once
  and passed on its own (52 of 52).

## What still loses marks, ranked

1. **New kinds of part** (about 25% of an unseen paper). In the three unseen papers most lost marks were one-off twists on a type that is
   there: a letter where a number was expected, "within one standard deviation", an exact P of a combination. Each fixed one is fixed for the
   type, but a new paper brings new ones.
2. **Comparing printed numbers** (2025 Q7(d), Y432 2024 Q5(d); 2 marks each): sample variances against 10 and 20, or a table of r values.
   The numbers are found, the comparison is left to the student.
3. **Reading a printed diagram** (2024 Q8(a), 2 marks): labelling two points.
4. **"Show that" a simple probability** (2023 Q1(a), 1 mark): four sixes, 1/1296. Nothing opens on those words.
5. **Spearman with tied values** uses 1-6Σd²÷(n(n²-1)) with shared ranks, as the booklet does; r of the ranks is slightly different.

Some answer rows are wider than the screen (▷ scrolls them): long intervals and three-column tables. The full line is in the working below.

## For Criftal

Nothing found in the Edexcel, GCSE or science parts, and nothing there was changed. One test of theirs, v110edexceltest, pages further
down the longer list of types.

## Notes

No inbox notes arrived for this job.

## On a real calculator

Added to the device list: the time of the slowest type (a cdf with three letters), a Wilcoxon test, and typing in the search with the longer list.
