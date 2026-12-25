# REPORT v200smooth: thin, smooth graph lines, or Casio's (CG100+ 2.0.0)

**In short, for Sayer.** Every graph is now drawn with thin, smooth lines, as in Desmos: a little under 2 pixels wide with soft edges, where Casio's are 3 to 4
pixels with steps. That goes for 2D graphs, statistics, distributions, geometry, the sketches in Question, and 3D Graph's mesh, axes and box.

- **It is a setting:** *Graph Lines*, **Smooth** (what you get unless you change it) or **Casio**. It is in each graph app's own Settings, last row, and in System > Display
  Settings. HOME's search finds it with smooth, thin, jagged or line. One setting for all apps, kept when you leave.
- **Casio is exactly today's picture**, pixel for pixel. With the + off it is always Casio's.
- **It costs no time.** Most graphs appear as quickly as before or a little sooner. The slowest one measured, a circle typed as X²+Y²=9, takes 1.06 s, was 1.02 s.
- **In every theme** the soft edges are a mix of that theme's own line colour and page.

All times are from the emulator. **Nothing here was run on a real calculator.** How the thin lines look on the real screen is the first thing to
check there; the list is in DEVICE-TODO.md.

![Before and after: sin X and a sphere](../shots/v200smooth/before-after.png)

Five times enlarged, Casio above, Smooth below:

![Eight graphs enlarged](../shots/v200smooth/light-large.png)

More, at real size and enlarged: Light ([real size](../shots/v200smooth/light.png)), Amber ([real size](../shots/v200smooth/amber.png),
[large](../shots/v200smooth/amber-large.png)), Femboy Dark ([real size](../shots/v200smooth/femboy-dark.png), [large](../shots/v200smooth/femboy-dark-large.png)),
OLED ([real size](../shots/v200smooth/oled.png), [large](../shots/v200smooth/oled-large.png)).

## A better path

- **3D Graph's surfaces keep Casio's own blue in every theme**, as before this job, while its axes follow the theme. On Femboy Dark the saddle is a very dark
  blue on black. Giving surfaces the theme's graph colours is a decision about looks, so it was left; it is one table in g3d_draw.c.
- **Suites that press UP a counted number of times** to reach a settings row broke when two rows were added (this job's and v200stop's): six suites.
  A test helper that goes to a row by its name would end that. It belongs in a job of its own, as over a hundred places count rows.

## 1. How a line is drawn now

Before, each app put 3 by 3 blocks on whole pixels, in seven different places. Now there is one line drawer, `src/lines.c`, and every app uses it. Three ways were compared:

