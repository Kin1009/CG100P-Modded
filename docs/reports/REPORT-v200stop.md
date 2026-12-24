# REPORT v200stop: AC stops what takes long, and the ring turns meanwhile (CG100+ 2.0.0)

Branch v200stop. No other repo was touched. Nothing was flashed, copied to a calculator, pushed or published. Everything here ran in the
PC simulator or in the emulator (Casio's OS 02.20, both builds): **none of it was run on a real calculator**.

**Size: after the merge with main (which now has v200kinbig) the normal build is 6,192 bytes over what the loader copies to RAM**, so the build
stops there. As the newest inbox note says, nothing was squeezed or dropped for it: v200join merges this branch once v200core has made room.
Just before that merge (commit 918b4f8b0) the build had 16,216 B left; this job's code is about 7 KB. Two inbox notes came in, both about size (23 and 24 Dec); the newer one was followed.

**Was:** once CG100+ had started on something long, no key was looked at until it was done. A solve that found nothing kept the calculator
busy for minutes, and the only way out was RESTART. Nothing on the screen said that it was working.

**Now:** AC ends the work of every app, the message "Break" comes at once, and what was typed is still there. While it works, Casio's ring of
dots turns at the right of the status bar.

![9999 sines being added up, before and now](../shots/v200stop/sum.png)
![AC: Break; the line stays, the cursor where Casio puts it](../shots/v200stop/sum-stopped.png)

## 1. What Casio does (OS 02.20, measured in the emulator)

- The ring is there 3 to 5 ms after EXE, 30 x 22 pixels at the right end of the status bar, and turns a quarter once a second.
- **Calculate:** "Break" over the dimmed screen, without the cursor. The line stays, and the cursor is put before what was being worked out.
- **A graph:** Break over the grid and the curve so far, without the tab bar. The next key goes to the Function tab. Graph Solve: Break over the graph alone.
- **3D Graph, Dynamic Graph:** Break over "One Moment Please"; then the Function tab, or Setup with Execute lit.
- **Distribution's graph:** Break over the graph without its readouts; then Setup with Execute lit.
- **Probability Simulator:** Break over the Result, with the trials done so far counted.

17 frames are kept in `cgos/tests/v200stop_ref/`, with the ring's four pictures.

**Not as Casio's, on purpose:** the ring comes after 0.1 s, not 4 ms, so a quick answer does not flash it. This holds with the + off too: it
is a matter of milliseconds, and no screen that stays is different.

## 2. One place for it

`cgos/src/busy.c`, described in `os.h`: `work_begin()`, `work_stop()` in the loops, `work_end()`, then `work_break()`. The key is seen by
the timer's interrupt every 16 ms, so a short tap between two looks counts too. The evaluators (Calculate's, the exact maths, whole numbers
and giac) ask by themselves and fail at once after AC, so the loops above them run out and give back their memory. Whoever began the work throws the half
answer away. That AC does nothing else: it does not clear the line or leave the app. SHIFT AC stops the work and switches off, without a message.

The ring is drawn by `busy_draw()` only. The copies in 3D Graph and in Python are gone. It goes to the display alone: the picture in memory,
perhaps half a graph, is not touched, and nothing else is sent between two turns.

