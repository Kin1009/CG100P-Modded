# edx-stats: Edexcel A-level statistics (9MA0/31)

Branch `edx-stats`. Papers replayed: June 2022, 2023 and 2024, paper 31, statistics section.

## Marks (each of 50)

| Paper | Before | Now, found from the question's words | When the search words below are in |
|---|---|---|---|
| Jun22 | 35 | 46 | 50 |
| Jun23 | 29 | 46 | 50 |
| Jun24 | 34 | 44 | 50 |

The last column is an estimate: those answers are on the calculator, but today only a student who opens Database > Formulae >
Statistics Help sees them. I re-marked my own work, knowing the answers; an independent sitting would be a fairer test.

## What is new (all of it with Edexcel only, unless said)

Solve a Question has seven more types:

- **Venn Diagram**: two or three circles, each region a number or a letter, people or probabilities; independence, up to two given
  probabilities, P(... given ...) with "not". Finds the letters (both answers when there are two) and, with a letter left, the greatest and
  least value.
- **Two-Way Table, Venn**: 2 to 4 rows, with a percentage of each row: the eight regions and the probabilities.
- **Two Normals, Both**: two probabilities, the assumption of independence, the product.
- **Expected Profit**: up to three prices, extra costs, the cost of each, how many.
- **Same P(S and X=x)**: x times p constant: each probability from the last, the values, k from an experiment and whether the model fails.
- **Histogram**: areas, scaling to a total, part of a bar.
- **Curve on a Histogram**: k from the total, limits changed to the curve's units, the probability, a limitation.

Types that were there:

- **Two Events** also takes given not B, given not A, only A, only B, neither; gives P(A|B') and P(B|A'); with P(A) and P(B) alone gives the
  greatest and least overlap. Its missing-value message is now true when Independent is chosen.
- **Binomial Test** with x left empty gives the critical region and its actual level.
- **Binomial / Normal Distribution**: "Aim %" compares the probability with an aim, in words.
- **Correlation Test** ends with "as ___ increases, ___ decreases".
- These extra rows are above Execute (UP reaches them). EXE passes them by, so the old key presses still work.
- Letters follow the shared guard (`letters.h`, branch `letter-guard`, which this branch is built on): one with nothing stored is refused, a stored
  one is used and shown ("K=0.2 (stored)"). Venn regions, the rule of Same P(S and X=x) and the curve on a histogram keep their letters exactly.

**Database > Formulae > Statistics Help**: "Large Data Set" and "Statistics in Words".

Typing a command:

