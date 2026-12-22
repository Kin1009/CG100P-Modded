# REPORT v110edexcel: exam boards (AQA, Edexcel) for CG100+ 2.0.0

Branch v110edexcel (worktree ~/dev/cg100-addins-v110edexcel). No other repo was touched, so there are no v110edexcel branches elsewhere.
Nothing was flashed, copied to a calculator, pushed or published. Inbox: no notes (the file never appeared).

**For you to decide:** people updating from 1.0.x are not asked for their board (the tour is not shown again); they stay on AQA and
change it in Settings. To ask everyone once, raise ONB_VERSION in onboard.c.

## 1. The choice of board

What was wrong: CG100+ knew AQA only.

What changed:
- **The tour** has one more page, 6 of 7: "Which exam board?", AQA lit, UP/DOWN and OK. BACK (Skip) leaves AQA.
- **Calculate > Settings > Exam Board** (AQA / Edexcel), the first of CG100+'s own rows. HOME search finds it with EXAM BOARD, AQA, EDEXCEL,
  PEARSON, not with short starts like EX or B, so those lists are as before. It is there, not in System > CG100+, because that page is hidden in the normal build. Reset > Settings puts AQA back. The rows under it have
  their shortcut key moved on by one (Answer Form: 0 before, A now).
- **board.c** is the table: one row for each board (name, titles, sheets, whether it has tables, its Help line, which answer rules).
  OCR's pages are one more row and its text. New question types or answer rules for OCR would still need code.
- With extras off (SIM_VANILLA=1) the board is always AQA and the row is not there.

How it was checked: v110edexceltest (setting, search, tour with keys, kept over an exit, extras off).

## 2. Edexcel's formulae and tables

All in Database > Formulae, with the same layout and keys as AQA's. Titles name the board: "Formulae: Edexcel", "Edexcel: Booklet".

| Page | Pearson's document |
|---|---|
| A-level: Booklet | Mathematical Formulae and Statistical Tables, Issue 1, July 2017, A level Mathematics (booklet pages 5-8) |
| Statistical Tables | the same booklet: binomial cumulative, normal percentage points, PMCC, random numbers (from page 29; the last three on 34, 37, 38) |
| A-level: Must Know | 9MA0 specification, Issue 4, Appendix 1 (from page 49) |
| GCSE: Formulae | 1MA1 Higher Exam Aid, 2026 assessment window (W87991A), page 2 |

- Must Know and GCSE have the same content in both boards' documents, so both boards show one text.
- **The tables** are new: the binomial for every n and p printed (LEFT/RIGHT: p, then the next n), the others as printed. HOME search:
  TABLES, PERCENTAGE POINTS, CRITICAL VALUES, RANDOM NUMBERS. A row with an arrow in the booklet opens its table or its tool.
- The binomial table is worked out, not stored. All its printed values agree; 0.03125 is shown as 0.0312, as Pearson prints it. One
  printed PMCC value (n=23, 2.5%) differs from the computed one: the printed one is shown.
- **2027 GCSE sheet: not checked.** Pearson's site gave a web page, not the PDF. Compare it when it can be downloaded.
- **Further Maths (9FM0) is left out**: its two booklet sections and more tables are not a small step.

How it was checked: v110edexceltest reads every line of the booklet and every value of the four tables off the screen, against the values
taken from Pearson's PDF, and compares frames.

## 3. Past papers

22 questions from 2022-2024 worked by key, against Pearson's mark schemes, all in v110edexceltest. P31 is Statistics, P32 Mechanics.
The 2018 and 2019 papers for Statistics and Mechanics gave no text, so they were not used.

