# REPORT nov3fix3: Area between a curve and a line (Q10b), search clutter

Branch `nov3fix3` (from main d0778f7). Brief: critiques/nov3.md items 5 and the clutter list (AQA 7357/1 June 2021).
Inbox (~/dev/cg100/inbox-nov3fix3.md): checked before each major step and before finishing. There were no notes, so I acted on none.

## What changed

### 1. Equation > Area (new Equation-list form; Q10b 5 marks, nov2 Q14b)
- Rows, in the question's words (Trig Solve's style): **Curve y=**, **From=**, **To=**, **Line:** (a list: **x-axis** (default) / **y=** / **Through curve at From and To**).
  A **Line y=** row appears only when Line: is y=.
- **Curve y=** takes sin²/tan² as printed (TAN x² is tan²x, as in every CG+ field). Calculate's own TAN x² is unchanged.
- **Line: x-axis** reuses integrate()'s Working: by parts, identities, the limits put in. It also reuses nov2fix2's "Negative: the region is below the x-axis, so Area=…" line and PFIX3's crossing lines ("Crosses the x-axis at x = …, So the area is in 2 parts, Area = π + |−3π| = 4π").
- **Through curve at From and To** writes:
  - Line: y = tan(π/4)² = 1
  - Rectangle: (π/4 − (−π/4)) × 1 = π/2
  - tan²x = sec²x − 1
  - ∫tan(x)² dx = tan(x)−x
  - [tan(x)−x] from (−π/4) to π/4 = 2−π/2
  - Area = π/2 − (2−π/2) = π−2
- **Line y=** works for a flat line (with the rectangle) and for a sloped line (∫ of the line, then Area = top − bottom).
  - A curve that crosses the line: "Meets the line at x = …", each part, then "Area = |…| + … = …".
  - A curve not at one height at From and To with Through curve: "Not one height at From and To".
- The answer is exact when found, in the form the mark scheme writes it: Area=π−2, Area=32ln(2)−33/2 (not (64ln 2−33)/2).
  With no exact integral, it gives a decimal only when 2000 and 1000 Simpson strips agree, and says "No exact integral: the area as a decimal".
- The Working is under the answer on the Result (as on every form), and TOOLS > Show Working (TOOLS EXE) shows all of it.
- Code:
  - `cas_area_region()` in cgos/src/cas_int.c (declared in cas.h).
  - Form X_AREA, `area_line()` and `xq_area_form()` in x_eqx.c.
  - Type list: x_eqx.c/.h has XQ_NTYPES 7. Area comes before Differential Equation, so DE stays last and UP from Simultaneous still reaches DE.
