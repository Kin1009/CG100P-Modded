# C2: the full Catalog (29 Nov 2026)

Branch `c2`. It contains main up to `7e5a657` (merge of p2) and merges into it cleanly. Nothing was pushed, and no calculator or USB was touched.

## Read this first
- **Size cap: main is already over it without this package.** Main `7e5a657` alone builds to **572,588 B** (cap 540,000). With c2 it is **580,720 B**. The catalog costs **+8,132 B**.
  - On the base I started from (`7ac3d02`): 528,808 B before, 536,928 B after (+8,120), under the cap. The brief's 519,864 B was an older main.
- **Main changed Calculate's old catalog while I worked.** I merged main twice. All new Algebra rows are in `catalog.c`: Integral, Trig Solve, Simultaneous Equations, Partial Fractions, Binomial Expansion, Maclaurin Series, R Form and the 4 inequality signs. All 16 rows were picked, used and run, and match main's own list pixel for pixel.
  - From now on, a new Algebra item goes in `tools/mkcatalog.py` (`ALGEBRA`, `ALG_ORDER`); then re-run the script. It no longer goes in `calc.c`.

## Done
- **Tree:** every category and sub-list of Calculate's Catalog, in the OS's order. Includes Variable Data (all levels), the 11 unit lists, Angle/Coord/Sexa, Distribution, Statistics and Engineer Symbol.
- **All:** A to Z plus Symbol (377 rows). A letter key in All jumps to that letter, with or without ALPHA.
- **History and pins, as measured on the real OS:**
  - It holds 10 items, and TOOLS pins or unpins the lit one (pin icon on the left, "⋯" on the lit row).
  - The order only changes the next time the Catalog opens. Pinned rows come first, newest pin on top.
  - Unpinning doesn't move the item. Using an unpinned item moves it above the other unpinned ones; using a pinned one doesn't move it.
- **Keys:** UP/DOWN wrap and PGUP/PGDOWN page. Badges are 1-9, 0, A-Z (M to Z need ALPHA). BACK/LEFT go up a level and keep the row lit; RIGHT only opens sub-lists; AC/CATALOG close; TOOLS does nothing outside History.
- **Extra categories:** Recursion, Spreadsheet, and Base-N's own three. CATALOG does nothing in Equation, Distribution, Num Ineq, Conic, 3D, Database, Financial, Geometry, Prob Sim, Memory, System, Exam Mode and E-CON5.
- **CG100+ Algebra:** shown only with `os_extras`, in its category and in All.
- **Inserting:** every item types its text or opens its template. A name is one unit, so DEL removes all of `GCD(` at once, as on the real OS. A power typed after a variable name raises it. A 2nd-derivative template was added.
- **One call:** `catalog_behind = <redraw, no dupdate>; catalog_run(&cursor, app);` (`catalog.h`; `app` is the index in `app_names`). It clears `catalog_behind` when it returns.
- **Small tables:** almost all labels are read from Casio's own strings in the OS image (about 3.3 KB of tables). The badge letters F-Z were cut from the real screen. `tools/mkcatalog.py` makes `catalog_data.h`.

## Scores
| suite | before (start) | after (with main 7e5a657) |
|---|---|---|
| catalogtest | new | **655 / 657** |
| calctest | 1236 / 1907 | 1638 / 1907 (1523 from c2 on the old base; the rest came with p2) |
| vartest (p2) | not there yet | 37 / 37 |
| simtest, disttest, gttest2, eqtest, stattest, evaltest | 263, 226, 348, 239, 486, 20057 | unchanged |

The CAS harnesses (ineq, simult, series, binomial, partial fractions, trig, integration, R form) all pass.

catalogtest is made of:
- **262** scraped Calculate frames (261 exact).
- **82** scraped frames from other apps. Only the popup's inside is compared: it is opened over Calculate with a simulator-only `SIM_CATALOG_APP`.
- **284** frames I captured from the live emulator, in `tests/catalog_frames/`: every All list, Symbol, the categories the scrape missed, the History/pin session replayed, keys, DEL, and what items type.
- **16** CG100+ Algebra frames, made by main's old list.
- **13** behaviour checks, including pins surviving a restart.

**The 2 misses are the same bug:** the empty Σ template's boxes are 1-3 px off. That is `math2d.c`'s existing Σ layout, which I left alone.

## Not verified
- **Nothing has run on the calculator.** It builds, but reading these OS strings, the speed, and saving the pins file are untested on hardware.
- **What items type:** about 200 real-OS screens cover it. The rest follow the same rule (type the label, cursor after the first "("), but I did not capture each one. This includes most unit commands, 20 of the 23 Distribution rows, most Engineer symbols, most All rows, and anything typed in Base-N.
- **History edge cases:**
  - OK on an empty History does nothing (I didn't clear the shared emulator's history).
  - A full History drops the oldest unpinned item.
  - If all 10 are pinned, a new pick is not added.
  - I record every pick. The manual's footnote suggests Casio may leave some out.
- **HOME inside the Catalog** is ignored, as in the other popups.
- **Saving:** history and pins go to `CG100P.CAT`, written **only when a pin changes**, to avoid a flash write on every pick. Unpinned picks made after the last pin change are lost on leaving CG100+. The real OS probably keeps them.
- **Other apps' popups** were compared inside the border only.

## Evaluator
- Picks the evaluator already knows still calculate (GCD, LCM, Int, hyperbolics, !, Abs, d/dx, ∫, Σ, logab, roots).
- Some names would have silently calculated as products of letters (`eV`, `MSe`, `P(`, `Q(`, `R(`, `ReP(`). Their ASCII form starts with `?`, so they give Syntax ERROR. Whoever adds them should register `?name`.
- nPr and nCr are sent as `nPr` and `nCr`. 2nd derivative is sent as `deriv2(`.
- The angle-unit marks (degrees, radians, gradians) give Syntax ERROR. They are not mapped to `deg`, which is the sexagesimal mark and gave wrong answers.

## Shared-file changes
- **`calc.c`:** added `#include "catalog.h"`; the K_CATALOG line is now `{ catalog_behind = draw_behind; catalog_run(&cur, 0); }`; the private catalog block is removed.
- **`math2d.c`** (`math2d.h` unchanged):
  - added `#include "catalog.h"`, `is_token()` and `tok_text()`, used in `glyph`, `code_width`, `bracket_of`, `ascii_expr` and `lin`. Catalog names use codes 0xD000+ (variables) and 0xF100+ (functions);
  - 2nd derivative (`IT_DERIV` with `code == 2`): its width, its drawing and `deriv2(`;
  - ASCII map entries `0xB5 → 10`, `0xE5B1 → nPr`, `0x1C → nCr`.
- **`tests/baseline.txt`:** catalogtest added, calctest raised.
- **New files:** `catalog.c`, `catalog.h`, `catalog_data.h`, `tools/mkcatalog.py`, `tests/catalogtest.py`, `tests/catalog_frames/`.

## Left to do
1. **Other apps still need to call it.** `stat.c` still uses its own `catalog_menu()` (use app 3). Graph&Table has no CATALOG handler (app 4). Neither file was mine to edit. Until then **All and History pins only work in Calculate**.
2. Python's own Catalog (there is no Python app yet).
3. Fix the empty Σ layout in `math2d.c`.
4. Get main back under the size cap.
