# REPORT-pfix2: ranges, inverses and composite functions (PAPER-1 Q9b(iii), Q12)

Branch pfix2 (from main ff5aa3d). Brief: PAPER-1 Q9b(iii) and Q12, where 8 marks were lost. Everything is for + on
unless it says otherwise. With + off (SIM_VANILLA=1), Casio's own screens are unchanged and the tests check this.

## What changed, key by key

### 1. Range (Graph&Table > graph > TOOLS > Graph Solve > Range, and the typed fnrange)
- **From and To can be left empty.** An empty field means all real x on that side. The empty row shows a grey
  "(empty: all real x)", and the TOOLS > descriptions say "(empty: all real x that way)". With both empty, the form sends
  `fnrange(f)`. With one empty, it sends `fnrange(f, -oo, b)` / `fnrange(f, a, oo)`. The typed command takes 1–3 values,
  and an empty value, ∞ or −∞ counts as no end. (Before: "fnrange needs 3 values".)
- **Open ends and asymptotes go by limits, not by sampling.** Every place f stops being defined is a node: the ends,
  the stationary points, the zeros under a root, a fraction or a log, and the poles. One-sided limits give lines such as
  "As x → 0⁺, f(x) → ∞", "As x → 1⁻, f(x) → ∞" and "As x → ∞, f(x) → 0". f is sampled between nodes and the pieces are
  merged. So 60/(x−x²) on 0 < x < 1 gives **f(x) ≥ 240**. Before, it was a "not continuous" error.
- **Result tab**, in this order:
  - "For all real x, the range is" (or "For these x, the range is");
  - the relation, e.g. f(x) ≥ 5, with "or" between pieces;
  - Set notation: {y : y ≥ 5};
  - Interval: [5, ∞), with pieces joined by ∪;
  - Least value at x = 0: f = 5 / Greatest value at … / "No upper bound" / "No least value: f never reaches 0";
  - "f is undefined at x = 0 and x = 1" and "The range is for 0 < x < 1" when the ends are not in the domain;
  - the limit lines;
  - "Undefined for x ≤ 0" for a gap in the domain, e.g. ln x.

  The comment lines are blue, as before. They are the same Working lines that TOOLS > Show Working shows.
- **Errors give the real reason** and fit the popup: "From must be less than To", "From and To: numbers, or empty",
  "f has a letter as well as x", "f is undefined in places", "f has no limit at an end: give From, To" (e.g. sin x over
  all x), "f turns where it cannot be found".
- ∞ was garbled in the menu/text font, so I drew it there (osfont.c, page 7F code 0x53, an 11×6 bitmap). Fractions in
  these text lines are shown as A/B.

### 2. Inverse (Function tab > y= row > TOOLS > Inverse, and the typed inverse)
- The Working opens with "Let Y = …" and "Make x the subject: …".
- **One-to-one f:** the answer comes with its domain, which is the range of f. inverse(√x) gives **f⁻¹(x) = x², x ≥ 0**
  and "The domain of f⁻¹ is the range of f". e^x − 1 gives [ln(1+x), x > −1].
- **Many-to-one f** (x² + 5):
  - "f is not one-to-one: f(−1) = f(1) = 6"
  - "So f has no inverse for all real x"
  - "On x ≥ 0: f⁻¹(x) = √(x − 5), x ≥ 5"
  - "On x ≤ 0: f⁻¹(x) = −√(x − 5), x ≥ 5"

  The answer is the first branch with its domain. (Before: the list ±½√(4x − 4)… with no domain.) If f turns more than
  once, it says "More than one: restrict the domain to choose".
- **New form "Inverse Function"** (Graph: picks the y= row). It has Result, Show Working and **Draw**. Draw adds a new
  y= row such as `√(x−5),[5,1000]` and draws it with the others. It is reached from the Function tab: on a y= row, TOOLS
  now lists Transformation, **Inverse** and **Composite**.
- Casio's own Graph > TOOLS > Sketch > Inverse is unchanged. I did not touch it, and a test keeps it working.

### 3. Composite (Function tab > y= row > TOOLS > Composite, and the typed compose)
- New form "Composite Function" with Outer (g): and Inner (f): picked from the graphs. The defaults are g = y2 and f = y1.
- The Result shows:
  - "Put f(x) in place of x in g:"
  - "gf(x) = g(f(x)) = √(x² + 5)"
  - "Domain: all real x" (from f's domain and where g(f(x)) is defined, worked out before simplifying, so fg(x) = x + 5
    keeps "Domain: x ≥ 0")
  - "Range: gf(x) ≥ √5", the set and interval lines, and the least value / limit lines as for Range

  It has Show Working and Draw.
