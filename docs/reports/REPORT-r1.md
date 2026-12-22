# R1: Recursion app (branch r1)

New: `cgos/src/recur.c`, `recur_graph.c`, `recur_graph.h`, `cgos/tests/recurtest.py`, `recurharness.c`,
`recurvalues.py`, `recurref/` (51 screens from the real OS plus the keys that reach them), 2 images.

## Scores

| | before | after |
|---|---|---|
| Recursion frames from the scrape, pixel exact | 0 of 207 (placeholder) | **189 of 207** |
| Screens captured with emu.sh | none | **50 of 51** |
| Values (every term and sum against Python's exact fractions) | none | **2411 of 2411** |
| `recurtest` in baseline.txt | none | 2650 of 2669 |
| All other suites | baseline | unchanged, all at baseline |

CGOS.g3a: **743,156 -> 768,876 bytes (+25,720)**. About 23 KB is code (recur.c 16 KB, recur_graph.c 7 KB);
the rest is mostly the two images. The calculator build has no warnings. About 2,700 random key
sequences under ASan/UBSan: no crash or hang (run before the last two small changes).

The 19 screens that are not exact (44 pixels in all):
- 18 Catalog frames, 2 pixels each, at the panel's bottom corners over the tab bar. catalog.c draws its own
  panel and has no whole-frame option. The fix is a hook there, which this package does not own.
- `more/web-formula`, 8 pixels: the OS draws a leading minus typed in a formula as the short negative sign.
  That comes from the shared maths input, so I left it. (The line-form label over table and graph is exact.)

How the test rebuilds state: the scrape did not restart the app between sections, so each section is
replayed after keys that rebuild its starting state. For wf2, no frame shows the y window. The test types
one that puts y = 0 and one scale step on the rows the frames show, so **wf2 does not check the y mapping**
(wf3 and the web captures do). The emulator is currently a **US** unit (it was already like that;
Recursion is HOME key 5 there). Its Recursion screens use u, v, w too. On it, "DIV" typed a fraction
template, so the replays use FRAC. I switched ΣDisplay and Table with Graph on and back off. Its
Recursion formulas, table and View Window are left as my last capture had them.

## Done and checked against the real OS
- Sequence tab: all 7 type headers, row layouts for general and two-term types, first-term rows, editing,
  Setup (Type, First Term, Web Graph Start list), Tools, Delete All, Catalog > Recursion, Variable,
  the Settings lists.
- Table: 1 to 3 sequences, ΣDisplay columns and scrolling, 6-character cells, the formula label, the value at
  the bottom right (a fraction when a fraction went in, otherwise a decimal), Tools, Store List dialog,
  Delete Table?.
- Graphs: Graph Points, Joined, Phase Graph (two sequences), Web Graph step by step including the cobweb,
  View Window, arrow-key panning, graph Tools menu, Table with Graph before anything is drawn.
- Errors seen on the OS: No item is selected, Invalid Setting, Circular ERROR, Syntax ERROR. With CG100+'s
  Error Reasons setting on, a second line says why (CG100+ only, hidden in vanilla).

Values only (checked by the harness, no frame): three-term tables, the mixed types, u0/u1 combinations,
a table starting after the first term, a 999-row table, ERROR terms, the Circular/Syntax rules.

## NOT VERIFIED (built from the manual or Graph&Table, or my own choice)
- Rows and table for a three-term formula once typed in (the empty rows are exact).
- Phase Graph's pair menu (3 sequences) and its un / Σun menu with ΣDisplay.
- Web Graph with several sequences selected: the web follows the first one; there is no way to choose.
- Table with Graph: anything drawn in the graph half (dots only: no Joined or Web), and Switch Active
  Window (TOOLS after switching shows the table's Tools again, not the graph's).
- Trace on these graphs (my own: steps through the terms, shows n=, X=, Y=).
- Zoom: only Zoom In and Zoom Out, factor 2 about the centre.
- Typing in Table Setting and Web Graph Start (Graph&Table's entry dialog). A bad domain value is silently
  refused; Casio's message is unknown. An end more than start+998 is cut to it.
- "Argument ERROR" for a bad list number, "Memory ERROR", the "ERROR" table cell.
- The fraction's 10-character limit, and that changing Angle drops the table (ΣDisplay doing so is measured).
- DEL on a row, Delete Formula, Show V-Win Settings off.

## Left to do
- **Line Style is saved but the graphs always draw Normal.** Line Color works.
- **The graphs ignore Settings' Grid, Axes, Coord, Show Equation, Graph Simultaneously, Plot/Line Color,
  Sketch Line, Draw Type and Background** (the lists themselves are exact). ΣDisplay, Angle, Table with
  Graph and Show V-Win Settings work.
- Graph Tools: **Sketch opens nothing and Pan adds nothing** (arrows already pan). Fade I/O and the other
  Zoom items are missing.
- Variable Data > Recursion "R Result".
- Sequences are kept while CG100+ runs but are not saved to storage.
- FEATURES.md (outside this worktree) is not updated.

## Shared-file changes
**Some go further than the one-line wrappers the brief allowed. Please check them.** All are inert outside
Recursion, and gttest2, disttest and stattest scores are unchanged.
- `apps.c`: removed the line `STUB(recur_run, 6)`.
- `gt_graph.c`, wrappers: `gt_pointer`, `gt_full_marks`.
- `gt_graph.c`, **beyond wrappers**: flag `gt_bare_axes` (only set while recur_graph.c draws). It guards
  what the OS does differently here: no x/y letters (1 condition), y ticks kept on the left edge when the
  y axis is off screen (2 changed lines), and numbers that do not fit are left out (3 lines).
- `gt_graph.c`, **beyond wrappers**: `gt_value_hook`, a pointer plus one line in `gt_value_text`.
- `gt_setup.c`, wrappers: `gt_stroke_box`, `gt_stroke_list`.
- `gt.h`: declarations for the above.
- `tools/mkpacked.py`: added `recur_tabs` and `recur_execute` (`packed_assets.c` regenerated).
- `tests/baseline.txt`: added `recurtest 2650 2669`.

## For whoever owns Graph&Table
In the View Window, the real OS cuts values to 9 figures and 8 decimals; `gt_value_text` rounds to 8
figures. Seen in Recursion's frames: 0.02910052, 1.04761904, 35.7523809. Graph&Table very likely has the
same fault. I did not change it.
