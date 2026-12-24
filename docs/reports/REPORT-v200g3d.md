# REPORT v200g3d: 3D Graph quick, honest and clean (CG100+ 2.0.0)

**In short, for Sayer.** You were right on all three. Every graph used to be worked out to the last pixel before anything was shown, and all of
that again for every step of a turn, 2 to 5 pictures a second. The bar counted steps, not time, and left the first drawing out. Now:

- **A picture almost at once, then the fine one by itself.** The first picture comes in 0.1 to 0.4 s, the full one follows while no key is down.
- **Turning is smooth:** 12 to 18 pictures a second while an arrow is held. Let go, and the full picture comes in the same place and size.
- **The bar is the time.** It only grows, never by more than a tenth, and is full as the picture comes. With the + on nothing I tried takes long
  enough to need it, so there is no pop-up at all; with the + off Casio's pop-up is there, with a true bar.
- **The full picture is the same picture as before.** 113 of 132 views are identical, the others differ in 1 to 8 pixels.

All times are from the emulator (Casio's OS 02.20). It has no caches and no memory waits, so a real calculator will differ:
**nothing here was run on a real calculator.** What to look at there is in DEVICE-TODO.md.

![What the screen shows at the same moments after OK, before and after](../shots/v200g3d/first.png)

| | First picture: before | after | Full picture after | An arrow held: before | after |
|---|---|---|---|---|---|
| Plane | 0.37 s | 0.11 s | 0.25 s | 5.4 a second | 17.9 |
| Sphere | 2.02 s | 0.18 s | 0.39 s | 3.9 | 17.5 |
| Cylinder | 0.87 s | 0.14 s | 0.33 s | 4.2 | 16.1 |
| Cone | 0.75 s | 0.13 s | 0.27 s | 5.3 | 13.1 |
| Z=X²-Y² | 1.12 s | 0.23 s | 0.52 s | 2.9 | 13.4 |
| Z=sin(X)cos(Y) | 1.33 s | 0.23 s | 0.44 s | 4.3 | 17.3 |
| Z=√(4-X²-Y²) | 4.88 s | 0.18 s | 1.03 s | 3.2 | 11.8 |
| Parametric (ST, S/T, S²-T²) | not measured | 0.27 s | 0.55 s | not measured | 13.0 |
| Y=X²/3 turned | 1.65 s | 0.19 s | 0.42 s | 3.7 | 17.0 |
| Three graphs at once | 3.20 s | 0.41 s | 0.95 s | 1.6 | 12.4 |
| Four sin(cos( inside each other, of XY | not measured | 0.2 s | 2.2 s | | |

**Size: 26,304 bytes over what the loader copies to RAM.** 6,192 of them are job v200stop's, whose branch is merged into this one (it was not on main
yet); 20,112 are this job's. As the size note asks, nothing was dropped or squeezed: main is not merged, and the suites that need a calculator build
ran on the build without the second Python (`CG_CODEMAP_TEST=1`), which fits.

## A better path

- **The fixed 16 ms clock.** `cg_ms()` moves in steps of 16 ms in the shipped build, too coarse to time a piece of work with. I added `cg_us()` (30 µs
  steps) to `lib/`. The SDK's copy of `lib/` needs it too; I did not touch that repo.
- **Neither the emulator nor the suites notice a 32-bit number at an odd address**, which stops the real processor. One had got into this job's own code, and
  every suite passed with it. A simulator built with `-fsanitize=address,undefined` finds it in seconds. Running that build over every app
  before a release would be worth a job of its own.

## 1. Where the time went

| What was wrong | What it is now |
|---|---|
| Every point parsed its formula again | read once for the whole grid (`ev_grid`, eval.c); parts with only one letter are worked out once a row or once a grid |
| Templates in software floating point, sines for every point | whole numbers, and one table of sines a graph |
| Every pixel's pieces sorted by depth, also while turning | while a key is held: the cells from far to near, each painted over the last. Pixels are sorted for the full picture only |
| Drawn in memory the processor can't cache | drawn in ordinary memory, then copied once |
| The whole screen sent for every picture | only the rows of the graph |
| Long drawing made a held key start again from its slow first repeat | the keys are looked at while it draws |
| Each side of a cell drawn twice, by both neighbours | once, with the nearer cell |
| Dark themes: every row searched for lit text, 4 pictures a second | the graph's rows are left out of that search: 13 a second for a sphere (theme.c) |

If a quick picture still takes over 70 ms, the next one has fewer points, in three steps. The number of points round a sphere or a cylinder is never cut below the
mesh, as it would look smaller.

![The quick picture, the full one, and the old one](../shots/v200g3d/quick.png)

The quick picture's one visible difference is rougher edges where two graphs pass through each other.

Trace, Intersection and Cross Section never use the quick points: they work out what they show with the evaluator, in full.

## 2. The bar

What was wrong: it counted rows, each worth the same whatever it cost; it began again for each part of a cylinder; it left out the edges of a surface and the first drawing.

Now it is time gone by against time still needed. Each stage's cost is measured as it runs. If the first guess was wrong, the bar gets slower or
quicker; it does not jump or go back. With the + on it comes only if the first picture is more than half a second away.

![The bar with the + off, before and after](../shots/v200g3d/bar.png)

In 11 graphs with the + off: 17 to 38 steps each, from 0, only up, by 9.5 hundredths at most, full within 5 ms of the picture.

## 3. AC

AC in the pop-up still gives Break, as job v200stop made it. While the picture is getting finer, AC stops that within 0.2 s: the quick
one stays as it is, and the next arrow turns it and it gets finer again.

## 4. The code

One way from a row to the picture, written at the top of `g3d_in.h`: `g3d_points.c` (new) works out the points in stages, `g3d_draw.c` draws them, `g3d_graph.c` puts
the picture on the screen and finishes it while no key comes. The old sampling and its bar are gone. A line is still drawn by one function, `line2()`,
with places to a sixteenth of a pixel, ready for thin smooth lines.

Fixed RAM is 125 bytes less than before. While the full picture is drawn it borrows 550 KB of the heap (270 KB before), or less if there is less. After turning, zooming and leaving, as many blocks of memory are taken as before the visit.

## 5. Bugs found in my own work on the way

- The odd address above: a table of 390 bytes stood in front of 32-bit numbers. They come first now.
- One point of sin(X)cos(Y) on its own costs several times what it does in a row, so the guess was too long and the pop-up came for nothing. The guess is made from a whole row now.
- The first version of the test that compares the quick picture's place and size measured the box, not the surface, so it could not fail. It looks at the colour now.

- After one tap of an arrow the full picture came 20 to 40 ms later than Casio's, because the quick one goes first. It is drawn in taller bands now (48 rows, not 24)
  and uses the points the quick one has already placed: 260 ms for a sphere and 340 for Z=X²-Y², exactly Casio's own times, so there is no slack.

## 6. What is still not as asked

- **Two cases are just under ten pictures a second:** three graphs zoomed in 8 times (9.6), and three graphs with a cross section (9.2).
- **Zoom held (+ or -) gives 6.6 a second.** That is how often the key repeats (every 150 ms), not the drawing. I left it.
- For Criftal: nothing found.

## 7. How it was checked

- `tests/v200g3dtest.py` (new, 203 checks): a formula read once against the evaluator, 25 formulas, no difference at all; the quick picture against the full
  one in 39 views; in the emulator the first picture, held turning (Light, OLED, Full Screen), the bar, AC, the memory.
- A simulator with address and undefined-behaviour checks: 98 runs over 14 graphs, turned, zoomed and reopened, no error.
- Frames of Casio's OS: v1g3dtest.
- The full picture of 132 views, old against new.
- v200stoptest: two of its checks were adapted. The ring beside "One Moment Please" is looked at with the + off, where the pop-up is now, up to the
  moment the picture comes; and a comparison of two giac answers leaves out the blinking cursor, which this build's timing caught in the other half of its blink.
- All suites of `tests/run.sh` on the test-size builds. At baseline or above but for three single checks:
  - py129test, "CGOS.g3a in what the loader copies to RAM, **with 1.29**": the test-size build has no Python 1.29, and the full one is over the limit. For the job that makes the room.
  - v200animtest, SHIFT AC with Minimal and Dissolve: dark after 801 ms, 800 allowed. This moves with the length of the file alone: the same build
    with 4, 12 and 40 KB of zeros after it takes 819, 799 and 798 ms.
  - v200snaptest, SHIFT AC 100 ms after EXE on OLED: see below.

## 8. Found on the way, not this job's

**One SHIFT can be lost in Calculate.** SHIFT pressed at one exact moment after EXE (100 ms, OLED theme, this build) is not seen, so the AC after it does not switch off; pressing both again does.
In steps of 1 ms from 60 to 179 ms it happened at that one moment, and never in 900 presses begun differently, nor on the build without this job. Nothing of 3D
Graph runs there, and the key code (`keywait.c`) is the same in both builds, so I take it for a rare race that any change of timing can move, but I did not find its cause.
To see it: `v200snaptest.py`, the state `oled`, `sweep=100:100:1:EXE`. It should have a job of its own.
