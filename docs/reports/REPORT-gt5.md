# REPORT gt5: Graph&Table's Trig view matches Casio; Degree by default; SHIFT SETTINGS angle toggle

Branch `gt5` (from main 5cfd9cc). Simulator + Casio's emulator (OS 02.20, TR, CDP 9335) only; the
calculator, USB and main were not touched. Calculator build `./build.sh cgos` is clean (one old warning:
`blit` unused in popup.c, already there at HEAD).

## 1. Trig preset: the real OS against CG100+ (both angle units)

Captured on the emulator (it is in the **US** region; nothing here depends on it): Graph&Table, Delete All,
sin x / cos x / tan x, NEXTTAB (View Window) > Pre-set Windows > Trigonometric > Draw, in Radian and Degree,
plus both pages of the View Window. The ranges were already right (x ±3 half turns, scale a quarter turn;
y −1.6..1.6, scale 0.5) and the curves too. Differences found and fixed:

| What | Real OS | CG100+ before | Fix |
|---|---|---|---|
| x axis numbers, Trig window | only the outermost ticks: −7.853 / 7.8539 (Rad), −450 / 450 (Deg) | every tick, full 10-digit numbers overlapping | numbers cut (not rounded) to 6 characters; "close ticks" now also means: tick spacing < widest number + 7 px (was only < 24 px). Measured: −450 (28 px) 31.5 px apart = ends only; −10 (20 px) 30 px apart = all (extra emulator window −12.6..12.6 scale 2) |
| View Window values | 10 characters, cut: 9.42477796, −9.4247779, 1.57079632, 0.04986655, 2.85714285 | 8 rounded digits: 9.424778, 1.5707963, 2.8571429 | `gt_value_text`: 15 digits cut to 10 characters (E-form and long integers keep the old rule) |
| A value opened for editing | 13 digits: −9.424777960769 | the 8-digit list text | the edit line gets 13 digits (Recursion keeps its own) |
| Top y number | Initialize window (y max 3.1): the 3, 2.7 px under the top edge, is left out, on the Graph tab and in G-Solve; Trig's 1.5 at 5.25 px is drawn | drawn | y numbers need 4 px from the plot's top/bottom (Full Screen keeps its measured move-in rule) |
| Status bar after choosing Degree in Graph&Table's SETTINGS | "Deg Norm1" | stayed "Rad Norm1" (Graph&Table's pictures were fixed "Rad" ones) | `os_status` writes Calculate's Deg/Gra word over every status picture that has the "Rad" word (Graph&Table, Statistics, Equation a+bi, Distribution) |

Result: all 14 Trig frames (6 graphs, 8 View Window pages: Rad and Deg) are **0 pixels off** (dark/light, like
gttest2). Colour-only pixels left: 2–4 per sin/cos frame (single pixels at the "y" letter / right edge) and
**28 per tan frame** (see NOT FIXED).

Explore view (CG100+'s gt_clear): its steps already follow the angle unit (π/12, π/6 ... in Radian; 15°, 30°,
45°, 90° ... in Degree). No change needed.

## 2. Angle unit: Degree by default, quick toggle

- **Default**: a fresh CG100+ (no CG100P.CFG) starts in **Degree** (`settings_default_angle`, settings.c). A
  saved CG100P.CFG keeps its own angle (both the old CG12 and the current CG13 formats); tested.
