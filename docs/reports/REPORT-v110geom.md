# v110geom: Geometry (HOME badge G) for CG100+ 1.1.0

Branch `v110geom` (worktree ~/dev/cg100-addins-v110geom), from main 329ed55b (main has not moved since: the
merge-base is main, so baseline.txt is the comparison). Brief: ~/dev/cg100/brief-v110geom.md. **No other repo was
touched, so there are no branches in other repos.** The emulator (~/dev/cg100/bin/cgemu) was only run, read-only.
A throwaway detached worktree of this branch's HEAD (/tmp/geomhead) was used to bisect a speed regression, then
removed. Nothing was flashed, copied to a calculator, pushed or published.

**Inbox:** ~/dev/cg100/inbox-v110geom.md did not exist at any check (at the start, before the measurement box, before
the search/theme work, and before finishing), so no notes were acted on.

**Result: a solid core, not the whole app.** Drawing, Draw Special, Construct (7 of 8), Transformations, Option
(5 of 7), Properties, View, Edit, Settings, Key Help, the measurement box and the View Window are built and measured
against OS 02.20. Animation, Expression, Area Calc, Attached Angle and File Open / Save As / Delete are not built yet.
Each of them shows a Casio-style "Coming in a future update." notice (Animate's items first give the OS's own
"First select..." / "First configure animation settings." messages). Nothing half-drawn is reachable from HOME. The
rest is briefed in ~/dev/cg100/brief-v101geom2.md, and "v101geom2 high" is now the first line of
~/dev/cg100/chain-queue.txt.

