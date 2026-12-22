# REPORT v1apps3: Table with Graph's tools, the Function tab's rows, (Prob Sim left)

Branch v1apps3 in ~/dev/cg100-addins-v1apps3, from main 79b79d9e (Merge branch 'v1apps2'). Part of 1.0.0.
Nothing was flashed, copied to a calculator, pushed or published. Every OS measurement below was made in
cgemu running Casio's own OS 02.20 from a reset machine (`--state-in` of a reset state, storage holding no
files), keys mapped from the sim's UK HOME to cgemu's US HOME (Graph&Table is 5 in both).

## Inbox

~/dev/cg100/inbox-v1apps3.md did not exist at the start (12:29), before item 1's suite run, before item 2,
before item 3, or at the end. No inbox notes were acted on.

## 1. Graph&Table > Table with Graph: the half-window graph (REPORT-v1apps.md row 4)

**What was wrong.** With Settings > Table with Graph on and the graph drawn in the half window (Table tab,
TOOLS 1), the graph window's Trace, Zoom and Sketch did nothing, and BACK there did not hide the tabs.

**What changed.** The half window now runs the full-screen graph code in gt_graph.c / gt_sketch.c, not a
copy: `gt_split_enter()` / `gt_split_leave()` (gt_table.c) narrow the window to 186 dots, switch on
`gt_split_live` and give the drawing back to `table_cells()` for the right half (`gt_split_rhs()`); keys in
the graph window go through `gt_split_key()` to `gt_graph_key()`. Measured and matched on the OS:

- **Keys.** TOOLS opens the graph window's Tools (Graph-Link, Switch, View Window, Trace, Zoom, Sketch); BACK
  makes the table active again with the tabs; OK and PAGE DOWN hide the tabs, PAGE UP shows them; the arrows pan
  1.2 x units (36 dots of the whole window); + and − zoom.
- **Trace** goes along the table's x values from the first row whatever row is lit; LEFT/RIGHT stop at the
  ends; OK and number keys do nothing; UP/DOWN change graph and wrap. It keeps the normal status bar and draws
  no coordinates label; BACK leaves the graph window active with the tabs hidden.
- **Zoom**: Auto fits the table's points; Box, In, Out, Square (x follows y here), Integer, Round, Original,
  Previous, Factors as on the whole window. Only x-axis numbers that fit in the half window are drawn.
- **Sketch**: 11 items (Text below Pen). Tangent and Normal say "Select run position" and step along the table's
  x values; Inverse draws at once; Plot, Line, Circle, Vertical, Horizontal and Pen move the pointer 60 dots.
- **View Window** over the bare graph: x Dot is the range / 186.

Found on the way and fixed for the whole window too (each measured on the OS):

- Zoom Auto's x and y Scale: `auto_scale()` with h = half the range, p = 10^floor(log10 h), m = h/p:
  5p when m ≥ 10, 2p when m ≥ 9, else p (fitted to ~40 OS windows; replaces nice(R/4), nice(R/12)).
- Zoom Integer: −63..63 by −31..31 on the whole window, −31..31 in the half (dot 1 before).
- The x and y axis letters have a 1-px white shadow at (+1,+1) (the long-standing 6–7 px "y axis end label"
  difference).
- The y-axis numbers leave a 5-px margin from the top (0.3 at 4.4 px under the top is left out).
- The origin "O" is drawn and then cut at the window's bottom; the trace guides are cut at the window.

**How it was checked.** tests/v1apps3test.py (new, in run.sh via baseline.txt) replays each case's keys in the
sim (SIM_APP=os, SIM_VANILLA=1) against the OS's frame for the same keys (tests/v1apps3_ref/, cases.json lists
both key lists). Item 1 has 87 frames: 75 at 0 px; known differences, each with its allowance:

| Frames | px | Why |
|---|---|---|
| f2, f4, gl, fintv | 1 | the trace pointer's centre pixel blinks / one digit pixel |
| fint | 7 | Zoom Integer on the whole window: a 1-px raster difference in the curve |
| s2, s2r, s2o, s3 | 62, 101, 32, 77 | Tangent/Normal lines in the half window are 1 px apart in places: sample steps 1/2/3/6, offsets, a whole-window raster and one straight segment were all tried; none matched the OS's raster |
| zb | 92 (fails, allowed 0) | a degenerate Zoom Box: the OS draws no axis letters |
| zsing | 348 (fails, allowed 0) | Zoom Auto of sin x: the OS samples fewer x points (ymax 0.99992325; x²−3 still gives exactly −3, so it is not a plain N) |

The full-window fixes changed frames recorded by the sim in pfix2, pfix3, pfix4, perf2, ux2, ux7 and opt1 by
1–3 px each. Every old/new PNG pair (and opt1's screens, replayed on a main-built sim in a worktree of main at
/tmp/v1a3/mainwt) differs only at the axis letters' shadow ((202,30), (206,30), (205,33), (381,109)...) or a
curve pixel under that shadow; they were re-recorded with `--update`. opt1test went from 388 to 392: its
`--update` also listed the four Memory pictures v1apps2 added to packed_assets.c.

## 2. Graph&Table > Function tab (REPORT-v1apps.md row 6)

**What was wrong.** The header was a fixed "Type: y=" picture for every type; r, X and Y in row labels were
not bold; a Param row had no empty Yt line and was one block; a Line row's Tools still offered Change Symbol;
a long row being typed was cut off instead of scrolling.