| Question | The scheme wants | Before | Now |
|---|---|---|---|
| Jun22 P31 Q1a binomial | 0.0197, 0.920 | the same | no change |
| Jun22 P31 Q1b normal approximation | N(120, 62.4), 110.5, 0.885 | no such type | **new type** |
| Jun22 P31 Q2ab normal, find σ | σ=0.05, 0.849 | the same | no change |
| Jun22 P31 Q2d binomial | 0.918 | the same | no change |
| Jun22 P31 Q4 two-tailed critical region | X≤0 or X≥10, 0.0297 | the same | no change |
| Jun22 P31 Q6c exponential model | a=83.2, n=-0.05 | the same | no change |
| Jun23 P31 Q2d binomial test, p=1/7 | H0: p=1/7, 0.0383, reject | p as a decimal | **p stays a fraction** |
| Jun23 P31 Q4bc normal test | 0.02814, p-value 0.05628, region from 177.25 | no p-value or region | **both given** |
| Jun24 P31 Q1d normal approximation | N(100, 83.3), 95.5, 0.689 | no such type | **new type** |
| Jun24 P31 Q2b PMCC test | 0.5494, do not reject | the same | no change |
| Jun22 P32 Q1c variable acceleration | -62i+24j | the same | no change |
| Jun22 P32 Q2b inclined plane | R=39.2, 1.96 down the plane | the same | no change |
| Jun22 P32 Q3 F=ma with vectors | 1.5i+0.5j | the same | no change |
| Jun22 P32 Q4 ladder on a peg | 6/5 Mg, 57/25 Mg, 8/19 | no such type | **new type** |
| Jun23 P32 Q1 suvat | 16, 40 | the same | no change |
| Jun23 P32 Q4a vectors | -4i+2j | the same | no change |
| Jun23 P32 Q6 ladder, smooth wall | 2/3 Mg, 2/3, √13/3 Mg | no such type | **new type** |
| Jun24 P32 Q5 projectile | 120 m, 22.5 m | the same | 3 s.f. by default |
| Jun24 P32 Q6 rod and string | 2/5 Mg, 8/19 | no such type | **new type** |
| Jun23 P2 Q7 implicit normal | 13x-11y+81=0 | y=mx+c only | **also ax+by+c=0** |
| Jun24 P1 Q10 tangent | 12x+y-48=0 | y=mx+c only | **also ax+by+c=0** |
| Jun23 P2 Q13c partial fractions, integral | 6 ln(17/16) - 45/136 | the same | no change |

With Edexcel, statistics and mechanics answers also start at 3 s.f. (Accuracy still changes it; short exact answers are not padded).

**Still missing, for every board:** a projectile given only its range and greatest height (Jun22 P32 Q5) gets the right answers but says
"No steps for these numbers".

## 4. The words

Help and the pages name the chosen board, and Help's Formulae line says where to change it. The suite reads Formulae, Help, the question types and search with each board: no "AQA" with
Edexcel and no "Edexcel" with AQA. The Exam Board row and the tour's question name both, as they must. Base-N's AQA notes stay.

## 5. AQA is unchanged

- 86 screens and workings with AQA (each question above but the ladders, every Formulae page, 15 searches) were compared byte for byte
  with main's simulator. Two differ, the searches EDEXCEL and AQA: they now list the Exam Board row.
- Older suites changed only for the extra tour page and the extra Settings row: onbtest, v101listtest, v103powertest, v103themetest,
  v110fixtest and v101emu.py, the emulator suites' tour (one more key each), and three v101indextest frames and one of v101settest's recorded again.
  opt1test's recorded searches and screens did not change. No baseline went down.

## 6. Size and suites

- With main merged up to 3adaf88e (v110fin, v110polish, v110mytheme): the normal, memory test, HwBig and giac builds have 0 errors, and
  the whole tests/run.sh is ALL AT BASELINE. New: v110edexceltest, 149 of 149. onbtest went up from 182 to 184.
- CGOS.g3a is 2,095,324 B: **1,828 B under the 2 MiB limit**. The next lane that adds much must free room first.
- The formula text is packed (v110mytheme packed it too: one copy is kept, tools/sheets.c, then tools/mksheets.py). The text of x_solve.c
  and help.c is unpacked after HOME's first frame.
- v110edexceltest also checks frames in one dark theme, in Full Screen, and with extras off. Dark, OLED and both Femboy themes were looked
  at (themes.png) before the last merge of main. The calculator itself was not used:
  four lines are in DEVICE-TODO.md.

## Screens (docs/shots/v110edexcel/, all looked at)

- board.png: the tour's question, the setting, the searches
- booklet.png: the booklet page by page
- tables.png: the four tables, Full Screen, a dark theme, GCSE
- answers.png: the new types and the changed answers
- themes.png: the new screens in every theme
