# REPORT-ux7: calculus in radians with + on, angle units, R Form / Transformation / Parametric defaults

Branch ux7 (from main 6d4e0d0). Brief: CRITIQUE-2 top finding + findings 1 and 2. Wrong answers first.

## What changed, key by key

### 1. Casio's numeric calculus works x in radians with + on (the Degree default no longer gives wrong numbers)
With + on and Settings > Angle = Degree (or Gradian), these now treat the variable in **radians** whenever the
expression takes sin, cos or tan (or an inverse) of something containing the variable:
- Calculate: the ∫ template, d/dx, d²/dx², Σ (typed or from CATALOG > Function Analysis; Σ with a step too).
- Graph&Table: Graph Solve > ∫dx (the LOWER/UPPER/∫dx result screen) and the Trace dy/dx readout (Settings > Derivative).
- CG100+'s CAS calculus was already radian maths; it now says so (see the note below).

When the rule changed the value, one short **blue** line says so:
- Calculate: "Calculus: x in radians" right-aligned under the result (the UX3 note row, now blue for this note).
- Graph&Table ∫dx result: "x in radians" at the right of the ∫dx row; Trace: "x in radians" left of dy/dx.
- CAS answers with trig in them or from them under Deg (integrate, diff, dsolve, intsub/intparts/intform,
  meanval/rmsval, series, paramdiff, implicit, parea, cpdf): the same line under the answer in Calculate, and as a
  blue row on the setup screens' Result tab (e.g. Equation > DE > First Order for (4−x²)y′−xy=1: y=(sin⁻¹(x/2)+2)/√(4−x²)).

How it decides "changed the value": it evaluates in radians, then once more in the setting and compares; the note only
shows when they differ (∫₀^π sin x dx is still noted; ∫₀¹ x² dx is not; sin 30 = 0.5 is untouched; ∫₀¹ sin 30 dx = 0.5
stays in degrees because the trig is not of x). + off (SIM_VANILLA=1) is Casio's rule, unchanged.

Keys (Calculate, Deg, + on): CATALOG 2 3 x SIN 4 x ) RIGHT 0 RIGHT SHIFT 7 FRAC 2 EXE — 18 keys as before.
| | before (crit2 t29-a / t30-a) | after (tests/ux7_frames/) |
|---|---|---|
| ∫₀^{π/2} x sin 4x dx, Deg | 0.09008518424 (wrong for A-level) | **−0.3926990817** + blue "Calculus: x in radians" (`int-deg.png`) |
| same, + off | 0.09008518424 | 0.09008518424 (`int-deg-vanilla.png`) — the real OS in Deg gives 0.09008518424 too |
| d/dx(sin x) at 0, Deg | 0.01745329252 | **1** + note (`ddx-deg.png`); + off 0.01745329252 (`ddx-deg-vanilla.png`), real OS 0.01745329252 |
| Graph Solve ∫dx of x sin 4x, 0 to 3.5, Deg | 0.99180219 | **−0.057732106**, "x in radians" (`graph-solve-integral-deg.png`; + off unchanged) |
| Trace dy/dx of sin x at 0, Deg | 0.0174 | **1**, "x in radians" (`trace-dy-dx-deg.png`; + off 0.0174) |

Real OS check (TR emulator, CDP 9335): set Degree, ∫₀^{π/2} x sin 4x dx = 0.09008518424, d/dx sin x|₀ = 0.01745329252
(Casio integrates in the angle unit), then put back to Radian. Its history had "+1 = 1"; a pending "Delete All?" from
emu.sh's closing AC cleared it while I worked, so I cleared my lines and retyped "+1 EXE": it is Radian with "+1 = 1"
as found.

Where: `eval.c` (ev_trig_of_var, ev_calc_rad_begin / ev_calc_rad_note, ev_calc_note; integ/deriv/sigma), `fn_solve.c`
(d²/dx², Σ with a step), `gt_graph.c` (calc_area, calc_rad_fn, trace), `calc.c` (note_blue), `cas_cmd.c` (the CAS
note), `x_eqx.c` (the Result-tab row), `sim.c` (`--eval` prints NOTE with SIM_NOTE=1). eval.c reads `os_extras`
through a weak default (false) so the host harnesses that link eval.c without apps.c keep Casio's rule.

