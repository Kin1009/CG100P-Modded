# v110auditui: the last look at HOME, search, settings, themes, lists and power off (CG100+ 2.0.0)

Branch `v110auditui`, from main, main merged back in (with v110edexcel). No other repo was touched. Nothing was flashed,
copied to a calculator, published or pushed. There was no inbox note (looked for before each big step).

Pictures: `docs/shots/v110auditui/before-after.png` (each fault, main on the left, this branch on the right) and
`docs/shots/v110auditui/daily.png` (**the screens everyone sees every day**: power off, start, HOME in Light, OLED and
Femboy Dark: looked at, unchanged).
New suite: `cgos/tests/v110audituitest.py`, **59 of 59; main scores 11 of 59 on it**.

## 1. What was wrong and is fixed, worst first

1. **A function typed in Graph&Table or Dyna Graph could be lost at a power off.** Both apps kept their functions only
   when the app was left. Power off inside the app, then a RESTART or flat batteries: gone. Now they are kept at a pause
   and at a power off, as every other app does. A row still being typed is not kept (the rows before it are).
   Checked: off and a new start in Graph&Table (list, half-typed row, View Window open) and Dyna Graph; Graph&Table's own
   on/off marks are the same after a visit to Dyna Graph. (`gt_func.c`, `dyna.c`)
2. **Geometry > Option > Text: 17 or more letters crashed.** The name dialog had room for 16 letters and Geometry lets
   you type 31 (main's simulator aborts there). The dialog now takes them all, and a name longer than its line moves
   left under the cursor, as Casio's does (the same 20 letters show the same last 15 in the emulator). The same fault
   drew a long theme name, and a long My files search, out of the box. (`popup.c`)
3. **"[CATALOG]: Input Symbol" in that dialog did nothing.** It opens Casio's four signs now (' * / °), as the OS.
4. **Messages ran off the screen.** Many of the help notes from search (PMCC, GIVEN, OUTLIER, ...) and some errors
   had a line longer than the box: its end was drawn over the page or cut. The line now goes on below and the box
   grows. A message with a line break in it ("Not arithmetic: the / differences are not equal") drew a stray **P** and
   ran off; it breaks now. (`popup.c`)
5. **Theme list, New Theme lit, TOOLS:** Edit, Copy and Delete were offered and all opened Theme Files. Only Theme Files
   is there now. (`sysapp.c`)
6. **PGUP and PGDOWN did nothing** in System, its pages, the theme list, Memory, Database, My files, Constants, Formulae
   and the Periodic Table. They step as on the OS (measured): to the last row shown, then a page at a time.
7. **SHIFT and ALPHA on a value** (Equation, Distribution, Statistics, Num Ineq, Solver, Conic). SHIFT or ALPHA stayed on
   after an arrow; SHIFT 0, or SHIFT . with nothing copied, or Undo, wiped the value. All as the OS now (measured).
8. **My files, text pages:** √ ≈ ∫ Σ Δ ∞ → and Greek letters showed as ?. They show as themselves. (`cudb_parse.c`)
9. **Conic Graphs and Geometry opened from HOME's search:** BACK did not go back to the results, as it does in every
   other app. It does now.
10. **Dark themes, last tab active** (Memory > Storage Memory, Calculate > Matrix): the bar's right arrow was torn in two
    colours and a light dash showed under the tab. Both gone. (`theme.c`)
11. **The tour said "Also new in 1.0.0"**: 2.0.0.
12. Found by the memory checker, never seen: a theme read one row past the screen's last. Stopped.

## 2. Room in the add-in

The merge with v110edexcel left **132 bytes** under the 2 MiB limit, too little for the two sister branches. Nine more
files now keep their text packed (`cgos/CMakeLists.txt`, COLD; v110fin's way, no change to any code).
**CGOS.g3a is 2,092,000 B: 5,152 B under.** v1fintest checks that nothing in those files runs before HOME is drawn;
the packed text was looked at in the emulator (Memory, Database, My files, Financial, Prob Sim, search).

## 3. What was tried

* In the simulator, from HOME: every page of the tour and its choices; HOME, Recent and about 40 searches; every System
  page; themes: list, preview, editor, names, save, copy, delete, files; Memory; My files with bad, empty, very long and
  picture files; CATALOG, TOOLS, Settings and Help in Calculate; Undo and Redo in Calculate, the lists, Spreadsheet, Dyna
  Graph and Geometry; copy and paste between apps; screen capture on HOME, in search, over a popup, in the new apps.
* Power off half way (SHIFT AC, and Auto Power Off), then ON and a new start: Calculate, search, settings, the theme
  editor, the tour, and every app.
* In Light, OLED, Femboy Dark and a theme of my own, Full Screen on and off, Large Text, + off (`SIM_VANILLA`).
* The emulator with the real OS 02.20 for paging, SHIFT and ALPHA, empty paste, popups and the name dialog.
* **About 30,000 random key runs, 7,000 of them on the merged code** (20 to 90 presses each, every app, dark themes, Full Screen, + off, with and without
  files) in a simulator that checks memory: no crash, no hang. Two harmless notes: `theme.c` shifts a negative number
  and Undo in Matrix uses an address the chip accepts.
* The calculator build in the emulator: the fixes above seen there too.

## 4. Suites changed

* `opt1_screens.txt`: four screens, all messages that ran off the box before (list item 4).
* `v103theme2test`: PGDOWN in the theme list goes to the last row shown (item 6), not 7 on.
* `searchtest`, `v110implicittest`, `v110mythemetest`, `nov2fix3test`: read a message's line that goes on below as one.
* `onbtest`: the tour's 2.0.0. `v1fintest`: the longer list of packed files. No baseline went down.

**Full `tests/run.sh` on the merged code: ALL AT BASELINE** (22 Dec, 12:29). Builds: CGOS.g3a, the giac build and the
code-map test build, 0 errors; hwbig was built after the merge too, before the packed-text change, 0 errors.

## 5. Left, and why

* **Solve a Question** is not opened again after a power off and a new start: HOME comes up, the values typed are gone.
  It is a popup over HOME, not an app with a record; giving it one is new work.
* **Calculate's lines** are not kept over a new start (RESTART, flat batteries), as before. A normal off and on keeps them.
* **My files inside folders** are only reached from Memory > Storage Memory; Database > My files lists the top level.
* **Search**: AP lists Recent Apps second, POWER OFF lists Binomial Expansions first. The right row is one press away;
  changing the order moves other searches.
* **Python, 3D Graph and E-CON5** say "Coming in a future update". Exam Mode was not touched.
* From v103theme2 / v103theme's lists: the light rim of popups in dark themes, Spreadsheet's bright title bar. Looks
  only; left.
* **For v110auditgraph:** Geometry's text is one line and runs off the page's right edge if long (the OS was not
  compared).

## 6. Only a real calculator can tell

Six `v110auditui:` lines in `~/dev/cg100/DEVICE-TODO.md`.
