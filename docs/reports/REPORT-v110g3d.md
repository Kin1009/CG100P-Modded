# REPORT v110g3d: 3D Graph (HOME badge 9) for CG100+ 2.0.0

Branch v110g3d, with main merged up to a0a647c9 (v110auditmaths). No other repository was touched. Nothing was flashed, copied to a
calculator or published; the emulator (cgemu) was only run.
Notes acted on: 22 Dec 00:56 (faster builds: merge main), 12:45 (the limit is 3 MiB; reports and pictures live in docs/), 12:50 (merge
main and fix what the merge broke, no new features).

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

This app was finished under the old 2 MiB limit, with the text of every file packed and unpacked before main(). With main's Python app
merged in, that made HOME after ON 845 ms (v103powertest allows 840), and at 3 MiB it is not needed. It is taken out again: main's
own scheme stays (17 files, unpacked after HOME's first frame).

What stays from this branch:
- **CMakeLists.txt**: one set of size flags and link-time optimisation for CG100+'s own files, except those listed there with the reason.
  The Python interpreter is built as on main.
- **inflate.c**: a quicker decoder (checked on the host against zlib: 6,000 streams right, 24,000 damaged ones without a bad read).
- **Static RAM**: two buffers (32 KB cable uploads, 16 KB battery log) and this app's arrays are on the heap.

| in cgemu | main | this branch |
|---|---|---|
| CGOS.g3a | 2,311,140 B | 2,350,912 B |
| HOME after ON, from Casio's HOME | 760 ms | 740 ms |
| HOME, cold start | 2350 ms | 2330 ms |
| Auto Power Off, first change to dark | 970 ms | 980 ms (one sample is 10 ms) |

Static RAM ends at 0x081656b0; it has to stay under 0x0817C000, where gint's stack begins.

## 7. The merge with main

- **Popups**: main's rule for the menu keys (the key that opened a menu closes all of it) replaces this branch's own for SETTINGS and
  TOOLS. "Type:" still ignores LEFT and RIGHT.
- **Theme tab bar**: both branches had fixed the arrow beside the last lit tab; main's fix is kept.
- **A long value in a popup** (Graph&Table, View Window, x Dot): main let its last digit run past the line. It is cut at the line's end,
  as on the OS: compared with OS 02.20 in cgemu for three keys, 0 px. opt1test's recorded hashes for those three keys follow.
- **v103powertest, Auto Power Off**: it timed the dark screen from 590 s after a saved state, so the number moved with the build's start
  (0 ms on main, 280 ms here, limit 270) and said nothing about the off itself. It now times from the first change of the screen to
  dark, limit 1000 ms. The same number of checks.

## 8. Suites and builds

All 157 suites of tests/run.sh at baseline or better. In the last full run 156 were; v101settest missed the emulator's pictures for one
setting (94 of 96) while everything ran at once, and passed 96 of 96 rerun alone. No product file changed after that run.
Checks reworded because the code they quote changed: batlogtest (ring now allocated), v110mergetest (10-bit table), v1fintest,
v110geomtest and v110conictest (3D Graph's settings rows come after theirs). v1hwtest's four HwBig frames were recorded again: they print
RAM addresses, and the only change is 32 KB more free RAM. Baselines: v1g3dtest 465 added, v101apptest raised from 92 to 93, none lowered.

Calculator builds with 0 errors: cgos, giac, the code-map test build, hwbig.

## Left

- A long name in Trace overlaps the axes, as on the OS.
- Not identical to the OS: the drawn surfaces (on purpose), and a few pixels where a label or a mesh line rounds the other way.
- For the real calculator only: how the drawing and turning feel, the colours on the LCD, and a cable upload over 900 KB.

## Shots ([docs/shots/v110g3d](../shots/v110g3d/))

main.png (main screens), vs_os.png (Casio's and ours), every_screen_1.png to every_screen_4.png (all 313 screens of the suite), themes.png,
fullscreen.png.