- Typed: `compose(g, f)`, e.g. compose(√x, x²+5). With the wrong number of values it says "compose needs 2 values:
  compose(outer,inner)".
- Catalog search: **COMPOS, COMPOSITE, GF, FG** find compose(); **INVERSE, ONE, ONETOONE, MANY** find inverse();
  **RANGE** and **DOMAIN** find fnrange(), inverse() and compose(). You can't type the hyphen in ONE-TO-ONE in alpha
  (MINUS gives Y), so ONETOONE and MANYTOONE are keywords. Searching ONE or MANY finds it too.

### 4. Min/Max next to a vertical asymptote (Graph Solve > Minimum/Maximum Value)
- With + on, a candidate within a pixel of a vertical asymptote is skipped. To spot one, |f| near the candidate grows
  past 1000× its size a little further off; the pole is then found by golden-section search on |1/f| and rounded.
- 60/(x−x²) in the default window gives **MIN X = 1/2, Y = 240**. Before, it gave X = −1.258850098E−5, Y = −4766194.546.
- If no candidate is left, a popup says "No maximum in this window (asymptote at x = 0)". This happens for Maximum on
  60/(x−x²), and for Minimum on 1/x.
- With + off, it gives Casio's value: X = −1.258850098E−5, Y = −4766194.546 (test `q09 minimum value + off: Casio`).
  x² − 2 is unchanged with + on (X = 0, Y = −2).

## PAPER-1, before and after
The key counts include HOME + 5 to open Graph&Table and typing the function(s).

| Part | Keys after | Marks before → after | Frames (tests/pfix2_frames/) |
|---|---|---|---|
| Q9b(iii) range of 60/(x−x²), 0<x<1 | HOME 5, FRAC 6 0 DOWN x − x x² RIGHT EXE, NEXTTAB OK, TOOLS 2 9, DOWN 0 EXE 1 EXE, NEXTTAB = **23** | 0 → 2 (was "not continuous"; now f(x) ≥ 240, [240, ∞), least at x = 1/2) | q09-range-from-0-to-1-result(-down).png |
| Q12a range of f(x) = x²+5 | HOME 5, x x² + 5 EXE, NEXTTAB OK, TOOLS 2 9, NEXTTAB = **13** | 0 → 2 (From/To had to be numbers) | q12a-range-*.png |
| Q12b f⁻¹ for x²+5 | HOME 5, x x² + 5 EXE √ x RIGHT EXE, UP UP TOOLS UP UP EXE, NEXTTAB = **18** (Draw: +3) | 1 → 2 (± list; now "not one-to-one" with the reason, and the branch with domain x ≥ 5) | q12b-inverse-*.png |
| Q12c g⁻¹ for √x, and its sketch | same rows, UP TOOLS UP UP EXE, NEXTTAB = **17** (Draw: +3) | 1 → 2 (no domain; now x², x ≥ 0, drawn on x ≥ 0) | q12c-inverse-of-sqrt-x(-draw).png |
| Q12d gf(x), domain, range | same rows, UP UP TOOLS UP EXE, NEXTTAB = **17** | 0 → 2 (no tool; now √(x²+5), all real x, gf ≥ √5) | q12d-composite-*.png |