- BinomialCD(, PoissonCD(, GeoCD( and HypergeoCD( take one more value for lower and upper; the hint no longer calls that "Too many values".
- In a template that already has a comma, the comma key steps over it when nothing is typed after it. It used to add a second: Syntax ERROR.
- Discrete (Table) with three or more letters says "At most 2 letters" and where to go.

## What an AQA user sees differently

Nothing: every change asks for Edexcel first. The types' list, the forms, eight searches and AQA's suites are the same as before. The hint and
comma changes would help AQA too, but `ux6test`, `nov4fix2test` and `opt1test` pin what AQA shows now, so I left it: a decision for the lead.

## Each lost part again

Keys start with HOME CATALOG, the words, EXE; the fields are in `cgos/tests/edxstatstest.py` under the same names.

| Paper, part | Before | After | Words, answer |
|---|---|---|---|
| Jun22 2(c) | 2/5 | 5/5 | expected profit: 12231 pence |
| Jun22 2(d) | 3/4 | 4/4 | binomial distribution, Aim 95: unlikely to meet it |
| Jun22 3(a) | 0/1 | 0/1 (1) | Large Data Set: tr |
| Jun22 3(c) | 0/2 | 0/2 (2) | Large Data Set: stations north to south; the two means are compared by the student |
| Jun22 5(c) | 0/4 | 4/4 | venn, two-way table: 481, 123, 247, 40, 259, 412, 133, 130 |
| Jun22 5(e), (f) | 0/3 | 3/3 | the same screen: 263/1825, 728/891 |
| Jun22 6(a) | 0/1 | 0/1 (1) | Statistics in Words |
| Jun23 1(b), (c) | 1/5 | 5/5 | venn: p=0.2, q=0.07, 0.325 |
| Jun23 3(a), (c) | 0/4 | 0/4 (4) | Large Data Set: replace tr; winter missing |
| Jun23 5(a), (b), (c) | 1/8 | 8/8 | spinner: 0.08, 0.2, 0.32, 0.4; k=30, 1.5>1 |
| Jun23 6(d), (e)(ii), (f) | 0/6 | 6/6 | histogram, curve: k=99.07, 0.5907, none over 40 |
| Jun24 2(a), (c), (d) | 0/3 | 0/3 (3) | Statistics in Words |
| Jun24 3(a), (c) | 0/3 | 0/3 (3) | Large Data Set: rainfall, October |
| Jun24 5(b), (c) | 1/4 | 4/4 | assumption: independent, 0.0113 |
| Jun24 6(b), (c), (d) | 1/8 | 8/8 | venn: p=0.13, 0.4, q=0.15 and r=0.07 |

(n): what it becomes once the search words lead there.

## Search words wanted (homesearch.c and catalog.c's screens[]; I may not edit them)

- Large Data Set (`SC_LEARN`, a=8): large data set, trace, tr, cleaned, rainfall, windspeed, temperature, weather, station, Leuchars, Leeming,
  Heathrow, Hurn, Camborne, Beijing, Jacksonville, Perth, hemisphere, month, sunshine, cloud, oktas, knots, visibility, pressure
- Statistics in Words (`SC_LEARN`, a=9): interpret, relationship, scatter diagram, gradient in context, suitable model, linear model, improved model,
  choose k, limitation, extrapolation, assumption
- Two Events: given not, not B, greatest value, least value
- Venn Diagram: complete the venn, regions, mutually exclusive
- Two Normals, Both: necessary assumption, proportion of both
- Curve on a Histogram: find k, limitation, model
- Binomial Distribution: aim, accepted, batch

New types must have a row in `solve_keys[]` (catalog.c), so I added those seven rows and no other words.

## Where the large data set facts come from

- Pearson, *Statistics and Mechanics Year 1/AS*, sample chapter 1, printed pages 11-16: years, stations, variables, units, tr, n/a, Beaufort scale:
  https://www.pearson.com/content/dam/one-dot-com/one-dot-com/international-schools/pdfs/secondary-curriculum/uk-a-as-level-mathematics/A-Level-Maths-Statistics-and-Mechanics-Pupil-Book-sample.pdf
- Pearson, GCE Mathematics assessment guide, page 9:
  https://qualifications.pearson.com/content/dam/pdf/A%20Level/Mathematics/2017/Teaching%20and%20learning%20materials/gce-maths-assessment-guide.pdf
- Mark schemes 9MA0/31 Jun22 Q3, Jun23 Q3, Jun24 Q3: tr as a number from 0 to 0.05, winter wetter, rainfall's large spread, October in Perth.
- Pearson's spreadsheet itself could not be opened (its links go to a web page), so no value of the data was checked.

## Tests

- New: `edxstatstest` (74): 39 worked cases (the three papers, and others by hand or SciPy), 12 refusals, 3 stored letters, the comma and hint,
  the pages, AQA's lists and forms.
- `v110edexceltest`: the Formulae list has one more row, so its list check, the keys to the tables (UP UP) and the frame `list.png` changed.
- `lettertest`: 1812 to 1988. It now reads `x_eqx_stats.h` and Edexcel's extra rows, and every number field of them has a case. Controls recorded
  again: Edexcel's Two Events (4) and Correlation Test (2), which have new answer rows. No AQA control changed.
- `tools/langlist.py` now also reads the two new `_stats.h` files; `langlist.txt` was written again. The new texts are in English only.
- Speed was not measured (this PC has no instruction counter).

All suites (`bin/suites`, on letter-guard 2066c311): "VERDICT: NO SUITE WORSE THAN MAIN", 164 suites. 30 of them are short of their baseline on this PC,
as main is here, because it lacks private files and an instruction counter:
fndisttest mattest nov3fix1test ez2test theme2test v1giactest v1pwrtest v1mergetest v1hookstest v1graphtest v1hwtest onbtest v1insttest
v101boottest v101settest v101darktest v101tlbtest v101insttest v101crashtest v110slidertest v103powertest v110searchtest v110filestest
v110idletest v110colourtest v1g3dtest v101pythontest v200langtest v200boottest v200countrytest.

CGOS.g3a: 2,351,372 bytes on letter-guard (2066c311), 2,399,392 with this branch (+48,020). No new compiler warnings.

## Still open, by marks

1. The search words above: 14 marks in these three papers.
2. "Give a reason" answers still need the question's own words in the gaps (___).
3. Venn Diagram: at most two given probabilities; a quadratic is solved for one letter only. It says so when it cannot finish.
4. A Binomial Test on AQA still needs an x, and AQA's Two Events still says "Give P(A), P(B) and one more" with Independent chosen.
5. The Normal form's "Assumptions" page, which talks about bell-shaped data, is as it was.
