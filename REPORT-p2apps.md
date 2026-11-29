# P2-APPS: the other apps on the shared variable store

Branch p2apps, 29 Nov 2026. Nothing pushed. USB and the calculator were not touched.

## Done

| App | Now shared and saved | VARIABLE key |
|---|---|---|
| Statistics | List 1-26, SUB names, Settings > List File; up to 999 rows | on a list cell, selected or being typed |
| Graph&Table | y1-y20 (type, symbol, style, colour, Select); list as table domain; Store List | on a Function row, selected or being typed |
| Equation | nothing to move | on a coefficient, selected or being typed |
| Calculate | Vector and Matrix tabs show the stored sizes | unchanged (already called the menu) |
| Distribution | nothing to move; dist.c is unchanged | does nothing, as on the real OS |

**Where the real OS differs from REPORT-p2's plan (I followed the OS, checked on the emulator):**
- VARIABLE does nothing in Distribution (setup row, while typing, "Enter Value").
- It also does nothing on Statistics' setup fields and in "Select List No.".

**Real-OS behaviour added to Statistics' List Editor:**
- **SUB cell:** typing gives plain text, 8 characters at most. An empty list gets one element, 0. EXE or OK on a SUB cell goes to Setup.
- **Delete > One List** now asks "Delete One List?" and removes the SUB name too.
- **AC** on the List Editor asks "Delete All Lists?".
- **SHIFT and ALPHA** now reach the first key of a cell. Before, ALPHA + the x key typed x instead of A.

**Exact against new real-OS frames (tests/varref/):** 17 screens. Statistics 5, Graph&Table 5, Equation 5, Calculate's Vector tab 2.
Where Casio's text cursor blinks, it is masked. All but the two Calculate frames are compared whole; those two are compared on rows 24-191.

**Other changes:**
- Statistics' limit went from 200 to 999 rows (SM_MAX). Its work arrays now come from the heap, so static RAM (bss) fell
  from 175,712 to 102,400 bytes.
- Graph&Table reads the functions when the app opens. It writes them back on HOME, when a row is opened and before the VARIABLE menu.
- A table made from a list is refilled when the app is reopened. It is cut to the table's 400 rows.

## Scores (cgos/tests/run.sh)

| suite | before | after |
|---|---|---|
| vartest | 37/37 | **89/89** |
| simtest | 263/273 | 263/273 |
| disttest | 226/226 | 226/226 |
| gttest2 | 348/453 | 348/453 |
| eqtest | 239/239 | 239/239 |
| stattest | 486/488 | 486/488 (the same two as before: LogisticReg's last digit, pie chart letters) |
| evaltest | 20057/20066 | 20057/20066 |
| calctest | 1351/1907 | 1351/1907 |

The 52 new vartest checks cover the 17 screens, VARIABLE doing nothing where the OS ignores it, "store in one app, read in
another", "close and reopen keeps it" (SIM_STORE), and 999-row lists.

AddressSanitizer and UndefinedBehaviorSanitizer found nothing. This covered stattest, vartest (at its 89 checks) and a one-off
run of 35 cases on 999-row lists: the calculation types, 16 graph types, both test screens, and sort/delete/insert.

**CGOS.g3a: 572,588 bytes before, 576,728 after (+4,140).** The calculator build succeeds.

## NOT VERIFIED

- **Nothing here has run on the calculator**, including memory use with 999-row lists.
- **SinReg speed at 999 rows:** the calculator has no FPU. My rough guess is tens of seconds; it was not measured. Small data sets do far less work.
- **SUB cell:** digits and function keys (the clone accepts characters only and refuses templates), VARIABLE and DEL on it,
  8 wide letters, Full Screen, and Sub Name = Off (the clone still shows the names, and that setting still does nothing).
- **VARIABLE with nowhere to type** (a list's name, Graph&Table's header and buttons): the clone opens the menu and drops the pick.
- **Delete One List** with the cursor below row 1: the clone goes to row 1. I assumed Delete All also removes every SUB name.
- **Switching List File:** the clone puts the cursor on row 1.
- **Sizes on the Vector and Matrix tabs:** only a 1×11 vector was measured. 3-digit sizes and the Matrix tab assume the same layout.
- A table domain from a list longer than 400 rows (cut here; the OS's behaviour is unknown).
- Graphing still leaves x, θ, T or Y at the last plotted value, and that is now saved. Whether the OS does the same is untested.

## Shared-file and out-of-list lines

- **cgos/src/vars.h** (+3): `extern bool varmenu_whole_frame;` and its comment.
- **cgos/src/varmenu.c** (+3, 1 changed; not on my owns list): defines that flag, and `popup_whole_frame = varmenu_whole_frame;`
  replaces `= false`. Without it, Statistics' five scraped Variable frames were each 2 pixels off.
  Statistics, Graph&Table and Equation set the flag around their calls.
- **cgos/src/statmath.h** (not on my owns list; only stat.c uses it): SM_MAX 999 and heap work space.
- **cgos/src/gt.h** (+1): declares `gt_table_reload`.
- **cgos/src/calc.c:** only inside draw_list_tab.
- **Tests:** vartest.py, varref/*.png, baseline.txt (vartest 89) and README.md.
- Catalog, cas*.c and math2d.c are untouched.

## What is left

- **Names still do not evaluate** (`List 1`, `y1`, `Mat A`, `Vct A`). VARIABLE can now insert them in these apps,
  and EXE then gives Syntax ERROR. This needs the evaluator packages.
- **DEL** still removes `List `, `Mat ` and `Vct ` one letter at a time (needs tokens in math2d).
- **Equation's Solver** (solver.c, not in this package) has no VARIABLE handling. It was not checked on the OS.
- **Seen but not changed:**
  - Long decimals in List Editor cells can run into the column to the left (seen with values like 5.237964).
  - From the code: on a Graph&Table row, DEL starts an edit instead of deleting the row, and HOME while typing only cancels
    the edit. Neither was compared with the OS.
- Calculate's Vector and Matrix tabs still have no editor or Tools menu.

## The shared emulator

- **Trap for anyone using it:** emu.sh ends every call with `AC HOME`. On Statistics' List Editor, AC opens "Delete All
  Lists?" **with OK selected**. A call that ends there leaves the dialog waiting, and the next user's OK or EXE wipes the lists.
  - It was already open when I arrived. During one of my probes, UP moved to Cancel before my EXE, so nothing was deleted.
  - After that I ended each Statistics call with HOME. This may also be how P2 ran an accidental Delete All.
  - A safer emu.sh would press HOME before its final AC.
- **Test data removed and checked:** List 4's SUB and element, and a 1×11 Vct A.
- Distribution > Normal's x was changed to 5, then typed back as the displayed 55.1262062. Any hidden further digits are lost.
- I opened Equation's quadratic editor and Graph&Table's rows without storing anything.
- **Statistics' Setup is not as I found it** (it was Calculate Statistics / LogisticReg). I switched it to Hypothesis Test,
  then found it on a 2-Sample Z Test that I had not chosen, probably another user. I left it there with no dialog open.