### 2. Transformation answers angles in the angle setting
Graph&Table > y= row > TOOLS > Transformation with y1=sin x, y2=√3 sin x−3cos x+4 under Deg now gives α=60, the R form
2√3 sin(x−60), Max at 150, Min at 330, and **translation (60°, 4)** (was π/3 and (π/3, 4) under Deg). Under Rad it stays
(π/3, 4). The Result tab shows ° after α, c and the vector's first entry (`transf-default-result-end.png`); the Working
agrees (it is the same rows). sin x → sin(x+60) in Deg already gave a 60 shift; the R-form route now does too.
Answers that are functions of x (DE solutions, integrals) stay radian maths and carry the note of item 1.
Where: `cas_tools.c` transf_fn (R form in the setting's half turn, checked at a point in radians), `x_eqx.c` (deg_first).

### 3. R Form: Best fit is the default, and no form errors
- Form list: **Best fit** | R sin(x+α) | R sin(x−α) | R cos(x+α) | R cos(x−α). Best fit is the default: the form with α
  acute for these signs (R>0 first, sin first when a>0; −R when no R>0 form fits), named on the Result tab in blue:
  "Best fit: R sin(x−α)".
- A picked form with no acute α (a=√3, b=−3 as R sin(x+α), crit2 t02-e "Check each field") now answers in that form with a
  **signed α**: 2√3 sin(x−60), α=−60°, Max at 150°, Min at 330°, plus one blue line "a>0, b<0: R sin(x−α) fits". The typed
  rform( command does the same (the line is the note under the answer) instead of a Math ERROR.
- Keys (Calculate > TOOLS > R Form, a=√3, b=−3): TOOLS UP UP UP EXE, SQRT 3 RIGHT EXE, MINUS 3 EXE, NEXTTAB = 13 keys to a
  right answer. Before: the same 13 keys gave "Math ERROR — Check each field"; the student had to pick R sin(x−α) (EXE DOWN
  DOWN EXE: +3 keys, 16). crit2's count for that task: 12 → 9.
- Tested every sign of a, b (and 0) × every form (Best fit + 4) × Deg and Rad against the input at sample points:
  tests/wa1test.py rform, 170 of 170 (its checker now also accepts a signed α in (−90°, 0] for a form that does not fit,
  and requires the "fits" line there).
Where: `cas_trig.c` cas_rform (signed_alpha, cas_rform_used / cas_rform_neg), `cas_cmd.c`, `x_eqx.c` (choice list, command,
Result rows). transf_fn ignores a signed (non-fitting) R form so the Transformation Working never shows a negative α.

### 4. Transformation: From/To the right way round, Swap, and the other way tried
- Default **From: the first non-empty y= row that is not the cursor row (y1), To: the cursor row** (the new graph). With the
  cursor on y2 (crit2 t02-l/t02-o) it now answers y1 → y2 directly (`transf-default-setup.png`). With the cursor on y1 it
  takes From y2, To y1 (the cursor row is always "the graph it becomes").
- **TOOLS > Swap From/To** on the setup (TOOLS 2): one key pair instead of two popups.
- When this way is Not Found, it tries the other way and says so in blue: "y2 to y1: Not Found. The other way, y1 to y2:"
  then that answer (`transf-swapped:-the-other-way.png`). If neither way is found it still says Not Found.
- Keys (crit2 task 2, Transformation, 41 incl. opening the app and 12 DOWN to read): the hand swap (From popup, To popup,
  about 6 keys) is gone: about 35. TOOLS > Swap was picked over a Swap row because a row would be one more field to step past
  on every run of the form.
Where: `x_eqx.c` (xq_gt defaults, run_cmd retry, TOOLS item).

### 5. Parametric: Cartesian by powers, dy/dx At T=
- Cartesian (Param row > TOOLS > Cartesian) now eliminates T:
  - by powers when x−a and y−c are multiples of powers of T: x=2+T³, y=T²−1 → **(x−2)²=(y+1)³** (AQA 7357/2 SQP Q3b;
    crit2 t23-i "Can't work this out exactly"); Working: "Powers of t: T³=x−2", "and T²=y+1", "Powers 2 and 3: both are T^6";
  - by T from y when y is linear and x is not (x=T², y=2T → x=y²/4: the whole curve; before it gave y=2√x, only half);
  - by T from x when x is linear (as before), sin²+cos²=1 for trig pairs (as before);
  - when none works it says which it tried: "Tried t from x or y, powers of t and sin²+cos²=1; none works" (or, for a trig
    pair not of the form a+b cos t, c+d sin t: "Tried sin²+cos²=1; x and y must be …").
- dy/dx gets an optional **At T=** row: empty gives dy/dx=2/(3t) as before; At T=−2 adds "At T=-2", dy/dx=−1/3 and
  Point (−6, 3) (`param-dydx-at-T=-2.png`, `…-point.png`). Keys: +5 (DOWN DOWN (−) 2 EXE) instead of working it out by hand.
- Cartesian keys unchanged (25), now with the answer.
Where: `cas_tools.c` cas_pcart (+ cas_pcart_why), `cas_cmd.c`, `x_eqx.c` (X_PDIFF row and result).

## Tests
- **tests/ux7test.py (new, 109 of 109)**: sim --eval with SIM_NOTE (∫, d/dx, d²/dx², Σ, Σ with step, plain trig, trig of a
  number, no trig) in Deg / Rad / Gra, + on and + off; sim --cas (Transformation Deg/Rad incl. sin(x+60); R Form best fit,
  signed α for both signs and units; pcart powers / y linear / x linear / trig / failure reason; CAS radian note on integrate,
  intparts, dsolve, and none in Rad or without trig); 30 key scripts with the words drawn (SIM_TEXTLOG) and frame hashes
  (ux7test_frames.txt, PNGs in tests/ux7_frames/): Calculate ∫ and d/dx (+ on / + off / Rad), sin 30, R Form default and
  picked form (Deg, Rad), Transformation default setup / result / end (Deg, Rad), TOOLS Swap, the other way, Param Cartesian
  result and Working, dy/dx setup / At T=−2 / point / no T, Equation DE First Order (Deg note, Rad none), Trace dy/dx and
  Graph Solve ∫dx (Deg, + off, Rad). Added to baseline.txt.
- wa1test 614 of 614 (was 603: + 11 new Transformation cases, R-form transformations in both units and sin(x+60) in Deg;
  ck_transf reads shifts in degrees under Deg; ck_rform accepts the signed α as above), rformtest 8/8, homes4test 364/364,
  homes3test 335/335, gt5test 28/28, calctest 1858/2015 (= baseline), evaltest 20067/20076 (= baseline).
- **tests/run.sh: ALL AT BASELINE** (every suite; wa1test and ux7test raised with score.py --update).
- Calculator: `./build.sh cgos` 0 errors, 0 warnings shown; CGOS.g3a 1,255,272 bytes.

### Frames that changed, and why (homes4test, 9 of 364, updated with --update)
- r form setup, descriptions, choice: the Form row/list now starts with "Best fit" (item 3); the hint says "(Best fit: α acute)".
- r form R sin(x+a), … FORMAT, … FORMAT down: that script leaves Form at its default, now Best fit: the answer is the same
  5 sin(x+53.13°) with one more blue row "Best fit: R sin(x+α)".
- r form working: its first row lists the fields, now "Form: Best fit".
- cartesian result, cartesian working: x=T², y=2T now gives x=y²/4 (T from the linear y) instead of y=2√x (item 5; the old
  answer was only the upper half of the curve).
- Kept: "r form R cos(x-a)" now presses one more DOWN (Best fit is row 1): same frame hash as before. The Transformation
  scripts now put the cursor on y2 (UP instead of UP UP): their four frames have the **same hashes as before**, which shows
  the new default with the cursor on the new graph is the old From y1 / To y2 screen. "HOME from Transformation" compares
  with UP HOME accordingly.
No other suite's frames changed.

## NOT VERIFIED
- The calculator itself: not touched (built only, as the brief says). The weak `os_extras` default in eval.c links on
  sh-elf in the build, but runtime on the calc is untested.
- The real OS was checked only for Deg ∫ and d/dx in Calculate (+ off = Casio). Graph Solve ∫dx and Trace dy/dx in Deg on
  the real OS were not checked there (the simulator's + off frames keep the old code path).
- Gradian: the radian rule and note apply; Transformation/R Form show no unit mark in Gradian (as R Form before).

## Left
- **Graph&Table under Deg draws the graph in degrees** (as Casio) while ∫dx / dy/dx are now radian: ∫dx of x sin 4x shades
  the degree curve but reports the radian area, with "x in radians" beside it. Coherent picture would need the plotted
  curve in radians too (changes Casio's Graph for trig in Deg); a Sayer call.
- The Table's y′ column (Settings > Derivative) still follows the angle setting (no room for a note per column); Graph
  Solve Max/Min/root use the plotted (degree) curve, as they should for the picture.
- Σ's note says "x in radians" even when the variable is another letter (Σ sin K).
- FMin/FMax, Solve/SolveN: not calculus, unchanged (they follow the setting, as Casio).
- Transformation's result headline is still cut ("Stretch (y), Transla…") and the translation needs 12 DOWN: ux9.
- Param: the Type header still says y= after picking Param (crit2 smaller finding), not in this brief.
- FORMAT on Casio's ∫ still gives no exact form.
