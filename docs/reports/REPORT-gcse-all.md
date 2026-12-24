# gcse-all: gcse-board and gcse-algebra together

## On main 815472da (Physics, the packs that take turns): branch gcse-main

gcse-all (6cc62be8) and gcse-fix (2b2bc4dc) merged in. **It does not link at ROM_K 3472**: the file would be 3,643,612 bytes, 59,612 over 3,584,000 (measured with ROM_K 3700,
not committed). Fixed RAM is 901,760 of 1,043,456. Below this section is the report before it.

- **Packs**: GCSE Maths has its own, `gcse`, under LATE and SHARE (167 KB kept as 50 KB). Its names are indexed only once that board is chosen, so the others pay no memory for them.
- **HOME's search**: Physics' rule places the sciences first; then GCSE's forms go over everything but a thing typed by its name; then the board's word table. With AQA and Edexcel the first
  and the last are main's. 2,943 searches a board, letter by letter, and 736 of Calculate's catalogue, against main: 0 differ. Only "gcse", "gcse maths" and "gcse formulae" do (Exam Board).
- **GCSE's figures**: 516 of the 545 papers' words in the first three, 214 of 216 parts, 89 of 92 and 74 of 74 of the other two lists, as before the merge. One word was lost to
  Physics ("ball bounces") and has a line in the table now. Against gcse-all 496 of the 2,943 searches list other GCSE forms, or none: mostly physics and A-level words that a science form or a
  type of question now has whole.
