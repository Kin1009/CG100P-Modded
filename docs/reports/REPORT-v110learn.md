# REPORT v110learn: the formula sheet and the unit circle

Branch `v110learn` (worktree `~/dev/cg100-addins-v110learn`, from main 6e7ec3df, which has not moved since).
One commit with everything and this report.

No other repo was touched, so there are no v110learn branches anywhere else. A throwaway copy of main 6e7ec3df
(`git archive` into `/tmp/v110learn/base`) built main's simulator and calculator build for the A/B checks below.
Nothing was flashed, copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v110learn.md`): looked for at the start, before each major step and before finishing.
It never existed, so there were no notes to act on.

## Read this first: size, and merge notes

* **CGOS.g3a 2,089,172 B: main 2,090,844 B − 1,672 B, 7,980 B under the 2 MiB.** The feature is about 15.6 KB.
  It is paid for by **zlib for seven more packed pictures that are not on HOME** (`mkpacked.py`'s `ZLIB` set, as
  v110daily and v110implicit did): Prob Sim's icons and tabs, Distribution's, Memory's and Equation's icons,
  Spreadsheet's and Recursion's tabs, 17,294 B less.
  * On cgemu, with both real calculator builds through the real OS and loader, those apps' first screens are pixel
    for pixel main's (`docs/shots/v110learn/emu-zlib.png`, 9 screens, all "same as main").
  * **Cost:** every packed picture is unpacked once at a cold start (never at power-on, which resumes in RAM). The
    seven inflate 170,976 B. Scaled from v110daily's measured 20 ms for HOME's 129,536 B, that is **about 26 ms more
    at a cold start**. The sim does not unpack (it reads the PNGs), so this is an estimate: a DEVICE-TODO line.
* Static RAM (.data+.bss, gcc-nm of the calculator ELF against main's): **+707 B**. 640 B of it is the page's 160
  formula pointers; the rest is the circle's angle, the menu's scroll and the search's score arrays (+30 B for 5 rows).
  The pages' formulae themselves are built on the heap when a page opens and freed when it closes. The giac build:
  CGOS-giac.g3a 5,177,088 B; v1giactest (52/52) and v1hwtest (69/69) pass.
* **Merge with v110search** (not on main yet): it adds the same `xq_solve_only` to x_eqx.c/.h, byte for byte
  (mine is a copy, so both sides add identical lines). Expect conflicts in:
  * `database.c`: v110search adds `db_preset` above `db_run` and changes `db_run`'s start; mine changes
    `draw_menu` (4 rows, scrolling) and `my_files_row`'s arguments, and adds row 3 in `db_run`. Keep both.
  * `catalog.c`: both add to the enum and the pick dispatcher; my five rows are at the end of `screens[]`.
    v110search's HOME index reads `screens[]` (and its typo scan reads their keys; the `|` in mine is not a word
    character), so my rows are in its index with no more work.
  * `opt1_*.txt`: take the union, then run opt1test as below.
* **Merge with v110daily / v110implicit's ZLIB line**: main already has v110implicit's set; mine adds seven names to
  it. On a conflict take the union and run `python3 tools/mkpacked.py`, then take `opt1_packed.txt`'s lines for the
  changed images from opt1test.

## 1. Where it lives, and why

* **Database > Formulae** (a 4th row, + on only). Casio's Database is where the calculator already keeps reference
  material to read, not to work out (the Periodic Table, the Physical Constants). A student looking for "the formula
  sheet" looks there first, and the screen style is already Casio's (the Physical Constants' list and its lit rows).
  * It is the 4th row, after My files, so the keys to the existing rows don't move (HOME SQRT DOWN DOWN is My files in
    suites and in hands). Database's menu now scrolls, with Casio's scrollbar; its lit bar stops at the scrollbar as in
    Casio's own lists.
  * The Formulae list: **A-level: Booklet, A-level: Must Know, GCSE: Formulae, Unit Circle, Exact Values**.
* **HOME search** and Calculate's SHIFT CATALOG: FORMULA / FORMULAE / BOOKLET → Formulae; MUST KNOW / MEMORISE →
  Must Know; GCSE → GCSE Formulae; UNIT CIRCLE / CAST → Unit Circle; EXACT VALUES → Exact Values (see §6 for the words
  they deliberately do not answer).
* **Help** (SHIFT TOOLS): a "Database" part with one line: "Formulae: AQA's formulae booklet, what you must learn by
  heart, the GCSE sheet, a unit circle and the exact values. OK on a row with an arrow opens the screen that works it
  out."
* **No Settings row**: the only choice is Degree or Radian. The circle and the table open in Calculate's angle unit
  and TOOLS switches it (a Casio check list: Degree, Radian, Exact Values). The welcome tour is unchanged: the help
  line and search cover discovery, and the tour's pages are the first-run screens everyone sees.

## 2. The formula pages

* **What was wrong:** nothing on the calculator showed AQA's formulae. A student who forgot a formula the booklet
  gives, or one they must know, had no way to look it up.
* **What changed:** `src/dblearn.c`, three pages laid out with Casio's fonts and natural display:
  * Each page is a list of rows under blue section headings (Casio's menu font), formulae in the small natural-display
    font (fractions, roots, powers, |x|, log_a, ∫ with limits), long ones split at a sensible place into a note row and
    a formula row so nothing is cut.
  * UP/DOWN move the lit row (and wrap), LEFT/RIGHT jump a section, BACK returns to the list, HOME goes HOME.
  * Two-column tables (f(x) / f'(x), function / integral) keep AQA's two columns.
  * A row with an arrow (Casio's chevron) opens, with OK or EXE, the existing screen that works that formula out;
    BACK there returns to the same row. That is how "each formula can be sent into Calculate / Solve a Question":
    the screen that takes the question's numbers, rather than typing the formula itself (NORTH-STAR rules 2 and 6).

### What each page holds, line by line against AQA (page numbers)

**A-level: Booklet**: AQA "Formulae for A-level Mathematics, AS (7356) and A-level (7357)", version 2.0, issued
June 2025 (`~/dev/cg100/papers/aqa/7356-7357-formulae-and-statistics-tables.pdf`; its PDF title says "Formulae and
Statistics Tables", but the current issue has no statistical tables: pages 4-6 are formulae only).
* p4: Binomial expansion ((a+b)ⁿ, nCr = n!/(r!(n−r)!), (1+x)ⁿ for |x|<1); Arithmetic series (Sₙ both forms);
  Geometric series (Sₙ, S∞ for |r|<1); Trigonometry: small angles (sin θ≈θ, cos θ≈1−θ²/2, tan θ≈θ, radians);
  Trigonometric identities (sin(A±B), cos(A±B), tan(A±B) with A±B≠(k+½)π).
* p5: Differentiation (tan x, cosec x, sec x, cot x, f(x)/g(x)); Differentiation from first principles; Integration
  (by parts, f'(x)/f(x), tan x, cot x); Numerical solution of equations (Newton-Raphson); Numerical integration
  (the trapezium rule, h=(b−a)/n).
* p6: Mechanics, constant acceleration (the five suvat equations; "The first four hold for vectors too" for AQA's
  vector column); Probability (P(A∪B), P(A∩B)); Standard deviation (both forms); Discrete distributions (Binomial
  B(n, p): P(X=x), mean np, variance np(1−p)); Sampling distributions ((x̄−μ)/(σ/√n) ~ N(0, 1)).

**A-level: Must Know**: AQA 7357 specification version 1.3 (31 January 2018), Appendix B "Mathematical formulae and
identities", the ones students must know without being given (`aqa-7357-sp-2017.pdf`). The booklet's own formulae
are not repeated (the double-angle and compound-angle identities: the booklet gives compound angles, the spec asks for
double angles, so double angles are here).
* p45: Quadratic equations (roots); Laws of indices (3); Laws of logarithms (4, a>0 and x>0); Coordinate geometry
  (line through (x₁, y₁), perpendicular when m₁m₂=−1); Sequences (general terms of AP and GP).
* p46: Trigonometry ("In the triangle ABC": sine rule, cosine rule, area ½ab sin C; cos²A+sin²A≡1; sec²A≡1+tan²A;
  cosec²A≡1+cot²A; sin 2A; cos 2A; tan 2A); Mensuration (circle C and A, Pythagoras, trapezium with its sides, prism,
  sector arc and area in radians).
* p46-47: Differentiation (xⁿ, sin kx, cos kx, eᵏˣ, ln x, sum, product, chain); Integration (xⁿ, cos kx, sin kx,
  eᵏˣ, 1/x, sum, chain reversed); Area under a curve (y≥0); Vectors (|xi+yj+zk|).
* p48: Mechanics (Weight=mass×g, Friction F≤μR, Newton's second law F=ma, variable acceleration v=dr/dt, a=dv/dt=d²r/dt²,
  r=∫v dt, v=∫a dt); Statistics (the mean Σx/n = Σfx/Σf; the standard Normal variable Z=(X−μ)/σ for X~N(μ, σ²)).

**GCSE: Formulae**: AQA GCSE Mathematics 8300 Higher Tier Formulae Sheet (insert "for exams in 2027 only"; the 2026
one is the same, and AQA's news of 1 Sep 2026 says the sheets go on unchanged;
`~/dev/cg100/papers/aqa/aqa-8300h-formulae-sheet-2027.pdf`), page 2: Perimeter, area and volume (trapezium, prism,
circumference, circle area, with what a, b, h, r, d are); Quadratic formula (a≠0); Pythagoras' Theorem and
Trigonometry (a²+b²=c², sin/cos/tan A in a right-angled triangle, sine rule, cosine rule, area of a triangle);
Compound Interest (Total accrued = P(1+r/100)ⁿ and what P, r, n are); Probability (P(A or B), P(A and B)). The
Foundation sheet is the same page without the quadratic formula, the sine/cosine rules, the triangle's area and
P(A and B), so one page serves both tiers.

### Where the screen differs from AQA's print (all forced by the font or the width, none changes a formula)

* Binomial coefficients are written nC1, nC2, nCr (AQA prints the 2-row bracket and gives "= ⁿCᵣ" beside it); Casio's
  font has no 2-row bracket.
* n ∈ ℕ is "for n=1, 2, 3, …" and n ∈ ℚ is "n rational": the font has no ℕ or ℚ.
* log_a(x/y) is log_a(x÷y): a fraction inside the log-base template draws raised and broken in the small font.
* lim_{h→0} is written "lim … as h→0" (there is no under-limit template).
* AQA's vector suvat column is the line "The first four hold for vectors too" (the same equations in bold r, u, v, a).
* Integrals with limits (the trapezium rule, the area under a curve) are drawn at the big size on a row of their own:
  Casio's ∫ template has only the big size, and a small y beside a big dx looked broken. The trapezium rule's "≈" starts
  the next row (≈½h(…)): at the big size the ≈ glyph comes out small and raised (seen on cgemu, fixed, re-shot).
* AQA's long sentences are shortened to fit 384 dots ("General term of an arithmetic progression:" is
  "Arithmetic:"); the GCSE notes keep AQA's words, shortened ("Right-angled triangle ABC, c the hypotenuse:").

### The rows that open a screen (each checked by OK, then BACK to the same row)

| page | rows → screen |
|---|---|
| Booklet | binomial expansion (3) → Solve a Question: Binomial Expansion; arithmetic series → Formula Solver: Arithmetic Series; geometric (2) → Geometric Series; compound angles (4) → Trig Equation; by parts → By Parts; Newton-Raphson (2) → Equation: Newton-Raphson; trapezium rule (4) → Trapezium Rule; suvat (6) → Constant Acceleration; probability (2) → Two Events A, B; binomial distribution (3) → Binomial Distribution; sampling distribution (2) → Normal Test: Mean |
| Must Know | line, perpendicular (3) → Lines and Points; AP, GP → Arithmetic / Geometric Series; triangle rules (4) → Triangle; identities and double angles (6) → Trig Equation; sector → Arc & Sector; area under a curve (2) → Area Between; vectors → Vectors A, B, C; weight, F=ma (2) → Forces: F=ma; friction → Forces on a Slope; variable acceleration (3) → Variable Acceleration; standard Normal (2) → Normal Distribution |
| GCSE | right-angled triangle and triangle rules (6) → Triangle; probability (2) → Two Events A, B |

Rows with nothing to work out (laws of indices and logs, the derivative and integral tables, definitions) have no
arrow and OK does nothing there.

## 3. The unit circle

* **What was wrong:** nothing showed sin, cos and tan on the unit circle, or the angles that share a value (the step
  students lose marks on in "solve for 0≤θ<360°").
* **What changed** (Database > Formulae > Unit Circle):
  * The circle with its axes and the CAST letters (the angle's quadrant lit), the radius to P, **cos in blue along the
    x axis, sin in red up to P, tan in green on the tangent at (1, 0)** (Casio's graph colours), OP carried on in grey
    to the tangent, and the angle's arc.
  * Under it the angle in both units, exact (θ=30°=π/6, or θ=π/6=30° in Radian).
  * On the right, for sin θ, cos θ, tan θ: the **exact value** (½, √3/2, −√2/2, √3, undefined at 90° and 270°) and
    **every angle in 0≤θ<360° (or 0≤θ<2π) with that value**, then what the quadrant means ("S: only sin is +").
  * At an angle that is not a multiple of 30° or 45°, the values are to 4 decimal places after "≈" (sin θ≈0.5446),
    and the same-value angles go under them when they don't fit beside.
  * Keys: LEFT/RIGHT go to the next special angle (0, 30, 45, 60, 90, … all 16 round the circle), UP/DOWN move 1°,
    a digit asks for an angle (Casio's number box; an expression is worked out), TOOLS: Degree, Radian, Exact Values.
* **How it was checked:** v110learntest §3: every 15° from 0° to 345°, 33.5°, and 7 angles in Radian. Each sin, cos and
  tan value drawn is evaluated (√, fractions, π) and compared with Python's (exact to 1e−9 at special angles, 4 places
  elsewhere); "=" at exact values and "≈" elsewhere; undefined tan at 90° and 270°; the same-value angles equal the set
  Python finds in one turn; the quadrant line. LEFT, RIGHT (16 RIGHTs come back round), UP, DOWN, a typed angle, TOOLS'
  rows, and opening in Radian when Calculate is.

## 4. The exact values table

* Database > Formulae > Exact Values (also TOOLS > Exact Values on the circle): sin, cos, tan of 0°, 30°, 45°, 60°,
  90° (0, π/6, π/4, π/3, π/2 with TOOLS > Radian), exact, tan 90° "undefined".
* Checked: v110learntest §4, both headers and all 15 values against Python's.

## 5. Seamless

* **Casio's look, keys and words:** the list is drawn like the Physical Constants' list, the pages use Casio's menu
  font and natural display, the popups and the number box are Casio's (popup_list, gt_ask_number), the chevron is
  Database's own. No new Settings row.
* **+ off is the OS:** with SIM_VANILLA=1 Database has its three Casio rows and no Formulae; main's and this build's
  Database screens are pixel for pixel the same (v110learntest §6: 4 frames from main's simulator).
* **Light theme screens the job doesn't touch stay identical:** with + on, the Periodic Table, the Physical Constants
  (categories and a list) and My files are pixel for pixel main's (4 frames from main's simulator). The one + on screen
  that changes is Database's own menu (a 4th row and the scrollbar).
* **Daily screens:** HOME, the power-off effect (frames 0, 30, 60, off), ON's first frame and HOME after it are pixel
  for pixel main's (`docs/shots/v110learn/daily.png`, all "same as main").
* **Every theme and Full Screen:** the menu, list, three pages, circle, table and TOOLS in Dark, OLED, Full Screen and
  Full Screen Dark, SIM_THEMECHECK clean (§7); Casio Unlocked and Midnight in `themes.png`.
* **Lowercase Letters on:** the formulae keep their capitals (A, B, C, X), as AQA prints them.
* **No lag** (SIM_COST, key to finished frame): opening a page 1.8 M instructions, DOWN on a page ≈1.0 M, LEFT/RIGHT on
  the circle ≈1.2 M, the table ≈1.1 M (bounds 3 M, 2 M, 2 M, 2.5 M in the suite). Casio's own list screens cost about
  the same.

## 6. Search: found by its own words, and nothing else moves

* **What was wrong (found on the way):** my first rows ("Formulae", "Exact Values" with keys like values, surd, sheet)
  were scored like other screens: a label starting with the typed word scores 0, and screens are listed before
  commands. opt1test's novice corpus caught it: 7 recorded novice sequences ended on a different screen, because the
  new row went to the top for VALUES, SURD, ITERATIVE FORMULA, FIND F, so EXE opened it instead of the tool the novice
  reached on main (NORTH-STAR rule 1 at its worst).
* **What changed** (`catalog.c`): the five rows are at the end of `screens[]` (no other id moves), have their own
  kind (SC_LEARN), and are found **only by their keys**: every word of the query must be one of them, and one must be
  a lead word (the keys before the `|`: FORMULA/FORMULAE/FORMULAS/BOOKLET, MUST/LEARN/MEMORISE/REMEMBER, GCSE,
  UNIT/CAST, VALUES/VALUE). They are listed **after each level's commands and "where it is" rows**, and never cut the
  list to whole matches.
  * So EXACT alone lists main's list unchanged (solve(), trigexact(), Binomial Distribution, Exact ln and e): EXACT is
    not a lead word, and EXACT VALUES puts Exact Values first.
  * VALUES lists main's four rows (meanval(), rmsval(), Abs(), Range) in main's order, then Exact Values 5th.
    CIRCLE, SURD and ITERATIVE FORMULA list none of the five.
  * The first try put the rows at the end of the whole list. That buried Unit Circle 7th and Exact Values 8th for their
    own words. The second try (with the "where it is" rows) put Exact Values 3rd for EXACT, which broke searchtest's
    "Nov20 Q18(a) EXACT: Binomial Distribution third". The final placement passes both.
  * "Table of values", "exact table" and "value table" list none of the five, because "values", "value", "exact", "of"
    are search stop words when other words are typed, leaving TABLE (Graph&Table's word) alone. I left it like that.
* **How it was checked:**
  * opt1test's 63 search runs (1,500 words and questions typed letter by letter): every list is main's with the new
    ids taken out (a script, list by list against main's simulator).
  * opt1test's novice sequences: 3 corpus lines changed, each looked at against main's simulator. nov5/q12b#0 and #1:
    3 middle frames (keys 13-15, the popup while VALU/VALUE/VALUES is typed has Exact Values as a 5th row); the final
    screen is main's. nov1/q16a#2 ends on its search popup with VALUES typed and no EXE: main's four rows, the same row
    lit, and Exact Values below them. 4 of the 63 search-run hashes changed; with the five new ids taken out, every
    list is main's.
  * searchtest 692/692 (Nov20 Q18(a) EXACT keeps Binomial Distribution third), homesearchtest 47/47.
  * v110learntest §9: FORMULA, FORMULAE BOOKLET, UNIT CIRCLE, EXACT VALUES, GCSE, MUST KNOW and CAST find and open
    their screen; VALUES keeps main's four rows first; CIRCLE, SURD and ITERATIVE FORMULA list none of them; + off
    lists none.

## Tests

* **New: `tests/v110learntest.py`, 121/121, in baseline.txt (run.sh runs every suite listed there).** Main's simulator has none of it. It covers:
  * the three pages scrolled end to end, every text and formula against `tests/v110learn_pages.txt` (read against
    AQA as above) and 28 hand checks of AQA's formulae, each with its page;
  * every row of the three pages pressed: 30 + 27 + 8 rows open the pinned screen, and BACK comes back to the same row;
  * 32 unit circle angles, the keys and TOOLS; the exact table in both units; Lowercase Letters;
  * 8 frames recorded with main's simulator (`tests/v110learn_frames/`): + off Database (3) and Constants, and + on
    Periodic Table, Constants (2) and My files;
  * 4 theme / Full Screen runs of 8 screens with the theme check; 4 speed bounds;
  * search (8 queries and their EXE, 4 that must not list, + off), Help's line;
  * **the novice from HOME:** SQRT (Database), DOWN×3 OK (Formulae), Unit Circle, 150 EXE: sin ½, "S: only sin is +";
    a formula row opened then HOME is HOME; Must Know scrolls.
* **Suites whose recorded values changed, each looked at:**
  * **v1dbtest**: 3 of CG100+'s own frames re-recorded (`v1db_ref/own/my_menu_plus.png`, `my_menu_plus_lit.png`,
    `my_back.png`): Database's + on menu now has the scrollbar (4 rows), and its lit bar stops at it. Looked at side
    by side; nothing else differs.
  * **opt1test**: 6 packed-image lines (the zlib bytes; pixels the same, cgemu above) and sheet_tabs pinned (397 checks,
    baseline 396 → 397); 4 search runs re-hashed and 3 corpus lines, as in §6.
  * **ux2test**: its "help: the commands" case now goes RIGHT×10 in Help (was ×9), because Help's new Database part
    comes before "The commands". Its frame is main's; 134/134.
* `cd cgos && tests/run.sh`: **ALL AT BASELINE**, 131 suites, on the final code (the run before the last fix had v101tlbtest stop at its time limit, exit 124, while the machine was busy; alone it passed 42/42, and it passed in the final run); with CGOS-giac.g3a, CGOS-cmtest.g3a and hwbig built for the cgemu suites,
  go on PATH).
* Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, no new warnings.

## Pictures (`docs/shots/v110learn/`, all looked at)

* `database.png`: Database + on (top, Formulae lit), the Formulae list, + off Database.
* `booklet.png`, `mustknow.png`, `gcse.png`: each page scrolled end to end.
* `circle.png`: the circle at 30°, 120°, 225°, 300°, 90°, 33° (≈), the number box, TOOLS, Radian (π/3, 7π/6, 2),
  opening in Radian; the exact table in both units.
* `opens.png`: rows and the screens they open (Binomial Expansion, Newton-Raphson, Arithmetic Series, Lines and
  Points, Two Events A, B), BACK to the same row.
* `themes.png`: Dark, OLED, Casio Unlocked, Midnight, Full Screen, Full Screen Dark.
* `found.png`: HOME search FORMULA, its EXE, UNIT CIRCLE, EXACT VALUES, EXACT (main's list), GCSE,
  Calculate's MUST KNOW, Help, + off.
* `daily.png`: power-off frames, ON's first frame and HOME, main's and this build's, all "same as main".
* `emu-zlib.png`: cgemu, the seven re-packed pictures' screens (and Statistics/Equation tabs), main's calculator build
  beside this one, all "same as main".
* `emu-formulae.png`: cgemu, this calculator build: Database, the list, the pages, a row's OK, the circle (Degree and
  Radian), the table, HOME search, HOME after a formula row.
* They are made by `tests/v110learnsheets.py OUTDIR --main MAINSIM` (the emu sheets by two short cgemu scripts on
  `tests/v101emu.py`).

## NORTH-STAR notes

* Rule 1 (start from the question's words) pulls against itself here: words a formula page would be found by
  ("values", "formula", "circle", "exact") are also words of exam questions that lead to tools. I kept the tools first
  and let the pages answer only their own words. If Sayer wants FORMULA to be found by "iterative formula" too, that is
  a choice to make knowingly: it would put the page ahead of Newton-Raphson for that question.
* Rule 7 asks for a novice critique before a new section; this one was asked for directly in the brief, so there is
  none. The pages add no new tools: every arrow opens a screen that already existed (rule 2).

## DEVICE-TODO (`~/dev/cg100/DEVICE-TODO.md`, 5 lines)

* Cold start with the seven re-packed pictures: time and look (estimate +26 ms).
* The pages on the real panel: legible small formulae, scrolling, Light/Dark/OLED/Full Screen.
* The unit circle on the panel: colours, lines, keys.
* A formula row's OK and BACK on the calculator; HOME from there.
* The giac build opens Database > Formulae and its screens.
