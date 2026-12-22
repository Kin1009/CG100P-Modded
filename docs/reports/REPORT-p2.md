# P2: shared variables, persistence and the VARIABLE menu

Branch p2. 29 Nov 2026. Not pushed. USB and the calculator were not touched.

## Done, and checked against the real OS

- **The VARIABLE menu** (src/varmenu.c). Calculate/tab0/variable went from **27/142 to 142/142** exact.
  - Twelve screens with filled variables, taken from the emulator, also match pixel for pixel inside the popup.
    They are in tests/varref/ and vartest.py checks them.
  - **Alpha values:** at most 10 characters, cut rather than rounded. From 10^6 up and below 10^-2 the value uses the
    small ×10 form, with 6 figures (5 for a two-digit exponent).
  - **List, matrix and vector elements:** at most 6 characters, with the small ᴇ exponent.
  - **Rows** that are too wide are cut and end in ⋯.
  - **Functions** are written in the OS's line form: `(x+1)⌟2`, `-(1⌟x)`, `x^(3)`, `x²`, `√(x)`.
  - **Keys** (measured on the emulator): UP/DOWN wrap. Option keys are 1-9, 0, A-L without ALPHA, and M-S after ALPHA.
    BACK or LEFT returns to the five kinds with the same kind lit. AC closes the menu. RIGHT does nothing in a submenu.
    The menu reopens at Alpha.
  - The `varmenu_run(cursor, draw_behind)` signature is unchanged. The VARIABLE popup frames from the other apps look the
    same as Calculate's, so no per-app option is needed.