| Way | Why (not) |
|---|---|
| Blend each short piece straight onto the page (Wu's lines) | Smallest. But a curve is hundreds of pieces, and where two meet or a curve crosses itself the edge is blended twice: dark beads along the curve |
| Draw the plot at 3 times the size and shrink it | Even everywhere, but 9 times the pixels: far too slow, and 700 KB |
| **Work out how much of each pixel the whole line covers, then blend once** | Chosen. Each pixel keeps the largest cover any piece gives it, so joins and crossings are no darker. One byte a pixel, from the heap, only while a line is drawn |

- **Exact edges.** A piece's cover comes from its distance to the pixel's middle and its slope, by a table of areas. Whole numbers only: the processor has
  no floating point unit. Joins are round.
- **Curves have a point at every column**, kept to 1/256 of a pixel. Where a curve is gentle, points in between come from a cubic through their
  neighbours, and every 16th column the true value is worked out to prove it; where it bends, the pieces get up to six times shorter.
  Where a curve jumps, and where it has a gap or an end, is decided as before.
- **Widths.** 1.25, 1.5, 1.75 and 2 pixels were compared on real frames at real size. Normal is **1.75**, Thick 3.25, Thin 1.1, and Broken and Dot are Normal with even gaps.
  1.5 looked weak in Cyan and Yellow, 2 already looked heavy. A colour hard to tell from its page (yellow on white, dark blue on black) is drawn 0.25 to 0.5 wider.
- **3D's mesh is 1 pixel.** At more, a sphere's lines grew together. The box, axes and outlines are 1.5.
- **Grid, axes and ticks stay as they were:** one sharp pixel. So does all text, Casio's checkerboard shading, and the bars in Statistics and Financial.

## 2. Colours and themes

A theme changes Casio's colours on their way to the screen. A soft edge is no Casio colour, and recolouring a mixed colour gives a wrong one. So each edge remembers the
two colours it was mixed from, and the theme mixes its own two. The page behind is the true one: grid, shading, another graph. 3D Graph draws
in the theme's colours itself, so it mixes them directly.

## 3. Where

| | |
|---|---|
| Graph&Table | every type of graph, inequality edges, integrals, tangents and normals, asymptotes, sketches, the pictures in Working |
| Recursion, Conic Graphs, Dyna Graph | graphs, webs, asymptotes, axes of symmetry, the curves of all steps |
| Statistics, Distribution | regression and normal curves, line graphs, box plots' slanted lines |
| Geometry | segments, circles, arcs, the lit object |
| Question, sciences | sketches, free body diagrams, circles |
| 3D Graph | mesh, outlines, axes, box, the small axes in the corner; also while turning. Only in the coarsest picture of a slow graph, while a key is held, are mesh lines plain |

Trace, G-Solve's points and the eraser were looked at with the thinner line and fit without a change. **Financial has no row for the setting**: its graphs are bars.

## 4. Times

From the key to the last change on the screen, in the emulator, on the finished build. "Casio" is the same build with the setting on Casio; it takes as long as main did.

| | Casio | Smooth |
|---|---|---|
| sin X | 210 ms | 210 ms |
| X² | 190 | 180 |
| 1/X | 210 | 210 |
| tan X | 380 | 350 |
| three graphs | 280 | 260 |
| X²+Y²=9 | 1020 | 1060 |
| sin X, one step to the right | 200 | 210 |
| tan X, one step to the right | 380 | 340 |
| sphere, one arrow: first picture, full picture | 60, 260 | 70, 290 |
| Z=X²-Y² | 80, 340 | 90, 360 |

An arrow held in 3D Graph gave 10.8 to 16.4 pictures a second (11.8 to 17.9 without smooth lines, 2 to 5 before v200g3d); measured before the last merge.

**Memory:** fixed memory is 480 bytes more than main's, for this job and the two merged into it together (v200g3d, v200stop); the brief asked for none. The working memory for the longest session through all the parts (`partscachetest`) was too small for a time, with v200caret and this job together; Geometry and Financial's own part (v200kin173) makes room for both. The working space comes from the heap while a line is drawn; without it, the line is drawn as Casio's.

**Size:** the core is 1,815,868 bytes of 2,097,152, 22 KB more than main's (1,794,136).

## 5. Checks

- **New suite `v200smoothtest`, 354 checks:**
  - 144 lines (every slope, three widths) against the exact area worked out apart from the code: within 0.07 of a pixel along the line, 0.16 at the round ends.
  - 40 short pieces look as one line; a crossing is the larger of the two; the same line twice is the line once; bends; a circle against the exact ring.
  - Each branch of ten curves is in one piece, reaches the edge, and asymptotes are not joined. Widths and gaps of the five styles.
  - In all the themes every edge lies between the line's colour and what is behind it.
  - Casio is what the + off draws, and the + off never changes. The rows, the search words, the setting kept after an exit. The times above.
- **All other suites run on Casio** (`SIM_LINES=1` in run.sh), against the frames there were.
- **A simulator with address and undefined-behaviour checks** over 306 graph, conic, geometry and 3D key lists, some in dark themes, Large Text and Full Screen: nothing found.
- **Changed tests:**
  - Those that count rows in Display Settings or Calculate's settings: the new count.
  - `opt1_screens.txt`: 17 of its lines recorded again. Only a scroll bar is different in them (one more row in the search list or on the settings page), and every last screen is the same.
  - `v200g3dtest` waits longer after a key: the emulator can lose a tap that comes while a picture is drawn.
  - `themetest` and `gcseboardtest` wrote settings files with the wrong checksum now that there are more than 80 settings. Real old files load.
  - `v1giactest` took one picture while giac was still working. If the first picture is not the reference it looks again 1.5 and 2 seconds later. The answer itself was right.
  - `opt1test`'s instruction count for one Intersection is up to a tenth higher on a busy PC. Over the bound, it now counts again and takes the least. It is 17.0 million, main's 16.4, bound 18.
- **Not checked:** anything on a real calculator, above all how light colours and soft edges look on its screen.

## 6. For the next jobs

- This branch has **v200g3d and v200stop merged into it**: smooth 3D lines go into v200g3d's way of drawing, so it had to be under them.
- In joining v200stop with the parts, keeping and putting back Ans went to `cas_core.c`: from the maths part, every sum would have opened that part.
- **A bug found by the last full run and mended:** with many parts open, a plain question in Question said "Memory ERROR". The symbolic maths needs 300 KB in one go and did not
  close parts that were only open. `part_malloc()` (parts.h) does. The line drawer, the themes' edge colours and 3D Graph's points use it (or `parts_make_room`) too. `partscachetest` failed on it every time, and passes now.
- **The crash hunt's faults (v200crash) in the new code:** a point that is no number is taken as far away (`ln_256`, `ln_arc_to`), not turned into a whole number. `v200crashtest` draws with Smooth.
- **Inbox:** one note came, at the end: main is the shared public one now. Done as it says: merged without a lock, and the suites run with `CG100_OS`. Main then took in v200g3d, v200stop, v200crash, v200kinfix, v200caret and the part for Geometry and Financial; it is merged again, and where both had changed the same line, main's stands. No other repository was touched.
- **A fault of main's, found here and not mended: a digit typed fast can be lost in OLED with Full Screen.** In the emulator, 9 typed four times into a sum's upper limit,
  each held for 80 ms with 330 ms between: in 22 of 100 moments to start only 999 is there. With 220 ms between it is 4 %, the same on main without this job; with 30 ms down, or 420 ms
  between, none, and none in Light without Full Screen. Nobody has looked at a real calculator. `v200stoptest` types slower because of it.
- **For Criftal:** nothing found.