**Checks, throughout:**
- **Simulator:** the suite env (SIM_VANILLA=1 SIM_RAD=1 SIM_LOWER=0), keys from HOME. COMMA opens Geometry.
- **OS 02.20 references:** ref/scrape (130 "Geometry/" frames) and about 250 frames measured in cgemu --os
  (tests/v101geom_ref/, keys.json gives each one's emulator keys and sim keys).
- **Suites:** `tests/run.sh` **ALL AT BASELINE** (139 suites, run.sh exit 0; v101apptest 87 → 88 and v101geomtest 231/377 → 232/378 raised with score.py --update, v110geomtest 42/42 new).
- **Calculator build:** `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, CGOS.g3a
  **2,092,588 B** (main's 2,094,400 B; the cap is 2,097,152 B).
- **Other builds:**
  - giac build (tools/build-giac.sh): CGOS-giac.g3a 5,180,468 B.
  - codemap test build (tools/build-codemap-test.sh).
  - hwbig.
  - All three were rebuilt from this code for v1giactest, v1hwtest, v101tlbtest and the emulator suites.

## 1. The app (cgos/src/geom.c, 2,677 lines; apps.c's stub gone)

**What was wrong (main).** Geometry's HOME cell opened the "Not built yet. HOME or BACK returns." page.

**What changed.** geom_run is built like CG100+'s other apps: its own screen, Casio's popups, TOOLS and Settings, and
the drawing kept in CG100P.VAR (VA_APP_GEOM, state version 2).

- **The drawing screen:** the pink pointer starts at (0, 0) = (191, 120), 25 px a unit, y up. Arrows move it 3 px;
  1-9 jump it to the OS's nine places. "Press [TOOLS]" shows on an empty drawing. The status bar shows "Deg" / "Rad",
  or the selection's measurement (9 significant digits, cut).
- **TOOLS:** Draw (Point, Line Segment, Line, Ray, Vector, Circle, Semicircle, Arc), Draw Special (Triangle,
  Isosceles, Rectangle, Square, Regular n-gon with "Number of Sides [3~12]", Function f(x)=), Option (Text with the
  OS's "[CATALOG]: Input Symbol" panel, Number Format, Clear Constraint, Show All, Hide), Properties (front / back /
  All Text), File > New, View (View Window, Zoom Box, Pan, Scroll, Zoom In/Out, Zoom to Fit), Edit (Undo/Redo,
  Select All, Deselect All, Select Figure, Delete, Clear All), Construct (Perpendicular Bisector, Perpendicular Line,
  Midpoint, Intersection Point, Angle Bisector, Parallel Line, Tangent), Transformations (Reflection, Translation by
  vector or by a selected vector, Rotation, Dilation, Point Reflection), Key Help.
  - Each submenu is "Tools > ...", with the lit tool's picture in a tab at the top right.
  - The OS's "First select ..." messages appear where nothing suitable is selected.
- **Selection and keys:**
  - OK selects: thick, with handles. The selected-line brush is the OS's: 4 copies of a slanted line, 3 of a level
    one; circles keep the diamond.
  - AC deselects. ALPHA is Select Figure (a triangle's points, sides and the polygon). XTT is Grasp. x is Undo/Redo.
    + / − zoom, FORMAT zooms to fit, and . scrolls.
  - Triangles and polygons have separately selectable sides.
- **Measurement box (VARIABLE):**
  - The kind's tab and picture, and the "^" kind palette (up to 3 a row, the OS's rounded frame, lit cells
    inverted).
  - Each selection's kinds in the OS's order: point XY; segment length / slope / equation; vector; line and ray;
    circle radius / circumference / area / equation; arc; polygon perimeter / area; 2 points; point and line
    (distance, On); 2 lines (angle, supplement, congruent, distance); 3 points.
  - The values are cut and formatted as the OS does ("Y=-0.5X+2.4", "X²+Y²-1.44=0", "3.5777,-0.894").
  - Typing a value moves the figure to fit it and shuts the lock. Setting a length with nothing locked scales the
    drawing about (0, 0) and the view with it.
  - Locks hold lengths and radii. The box raises the drawing 14 px while open, as the OS does.
- **View Window:** Pre-set Windows > Initialize, x Minimum, x Maximum and y Middle (typed, EXE moves to the next row),
  and the Confirm pill. Confirm gives Range ERROR if x Max ≤ x Min.
- **Settings:** Angle, Angle Unit, Length Unit, Grid, Grid Space, Axes, x10 Key, Show Option Numbers. Grid and Axes
  draw.

**Checked:**
- **v101geomtest** (new): **232 of 378 frames** of the 130 scrape frames and the cgemu frames are identical to the pixel
  in RGB565.
  - The total differing pixels went from 2,751 on 170 frames at the start of this session's work, to 153,094 on
    378 frames now. More frames were added, mostly of things not built yet.
  - Of the rest:
    - Most are the unbuilt items' frames: Edit Animation (28k px), Expression (27k), File Open/Delete (22k each),
      Save As (12.5k), and Animate's tables.
    - Then the Translation form (about 3k each), a semicircle picked as a figure (1.7k), and Pre-set Windows (1.2k).
    - Then Zoom to Fit (1.1k), the tangent tool (1k), File > New (0.9k), and the OS's dithered hover over a selected
      object (not drawn; 0.6-0.8k).
    - Then the con_seg tie-break, and circle rasterisation (128-132 px).
- **v101apptest:** Geometry opens its own screen by COMMA and by arrows + EXE, vanilla and not. BACK on a fresh
  drawing stays, as the OS does (measured: back0). The source no longer has a geom_run stub.
- **v110geomtest** (new, below).
- **Contact sheets:** docs/shots/v110geom/os-vs-sim-1..3.png (OS | sim, 24 main screens).

## 2. Room for it: the 2 MiB budget, the giac build's RAM, the start-up time

**What was wrong.**
- **Size:** CGOS.g3a has to stay under 2 MiB, and main had about 3 KB to spare.
- **RAM:** the giac build's static RAM ended at 0x8182e50, over the loader's 512 KiB (v1hwtest 66/69). The cause
  was geom_unpack's 16 KB static scratch figure.
- **Start-up time:** CG100+'s HOME after ON came 10-15 ms later than v103powertest allows (2430 ms against 2420;
  855 ms against 840). Every packed picture is inflated at start, and Geometry's two zlib ones (its tool icons and
  the 13 measurement-kind icons) added that time.

**What changed.**
- **Size:**
  - The Database pictures are zlib-packed (tools/mkdb.py, 60 KB less), and HOME's cells went back to LZ.
  - Geometry's icons (assets/geom_icons.png, cut from the OS) and kinds (assets/geom_kinds.png, made by
    tools/geom_kinds.py from cgemu frames) are zlib.
- **RAM:** geom_unpack reads into a heap figure, checks it, then copies it over the drawing.
- **Start-up time:** mkpacked.py has a LAZY set: the packed table lists those images last, and assets_unpack()
  skips them. geom_run calls assets_unpack_lazy() on opening; a second call does nothing.

**Checked:**
- **Size:** CGOS.g3a 2,092,588 B.
- **RAM:** v1hwtest 69/69.
- **Start-up time:**
  - v103powertest 42/42.
  - cgemu running the calculator build (not --os) opens Geometry, Tools > Draw with its icons, and draws a segment
    and the box: docs/shots/v110geom/cgemu-calcbuild-*.png.
  - v110mergetest checks the fourteen zlib images.
  - v110geomtest checks the source (no static figure; the lazy set).

## 3. Found from where a student looks: HOME search and Settings search

**What was wrong.** HOME's search knew Geometry by its name only, and Settings search did not list Geometry's settings.

**What changed.**
- **HOME search:** the Geometry row gets the words construct, construction, compass, ruler, bisector, perpendicular,
  midpoint, locus, polygon, transformation(s), reflection, rotation, enlargement and translation (homesearch.c).
- **Settings search:** Geometry's own settings (Angle, Angle Unit, Length Unit, Grid, Grid Space, Axes) are listed
  after System's.
  - That way no other row's id moves.
  - They answer only when GEOMETRY (or GEOME...) is typed with their own words: "GEOMETRY GRID" lists Grid and Grid
    Space under the Geometry app, and EXE opens Geometry's Settings.
- **Not kept:** a first try gave Geometry's settings and three new HOME rows (Construct, Transformations,
  Measurement Box) to every search. It moved novices' lists:
  - opt1test fell to 378/397.
  - searchtest's Nov20 Q18(a) "BOX" put Measurement Box above Binomial Distribution.
  - pfix1test's ANGLE frame changed.
  - So the rows were dropped, and the settings are keys-only.
- **Speed:** the first row of Geometry's is worked out once a search, in settings_search_count, because adv_count
  is slow to call for every row's name. The loop keeps one words_score call site, which at -O1 keeps it inlined.
  The cost check went from 10.7M back to main's 9.0M (opt1test "cost search letter").

**Checked:**
- opt1test 397/397, searchtest 692/692, pfix1test 67/67, homesearchtest, homes2-4test, and v110searchtest 368/368.
- v110geomtest section 1: GEOMETRY GRID, then EXE; GRID alone lists none of Geometry's; GEOMETRY AXES;
  REFLECTION, CONSTRUCTION and PERPENDICULAR list the app; the Settings-search rows come after every other.

## 4. Every theme and Full Screen

**What was wrong.**
- The theme layer takes a screen's last 23 rows as a tab bar when they are mostly black. The measurement box's black
  value bar made it one.
- The box's tab and picture then came out half page and half tab, split at y 193.
- The SIM_THEMECHECK readability check failed in every theme for the angle box (blue on black, 2.44 → 1.2-2.2).

**What changed** (theme.c, theme.h).
- `theme_no_tabbar()`: this frame has no tab bar, forgotten with the lit rows. Geometry calls it under the box.
- The box's focused black part (kind caret, value, lock or caret) is a `theme_black_page`, the Periodic Table's
  mechanism.
- So the box is on the drawing's page, and the value bar is the theme's dark panel with its text on its scale.
- Light, and SIM_VANILLA, never call into it: theme_cur is 0.

**Checked:**
- themetest 809/809, theme2test 430/430, v103themetest 111/111, v103theme2test 431/431, femboytest 197/197.
- **v110geomtest section 2:** 8 box screens in all 28 themes, no crash and no readability finding.
- **High Contrast:** it keeps a black-and-white screen as it is, which themetest also allows.
- **Sheets:**
  - docs/shots/v110geom/theme-dark.png, theme-casio-unlocked.png and theme-high-contrast-dark.png: 16 screens each.
  - home-geometry-themes.png: HOME with Geometry lit, the drawing, and TOOLS, in Light, Dark and Femboy.
  - fullscreen.png: SIM_FULL, 8 screens.

## 5. Key Help as the OS

**What was wrong.**
- "[x,θ,T,Y]" used a plain x and a bold θ.
- "[×]" showed "[ȳ]": the UTF-8 bytes in Casio's code page.
- "1 OK" sat 2 px low and 9 px left, the scroll thumb ended a row short at the bottom, and "Deg" stayed in the
  status bar. That came to about 500 px a frame.

**What changed.**
- The OS's own codes: variable x 0x90, θ E6 47 and × A9. They were found by matching every menu-font glyph to the
  cgemu frame.
- The badge is at (40, 171) and "OK" at (67, 173). The thumb is 89 rows. The status-bar word is off while Key Help
  is up.

**Checked:** v110geomtest section 3, help0/help1/help6 at 1 px each. The 1 px left is in popup_dim's dots under the
bar's end.

## 6. Tour and help lines

The OS's own Key Help (TOOLS > Key Help, and 0 in the app) already tells a new user about VARIABLE (Measurement Box),
ALPHA (Select Figure) and XTT (Grasp), and every other feature is in TOOLS. So no CG100+ tour line was added. HOME
search (section 3) is the new way in. No A-level/GCSE extras were added. Geometry has no exact answers or working
lines on OS 02.20 that a non-vanilla extra would naturally sit beside. Exact lengths in the box are a candidate for
the follow-up.

## Real-calculator checks

These are in ~/dev/cg100/DEVICE-TODO.md, as v110geom lines: the box and palette speed, the brush, the Text dialog,
View Window, saved state v2, the lazy pictures, the giac build, and Dark.

## Shots (docs/shots/v110geom/, all looked at)

- os-vs-sim-1.png, os-vs-sim-2.png, os-vs-sim-3.png: OS 02.20 (cgemu) beside the sim, 24 screens with their pixel
  counts.
- home-geometry-themes.png: HOME with Geometry lit, the drawing, and TOOLS in Light, Dark and Femboy.
- theme-dark.png, theme-casio-unlocked.png, theme-high-contrast-dark.png: 16 Geometry screens in each.
- fullscreen.png: 8 screens in Full Screen.
- cgemu-calcbuild-tools-draw.png, cgemu-calcbuild-segment-box.png: the calculator build in the emulator.

## Tests added

- v101geomtest: baseline 232 378 (frames identical of frames).
- v110geomtest: 42/42.
- v101apptest went 87 → 88 (Geometry built).
- v110mergetest's set of zlib images changed from 12 to 14.
- All are in baseline.txt, which run.sh reads.