- **solve(** : GCSE's double inequality first, then main's "True for every x". The GCSE form Solve an Equation, the first row for SOLVE with that board, now says "True for every x" too, and
  where a letter is divided by, "But not where you would divide by 0".
- **Iteration** with GCSE: "The values settle on a root", no g' and no diagram. A text too long for its buffer is refused in every science form, not cut off.
- **Triangle**: AQA and Edexcel main's, GCSE its own.
- **What AQA and Edexcel see**: GCSE as a third Exam Board, in the setting and the welcome tour. Also, with no GCSE word: factor( with several letters, solve(-4<2x+1<=9), Identity Check
  that finds the letters, and Triangle from the area with a side and an angle.

Tests: latetest has trips through four GCSE forms, over other screens and with the board changed between them. gcseboard_alevel.txt's rows are main's own, from its simulator.
Pictures, Light and OLED: docs/shots/gcse/.

## On the repaired main, with the search built

edx-search3 (64817ffa: main 561f78b1 and Edexcel's search) and gcse-fix (4918bc2b) are merged in. From "The merge" on, this file is the report before that.

**The add-in does not link: fixed RAM is 158,640 bytes over** (156,432 before the search was built, so the search costs 2,208). No form was cut. So nothing here ran
from a CGOS.g3a, and its size is not known: all numbers are the simulator's. addin-ram2 makes the room.

**Conflicts**: sci.c (the pack of the science texts is unpacked at GCSE's ways in too), stat.c, and Triangle in x_solve.c. Main had made its own form for two sides and the area.
AQA and Edexcel have main's; with GCSE it is GCSE's, which goes on to every side and angle of both triangles.

### The search with GCSE

1. `home_sci()`: GCSE Maths' forms that match go over the other rows. Above them stays only what was typed by its name (an app, a setting, an element, a constant, a file),
   unless a form has that very name (Histogram). A form that misses a word goes up only when no other row has every word.
2. The word table of `homesearch.c` is one for both boards. A line starts with its board's number; `edx_first()` is now `board_first()` and passes over the other board's lines,
   and so does the misspelling check. GCSE has 51 lines. A row there is a form by its name, or a label as Edexcel's. With GCSE it runs after home_sci(), so a form
   can't stand twice. With AQA nothing of it is read.

| Words | How many | Before (first, in three) | The forms first | With the table |
|---|---|---|---|---|
| The papers' | 545 | 71, 185 | 333, 464 | 356, **516** |
| Others for the same questions | 92 | 3, 12 | 55, 72 | 67, 89 |
| The reports' | 74 | 4, 16 | 60, 72 | 62, 74 |
| Parts with a word in three | 216 | 123 | 209 | **214** |

"Before" is this branch after the merge, without the search. Before the merge it was 233 words and 152 parts: V110MATHS2's and 3's new rows came above the forms.

**I chose the words and the right rows**, and wrote the 51 lines from the words that still missed, in all three lists. So the last column flatters; "the forms first" was built before a miss was
looked at and is the fairer number. Words by somebody else would do worse.
The two parts without a word: 23 June paper 2 of AQA, question 9 (parallelogram, centre, diagonals), and Edexcel's 24 June paper 2, question 21 (graph, draw graph).

**Boards 0 and 1**: 3,566 searches on each, the list after every letter and the last page, against this branch before the search: 0 differ. Against edx-search3 3 differ, all with the word "gcse",
which finds the Exam Board setting.

**Tests**: gcseboardtest 233 (66 new: every line of the table, what stays on top, the numbers above). scitest 3168: with GCSE a form's name now has to give a GCSE form first, not last.
38 suites were asked for, one of a name that does not exist. None is worse than main but v101pythontest, one short because it reads CGOS.g3a and there is no new one. Short of baseline, for files or
counters this PC lacks: v110searchtest, v200langtest, onbtest, v200countrytest, v200boottest, v200snaptest. Not the full run.

New compiler warning, from gcse-fix: sci_gcse_alg.inc:2407, `a` may be used unset. It can't be: the one case that leaves it unset (Pythagoras) is kept out by `ka != 6`.

HOME's search holds the forms' scores in a table of 320 now; it was 256, and with GCSE's forms there are 252 forms and the sciences' own rows.

Branch `gcse-all`, from gcse-board 9eb136ed with gcse-algebra 462f3d6b merged in. "Main" is 9522766b.

## The merge

- Conflicts only in tests and lists: `sciplay.py` (gcse-board's way to GCSE Maths, algebra's keys), `baseline.txt`, `langlist.txt` (written again).
- `gcse_on()` (gcse_on.h) is `cas_gcse && cas_gcse()`, the pointer settings.c sets to `board_gcse`. So the CAS files still build without the board.
- The size limit's commit c57705a2 does **not** apply cleanly here (cgos/CMakeLists.txt, lib/cg100.cmake, v101pythontest.py): not taken. The add-in is still under
  the old 3 MiB.

## What only GCSE sees in tools for everybody

Each was played from HOME with boards 0, 1 and 2 (now in gcseboardtest); with 0 and 1 none of it shows.

| File | Where | With GCSE |
|---|---|---|
| cas_cmd.c | `solve(` with two inequalities | "One inequality at a time here. Both: GCSE Maths > Inequality" (0, 1: "keep where both are true") |
| cas_tools.c | `transf(` Working, a translation's vector | "Write it as a column, the 1st number on top" |
| x_eqx.c | Function tab, Composite Function, result | "fg(x) is g first, then f: swap the two rows" |
| recur.c | Recursion opened | first term u1 |

**Recursion was wrong when the board changed**: u1 was set the first time it opened, stayed after a change to AQA, and was saved for the next start. Now u1 is there only while
the board is GCSE and nothing is typed. A sequence typed, or a first term the student chose, stays as it is. Not saved as u1 either.

## Differences by board, against main

The plays of 52 suites were logged on main and played on both builds, every key's text and the last picture; then 265 typed `factor(`, `solve(`, `verify(` and other
CAS commands. HOME search and Database are held by gcseboardtest (279 searches against main's rows, every row of Database).

| | plays | different |
|---|---|---|
| boards 0 and 1 | 23,666 | 22 |
| typed commands, board 0 and board 1 | 265 each | 33 each, the same 33 with the same answers |
| the + off | 6,878 | **0** |

Not compared: 2,642 plays that use saved files or a test's own dump.

AQA and Edexcel alike differ from main in:

1. what gcse-board's report lists: the third board (settings, tour), "gcse" and "8300" finding it, both triangles from two sides and the area, letters refused in number boxes;
2. `factor(` with several letters: x²-A² is (x-A)(x+A), 15x³+3x²Y is 3x²(5x+Y); where nothing can be done, "It does not factorise" (2A+3B);
3. `verify(` and Identity Check find the letters: {A=8,B=6}, for "Not an identity";
4. `solve(` with 1<5-2x<9 answers; two inequalities, or x² in the middle, are refused in words. All were Syntax ERROR.

Unchanged with both boards: the other 232 commands, among them `factor(` and `solve(` with one letter, `solve(` for a letter that is named, sin with a range; and Edexcel's
own suites (edxalgebratest 85, edxcalctest 59, edxstatstest, edxmechtest).

With the + off these commands can't be chosen. A line that holds one, typed while the + was on and run again after it, gives the new answer; main runs such a line too.

GCSE differs from those two in what gcse-board's report lists and in the table above.

## Search for GCSE: where it stands

`tests/gcsesearch_words.txt`: part, words, right row. `tests/gcsesearch.py` counts how many are in the first three rows. I chose the words and the rows before measuring, from
GCSE-CAUSES-before.txt, the four reports and the June papers; a script checked that each word marked as a paper's is printed in that paper. No November paper was opened.
As for Edexcel, one who knows the forms chose the words: words by somebody else would do worse.

| Words | How many | First | In three | On the first page | If GCSE Maths' forms came first: first | in three |
|---|---|---|---|---|---|---|
| The papers' (216 parts) | 545 | 92 | **233** | 323 | 346 | **464** |
| Others for the same questions | 92 | 3 | 21 | 37 | 56 | 72 |
| The reports' wanted words | 74 | 3 | 25 | 39 | 62 | 72 |

152 of the 216 parts have at least one word in three. With AQA it is 22 of the 545.
The last two columns are the right form's place among the GCSE forms alone, from the search's log; not built.

**So the order does most of it, not a word table**: the forms' own words already rank them well, but home_sci() lists them under the A-level tools.

## How Edexcel's word table works (branch edx-search2; what was built is at the top)

- `homesearch.c`, `EDX(E)`: one line for each group of words, `E("words|not;words", row, row, row)`, expanded twice: into one string of words (`hs_edx_words`) and
  into rows of three bytes (`hs_edx_rows`). A row is a type of Solve a Question or, from HS_EDX_LABEL up, a label (`hs_edx_label`) that `row_by_label()` finds.
- `catalog.c`, `edx_first()`: each word must start a word of the search, none after `|` may; `=` means no other word. A match puts its rows at the top with `put_first()`; a
  later line wins over an earlier one. It runs at the end of search_fill(), after means[] and clues[], and before home_sci().
- `typo_scan()` learns the table's words, so a question's word is not "corrected". 281 lines, 2,400 bytes. Asked only `if(board()->edx)`.

## The same table for GCSE

One mechanism, the board as a mark:

1. Rename EDX to a list with a mark: `E(B_EDX, ...)`, `E(B_GCSE, ...)`. The mark is one character at the start of the line in the string; `edx_first()` (then `board_first_rows()`)
   and `typo_scan()` skip the lines that are not of the chosen board. With AQA nothing is read, as now. One pass, no second function.
2. The rows need one more kind: a form of GCSE Maths. `row_by_label()` does not know them. Give it the names of the forms after its own rows (`sci_form()`'s name, only while
   that board lists them) and let it return `SCI0 + number`; the numbers are the same with every board. The labels stay text, so a form that moves does not break a line.
3. home_sci() must then skip a form that the table has put in the list already, or it stands there twice.
4. Before any line is written: with GCSE, put the matching GCSE forms above the other rows. This is in catalog.c's home_sci(), not in homesearch.c. The table is then only for what
   is left: about 81 of the 545 words, and tools outside GCSE Maths that should stay above a form.
   One check first: names that must stay on top (Exam Board, Statistics, an element, a file).

Size, by Edexcel's 8.5 bytes a line: 80 lines are under 1 KB. An estimate; nothing was built.
Not to be shared: Edexcel's words themselves. "Normal", "range", "parallel" and "sequence" lead to other tools at GCSE.

## Tests

- gcseboardtest 167 (16 new: the four places with three boards, Recursion with the board changed and after a restart), scitest 3084 (all four areas), gcsealgtest 44
  (its search words with SIM_BOARD=2).
- 42 suites run: no suite worse than main. Short of baseline as main is on this PC: nov3fix1test, v1giactest, v110searchtest, v200langtest, onbtest, v1hookstest.
- One new compiler warning, for `gcse-fix`: sci_gcse_alg.inc:813 sets `z` and uses it in the same call (`al_ln(..., *(z = tx(t2)) == '-' ..., z)`). Which comes first is
  up to the compiler, so the calculator may show other text than the simulator. Not touched here.

## Size of CGOS.g3a

| | bytes |
|---|---|
| gcse-board 9eb136ed | 3,024,732 |
| gcse-all | 3,127,224 (18,504 under 3 MiB, 456,776 under 3,584,000) |

## The geometry gaps of the four November 2022 papers (branch gcse-geo)

From the marks lost in four blind sittings (AQA 2H, 3H; Edexcel 2H, 3H). Each fault is a case in sci_gcse_geo_cases.py or sci_gcse_alg_cases.py, with a second one with other numbers.
That the cases pass says the tools give the right answer once filled in; the papers have not been sat again.

- **Move a Graph**: one point and its image fit more than one move, so all that fit are given: y=-f(x), y=f(-x), a half turn, the translation.
- **Vectors in a and b**: the vectors asked for are compared with each other ("CF and DP: parallel, DP=2CF"). A row of 4 letters is a parallelogram: its equal sides are filled in and said.
- **Joined Shapes** (new): up to 4 shapes, area or perimeter, the last one cut out, a shared side, x from a total, bags and cost.
- **Congruence Proof** (new): the triangles' letters and a reason for each pair give the lines, SSS, SAS, ASA, AAS or RHS; without a side it says similar, and it refuses what proves neither.
  It replaces the two worked cases on the page Congruent, Similar.
- **Circle Theorem Angle**: a cyclic quadrilateral whose sides meet, angles in a ratio, the angles by their letters.
- **Describe the Move**: two mirror lines one after the other.
- **Area: 1/2 ab sin C**: sides a and b equal, from the area. **Prism, Cuboid**, **Cylinder**: cube, all edges together, how many are needed or can be filled.
  **Edges in a Ratio**: small boxes in a box. **Frustum**: hemisphere cut out. **3-D: Line and Base**: a side face's diagonal and an angle in the base.
- **Search**: Further rows stand under all others with this board (catalog.c). A diagram's letters stay capitals with Lowercase Letters on (SF_CAPS).

Pictures: docs/shots/gcse/geo-*.png, Light and OLED. Size: 3,650,232 bytes, 6,620 more than gcse-main, measured with ROM_K 3700; at the committed 3472 the add-in does not link.

## gcse-fix2 and gcse-geo joined, and the geometry hunt (branch gcse-join)

- **Joined**: both branches had "How many of them" for the solids: one row is left (gives the volume of all), and "How many needed" takes the volume to hold. Move a Graph
  named the reflection twice: one list of every move that fits is left. Letters (3a) also work in the new rows.
- **Search**, GCSE only (homesearch.c): shaded area, trapezium and triangle, perimeter of l shape, lshape, area of each face, tanks, litres, diagonal of a face,
  shape a to shape c, area of plan; "speed time" opens Speed-Time Graph.
- **The hunt** (random cases against Python, independent of this code) found 12 faults; each is a case in sci_gcse_geo_cases.py:
  - Joined Shapes counts a semicircle, quarter circle or sector all round; Arc only is a choice. Triangles, trapeziums and parts of a circle can share a side.
    The shape's name says radius, and a radius equal to a side of another shape is pointed out.
  - Vectors: the minus of -3/4 b, brackets round a vector that is multiplied, two different values for one vector are refused.
  - Congruence Proof: "common", "vertically opposite" and "equal tangents" must fit the letters; two right angles, a letter twice or one triangle twice are refused.
  - Circle Theorem Angle: O or a letter twice is refused; so is half a ratio.
  - Area: 1/2 ab sin C uses the third side. Prism, Cuboid: one edge with volume and surface area.
  - "In terms of π" only where the rule makes a multiple of π. A bearing past 360 has its line. A hemisphere deeper than its frustum is refused, over 100 % full is said.
  - A typed value that a rule can't meet at all was passed over in silence: now "The values don't agree".
- Size: 3,661,708 bytes (ROM_K 3700, not committed), 3,064 of them the mends; fixed RAM 903,904.
- Left: whether a "given" fact fits the student's diagram can't be checked.

## Slimming (branch gcse-slim, from cea5effc)

- **Size**: 3,650,824 bytes, 10,884 less (ROM_K 3700, not committed). Joined with size3 (9ae29a6f and its open changes), where packs hold code too: 3,594,576 instead of 3,613,444, 18,868 less.
  Fixed RAM 905,040 (+1,136: the lines' buffers).
- **How**: a calc of sci_gcse_geo.inc keeps its values by letter (g_get, g_let) and a line has its arithmetic in it: `gln("%c=\1%{a}×sin %{B}\2sin %{A}\2=%{b}", y)`. The rules' evaluator,
  there already, works it out; the comment above g_e lists the marks. Circle theorems are one table of steps. langlist.py reads the marks as %s: the same texts as before, two fewer.
- **sci_gcse.c**: three options for the whole file (`#pragma GCC optimize`). Its code is 0.3 % longer as it stands and 13 % shorter deflated.
- **Check**: all 31 calculating forms with 40,000 random fillings each, old against new on the PC: answers, units, lines, refusals and what counts as used are the same.
- **To save next**, not done here:
  - sci_chem.c, sci_bio.c, sci_phys.c with `-fno-schedule-insns2 -fno-rename-registers` (or the pragma): 9,160 bytes in the joined file, measured.
  - sci_gcse_num.inc (56 KB of code, 625 nn() calls) and sci_gcse_stat.inc (47 KB, 397 st_n() calls) with the same lines: geometry's code lost 26 % that way, so about 15,000 bytes, an estimate.
    They need gln with their own number format (nn: 7 figures, st_n: 5). First triple (7.2 KB), counters (8.4 KB), growth, averages, bounds, priced.
  - One nn/st_n/gn, one n_frac/st_ratio/ge_ratio, one n_gcd/st_gcd: about 1,000 bytes, an estimate; the figures shown must stay each area's own.
  - sci_gcse_alg.inc has its own marks for trees (al_ln); its 140 sci_line calls could go through them.

## November 2023, geometry (branch gcse-slim, on 887e6ca9)

What the four papers sat blind lost or misread in geometry. CGOS.g3a 3655972 bytes, 5148 more (ROM_K 3700, not committed); not measured joined with size3.

- **3-D: Line and Base** (Edexcel 3H Q24, was a wrong angle): a third solid, "Prism (tent shape)". It takes the whole width and halves it; P on the edge as AP : PB. Every result says from which point to which its angle is measured.
- **Circle Theorem Angle** (3H Q21): letters are now an angle's name with the corner in the middle (semicircle ADC: D faces the diameter), and the result says which angle it took as yours. "Cyclic, sides meet" asks where the angle is;
  with a diameter it goes on to BDC. **This changes what three letters mean**: before, ABC had C at the edge.
- **Prism**: regular polygon as its end, surface area from the end's perimeter. In every form that takes 3x, an area or volume typed as a number now gives x, and the largest whole x for "less than" (AQA 3H Q23).
- **Frustum**: a pyramid too (AQA 3H Q14a). A hemisphere that is too large says so (Edexcel 3H Q19).
- **Working that adds up as printed** (g_sums): where a sum of rounded numbers did not, all get the same decimal places. Some can't be mended that way (102328.1-24982.4=77345.6): left as they are.
- **Similar Shapes**: scale factor by name, price by volume, price by area; which sides were paired, and the other pairing when that one fits (Edexcel 3H Q15).
- **Sine Rule, Area, Two Right Triangles, Journey**: all angles of the triangle. Sine Rule reminds of alternate angles (Edexcel 2H Q16); it does not know the figure.
- **Vectors**: a parallelogram's four letters as the last row, nothing else wanted, is shown to be one or not.
- **New**: Rotate a Shape (Edexcel 3H Q18b), Loci, Constructions (AQA 2H Q14), Filling a Container (AQA 3H Q21a). Pages to read, no drawings.
- **Check**: 40,000 random fillings a form against 887e6ca9: the same answers, but where the change is meant (new pairing, parallelogram, mixed letters refused in a prism). Boards 0 and 1: 1,336 searches and Database screens, 0 differ.
- **For sci_gcse_num.inc**: Map Scale turns an area into a length (Edexcel 3H Q11): it should send an area to Scale Drawing, Map. **For sci_gcse_alg.inc**: the title "Root Between, Rearrange" is cut off.
