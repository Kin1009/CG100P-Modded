# gcse-stats: probability and statistics (AQA 8300, Edexcel 1MA1, Higher)

Branch `gcse-stats`, from `gcse-base`. Twenty entries in Database > GCSE Maths, for both boards: `cgos/src/sci_gcse_stat.inc`.

## Marks

June 2022 to 2024, papers 2H and 3H. Before: 105 marks lost under "statistics", 6 more under number and search. Now 7 are still lost.
I re-marked my own work, knowing the answers: an independent sitting would be a fairer test.

Keys: HOME CATALOG, the words, EXE on the form; the values are in `cgos/tests/sci_gcse_stat_cases.py` under the paper's name.
"Lost" is out of what was lost before, not out of the whole part.

| Paper, part | Lost before | Lost now | Words, form, answer |
|---|---|---|---|
| aqa22-2H 8 | 2 | 0 | mean, Averages and Range: 110 |
| aqa22-2H 9(a), (b) | 3 | 0 | relative frequency: 0.275; 25 |
| aqa22-2H 14(a), (b) | 4 | 0 | crowd, Pie Chart: 236 degrees (measured), 19175; sample, Samples and Estimates |
| aqa22-2H 16(a) | 1 | 0 | mean, Charts and Averages: count the days open |
| aqa22-3H 3(a), (b) | 2 | 0 | best fit, outlier: Scatter Graphs (words; the student matches the picture) |
| aqa22-3H 14 | 2 | 0 | box plot: 14, 23 |
| aqa22-3H 17(a), (b) | 3 | 3 | Product Rule Counting is on branch gcse-number |
| aqa23-2H 7(c) | 2 | 0 | expected, Relative Frequency: 316 |
| aqa23-2H 14(a) to (d) | 8 | 0 | grouped, Mean of Grouped Data: 41/123=33.3 %, all 32 could be below, 20.2, the median is better |
| aqa23-2H 23 | 4 | 0 | cards, Pairs of Numbers, twice: 3/28 and 2/28 |
| aqa23-3H 9 | 3 | 0 | pie chart: 612 |
| aqa23-3H 12(a), (b), (c) | 4 | 0 | best estimate; relative frequency: 14.8 is not whole; 85 |
| aqa23-3H 15(a), (b) | 5 | 0 | histogram, All with others 180; box plot: upper quartile 20 |
| aqa24-2H 4(a) | 3 | 3 | a puzzle with six sections: no form for a one-off |
| aqa24-2H 7, 13, 16 | 7 | 0 | more trials; 7.52; lower quartile 4 and the drawing |
| aqa24-3H 3, 10, 16 | 5 | 0 | sample; dice: 93; 7/36 is greater than 1/6 |
| edx22-2H 10(a), 14, 16(a), (b) | 8 | 0 | half is in the box; Capture, Recapture; Venn: 44, 8, 12, 6, 4, 10, 0, 16 and 12/62 |
| edx22-3H 5 | 2 | 1 | frequency polygon, Charts and Averages: a list of mistakes; the student must see both in the picture |
| edx22-3H 17(a), (b), 21 | 9 | 0 | histogram: 90, 96, 44, 8, 6; 0.4n; Picking Counters: 11/21 |
| edx23-2H 9(a), (b), 10(b) | 4 | 0 | cumulative frequency: the points, 37.1; more than 60 |
| edx23-2H 16(a), (b), 22 | 6 | 0 | histogram: 2.4 cm, 120; 1-(4/5)^n-(1/5)^n |
| edx23-3H 24 | 5 | 0 | same colour, Picking Counters: (5x^2-23x+50)/(9x^2-3x) |
| edx24-2H 4 | 4 | 0 | discs, Probability Table: 70 |
| edx24-2H 11(a) to (d), 18 | 12 | 0 | 7, 28, 43, 54, 60; 3.60; 9.3; 5/28 |
| edx24-3H 11(a) | 3 | 0 | box plot: 47, 62 and the drawing; (b) is compared too |

Heights and angles read off a drawing are assumed to be read correctly.

About 11 of the marks won come from the word pages: the student reads the sentence and must fit it to the question.

## The forms

- **Probability**: Picking Counters (2 to 4 picks or n, put back or not, x in the bag, a probability given: the quadratic), Tree Diagram,
  Probability Table, Relative Frequency, Venn Diagram (two or three circles, given that, drawn), Two-Way Table, Pairs of Numbers.
- **Averages and Charts**: Averages and Range, Combined Mean, Mean of Grouped Data (and its polygon), Cumulative Frequency, Histogram,
  Box Plot (the five values, IQR or range; compares two), Pie Chart.
- **Samples, Estimates**: Capture, Recapture; Stratified Sample; Index Numbers; three pages of words.

## What an AQA A-level user sees differently

- Statistics, Histogram with a frequency list: if the values in the list go up unevenly and a frequency is above 1, "Unequal class widths?"
  shows once before the graph. The graph is the same. The old screen drew frequencies as heights and said nothing.
- HOME's search lists the new forms after everything it found before.
- In the science forms a letter in a number box is refused ("Type a number here, not a letter"): it was read as 0. A stored one shows its number.

## Engine (sci.c), small

The names' column of a table is as wide as its names; graphs may have a scale only or no axes; `sci_tick`. `scitest.py`: a short page counts as open
(the same line as gcse-geometry).

## Search words wanted (homesearch.c, catalog.c)

- "box plot", "quartile", "histogram", "grouped": the GCSE form is under the A-level cards. For a GCSE student it should be first.
- "choose", "characters", "how many different": Product Rule Counting (gcse-number).
- "cumulative frequency": Cuml() is first and gives Syntax ERROR without curly brackets.

## Left

- Spinner puzzles; sample spaces with expressions on the spinner; a Venn diagram with x in its regions (Edexcel's Solve a Question has one).
- Quartiles come from straight lines between the points; a drawn curve differs a little (inside the schemes' ranges in the papers).
- langlist.py does not read the .inc files, so the forms' own texts are not in the translation list. Speed was not measured on this PC.
- Two-Way Table, Capture, Recapture, Stratified Sample and Index Numbers have only two number cases each.
- Statistics' own box plot still treats five typed values as data: it can't know. The words lead to the form as well.

## Tests, size

`sci_gcse_stat_cases.py` (in scitest), `gcsestattest.py`. 200 random bags were checked against a full count in Python: 199 the same, one shows no
fraction because its denominator is above 100000 (the decimal is right). CGOS.g3a: 2566660 before, 2631160 after.
Pictures: `docs/shots/gcse-stats/`.

Recorded again, because Database has a GCSE Maths row now (a shorter scrollbar, one row more): v1dbtest my_back, my_menu_plus, my_menu_plus_lit;
v110polishtest database and database2 in four themes. `langlist.txt` written again.

Suites run: scitest 849, gcsestattest 44, lettertest, stattest, stattest2, searchtest, homesearchtest, catalogtest, edxstatstest, settingstest, apps1test,
v103themetest, v110dailytest, v110tracetest, v110mergetest, v1dbtest, v110polishtest: at baseline. v110searchtest and v200langtest: as main on this PC.
set2test stops with a KeyError ('Battery Warning'); it is not in baseline.txt, and it was not tried on gcse-base.
Most suites ran before the last source change (where the Venn graph's A and B stand); scitest, gcsestattest, stattest, stattest2, edxstatstest,
homesearchtest, v1dbtest, v110polishtest and v200langtest ran after it. The full run is the lead's.
