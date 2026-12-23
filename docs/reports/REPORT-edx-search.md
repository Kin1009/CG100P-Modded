# REPORT edx-search: HOME's search and wording for Edexcel A-level Maths (9MA0)

## On the repaired main (edx-search3)

edx-search2 merged into repair-main (6a464452), which also has V110MATHS2. The rest of this file, from "Before and after", is edx-search2's report.

**Same names, other types.** The word table said XS_FUNC, XS_LOGS and XS_PROOF, which were Edexcel's types when it was written and are V110MATHS2's now.
It compiled and led to the wrong tool. Each of its lines was gone through:

- function, range, all real: Functions f and g (XS_EFUNC). `xs_kept()` turned XS_FUNC into it already; the table now says it.
- log lines: Logs in Terms of a and b (XS_ELOGS); "log" alone gives Equation with Logs second.
- sums, whole-number solutions, "verify": Proof: Sums, No Solutions (XS_EPROOF). Even, odd, primes, irrational roots, exhaustion: the shared Proof.
  "contradiction" and "even" give both. "prove k" gives Terms in k first.

**V110MATHS2's and 3's types that got a place**: Equation with Logs; Assumptions, Comment on a Model (assume, assumption, limitation, air resistance,
refinement); Motion with Vectors i, j; Transformations of a Graph (after Image of a Point); Velocity-Time Graph; Model: a Formula Given (cooling, temperature).

| Words | How many | In the first three, repair-main | Now | First, repair-main | Now |
|---|---|---|---|---|---|
| The 12 papers' | 797 | 386 | 762 | 261 | 533 |
| The specification's | 234 | 180 | 230 | 159 | 205 |
| Other words | 138 | 81 | 123 | 63 | 110 |

At least one word works for all 271 parts (repair-main 198), every word for 239 (repair-main 64).

- I chose the words and the right rows, and the table was written from the first list: see below for what that hides. Seven words that the merge had
  broken were put right by adding table lines for them, so this is not a fresh test either.
- The right rows changed with the types: "^Proof" now names which of the two proofs does the part, and Factor Theorem and Equation with Logs count
  as right. With edx-search2's right rows the numbers are 759, 229 and 123.
- XS_N is 138; labels start at 160 (a static assertion holds them apart).
- **AQA**: 3,566 searches, the list after every letter and the last page compared with repair-main's: 0 differ. Calculate's catalogue, 892 searches on each
  board: 0 differ. `edxsearch_aqa.txt` was recorded again from 6a464452, as V110MATHS2 changed 43 of its 155 lists.
- **Suites**: edxsearchtest 1334 of 1334; searchtest, homesearchtest, v200paperstest, v110maths2test, v110maths3test, v110edexceltest, edxstatstest, lettertest,
  edxmechtest, edxalgebratest, edxcalctest, v110fmpuretest, v110fmmechtest, v110fmstatstest and scitest at baseline; v110searchtest and v200langtest short of it as
  on main on this PC. Not the full run.
- **Seen on AQA, not changed**: "first four terms" and "three terms geometric" give Variable Acceleration first. means[] has "terms t", and the t also matches the start of "terms".

**Size**: CGOS.g3a is 3,235,632 bytes, repair-main 3,231,100: 4,532 more (limit 3,584,000). It links; no new warning in the two files changed.

## Before and after (edx-search2)

Branch edx-search2: edx-search (9a0a4f8c) merged into restore-merge (both sides of main). Nothing pushed or put on a calculator. oct20 and oct21 were not opened: they are the fair test.
How it was tested: HOME, CATALOG, one to three words a student would copy from the question, board Edexcel. A word counts when the right
row is one of the first three. The words are in `cgos/tests/edxsearch_words.txt` (no exam text).

| Words | How many | In the first three, restore-merge | Now | First, restore-merge | Now | Three, on the old base (edx-search) |
|---|---|---|---|---|---|---|
| Papers 1, 2, 31, 32 of June 2022, 2023, 2024 (271 parts) | 797 | 382 | 762 | 250 | 529 | 762 |
| The specification's other words | 234 | 171 | 230 | 150 | 207 | 230 |
| Other words, written before the last entries | 138 | 70 | 122 | 55 | 110 | 120 |

At least one of a part's words now works for all 271 parts (before: 194); every word I chose works for 239 (before: 65).
"Before" is restore-merge, with the maintainers' clue words and meanings.

**These numbers flatter the change**: I chose the words and which row is right, and wrote the table from the first list. The fairer
numbers are from before a list was used for the table (measured on the old base):
- the specification's words, first 225, with only the papers' entries in: 167 before, **173** after;
- the other 138 words, with the specification's entries in too: 63 before, **81** after.

So a word nobody thought of gains little. Expect oct20 and oct21 to land between these and the table above.

## What was made

- **A table of the questions' words** (`homesearch.c` EDX): words, words that rule it out, up to three rows to put first.
  Read only with the board on Edexcel, by `edx_first()` in `catalog.c`, after the maintainers' means[] and clues[] and before the
  sciences. It uses their word tests, and one `put_first()` now serves all three.
- **Nothing twice**: each entry was switched off in turn, and stayed out if every word still had its row in the first three (and no
  Further row came before it that had not). 50 of 404 went; the rest share lines by their rows: 281 lines. Their tables can't take more
  over: means[] is AQA's too, where these words must not move a row.
