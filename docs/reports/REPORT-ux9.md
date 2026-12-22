# REPORT-ux9: results a student can read, rows they could not find (CRITIQUE-2 findings 4 and 5)

Branch ux9 from main 3b7f047. Sim, suites and the calculator build only; no calculator, USB, emulator or main touched.

## 1. The Result tab: one layout function (x_eqx.c `result_layout()` + `draw_result()`)

mech1 and proof1 build on this, so here is how it works. A form's run_cmd/execute still fills `rows[]`
(`add_row`, `add_text`, `add_value`, `eq_rows`, as before). Each row_t is a label (Casio codes), an exact and a
decimal expression (or none: a line of text), blue (a note) or not, a unit, and (new) `wrap`.
`result_layout()` turns the rows into screen lines on every redraw (so FORMAT re-lays them out):

- **Headline** = rows 0..head-1. `res_head` sets it (a form calls `res_head = n` after adding its answer rows);
  if a form doesn't, it is any leading blue caption ("Every root in 0<=x<=2pi:") then the rows up to the next
  blue note. Headline rows are drawn in the big maths font, as before. A headline row wider than the screen is
  **never cut silently**: it becomes one expression (label, value, unit) that LEFT/RIGHT scroll 24 px at a time,
  with Calculate's blue marks (the list-row marker bits from calc.c) at the left and the right edge, cut whole
  characters only, as Calculate's history does. A headline sentence (`wrap`, or text wider than the screen) is
  wrapped in the Working viewer's font instead. A dotted rule in the headline's last pixel row (no height added)
  when more follows.
- **Everything after the headline** (explanation, steps, the other values) is set as the Working viewer sets it:
  menu-font text, small maths font, wrapped at ", " then before + - = then spaces, the next line indented, notes
  in blue. A label ending in a letter gets a space before its value ("when x=150", was "whenx=150").
- UP/DOWN move one screen line; the scrollbar counts screen lines.
- The Working viewer is unchanged: calc.c now exports its own line functions (new `src/working.h`:
  `wv_wrap`, `wv_line_h`, `wv_line_w`, `wv_draw_at`, `wv_scroll_mark`). In the Result tab its text keeps Casio's
  minus 0x87 and plain dots (one string, "AB.AC=0"), as the rows always drew them; the Working's look is identical
  (worktest 87/87, every Working frame unchanged).

Per form:
- **Transformation**: the headline is the answer as one sentence, "Stretch parallel to the y-axis, scale factor
  2√3, then translation by the vector (60°, 4)" (from the Working's own lines; ° in Degree), then the R-form lines
  small. The "y2 to y1: Not Found. The other way" note now comes after the answer. Was "Stretch (y), Transla"
  cut at the edge, the answer the last of 13 big rows.
