# REPORT v110dyna: Dyna Graph (HOME badge A) for CG100+ 1.1.0

Branch v110dyna (worktree ~/dev/cg100-addins-v110dyna), with main merged up to f4f1aa41 (v110fixes). No other repo was touched,
so there are no v110dyna branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published; cgemu was only run.
Inbox (~/dev/cg100/inbox-v110dyna.md): the file never existed, so no notes.

The whole app is built; no follow-up brief is queued. What is still not identical to the OS is under "Left".

## 1. The app

What was wrong: HOME A opened the "Not built yet" stub.

What changed (new: cgos/src/dyna.c; hooks in gt_func.c, gt_setup.c, gt_graph.c, gt_sketch.c, conic.c, math2d.c):
- **Function tab**: Graph&Table's own list and functions (shared, as on the OS), with Dyna's header, Confirm, shorter Tools,
  three types and the built-in functions. Each app keeps its own Select switches.
- **Setup tab**: the functions, Variable (which letter moves), the other letters' values, Execute.
  Tools: Range (Start, End, Step), Speed (Stop&Go, Slow, Normal, Fast), View Window. Settings: Looping, Locus and the graph's.
- **The graph**: "One Moment Please", then the values there and back ten times, or for ever with Looping. AC stops it. Stop&Go:
  LEFT / RIGHT. Locus leaves every curve on the screen. The letter is left at the last value shown.
- **Errors** as the OS's: No item is selected, Invalid Setting, Syntax ERROR, Memory ERROR (from 64 steps).
- **Kept** over an exit (CG100P.VAR, app 20): tab, letter, Range, Speed, Select.
- **With CG100+'s extras only**: BACK and HOME also leave a moving graph (on the OS only AC does), and up to 999 steps are
  allowed. No working lines or exact answers were added: the app only draws.

How it was checked:
- **v1dynatest** (new, in run.sh): 422 of 429. Frames against OS 02.20 (90 from the scrape, the rest measured in cgemu;
  tests/v1dyna_ref), a long list's scroll bar row by row, the moving graph's timing, storage, search, every theme with the
  colour check, Full Screen.
- **The calculator build in cgemu** (20 ms samples, Fast): from Draw to the first picture 200 ms (OS: over 2.5 s for the same
  graph), then a picture every 560 ms as the OS; the same pace with four functions (first picture 340 ms).
- Shots, all looked at (docs/shots/v110dyna/): main.png, vs_os.png (OS beside CG100+), themes1.png, themes2.png, fullscreen.png, search.png.

## 2. Finding it

HOME's named cell, and search: DYNA, DYNAMIC, VARY, VARYING, FAMILY, COEFFICIENT. Settings search has its ten rows, only with DYNA typed
(DYNA LOCUS), after all others, so no other search list moves (opt1test). No tour line: the cell is on HOME.

## 3. Found on the way in Graph&Table and Conic Graphs, fixed

Each was compared with the OS in cgemu, or with the other apps for Full Screen. Each has a test in v1dynatest, except EXE in
Conic's own Setup: it is the code of Dyna's Setup, which is tested.
- **Function list, more than six lines**: the OS shows a scroll bar; CG100+ had none. The OS counts lines of 24 pixels, and shows the
  bar by the number of rows and buttons, not their height.
- **The fifth function's colour box** (black) was solid white while its row was lit.
- **Viewing Setup > View Window** has no Draw row on the OS (vanilla only; with the extras it stays).
- **Tools > Line Color**: the row behind the popup keeps the old colour until it closes.
- **EXE on an empty value** stays in the field (Graph&Table's forms and Conic's Setup).
- **Full Screen, Conic Graphs**: the tab bar ended 12 pixels short, in white, with a white line under it; in dark themes the
  first page's tab bar had the wrong colours. Dyna Graph shares this bar.

## 4. The 2 MiB budget

What was wrong: the build was 6,976 B over 2 MiB, and still 4,884 B over after main's own savings (v110fixes).

What changed: the packed pictures and the Catalog's help text are now made by 7-Zip's deflate (cgos/tools/deflate.py), about 10 KB
smaller; the format and the unpacking on the calculator are the same. Without 7z installed the tools fall back to zlib and say so.
**CGOS.g3a: 2,091,608 B** (5,544 B under 2 MiB).

How it was checked: the 79 pictures of packed_assets.c were decoded and are identical to main's; the packers check the others as they
write them. v103powertest (the start's timing) and opt1test are at baseline.

## Tests changed

- v101apptest: Dyna Graph is built now, not a stub (89 -> 90 checks).
- v110geomtest, v110conictest: "their settings rows come last" now allows Dyna's after them.
- opt1_packed.txt: the pictures' packed bytes (same pixels, see 4).

## Suites and builds

`cd cgos && tests/run.sh` after the merge, with all builds present and go on PATH: **ALL AT BASELINE**. Calculator builds, 0 errors:
CGOS.g3a, CGOS-giac.g3a, hwbig, the codemap test build. baseline.txt: v1dynatest 422 429 (new), v101apptest 90 90; none lowered.

## Left (7 of v1dynatest's frames)

- 5 graph frames, 2 to 78 px: where a steep curve's pixels fall (tan, x³), drawn by Graph&Table's code.
- 1, 8 px: the small picture in the colour box of an inequality row (Graph&Table's).
- 1, 2 px: the blue arrow at the end of a row too long for the screen (Graph&Table's).
- Seen, not changed: Graph&Table's own graph label writes x³ where the OS writes x^(3).
- Not tried on a real calculator: the lines are in ~/dev/cg100/DEVICE-TODO.md.
