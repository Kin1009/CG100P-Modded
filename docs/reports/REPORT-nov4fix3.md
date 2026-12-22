# REPORT nov4fix3: Arithmetic Series takes a Σ with letters and "4 times the 2nd term"

Branch nov4fix3 (from main b3ec812). AQA 7357/1 June 2020 Q10b(i) "Show that 55b + c = 85" (4 marks) and
Q10b(ii) "the 40th term is 4 times the 2nd term: find b and c" (4 marks) now reach the mark scheme's lines on the
existing Arithmetic Series form. No new screen. Inbox: ~/dev/cg100/inbox-nov4fix3.md was missing at every check
(start, before the full run, before finishing), so there were no notes to act on.

## What changed

### Arithmetic Series form: three Σ rows, as Geometric has them (cgos/src/x_formula.c)
New row order (rows 2-4 are new; everything below them moved down 3):

| # | Row | Takes |
|---|-----|-------|
| 1 | First terms= | (as before) |
| 2 | Σ term= | the term after the Σ as printed, letters with ALPHA (BR+C) |
| 3 | r from= | the number under the Σ (empty: 1) |
| 4 | r to= | the number on top of the Σ |
| 5-12 | First term a, Difference d, nth term: n, nth term, Sum Sₙ, Sum Sₙ: n, 2nd series a, 2nd series d | (as before) |

- "r from" / "r to" take the name of the Σ term's counter: they read "n from" / "n to" once the term has n in it
  (n first, then r, then k, the same order as Geometric). Empty, they read "r" (AQA writes Σ over r).
- The Σ term's other letters are unknown constants.
- "nth term" also takes another term, as the question puts it: `4 ALPHA 1 2` is shown as 4u₂ (a u with a
  subscript 2) and means "4 × the 2nd term". A plain number works as before.
- Input Descriptions (TOOLS 1) lists all 11 rows by the names on screen. The new ones read:
  "Σ term: the term after the Σ, as printed (ALPHA 6 types r); its other letters are unknown constants",
  "r from: the number under the Σ (empty: 1)", "r to: the number on top of the Σ",
  "nth term: n: the term's number (40 for the 40th term)", "nth term: a number, or like 4u2 (4 × the 2nd term)".
- Saved form values: XF_STATE goes from 2 to 3. A version-2 save still loads, with Arithmetic's old values moved
  down 3 rows.

### The lines (ap_sigma, run before nov3's ap_two)
In the mark scheme's order. A row the screen can't fit is split in two.
- Σ term with letters + Sum: "a=10b+c, d=b" | "n=100-10+1=91" | "S=91/2(2(10b+c)+90b)" | "=7735" |
  "91(55b+c)=7735" | "55b+c=85". The S line is the brief's single line, with its value moved to the next row
  because it ran off the right edge.
- With nothing more filled in, the result stops there (part (i)), in order, and says what is missing:
  "To find b and c:" | "fill in nth term: n" | "and nth term".
- Adding the term fact nth term: n=40, nth term=4u₂ gives "u₄₀=a+39d=49b+c" | "u₂=a+d=11b+c" |
  "49b+c=4(11b+c)" | "5b-3c=0" | "b=3/2, c=5/2". The result opens on "b=3/2, c=5/2" in blue, followed by every
  line in order.
- A plain number as the term (u₄₀=61) gives "49b+c=61" and then b, c.
- A Σ with no letters works out the sum, and that is the answer: Σ(3r+2) from 1 to 20 gives "a=5, d=3",
  "n=20", "S=20/2(10+57)", "=670". A typed sum that doesn't fit says "No Solution".
- 4u2 without a Σ: a and d are the unknowns ("u₄₀=a+39d", "u₂=a+d", "a+39d=4(a+d)", "3a-35d=0", then with a sum
  "First term a=…", "Difference d=…").
- Errors are said plainly:
  - "Missing Value: r to"
  - "Not arithmetic: term(r+1)-term(r) has r in it" (r²)
  - "Too many letters"
  - "The Σ gives a and d: clear them" (a or d typed as well as the Σ)
  - "Not available" (a Σ or 4u2 together with the 2nd series rows)
  - "Sum Sₙ: n is not the number of terms"
  - "Not enough values" / "No Solution" for facts that are the same equation or don't fit together.

### Result screen (brief item 3)
- The Result tab opens on the asked answer, with that answer's own method under it. The earlier part's lines come
  last. Q6b now opens: "n=41" | "Sₙ=n/2(14-0.5(n-1))" | "Tₙ=n/2(-36+0.75(n-1))" | "Sₙ=Tₙ: n=0 or n=41" |
  "n=0 rejected" | "(no terms)", then u₉…, a=7. Before, the Q6a lines came straight under n=41.
- "n=0 rejected (no terms)" is now two rows, "n=0 rejected" and "(no terms)". The same split is applied to
  "n=… rejected (no terms)" and to "n is no whole number: no n". No row on these screens goes past the right edge
  (checked with TEXTW/MATHW in the suite).

### Search (cgos/src/catalog.c), removal
- A new hide[] rule: a query with "series" ("series", "the sum of this series", "term of the series") no longer
  lists sumseries() or seriesx(). Arithmetic Series and Geometric Series are what it lists.
- **Kept:**
  - seriesx() still comes up for an expansion word ("series expansion", "expand", "binomial", "maclaurin").
  - sumseries() still comes up for "sum" with no "series" (the sums of r, r², r³).
  - Both stay typable.

## Keys (from HOME, SIM_APP=os, + on, Degree)
{arithmetic series} = `XTT 6 COS DIV SIN 7 SQUARE DIV COS SQRT DOT MUL SQUARE 6 COS SQUARE MUL`

