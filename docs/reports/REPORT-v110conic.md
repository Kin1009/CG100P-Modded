# REPORT v110conic: Conic Graphs (HOME badge 8) for CG100+ 1.1.0

Branch v110conic (worktree ~/dev/cg100-addins-v110conic), with main merged up to 0530e9ce (v101geom2). No other repo was
touched, so there are no v110conic branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published;
cgemu was only run. Inbox (~/dev/cg100/inbox-v110conic.md), one note, acted on: "commit the earlier work, then merge
main (v110merge2, v110geom) before going on" (f68b3430, then cafbd709).

The whole app is built; no follow-up brief is queued. What is still not identical to the OS is listed under "Left".

## 1. The app

What was wrong: HOME 8 opened "Coming in a future update.".

What changed (cgos/src/conic.c, conic_graph.c, conic.h, conic_art.c; hooks in gt_graph.c / gt.h):
- **Type and Equation**: Cartesian (9 forms), Polar (15), Parametric (6): 30, not the brief's 16. Casio's pictures, the
  list's scroll bar, the four tabs with PREVTAB / NEXTTAB.
- **Setup**: the form, its picture in the line colour, the coefficients (one value per letter for every form, as the
  OS), the conditions (A≠0 ...), Execute, "Invalid Setting", Line Color. Values show ten characters, below 0.01 and from
  10^10 as six and a power; editing shows all fifteen digits.
- **View Window prompt** before the graph; not asked again while nothing has changed since it was drawn (measured).
- **Graph**: Graph&Table's own window, not a copy: gt_graph.c calls the conic through hooks for the curve, the tabs, the
  labels and the T,θ range. Graph Solve (Focus, Directrix, Vertex, Axis of Symmetry, Latus Rectum,
  Eccentricity, intercepts, Center, Radius, Asymptotes: whichever the form has), Trace, Zoom (Auto too), Sketch, View Window, Modify, Pan, Fade.
- **Storage**: form, values, colour and window are kept (CG100P.VAR, app 19); a switch-off in the graph comes back to it.
- **Settings** in the app as the OS's, also from Settings search.

How it was checked:
- **v101conictest** (new): 1,058 key sequences against frames of OS 02.20 (the 124 scrape frames and others
  measured in cgemu; 637 pictures), Setup, all forms, every Graph Solve, Trace, Zoom, Modify, Pan and Sketch: **1054 of 1182 identical**.
- **v110conictest** (new): 109 of 109: opening, vanilla, search, every theme with the readability check, Full Screen,
  storage, focus / directrix / latus rectum / eccentricity / radius worked out by hand, bad values.
- The calculator build in cgemu: list, Setup, View Window, graph, Tools, Trace, and off/on in the graph, all as in the sim.
- Speed there, key to finished frame, OS beside CG100+ (cgemu --raw, 20 ms samples): Execute **180 ms** (OS 480), Trace
  180 (220), a pan step 160 (500), changing tab 20 (80).

## 2. Finding it

HOME's cell and search: CONIC, PARABOLA, HYPERBOLA, ELLIPSE, FOCUS, DIRECTRIX, ECCENTRICITY list the app. Settings
search has its nine rows, only with CONIC typed (CONIC GRID), after all the others, so no other search list moves
(opt1test). No tour line was added: the app has its own named cell on HOME's first screen, and the search leads to it.

## 3. The 2 MiB budget and the start

What was wrong: with the app the build did not fit (first 9,888 B over the add-in's ROM region, then 19.7 KB over
2 MiB; 14.9 KB over again after v101geom2).

What changed:
- The apps' pictures, HOME's icon strips, the popup panels and Prob Sim's sprites are zlib instead of LZ (tools/mkpacked.py,
  mkraw.py, mkpsanim.py). Every packed picture was decoded and is identical to main's.
- Unpacking them at the start would have made CG100+'s HOME later. So all but HOME's first screen (mkpacked's **REST**
  set) are now unpacked **right after HOME's first frame**, before its first key, or before a resumed app or the welcome
  tour (assets_unpack_rest). v101geom2's eight still unpack when first drawn.
- **CGOS.g3a: 2,093,968 B** (3,184 B under 2 MiB). Cold start to HOME: **2325 ms** in cgemu (the test's limit 2420);
  after switching on outside CG100+: 750 ms.

How it was checked: v103powertest 42 of 42 (every power path frame by frame), v110conictest's two "start:" checks, opt1test.

## 4. Themes

The lit Setup row had a white sliver at its right end in dark themes (the pencil's mask had some of the page in it), and the
lit list row's curve came out in dots in Casio Unlocked, Amber, Blueprint and High Contrast Dark (one of the three blues Casio
dithers it with is also its fill colour, which the themes map apart). Both fixed; the dots have a test in every theme.

## Tests changed

- v101apptest: Conic Graphs is built now, not a stub (88 -> 89 checks).
- v110mergetest: its list of zlib pictures has the new ones. opt1_packed.txt: those pictures' packed bytes (same pixels).
- v110geomtest: "Geometry's settings rows come last" now leaves out Conic's, which follow them.

## Suites and builds

`cd cgos && tests/run.sh` after the merge, with all builds present and go on PATH: **ALL AT BASELINE**. Calculator builds, 0 errors:
CGOS.g3a, CGOS-giac.g3a (5,181,852 B), hwbig, the codemap test build.

baseline.txt: v101conictest 1054 1182 and v110conictest 109 109 (new), v101apptest 89 89; none lowered.

## Left (128 of the 1,182 frames)

- Most: 1-14 px at a curve's end, at an asymptote or at a label.
- Four or so of the scrape's frames were recorded with settings left from an earlier session; they are most of the
  54,262 differing pixels.
- Where a kept point's label goes: one state puts (0,-2) on the other side of its point.
- An x Dot value under 0.01 in the View Window shows 0.005291 (OS 5.291×10⁻³); Graph&Table's readouts do the same.
- No A-level extras (exact answers, working lines) were added to Graph Solve: it gives Casio's decimals.

## Shots (docs/shots/v110conic/, all looked at)

main.png (24 screens), fullscreen.png (the same in Full Screen), themes1.png and themes2.png (list, Setup, Graph Solve and
Modify in every theme), daily.png (power-off, HOME, HOME in Full Screen, searches, large values).

## DEVICE-TODO (v110conic lines)

A form end to end, the start after a reset, HOME's last icons, off/on in the graph, a dark theme.
