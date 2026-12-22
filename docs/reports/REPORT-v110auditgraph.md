# v110auditgraph: the graph apps before 2.0.0 (Graph&Table, Geometry, Conic Graphs, Dyna Graph, 3D Graph)

Branch `v110auditgraph`, from main, main merged back in (with v110python and v110colour). **It also carries v110g3d**: main
has no 3D Graph yet, so merging this branch brings that app with it (its report is `REPORT-v110g3d.md`). No other repo was
changed. Nothing was flashed, copied to a calculator, published or pushed.

Inbox: one note (22 Dec, the parts Criftal's agents do). Acted on: none of those parts touched, small edits only in the
shared files, main merged, both sides kept.

Pictures, all looked at, in `docs/shots/v110auditgraph/`:
[before-after-1.png](../shots/v110auditgraph/before-after-1.png) and
[before-after-2.png](../shots/v110auditgraph/before-after-2.png) (main, this branch, Casio's OS, the same keys) and
[themes.png](../shots/v110auditgraph/themes.png) (**the everyday screens** in Light, OLED, Femboy Dark, a custom theme and Full
Screen).

New suite: `cgos/tests/v110auditgraphtest.py`, **428 of 428; main scores under 10 on it**. 410 of its checks are frames of
the real OS 02.20 (the emulator) that CG100+ did not match before (55 of them in 3D Graph, which main does not have).

## 1. What was wrong and is fixed, worst first

### Wrong or missing answers
1. **Table and Trace said ERROR for a value of 10⁹ or more** (y=eˣ from x=21). They show it, as the OS.
2. **x-Cal missed answers or gave a wrong one.** It finds every x in the window.
3. **SHIFT 7 (π) gave 7** wherever a number is typed into a graph: Table, Trace, ∫dx bounds, Tangent, Normal, View Window
   and Modify. sin, √, eˣ and letters did nothing there. Every key that types now starts the number, as the OS.
4. **∫dx with the upper bound typed first**, bounds where the graph has no value, and the shaded part outside the window: as the OS.
5. **CG100+'s own "Area=a+b=total" line** ran off the screen with long parts. It shortens them, then shows the total alone.
6. Modify > Tools > Copy copied the letters; the OS writes their numbers in and leaves the copy undrawn. It also refused a
   row that was not drawn; the OS copies over it.

### Crashes and lost work
7. 3D Graph: a surface with an empty row read past its table (found by the memory checker).
8. **A row half typed was lost at HOME.** It is there on return.
9. Going to the Function tab and back with nothing changed lost the graph's sketches and marks.
10. AC on the Table, and Tools > Delete > Table, ask "Delete Table?". The second deleted without asking.

### Keys that did nothing, or the wrong thing
11. **The Table tab.** An x is typed on the bottom line, not in a box; an impossible value says so (it was ignored); OK and EXE
    open the View Window with Draw; DEL deletes the row; Edit starts from the value there.
12. **Graph Points** belongs to the Table tab: the tab bar, next and previous tab, its own Tools list (no Graph Solve, no
    Modify), dots of Casio's size, Trace and Tangent going from row to row.
13. With + off, TOOLS was dead on the graph after Draw Graph (a fault of this branch, never on main).
14. SHIFT or ALPHA and then a digit in a list picked a row. It does nothing, as the OS.
15. AC, TOOLS and SETTINGS close every open list, not one.
16. Conic Graphs opened VARIABLE and CATALOG on a value; the OS ignores them (with + on they still open).
17. Linear Equation, Table Setting, 3D Graph's templates (TOOLS, arrows) and Modify (EXE opens the value): as the OS.
18. With + on: ∫dx, Key Points and Inverse did nothing with only r= or an equation drawn. They say "No Graph, Type a y=
    function first".

### Looks
19. **Table numbers longer than six characters ran over the next column.** 1.23ᴇ7, -1.2ᴇ5, as the OS.
20. Under 0.01 and from 10¹⁰ the readouts, the Table and the View Window use an exponent (5ᴇ-3), as Casio's Norm1. **This is
    with + on too**: 0.005 on a graph now reads 5ᴇ-3.
21. A fraction typed in a Conic, Dyna or 3D value lay over the next row or under the tab bar. The line is flat (1⌟2), as the OS.
22. Powers, fractions in exponents, Σ, ∫, log bases and tall brackets sit where the OS puts them. Four giac frames were
    recorded again for this (powers moved by 1 pixel).
23. Geometry: functions up to 95 characters, on one line; errors over the box; New asks only when something is drawn.

24. **OK on a Graph Solve answer now leaves its red point and coordinates on the graph after BACK**, as the OS. They vanished.
25. Those coordinates, and Trace's, go where the OS puts them, clear of the curves and axes: 62 of 64 points measured on 11
    sets of graphs. A point below or above the window is not drawn.

## 2. What was tried

* Every screen, tab, list and tool of the five apps by keys from HOME, beside the real OS in the emulator: **1,611 steps in
  145 walks**. Main matches 878, this branch 1,458. About 300 more single screens for the keys above.
* Awkward cases: empty, huge, tiny and wrong input; leaving half way and back; power off half way; + off; Full Screen; Light,
  OLED, Femboy Dark and a custom theme.
* Where features meet: search into each app and BACK, HOME and back, Undo and Redo, power off in the middle, themes in Modify.
* 6,500 random key runs on the merged code in a simulator that checks memory: no crash, no hang. Its one note, a harmless
  shift of a negative number in `theme.c`, is gone.

## 3. Checks

@@CHECKS@@

## 4. Left, and why

* 153 of the 1,611 steps still differ: HOME's app order (UK and US), single dots of steep curves, frames caught while the
  emulator was busy, and the small things below.
* The coordinates of a kept point can still be on another side than the OS's: 2 of the 64 points, on a steep falling curve,
  and one Intersection of three crowded graphs.
* The ×10 typed on a value line is a slightly different drawing from the OS's.
* A value line too long for the screen shows CG100+'s blue arrow; the OS shows none.
* No grid line across when no x mark is in the window: the OS leaves the horizontal ones out too, CG100+ draws them.
* y=1234567890123x: the OS draws an upright line at 0. CG100+ stops a curve at 10⁹ and draws nothing; Trace and the Table are right.
* SHIFT TOOLS on a graph hides the tab bar on the OS and does nothing here.
* HOME during Trace, then back: the OS is still in Trace, CG100+ shows the graph (main the same).
* Modify > Copy with 2A in the row writes 2(3)x; the OS puts brackets round it. The same value.
* Conic Graphs has no Undo (nothing happens); that would be a new feature.
* The r= and parametric Graph Points were not compared with the OS.

**Seen elsewhere:** v110filestest needs an installer with `fromcalc`, and no built one is left in the installer folders. It was built
in /tmp from the v110files commit and given with `CU_INSTALLER`. Without it the suite scores 39, under its baseline of 42.

**For Criftal:** nothing seen in those parts.

## 5. Only a real calculator can show

Nothing here was run on a real calculator. The lines are in `~/dev/cg100/DEVICE-TODO.md` (v110auditgraph): speed of the Table and
Trace, the small ᴇ on the LCD, the half-typed row after a power off.