- **One store** (src/vars.c, vars.h):
  - Alpha A-Z, r, θ, Ans and x (accessors over eval.c's arrays).
  - List 1-26 in files 1-6 plus List Ans, each with a SUB name.
  - Vct and Mat A-Z plus Ans.
  - y1-y20 function memories. Each record holds exactly what a Graph&Table row holds: type, rel, style, colour,
    selected, e and e2.
  - Memory is malloc'd only for variables that hold something. Limits are 999 list elements and 999×999 matrices.
- **Persistence:** one file, CG100P.VAR, with a version number, Adler-32 checksum and tagged records of fixed layout.
  Unknown tags are skipped, so a later version can add records. The file loads at the top of main.c's loop and is written
  only if its contents changed, each time an app is left. Loads and saves both close and reopen the USB link.
  - Tested in the simulator only (SIM_STORE): save and reload, every record kind surviving two load/save cycles, and
    truncated, bad-checksum, noise, bad-record and 150 mangled files, with no crash.
  - AddressSanitizer and UndefinedBehaviorSanitizer found nothing in vartest or in a one-off 60-case fuzz with extreme values.

## Scores (cgos/tests/run.sh)

| suite | before | after |
|---|---|---|
| calctest | 1236/1907 | **1351/1907** |
| vartest (new) | - | **37/37** |
| simtest | 263/273 | 263/273 |
| disttest | 226/226 | 226/226 |
| gttest2 | 348/453 | 348/453 |
| eqtest | 239/239 | 239/239 |
| stattest | 486/488 | 486/488 |
| evaltest | 20057/20066 | 20057/20066 |

CGOS.g3a: **531,032 bytes before, 541,732 after (+10,700)**. The calculator build succeeds. As object code, vars.c is
about 6.8 KB of text and varmenu.c about 4.8 KB (about 1 KB of that is the F-S badge bitmaps).

## NOT VERIFIED

- The persistence code on the calculator itself (file calls and the USB stop/start).
- How the Alpha list shows a complex value (written here as a+bi).
- Function rows of type r=, Xt/Yt, X= and inequalities: their names (r1, Xt1, X1) are taken from Graph&Table's row labels.
  A parametric row shows only Xt. What these rows insert is also unchecked.
- Line forms for Abs, log with a base, x-th root, ∫, Σ, d/dx and mixed fractions.
- The exact width at which a row is cut: it is fixed by one measured long row.
- Vectors or matrices with several rows other than the measured 2×2.
- Whether a list row shows its SUB name (assumed not).
- TOOLS inside a submenu (it closes the menu here).
- VARIABLE from apps other than Calculate: none of them calls it yet.
- The Python app's empty Variable popup (Python is not built).

## Known differences

- **DEL on an inserted name:** the OS removes `List `, `Mat ` or `Vct ` as one token. Here they are plain characters
  (they draw identically), so DEL removes one letter at a time. The fix is TOK_LIST, TOK_MAT and TOK_VCT in math2d.h/.c,
  which this package does not own.
- **Evaluating names:** `y1`, `List 1`, `Mat A` and `Vct A` still give an error. They need the list and vector/matrix
  evaluator packages, and m2_to_ascii needs to map the italic y (E6F1).
- **Calculate's Vector and Matrix tabs** still show `:None` (calc.c).
- **When changes are saved:** only when an app is left. Anything changed since then is lost if the add-in dies inside an app.
- **Not stored:** a symbolic Ans (the last numeric Ans is kept) and Calculate's history.
- **File portability:** the file uses the machine's own byte order, so simulator and calculator files are not interchangeable.

## Shared-file lines added

- src/main.c (2 lines): `#include "vars.h"`, and `vars_save_if_dirty();` as the **first** line of the while loop. It has
  to come first: that call loads the file before any app reads a variable. Placed after `run()`, the first load would
  overwrite whatever the first app had set. System's GO_QUIT leaves without a further save; System changes no variables.
- sim/sim.c: `#include "vars.h"`, new file_read_part and file_write_part stubs, and the final loop now calls
  `vars_save_if_dirty()` as main.c does.
- tests/README.md (2 lines about vartest) and tests/baseline.txt (calctest raised, vartest added).
- popup.c and math2d.c are unchanged. varmenu.c draws its own rows with popup_draw, popup_row and popup_badge, and
  carries badges F-S itself.

## What the other apps should change to use the store

Line numbers are as of this branch's base (46fd5e5). Include "vars.h" in each file.
A vars_list_data() pointer is **invalid after any resize**. The store notices changes by checksum, so vars_touch() does
nothing today; still call it after writing through a pointer.

**stat.c**
- 48-49: delete `lists` and `len`.
- Reads (355-356, 368-370, 406, 1022-1028, 2165-2224): use `vars_list_len(l)` and `vars_list_get(l, i)`.
- 419-420 (enter_cell): `vars_list_set(lcol, lrow - 1, v)`.
- 432-436 (delete one value): memmove on `vars_list_data(lcol)`, then `vars_list_resize(lcol, n - 1)`.
- 441-448 (sort): sort `vars_list_data(lcol)` in place.
- 527 and 530-533 (delete one list / all lists): `vars_list_resize(l, 0)`.
- 537-540 (insert): resize to n + 1, then shift.
- 341 (SUB row): show and edit it with `vars_list_sub` and `vars_set_list_sub`.
- LROWS (line 39, SM_MAX = 200): the store allows up to 999. Clamp when gathering for statistics, or raise SM_MAX.
- 2178-2182 and 2220: replace the stub variable_menu() with `varmenu_run(&c, draw_list)` inside enter_cell's input loop.

**gt_table.c**
- 144-146: delete `lists` and `list_len`.
- 152-154: `gt_ntx = min(vars_list_len(tlist), NTABLE)`, then copy from `vars_list_data(tlist)`. The clamp matters:
  lists can be longer than NTABLE (400).
- 256-258 (Store List): build the column in a temporary buffer, then `vars_list_store(l, buf, gt_ntx)`.

**gt_func.c** (gt_fn can stay as the working copy)
- At the start of gt_run: fill gt_fn from `vars_fn_attr(i)` and `vars_fn_expr(i, 0 or 1)` (the caller owns these copies).
  Set gt_nfn to the last used index + 1 and give gaps empty expressions.
- Wherever gt_run returns: for all 20 rows call `vars_set_fn(i, (vars_fnattr_t){type, rel, style, colour, on}, e, e2)`,
  and `vars_clear_fn(i)` for i >= gt_nfn. The values match func_t's, and VF_* equals GT_*.
- 187-193 (fn_delete) shifts the rows up; the write-back above covers it.
- 283-289: replace the stub popup. Call `varmenu_run(&c, …)` in edit_row's key loop (about line 225). What VARIABLE does
  on the list while not editing a row was not checked.
- gt_graph.c:101 (gt_eval) leaves x, θ, T or Y at the last plotted value. That now persists. Casio also seemed to leave
  Y set (the emulator held Y = 19.7522035), but this was not tested.

**equation.c**
- 861-866 and 926: call `varmenu_run(&cursor, draw_editor)` on the number editor's cursor instead of the stub.

**dist.c**
- Line 1070 only lists K_VARIABLE as a key that does not start typing. Where an input has a cursor, call varmenu_run.
  No list storage was found to move.

**calc.c**
- 868 already calls varmenu_run; no change.
- 92-112 (draw_list_tab): show `vars_vct(i)` and `vars_mat(i)` dimensions instead of `:None`. On the OS it reads
  `:   2×   2`.

**solver.c** already uses eval.c's variables, which are the store.

## What happened on the shared emulator

- I **accidentally ran Delete All on Graph&Table's functions**: a "Delete All?" dialog was still open from my previous
  call and my next keys confirmed it. I re-entered y1=x²−2x−3, y2=sin(x) and y3=2x+1. The colours and the VARIABLE >
  Function rows match what was there before. Line style and selection looked the same on the Function tab. My own test
  functions y4-y6 went in the same deletion.
- I removed my test data: Delete All on the Matrix and Vector tabs, and Alpha A-L set to 0. A-L's values before I started
  were not recorded. I left Y (19.7522035) alone, as I never stored to it.
- Graph&Table's View Window reads x −1.71875 to 15.46875. I typed no value there, but some of my arrow keys may have hit
  its graph screen and moved the view. I did not reset it because the earlier values are unknown.
- Calculate's history may still hold my test lines.

## Left to do

Everything under "What the other apps should change", the three name tokens, and evaluating y1, List, Mat and Vct.
