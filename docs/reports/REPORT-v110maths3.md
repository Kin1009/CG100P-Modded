# REPORT v110maths3: AQA A-level Maths Paper 3 (7357/3, pure and statistics) for CG100+ 2.0.0

Branch v110maths3. No other repo was touched, so there are no v110maths3 branches elsewhere. Nothing was flashed, copied to a
calculator, pushed or published. All sittings and tests are in the PC simulator, one part also in the emulator: **none of this was run
on a real calculator**.

## 1. Scores

Played as a student with no maths: start at HOME, type what the question prints, pick only what shares a word with the question or the
screen, press only what the screen says. A step that needs maths knowledge scores nothing. Marked by one marker from the mark scheme
only, so take each score as good to a few marks.

| Paper | First | After its own fixes |
|---|---|---|
| **June 2025: the honest score**, sat last, unseen, with the fixes of the other two in | **67/100** | about 82 |
| June 2019, unseen, with only June 2024's fixes in | 58/100 | about 88 |
| June 2024, sat before any source was read | 71/100 | about 98 |

- The right-hand column is on papers that were fixed for. It says the fixes work, not what a new paper would score.
- Every part before and after: [June 2024](../shots/v110maths3/june2024-before-after.png),
  [June 2019](../shots/v110maths3/june2019-unseen.png), [June 2025](../shots/v110maths3/june2025-unseen.png).

## 2. What still loses marks, ranked

Start here next time. The first four rows are whole question types; two of them are in other papers too.

| Marks | Question | Why |
|---|---|---|
| 8 | Jun19 Q6 (4), Jun25 Q12 (3), Jun25 Q1 (1) | proofs: nothing writes one out. The Paper 2 job has a Proof type on its own branch; check these again once it is merged |
| 6 | Jun25 Q11a (4), Q11c(ii) (2) | turning "decreases at a rate proportional to its surface area" into dV/dt=kA and finding k; saying what a rate means in context |
| 3 | Jun25 Q4 | logs with a letter for the base: Calculate gives Math ERROR |
| 2 | Jun25 Q10b(iii) | the days come out, turning them into weeks is left to the student |
| 2 | Jun25 Q9b, c | the asymptote x=4 is not named; one reason of the two why the sign change test fails |
| 2 | Jun25 Q13, Jun19 Q10 | pick a scatter diagram for a correlation |
| 2 | Jun19 Q16a | the old large data set (food bought), no longer in use |
| 1 each | Jun19 Q1, Q3, Q4, Q13c(ii); Jun25 Q2 | a domain that only the Working shows; an increasing sequence from its formula; where a sketch crosses the axes; a reason in context; the asymptotes of arctan |

Start with proofs once the Paper 2 job is in, then a "rate proportional to" row in Connected Rates or Differential Equation, then logs
with a letter base: those three carry over to other papers.

Two things slow a student down. Results with many parts (Two-Way Table, Venn Diagram) need a long scroll, and the answers don't say
which part of the question they are for. Binomial Distribution has three more rows to pass before Execute, Normal Distribution three,
Two Events two, Normal Test one.

## 3. What changed

All new screens: [new-forms.png](../shots/v110maths3/new-forms.png). Dark, a colour theme and Full Screen:
[themes-fullscreen.png](../shots/v110maths3/themes-fullscreen.png).

### New types in Solve a Question

| Type | For |
|---|---|
| **Two-Way Table: Probability** | the table's rows typed as printed: P(A), both, either, neither, given, independent or not. "Column totals" for a table where one person can be in two rows; it then says why the rows are not mutually exclusive |
| **Venn Diagram: Three Sets** | from whole sets or from the regions; one missing number is found; every "given" and "exactly two" |
| **Picked at Random** | two or more picked, with or without putting back; same kind, different kinds, at least one |
| **Mean, SD, Outliers, Compare** | from data, a frequency table or Σx and Σx²; the question's own rule for an outlier; two groups compared in sentences; whether a Normal model is suitable |
| **Model: a Formula Given** | the formula as printed, e.g. θ=5(4+λe^(-kt)): one or two constants from the facts, the limit, a value, a time, a rate |
| **Large Data Set: Cars** | what AQA's car data has in it, why a claim may be wrong, errors and blanks |

### Fuller answers in tools that were there