- **Induction / Show That / Identity Check**: "Proved" / "Shown" / "Identity" is the headline, the steps small.
- **Second Order**: y= first; if it is wider than the screen it is expanded and set out a few terms a row, each
  row starting with its sign, as Expansions sets a series (the damped SHM y=(e^-x(60 sin x+55 cos x)+10 sin 2x-
  5 cos 2x)/25 needed 21 RIGHTs; now y=, 2sin2x/5-cos2x/5, +12e^-x sin x/5, +11e^-x cos x/5). Then the auxiliary
  equation, **CF and PI** (new rows, the Working's), constants note.
- **R Form**: an angle in a headline that would not fit is given to 4 s.f. there ("√17cos(x+75.96)" in Degree),
  the full value is the α= row below (α=75.96375653°). OK still pastes the full value.
- **Simultaneous Curves**: every solution is in the headline (Solution 2 is an answer too).

## 2. Rows that were hidden

- **Equation's type list** (+ on, 11 types): the lit row's black bar (and its icon's black ground) stopped 3 px
  short of the scrollbar's column, so the thumb, which sits beside the lit first row, was invisible until one
  DOWN. Now a 4 px white gap: the scrollbar shows from the first screen. + off (3 types) is pixel-identical.
- **χ² Two-Way**: "Edit Mat A" (the current matrix's letter) is **row 1** of the Observed list, Mat A-Z below, and
  the same row is now in the **Expected** list (it was Observed only, row 27 under Mat Z). The old key sequence
  (DOWN OK UP OK from the form) still reaches it: UP from the ticked Mat A is now row 1, no wrap. + off: no Edit row
  (ux9test checks). χ² GOF takes Lists, not a matrix: nothing to change.

## 3. Forms that say what they mean

- **Binomial Expansion** has the model line **(a+bx)ⁿ** under the title, as R Form's "a sin x+b cos x" (a heading
  with a '^' is drawn in the small maths font, blue; the Missing Value message doesn't quote it).
  Checked the others: Second Order has "ay''+by'+cy=f(x)", R Form its line; Divide by (x-a)/(px+q)/(px²+qx+r) and
  New Roots kα, α+k, 1/α, α² carry the model in the title; Trig Solve, Circle, Numerical Methods, Integration,
  Maclaurin, Series Sum, Induction ask for the function itself. Not added: Factor Theorem ("a=" with f(x) shown;
  its description says "(x-a)"), Newton-Raphson / Fixed-Point (the formula would cost a row on a 6-row screen).
- **A fraction value gets the row height it needs**: a field whose value in the small font is taller than 24 px
  (n=½, For T from=-¼, a fraction f(x)) gets that height (label centred, lit bar the full height); every other row
  stays 24 (x³ in a field fits as before). Scrolling uses the real row positions.
- **Moments**: W₁ and d₁ start as 0 like W₂ and d₂ (Input Descriptions: "a load on the beam; 0 if there is none").

## 4. Tidier forms (item 5)

- In every setup form's Result (`cas_show_tidy`): e to a power with a letter in it stays on top:
  **e^(−x)(A cos x+B sin x)**, N=Ae^(−T/20) (was (A cos x+B sin x)/eˣ, A/e^(T/20)); under a root a positive term
  leads: **−√(4−x²)+c** (By Substitution, x/√(4−x²)).
- Everywhere cas_show writes a number with i (Calculate's a+bi solve, zⁿ=w): the real part first,
  **{√3+i, −√3+i, −2i}** (was {i+√3, i−√3, −2i}), as Casio writes a+bi.

## Key counts (CRITIQUE-2 tasks touched; sim, same key scripts)

| Task | Before | After |
|---|---|---|
| 2 Transformation (AQA 7357/2 Jun18 Q8a) | 41 keys incl. 12 DOWN to reach the answer (last of 13 big rows); headline cut | 29: the answer is the first thing on the Result tab (11 DOWNs to the end of the R-form lines → 7) |
| 6 Second Order, damped SHM (OCR Y420 Jun22) | 27, y= cut at the right edge, LEFT/RIGHT did nothing: never readable | 27 + 2 DOWN to read all of y= (4 rows); CF and PI on the Result tab too |
| 9 χ² Two-Way (OCR Y422 Jun22 Q10) | 39; Edit Mat A only by UP from Mat A (wraps to row 27) | 39 (same keys), Edit Mat A visible as row 1; Expected can be typed the same way |
| 14 Induction Σr(r+1) | 32; proof in 13 big rows, 10 DOWN to the end | 32; "Proved" headline, steps small, 9 DOWN to the end (tall fraction lines) |
| 23 (1+x)^½ (AQA 7357/2 Jun23 Q9a) | 16; no model line; n=½ overlapped its neighbours | 16; (a+bx)ⁿ shown; the n row is tall enough |
| 7 Moments (AQA 7357/2 Jun23 Q17) | 26; W₁, d₁ "?" | 26 as typed; a question with no W₁ load needs 4 keys fewer (no 0 EXE 0 EXE) |
| R form r1t11 (√17) | headline "√17cos(x+75.96375653" cut | √17cos(x+75.96) whole, α=75.96375653° below; 0 extra keys |
| x-eq type list | scrollbar only after 1 DOWN | scrollbar on the first screen |

## Tests

- **tests/ux9test.py (new): 55/55**: 37 screens (before/ = the same keys on main 3b7f047 in
  tests/ux9_frames/before/, after/ = this build), strings drawn on the last screen (the sentence headline on the
  first Transformation screen, CF rows, Edit Mat A/B, Dimension m×n popup), "Edit Mat A" is row 1 with Mat A, Mat B
  after it, LEFT/RIGHT change a wide headline and RIGHT LEFT gives the same frame back, and the + off screens
  (type list, χ² list, Equation) are pixel-identical to main's. Added to tests/baseline.txt.
- tpl1test 141/141, homes2test 248/248, homes3test 335/335, homes4test 364/364, ux6test 864/864, stattest2
  125/150 (= baseline), **formtest 486/486** (not in baseline.txt, so run.sh doesn't run it; main gives 486/486; 21
  of its screens changed, all this job's, updated with --update: the Formula Solver popup and lists drawn over the
  Equation type list (popup, pure_list, mech_list, normal_list, further_list, *_back, form_back: the scrollbar
  gap), Moments' W₁ and d₁ at 0 (moments, moments_bottom, ux5_desc_moments(+down), ux5_desc_closed,
  ux5_hint_filled/unknown/gone_after_del, ux5_exe_on_unknown_types), the Moments Working's first line no longer
  lists "W₁=0, d₁=0" (they are now defaults, as W₂ and d₂ always were: ux5_moments_aqa_working, same W=48g/5), and
  formtest_desc.txt's W₁ line "a load on the beam; 0 if there is none").
- **tests/run.sh: ALL AT BASELINE** (44 suites). calctest 1864 of 2015 vs baseline 1858: main gives the same 1864
  (no calctest frame differs between main and ux9, checked by the replay below); baseline left as it was.
- Calculator: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: exit 0, **0 errors**, no
  warnings in any file this job touched; CGOS.g3a 1,326,980 B (puttest 20/20 uses it).

### Every frame that changed, and why (proof)

Method: the sim binary was wrapped to log every call the suites make (env + keys); each call was replayed on
main's sim (3b7f047, built from git archive) and on ux9's, and every string drawn on the old last screen
(SIM_TEXTLOG) was looked for in the new last screen's text. 1460 distinct screen calls (the suites below plus
worktest, ux8test, gt5test; --eval/--cas calls are text and their suites pass): **151 frames differ; 142 of them
draw every string the old frame drew**; I looked at before/after pairs of ~60 of them across every suite. The 9
where a string is no longer drawn, each looked at:
- ux6 chi-observed-last-row: the χ² list now starts with Edit Mat A, so UP from Mat A no longer wraps to Mat W-Z.
- homes2 angle result FORMAT, homes4 rms value FORMAT, homes3 second order with conditions FORMAT, second order
  complex roots: the headline row is wider than the screen, so its label is drawn as part of the scrolled
  expression (not a text string): "cos(Angle)=0.105409▷", "RMS value=0.7071067▷" (the old frames cut the
  decimal's last digits silently: 0.7071067812 is 12 digits), "y=0.5x+...▷"; complex roots now y=, Ae⁻ˣcos 2x,
  +Be⁻ˣsin 2x.
- homes3 second order repeated root / complex roots: "A, B: any constants" is one DOWN lower (the new CF row).
- ux7 transformation / R-form frames: "R=", "R sinα=", "R cosα=" are now below the fold because the answer
  sentence comes first (3 lines); the old "result end" (12 DOWNs) screens no longer end with the sentence: it is
  the headline. ux7test's two "result end" checks now look on the first screen (the answer is there): the only
  check changed in another suite.
- cqtest: 3 golden lines changed, all the i order: {√3+i, −√3+i, −2i}, {√2+√2i, −√2+√2i, ...}, x⁶=−64's six
  roots. SymPy's check passes (venv, --update).

Changed frames per suite (names as in each *_frames.txt), by cause:
- Result layout (headline + small body; scroll marks; DE rows): tpl1 trig result rejected 0 and 360 (+FORMAT),
  simultaneous surds FORMAT, sign change root/none, fixed point result, trapezium result; homes2 angle result FORMAT,
  angle 2D perpendicular, meet skew/parallel, triangle result, determinant result, inverse 3x3 FORMAT, divide x-a
  factor, factor yes/no; homes3 first order separable (from (0,2), general), first order linear general (+down),
  first order result tools, second order general / with conditions (+FORMAT) / complex roots / repeated root /
  letter K, two equations general / from (1,0), proportional result (+tools, K kept), solve it: general / from
  T=0, N=200 / K kept, tank result / solved from 0, forces V dV/dx / dV/dT / second order / V dV/dx solved, linked
  rates general; homes4 by substitution indefinite/definite (+FORMAT), by parts indefinite/definite, match a form
  exact, mean value (+shown equal, not equal), rms value (+FORMAT), binomial (2+3x) to the 5 / 6 terms / n=-1/2
  FORMAT / n=-1/2 down / terms 0, one term x squared, maclaurin sin 3x / up to 5, known results (ln(1+2x) down,
  root(1+x) at 0.02, estimate FORMAT), r form R sin(x+a) (+FORMAT, +FORMAT down), show that shown (+down), show
  that not equal, identity check identity / working, complex series geometric / nCr, induction proved (+down),
  induction step fails, transformation translation / stretch, range result; ux7 rform default result (+rad), rform
  R sin(x+a) result (+rad), transf default result, transf default result end (+rad), transf swapped, param dydx at
  T=-2 (+point), de first order deg / rad; pfix1 small angles result Q8, show that Q10a result (+down, +end), show
  that Q9b(i) result (+end, FORMAT), by substitution Q17a result; pfix2 q12a range result (+down), q09 range 0 to 1
  (+down), q12c inverse of sqrt x, q12d composite result (+down); pfix3 Q14 By Parts area line, By Substitution
  area line, Fixed-Point from x1, Sign Change keeps its sentence; pfix4 Q11b Simultaneous Other form, Q13b Param
  dy/dx tangent / normal, Q13c Cartesian positive root why / range line, Cartesian with no range; ux8test 11
  Induction / Binomial frames (ux8test checks text, not these frames: 114/114).
- e^(−x) on top (tidy): homes3 first order / proportional / tank / solve it results with e^(−kT) (inside the
  layout change above).
- Type list scrollbar gap (+ on): tpl1 type list Trig Solve lit / last row lit, circle popup, numerical popup
  (popups over the list); homes3 type list Differential Equation lit, DE popup.
- Fraction rows taller: pfix1 small angles setup; homes3 solve it: First Order filled in / descriptions (a
  fraction dy/dx); pfix4 Q13c Cartesian setup (For T from=-¼).
- Binomial model line: homes4 binomial setup, binomial descriptions.
- i order: ux2 ux3-complex-abi (x³=8i: {√3+i, −√3+i, −2i}).

## NOT VERIFIED

- Nothing on the real calculator or the emulator (these are + screens; the + off screens checked equal to main's
  pixel for pixel, and every vanilla suite is at baseline).
- The layout is rebuilt on every redraw (copies of each row's expression): fine in the sim, speed on the device
  not measured.
- The scroll marks reuse Calculate's list-row bits at x 2 and 361; not compared with a real-OS frame of a form
  (Casio has no such screen).
- "Edit Mat A" has no "…" (the menu font's ellipsis code not checked).
- Expected typed through its new Edit row: opening the m×n popup is tested, a whole test with a typed Expected
  matrix is not.
- √(4−x²) seen in By Substitution only; other forms that would show −x²+4 under a root not searched.

## Left

- Expression headlines wider than the screen scroll; only DE answers are split into rows. A general "wrap an
  expression at + and −" for any headline (R Form in decimals: 4.123105626cos(x+75.96▷) is not done.
- The SHM answer comes out PI terms first and e^(−x) not regrouped: the taught y=e^(−x)(11/5 cos x+12/5 sin x)+
  2/5 sin 2x−1/5 cos 2x needs the CF and PI kept apart in cas_ode, not done.
- The CF/PI rows use the Working's capital Y (CF: Y=Ae^x+Be^2x).
- Second Order's complex-roots answer is shown expanded (y=Ae⁻ˣcos 2x+Be⁻ˣsin 2x over two rows) because the
  factored e⁻ˣ(A cos 2x+B sin 2x) is a few pixels too wide for one row; the CF row keeps the factored form.
- Induction still needs 9 DOWNs to read every step (tall fraction lines); a proof viewer is proof1's.
- Model lines for Factor Theorem / Newton-Raphson / Fixed-Point not added (reasons above).
- calctest's baseline (1858) is stale: main and ux9 both give 1864.
