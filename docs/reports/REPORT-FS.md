# CG100+ real Full Screen (branch `fs`)

With Full Screen on, HOME, Calculate, Graph&Table, Distribution, System, the
popups and the placeholder screen now draw on the whole 396 x 224 panel.
`os_present()`'s edge-copy hack is removed. Tested in the simulator only, not
on the calculator.

## How it works (`os.h`)

- The **frame** (`FR_X/Y/W/H`) is 384 x 216 normally and the whole panel in
  Full Screen. Left and top items therefore keep their indent from the real
  edges without any special cases.
- `at_right()` and `at_bottom()` place what hangs on the right or bottom edge.
  `at_mid_x()` and `at_mid_y()` place centred things.
- `popup.c` still draws at `OS_X/OS_Y`, which is the middle of the panel in both
  modes. The dim is one checkerboard over the whole frame.
- `os_clear()`, `os_status()`, `os_tabs()` and `os_strip()` draw the new screen
  and the bars. Nothing is stretched: a bar is cut at one column and the gap is
  filled with copies of that column of background.

## Per app

- **Calculate:** the input and history lines are wider and the history reaches
  the tab bar. Results, markers and the scrollbar hang on the right edge.
- **Graph&Table:** the graph has the same scale and View Window centre, and
  reaches both sides, from the status bar to the bottom (or the tab bar). Axis
  letters keep the normal indent and numbers at an edge are moved in so they
  stay whole. Rows, buttons, brackets and tool names hang on the real edges.
- **Distribution:** the graph has the same scales and reaches both sides. It is
  centred sideways.
- **System:** rows, chevrons, switch and scrollbar reach the real edges.

## Layout choices to check on the calculator

- **HOME:** the cells keep their size. The 12 x 8 extra pixels are shared as
  4 px gaps between columns and rows. The HOME title stays centred.
- **Table:** the columns are spread 4 px further apart in the same way.
- **Tab bars:** the extra width sits between the second tab and the `->|` arrow.
- **Function header:** the "Viewing Setup" divider stays at x 192. Only `>`
  moves right.
- **Distribution, vertical:** the x axis keeps its height above the **bottom**
  edge rather than staying centred. The extra room appears above the curve.
- **Lists** (System, Vector/Matrix, Distribution): rows stay where they are
  under the status bar. There is no room for another full row.
- **Cursors:** Trace, ∫dx, Sketch, Zoom and Pan cursors now reach the edges, so
  they give values outside the View Window (for example x = 6.5 on a window
  ending at 6.3). G-Solve and Zoom Auto still use only the View Window.
- **`Y=` readout:** it starts at the middle of the panel.
- **Long ∫dx bounds:** `LOWER=-10.47619048` runs into `UPPER=`. Full Screen
  reaches this because the cursor goes further. The positions are the normal
  ones (6 px further apart), so a value that long should also collide with Full
  Screen off.
- **Axis near the right edge:** the "y" letter can overlap a y number. It uses
  the normal-mode placement rule.

## Tests

Full Screen off, private simulator:

| Test | Result | Original code |
|---|---|---|
| `simtest.py` | 261 of 273 | same |
| `disttest.py` | 226 of 226 | same |
| `gttest2.py` | 223 of 238 (202 exact in colour) | same |

The per-case output of all three is identical to a build of `f2a3f29`. Also,
119 scenarios compared over the whole 396 x 224 panel, black border included,
had 0 differing pixels. `./build.sh cgos` (SH4) succeeds.

Full Screen on: I looked over the contact sheets and zoomed in on selected
edges. A script found no holes in the dim on 30 dimmed frames. Its only "black
column" hits are Calculate's scrollbar.

## Sheets

In `~/.cache/tmp/fssim/sheets/`. "Before" is `f2a3f29` with the edge-copy hack.

- `before-1-home-calc.png` / `after-1-home-calc.png`
- `before-2-gt-lists.png` / `after-2-gt-lists.png`
- `before-3-gt-graph.png` / `after-3-gt-graph.png`
- `before-4-dist-sys.png` / `after-4-dist-sys.png`

To redo them, in `~/.cache/tmp/fssim/`: `./build.sh`, then
`python3 render.py sim/sim new-full full` and
`python3 sheet.py new-full out.png <name prefixes>`. The scenarios are in
`scen.py`. `SIM_FULL=1` turns Full Screen on in this copy of the simulator.

## Left to do when merging

1. **`main` moved during this work.** It has the LZ-packed images, the new
   Backlight Level page and a maths parser change. A trial merge conflicts in
   `os.h` and `sysapp.c`.
   - In `os.h`, keep this branch's block and add main's
     `extern int os_backlight;`. Drop `os_dimmed`, `os_present` and the
     `dupdate` macro, and check that nothing new on main uses them.
   - The **Backlight Level page is not converted** (it is not on this branch).
     It draws at `OS_X/OS_Y` over a black clear, so it will show with the black
     border until converted.
   - Rerun the tests and the SH4 build after merging. The merged code and the
     packed images have not been built or tested with these changes.
2. **`stat` (Statistics) is not converted** (`stat.c` was not touched). A trial
   merge conflicts in `popup.c`, in the popup scrollbar's `y1` lines. Its
   `m2_draw` and `popup_swatch` calls would be 6 x 4 px out in Full Screen, so
   until it is converted, run it with Full Screen off. In `main.c`, around the
   call that runs the app:
   ```c
   bool fs = os_full_screen;
   if(app == 3) os_full_screen = false;    /* Statistics: not converted yet */
   os_next_t next = ...;
   os_full_screen = fs;
   ```
   It will then look as it does with Full Screen off (`stat.c` never saves
   settings).