| Tool | What was wrong | Now |
|---|---|---|
| Hypothesis tests | "It may still be wrong" had no answer | where H0 is rejected: the chance of rejecting it when it is true. A sample's total can be typed instead of its mean |
| Binomial Distribution | no answer to "is it suitable?" | reasons for and against, two are enough; n or p from the mean and variance; the same on each of 5 days |
| Normal Distribution | nothing on the curve; one unknown at most | the curve's middle, inflections, 95% and quartiles; μ and σ together from two facts |
| Two Events | "neither" could not be typed | P(A'∩B') and P(B)÷P(A) can be given |
| Arc and Sector | decimals only | exact, e.g. 27(π-3), when the angle has π in it |
| Geometric Series | gave a sum to infinity of -0.1 for r=2 | "No sum to infinity: it diverges" |
| Binomial Expansion | the estimate used the whole power, not the terms asked for | uses the terms the question gives, with the exact value under it |
| Implicit Curve | needed both x and y; left a common factor in dy/dx | one is enough; dy/dx cancelled; shows that a curve misses an axis |
| Partial Fractions | integral as 4ln(3/2)+7/6 | also as 7/6+ln(81/16) |
| Circle | tangents from a point | their length and the angle between them |
| Area Between | "found numerically" for (x²-8x)ln x=0 | each factor set to 0 |
| transf() | one transformation only | two, in order |

**Wrong answers put right:** the sum to infinity above; the expansion estimate; and Working lines that printed 3×(1/50) as "31/50" or lost the brackets round a negative number.

### Finding the tool

- Paper 3's own words ("two way table", "venn", "without replacement", "outlier", "temperature", "large data set", "region
  inequalities") find the right row, usually first. Rows that were first before stay first unless the new one answers the question.
- Shading a region was already possible but its setting could not be found: a note in the search now says where it is.
- Measured with a script on 345 parts of eight 7357/3 papers, main against this branch: parts whose tool is in the first three rows for any
  of three natural searches went from 205 to 240 (501 to 565 of 800 marks). One part is no longer found: "state two assumptions in context
  for ... to be modelled as" a binomial.

## 4. How it was checked

- **v110maths3test** (new, 80 checks): 42 parts of the three papers replayed from HOME against the mark scheme's answers and method
  lines; three shaded regions; 14 searches from HOME and Solve a Question; four things typed wrong; + off shows none of it.
- **v110maths3_check.py** works out 48 of those answers again with SymPy and mpmath. All agree.
- The first screen of every saved part was looked at, before and after, and every new form in Light, Dark, a colour theme and Full Screen.
- Jun19 Q8, the two-constant model, was run on the calculator build in the emulator: same answers as the simulator.
- `tests/run.sh`: all 169 suites at baseline with main merged in, with the giac, HwBig and code map builds made here. In the full run three emulator
  suites timed out on a busy machine and one test still had its old search word; those four passed when run again.
- costtest: the same as main. Both have 172 keys over its old baseline, and no key costs more than 1.3% above main's.
- `./build.sh cgos`: 0 errors, 2,926,200 bytes (limit 3 MiB). The giac build also builds.

### Tests and screens changed

| Suites | Why |
|---|---|
| v1solve, v1solve2, v110edexcel | more rows in four forms: the same answers, more presses to reach Execute |
| v110fmstats, v110auditmaths | a new type is listed above the one the test opens |
| v110audituitest | opens the quartiles note with "interquartile", as "outlier" now opens the new type |
| searchtest | "venn" and "without replacement" list the new type first and the old row second |
| worktest | one more line for a geometric series: why it converges |
| v110edexcel, one frame | the scroll bar is shorter, as the test has one more line |
| opt1test | search lists have the new rows. Of the novices' key runs, the last screen's text differs in three, each by one row added below. Recorded from this build, so it only guards later changes |

## 5. Notes

- Inbox: no notes were left for this job.
- **For Criftal**: the large data set notes are about AQA's cars. With Edexcel chosen the type says so and gives nothing; Edexcel's
  weather data would need its own. Forms that other boards share have more rows (section 2), and P(X>x) questions from Edexcel papers
  now need those extra presses. No faults were seen in the Edexcel, GCSE or science tools; they were not looked at.
- The Paper 2 job, not merged yet, also adds a tangent from a point to Circle. When both are in, one of the two should go.
- What needs a real calculator is in the device list: speed of the new types and of the search, and typing during a long result.
