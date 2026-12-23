# gcse-board: Exam Board gets GCSE

Calculate > SETTINGS > Exam Board: AQA, Edexcel, **GCSE** (value 2). It is for GCSE Higher with either board (AQA 8300, Edexcel 1MA1).
Branch `gcse-board`, from `gcse` (08f832fd) with main **9522766b** merged in. "Main" below is 9522766b. ce029170 was not merged: it lacks `sci*.c`,
`letters.c`, `x_alg.c`, `x_mech.c` and `x_ecalc.inc`.

To ask in code (`board.h`): `bool board_gcse(void)`; `bool board_fixes(void)` is Edexcel or GCSE. Both are false with the + off.
`cas_gcse` is the same for the CAS files. **SIM_BOARD=2 and `bin/play -b 2` mean GCSE** (play's help text names only 0 and 1: not my file).

## What GCSE brings

- Database: GCSE Maths is the first row, **with GCSE only**. The others follow in their order. With AQA and Edexcel the rows are main's. When GCSE is
  chosen or left, Database starts at its first row again; between AQA and Edexcel it opens where it was left, as on main.
- HOME's search: GCSE Maths' forms, before the sciences', **with GCSE only**.
- Database > Formulae ("Formulae: GCSE"): Formulae Sheet, Must Know, Exact Values (degrees only). Unit Circle and the A-level pages are not listed.
- FORMAT's Standard Form and Ordinary Number, Compound Interest's line, "Unequal class widths?".
- The tour's question has the third row, with its own two lines when lit (AQA and Edexcel: "Not sure? Leave it as it is", as on main). Help's line about Formulae has GCSE's words.
- Saved settings keep their meaning. A saved board that does not exist gives AQA and **the other settings stay** (before, the whole file was refused).
  An older CG100+ that reads a file with GCSE in it still refuses the file: factory settings there.

### The formulae, and what they were checked against

- Formulae Sheet: main's text, unchanged. Read against two public documents, not committed: AQA's 8300 Higher insert "for exams in 2027" and
  Pearson's 1MA1 Higher Exam Aid for 2026. They print the same formulae. **Pearson's for 2027 was not found.** AQA says its 2027 sheet has the content of 2026's.
- Must Know (new): what the sheet does not have, from AQA's 8300 specification (3.1 to 3.6). Its last part, "Given in the question", is the
  specification's Appendix: cone, sphere, constant acceleration. Pearson also gives a pyramid's volume; that is not on the page.
  The wording of the page is mine. Pearson's specification was not read line by line against it.

## Every test on the board

GCSE = AQA unless said.

| Where | What it decides | GCSE |
|---|---|---|
| board.c `board()` | the row of the table; out of range: AQA | own row |
| settings.c list, load, search words | names, saved value | third name; bad value: AQA |
| onboard.c `draw_board`, UP/DOWN | rows and lines (uses NBOARDS) | own lines |
| dblearn.c `learn_open`, `learn_run` | pages and rows | own rows; no radians |
| help.c `@BD` | Help's line | own line |
| catalog.c `tables` (2) | Statistical Tables found in search | no, as AQA |
| catalog.c hint of BinomialCD( and the like | "One more is right: lower, upper, then the rest" | **on** (fix) |
| calc.c comma key | steps over the template's own comma | **on** (fix) |
| cas_show.c `put_pow` | (sin(2x)) squared in brackets | **on** (fix) |
| cas_tools.c iteration | "Not settled yet: more steps go to ..." | **on** (fix) |
| cas_tools.c iteration, g'(x) lines | shown to A-level | **not shown**: no g' at GCSE |
| x_eqx.c Working's first row | the field's name as the form shows it | **on** (fix) |
| x_solve.c Two Events, Independent chosen, too little given | the message | **own words**: "Independent: give one more probability" |
| x_solve.c Two Events: more rows, greatest and least | extra rows | as AQA |
| x_solve.c lines as ax+by+c=0 (2) | second form of a tangent | as AQA |
| x_solve.c binomial expansion (2), hypothesis tests (3), Normal (2), Binomial aim (3), correlation, 3 s.f. (`acc_exact`) | A-level answers | as AQA |
| x_solve.c exponential model's meaning | extra lines | as AQA |
| x_solve.c field names (3), implicit, `e_solve`, vectors, slope, projectile, variable acceleration, F=ma | Edexcel's own types | as AQA |
| x_solve.c `xs_shown`, x_ecalc.inc `xs_radians` | how many types; calculus in radians | as AQA |
| x_eqx.c `more_rows`, `sform`, `carries_letters`, start of Accuracy | Edexcel's forms | as AQA |
| x_formula.c n from a sum | which root to keep | as AQA |
| cas_show.c sec, cosec; cas_tools.c identities, stationary points, first principles, range, parametric | A-level | as AQA |
| cas_cmd.c set notation, letter in a quadratic, two letters, log model, circle's furthest point, dtable, ln k | extra lines | as AQA |

There is no `== 0` or `!= 1` test on the setting. No two-way test sends GCSE to Edexcel's branch: `edx` is false in its row.
Could be wanted later: the set notation line for inequalities (Higher asks for set notation; it is an extra, not a fix).

## The three things

With AQA and Edexcel all three are gone (gcseboardtest).

- FORMAT: Casio's five rows; UP lands on Reverse ENG Notation as on main.
- **Compound Interest's line corrects nothing false.** The answer and the working are right for 12 payments a year, and "k=12 times a year" stands there
  on main too. It warns that 12 is Casio's start value, which is off the screen.
- **The histogram message does concern a misleading picture**: with unequal classes the bars are frequencies, not frequency densities. AQA and Edexcel draw it
  without a word again, as main does. A-level asks for frequency density too, so you may want the message for everybody.

## What an A-level student sees that main does not have

1. The third option, in SETTINGS and in the tour. The tour's page keeps "Not sure? Leave it as it is" and "Change it in Calculate's Settings" word for word.
   To make the room, the two lines before them are one: "For its formulae booklet and mark schemes".
2. HOME search "gcse", "8300": the row Exam Board as well, so the option can be found. ("Higher" was one of its words for a while: it put the row in
   the list of "highest". Taken out.)
3. **AQA difference, kept for everybody: Triangle from two sides and the area gives both triangles.** a=5, b=6, Area=12: main gives the one with C=53.13 only.
   Other sets with the area said "Not enough given", which was not true; they are worked out, and an area of 0 says "It must be more than 0" and not "Math ERROR".
4. **AQA difference, kept for everybody: a letter typed in a number box of Chemistry and Biology is refused** (Syntax ERROR). Main takes it and counts it as 0:
   Moles with Mass=2Q answers "Mass must be more than 0".

Nothing else was found. How it was looked for, this branch against main 9522766b, every key's text and the last picture:

| | plays | different |
|---|---|---|
| HOME search, boards 0 and 1: each word the suites search for and each key word of the sciences and of the search's screens, letter by letter | 8,198 | 6: "gcse ..." only (2) |
| Solve a Question's search, 500 of those words, boards 0 and 1 | 1,000 | 0 |
| Database, every row, into it, back, HOME and again, boards 0 and 1 | 128 | 0 |
| 42 suites' plays logged on main, played with boards 0 and 1 | 25,936 | 22: the tour (8), "gcse" in the search (4), the board list (2), Triangle (6), a test's own dump (2) |
| the plays with the + off | 7,007 | **0** |

"Volume" has its 18 science rows. Left out: 4,205 plays that read or write saved files.

## What is kept by number

A form's number and a subject's are the same with every board: GCSE Maths is last in the list (sci.c) and drawn first (database.c `part_at`, catalog.c
`home_sci`). So what was typed in a form is there again after other boards were chosen, and a search row opens the form it names. Nothing of a form is
saved in a file. The search's list is made again each time it is shown. Recent Apps holds apps, not forms. A GCSE form left with HOME is not opened again
with AQA or Edexcel: Database starts at its top.

## Tests

- New: `gcseboardtest` (151), from HOME; its frames in Light and OLED. All were looked at. It has the Database rows of the three boards, 279 searches whose
  science rows are main's (`gcseboard_alevel.txt`, written with main's build), "volume" with its 18, and the board changed back and forth.
- `sciplay.py` opens GCSE Maths' forms with SIM_BOARD=2; the search checks of `scitest` and `gcsestattest` for them do too.
- `stdformtest` and `gcsestattest` play their GCSE parts with SIM_BOARD=2. `v1fintest` is main's again.
- Main's own again: `v110polish_ref`, `v1db_ref`, `v110audituitest`.
- Recorded again, for the third row: `v110edexcel_frames` board_list, tour, tour_full; `onb_ref/page6`.
- 35 suites run: no suite worse than main. The full run is yours. baseline: scitest 2780 (both branches' forms together), gcseboardtest 151.
- `langlist.txt` written again. No new compiler warnings. Speed not measured; nothing was added to a loop over keys or frames but one comparison.

## Size of CGOS.g3a

| | bytes |
|---|---|
| main 9522766b | 2,796,096 |
| gcse 08f832fd | 2,992,904 |
| gcse with main merged | 3,023,884 |
| this branch | 3,024,732 (120,996 under 3 MiB) |

## Left

- "1MA1" is among the setting's words, but HOME's search reads letters with digits as a sum (`home_query`): it needs an exception there.
- `bin/play`'s help: add "-b 2 GCSE".
- Must Know against Pearson's own specification; Pearson's Exam Aid for 2027.
