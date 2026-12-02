# REPORT pfix4: curves at a point, and small things that cost a mark each

Branch pfix4 (from main 6a68bb9). PAPER-1 (AQA 7357/1 June 2025) Q11, Q13b, Q13c, Q2, Q3: **6 marks lost and one
WRONG ANSWER; now all 6 earned on screen and the wrong answer is gone** (PAPER-1 total 51 → 57 from this job alone).

## 1. WRONG ANSWER: implicit stationary points (Q11)
- `statpts(x²Y+4Y³=8x)` said "No Stationary Points". Now: **min (−2√2, −√2)  max (2√2, √2)**.
  `statpts` on an equation in x and Y goes through implicit differentiation (cas_statpts_implicit): dy/dx = N/D,
  N = 0 gives y in terms of x (or x = 0), put into the curve, real roots only, then d²y/dx² with dy/dx = 0 at
  each point; the nature is printed only when its sign is known, else it says so.
- Working (implicit and statpts) is term by term, as the mark scheme writes it:
  "Differentiate each term (y terms get dy/dx)", "d/dx(x²Y) = 2xY + x² dy/dx", "d/dx(4Y³) = 12Y² dy/dx",
  "d/dx(8x) = 8", "2xY + x² dy/dx + 12Y² dy/dx = 8", "dy/dx = (8−2Yx)÷(x²+12Y²)",
  "Stationary points: dy/dx = 0: 8−2xY = 0, so y = 4÷x", "Put into the curve: …", "So x⁴=64",
  "x = −2√(2) or x = 2√(2)", "2√(2) = √(8)", "Differentiate again, with dy/dx = 0: d²y/dx² = −(2Y)÷(x²+12Y²)",
  then each point with its sign and min/max. The old "Treating y as fixed…" partial-derivative lines are gone.
- Other cases checked: circle x²+y²=25 → (0,5) max, (0,−5) min; xy=4 → none ("This has no solution"); y²=x →
  "dy/dx is never 0"; a y= function unchanged.
- Simultaneous (Curves) Working (cas_simult): "From equation 2: Y=4/x", "Substitute:" the equation as written
  (x²·(4/x) + 4(4/x)³ = 8x, not the cleared fraction), "So x⁴=64", "Solve: x = −2√2 or x = 2√2" (real roots only
  in Real mode; the complex pair is gone), "2√2 = √8". The Result has an "Other form: 2√2 = √8" row
  (cas_tidy_surd / cas_surd_whole), so a "x = ±√n" question is read off.

| Part | Keys (from HOME) before → after | Marks before → after | Frames |
|---|---|---|---|
| Q11a implicit | 39 → 29 (search IMPLIC, TOOLS 5) | 3/4 → 4/4 (x² dy/dx, 12y² dy/dx seen) | keys-Q11a-implicit-Working-term-by-term |
| Q11 statpts | 26 → 26 | wrong answer → min/max right | keys-Q11-statpts-typed-…, Working pages 1-4 |
| Q11b | 35 → 38 (6 DOWNs to the Other form row) | 2/3 → 3/3 (R1: x = ±√8) | keys-Q11b-Simultaneous-Curves-result-Other-form-sqrt-8 |

## 2. Tangent and normal (Q13b)
- Graph&Table Param row > TOOLS > dy/dx, At T=0 (x_eqx.c, cas_tangent_lines): after "Point (4, 1)" the rows
  "Tangent: y−1 = −(x−4)/8", "y = −x/8 + 3/2", "Normal: y−1 = 8(x−4)", "y = 8x − 31".
- Calculate d/dx template at a value (calc.c deriv_tangent): "Tangent: y=2x−1" row and Working lines
  "At x = 1: dy/dx = 2, y = 1", Tangent, Normal. + off: Casio only.
- Graph > TOOLS > Sketch > Tangent / Normal (gt_sketch.c tangent, tangent_screen, t_point, line_eq) now works on a
  Param graph: the cursor is on T (T=0 first; a typed number moves it), X= Y= shown, the line drawn, and with + on
  "Line: y=−0.125x+1.5" under the graph; on a y= graph the same "Line: y=2x−1". + off: Param does nothing, as
  before, and y= draws the line without the equation (Casio).
- Search TANGENT / NORMAL lists "Tangent, Normal  Graph Sketch" and "Tangent, Normal  Param dy/dx".

| Q13b | 37 → 29 in the app (about 32 from HOME) | 2/3 → 3/3 (A1 y−1 = −⅛(x−4)) | keys-Q13b-Param-dy-dx-At-T=0-…, keys-Q13b-Sketch-Tangent-on-the-Param-graph-… |
|---|---|---|---|

## 3. Cartesian root reason (Q13c)
- Param > Cartesian setup has "For T from=" and "to=" rows (optional). With −1/4, 0: Result "y=e^(1−√x/2)",
  "4t+1=√x/2", "Positive root, since 4t+1≥0 for −¼≤T≤0". A range where 4t+1 ≤ 0 takes the negative root
  (pcart_pick). Rows empty: "Positive root taken: the range of T decides". One end only: "Fill in both ends of T,
  or neither". Typed: `pcart(x, y, T from, T to)` (the two ends optional; hints updated).

| Q13c | 33 → 34 in the app (+ the range, 8 keys) | 2/3 → 3/3 (R1 reason for the positive root) | keys-Q13c-Cartesian-with-the-range-… |
|---|---|---|---|

