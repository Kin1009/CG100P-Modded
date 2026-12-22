# REPORT v110files: My files both ways, and easier to see

Branch `v110files` (worktree `~/dev/cg100-addins-v110files`, from main 5d3b9542). One commit with everything and
this report.

**Other repos:** `~/dev/cg100-installer-v110files`, branch **v110files** of cg100-installer (from v1 bdee45b), one
commit **8639afc** "tables saved on the calculator come back to the computer". Nothing else. A throwaway detached copy
of main 5d3b9542 (`/tmp/v110f/base`) built main's simulator for the A/B checks. Nothing was flashed, copied to a
calculator, pushed, published or released. The installer release builds were made with `CU_LOG_HOOK` unset (0 hook
strings in the binary) and only run headless (selftest); the screenshots came from a debug build.

**Inbox** (`~/dev/cg100/inbox-v110files.md`): looked for at the start, before each major step and before finishing.
It never existed, so there were no notes to act on.

## 1. My files both ways

* **What was wrong:** Statistics, Matrix and Spreadsheet could already save a CSV (TOOLS > CSV > Save As, Casio's
  csvio), but the folder list always lit ROOT, so a student's table never landed in My files, where Database > My
  files and the installer look. Graph&Table's Table had no CSV at all. Opening a CSV the calculator wrote was
  shaky: Casio's Save As writes no heading row, so My files' viewer took the first data row as headings, and
  Send to List lost it; a file written with CSV Format "Semi-Colon" + Decimal Separator "Comma" (`1;2,5`) was
  read as comma-separated; long names from a computer showed as `Revisi~1.csv`. Nothing came back to the computer:
  the installer only copied files *to* the calculator.