**What changed** (gt_func.c, gt_setup.c, calc.c's field_line):

- **Header**: "Type: " then the Setup type in the menu font at x 61, row 27, its colours read from the header
  picture (lit or not, themes): y=, r=, Param, X=, y>, ..., X≤, and CG100+'s Equation.
- **Bold letters**: r, X and Y are the OS fonts' own bold cells: E5B2, E5B3, E5B4 (the maths font's cells 827-829
  and the menu font's E5 page), in row labels (r1, X1, Xt1, Yt1) and in Setup > Type. 't' and digits stay plain.
- **Param rows** are two lines, as on the OS: Xt and Yt are lit, typed and entered one at a time. DOWN/UP move
  line by line; EXE on Xt enters the row and lights Yt (Xt2/Yt2 appear); EXE on Yt lights the next row; BACK
  cancels only the line being typed; the box stays by Xt unless Xt itself is being typed; the other line shows
  ":" until the row has been entered; the empty row of a Param type shows both lines. A row is dropped only when
  both lines are empty.
- **Tools**: Change Symbol is only on y= and X= rows, not on a Line, r=, Param or (CG100+) Equation row; the
  items below it move up one, so the CG100+ extras on a Param row are now 7 Cartesian, 8 Area, 9 dy/dx, and
  Equation's Solve is 7.
- **Long rows** scroll sideways while typed, in 24-px steps with no clamp at the end, back again while the
  cursor is left of x 318 (Calculate's rule), with the blue ◀ (2 px right of the line's start) and ▶
  (field_line(), with `field_keep_x` / `field_lmark_dx`).
- **Brackets**: a row entered with open brackets has them closed at its end (sin(x+cos(x → sin(x+cos(x)),
  cos(T → cos(T)), as the OS shows.
- **Draw Graph** opens the View Window first when Show V-Win Settings is on (the default), as the Graph tab does.
- **Linear Equation (templates)**: the status bar is the list's without its printer icon; the "Linear Equation"
  title at row 24; the value bar ends at x 377; the Line row's x and y are the variable glyphs (menu 0x90, E6F0).
- **Parametric curves** (A-level): x=T², y=2T; x=cos T, y=sin T; x=3cos T, y=2sin T drawn, traced RIGHT 12 and
  LEFT to T=0 exactly as the OS (0 px; 1 px for the pointer's blink).

**How it was checked.** 54 more frames in v1apps3test (f_*), all at 0 px except three trace frames at 1 px
(pointer blink). Typing frames were shot 500 or 1000 ms later in cgemu so the OS's cursor is on (the os_keys
carry the wait). Suites whose keys relied on the old behaviour now follow the OS: homes4test, ux7test and
pfix4test pick Cartesian/Area/dy/dx as 7/8/9; nov2fix1test's Q5 presses EXE on the View Window after Draw
Graph. Re-recorded frames, each looked at old against new: homes4 param-tools (no Change Symbol), ux2
eq-type-menu (bold X), eq-rows ("Type: Equation"), eq-tools (no Change Symbol), ux6 gt-reason ("Type: X=",
bold X1), opt1's nov2/q5 screens (the View Window after Draw Graph).

## 3. Prob Sim (REPORT-v1apps.md row 10): not started

Items 1 and 2 reached baseline at 14:41. Prob Sim is a whole app (six activities with their own pictures and
animations, a result table, a bar chart, Setup and Settings pages), and matching the OS's numbers also needs
Casio's random generator; it did not fit in this job and is still the "Not built yet" stub (apps.c
`STUB(probsim_run, 16)`). What is left, from the 45 reference frames (~/dev/cg100/emu/ref/scrape,
paths "Prob Sim/..."; the app opens with SIN on cgemu's US HOME):

- **Probability tab**: "Probability Sim" title in blue, a list of Coin Toss, Dice Roll, Spinner, Marble Grab,
  Card Draw, Random Numbers, each with its own picture on the right (cut them from the frames), 3 rows a page,
  the OS scrollbar.
- **Setup tab** per activity: the activity's name in blue, rows "# of Trials", "Coins"/"Dice"/"Sections"...,
  "Refresh Freq", "Random Seed" in the big font with values after ':', an Execute button; "Number of Trials
  [1~999]:" input panel.
- **Result tab**: status "[OK]: Toss Again" / "Spin Again" with the busy icon; a table (trial, outcome) in
  brackets, 5 rows; a bar chart of the counts; the animation panel (coin, dice, the spinner wheel with its
  number badge) over them, as frames 7db93425, faf6c8e4, a14febc5, 1562ede7 show.
- **Tools** on Result (2 items, frames b2eb390e, c966a3aa) and on the Probability tab (4 items, 74698876 ...
  1c64652, two submenus 638608ec, aae22e70): Bias, Store and the rest are only surveyed, not run.
- **Settings**: Maximum Scale, Animation, Show Option Numbers, FORMAT Key (Toggle >), with its submenu
  (d47179fd, cc41d049).
- **Random numbers**: the OS's results with Random Seed 1 (e.g. Spinner 10 trials: 2 1 3 1 4 ...) come from
  Casio's own generator, which is not known. Either reverse-engineer it from the OS image (then every screen can
  match number for number) or use CG100+'s own seeded generator and test the counts with a fixed seed in the
  sim (the brief's fallback), comparing only the screens' layout with the OS.

## 4. Other repos, previews, device checks

- **Other repos**: none changed and no branches made. cgemu was only built from the v1apps2 worktree's source
  into /tmp/v1a3/cgemu. A detached worktree of this repo's main at /tmp/v1a3/mainwt was used to build main's sim
  for the opt1 comparisons (not a branch); it was removed at the end.
- **Previews** (docs/shots/v1apps3/): 01-home-unchanged.png (HOME, 0 px from main's sim: startup, HOME and power-off
  are not touched by this job), 02-twg-trace, 03-twg-zoom-menu, 04-twg-tangent, 05-twg-zoom-auto,
  06-twg-sketch-list, 07-func-param-rows, 08-func-type-header-r, 09-func-long-row-scroll,
  10-func-line-row-tools, 11-param-ellipse-trace, 12-draw-graph-view-window.
- **DEVICE-TODO**: 7 lines "v1apps3: ..." in ~/dev/cg100/DEVICE-TODO.md: half-window Trace, Zoom and Sketch;
  Full Screen mode in the half window (never tried in the emulator; Sayer's calculator uses it); Param rows;
  the long-row scroll and closed brackets; Draw Graph's View Window.

## 5. Results

- `cd cgos && tests/run.sh`: ALL AT BASELINE. New: v1apps3test 139 of 141 (zb and zsing are the known
  differences above); opt1test baseline 388 → 392.
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, CGOS.g3a
  1,665,272 bytes. tools/build-giac.sh: 0 errors (v1giactest 50 of 50).
- Commits on v1apps3: 086b807c (item 1), fe316289 (item 2), and this report.