- + off: no Area (Casio's three types only). nov3fix3test checks this.

### 2. Search
- **Further Maths hidden from search:** cis(), cisbin(), induct(), rootpat(), mdet() (`searchable()`). They stay typable, and their code stays:
  - cis/cisbin/induct are used by Complex Series and Recursion > Induction forms;
  - mdet by Matrix > TOOLS > With Letters;
  - rootpat() is a typed command only, but tooltest, castest and homes2test still test it.
- **Names and descriptions only:** a screen's category after its two spaces ("Formula Solver", "Equation", "Expansions") no longer matches.
- **Words of 4+ letters** match whole words or word starts, never the middle (term ≠ deTERMinant, geom ≠ hyperGEOMetric).
- **A single letter** next to other words names nothing ("gradient of C": no cot, cosec, compsq).
  A lone letter typed as the first key still lists names starting with it, so search-as-you-type keeps working.
- **Whole-query match:** when a curated screen or a lead (diff for rule words) matches every word of the query, entries that miss a word are not listed. "Where it is" notes (Tangent to y=f(x)) don't trigger this.
  - "quotient rule": diff() only.
  - "area of the shaded region", "region enclosed": Area only.
  - "ninth term": the two series.
- **Area** is first for area, are, shaded, region, enclosed. integrate(), parea() and the ∫ template are hidden for those words; "integrate", "integral", "integration" and "parametric" keep them.
- **Stats lane:** binomtest() is hidden for shaded, enclosed, bounded, area, axis and curve only ("region" alone keeps it: critical region). x̄₁/x1InvN no longer come up for "x axis" because the single letter is ignored.
- **"gradient of C"** keeps nov3fix2's paramdiff() and "Tangent: parametric curve" first, by a rule. They had come first only because "c" matched inside "Parametric".
- **Ordinals** (second … tenth) added to the Arithmetic and Geometric Series keywords.

## Keys (from HOME, + on, Degree)
- **Q10b:**
  - `1 SHIFT CATALOG {area of the shaded region} EXE` opens Area, the first and only result.
  - Curve: `TAN SQUARE XTT EXE`
  - From: `MINUS SHIFT 7 FRAC 4 RIGHT EXE`
  - To: `SHIFT 7 FRAC 4 RIGHT EXE`
  - Line: `EXE DOWN DOWN EXE`. EXE opens the list, as Start as: does; DOWN DOWN reaches "Through curve at From and To"; EXE picks it and moves to Execute.
  - Execute: `EXE`. Result: **Area=π−2**, then the lines above. TOOLS EXE opens the whole Working.
- **nov2 Q14b:**
  - `1 SHIFT CATALOG {area of the shaded region} EXE LPAR 2 XTT MINUS 8 RPAR SHIFT EXP XTT EXE 1 EXE 4 EXE EXE EXE EXE` (the second EXE after 4 opens Line: and the third picks x-axis).
  - Result: **Area=32ln(2)−33/2**, the by-parts lines, and "Negative: the region is below the x-axis, so Area=32ln(2)−33/2".
- **Line y=:** on Line:, `EXE DOWN EXE` (y=), then type the line, `EXE`, `EXE` (Execute).
- **From the Equation menu:** `HOME 2 UP UP EXE` (Area is the row above Differential Equation).

## Removed
- cis(), cisbin(), induct(), rootpat(), mdet() from search (all code kept: see above).
- integrate() and parea() (and the ∫ template) from area, shaded, region and enclosed. EX1's topic rule "area → integrate() first" became "integral → integrate() first".
- Category-word and mid-word matching (4+ letters); single-letter matching beside other words.

## Old suites rewritten (same case counts)
- uxtest 5: "search finds cis/cisbin/induct/rootpat/mdet by its letters" now checks they are not listed.
- ex1test 3: "area"/"are" now check Area first with no integrate() or parea(). "area EXE e^x ln2..ln5 = 3" now goes through Area and gets Area=3.
- nov2fix3test 1: "exact area" now expects Area first.
- nov0fix2test 1: "expansion" no longer lists Small Angles (its category word).
- nov1fix3test 1: Q8 from the "area" search now goes through Area and gets Area=π/4 with the by-parts lines.
- nov2fix2test 4: Q14b goes through Area. The answer is Area=32ln(2)−33/2 with by parts under it. Its Working checks scroll 2 more rows because Area's inputs head the Working. The (x+1)ln x case uses the new keys.
- pfix3test 3: the Q14 "area" route goes through Area: 4π, FORMAT, and the area lines in the Working.
  The value is maths, not text, so the frame holds 4π and 12.56637061 (checked by eye in the PNGs).
- tpl1test 1: "UP from Simultaneous wraps to the last extra" now takes 6 DOWNs (Area before DE).

## Reference frames re-recorded (why)
- **tpl1** (type list Trig Solve lit, "last row lit" (row 7), circle popup, numerical popup), **homes3** (type list DE lit, DE popup) and **ux9** (equation type list, down):
  - the Equation type list has one more row (Area), so its scroll bar thumb is 3/10 of the track instead of 3/9;
  - DE is row 10 with Area above it;
  - the popups are drawn over that list.
- **pfix4** "search GEOM":
  - main lists Geometric Series, Geometric Cumulative Dist, GeoPD, Inverse Geometric Cumul Dist, Hypergeometric Cumul Dist;
  - the branch lists the first four. "geom" is inside Hypergeometric, and the 4+ letter rule drops it.
  - Shown by replaying the keys on a main build and on this branch and comparing the TEXTLOG.
- **pfix3**: the three "Q14 integrate typed" frames are replaced by the "Q14 area search, Area" frames (the route changed). The old PNGs are deleted.

## Test figures
- nov3fix3test **92 of 92**, added to tests/baseline.txt. It covers:
  - Q10b and Q14b from HOME (answers and method lines in order);
  - flat, sloped and crossed lines; the x-axis crossing (4π);
  - the no-exact-integral decimal (∫e^(x²) 0..1 = 1.462651746);
  - the one-height error and Missing Value;
  - the Equation list and + off;
  - 28 searches (every query in nov3's clutter list plus area/integral/control words), with every row's full width checked (≤ 344 px).
- tests/run.sh: **ALL AT BASELINE**. Only puttest showed 19/20 before the calculator build; it is 20/20 after it, as expected.
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`, **0 errors**. CGOS.g3a is 1,445,272 bytes.

## Brief deviations (say so)
- "ninth term" lists **Arithmetic and Geometric Series**, not Arithmetic only. Both have an nth term, and a geometric "ninth term" question would otherwise be sent to the arithmetic screen. The test checks Arithmetic first and nothing else.
- The third Line option reads **"Through curve at From and To"**. With "the" it is 396 px wide on the Setup row and runs off the 384 px screen.
- The Line row shows Casio's **tan(π/4)²**, not tan²(π/4).
- Single letters: ignored beside other words. A query that is only one letter still lists (search as you type).

## NOT VERIFIED
- On the real calculator (not touched): the Area screen's speed. In particular, the decimal fallback evaluates the curve about 3000 times per part.
- Against the emulator: the Area screen is CG+ only, so no Casio frame exists.
- tan²x = sec²x − 1 is written for tan² of the plain letter only. Other identities (cot² etc.) show integrate()'s own "Identity:" row.

## Left
- `catalog_area_pick` (NOV1FIX3: area lines in Calculate after an "area" search) is now unreachable in practice, because no "area" search lists integrate(). It could be removed with its calc.c line.
- "equation of the tangent" still lists simult(), SolveN() and ≤/≥ after the Tangent note, because notes don't trigger the whole-query rule (they would hide diff() from "gradient of the curve").
- Further Maths commands are still in Catalog's lists (only search hides them). Removing them needs mkcatalog.py and a regenerated catalog_data.h.
- The search is still not named on any screen (nov3: fourth round asking).
- Rule 7 vs rule 3: Area is a new screen. It is justified by Q10b (5 marks) and nov2 Q14b (3 marks), and no existing screen took a line.