![Amber; OLED in Full Screen](../shots/v200stop/themes.png)
![Beside One Moment Please, whose bar is drawn again and again: it stays there, as Casio's](../shots/v200stop/graph-3d-ring.png)
![A graph and a 3D graph, stopped](../shots/v200stop/graph-3d.png)

## 3. What takes over 0.3 s, app by app

Times on the emulated calculator, the slowest I found in each app. **Before**, AC did nothing in any of them: the wait was the whole time.
**After** is from pressing AC to the last frame of "Break", whose box takes about 0.1 to 0.25 s to open; the work itself is over within about 20 ms
in the ones I looked into. AC was pressed at 35 % and at 70 % of each of 106 works (212 runs); the slowest was 0.42 s, not counting
two where SHIFT was on and AC switched off, as it should.

| App | Work | Takes | AC to Break |
|---|---|---|---|
| Calculate | `solve(5^x-2=71570)` | over 15 s | 0.18 s |
| | integral of sin x² from 0 to 99 | 3.5 s | 0.12 s |
| | `SolveN` | 1.7 s | 0.12 s |
| | sum of 2000 terms | 0.8 s | 0.11 s |
| Show Working, exact maths | `solve(` of a trig equation from 0 to 360 | 2.4 s | 0.13 s |
| Question | an equation with no exact answer; a trig equation | over 15 s; 9.2 s | 0.15 s |
| giac's build | `solve(` of a quartic | under 0.5 s | see 5 |
| Graph&Table | three inequalities | 7.1 s | 0.42 s |
| | intersections, roots, integral (Graph Solve) | 2.9 s | 0.03 to 0.1 s |
| | sin x = cos y | 1.2 s | 0.04 s |
| | Trace, the next point of a curve in x and y | 1.1 s | 0.1 s |
| 3D Graph | a surface given by its x, y and z | 5.1 s | 0.22 s |
| | sphere, cylinder | 3.2 s | 0.24 s |
| Dynamic Graph | the first page, Locus | 0.75 s | 0.32 s |
| Recursion, Conics | tables, graphs | up to 0.34 s | up to 0.35 s |
| Equation | Trig Solve | 4.5 s | 0.13 s |
| | Solver, sin x = 0 with limits | over 15 s | 0.13 s |
| Statistics | sine regression of 999 rows | over 15 s | under 0.2 s |
| | 1-Variable of 999 rows | 1.0 s | 0.11 s |
| | a test's graph | 1.5 s | 0.21 s |
| | normal probability plot | 1.4 s, now quicker | 0.14 s |
| Distribution | a graph | 0.34 s | 0.19 s |
| Spreadsheet | Fill, 999 cells | 5.2 s | 0.11 s |
| | pie chart | 2.9 s | 0.14 s |
| | Sequence, 999 cells | 1.3 s | 0.12 s |
| Prob Sim | 999 trials | 12.5 s | 0.16 s |
| | the first trial's animation | 2.0 s | 0.21 s |
| Files | a CSV of 999 rows | 1.9 s | 0.08 s |
| | a photo in My files | 7 to 8 s at 12 MP | not timed |
| Geometry | an animation's table | not timed | not timed |
| Python | has its own AC | | unchanged |

**Still not stoppable, and short:** drawing the Statistics graph again under its TOOLS menu (up to 1.2 s), typing in the search of the
catalogue (0.3 to 0.5 s a key), the first drawing of a database page (0.5 s). Matrix editing and Financial have nothing long in them that I found.

**Quicker on the way:** the points of a normal probability plot took 0.15 s each, because every one halved an interval 57 times. Newton's steps
need about six, and give the same numbers as far as they are shown.

## 4. After AC

- The line, Ans, the variables (the sum's own letter too), the lists, the history and the settings are as before. The next EXE gives the full answer.
- No half answer is shown. Where only the extra comes late (the exact form or the Working after a decimal answer), AC keeps the decimal answer and leaves the extra out.
- Spreadsheet's Fill and Sequence work out every cell first, and only then write: a stopped one has changed nothing.
- **Memory:** 100 stopped sums in a row, then 30 stopped `solve(` and 30 stopped graphs, in both builds: as many blocks taken as after the third.
- **giac:** stopped three times in the middle of a quartic, then the same answer as without a stop, pixel for pixel.

## 5. Bugs found by stopping at random

507 lines were stopped at about 6,000 random points with the address sanitizer. It found, all fixed: a stop in the first step of the
exact maths left its table of parts with nothing in it; a polynomial division that was stopped was read as if it had worked; a 3D graph that was stopped had no edges and
drew them. The last three runs had no fault.

## 6. Old calculations in Calculate

**Was:** EXE on a lit calculation in the history worked it out again, as on Casio's. **Now (extras on):** it is copied into the line, as OK does, to
be changed or run. RIGHT and LEFT still open the old line, and EXE there works it out in its place. Settings > **Old Calculations**: Copy, or
Work Out Again for Casio's way; HOME's search finds it with copy, history, redo, repeat, again. Help has a line about it. With the + off it is Casio's.

![12x34 lit; EXE before: it was worked out again; EXE now: it is in the line](../shots/v200stop/old-calculation.png)

## 7. How it was checked

- **`v200stoptest`** (new, in run.sh): stops in every app in the simulator, at several moments; the answer after a stop; Casio's frames of
  the message and of the screen after it, pixel for pixel. In the emulator with both builds: ten works, the time from AC, the ring's first moment, place, pictures and
  turning in Casio's look, Amber and OLED Full Screen, no ring for 1+2, memory, giac.
- `v110fixtest` has 14 more checks (Old Calculations). `KEYS-STATUS.md` said that CG100+ has no such icon: corrected.
- **Cost:** a sum of 2000 terms takes 1.37 s, not 1.36 s, on the emulated calculator; graphs the same; Trig Solve 1.5 to 2 % more.
  costtest counts 1 to 3 % more instructions on most graph keys and 7 to 11 % more in the three trig sequences: there the PC's quick arithmetic makes the asking look large.
- The Break over Distribution's graph differs from Casio's by about 520 pixels, all in the numbers along its axes, so that frame is not in the test.
- **The full run was made on the commit before the last merge** (918b4f8b0, the four builds made from it), because the merged normal build does not fit: every
  suite at its baseline, `v200stoptest` 314 of 314, except two that did not know the new setting. `v101settest` finds rows by counting from the last one, and
  `v200animtest` read the 81st setting where the settings file has its sum. Both tests were corrected, giac Digits' frame recorded again (one more row above it), and
  both run again there: 96 of 96 and 203 of 203.
- **On the merged code:** the simulator suites, last step of the job. `v110colourtest` has 34 of 35 there: its last check reads the linked calculator program, which
  the merged code does not give until there is room (35 of 35 before the merge). **Not run on the merged code:** the suites on Casio's OS in the emulator. v200join should run them.
- The settings file had room for 80 values and this one is the 81st: the rest go in a second block behind the first. Files from before are read as they were.
- Statistics' graphs follow Distribution's way; Casio's own was not measured there.

## For Criftal

Edits in shared files are small: `cas_alg.c` and `cas_trig.c` ask in their two scanning loops and give up after a stop; `stattests.c` asks
while it draws a test's graph; `x_formula.c` wraps Execute. Anything you add that goes through `cas_*` or `ev_*` stops by itself. A long loop of
your own needs `&& !work_stop()`.

## For v200kinbig (long whole numbers)

```c
work_begin();
for(...; ... && !work_stop(); ) { one digit, or one row of the multiplication }
int how = work_end();
if(how) { give back what was taken; work_break(how, draw_what_is_behind); return; }
```

That is merged here: `bigint.c`'s own look at the keys, and the pointer it was reached by, are replaced by `work_stop()` in its `tick()`, so a stopped long number says
"Break" like everything else, and Ans keeps all the digits it had. In Calculate the scope is there already: only a loop with no evaluator in it needs `work_stop()`. It costs a
few instructions, so once in some 10 µs is fine and once a digit is too often. After a stop the value is worthless: never keep it.

## For the real calculator

In DEVICE-TODO.md: AC during a long sum, a graph and a sine regression; whether the ring's 0.1 s feels right; SHIFT AC in the middle of a sum.