That is 8 marks back in total. The Q9 minimum (part of the same question's checking) is now X = 1/2, Y = 240:
q09-minimum-value-+-on-past-the-asymptote.png.

## Tests
- **tests/pfix2test.py (new): passed 111 of 111.**
  - 21 sim --cas cases check the Working lines word for word, including one with + off.
  - 45 key-script screens (+ on and + off) check the drawn text with SIM_TEXTLOG and compare frames
    (pfix2test_frames.txt, pfix2_frames/).
  - Added to baseline.txt as "pfix2test 111 111".
- **tests/run.sh: ALL AT BASELINE** for all 38 suites. toktest 469 → 475, uxtest 455 → 459 and ux6test 854 → 860 have
  more tests because the catalog grew; I moved their baselines up with score.py --update.
- homes4test 364/364, gt4test 109/109, gt5test 28/28, castest 3000/3000 (venv python), tooltest 340/340.
- Changed expectations, each checked:
  - tooltest_expected.txt, 3 lines:
    - inverse(e^x−1): log(1+x) → [log(1+x), x>−1]
    - inverse(x²+1): ± list → [√(x−1), x≥1]
    - fnrange(1/x,−1,1): ERR → [f≤−1, f≥1]
  - uxtest: the case `fnrange(x^(2),0)` (now valid) is replaced by `compose(x)` → "compose needs 2 values".
  - ux6test_hints.txt: the new fnrange/compose hints.
  - homes4test: 5 frames (Function tools on y= now lists Inverse and Composite; the range setup, descriptions,
    result and working screens). Its bracket check now skips the Set notation and Interval lines, which use [ and ( on
    purpose.
  - ux2_frames/help-graph.png: only the scroll thumb moved 1 pixel, because the help text grew.
- **Calculator build:** `./build.sh cgos` gives 0 errors and no warnings in the files I changed. CGOS.g3a is
  1,282,932 bytes.

## NOT VERIFIED
- **The real OS's Minimum on 60/(x−x²)** (TR emulator, CDP 9335) was not checked like for like. The emulator's
  Graph&Table window starts at x = 0, not the default window, and my first attempt typed 2/(60x−x²) after a "Delete All?"
  dialog did not appear when expected. That function gave "Not Found" on the real OS. The + off value
  (X = −1.258850098E−5) comes from the sim, whose Graph Solve code I did not change for + off: the new code is behind
  os_extras.
- **The real OS's Sketch > Inverse** was not seen in the emulator. CG100+'s copy is untouched and still runs (test
  "Casio's Sketch > Inverse kept").
- The emulator was left as found: an empty y1 on the Function tab. To get there, I deleted the rows I had typed with
  AC 1 (Delete All).
- Nothing was tried on the calculator itself.

## Left
- Trig and other periodic functions over all real x give "f has no limit at an end: give From, To" rather than
  −1 ≤ f ≤ 1. It is honest, but it is not the answer.
- There is no ℝ glyph, so the lines say "all real x" instead of x ∈ ℝ.
- Draw replaces an open end with a big number at least 100× the window (e.g. `[5,1000]`), not a true open end.
- The ∞ in the menu font is my own drawing, not Casio's bitmap.
- The inverse lines always call the function f (even for g = √x in Q12c), and composites are always gf.
- A many-to-one f that turns more than once only gets "More than one: restrict the domain to choose".

## Functions changed in shared files
- **cas_tools.c:**
  - The PG22 range section is replaced by a new one: ivl_t, rg_* (rg_run/rg_run2, rg_roots, rg_sing, rg_side,
    rg_limval, rg_end, ivl_merge), the tb_* text builder, rg_limit_line, rg_extreme_line, rg_relation, rg_result,
    rg_summary, rg_domain_line, rg_range_line and tidy_root.
  - **cas_fnrange** is rewritten (0 for an end means no end), and **cas_inverse** is rewritten and moved after it.
  - **cas_compose** is new.
  - New globals: cas_range_why, cas_range_first, cas_draw_fn/lo/hi.
- **cas.h:** the declarations above.
- **cas_cmd.c:** OP_COMPOSE (enum and name table); OP_FNRANGE takes 0–2 ends; the error reasons in cas_line_.
- **x_eqx.c:**
  - The enum gains X_INVERSE, X_COMPOSE and D_ALLX; forms[] gets the Range rows plus two new forms.
  - draw_setup_with: the grey "(empty: all real x)".
  - execute (the commands); eq_rows' neighbour work_result_lines / work_line_text / set_draw / make_draw (new).
  - run_cmd (the Result rows); result_screen (the Draw tool); enter_form, run_form and xq_gt (the new tools and the
    g = y2, f = y1 defaults).
- **x_eqx.h:** xq_draw_e.
- **gt_setup.c:** gt_func_tools (Inverse and Composite on y= rows).
- **gt_func.c:** gt_run (Draw adds the row and goes to the graph).
- **gt_graph.c:** near_asymptote (new) and gt_gsolve (Min/Max, + on only).
- **osfont.c:** run() (∞ in the menu font).
- **tools/mkcatalog.py → catalog_data.h:** compose(), and the inverse/fnrange keywords and hints.