* **What changed (calculator, + on; + off is Casio's exactly):**
  * `csvio.c`: Save As makes `My files` if it is missing and lights it first; Load lights it first too. Names up to
    26 letters show in full (+ on). Separators and decimal point still come from System > CSV Format.
  * `gt_table.c`: Table > Tools > **CSV > Save As** (also in Table with Graph), the whole table, x first, quoted
    headings `X`, `Y1`, `dY1dX`, `r1`, `Xt1`... (what Statistics' Load takes as sub names), `TABLE.csv` by
    default; an ERROR cell is left empty.
  * `cudb_parse.c` / `cudb.c`: a first row that is all numbers is data, not headings (the viewer shows A, B, C...
    and Send to List starts at row 1); a comma between two digits is a decimal comma, so `1;2,5` is two cells,
    2.5 included. The empty My files page says "Tables saved in an app come here too."
  * Findable: HOME/Catalog search "CSV", "export", "excel", "transfer", "computer"... finds **Save as CSV  My files**
    and **Open a CSV  My files** (catalog.c screens[], Casio-style say-popups with the route). Help: two lines at
    the end of the Statistics part.
* **What changed (installer, branch v110files):** `src/fromcalc.rs`: whenever the installer reads the calculator's
  drive (USB Flash), every new or changed CSV in My files, the root and its folders is copied to
  `Documents/Casio Unlocked/My files` (another calculator folder becomes a folder there). **Nothing is ever deleted
  or written over on either side**: the calculator is only read; a file is written only where none is, or over this
  app's own copy that nobody has changed since (SHA-256 in `.copied from the calculator.txt`); a copy the person
  edited keeps its place and the calculator's newer table goes beside it as `TABLE 2.csv`; a copy the person
  deleted comes back only if the table changes on the calculator. The Add files and Done screens say how many came,
  where, and have Open folder. CLI: `casio-unlocked fromcalc DRIVE FOLDER`.
* **How checked:** v110filestest (new, 42/42): in the sim, G&T Table's and Statistics' Save As (My files lit, the
  file's bytes), + off unchanged (ROOT lit, no Table CSV); the viewer on a headless file, a `;` file with decimal
  commas, a file with headings, and Send to List; the installer's `fromcalc` CLI on the sim's store (copies My
  files, the bytes match, a second run writes nothing). Matrix and Spreadsheet go through the same `save_in` (not
  driven separately by this suite). Installer selftest, 11 new checks: CSVs from
  My files/root/folder, a changed table replacing this app's unchanged copy, an edited copy kept with
  `TABLE 2.csv` beside it, a name clash, a deleted copy staying deleted, the drive only read, no tables = nothing
  made. **Linux PASSED (294 ok), Wine PASSED (293 ok).** Sheets:
  `docs/shots/v110files/myfiles-both-ways.png`, `installer-from-calculator.png`.

## 2. Colour-blind Safe (System > CG100+ > Accessibility)

* **What was wrong:** checked every theme's five graph colours (Light uses Casio's own) under protanopia, deuteranopia and tritanopia (Machado 2009,
  severity 1), closest pair by CIEDE2000. **Every theme had a pair that colour-blind eyes cannot tell apart**
  (ΔE 0–9 for some eye; Light: Green and Yellow at 4 for protans; Solarized Light 0). See the table below.
* **What changed:** a toggle **Colour-blind Safe** (default off). On, each theme's five graph colours are swapped
  for a set searched per theme (`tools/cbpalette.py`, written to `cgos/src/cb_cols.h`): each colour stays in its
  own hue family (red is still a red, so "the red graph" still means something), keeps ≥2.5:1 contrast on the
  theme's graph background, and maximises the worst pair over normal + the three CVD types. Light swaps
  `popup_colours` (Plot/Line Color names keep matching), other themes go through theme_map; G&T's function-row
  boxes follow. Off, or + off (SIM_VANILLA): every pixel as before.
* **How checked:** `cgos/tests/cvd.py` + v110filestest: every theme's safe set has worst pair ≥12 (Light 20, the
  others 13–19, Retro 12) and is better than standard in each theme; graph pixels in Light / Dark / Solarized Light /
  Amber are the new colours; function boxes match; vanilla frames unchanged. Sheets:
  `colour-blind-safe-1/2/3.png` (all themes, off/on), `colour-blind-simulated.png` (what each CVD type sees).

| theme | standard: closest pair (dE2000) normal / protan / deutan / tritan | colour-blind safe: the same |
|---|---|---|
| Light | 23 Green-Yellow / 4 Green-Yellow / 9 Green-Yellow / 9 Green-Cyan | 25 Blue-Magenta / 20 Red-Green / 20 Red-Yellow / 20 Green-Cyan |
| Dark | 20 Blue-Cyan / 7 Blue-Magenta / 4 Magenta-Cyan / 6 Green-Cyan | 19 Blue-Cyan / 16 Green-Yellow / 16 Black-Green / 15 Blue-Green |
| Casio Unlocked | 26 Black-Cyan / 7 Green-Yellow / 7 Blue-Magenta / 8 Green-Cyan | 27 Blue-Cyan / 15 Green-Yellow / 15 Magenta-Cyan / 15 Blue-Green |
| High Contrast | 21 Blue-Magenta / 4 Green-Yellow / 1 Red-Yellow / 8 Green-Cyan | 29 Green-Cyan / 18 Blue-Magenta / 18 Red-Yellow / 18 Green-Cyan |
| Midnight | 19 Blue-Cyan / 6 Blue-Magenta / 3 Magenta-Cyan / 6 Green-Cyan | 20 Black-Blue / 16 Green-Yellow / 16 Magenta-Cyan / 16 Blue-Green |
| Ocean | 17 Blue-Cyan / 8 Blue-Magenta / 5 Magenta-Cyan / 6 Green-Cyan | 22 Black-Blue / 15 Red-Green / 15 Magenta-Cyan / 15 Blue-Green |
| Forest | 18 Blue-Cyan / 6 Blue-Magenta / 3 Magenta-Cyan / 6 Green-Cyan | 21 Black-Green / 14 Green-Yellow / 13 Black-Green / 13 Blue-Green |
| Sunset | 28 Blue-Cyan / 6 Green-Yellow / 2 Red-Yellow / 7 Green-Cyan | 26 Black-Red / 15 Red-Green / 16 Red-Green / 16 Blue-Green |
| Solarized Light | 20 Green-Yellow / 0 Green-Yellow / 2 Red-Yellow / 9 Blue-Cyan | 24 Black-Blue / 13 Red-Green / 15 Red-Yellow / 13 Blue-Green |
| Solarized Dark | 19 Green-Yellow / 2 Green-Yellow / 2 Green-Yellow / 7 Blue-Cyan | 25 Blue-Cyan / 19 Black-Green / 15 Green-Yellow / 15 Red-Magenta |
| Mono | 21 Green-Yellow / 4 Green-Yellow / 2 Magenta-Cyan / 7 Green-Cyan | 22 Blue-Cyan / 15 Magenta-Cyan / 14 Blue-Cyan / 14 Blue-Cyan |
| Mint | 24 Blue-Cyan / 5 Green-Yellow / 1 Magenta-Cyan / 6 Green-Cyan | 16 Black-Green / 15 Red-Yellow / 14 Magenta-Cyan / 14 Blue-Green |
| Femboy | 17 Blue-Cyan / 3 Blue-Magenta / 5 Blue-Magenta / 8 Green-Cyan | 24 Blue-Cyan / 16 Blue-Magenta / 16 Blue-Cyan / 16 Blue-Green |
| Arctic | 16 Blue-Cyan / 1 Green-Yellow / 5 Green-Yellow / 7 Blue-Cyan | 23 Black-Blue / 16 Green-Yellow / 16 Black-Green / 16 Blue-Cyan |
| Grape | 20 Red-Magenta / 1 Blue-Magenta / 4 Magenta-Cyan / 5 Green-Cyan | 27 Black-Blue / 15 Green-Yellow / 15 Magenta-Cyan / 15 Blue-Green |
| Coffee | 21 Black-Yellow / 7 Blue-Magenta / 2 Magenta-Cyan / 7 Green-Cyan | 22 Black-Yellow / 15 Black-Cyan / 15 Blue-Cyan / 15 Blue-Cyan |
| Paper | 23 Blue-Cyan / 6 Green-Yellow / 3 Magenta-Cyan / 6 Green-Cyan | 21 Blue-Cyan / 15 Blue-Magenta / 14 Green-Yellow / 14 Blue-Cyan |
| Neon | 24 Green-Yellow / 6 Black-Cyan / 7 Blue-Magenta / 5 Green-Cyan | 21 Blue-Cyan / 17 Magenta-Cyan / 17 Black-Green / 17 Blue-Cyan |
| Lavender | 21 Blue-Cyan / 4 Blue-Magenta / 5 Magenta-Cyan / 6 Green-Cyan | 20 Black-Magenta / 14 Black-Magenta / 15 Blue-Cyan / 14 Magenta-Yellow |
| Amber | 16 Black-Yellow / 4 Black-Green / 4 Black-Green / 11 Black-Magenta | 20 Black-Yellow / 15 Magenta-Cyan / 15 Green-Magenta / 15 Blue-Green |
| Sky | 19 Black-Blue / 6 Green-Yellow / 1 Magenta-Cyan / 6 Green-Cyan | 19 Black-Blue / 15 Green-Yellow / 15 Red-Green / 15 Blue-Green |
| Slate | 22 Black-Blue / 6 Blue-Magenta / 4 Magenta-Cyan / 5 Green-Cyan | 22 Black-Blue / 15 Blue-Magenta / 15 Magenta-Cyan / 15 Blue-Green |
| OLED | 20 Blue-Cyan / 5 Blue-Magenta / 4 Magenta-Cyan / 6 Green-Cyan | 23 Green-Cyan / 19 Red-Cyan / 17 Blue-Magenta / 16 Green-Cyan |
| Femboy Dark | 16 Blue-Magenta / 1 Blue-Magenta / 3 Blue-Magenta / 5 Green-Cyan | 21 Blue-Cyan / 16 Magenta-Cyan / 16 Magenta-Cyan / 16 Blue-Cyan |
| Ember | 14 Blue-Yellow / 6 Blue-Green / 2 Magenta-Cyan / 8 Blue-Magenta | 24 Green-Cyan / 16 Red-Yellow / 16 Blue-Red / 16 Green-Cyan |
| Blueprint | 18 Black-Blue / 6 Blue-Magenta / 2 Blue-Magenta / 7 Green-Cyan | 18 Black-Blue / 16 Red-Green / 15 Blue-Magenta / 14 Blue-Green |
| Lemon | 23 Blue-Cyan / 3 Green-Yellow / 2 Red-Yellow / 7 Green-Cyan | 27 Blue-Magenta / 15 Black-Red / 15 Red-Yellow / 14 Red-Magenta |
| Retro | 20 Blue-Magenta / 2 Green-Yellow / 2 Red-Yellow / 5 Green-Cyan | 18 Black-Green / 12 Black-Red / 12 Red-Yellow / 12 Green-Cyan |
| High Contrast Dark | 23 Green-Yellow / 4 Green-Yellow / 4 Blue-Magenta / 9 Green-Cyan | 21 Blue-Cyan / 19 Red-Green / 19 Red-Yellow / 19 Red-Magenta |

## 3. Large Text (System > CG100+ > Accessibility)

* **What was wrong:** menus and questions are in the 16-px menu font; there was no way to make them bigger.
* **What changed:** a toggle **Large Text** (default off). On, popups (TOOLS lists, choose lists, Yes/No questions)
  draw their rows in a new `OSF_LARGE` (the maths font's letters, set proportionally: ink width + 2 px), but only
  when **every** row fits in the popup's width; otherwise that popup stays in the normal font, so nothing is ever
  cut or wrapped. Pill rows (keys drawn as pictures) stay normal. Results were already in the large maths font.
  **Not covered (could not be done cleanly):** List Editor / Spreadsheet cells and the status bar — their grids are
  measured for the 16-px font and would lose columns.
* **How checked:** v110filestest: Calculate Tools, Exit CG100+?, Power-off Effect choices drawn large at y−3;
  G&T Tools (too wide) unchanged; off = pixel-identical. Sheet: `large-text.png`.

## 4. Settings, search, help, daily screens

* Both toggles are the last part of System > CG100+, under a new heading **Accessibility** (appended at the end so
  the existing DOWN-count routes keep their rows), with keyword lists in sys_rows so Settings search and HOME search
  find them ("colour", "color", "colourblind", "big", "bigger", "font", "eyesight"...). Help's Settings part has a line
  for each. Sheets: `settings-and-search.png`, `help.png`.
* **Daily screens** (HOME, power-off, HOME in Dark): byte-identical to main's sim, and identical with both options
  on. Sheet: `daily-screens.png` (the power-off frame is black, as on main).

## Sizes

* CGOS.g3a **2,092,600 B** (merge-base 2,088,784 B, +3,816 B; **4,552 B under 2 MiB**).
* CGOS-cmtest.g3a 2,100,284 B (v101tlbtest 42/42). CGOS-giac.g3a 5,180,756 B: starts in cgemu (v1giactest pass),
  v101settest's giac frames pass. Static RAM added: a few dozen bytes (`cbc[5]`, two flags).
* Calculator build: 0 errors.

## Tests

`cd cgos && tests/run.sh`: **ALL AT BASELINE**, 130 suites (full run at 08:49, after the last
source change and builds). New: `v110filestest 42 42` in
baseline.txt and run.sh.

Because the two new rows are at the end of the CG100+ page, routes that went **UP** (wrapping) from the top changed
and the page's scrollbar thumb is shorter. Each re-recording was looked at old vs new:

* Routes: ux6test, ez1test, ez3test, v101indextest, v101mergetest (Answer Form: 7 UPs instead of 1).
* Frames (only the hint line/[OK] of the empty My files page, or the scrollbar thumb, differ):
  v101files_ref/empty.png, tools.png; v101index_ref/search-open, setting-index, setting-popup, setting-row;
  v1db_ref/own/my_empty.png; v101set_ref/giac-digits, giac-row50, giac-digits-lit (x 381–384 only).
* opt1test: opt1_screens.txt and opt1_search.txt re-recorded (opt1_packed.txt unchanged, 396/396). Traced against
  main's sim: all 63 search runs equal main's once the two new screens (ids 61490/61491) are removed; the 27
  changed key sequences all end on main's final screen, the differences being the new search rows or the CG100+
  page's scrollbar.

## Shots (`docs/shots/v110files/`, all looked at)

myfiles-both-ways.png, installer-from-calculator.png, colour-blind-safe-1.png, colour-blind-safe-2.png,
colour-blind-safe-3.png, colour-blind-simulated.png, large-text.png, settings-and-search.png, help.png,
daily-screens.png.

## Real-calculator checks

Five `v110files:` lines added to `~/dev/cg100/DEVICE-TODO.md` (Save As into My files and back; installer fetch on
Windows/Linux; Colour-blind Safe on the real panel; Large Text readability; the giac build).
