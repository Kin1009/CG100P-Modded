# REPORT-g1: Graph&Table function types (branch g1)

The session budget ran out early, so this is a partial package. Everything listed as done was committed with run.sh green.

## Scores (cgos/tests/run.sh)

| suite | before | after |
|---|---|---|
| gttest2 | 223 of 238 | **348 of 453** (the suite now replays all 453 Graph&Table entries; 238 of them are wf*, 215 are survey*) |
| simtest | 261 of 273 | 261 of 273 |
| disttest | 226 of 226 | 226 of 226 |
| eqtest | 239 of 239 | 239 of 239 |
| stattest | 473 of 488 | 473 of 488 |
| evaltest | 20057 of 20066 | 20057 of 20066 |

wf frames: 224 of 238, up from 223 (wf5/function/settings/open now passes). Survey frames: 124 of 215.
baseline.txt now has gttest2 at 348 453 (set with `score.py --update`).

CGOS.g3a: **528596 B before, 535708 B after** (+7112 B). The split cost 140 B. The rest is the new menus, the badge and stroke art (copied from stat.c, see "left"), the function types and the shading.

## Done

1. **The split, with no behaviour change** (commit 96b40e8). gt.c became gt_func.c (Function tab and key loop), gt_graph.c (Graph tab and graph-window helpers) and gt_table.c (Table tab), plus gt.h. The gttest2 output was byte-identical to before the split. State and helpers used across files now have a `gt_` prefix. gt.h exports the View Window (gt_xmin..gt_yscl, gt_view_window), the mapping (gt_sx/gt_sy/gt_col_x/gt_row_y), gt_curve_line, gt_trace, gt_zoom, gt_sketch, gt_pan, gt_gsolve and gt_ask_number, for Recursion, Conic, Dyna Graph and Statistics to use.
2. **The SETTINGS list (gt_setup.c)** on all three tabs. It has all 21 rows (Angle .. FORMAT Key), with badges F-K, the colour swatch and the stroke box, and every sub-list: Angle, Ineq Region Type, Grid, Axes, Plot/Line Color, Sketch Line, Draw Type, Complex Mode, Display, Fraction Result, Background, ×10 Key and FORMAT Key. Each sub-list opens on its first row with a check on the current choice. BACK returns to the list at the same row. Exact against survey*/tab0/settings/* and tab2/settings/* (every scraped row and sub-list).
   - Behaviour change: SETTINGS on the Function tab now opens Settings, as the survey frames show. It used to open the View Window.
   - Angle, Show V-Win Settings, Derivative and Ineq Region Type take effect. The other rows only store their choice (gt_set).
3. **Function-tab Tools.** On a defined row it has 7 rows: Select (toggle), Change Symbol (= > < ≥ ≤), Line Style (Normal/Thick/Broken/Thin/Dot), Line Color (7 colours), Built-In Function (7 templates listed), Linear Equation (templates) and Delete. An empty row keeps the 3-row menu. BACK from a sub-list returns to Tools. Exact against survey*/tab0/tools/* and survey2/tab0/tools/1>,2>,3>,6>.
4. **Line Color is used everywhere.** Each function's colour now drives its box on the Function tab, its row label while editing, its curve, its Trace label and its table column. New rows get blue, red, green, magenta in turn, as before.
5. **Setup menu** (header row → OK): Type / View Window / Set Table Domain, and the 12-entry Setup > Type list. The Setup menu is exact against the live OS. In the Type list the y= and y-inequality rows match; r= and X= are off by about 50 pixels each (see NOT VERIFIED). The type picked applies to rows entered afterwards, as the manual says.
6. **Function types.**
   - Each row has a type and relation (y=, r=, Param, X=, y>, y<, y≥, y≤, X>, X<, X≥, X≤). Row labels are r1=, Xt1=/Yt1=, X1= and y1>.
   - XTT types x, θ, T or Y depending on the row's type. A Param row is edited Xt first, then Yt, and shows on two lines.
   - Graphing: r= plots over θ from the View Window's T min..max in steps of T pitch, with θ in the angle unit. Param plots (Xt(T), Yt(T)). X= is drawn row by row.
   - Inequalities are shaded on every other pixel in the function's colour: Union shades each region, Intersection only where all of them hold.
   - Trace, G-Solve and the table use y= rows only (helper gt_yfn).
7. **Delete Formula and Delete All** go through `fn_delete()`, which also frees a Param row's second expression.
8. **gttest2.py** now replays the survey frames. Before replaying, it puts back the state the scrape had: the three functions, Table Start -2 / Step 0.5, and the cursor on y1.
9. Full Screen (`SIM_FULL=1`) still renders. There is no frame to check the new parts against.

## NOT VERIFIED (no frame, or the emulator not checked)

- **Setup > Type list:** "r=" and "X=" are bold-italic glyphs on the OS. I could not find their codes, so they show as plain letters.
- **The "Type: y=" header:** it is still the fixed picture and does not change with the chosen type.
- **Function-tab labels:** r1=, X1=, Xt1=/Yt1= and the >, <, ≥, ≤ signs on rows. ≥ and ≤ are font codes 0x12 and 0x10, and that guess is not checked.
- **Graphs:**
  - The pictures of r=, Param and X= graphs.
  - Inequality shading: the pattern, the colours, Union vs Intersection, and dashed boundaries for strict inequalities, which are not drawn.
- **Line Style on curves:** it is stored and shown in the menu, but curves are still drawn Normal.
- **Select off:** it is stored and the graph skips the row, but the box on the Function tab does not change yet.
- **Unbuilt actions:** the Built-In Function templates and Linear Equation (templates) are listed in their menus, but picking one does nothing yet.
- **Settings > Display:** the Fix and Sci sub-lists.
- **Survey frames on the Graph tab** (about 70): the scrape had a View Window I could not reconstruct (x 0..11, y unknown) and Grid=Line. These frames still fail.
- **Catalog** (15 frames) and FORMAT/VARIABLE on survey tabs 1 and 2 were not looked at.

## Shared files

No shared file was edited (no line added to eval.c, popup.c, os.h, stat.c or any other shared file).

## Left to do

- **DEL and AC on the Function tab:** DEL deletes the row and AC deletes all (manual). Not wired; I could not confirm on the emulator whether a confirmation dialog appears.
- **Built-In Function and Linear Equation templates:** inserting them, including the ax+by+c=0 and y−y1=m(x−x1) forms.
- **The rest of the function inputs:** composite functions (y1(y2)), list parameters ({1,2,3}x², [A=1,2,3]) and domain forms (x², [0,2]).
- **Drawing settings:** Line Style drawn on curves; Grid=Line (cyan) and Axes/Label/Coord, which the graph does not use yet.
- **Types elsewhere:** Trace, G-Solve and the table for r= and Param; the Invalid Graph Type error for X=.
- **The survey Graph-tab frames:** they need the scraped View Window, which could be found by asking the emulator.
- **Size:** gt_setup.c repeats stat.c's badge_fk, stroke_art and the fraction art (about 1.2 KB). They should become one shared copy (popup.c or a new art file); that needs the owners of stat.c and popup.c.

## Commits

96b40e8 split · c14c07e Settings + Tools menus · 67fe5aa Line Color, survey replay · f9be584 function types and inequalities · (final) Setup menu, report, baseline
