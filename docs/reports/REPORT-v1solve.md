# REPORT v1solve: Solve a Question (guided worked solutions for AQA A-level questions)

Branch v1solve in ~/dev/cg100-addins-v1solve, from main 189cff92 (Merge branch 'v1db'). Part of 1.0.0.
Nothing was flashed, copied to a calculator, pushed or published. No other repository was changed: no v1solve
branches elsewhere (the giac build links the existing ~/dev/khicas-cg100-v1giac library, read only).

## Inbox

~/dev/cg100/inbox-v1solve.md did not exist at the start, before each item, before the commit or at the end
(last read 17 Dec, just before this report). No inbox notes were acted on.

## What it is

Bouzzid8's idea was an "AI" that works through whole questions. There is no language model: **Solve a
Question** is a guided solver. The student picks the question type in the question's own words, fills in the
givens as printed, and gets the whole worked solution, part by part in mark-scheme order, with the answer in
the form asked and the method lines under it (Show Working). The steps come from CG100+'s own tools: the CAS
(cas_line and its taught working, as Calculate's Show Working), the Formula Solver's taught steps for the
mechanics types, and the existing Integration Methods / Expansions / partial-fraction code. The giac build
uses the same paths (its CAS answers are the same; v1giactest unchanged at 50/50).

## 1. The way in

**What was wrong.** Nothing solved a whole question: each tool answered one step, and the student had to know
which tool each part needed.

**What changed.**
- HOME search: a row **Solve a Question** (keys "question questions exam"; it scores on those keys only, so
  SOLVE alone still lists the CAS's solve(), Solve Exact and the equation solvers, not this row). OK opens the
  types list.
- The types list is the HOME search popup with the prefix **Question:** (Casio's own search look): empty, it
  lists all 18 types with the last one used lit; typing words from the question (STATIONARY, TANGENT, NORMAL,
  HYPOTHESIS, PROJECTILE, FRICTION, INDEPENDENT, ...) orders the types by the same stem-word scoring as HOME
  search (`solve_keys[]` in catalog.c gives each type the words AQA questions use, from REPORT-nov0fix2.md's
  list and the papers below).
- Calculate (and a+bi) TOOLS: item 8 **Solve a Question**, after Expansions, so DOWN×5/×6 and UP UP / UP UP UP
  still reach the same items; R Form, Show That and Help move one badge down.
- A type opens a Casio-style setup form (x_eqx.c, `sforms[]`): one row per given, labelled as the question
  prints it (Curve y=, At x=, n=, p=, H1: p, Level %=, μ=, σ=, P(A∩B)=, s= u= v= a= t=, ...), greyed hints such
  as "(empty: found)", F_CHOICE rows for the question's choices (H1 direction, Then: Integrate / Binomial
  expansion, Independent: Not given / Yes, Moving: Up the slope / Down the slope). EXE on Execute (or the Result tab) solves.
- The result is the result_layout page: each part's answer as a headline "(a) ...", "(b) ...", and the method
  lines under it; TOOLS > Show Working shows every line, each part's heading ("(b) Gradient at x=2") in blue. BACK returns to the
  form, BACK again to the types, HOME to HOME. Picking the same type again keeps its givens; another type starts
  empty.

**How it was checked.** tests/v1solvetest.py (new, run.sh `v1solvetest 127 127`): HOME QUESTION/EXAM/SOLVE
find it; the list's title, order and wrap; 29 searches in question words each put the right type first; a
search with no match; the TOOLS position (8th item; UP UP UP = R Form, UP UP = Show That, DOWN×6 = Expansions,
as before); + off: the TOOLS popup keeps its four Casio items; BACK/HOME paths; the same type keeps its
givens, a new type is empty; Execute with an empty required row gives the form's error on that row.

## 2. The types and the AQA questions they were checked on

Each was solved with the question's printed numbers and compared with the AQA mark scheme's answers and
method order. v1solvetest replays 26 of these (answers, working lines present, parts in order).

| Type (list name) | Parts given | AQA question (mark scheme answer) | CG100+ |
|---|---|---|---|
| Stationary Points | dy/dx, solve =0, y, d²y/dx² and nature | 7357/1 style e^(3x−5)/x²: min (2/3, 9/(4e³)), x=0 rejected; x³−3x²−9x+5: max (−1,10), min (3,−22) | ✓ |
| Tangent and Normal | y at x, dy/dx, gradient, tangent and normal | 7357/1 Jun22 Q5: y=−32x+16; 7356/1 Jun19 Q9b normal y=−x/3+2/3 | ✓ |
| Area Between | where they meet, ∫ of each piece, total | 7356/2 Nov20 Q9c: 8 (pieces −4 and 4) | ✓ |
| Trig Equation | (a) show it is, (b) solve in the range | 7356/2 Jun18 Q4: 8 roots 30° ... 330° | ✓ |
| Partial Fractions | identity, A, B (C), then ∫ or expansion | 7357/1 Nov20 Q9b; 7357/2 Jun24 Q9c: 6x−9x², valid for |x|<1/3 | ✓ |
| Binomial Expansion | (1+u)^n line, terms, validity, estimate | (1+3x)^−1: 1−3x+9x²; 1/(2−3x): 1/2+3x/4+9x²/8 | ✓ |
| Integration by Parts | u, dv/dx, du/dx, v, uv−∫v du/dx | 7357/1 Jun23 Q8: −π/8 | ✓ |
| Integration by Substitution | du/dx, limits in u, ∫ in u | 7357/3 Jun23 Q8: 1/180; 7357/2 Nov20 Q5: 875/12 | ✓ |
| Root: Sign Change, Iteration | sign change, iteration or Newton-Raphson steps | 7357/1 Jun18 Q8b: 1.913222955 | ✓ |
| Vectors: Points A, B, C | AB, AC, BC and their lengths, the triangle by its sides, angle, area | 7357/2 Jun25 Q17: √74, √53, 3√5, scalene | ✓ |
| Binomial Hypothesis Test | (a) H0, H1, (b) P(X≥x) or critical region, conclusion in context | 7357/3 Jun22 Q19: P=0.16864, CR X≥19, do not reject H0 | ✓ |
| Normal Hypothesis Test | (a) H0, H1, (b) X̄~N(μ, σ²/n), P(X̄≥x̄), z, conclusion | 7357/3 Q17: 0.003706, z=2.678, reject H0 | ✓ |
| Conditional Probability | the missing probabilities, P(A|B), independence test | 7356/2 Jun25 Q14: 3/20 (independent); Jun22 Q16c: 153/1280 ≠ 7/80, not independent | ✓ |
| Normal Distribution | P(a<X<b), inverse, μ or σ from a known probability | Jun22 Q18bii: 0.3351; Jun18 Q16d: μ=0.481 | ✓ |
| Constant Acceleration | the three missing suvat values | 7356/1 Jun22 Q16b: t=3.3 s, s=14.85 m | ✓ |
| Forces on a Slope | resolve ⟂ and ∥, R, F, μ or a | 7357/2 Jun22 Q19a: μ=0.693 | ✓ |
| Moments | moments about each support, R1, R2 | 7357/2 Jun25 Q18a: R=1961.48 N (the other −1267.18 N: the chain pulls down) | ✓ |
| Projectiles | components, time, range, greatest height, landing speed | 7357/2 Jun22 Q13b: H=1.875 m; Jun25 Q14: V=47.686 m/s | ✓ (Jun25: numeric, see below) |

**Not covered, said plainly.** AQA's papers have no normal approximation to the binomial (no continuity
correction is asked), so that type of the brief is the Normal Distribution type. 7356/2 Jun22 Q9c (an area
made of a curve and a line on different sides) is not covered by Area Between: it answers the region between
the first and last crossing only, and says which roots it used. Where the Formula Solver has no exact steps
for irrational inputs (projectile Jun25 Q14), the answer is the Formula Solver's number and the Working says
"No steps for these numbers: the values are the Formula Solver's" instead of showing invented steps.

**Multi-part questions.** Each type's solution is (a), (b), (c) as AQA splits it, and later parts use the
earlier answers (Partial Fractions' "Then:" integrates or expands the fractions found in (a); the Trig type's (a)
equation is solved in (b); Vectors' angle uses the lengths of (a)-(b); the tests' conclusion uses (b)'s
probability). Parts across two different types (a tangent then the area it bounds) are not joined yet:
brief-v1solve2 item 1.

## 3. Fixes made on the way (each covered by v1solvetest)

- **Duplicate Working lines**: the CAS work log was not reset after each step; `cmd()` resets it.
- **Crash in the normal types**: c_flt was called before the CAS was ready (found with an ASAN sim);
  xs_solve readies it first.
- **Answers in a different order from the question** (9x²−3x+1 for 1−3x+9x²): the answer rows are the CAS's
  own output, split, not re-sorted.
- **Point names lowercased** (abc, bac): Settings > Lowercase Letters is off while a Solve result is drawn.
- **Mechanics answers as exact forms** (196cos(5π/36), 297/20): decimals with units, 10 significant figures.
- **Result rows deduplicated**: result_layout's dedupe skipped for Solve (two parts may share a line).
- **giac build static RAM**: the result and Working arrays (rl, wl_pool) moved to the heap (400/160 rows for
  Solve, 120/48 otherwise, as before): the giac build's static RAM now ends at 0x0817a520, **6,880 B** below
  0x0817C000 (main: 672 B).

## 4. Re-recorded frames (the TOOLS popup gained an item)

- cgos/tests/homes4_frames/calculate-tools.png, calculate-tools-down.png, a+bi-tools.png and
  homes4test_frames.txt; homes4test.py line 193 now expects [..., 'Expansions', 'Solve a Question', 'R Form',
  'Show That', 'CG100+ Help'].
- cgos/tests/ux2_frames/help-tools-menu.png.
- opt1_screens.txt (`opt1test.py --update`): compared with main's sim, the only changed pixels are at the TOOLS
  key and the text there is identical (the scrollbar's thumb is shorter); opt1_search.txt: only the added row
  for "quest..." and "exam" queries, every other order unchanged.

With SIM_VANILLA=1 (+ off) nothing Casio's changed: the TOOLS popup has its four Casio items (v1solvetest), and HOME, startup (no keys) and HOME SHIFT AC (power-off) are byte-identical to
main's sim (md5 of the frames compared).

## 5. North-star rules

- Rule 1 (a wrong answer is worst): kept by checking each answer numerically (binomial expansion's n and
  b/a are checked at three small x before the line is shown; the hypothesis tests compare with the level
  as the mark scheme does) and by saying when no steps exist instead of inventing them.
- Rule 2 (start from the question's words) against rule 3 (one obvious way): HOME search has one row,
  Solve a Question, not one row per type, because 18 more rows would crowd every search for HOME's own tools.
  The question's words are typed in the second step instead. brief-v1solve2 item 4 asks Sayer to decide.
- Rule 6 (less is better): several types repeat a tool that exists (Normal Distribution, Constant
  Acceleration). They are kept because the student reaches them from the question's words and gets the
  parts in mark-scheme order, which the single tools do not give. If this feels like two ways to do one thing,
  the single tools should link to the type, not the other way round.
- Casio screens keep Casio's look: the list is the HOME search popup, the form and result are x_eqx's.

## 6. Previews (docs/shots/v1solve/, the sim, + on)

- home.png: HOME (unchanged; power-off and startup are untouched and identical to main)
- home-search-question.png: HOME search QUESTION
- solve-types.png: the types list
- solve-types-normal.png: the list searched for NORMAL
- stationary-setup.png: a setup form
- stationary-result.png: a result
- stationary-working.png: Show Working
- binomial-test-result.png, binomial-test-working.png: a three-part stats answer and its working
- binomial-expansion-working.png: the (1+u)^n line
- vectors-result.png, trig-result.png, slope-result.png: results of other types
- calculate-tools.png: Calculate TOOLS with Solve a Question as 8

## 7. Real-calculator checks (lines in ~/dev/cg100/DEVICE-TODO.md, "v1solve:")

The HOME search and TOOLS ways in, a result and Show Working scrolling, a long solution paging, the
heap-allocated result arrays over repeated use, the giac build starting with its new static RAM.

## 8. Builds and tests

- `./build.sh cgos`: 0 errors (CGOS.g3a). `tools/build-giac.sh`: 0 errors (CGOS-giac.g3a).
- `cd cgos && tests/run.sh`: **ALL AT BASELINE** (17 Dec, 19:08, after both builds; v1solvetest 127 of 127, v1giactest 50 of 50, homes4test 368, opt1test 392, ux2test 134, puttest 23 of 23).

## Next (brief-v1solve2.md, queued after v1solve)

Parts across types, more types, working gaps (the partial-fraction identity line, the quotient rule's
d²y/dx², column vectors, an accuracy field, the tests' context words), search rows per type (with Sayer), and
the result paging gap.
