# REPORT v200edges: rows cut off at the top and bottom of a page are drawn (CG100+ 2.0.0)

## In short

- **You now see the start and the end of what you are scrolling.** In Solver the bottom of the equation stays in view as you go down, and in
  System Manager the option at the bottom edge shows its top instead of white space.
- **It was in many places, and it is gone from all of them.** A script scrolls 72 pages, each as it is, with Full Screen, with Large Text and with
  both. 41 of them left a row's place white in at least one of these. Now none does.
- **One result page could not be scrolled to its last line** (an arithmetic series: "5b-3c=0" was never shown). It can now.
- The list animation moves the cut rows too.
- With the + off nothing changed.
- A step costs 2 to 5 % more on average, about one more row to draw.
- **Not run on a real calculator**: simulator, and the emulator with Casio's OS 02.20. Nothing was flashed, copied to a calculator, pushed or published.

![Solver before and after](../shots/v200edges/solver.png)
![System Manager before and after](../shots/v200edges/system-manager-full.png)

(Left before, right now, in every picture.)

## 1. Where it was

`tests/v200edgescan.py` scrolls a page a key at a time and lays each two frames over each other. The rows that moved say what must be at the
edge; three or more pixel rows missing there is a gap. The pages and their keys are in `tests/v200edges_pages.txt`.

| | pages with a gap (largest) |
|---|---|
| normal and Full Screen | Power Properties (26 px), Solver (40 px, top and bottom), Database (17), Formulae's pages and Must Know (37), Help, binomial tables, random number table, Python's shell, Circle and other form results, Newton-Raphson and Question results (40) |
| Full Screen only | System Manager, System > CG100+, Themes, Memory, Financial's list and forms, constants, the sciences' topics, lists and forms, My files, Prob Sim's list and set-up, Conics' list, Graph & Table's functions, Matrix and Vector lists, Distribution's set-up, Equation's degree and unknowns, the Working, the question forms (Circle, Projectile, Harmonic Form, series), Statistics' results and tests, Spreadsheet's forms |
| none | the history, menus and other popups (Settings, Catalog, Question, search, TOOLS), 3D Graph, Dynamic Graph, the lists that end on a whole row |

Large Text changed nothing: the same pages had it. Notes and tables in My files had a cut first row that was white.

**Left as Casio has them:** tables with a fixed line under them that shows the cell's value (Spreadsheet, Graph's and Recursion's tables, matrices, the
statistics lists). Their page ends at that line, on a whole row.

## 2. The fix

Three ways were considered:

- **A page limit in every drawing function.** gint's have none, and a dozen loops here write pixels themselves: each one missed would be a
  new fault.
- **Drawing the page elsewhere and copying the part that shows.** Right by itself, but 170 KB more memory and every page drawn twice.
- **Chosen: `page_row()` and `page_row_end()` around each row** (`src/edge.c`). A row that only partly fits is drawn whole, and the few pixel rows it
  covers past the edge are kept first and put back after. It works with anything that draws, a whole row costs nothing, and the title, the
  tabs and fixed lines can't be harmed.

Each list's loop now asks `page_row()` whether to go on; that is the one place that knows the + (off: whole rows only, as Casio's). The lit row is
always whole, as before. Lines of the Working and tall fractions are cut the same way.

Found on the way: Graph & Table drew bits of a row and of its buttons under the tab bar, on the black edge round the screen (also before). Gone.

![Power Properties](../shots/v200edges/power-properties.png)
![Database](../shots/v200edges/database.png)
![Formulae](../shots/v200edges/formulae.png)
![Circle: 3 Points](../shots/v200edges/circle-result.png)
![Question's result](../shots/v200edges/question-result.png)
![Prob Sim's set-up, Full Screen](../shots/v200edges/probsim-setup-full.png)
![Help](../shots/v200edges/help.png)

## 3. The + off

The 72 pages' keys with the + off give the very frames they gave before (`tests/v200edges_vanilla.txt`, written by the simulator from before), and the suites
against Casio's own frames are where they were.

## 4. Speed and the animation

- costtest: 579 keys, the same 18 above the old baseline as main has, none more. The largest rise is 5 %.
- Pages with cut rows: 2 to 5 % more for a step on average. The worst one is 17 % (Formulae, a tall fraction at the edge).
- `menuanim.c`: the list's slide takes the cut rows along at both ends. A cut row at the bottom of Full Screen first made it miss the scroll
  and fade instead (v200animtest found it). Solver's and Formulae's pages now slide where they jumped or faded.
- The last picture of each animation is the frame without it (v200animtest).

## 5. Checked

- **`tests/v200edgestest.py`, 656 checks:** no gap in 72 pages x 4 modes and each did scroll; title, tabs and the edge round the frame untouched; the + off
  as before; four slides, step by step. The simulator from before fails 110 of the gap checks.
- **The other suites' frames:** 199 recorded pictures changed, and the checksums and page texts that go with them. They were not just recorded again: 3,127 runs of those suites
  were made with the old and the new simulator side by side, and every pixel that differs was blank page before (in themes and My files checked on the pictures). The
  exceptions are the series page above, and one pixel row over the tabs that a line used to spill into.
- **Two checks changed:** ux8test compares four rows less (the next line's top is there now), and v110searchtest lets Full Screen show one row more.
- **Memory:** all pages in three modes with an address checker: nothing written outside the screen.

## 6. Size

The new code took the add-in 1.8 KB over what the loader copies to RAM. The text that is unpacked after the first screen was packed in pieces that
knew nothing of each other. Each may now refer back to the ones before it, which are in memory by then: **10 KB smaller, no slower to
unpack** (`lib/coldlink.py`, `tools/deflate.py`, `src/inflate.c`, `src/coldstr.c`). About 9 KB are free again on this branch. This was done before the note
that v200core makes the room; if its parts replace this, nothing else here depends on it. v200crash, 128 bytes over when it was merged with main, should fit after this branch (not built
together here).

`lib/coldlink.py` is part of the add-in base: the SDK's copy needs the same change if it has the file.

## For Criftal

`sci.c`: only the loops of its form, result, page and list ask `page_row()` now (14 lines). Nothing else of the sciences was touched.

## Still to be seen on a real calculator

In DEVICE-TODO.md: the cut rows in Solver and System Manager, and a held DOWN there.
