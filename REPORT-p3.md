# P3: shared settings and number formats (29 Nov 2026)

## Done, and pixel-exact against the real OS
- **One Settings popup** (`src/settings.c`) with every item and option, per app. Each app's main list matches its
  frames: Equation 16/16, Graph&Table 21, Statistics 19, Distribution 10, Recursion 19, Num Ineq 7,
  Spreadsheet 20, Conic 17, 3D 12, Dyna 16, Geometry 8, Financial 9, Prob Sim 4. These compare the popup's
  inside only (shown from Calculate through the host-only `SIM_SETTINGS=<SA_*>` hook). The apps do not call it yet.
- **Calculate/tab0/settings: 50/50** whole screen (main list and every sub-list).
- **Config:** CG100P.CFG version 1 (magic CG13, item count, checksum). Today's 12-byte CG12 file is still read,
  damaged files are ignored, and new items appended to `SI_*` keep old files readable.
- **`src/numfmt.c`:** Norm1/2, Fix0-9, Sci1-10, engineering symbols (the OS's own bold codes 01-0B).
- **Calculate honours:** Display (whole numbers too in Fix, Sci and Eng; Fix keeps a zero real part), Fraction
  Result a b/c, π√ Result off, r∠θ answers, Show Option Numbers off.
- **Status bar:** Deg/Gra as before, plus Fix/Sci/Norm2/"/E", a+bi, r∠θ, the a b/c icon, and no √π box when off.
  Lettering is cut from OS screens.
- Real-OS screens taken today with emu.sh are in `tests/settingsref/` (Sci, Norm2, Eng, a b/c, π√ off, numbers off).
  Every setting changed on the emulator was put back (checked: Radian, Norm1, d/c, π√ on, numbers on). I did use
  Tools > Delete All on the emulator's Calculate history.
- CG100+'s rows (Unlimited Integers, Error Reasons, Exact ln and e) stay last in Calculate's list, drawn like
  Casio's rows, and are hidden when `!os_extras`.

## Scores (before → after)
| suite | before | after |
|---|---|---|
| calctest | 1638/1907 | 1703/1907 |
| simtest | 263/273 | 265/273 |
| evaltest | 20057/20066 | 20067/20076 (10 Norm1 format cases; now reads latin-1) |
| settingstest (new) | - | 293/293 (254 screen and config checks, 39 numfmt cases) |

Other baseline suites are unchanged. formtest, bintest, trigtest, simulttest, ineqtest, tooltest, sertest, odetest,
pftest and rformtest all pass. The calculator build succeeds. **CGOS.g3a: 613,728 → 622,304 bytes (+8,576)**; most
of it is settings.o. It should come back down once the apps delete their private Settings menus and pictures
(not measured).

## Calculate/settings frames: 17/102 (was 4)
In the frames I inspected, the remaining differences are not in the display code. All the fix is outside my files:
1. **calc.c, scrolled history:** same text and results, but 1-4 px out vertically (e.g. complex-abi/up1,
   fix0/i-mul, complex-polar/i-mul). It affects frames once the history scrolls, including the screen behind
   "restored". I tried `total_height()` +2 on an empty line: no change in the score (reverted), so line heights
   need checking too.
2. **Evaluator (parser/arithmetic, off limits):** in Deg, `sin(30°)` gives 0.5 where the OS gives 1/2
   (angle-degree/sin-pi6).
3. **calc.c:** after an error popup the OS leaves a different input line from ours (the up1-up4 frames of the
   angle and Fix groups).
I did not inspect all 85 failing frames one by one.

## Shared-file lines added (please check these)
The brief only named eval.c's display half. The two popup.c hooks go beyond that: without them, "status bar
pictures for each mode" and "Show Option Numbers" cannot work.
- `popup.c`: `#include "settings.h"`; in `os_status()`: `settings_status_art(img);`
- `popup.c`: `|| !set_v[SI_OPTNUM]` in `badge()` and `badge_grey()`; in `draw()` the two `num` lines (`dx += num`)
  and `: 0 : dx` → `: num : dx` (with numbers off, text moves 24 px left, as on the OS).
- `eval.c`: display half, plus one flag `frac_flip` declared beside `force_exact` near the top. Parser and
  arithmetic are untouched. `decimal()` now calls numfmt; new `near_ratio`, `polar_part`, `polar`.
  `ev_show` mode 3 now means "the other form than Fraction Result's".
- `tests/baseline.txt`: raised scores and added the settingstest line.
- No edits to calc.c, stat.c, gt*.c, dist.c or equation.c are committed.

## API
```c
#include "settings.h"
int n; uint8_t const *items = settings_items(SA_DIST, &n);
settings_run(items, n, behind);   /* saves CG100P.CFG if anything changed */
```
Getters: `set_grid()` (0 On, 1 Off, 2 Line), `set_axes()` (0 On, 1 Off, 2 Scale), `set_label()`, `set_coord()`,
`set_deriv()`, `set_showeq()`, `set_plotcol()`, `set_sketch()`, `set_drawtype()`, `set_x10()`, `set_simplify()`,
and `set_v[SI_*]` for the rest. For Angle and Complex Mode keep using `ev_angle` / `ev_complex`.

## Lines for each app to switch (line numbers at main 8a0ad11)
An app that includes settings.h must delete its own `static settings_menu`, because the names clash.
- **dist.c:** delete `settings_menu` (961-1030) and `fraction_rows`/`format_rows` (929-947; `choose` below them only if nothing else uses it). At 1151 call
  `settings_run` with SA_DIST. Replace `axis_names` (78) with `set_label()`, `grid_mode` (80) with
  `set_grid()` and `axes_mode` (81) with `set_axes()`. Result text (ev_num_text at 177-205, 804, 826): use `nf_text`.
- **stat.c:** delete the statics at 2159-2162 and `settings_menu` (2212-2346) with its art functions. At 2562 use
  SA_STAT. Use `set_v[SI_VIEWWIN]`, `[SI_Q1Q3]`, `[SI_SUBNAME]`, `set_coord()`, `set_grid()`, `set_axes()`,
  `set_label()`, `set_showeq()`, `set_plotcol()`, `set_sketch()`. Numbers at 183-208, 1338-1340: `nf_text`.
- **equation.c:** delete 756-870 (art, display lists, `settings_menu`), keeping anything else still used in that
  range. At 982 use SA_EQUATION. Numbers at 165 and 188: `nf_text`.
- **gt_setup.c:** replace the body of `gt_setup_menu` (163-284) with `settings_run` and SA_GT. Move the
  `gt_setup_t` fields (gt.h 139-140), `gt_show_vwin` and `gt_derivative` (gt.h 45-46) to `set_v`. Table and
  trace values (gt_table.c 21, 112; gt_graph.c trace read-outs): `nf_text`. Axis tick labels stay as they are.
- **calc.c:**
  - `settings_menu` already works.
  - ×10 key (A_EXP10, line 698): choose by `set_x10()`. 2 is today's behaviour.
  - Show Equation, Grid and similar need nothing here.

## NOT VERIFIED
- The apps' sub-lists that Calculate does not have (Grid, Sketch Line, Plot Color and so on): built from the
  item table, never compared with frames. Only their main lists are verified.
- Fix, Sci and Eng rounding beyond the screens listed above. The numfmt cases state the intended rules; only some
  were seen on the OS (Fix0, Fix3, Sci3, Norm2, 15k, 12µ). Engineering symbols outside k and µ were never seen.
- Status bar: Sci1/2/4-10, "/E" with Fix or Sci, and a+bi/r∠θ in Equation.
- r∠θ in Deg and Gra, and its exact-form limits (r² with denominator up to 36, θ/π up to 12). Fix keeping a zero
  real part rests on one OS screen.
- π√ off with FORMAT stays decimal (one OS screen, for √8 only).
- Show Option Numbers off: whether number keys still pick rows (they still do here), and popup_ask's dialogs
  (badges hidden, text not moved).

## Left
- **Simplify Manual:** stored only. It needs the evaluator's arithmetic to keep unreduced fractions.
- **×10 Key:** stored only, waiting for the calc.c line above.
- **Graph settings, Background, Geometry's Grid Space:** stored. Grid Space cannot be typed yet.
- Apps switching to `settings_run` and `nf_text`.