- **Cost: 2,400 bytes** of the add-in (127,708 over the limit without it, 130,108 with). The words are one string in the packed strings.
  Most of the first places lost by the trimming (about 20 words went from first to second or third) would cost a few hundred bytes more.
- **Further types**: 16 entries added so that a 9MA0 word that Further Maths has too (revolution, amplitude, explain, rough horizontal,
  divisible) gives the A-level tool first.
- **Two new rows**: Large Data Set, Statistics in Words. They were only in Database > Formulae > Statistics Help.
- **Misspellings**: the table's words count as known, one letter out at most (else "explain" was read as "explanatory").
- "suitable" is kept as a search word when "model" is there too.
- **Names that say what the form does** (Edexcel only):

| Before | Now |
|---|---|
| Range of k: Crossings | Range of k: Meets, Roots |
| Recurrence: Find k | Sequence u(n+1): Find k |
| Two Normals, Both | Two Normals Both, Assumption |
| Same P(S and X=x) | P(X=x) as Letters a, b, c |
| Vectors: Points A, B, C | Vectors: Points A, B, C, D |

"strong" now gives Correlation r, Correlation Hypothesis Test, Statistics in Words, then the acids. Pictures: `docs/shots/edx-search/rows.png`.

## AQA

1662 words (those of searchtest, homesearchtest, v110searchtest, v200paperstest, v110maths3test, and mine), a list after every letter:
23431 lists, order included.
- Against the maintainers' 36690517: no maths list differs. The science rows do (Chemistry and Biology are new).
- On the screen 9 words look different: a science row more under the maths ones, or, when that makes the list longer than the page, the
  scroll bar takes room and a row's second part is shortened ("Solve a Question" to "Question", "Background  Graph&Table Settings" to "Background").
- Against restore-merge: nothing differs.

## "venn diagram" and "two-way table"

It was the search: V110MATHS3's own Venn and two-way types have the same words and stand earlier, so they came above Edexcel's. The restore
work's own_first() and may_lead() put that right, and both words give Edexcel's own form first here. "One row off" was not the search: Two Events,
Normal and Binomial have V110MATHS3's extra rows, and edxstatstest's keys now count them.

## Marks

Losses filed under search in the 12 papers: 28 marks. Counted as won when the question's words list the tool and the tool gives the marks:

| Part | Marks | Won | From |
|---|---|---|---|
| jun22-p1 9(a) | 2 | 2 | rhombus: Vectors, two equal sides |
| jun22-p1 10(a) | 1 | 0 | Exponential Model comes first, but says nothing about t=0 in y=c+Ae^(kt) |
| jun22-p1 10(c) | 4 | 4 | models equal: simult( |
| jun23-p2 15 | 3 | 0 | no tool finishes this proof |
| jun24-p1 7(b), 7(c) | 1+2 | 3 | hours minutes, long term: Differential Equation |
| jun24-p1 14(d) | 1 | 0 | no limitation of a growing radius anywhere |
| jun24-p1 15(i) | 2 | 2 | positive: compsq( |
| jun24-p2 7(b) | 4 | 2 | vratio( gives one of the two points |
| jun24-p2 9(b) | 1 | 1 | limitation: Projectiles |
| jun24-p2 12(d) | 2 | 2 | upper limit: Differential Equation |
| jun24-p31 5(b), 5(c) | 1+2 | 3 | assumption, proportion both: Two Normals |
| jun24-p32 4(c) | 2 | 2 | direction: Variable Acceleration |
| **All** | **28** | **21** | |

I replayed the rhombus, long term and limitation parts from the search to the result; for the others I checked that the row is listed
and took the tool's answer from the four area reports. Judged by me, knowing the questions.
Those reports also counted marks that "need the word" (statistics 14, mechanics 6, some in calculus). Their words now lead there. They overlap with
the table above and are in those reports' totals, so don't add them.

## Speed

Not measured: costtest reads 0 on this PC. At each key each of about 355 word groups is tested against the search's words; most stop at their
first word, after one look at each place where a word starts. An unknown word is also compared with the table's words for misspellings.
Nothing is added on AQA but one test of the board.

## Tests

New suite `edxsearchtest` (1334 of 1334): the words, every row the table names, what 14 rows open, "strong", 155 AQA words against 36690517's rows.
Suites run, all passed: edxsearchtest, searchtest, homesearchtest, v200paperstest, v110maths3test, v110edexceltest, edxstatstest, lettertest,
edxmechtest, edxalgebratest, edxcalctest. v200langtest passes 27 of 27 here (its other checks need files this PC lacks). v110searchtest is
366 of 368: its two cost checks read 0 here, as on main.
lettertest's three FMin cases now type "fmin": with Edexcel "minimum" lists Stationary Points first, FMin( fourth.
`tools/langlist.py` now leaves out the search table (it is never drawn); `langlist.txt` was written again. No recorded frame changed.
The calculator build ends in "will not fit", as restore-merge does; no other error and no new warning. Not the full run.

## What is left

- 55 of the 1169 words still miss (marked "?" in the list). Most are too vague (exact value, state value, total number), or need a tool that isn't there.
- jun24-p2 7(b): a form for P on AB with AP=2BP that gives both points.
- jun23-p2 15, jun24-p1 14(d), jun22-p1 10(a): as above.
- "minutes" alone gives Auto Power Off; "equal" gives simult( third.
- Seen on AQA, not changed: "rhombus", "assume", "month" and "hours and minutes" give No Match; "strong" gives only Chemistry's rows.
