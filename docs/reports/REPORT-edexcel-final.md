# Edexcel A-level Maths (9MA0): scores, what was mended, what still loses marks

A summary of the sittings and of the reports named below, at main 22fe3326 (PR 169) with the two branches
that go in next, edx-last (3b8b4abd, which has edx-fix8) and edx-fix9 (3e94fa07). Nothing was changed for it.

## The scores

A paper is sat like this: somebody plays a student who knows no maths, types only what the question says, and copies what the
screen shows. The whole paper counts, all 300 marks of a series.

| Series | Paper 1 | Paper 2 | Statistics (31) | Mechanics (32) | Together | How it was sat |
|---|---|---|---|---|---|---|
| June 2022 | 30 | 51 | 35 | 21 | 137 of 300 | before any fix |
| June 2023 | 31 | 65 | 29 | 26 | 151 of 300 | before any fix |
| June 2024 | 52 | 52 | 34 | 21 | 159 of 300 | before any fix |
| **Before, all three** | | | | | **447 of 900** (149 a series) | |
| October 2021 | 69 | 63 | 32 | 42 | **206 of 300** | blind, after the first fixes |
| October 2020 | 72 | 61 | 30 | 49 | **212 of 300** | blind, after more fixes |

How far to trust this:

- **Before and after are different papers.** 149 against 206 and 212 is no exact measure of what the fixes gave. One paper can suit the tools better than another.
- **October 2020 was sat on newer builds than October 2021.** What October 2021 lost had been mended by then. Paper 2 of October 2020 was sat last,
  on a build that also had what Paper 1 of the same series led to. So 206 to 212 is no trend.
- **We marked them ourselves**, with the board's mark schemes. No examiner or teacher has looked.
- **Some marks were judgement calls.** If every one went against the calculator, October 2020 would be 164 (53, 47, 26, 38). October 2021 has no such sum on file.
- **No paper was sat blind again** after its own losses were mended.
- The June papers were read to build the tools. They were marked again by area (REPORT-edx-algebra, -calculus, -stats, -mech), by the people who wrote the
  fixes. There is no new score for them, and those marks would flatter.

What the marks were lost for, by the sitters' own labels:

| Label | June 2022 to 2024, of 900 | October 2021, of 300 | October 2020, of 300 |
|---|---|---|---|
| No tool does it | 307 | 64 | 44 |
| Right answer, lines of working missing | 62 | 8 | 23 |
| A tool does it, the question's words don't lead there | 33 | 7 | 19 |
| Wrong or misleading answer | 41 | 15 | 2 |
| Could not be typed | 10 | 0 | 0 |
| **Lost** | **453** | **94** | **88** |

## What was mended

All of this is in main, or in the next PR where the table says so.

