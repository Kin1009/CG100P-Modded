# REPORT v110g3d: 3D Graph (HOME badge 9) for CG100+ 2.0.0

Branch v110g3d, with main merged up to 9ce68e11 (v110auditgraph, v200lang, v200boot). No other repository was touched. Nothing was flashed, copied to a
calculator or published; the emulator (cgemu) was only run.
Notes acted on: 22 Dec 00:56 (faster builds: merge main), 12:45 (the limit is 3 MiB; reports and pictures live in docs/), 12:50 and
18:55 (merge main and fix what the merge broke, no new features).

The whole app is built; no follow-up brief is queued. What is still not identical to the OS is under "Left".

## 1. The app

What was wrong: HOME 9 opened "Coming in a future update".

What changed (new: cgos/src/g3d.c the screens, g3d_graph.c the Graph tab, g3d_draw.c the picture, g3d_art.c the template pictures):
- **Function tab**: Z=, Parametric, x-Axis Rotate, y-Axis Rotate and the five templates (Line in 4 forms, Plane in 3, Sphere in 2,
  Cylinder, Cone), their entry forms, the colour marks, Select, Line and Area Color, Delete, and the OS's error messages.
- **View Window**: every row, the preset, the OS's checks, and Draw in front when it opens from the Graph tab.
- **Graph tab**: turning and zoom by key and by menu, the views along the axes, Trace, Cross Section X/Y/Z, Intersection, Relationship,
  Sketch (Plot, Text, Clear Screen), Out of Drawing Range.
- **Settings**: Angle, Show V-Win Settings, 3D Axes, Box, 3D Label, and the rest of the OS's list.
- **Kept** over an exit: the graphs, colours, window and settings.

How it was checked:
- **v1g3dtest** (new, in run.sh, 465 of 465): 313 frames recorded from OS 02.20 in cgemu, 293 of them at 0 px. The other 20 are drawn
  graphs, where ours is smooth on purpose; each has a limit on how many pixels may differ.
- Beyond the suite, 928 OS frames were compared: 464 are exact. The rest are the smooth surfaces, frames the emulator caught at another
  moment, and the leftovers named under "Left". The scrape's 52 frames of the app are all at 0 px.

## 2. Smooth objects

What was wrong: Casio draws flat cells and drops every cell that crosses the box. Planes and saddles get saw-tooth edges, and with a
coarse grid most of a surface goes missing.

What changed: a surface is divided further where it curves and cut exactly at the box; spheres, cylinders, cones and rotated curves have
round outlines. No lighting or shading: Casio's colours, mesh, fill, axes and labels. Two planes in the same place no longer flicker into
each other.

How it was checked: the suite fits a circle to the sphere's outline (within 1 px) and looks for holes and cracks.
[vs_os.png](../shots/v110g3d/vs_os.png) has Casio's and ours side by side for the same keys.

**Speed**, calculator build in cgemu, key to finished frame, against the OS there (checked in the suite):

| | CG100+ | OS |
|---|---|---|
| sphere, draw | 3520 ms | 4560 ms |
| sphere, turn | 220 ms | 260 ms |
| Z=X²-Y², draw | 1720 ms | 2840 ms |
| Z=X²-Y², turn | 300 ms | 340 ms |

## 3. With CG100+'s extras (nothing with SIM_VANILLA=1)

- Intersection gives exact fractions (X=9/11, 5/7+7T) where the OS rounds.
- HOME search finds the app by "3d", "surface" and similar; "3D Line", "3D Plane", "3D Sphere", "3D Cylinder" and "3D Cone" open that
  template's form. Its settings are found by name. Checked with the search suites.
- No tour or help line was added: neither lists the apps one by one.

## 4. Themes and Full Screen

The graph keeps its colours on the theme's page; axes, labels and names stay readable; the template pictures have a dark version.
Checked in all 29 themes for colours a theme does not map (none); themes.png and fullscreen.png were looked at.

## 5. Popups

In 3D Graph's "Type:" popup, RIGHT, LEFT and TOOLS do nothing, as measured on the OS.

## 6. Size, start time and RAM

- **Text**: the text of nearly every file is packed in the add-in and unpacked before main() (coldstr.c), as main has it since
  v110auditgraph took this branch in. x_formula.c's text stays unpacked, as main decided.
- **CMakeLists.txt**: one set of size flags and link-time optimisation for CG100+'s own files, except those listed there with the reason.
  The Python interpreter keeps its own flags.
- **inflate.c**: a quicker decoder (checked on the host against zlib: 6,000 streams right, 24,000 damaged ones without a bad read).
- **Static RAM**: two buffers (32 KB cable uploads, 16 KB battery log) and this app's arrays are on the heap.

| this build, in cgemu | | limit in v103powertest |
|---|---|---|
| CGOS.g3a | 2,346,304 B | (3 MiB) |
| HOME after ON, from Casio's HOME | 835 ms | 840 ms |
| HOME, cold start | 2425 ms, 275 of it CG100+'s | 2440 and 280 ms |
| Auto Power Off, first change to dark | 980 ms | 1000 ms |

Static RAM ends at 0x0816f9b0; it has to stay under 0x0817C000, where gint's stack begins.

**Worth a job of its own:** the start is only 5 ms under its limits. An earlier state of this branch (before v200lang and v200boot) packed
17 files only and unpacked them after HOME's first frame: HOME after ON was at 740 ms, for about the same size. It was not kept in this
merge: v200lang now draws translated text before HOME and v200boot's times were set on the scheme above, so going back needs its own checks.

## 7. The merge with main

Main already had this app, through v110auditgraph, with that job's fixes to it. Main's version is kept in every product file, so
this branch now adds no product code of its own to main. What it adds:
- **v103powertest, Auto Power Off**: it timed the dark screen from 590 s after a saved state, so the number moved with the build's start
  (0 or 280 ms, limit 270) and said nothing about the off itself. It now times from the first change of the screen to dark, limit
  1000 ms. The same number of checks.
- This report and its pictures.

3D Graph was looked at again after the merge, in Light and OLED: [light_oled.png](../shots/v110g3d/light_oled.png).

## 8. Suites and builds

After the merge, all 161 suites of tests/run.sh: ALL AT BASELINE in one run. v1g3dtest 465 of 465; the drawing and turning times
above were measured again on this build and are the same. No baseline was lowered.

Calculator builds with 0 errors: cgos, giac, the code-map test build, hwbig. None has run on a real calculator.

## Left

- A long name in Trace overlaps the axes, as on the OS.
- Not identical to the OS: the drawn surfaces (on purpose), and a few pixels where a label or a mesh line rounds the other way.
- For the real calculator only: how the drawing and turning feel, the colours on the LCD, and a cable upload over 900 KB.

## Shots ([docs/shots/v110g3d](../shots/v110g3d/))

main.png (main screens), vs_os.png (Casio's and ours), every_screen_1.png to every_screen_4.png (all 313 screens of the suite), themes.png,
fullscreen.png, light_oled.png (after the last merge). The others were made before v110auditgraph's fixes to the app.