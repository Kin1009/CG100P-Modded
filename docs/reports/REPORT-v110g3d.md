# REPORT v110g3d: 3D Graph (HOME badge 9) for CG100+ 2.0.0

Branch v110g3d (worktree ~/dev/cg100-addins-v110g3d), with main merged up to bf74896e (v110edexcel). No other repo was touched, so there are no v110g3d
branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published; the emulator (cgemu) was only run.
Inbox: one note (22 Dec 00:56, faster builds: commit and merge main). Done.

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
docs/shots/v110g3d/vs_os.png has Casio's and ours side by side for the same keys.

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
Also fixed for every app (theme.c): the arrow beside the last lit tab was left in the wrong colour in some themes.

## 5. Popups, all apps

In a popup opened by "Type:", RIGHT, LEFT and TOOLS do nothing, as measured on the OS.

## 6. Room: the 2 MiB limit (other lanes: please read)

What was wrong: with this app and Financial in, CGOS.g3a was over 2 MiB.

What changed:
- **CMakeLists.txt**: one set of size flags and link-time optimisation for nearly every file. The flags must be the same in every file,
  or nothing is inlined between them. The files left out are listed there with the reason.
- **Text**: Financial's COLD idea now covers every link-time optimised file: 169 KB is kept as 63 KB. It is unpacked before main() (coldstr.c), so a new file
  needs nothing special.
- **gint's own start** compares strings before anything can be unpacked. An earlier try packed those too, and CG100+ refused to start in
  the emulator while the simulator was fine. lib/coldlink.py now leaves that unit's text alone and stops the build if it is ever packed.
- **Start time**: unpacking all the text first made HOME appear 110 ms later than v103powertest allows. inflate.c has a quicker decoder now
  (checked on the host against zlib: 6,000 streams right, 24,000 damaged ones without a bad read, under ASan). HOME after ON is at
  825 ms; the limit is 840 ms.
- **Static RAM**: the unpacked text takes 100 KB more, so two buffers (32 KB cable uploads, 16 KB battery log) and this app's arrays moved
  to the heap.

Now: CGOS.g3a is 2,077,120 B, 20,032 B free. Static RAM ends at 0x08170570; it has to stay under 0x0817C000, where gint's stack begins.
v1fintest's section 7 checked the older scheme (unpacked after HOME); it now checks this one, with the same number of checks.

## 7. The power cut

The computer lost power about 02:50 on 22 Dec. This branch's last commit and 10 other objects were left empty. They were backed up to
~/dev/cg100/backup-v110g3d-crash/ and the 11 empty objects moved out of the shared .git/objects; the commit was made again from the
files. git fsck was clean afterwards, and no other branch was touched.

## 8. Suites and builds

All 152 suites of tests/run.sh at baseline or better, after merging main. In the last full run 151 were; v110mergetest failed one check, which
quoted a line of the old inflate.c. Its text was updated and that suite rerun alone (36 of 36); no product file changed after the run.
Checks reworded because the code they quote changed: batlogtest (ring now allocated), v110mergetest (10-bit table), v1fintest section 7,
v110geomtest and v110conictest (3D Graph's settings rows come after theirs). v1hwtest's four HwBig frames were recorded again: they print
RAM addresses, and the only change is 32 KB more free RAM. Baselines: v1g3dtest 465 added, v101apptest raised from 91 to 92, none lowered.

Calculator builds with 0 errors: cgos, giac, the code-map test build, hwbig.

## Left

- A long name in Trace overlaps the axes, as on the OS.
- Not identical to the OS: the drawn surfaces (on purpose), and a few pixels where a label or a mesh line rounds the other way.
- For the real calculator only: the lines "v110g3d" in ~/dev/cg100/DEVICE-TODO.md.

## Shots (docs/shots/v110g3d/, all looked at)

main.png (main screens), vs_os.png (Casio's and ours), every_screen_1.png to every_screen_4.png (all 313 screens of the suite), themes.png,
fullscreen.png.