- **Toggle: SHIFT SETTINGS** (2 keys), CG100+ only (off when "+" is off, like the other extras):
  - Calculate: SHIFT SETTINGS. Status bar changes at once.
  - Graph&Table, every tab: Function tab (on a row, while typing a row, on the header or the buttons), Graph tab
    (the graph is redrawn in the new unit; **if the window is the Trig preset of the old unit it becomes the
    new unit's Trig preset**, so sin x stays a sine instead of going flat), Table tab (worked out again).
  - Any other input line that types through Calculate's keypad (keypad_type) also takes it.
  - Degree <-> Radian; Gradian goes to Degree. The choice is saved to CG100P.CFG at once (as the Settings menu does).
- **Why SHIFT SETTINGS**: the real OS does nothing on it (the scrape's Calculate/keys/SHIFT+SETTINGS frame is the
  same picture as SHIFT+TOOLS, a no-op), it sits on the Settings key itself, it is the same CG100+ pattern as
  SHIFT CATALOG (search) and SHIFT TOOLS (Help), and it works the same in both apps and on every tab, so it is
  one thing to remember. A Settings shortcut would have been 3-4 keys (SETTINGS 1 1/2 BACK is what Casio has).

### Key by key
- Trig preset from the Function tab: type the function, EXE, **NEXTTAB** (View Window), **2** Pre-set Windows,
  **2** Trigonometric, **1** Draw.
- Trig preset from the Graph tab: **TOOLS 1** (View Window), **1** Pre-set Windows, **2** Trigonometric, BACK.
- Angle toggle: **SHIFT SETTINGS** (Calculate, Graph&Table any tab). Casio's own way still works: SETTINGS 1, then
  1 Degree / 2 Radian / 3 Gradian.

## 3. Tests

- New `cgos/tests/gt5test.py` (28 checks, in baseline.txt): the 6 Trig graphs + 4 View Window pages in Rad and Deg
  against emulator frames (`tests/gt5_ref/`), the −12.6..12.6 by 2 window (all numbers), Initialize windows
  (x²−1, x²−2) and G-Solve Root (top/bottom y numbers), the Degree default (Graph&Table frame, Calculate status
  bar), the toggle on the Graph tab both ways (against the OS's Deg / Rad Trig frames), off in vanilla, on the
  Table tab, while typing a row, on the Function header and back, in Calculate (once, twice), and saved settings
  (Radian kept over the Degree default; Degree kept).
- **Default Degree vs the suites**: every other suite compares with real-OS frames scraped in **Radian**. Rather
  than repaint those (they would stop being the real OS), `tests/run.sh` sets `SIM_RAD=1` (next to
  SIM_VANILLA), which makes the simulator's *default* Radian; saved settings still win, so settingstest's CFG
  checks stay honest. Run once without SIM_RAD: about 6,500 checks in 25 of the 28 suites change (every status
  bar says Deg, trig values differ), so those are the frames/values that change only because of the default;
  none were updated.
- Frames updated: **12 CG100+ frames in `tests/ux2_frames/`** (gsolve-root, gsolve-root-coords, gsolve-min-whole,
  gsolve-max-pi, gsolve-intersection, gsolve-ycal, gsolve-xcal, gsolve-max-fraction, eq-graph, eq-graph-cubic,
  eq-graph-tan, eq-with-function). They are not angle related: the only change is the y number 3 (and −3 in
  G-Solve) at the plot's edge that the real OS leaves out (emulator frames initialize_x2-2 and
  gsolve-root-initialize in gt5_ref/).
- Full run (`tests/run.sh`): **ALL AT BASELINE**, gt5test 28 of 28.

## NOT VERIFIED
- Nothing on the real calculator: the toggle, the Degree default and the new labels are sim + emulator only.
- Gradian Trig preset (±600, scale 100): formula unchanged, not captured.
- The x "close numbers" rule (spacing < widest + 7 px) comes from three windows; the y 4 px edge rule from two.
  Other spacings/widths are not measured.
- Axis numbers cut to 6 characters: measured for ±5π/2 only. View Window 10-character cut: five values. Edit line
  13 digits: −3π only. Numbers in E-form or with 10+ integer digits keep the old rules.
- Status bars of Statistics, Equation (a+bi) and Distribution in Degree now show "Deg" by the same overlay; not
  compared with OS frames in Degree (only Graph&Table and Calculate were).
- SHIFT on the Graph/Table tab shows no SHIFT indicator (CG100+ never drew one there); the OS's own SHIFT
  behaviour on those tabs was not probed.
- The toggle saves CG100P.CFG on every press (calc_save_settings reopens a USB link it closes); not timed on the
  calculator.

## NOT FIXED (found on the way)
- tan x: the thick line's last steep segment before each asymptote is one column off in 28 colour-only pixels
  per frame (rows 32-33 at the top of each branch). General line drawing, not the Trig window.
- G-Solve with only one graph: the real OS goes straight to the result; CG100+ still asks "Select graph" (OK).

## Emulator
Left as found: Radian, y1=x²−1 (selected), Initialize window, Function tab. Notes for the next user: Graph&Table
reopens on its last tab (tabs wrap, so classify the tab from a screenshot first); `AC 1` on the Function tab is a
reliable Delete All from any cursor position; in a View Window with a row selected a digit types into that row
(press UP to the Draw row and OK instead); edit a value with `AC value EXE`, then `OK` opens the next row.
