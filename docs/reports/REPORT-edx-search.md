# REPORT edx-search: HOME's search and wording for Edexcel A-level Maths (9MA0)

Branch edx-search, on sci-chem 84afde0a. Nothing pushed or put on a calculator. oct20 and oct21 were not opened: they are the fair test.
How it was tested: HOME, CATALOG, one to three words a student would copy from the question, board Edexcel. A word counts when the right
row is one of the first three. The words are in `cgos/tests/edxsearch_words.txt` (no exam text).

## Before and after

| Words | How many | In the first three, before | Now | First, before | Now |
|---|---|---|---|---|---|
| Papers 1, 2, 31, 32 of June 2022, 2023, 2024 (271 parts) | 797 | 380 | 762 | 205 | 519 |
| The specification's other words | 234 | 169 | 230 | 148 | 211 |
| Other words, written before the last entries | 138 | 63 | 120 | 49 | 109 |

At least one of a part's words now works for all 271 parts (before: 197); every word I chose works for 239 (before: 65).

**These numbers flatter the change**: I chose the words and which row is right, and wrote the table from the first list. The fairer
numbers are from before a list was used for the table:
- the specification's words, first 225, with only the papers' entries in: 167 before, **173** after;
- the other 138 words, with the specification's entries in too: 63 before, **81** after.

So a word nobody thought of gains little. Expect oct20 and oct21 to land between these and the table above.

## What was made

- **A table of the questions' words** (`homesearch.c` hs_edx[], 388 entries): words, words that rule it out, up to three rows to put first.
  Read only with the board on Edexcel, by `edx_first()` in `catalog.c`, after everything else but the sciences.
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

1533 words (those of searchtest, homesearchtest, v110searchtest, and mine), a list after every letter: 20033 lists, order included.
- Against sci-chem: no list, science row or screen differs.
- Against main 8aa663fb: no maths list differs. The science rows differ for 1036 words, as they already do on sci-chem (Chemistry).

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

Not measured: costtest reads 0 on this PC. Counted: at each key, 388 first-letter tests (a bit mask), then 48 short string compares on average and
130 at most over the 1169 words of the lists, plus one look-up by label for each row put first. An unknown word is also compared with the
table's words for misspellings. Nothing is added on AQA but one test of the board.

## Tests

New suite `edxsearchtest` (1326 of 1326): the words, every row the table names, what 14 rows open, "strong", 150 AQA words against main's rows.
Suites run, at baseline: searchtest, homesearchtest, opt1test, edxsearchtest, edxstatstest, edxmechtest, edxalgebratest, edxcalctest,
v110edexceltest, v110learntest, lettertest. v200langtest passes 27 of 27 here (its other checks need files this PC lacks). v110searchtest is 366 of 368: its two cost checks read 0 here, as on main.
lettertest's three FMin cases now type "fmin": with Edexcel "minimum" lists Stationary Points first, FMin( fourth.
`tools/langlist.py` now leaves out the search table (it is never drawn); `langlist.txt` was written again. No recorded frame changed.
Size: 2,694,740 at sci-chem, 2,702,424 (+7,684) now (limit 3 MiB). Not the full run.

## What is left

- 57 of the 1169 words still miss (marked "?" in the list). Most are too vague (exact value, state value, total number), or need a tool that isn't there.
- jun24-p2 7(b): a form for P on AB with AP=2BP that gives both points.
- jun23-p2 15, jun24-p1 14(d), jun22-p1 10(a): as above.
- "minutes" alone gives Auto Power Off; "equal" gives simult( third.
- Seen on AQA, not changed: "rhombus", "assume", "month" and "hours and minutes" give No Match; "strong" gives only Chemistry's rows.