- **Q10b(i):**
  `1 SHIFT CATALOG {arithmetic series} EXE DOWN ALPHA FRAC ALPHA 6 PLUS ALPHA SQRT EXE 1 0 EXE 1 0 0 EXE DOWN DOWN DOWN DOWN 7 7 3 5 EXE EXE EXE EXE EXE`
  - Opens on First terms; DOWN to Σ term; BR+C; r from 10; r to 100.
  - The 4 DOWNs pass a, d, nth term: n and nth term to Sum Sₙ; 7735.
  - EXE goes on through the rest to Execute, and the last EXE runs it.
  - Result: the part (i) lines, ending "55b+c=85", then "To find b and c:".
- **Q10b(ii),** continuing:
  `BACK UP UP UP UP UP UP 4 0 EXE 4 ALPHA 1 2 EXE EXE EXE EXE EXE EXE`
  - BACK to Setup (on Execute); UP 6 to nth term: n; 40; 4u2; EXE on to Execute.
  - Result: "b=3/2, c=5/2" first, then every line.
- **Q6a (rows moved: 6 DOWNs, was 3):**
  `1 SHIFT CATALOG {arithmetic series} EXE DOWN DOWN DOWN DOWN DOWN DOWN 9 EXE 3 EXE 4 2 EXE 2 1 EXE EXE EXE EXE`
  gives a=7, d=-1/2, the same lines as nov3.
- **Q6b:**
  `1 SHIFT CATALOG {arithmetic series} EXE DOWN DOWN DOWN DOWN DOWN DOWN 9 EXE 3 EXE 4 2 EXE 2 1 EXE MINUS 1 8 EXE 3 FRAC 4 EXE EXE EXE`
  gives n=41. From Q6a's result, `BACK UP UP …` still reaches the 2nd series rows unchanged, because they are
  still the last rows.

## Tests
- **New tests/nov4fix3test.py: 36 of 36** (added to tests/baseline.txt).
  - Q10b(i) and (ii) replayed from HOME. Every line is read from the result frames (scrolled with DOWN) and from
    the Working (TOOLS EXE), in order.
  - The result opens on b=3/2, c=5/2; part (i) stops at 55b+c=85 with the missing-fact rows; nothing passes the
    right edge.
  - The form's rows and the 4u₂ row; Input Descriptions.
  - The numbers-only Σ, n as the counter, a number as the term, three error cases, and 4u2 without a Σ.
  - Q6a and Q6b (a=7, d=−1/2, n=41, Q6b's order, the split rows, the right edge).
  - Search: "series" and "sum of this series" have no sumseries()/seriesx(); "series expansion" keeps seriesx();
    "sum" keeps sumseries().
  - VANILLA: the same Q10b keys show no Arithmetic Series and no Σ rows.
- **Old suites rewritten for the moved rows; case counts unchanged:**
  - nov3fix1test 41/41:
    - every Arithmetic path gets +3 DOWNs;
    - "Q6b … n=41 first" now expects n=41, Sₙ, Tₙ on the first screen;
    - "n=0 rejected (no terms)" is now two rows;
    - "rows in the question's words" is shown 7 rows down.
  - nov2fix2test 35/35: the old-route paths get +3 DOWNs. After typing the terms the screen shows a and d, and
    nth term: n is now below the fold.
  - pfix4test 106/106: the "ARITH EXE" check now expects First terms, Σ term, r from, r to, First term a.
  - formtest.c (not in run.sh): the two Arithmetic cases now give the 3 Σ rows first, as Geometric's do;
    formtest_desc.txt has the new Arithmetic block (nothing else in that file changed).
    - formtest: **311 of 486, the same FAIL list as main.** I checked this by building main's tree from
      `git archive main` into /tmp and running it there. Its 175 failures are pre-existing screen frames in this
      environment.
- **One reference frame re-recorded:** pfix4_frames/search-ARITH-EXE-the-form-opens.png (pfix4test_frames.txt,
  one line). The reason is that the form now opens with the three Σ rows under "First terms". The check beside it
  reads those rows from TEXTLOG.
- **tests/run.sh: ALL AT BASELINE (67 suites).** puttest was 19/20 until the calculator was built, then 20/20, as
  usual.
- **Calculator build:** `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos` gives 0 errors and no
  warnings in x_formula.c or catalog.c (the warnings it prints are pre-existing ones in other files). The output is
  CGOS.g3a, 1473416 bytes.

## NOT VERIFIED
- Nothing was run on the real calculator (not touched, per the brief): the new rows, the 4u₂ subscript glyphs and
  the save-file migration are checked only in the simulator.
- Loading a version-2 save with Arithmetic values (the 3-row move) was not exercised by any test.
- Wider Σ terms (fractions in the term, a negative start like r from -3) were not tried. The code writes
  "n=100-(-3)+1".

## Mistake made and undone
- Running several suites by hand in parallel with `[ -e ref ] || ln -s …` raced, and created two stray symlinks:
  `~/dev/cg100/emu/ref/ref` and `cgos/sim/build/build`.
- I removed both within a minute; both were plain symlinks I had just made.

## Left
- A Σ or 4u2 together with the 2nd series rows says "Not available" rather than solving both.
- Typing a or d as well as a Σ asks you to clear them. It could check them as extra facts instead.
- At most two unknown letters in the Σ term. Answers are exact only, as Geometric's are.
- From Q10b(i) to (ii) a student has to go up 6 rows past Sum to "nth term: n". This works, but EXE-flow back to
  the term rows would be quicker.
- Rule trial: rule 2 (one way) made the search removal clear-cut. No rule made things worse here.