| Area | What | PR |
|---|---|---|
| Letters | A letter is never read as 0, or as a stored value, without a word | 141 |
| Statistics | Seven question types (Venn, two-way table, histogram and others), Statistics Help | 142 |
| Mechanics, vectors | Letters kept, the lines of method, two new types | 143 |
| Algebra, functions, proof | Factor theorem and circles with a letter, ranges, inverses, Show That | 144 |
| Trigonometry, calculus | Lines of working, differential equations, areas, trapezium rule | 145 |
| Search | The words of the questions find the tool | 151 |
| Wrong answers | Fourteen, on both boards | 152 |
| October 2021, Paper 1 | Vectors from AB and BC, the first year, partial fractions, proof, two models | 157 |
| October 2021, Statistics and Mechanics | Part of a Venn circle, "given that", coding, letters in a table, a block going down a slope. Impossible values are refused | 159 |
| October 2021, Paper 2 | Geometric Series, a number times dh/dt, sectors in letters, a tank's equation, time below a level | 163 |
| October 2020, Paper 1 | Questions in a letter other than x, a trig equation of two angles, two joined circles, working lines | 166 |
| Pure tools, from a hunt | R Form with 2x, Discriminant, false statements beside right answers | 167 |
| Shared with GCSE | A third Exam Board, GCSE, in Settings. For A-level too: solve( of a double inequality, Triangle from more sets of facts, letters found by Identity Check | 168 |
| Mechanics (edx-fix7) | A typed value is used, refused or named as not used. Directions, friction at rest, "constant speed" | 169 |
| October 2020, papers 2 and 31 (edx-fix8) | Ranges and the values left out, every case in Proof, Venn with "not", the sum line in Discrete X, a hint for the median, R Form's Working | 170 |
| Smaller tools, rounding of halves (edx-fix9) | Connected Rates in any letter, "No inverse" where there is none, solve( with a modulus, Sine Model in radians. Halves round up | the one after 170, with this report |

PRs 160, 162 and 164 are about the sciences, 161 and 165 about room. PR 150 put 141 to 148 back into main after a merge had lost them.

## What the two blind series lost, by cause

182 marks: 94 in October 2021 and 88 in October 2020. Each lost mark is counted once. Where a part lost marks for two reasons, it stands under the bigger one.
The causes are finer than the sitters' labels, so the two tables don't match row by row.

"Still lost" is what main does not mend. For October 2021 it follows the menders' own replays, which were not blind. For October 2020 the logged keys of every
lost part were played for this report, and the parts still lost once more on edx-last (3b8b4abd). Paper 1's mended parts were not marked again.

What counts as won: the answer and its lines are on the tool's own screens. A sentence on a page of notes does not win a mark by itself (P31 3(a) and 3(g)).
A part whose conclusion is left to the student does not either (P2 16). Five parts that were lost are now won, 12 marks:

| Marks | Question | What the screen shows now |
|---|---|---|
| 5 | Oct20 P31 5(d) | "median" finds Normal Distribution, its help for Probability says 0.5, and the tool gives 5.87 with the lines |
| 3 | Oct20 P31 1(d) | "not B given C" can be chosen: r=0.16, s=0.08 |
| 2 | Oct20 P31 4(a) | The five terms, adding to 1 |
| 1 | Oct20 P2 13(a) | Both places where the function is undefined |
| 1 | Oct20 P32 1(d) | "constant speed" |

These were replays by somebody who knew the answers. 5(d) is the most generous: the student must open the help. Without it, 57 marks would still be lost.

| | Cause | Lost | October 2021 | October 2020 | Still lost |
|---|---|---|---|---|---|
| 1 | Lines of working are left out, or the printed form is not reached | 36 | P1 4(a) 2, 9(a) 3, 10(a) 2, 10(b) 4, 13 2, 14 1; P32 3(a) 1 | P1 1(b) 1, 4(b) 2, 10(a) 1, 12(a) 1, 14(a) 1, 15(a) 2, 15(b) 1; P2 3(a) 1, 5 3, 10(a) 4, 12(a)(i) 2; P31 4(a) 2 | **11** |
| 2 | Pure: takes only numbers, or has no box for what is given | 28 | P1 3(a) 2, 3(c) 1, 6(a) 2; P2 6(a) 1, 6(b) 2, 6(c) 2, 8(b) 4, 11(b) 4 | P2 2 3, 14(a) 3, 15(b) 4 | **10** |
| 3 | The tool exists, the words don't lead to it, or it doesn't say it fits | 19 | P1 8(c) 3, 12(b) 2 | P2 8 6, 13(b) 3; P31 5(d) 5 | **9** |
| 4 | No tool for the question, or it refuses it | 34 | P2 12(a) 3, 12(b) 2, 14(a) 4, 15(c) 4; P32 2(b) 4 | P1 11(b) 4, 12(b) 5; P31 3(f) 3, 4(c) 5 | **8** |
| 5 | A reason, a meaning or a comment is not said | 14 | P2 10(c) 1, 15(d) 1; P31 3(d) 2; P32 2(c) 2 | P1 13(a) 2, 13(b) 1; P2 1(c) 1, 9(b) 1; P31 3(a) 1, 3(g) 1; P32 1(d) 1 | **5** |
| 6 | Wrong answer or false message | 20 | P1 5(b) 1, 6(b) 1; P2 9 3, 14(b) 5, 14(c) 1; P31 4(d) 3; P32 3(b) 1 | P1 10(b) 1; P2 7(b) 3, 13(a) 1 | **3** |
| 7 | Proof by cases or contradiction | 12 | P1 15(i) 2, 15(ii) 3 | P1 16 4; P2 16 3 | **3** |
| 8 | The answer stops one step short | 3 | | P1 6(c) 1, 8 1; P2 1(b) 1 | **3** |
| 9 | Probability: no box for what is given | 16 | P31 3(b) 2, 5(c) 4, 6(a) 5, 6(b) 2 | P31 1(d) 3 | **0** |
| | **Together** | **182** | **94** | **88** | **52** |

P1 and P2 are the pure papers, P31 is Statistics, P32 Mechanics. The number after a question is the marks lost.

## What still loses marks in main, largest first

As main will be with edx-last and edx-fix9 in it.

| Marks | Question | Topic |
|---|---|---|
| 6 | Oct20 P2 8 | A cubic from its derivative and a factor: integrating is never named |
| 5 | Oct20 P31 4(c) | Four angles in a sequence: nothing says that they add to 360 |
| 4 | Oct20 P2 10(a) | cos 3A: the first line, cos(2A+A), is missing |
| 4 | Oct20 P2 15(b) | Two sums of one series, one a multiple of the other |
| 3 | Oct20 P2 2 | A point a third of the way, in letters |
| 3 | Oct20 P2 5 | Two exponential curves meet: the lines before the logs |
| 3 | Oct20 P2 7(b) | Stationary point rearranged: the false message is gone, now "Not shown", with no steps |
| 3 | Oct20 P2 13(b) | A derivative that is always positive: nothing leads to the quotient rule |
| 3 | Oct20 P2 14(a) | A circle that touches both axes, in letters |
| 3 | Oct20 P2 16 | Squares and multiples of 3: all three cases are there now, but the screen still opens with "Not true", and the student must write the conclusion |
| 3 | Oct20 P31 3(f) | Two new values: the mean stays, the median rises |
| 2 | Oct20 P2 12(a)(i) | Area integral: sin 2t written out, the integral line |
| 1 each, 9 | Oct20 P1 6(c), 8; P2 1(b), 1(c), 3(a), 9(b); P31 3(a), 3(g); Oct21 P1 10(b) | Time of day; n=Ae^(kt); trapezium estimate scaled, and its accuracy; a multiplied-out line; verdict on a model; what a range is; why the SD falls; ends of a range |
| 1 | Oct21 P31 3(d) | Wind directions: the facts are there, the student must place the stations |
| **52** | | |

What is in main, and what is left:

| Work | Where it is | Of the 64 marks still lost at PR 167 |
|---|---|---|
| edx-fix6 | main, PR 167 | none |
| edx-fix7 | main, PR 169 | 1 won |
| edx-fix8 | next PR | 11 won |
| edx-fix9 | next PR | none; it mends wrong answers from a hunt |
| Steps for P2 7(b) | branch edx-fix8-steps. **Stays out**: right on 9 of 13 test curves, for 1,068 bytes | 3 left |
| All the rest | no branch | 49 left |

## Faults that cost no mark in these papers

Hunts played the tools apart from any paper. They found wrong answers that the eight blind papers did not show.

| Hunt | Where it is mended |
|---|---|
| The first, pure, statistics and mechanics | PR 152 |
| Statistics and mechanics | PR 159 |
| Pure | PR 166 and 167, the main faults |
| Mechanics | PR 169: typed values ignored without a word, friction the wrong way |
| Smaller tools | The next PR (edx-fix9): Connected Rates in a letter (AQA). PR 169: distance when v has several zeros (AQA) |

So a wrong answer is still possible in a question that no paper here has asked.

## What was never checked

- **Nothing has run on a real calculator.** Every score comes from the simulator. Speed on the calculator was not measured either.
- **In main from PR 169 until the next one, the test latetest fails two checks** (linef and headf). It is mended with edx-fix8.
- The next PR's code was played on edx-last. edx-fix9 was not in that build, and main with both was not played for this report.
- No blind paper has been sat on today's main. October 2020 and 2021 are used up: a fair test needs a paper that nobody here has opened.
- No 9MA0 paper of 2018 or 2019 was sat, and no AS paper. An earlier report (REPORT-v110edexcel) left the 2018 and 2019 statistics and mechanics out
  because their files gave no text.
- Nobody outside has marked anything, and no real student has tried a paper with it.
- The "still lost" column trusts the menders for October 2021. For Paper 1 of October 2020 we saw the new lines, but gave no new marks.
- The branch reports named here say that the full run of all suites was not done on them. They ran the suites near their changes.

## Where the files disagree

- The scores and the marks per part agree in every sitting file: all 20 papers were added up again.
- October 2021 Paper 1 has 15 marks under "no tool". Its summary says that one of them, in 9(a), is a wrong answer. It is counted as the file has it.
- October 2020 Paper 2, 7(b) is under "no tool" in the file, but the screen made a false statement. Here it stands under the wrong answers and false messages.
- edx-fix2's report gives October 2021 Paper 1 as 99 of 100 and edx-fix4's gives Statistics 49 of 50; edx-fix3's gives Paper 2 100 and edx-fix4's Mechanics 50. All four
  are replays with the paper open. They are **not** scores.
