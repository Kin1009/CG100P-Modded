# REPORT v101index: Answer Form Index (no fraction towers)

Branch `v101index` in ~/dev/cg100-addins-v101index, from main `029cf5ae`. Part of the 1.0.1 hotfix. Source: Sayer,
18 Dec 16:35: "a new type of answer form, index form, where it tries to avoid fractions as much as possible, like I
don't want to see huge fraction towers in my answer".

Nothing was flashed, copied to a calculator, pushed, published or released. GitHub, Discord and the Pi were not
touched. **No other repository was changed, so there are no v101index branches elsewhere** (the giac build
read the existing khicas-cg100 / gint-cu toolchains and did not change them).

## Inbox

~/dev/cg100/inbox-v101index.md did not exist at the start, before writing the suite, or before finishing
(last read 18 Dec 21:41, just before committing this report). No inbox notes were acted on.

## Result

- `cd cgos && tests/run.sh` (with `go` on PATH, after the calculator, giac and hwbig builds): **ALL AT BASELINE** (112 suites, 18 Dec 21:41, on the final code; puttest, gint1test, batlogtest,
  onbtest, v1giactest 50 50, v1hwtest and v1osapptest included).
  New suite **v101indextest 549 549**, added to baseline.txt (run.sh runs every suite in it).
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, "Built
  target cgos", cgos/CGOS.g3a 1,908,076 B (under 2 MiB). No warning is in code this job added.