## 4. Sequence behaviour (Q2)
- Recursion > Table > TOOLS > Behaviour (recur.c behaviour, classify, fmt_limit): a box "Behaviour of uₙ:" with
  the AQA words: Convergent (to L) / Divergent, Increasing / Decreasing / Oscillating (sign alternates, or either
  side of the limit) / Periodic (period n). u₁=32, uₙ₊₁=−¼uₙ: "Convergent (to 0)", "Oscillating (sign
  alternates)". Checked: u+2 divergent increasing; −u periodic 2; 0.5u+1 convergent to 2 increasing; 1−0.5u
  convergent to 2/3 oscillating. Decided from the first terms (numerically), not proved. + off: no item.

| Q2 | 17 → 17 + 3 (NEXTTAB TOOLS UP EXE) | 0/1 → 1/1 | keys-Q2-Recursion-Behaviour-convergent-to-0-oscillating |
|---|---|---|---|

## 5. Logs in any base (Q3)
- `logcombine(log₃(2x)−log₃(x))` = log₃(2) (cas_logcombine: logₐ terms of one base combine, Working "Same base:
  k log a = log a^k, log a + log b = log ab"); `simplify` does the same. Two bases: "No two logs of one base to
  combine". ln cases unchanged.

| Q3 | 26 → 23 | 0/1 → 1/1 | keys-Q3-logcombine-typed-log_3-2 |
|---|---|---|---|

## 6. Search by topic (catalog.c search_fill / screen_score, catalog_data.h, mkcatalog.py)
SHIFT CATALOG search also lists setup screens by topic word, EXE opens them (calc.c xq_calc_form):
ARITH → Arithmetic Series (Formula Solver), GEOM → Geometric Series, SMALL / ANGLE → Small Angles (Expansions),
TANGENT / NORMAL → where the tangent screens are (EXE shows the route "Sketch > Tangent Line"), COMPOS → compose()
first, then "Composite gf(x)  Function tab", CLOSEST / DISTANCE → "Distance, closest point" (what exists).
COT / SEC / COSEC: a hit "cot x = 1÷tan x" that types 1÷tan( (no keys for them).

## Functions changed (for the other pfix jobs)
cas_tools.c: statpts_, cas_statpts (implicit branch → new cas_statpts_implicit), cas_implicit (new, term by term:
dterm, x_lead), cas_tangent_lines / pt_line (new), cas_logcombine (count_ln, ln_whole), cas_pcart (pcart_pick,
range args), cas_tidy_surd / cas_surd_whole. cas_sim.c: cas_simult (substitution as written, roots_lines real
only, other surd form). cas_cmd.c / cas_show.c / cas.h: the commands' arity and Working text. x_eqx.c: forms[]
(Cartesian T range rows, dy/dx Tangent/Normal rows), xq_calc_form. calc.c: deriv_tangent, evaluate. gt_sketch.c:
tangent, tangent_screen, t_point, line_eq. gt_graph.c / gt.h: gt_first_graph. recur.c: table_tools, behaviour,
classify, fmt_limit. catalog.c / catalog_data.h / catalog.h: search_fill, screen_score, draw_search, help.
No field editor (equation.c) or result-view code touched (ux8 / ux9).

## Tests
- tests/pfix4test.py (new): **106 of 106** — 18 sim --cas cases word for word (+ on and + off: the same CAS) and
  44 key scripts from HOME/app (words drawn + frame hashes; PNGs in tests/pfix4_frames/). Added to baseline.txt.
- homes4test 364/364, gt4test 109/109, tooltest 340/340, castest 3000/3000 (venv python), catalogtest 655/657
  (= baseline), wa1test 614/614.
- tests/run.sh: every suite at baseline (pfix1test 67/67 after its search ANGLE frame was updated, below).
- Calculator build: `./build.sh cgos` 0 errors, CGOS.g3a 1,309,960 B. Fixed two of my own warnings (missing
  <stdio.h> in cas_sim.c, && within || in cas_tools.c).

Frames changed in other suites, each by this job's change (old/new compared by eye):
- pfix1 search SMALL / ANGLE / APPROX, pfix2 search COMPOS / COMPOSITE / GF / FG / RANGE: the topic hits (e.g.
  "Small Angles  Expansions" second for ANGLE) and the longer list's scrollbar.
- ux search-normal, ux2 help-commands: same rows, the scrollbar shorter (more catalog entries / the pcart help).
- homes4 cartesian setup / descriptions: the new "For T from=" "to=" rows.
- tpl1 simultaneous surds (+ FORMAT): the "Other form" row.
- ux7 param dydx at T=−2 (+ point): the scrollbar (Tangent and Normal rows below).
- uxtest 459 → 461, ux6test 860 → 864 checks: new pcart help hints (4 args) and catalog rows counted.

## NOT VERIFIED
- Not run on the real calculator or the emulator (the TR emulator was not touched). Casio-only screens are
  unchanged by construction (+ off tests), not re-checked against the emulator.
- Behaviour is decided from the first terms numerically; a sequence that changes behaviour late could be named
  wrongly. The box uses Casio's message popup (with its "!" icon).
- The nature of implicit stationary points is decided only when d²y/dx² has a known sign at the point.

## Left
- Sketch Tangent's "Line:" is decimal (y=−0.125x+1.5); the exact form is on Param dy/dx.
- Graph Solve dy/dx (G-Solve) has no Tangent/Normal rows yet (the d/dx template and Param dy/dx have them).
- Search COT / SEC / COSEC hint rows only; no row for sec², cot² identities.
- Package size: cable-packed CG100+ was already over the 900 KiB cable cap before this job; this adds to it.
