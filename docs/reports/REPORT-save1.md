# REPORT save1: everything a student typed is kept (2 Dec 2026)

Branch save1 (from main d85e9df). FEATURES.md live bug 8 / gap 6.

## Done

1. **App state records** in CG100P.VAR (new tags; old files still load, old builds skip them):
   - T_APP (8): one record per app, index = VA_APP_* (vars.h). Each starts with its own version byte; packed with
     vp_begin / vp_u8 / vp_u16 / vp_i32 / vp_d / vp_value / vp_expr / vp_text / vp_bytes / vp_end and read with
     vr_begin ... vr_done. An app commits what it read only when the whole record read back and every number is in
     range: a short, damaged or other-version record leaves the app at its defaults.
   - Equation: both coefficient tables (exact values kept), the tab, the lit cell, Type / Unknowns rows; a result on
     show is worked out again. Its Solver: the equation, Solve for, the lit line, Lower / Upper, the result shown
     (the variables are Alpha variables, already kept).
   - Recursion: the three sequences and their first terms, Select / style / colour, Type, First Term, Set Table Domain,
     Web Graph start, the View Window, the lit row; the Table tab comes back (built again) with its cell.
   - Distribution: the distribution picked, every field of all eight forms, the lit line, its settings (Label, Grid,
     Axes); Results on show are worked out again (silently Setup if that now fails).
   - Num Ineq: degree, type, coefficients, the cell, the tab; a result is worked out again.
   - Statistics: the List Editor's cell and list colours, the Calculate setup, the three graph setups, histogram
     start / width, the binomial test and Level, the tab (a results screen comes back as its setup form); the test and
     interval forms (every value, list choice, Data, the model fit's inputs) are a second record (VA_APP_STATT).
   - Formula Solver (extra, always kept): every form's values (a number, or the letters typed) and which forms are filled.
   - Free Body (extra, always kept): the whole problem (points, forces, equations, unknowns, g).
2. **Exact values**: T_EXACT (9) keeps the exact form of a stored list, matrix or vector beside its doubles (an element
   is written only while it still equals the stored double). fn_list.c and matrix.c hand theirs to vars.c and take it
   back after a restart. Alpha variables were already exact. A **symbolic Ans** (CAS) is T_SYMANS (10): cas.c's bytes,
   numbers little-endian, walked and bounds-checked before use.
3. **Byte order**: file version 2 writes every number little-endian (header, lengths, doubles, terms, app records), so a
   simulator file and a calculator file are the same. Version 1 files (this machine's order) still load
   (tests/save1_main.var: written by main's own simulator). The expression bytes were already fixed big-endian.
   Exception: calc.c's history record (T_HIST, hist1's own packing) is still in the machine's order (see Left).
4. **Saving**: the open app registers its pack function (vars_app_hook); main.c packs it when the app is left
   (vars_app_leave) and the top of the loop writes the file; after the loop (System's GO_QUIT, the exit popup) one more
   save. On the calculator keywait.c saves on a pause: 1.5 s without a key after a burst of keys (vars_idle: pack the open
   app, then write only if the file's checksum moved). A key that changes nothing writes nothing (vartest checks the file
   is not touched); the per-key cost is unchanged (costtest: 0 slower; it is idle-time work).
5. **vars_clear_apps()** erases every app-state record (for the later Reset brief).
6. What the real OS keeps (emulator, 2 Dec, US region): Equation (coefficients, tab, cell), Distribution (fields, lit
   line), Num Ineq (coefficients, tab), Recursion (sequences, lit row), Statistics (List Editor cell) all come back
   unchanged after HOME and reopening (tests/save1_ref/). The real OS keeps Main Memory over power-off too, so nothing
   here is kept beyond what Casio keeps; the extras always keep theirs.

## How to reach it

Type anything in Equation / Recursion / Distribution / Num Ineq / Statistics / TOOLS > Formula Solver (> Free Body),
press HOME, leave CG100+ (HOME > TOOLS > OK), start it again, open the app: the same screen. In the simulator:
`SIM_STORE=dir SIM_APP=equation sim/build/sim OK OK 5 EXE HOME`, then `SIM_STORE=dir SIM_APP=equation sim/build/sim`.
Exact: `1 FRAC 3 RIGHT SHIFT XTT ALPHA XTT EXE`, a list {1/3, √2, π} or Mat A [1/3 √2] stored, restart, recall.

## Tests

- vartest 107 → **152 of 152** (baseline raised): 14 "kept:" cases (screen after a restart = screen before, pixel for
  pixel, and different from a fresh start), 4 exact cases (Alpha, List, Mat, Vct), symbolic Ans, main's file, pause
  saves / no write without a change, damaged state (another version, cut in half, one byte: defaults) for each case, the
  file cut at every 64th byte, 200 mangled files (records changed, cut, random bytes, other versions), 60 mangled exact
  and 60 mangled symbolic-Ans records, 3 real-OS frame pairs. `vartest.py --asan`: 152 of 152 under
  -fsanitize=address,undefined (the first run found a signed overflow in cas_show from a mangled exponent: the Ans check
  now bounds exponents to ±1000 and numbers to 2^53).
- run.sh: ALL AT BASELINE (listtest 632/632 after one key line changed, see below).
- Golden: tooltest 340/340, castest 3000/3000, inttest 84/84, trigtest 62/62, ineqtest 33/33, simulttest 12/12,
  odetest 35/35, pftest 12/12, sertest 12/12, bintest 9/9, rformtest 8/8. fbtest 31/130 and formtest 312/486 (run alone):
  the same counts as main's own code in this environment (checked on an export of d85e9df).
- costtest: 0 slower (main's simulator shows the same occasional 1-2 "SLOWER" noise in about one run in six).
- CGOS.g3a: **1,135,864 B (main d85e9df) → 1,148,952 B** (+13,088), no " error" in the build.

## NOT VERIFIED

- A real power cycle on the emulator (emu.sh cannot); HOME-and-back was checked instead.
- keywait.c's pause save runs on the calculator only (the simulator build leaves keywait.c out): its timing and the
  flash write's length on the real calculator are not measured; the simulator's IDLE key runs the same vars_idle().
- Statistics: results screens and graphs come back as their setup form; Recursion: a graph on show comes back as its
  table; Equation's Solver result; Distribution's Results come back worked out again: not compared with real frames.
- The real OS's Equation with another number of unknowns (one table per type, as before; not per size).
- Statistics' test forms survive the restart (record and its range checks) but no screen of them is in vartest.

## Lines added to files outside the package

- src/keywait.c: `#include "vars.h"`, the idle save (IDLE_MS, since/last, got(), idle()) and the two key waits using it.
- src/main.c: `vars_app_leave();` after an app returns, `vars_save_if_dirty();` after the loop.
- sim/sim.c: the `IDLE` key (vars_idle) and `vars_app_leave();` in the app loop.
- src/fn_list.c: adopt() and 3 lines (var_get, var_store, var_put) keeping exact lists in vars.c.
- src/matrix.c: adopt() and 4 lines (mat_var_get, drop_shadow, mat_var_store, mat_var_put).
- src/cas.c: appended ans_check / ans_order / cas_ans_export / cas_ans_import.
- src/recur_graph.c: appended rg_window().
- src/stattests.c: appended stattests_pack / stattests_unpack.
- src/x_formula.c: a prototype line and the load/save calls around run_form and x_freebody (x_formula_menu,
  x_formula_form); appended xform_load / xform_save. src/x_freebody.c: appended xfb_load / xfb_save.
- In the package's own files (equation.c, solver.c, recur.c, dist.c, numineq.c, stat.c): one prototype line and the
  unpack / hook calls at the top of each run function; the pack / unpack pair appended at the end.
- tests/listtest.py: one key line ("UP UP UP" before HOME: the List Editor's cell is kept now, as the real OS keeps it).
- tests/README.md (SAVE1 section), tests/baseline.txt (vartest 152), tests/save1_main.var, tests/save1_ref/.

## Left

- Calculate's automatic Ans after a restart (`+1` types "+1", not "Ans+1"): calc.c's own flag (hist1's), not in the file;
  an explicit Ans works.
- T_HIST (calc.c) is still in the machine's byte order: a calculator file's history does not read in the simulator (it
  stops cleanly) and the other way round.
- Menu positions inside popups (the Formula Solver's last category / form) are kept for the session only.
- CAS: typing a power with a huge exponent (x^1929379838) can still overflow in cas_show (found by the fuzz through a
  mangled Ans; the loader now refuses such records, typing it is cas_show's own).