- giac build (tools/build-giac.sh): builds; static RAM .bss 489,248 + .data 6,864 + .gint.bss 560 = 496,672 B,
  **6,112 B** below 0x7AC00, the same before and after this job (it adds two bools and a pointer to the
  calculator's RAM; the rest is code and constant strings).
- With + off (SIM_VANILLA=1) every Casio screen is unchanged: every real-OS frame suite passes, and v101indextest
  checks six Casio screens pixel for pixel with Answer Form set to Index and without.

## 1. The setting: System > CG100+ > Answer Form

**What was wrong.** Nothing to choose: every symbolic answer put each letter that has a negative power under one
fraction bar, so derivatives, integrals and simplified algebraic fractions came out as towers up to 85 px tall
(d/dx of 1/(1+e⁻ˣ) drew 1/(eˣ(1/eˣ+1)²): a fraction inside the bottom of a fraction).

**What changed.**
- A new setting `SI_ANSFORM` (settings.h, appended so an older CG100P.CFG loads as Standard): **Answer Form**,
  choices **Standard** (the default, today's answers) and **Index**. It is in **System > CG100+ > Maths**, the first
  row under the heading, a list row like Power Mode (the value before the chevron, OK opens Casio's list popup).
- Why there and not next to Fraction Result: Calculate's own Settings list is Casio's list and stays exactly
  Casio's (SET2 moved every CG100+ row out of it to System > CG100+, under "Maths" for the maths ones). A student
  who does not know where it is finds it by its words: the Settings search lists "Answer Form  System > CG100+" for
  INDEX (first), INDICES, NEGATIVE, TOWER and FRACTION (below Casio's Fraction Result), and EXE on it opens the
  page with the row lit. "power"/"powers" were left out of its search words on purpose: they would have put it in
  every Power Mode / Power-off search.
- The name: "Answer Form" says what changes (the form answers are written in); "Index" is the word AQA's
  specification uses ("laws of indices", negative and fractional indices).
- + on only: the CAS asks `index_form_on()` (settings.c) at each answer, which is `os_extras && Answer Form ==
  Index`, so with + off it is Standard whatever was saved.
- Settings > Reset > Settings puts it back to Standard, as it does Fraction Result and Exact ln and e.

**How it was checked.** v101indextest section 1 (25 checks): the route from HOME (System, CG100+, the row, its
list, Index), Calculate answering diff(1/x²) as -2x⁻³ after it and -2/x³ before it and after choosing Standard
again; the four search words; EXE on the search row; a second start with the same storage still in Index; the
row's label clear of its value; + off: HOME, Calculate's 1/(2√3) and 3/4+1/6, System and Calculate's Settings
(two pages) the same picture with and without Index set; sim --cas with SIM_VANILLA and Index set draws Standard.

## 2. Index form: the rewrite in cas_show.c

**What changed** (cas_show.c only; the tree, Ans and the engines are untouched).
- The CAS keeps 1/x² as x⁻² already; Standard's `put_term` moves every negative power under one bar. With
  Index, `put_term_index` writes a term's letter factors with their negative (and fractional) indices instead:
  1/x² is x⁻², 1/√x is x^(-1/2), (x+1)/(x-1)² is (x+1)(x-1)⁻², e^x/(1+e^x)² is eˣ(eˣ+1)⁻², 1/eˣ is e⁻ˣ.
- What was on top comes first, then what was under the bar, each part in Casio's usual factor order:
  (1-ln x)x⁻², not x⁻²(1-ln x); x(x+2)(x+1)⁻².
- **Numbers stay as they are:** a term's number part is a small fraction in front, as in the brief's
  "(3/2)x⁻³" (drawn as Casio's own stacked 3/2, exactly as Standard draws number fractions), and a bottom with no
  letter in it (ln 2, e³, π, √3, a whole number) stays in that number part: 9/(4e³) and 1/ln 2 do not become
  e⁻³ or (ln 2)⁻¹. An answer that is only a number never changes (Fraction Result and the decimal settings rule
  it, as before). "Letter" means x, θ, r, A-Z, n, the constant C and the Formula Solver's fields; not π, e, i, ∞.
- **"Shorter or flatter":** each term is drawn both ways aside and measured, and Index is used only when it is not
  taller. One answer of the 78 keeps a fraction because of this: d/dx of √x/(x+1) stays (1-x)/(2√x(x+1)²) (56 px),
  where Index would have been 64 px (a stacked -1/2 index next to a stacked 1/2). Terms inside a measured term
  are drawn in Index without measuring again, so the cost is about three drawings per top-level term, only with
  Index on.
- It is one pass in the display, so every place that shows a CAS answer follows it: Calculate's results, TOOLS >
  Show Working rows, Solve a Question's answers and Working, the Equation app's CG100+ forms, giac's answers
  turned into CG100+'s 2D form (both builds), FORMAT/SHIFT EXE decimals (-0.5(2x+1)⁻¹). The taught lines of the
  Working ("(v du/dx - u dv/dx)/v²", "dy/dx", the integral sign) are words and stay as written.
- Two places in Solve a Question draw an answer only to read it back as text (Area Between's crossing points,
  Binomial Expansion's estimate): they are pinned to Standard (x_solve.c), so their maths never depends on the
  setting.

**Worst towers, before and after** (height of the drawn answer in pixels, Standard -> Index):

| answer | Standard | Index |
|---|---|---|
| d/dx 1/(1+e⁻ˣ) | 1/(eˣ(1/eˣ+1)²), 85 px | e⁻ˣ(e⁻ˣ+1)⁻², 27 px |
| ∫ 1/(x²-1) dx | ln\|(x-1)/(x+1)\|/2, 84 px | ln\|(x-1)(x+1)⁻¹\|/2, 60 px |
| d/dx x/√(x²+1) | 1/(x²+1)^(3/2), 78 px | (x²+1)^(-3/2), 49 px |
| d/dx 1/√x | -1/(2x^(3/2)), 78 px | -(1/2)x^(-3/2), 64 px |
| ∫ x²e⁻ˣ dx | -x²/eˣ-2x/eˣ-2/eˣ, 61 px | -x²e⁻ˣ-2xe⁻ˣ-2e⁻ˣ, 27 px |
| simplify((x+1/x)/(x-1/x)) | (x²+1)/(x²-1), 61 px | (x²+1)(x²-1)⁻¹, 27 px |
| d/dx e^(3x-5)/x² (7357/1 Jun19 Q13) | e^(3x-5)(3x-2)/x³, 61 px | e^(3x-5)(3x-2)x⁻³, 27 px |

Over the 65 rewritten answers the mean height goes from 56.8 px to 34.2 px. In Show Working, ∫xe⁻ˣ's rows
(dv/dx, v, v du/dx, the answer) now all fit on the first screen; in Standard the last two need scrolling.

**How it was checked (equality).** `sim --index CMD...` (new, sim.c) runs each command twice, Standard and
Index, and prints every answer and Working row in both forms with its height. Each row Index changed is read back
(m2_to_ascii, cas_parse; a label both share such as "du/dx=", "Take out 4: ∫ ... dx", "+c" or a domain is set
aside) and proved equal to the Standard row: **the CAS's own simplify of the difference is 0 and the two agree at 8
random points**. The suite then checks the same pairs again with **SymPy** (simplify(Standard - Index) = 0), and
for Solve a Question parses the drawn (a) answers of both forms with SymPy. Over the 78 answers: 300 rows, 120 of
them changed by Index, **120 of 120 proved equal**, none taller, and no letter left under a bar except in the one
term kept because Index would have been taller.

## 3. The tests: v101indextest (549 checks, new)

- 78 A-level answers in both forms (65 rewritten): 27 derivatives (product, quotient and chain rules, 7357/1
  Jun19 Q13's e^(3x-5)/x², second derivative), 18 integrals (standard results, substitution, parts, partial
  fractions), 7 partial fractions (7357/1 Nov20 Q9b, 7357/2 Jun24 Q9c ...), 12 algebraic fractions (simplify,
  together, expand), 4 binomial/series (unchanged: no letter is under a bar), implicit, parametric, inverse,
  stationary points, a differential equation and solve with letters.
  For each: every changed row proved equal (CAS, 8 points), SymPy equal, no row taller, no letter left under a bar
  (but a kept term), the same text in Calculate's own drawing (sim --cas), and a frame (Standard above, Index
  below) against tests/v101index_ref/; 12 exact forms pinned (e.g. -2x^(-3), (x+1)^(-1)+(x+2)^(-1)-6(x+2)^(-2),
  and the kept √x/(x+1) and series answers).
- The text of every answer and changed row in both forms: tests/v101indextest_expected.txt.
- Solve a Question, six v1solvetest questions from HOME with the novice's keys (Partial Fractions Nov20 Q9b and
  Jun24 Q9c, Stationary Points Jun19 Q13, Tangent and Normal Jun19 Q9b, Substitution Jun23 Q8, Binomial
  Jun24 Q9aii): Standard still shows v1solvetest's strings, Index shows the index forms in the answers and the
  Working, SymPy finds the (a) answers equal; frames.
- Calculate TOOLS > Show Working in Index; giac's answers in sim-giac (∫x/(Ax+B): xA⁻¹-Bln|Ax+B|A⁻² +C;
  simplify(sin/(1+cos)+(1+cos)/sin) = 2sin(x)⁻¹), each read back equal and SymPy equal.
- 96 reference frames (tests/v101index_ref, 404 KB); `--update` re-records them and the text.

## 4. Other suites

- **ez3test** and **v1imptest**: their key counts on System > CG100+ moved by one for the new row (same intent,
  same number of checks): ez3test reaches Lowercase Letters with 5 UP from the page's top (it wraps; was 4);
  v1imptest's "scrolled to the end" states use 9, 10 and 12 DOWN (were 8, 9, 11), and its "every row seen" check
  now includes Answer Form.
- **opt1test**: one line of opt1_screens.txt re-recorded (`theme`, the perfbench sequence TAN UP OK OK RIGHT OK
  HOME ...). Its keys 3 and 6 are System > CG100+ itself, whose scrollbar thumb is shorter now that the page has one
  more row. Proved: main's sim (a throwaway worktree of main 029cf5ae, removed after) and this branch's draw that
  page differing only at x 380-383, y 124-131 (the thumb); `opt1test.py --update` from this build changed only
  those two hashes of its 231 sequences' screens, and no search result (opt1_search.txt unchanged).
- No other suite's reference frame was re-recorded.
- Where the row goes was chosen against these routes: at the end of the page it moved ux6test's Error Reasons
  route (UP UP) and ez1test's; first under Maths only ez3test's count moves.

## Shots (docs/shots/v101index/)

Not a daily-seen screen (power-off, startup and HOME are untouched by this job); System > CG100+ gains one row.
- setting-1-row.png, setting-2-list.png, setting-3-index.png: the row, its list, Index chosen.
- setting-4-search-index.png, setting-5-search-fraction.png: the search finds it.
- setting-6-route-index-diff.png: Calculate after choosing Index, diff(1/x²) = -2x⁻³.
- tower-1 ... tower-7, each -standard.png and -index.png: the worst towers above, as Calculate draws them.
- solve-question-pfrac-nov20-q9b-*.png, solve-question-stat-jun19-q13-*.png: Solve a Question in both forms.
- working-integrate-x-e-minus-x-*.png: Show Working in both forms.

## Device checks

Six lines, "v101index:", in ~/dev/cg100/DEVICE-TODO.md: the row and its saving across an off, the drawn negative
index on the real screen, EXE time on two long answers with Index (the measuring pass), Solve a Question
Partial Fractions, the giac build from flash, and + off.

## Notes on the rules

- Rule 7 (less is better): one row and no new screen; the setting is found by the words a student has for it.
- Mark schemes: Index is opt-in. With Standard (the default) every answer is exactly as before, so the forms the
  mark schemes print (A/(x+1) + B/(x+2) ...) are what a student sees unless they ask for Index.
