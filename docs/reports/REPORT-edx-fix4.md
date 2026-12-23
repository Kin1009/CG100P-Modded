# Edexcel fix 4: 9MA0/31 and 9MA0/32, October 2021

Branch `edx-fix4`, from 5bdddeeb. The two papers were open, so the marks below are a check of the fixes, not a blind sitting.

## Faults mended

Edexcel only unless it says both boards. New rows come after a form's own rows: EXE on the last own row still goes to Execute, UP reaches them.

| Fault | Now |
|---|---|
| Venn tools tested whole circles only, and said "not independent" for a part | Test event 1, 2: each a circle, its complement, or two joined by and, and not, or, neither. The answer names both events (both boards in the three-set tool) |
| Normal and Binomial Distribution had no "given that" | Given X from, to: P(A&#124;B)=P(A and B)/P(B), also for "find x" (Normal) and the aim |
| Coded data gave the mean of y unlabelled | Mean, SD, Outliers has Coding (y=(x-a)/b as printed) and which letter was typed; answers read Mean(y), Mean(x), and so for SD, variance, median, IQR, limits |
| No tool for grouped data | The same form: Class ends, Percentile. Mean and SD from midpoints, median, quartiles, percentile by interpolation |
| Tables with several letters stopped at "Two letters need E(X) too" | Total 1 is shown; logs to one base become a product; Letters are: whole, or whole and different, are searched for. One solution: E, Var and the rest go on. Several: listed, and it stops. Total of two values of X is new |
| "P(X=x) as Letters a, b, c" came first for a probability table, for which it is wrong | Renamed "Same P(S and X=x) for Every x" |
| Normal test needed a sample mean | Empty: the critical region |
| Histogram had no bar sizes in cm, nor a table's frequencies | Both |
| Large Data Set had nothing on wind direction | Named by where it blows from; clockwise round high pressure (source: mark scheme of 9MA0/31 October 2021, Q3d); what counts as high; where each UK station is |
| Rod at a wall with a push: "Slip down" by default gave -1/10 for 9/10 (both boards) | With a push and friction it asks which way; a push below 0 is refused |
| "Push=0 N" beside 9mg/10 (both boards) | g had no value in that tool, so any answer in g read 0. Set for every Further Mechanics tool |
| Pulley, block going down the slope: refused | Direction found from the masses, both equations of motion; asks when the letters don't settle it |
| Slope typed as 3/4 was read as 0.75 degrees (both boards) | Refused under 1 degree. Slope given as sin, cos or tan is new (Edexcel) |
| a given and the masses' letter cancels: "m=0 kg, T=0 N" (both boards) | μ is found; below 0 is refused |
| Ladder went straight to F=μR | F≤μR and μ≥ first, then the limiting case |
| Velocity-time graph with no numbers | How to sketch it, in words; with corners, the points to join |

## AQA screens that change

1. Venn Diagram: Three Sets: two rows (Test event 1, 2), and the line "For a part of a circle: name it in Test event 1, 2" with its answer row, after the whole-circle tests.
2. Further: Rod or Prism, Rough Wall: "About to" starts at Not said; with a push and friction it must be chosen; a push below 0 is refused; answers in g no longer read 0.
3. Connected Particles, one on a slope: an angle under 1 degree is refused.
4. Connected Particles, on a table or slope: a given and the letter cancelling finds μ, not m=0 kg; μ below 0 is refused.

## Both papers replayed (not blind)

Every key sequence in the two results.json was replayed on 5bdddeeb and on this branch. Parts that had full marks show the same answers. In 1(c) of 31, "conditional probability" now lists Normal Distribution among its rows, so the old count of DOWNs lands on another row; the tool it used is still listed.

| Part | Was | Now | Why |
|---|---|---|---|
| 31 3(b) | 0/2 | 2/2 | Mean(x)=1017.133 |
| 31 3(d) | 0/2 | 1/2 | Facts are on the page; the student must still judge the pressure high and place Heathrow between the other two. Marked down for that |
| 31 4(d) | 0/3 | 3/3 | 0.48×0.25=0.12, independent |
| 31 5(c) | 0/4 | 4/4 | 0.7749÷0.9148=0.847 |
| 31 6(a) | 0/5 | 5/5 | abc=36, each above 1; 2, 3, 6 |
| 31 6(b) | 0/2 | 2/2 | 0.3814 |
| 32 2(b) | 3/7 | 7/7 | both equations, a=g/10 |
| 32 2(c) | 0/2 | 2/2 | straight line from the origin, and why |
| 32 3(a) | 4/5 | 5/5 | F≤μR, μ≥0.5 cot θ |
| 32 3(b) | 4/5 | 5/5 | 9/10; "slip down" is refused |

9MA0/31: 32 to 49 of 50. 9MA0/32: 42 to 50 of 50.

## Question types of the statistics specification

"Tried" was played on this branch with numbers of my own; "suite" was not tried again by me and rests on an existing suite; "search" means only that the words lead to the row named.

| Type | Before | After | Checked by |
|---|---|---|---|
| Sampling methods, stratified | page | same | search |
| Histogram: frequencies, part bars | yes | same | tried |
| Histogram: bar width and height in cm, from a table | no | yes | tried |
| Box plot, cumulative frequency | rows for them | same | search |
| Mean, SD from data or sums | yes | same | tried |
| Grouped data: mean, SD, interpolation, percentile | no | yes | tried |
| Coding | no | yes | tried |
| Outliers | yes | same | tried |
| Regression line, its gradient in words | yes | same | search |
| Change of variable with logs | tool exists, words lead to Impulse | same | tried the search; see below |
| Correlation test | yes | same | tried |
| Venn, whole circles | yes | same | tried |
| Independence of part of a circle | wrong | yes | tried |
| Tree diagram, two branches | yes | same | tried |
| Two-way table, three branches | yes | same | suite |
| Picking without replacement | row found | same | search |
| Discrete table, one letter, k(x+1), a/x | yes | same | tried |
| Discrete table, several letters, logs, whole numbers | no | yes | tried |
| Two values of X: equal, first bigger | yes when P is known | same | tried |
| Two values of X: their total | no | yes | tried |
| Binomial probabilities, mean, variance | yes | same | tried |
| Binomial, given that | no | yes | tried |
| Normal: probability, unknown mean and SD | yes | same | tried |
| Normal, given that | no | yes | tried |
| Normal approximation | yes | same | tried |
| Binomial test and critical region | yes | same | suite |
| Normal test of a mean | yes | same | tried |
| Normal test: critical region alone | no | yes | tried |
| Large Data Set: wind | no | yes | tried |

## Search words wanted in homesearch.c

- change of variable, coding with logs: `linmodel()`
- grouped data, linear interpolation: Mean, SD, Outliers, Compare
- wind direction, high pressure: Large Data Set
- log probability, sum of probabilities, two values of x: Further: Discrete X
- given that: Conditional Probability before Show That

## Left, and limits

- No drawn velocity-time graph: words and corner points only.
- Whole-number letters: only when each probability holds one letter, up to 4 letters and 200.
- Two Events and Two-Way Table were not given named events.
- tools/langlist.txt was not written again: the file is all line numbers and would clash with the other branches. Run tools/langlist.py after the merge.
- Speed was not measured: the counters are missing on this PC.

## Size

CGOS.g3a 3273836 bytes, from 3,251,200: +22636 bytes. The aim was +15 KB, so it is over. About 16 KB of the first 18 KB was code, most of it in Mean, SD, Outliers (4 KB and its helpers), the letters (3.4 KB) and Normal (1.6 KB). Fixed memory: +1152 bytes (.bss and .gint_bss).

## Tests

New suites `oct21stattest` (109) and `oct21mechtest` (38). On 5bdddeeb they pass 3 and 1. Changed tests: `edxsearch_words.txt` and `edxsearchtest` (the renamed row), `edxmechtest` (≤ for = in one ladder line), `v110fmmechtest` (one more DOWN at About to), `edxstatstest` (the histogram's two new rows), `lettertest` (reads the new rows; Edexcel controls of the changed forms recorded again, no AQA control changed). The full run was not done.
