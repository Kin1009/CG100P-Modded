# GCSE number, algebra and statistics: the hunt after gcse-fix2, December 2026 (branch gcse-num2, from fc7bd89a with sci-table)

| Where | Was | Now |
|---|---|---|
| Tables | as in REPORT-sci-table.md | the same; in Averages and Range and Pairs of Numbers EXE goes down the list and RIGHT to the other one, as in Statistics' lists. Elsewhere EXE goes along the row |
| A number with a letter in a shape's field | 2+3x read as 5x | refused; 3a, 0.5a, 24x and a are read as before |
| Speed-Time Graph (GCSE only) | a typed distance ignored | refused when the graph does not give it |
| Repeated % Change, the multiplier | ignored outside 0.5 to 2 | every rate is a multiplier; over 10, or a decrease over 1, refused; years typed in the row that is looked for are named as not used |
| nth Term; Iteration | terms against a typed rule ignored | refused when they do not agree |
| Best Buy, how many needed | the price of one set against a total | whole packs at the found price or size; packs without prices are counted |
| Combined Mean, Pie Chart, HCF and LCM, Ratio Price Total | contradictions used | refused; angles that add up to less than 360 are named |
| Functions | ff(x)=x solved to false roots; an inverse outside its range; a cube root not read again | true for every x where it has a value; "ff(x) is never -3"; worked out |
| Error Interval, a negative cut off | -3.5 <= x < -3.4 | -3.5 < x <= -3.4 |
| Expand, Algebraic Fractions | (16x^8y^4)^(1/2) and 4/(3-root 5) left | 4x^4y^2; the root in a two-term bottom is taken out, with its line |
| Speed, Distance, Time | 1.6 used in silence when only the answer's unit changes | said |
| Straight Line; nth Term | a gradient with "It goes through", and 1, 8, 27, 64, refused | worked out |
| Averages, x as a missing frequency | "Type a number here, not a letter" | "Leave it empty: it is found" |

Also mended on the way: "Show that it is" was ignored for a number or an equation in Functions, and one line of its working named the wrong thing.

## Left

- f, g or h typed but not in "Work out" is not mentioned. "Then work out" after an equation with no solution is not either.
- Fraction sequences (1/2, 2/3, 3/4) and sums such as 1/(2+root 3)+1/(2-root 3) are still not done: no room in the 4 KB.
- The hunt's section B beyond the powers, the roots and the mile was not touched.

## Tests

- scitest 10502 of 10502, scitabletest 1717 of 1717, gcsestattest 65 of 65, gcsealgtest 54 of 54, gcseboardtest 238 of 238. No worse than their baselines: gcsecardtest,
  latetest, solveidtest, lettertest, nov1fix2test, homesearchtest, edxmechtest, edxalgebratest, v110maths2test; v200langtest lacks frames on this PC, as on main.
  After the last cut (the fraction sequences and sums) scitest, scitabletest, gcsestattest, gcsealgtest, gcseboardtest and nov1fix2test were run again. The full list was not run.
- gcseboard_alevel.txt: three searches list "Resistor for an LED" lower. That is main's change (main gives the same rows).
- New cases fail on fc7bd89a, apart from a few that hold what was right already (-7 to the nearest 1, 3x and 0.5a in Circle).
- The hunt's random scripts again: no new disagreement; Functions refuses 2 instead of 5. The ones left (Functions 6, Expand 1 looked at) are the checker's.
- Extra values: 407 filled-in cases, 848 tries with one more value typed into an empty place, and the answers that did not change were gone through.
- Boards 0 and 1: 1,169 replays (every Chemistry, Biology and Physics case, 22 searches with keys) against the sci-table build. One differs,
  Velocity-Time Graph with Edexcel, because that build has a newer main (edx-fix4) in it. Against fc7bd89a the science tables change as REPORT-sci-table.md says.
- CGOS.g3a (built with ROM_K 3700, not committed): fc7bd89a 3,651,244; with sci-table and its main merged 3,680,356; with this 3,684,296 (+3,940).
  The merge's few GCSE lines are in the middle figure. Nothing was put on a calculator.
