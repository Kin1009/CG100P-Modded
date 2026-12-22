# EZ2: key timing and moving round a graph (Sayer's calculator notes, 7 Dec 17:40)

"timing of stuff needs to be perfect" and "whats the actual point of explore mode, i'd remove it".

Branch ez2, from main 8cecee9. Inbox (~/dev/cg100/inbox-ez2.md): missing at every check (start, before each item,
before the finish), so no notes were acted on.

## How it was checked

- New suite **tests/ez2test.py, 26 checks**, in run.sh and baseline.txt (ez2test 26 26). It covers:
  - the repeat numbers in both key layers;
  - the OS 02.20 bytes the numbers come from;
  - lib/keys.c run on the host at CG100+'s 16 ms scan (new tests/ez2keys.c);
  - held keys in the simulator on HOME, Calculate's history, Settings, the Catalog and a typing line;
  - the redraw cost of each held step.

  Against main's simulator it fails 11 of 26. Main has no held keys, and its lib/keys.c has no key_held_ms, so
  ez2keys.c does not build against it.
- **tests/cleartest.py was rewritten: 28 checks (it had 23)**. It now tests where Explore's jobs went (see item 2).
  It is 28 28 in baseline.txt. Against main's simulator it fails 19 of 28.
- tests/run.sh: **ALL AT BASELINE**. Every other suite has the same score as before.
- Calculator build: **0 errors**. CGOS.g3a is 1,463,508 bytes (ez1's report gave 1,484,496 for main). gt_clear.c's 1,477 lines
  became gt_exact.c's 374.
- tests/costtest.py (not part of run.sh) flags 11 keys as slower than its baseline. These are G-Solve OK, Sketch, a zoom, and the trig
  Graph Solve / Trig Solve keys. **The same 11 are slower on main** (I built main's simulator from `git archive main`
  and replayed them): ez2 is within ±3% of main on each, and 13–18% lower on Trig Solve's TOOLS and BACK. They come from
  an earlier job, not from ez2, so I left costtest_baseline.txt alone.
- Real calculator: no calculator was on the rig. Five lines in ~/dev/cg100/DEVICE-TODO.md (ez2:). The most
  important one is timing the OS's own repeat with a stopwatch, which settles the one number taken on trust (the
  tick length).

## 1. Scroll timing: OS 02.20's key repeat

**What was wrong.** lib/keys.c repeated after 500 ms, then every **125 ms** (8 a second), and DEL repeated too.
INP1 took these from the fx-9860/CG SDK's defaults, because the emulator cannot hold a key. Sayer saw scrolling that
was slower than Casio's.

**What OS 02.20 does.** I read this from the OS image (~/dev/cg100/os-images/os-2.20.bin, address = file offset +
0x80000000) with sh-elf-objdump. The method was to find the KEYSC set-up, then the key interrupt, then who sets
its counters.
- **Init, 0x8029AB6A:** the key scanner (KEYSC at 0xA44B0000) is set up with KIUINTERVALREG = 200 (`mov #-56,r0;
  extu.b r0,r0; mov.w r0,@(12,r14)`). The other KEYSC registers are KIUCNTREG = 0x8000, KIAUTOFIX = 0x8042,
  KIUMODEREG = 0x200 and KIUINTREG = 0x4800.
- **The interrupt handler, 0x8029AD5C:** each scan takes a countdown in the struct at 0x8C0788A4, offset 8, and
  repeats the held key when it reaches 0.
  - The countdown is loaded from 0x8C073504 ("first") on a fresh press, and from 0x8C073508 ("next") after each repeat.
  - The handler repeats only these matrix places: (4,8) LEFT, (3,9) UP, (3,7) DOWN, (2,8) RIGHT.
  - The any-key repeat mode (setter 0x8029B138) and a repeat throttle (0x8029B47C) exist, but nothing calls them. I
    checked every literal pool and every bra/bsr that reaches them.
- **Setter 0x8029B3B4(first, next):** `mov.l r4,@0x8C073504; mov.l r5,@0x8C073508`.
  - At start, 0x8029AB8E sets first = 20, next = 0, so nothing repeats.
  - Two thunks, **0x8025F8FC = set(20, 2)** and **0x8025F904 = set(20, 0)**, wrap the OS's key waits: repeat on
    while it waits for a key, off again after.
- **So:** the first repeat comes 20 ticks after the press, then one every 2 ticks, for the four arrows only.
  - A tick is one key scan. 200 at the key scanner's 8192 Hz clock is 24.4 ms. Casio's own unit for this is 25 ms
    (Bkey_Set_RepeatTime counts in 25 ms since the fx-9860).
  - That gives **500 ms, then every 50 ms (20 a second)**. If the scan is truly 24.4 ms, it is 488 / 49 ms, which
    you cannot tell apart by hand.
  - gint's own default is 400 / 40 ms. The emulator never repeats held keys, so the tick length is the one number to
    time on the device (DEVICE-TODO).

**What changed.**
- **lib/cg.h:** KEY_REPEAT_NEXT_MS 125 → **50** (FIRST stays 500), with the evidence above as a comment.
- **lib/keys.c:**
  - key_repeats() is the four arrows only, so **DEL no longer repeats**. A held DEL deletes one character, as on the OS.
  - Each repeat is now due 50 ms after the last one was *due*, not 50 ms after it was seen. With CG100+'s 16 ms scan,
    the gaps are 48 or 64 ms and the average is exactly 50. It was always rounded up to the next scan: 64 ms, 16 a second.
  - INP1's stall rule stays. If a step takes longer than 100 ms, the next repeat waits a full 50 ms from then, so a
    slow screen gets one key per step and never a burst.
  - New key_held_ms(): how long the repeating key has been held (0 for a fresh press). The graph uses it (item 2).
- **Simulator (sim.c, sim/cg.h):**
  - A key can now be held: `RIGHT:1500` holds RIGHT for 1.5 s, and `RIGHT:1500+` is still held when the script ends.
  - It repeats on the same schedule (press, 500 ms, every 50 ms, arrows only) and logs `KEY (repeat N ms)` and
    `KEY (let go)`.
  - On release, a waiting key_wait_timeout returns -1 once, as the calculator does.

Every held-key scroll in CG100+ goes through key_wait / key_wait_timeout / key_repeat in lib/keys.c: Calculate's history and
cursor, HOME's grid, popup menus and lists, the Catalog, Settings, Graph&Table's lists, table and graph. So the one
change covers them all. ez2test holds a key in five of them and gets the same frame as the same number of presses.

**Does each step's redraw keep up with 50 ms?** I measured with SIM_COST, which counts this PC's instructions per key.
There is no measured link to calculator milliseconds, so this is an estimate:
- a full frame push is about 11 ms;
- the SH4 runs at about 118 MHz;
- gint's dclear is a DMA fill, while drect is CPU writes into uncached VRAM.

The biggest common cost was **os_clear**. It ran on every full redraw, filled the whole screen black, then wrote
the frame white over it, so most pixels were written twice, the second time by the CPU. It now clears white
(the DMA fill) and draws only the black border strips (none in Full Screen). The pixels are the same: every
reference-frame suite is unchanged. Each held step costs about 25% less:

| held step (+ off) | before | after |
|---|---|---|
| Calculate history UP | 1.50M (190k px written) | 1.12–1.18M (114k px) |
| HOME, page DOWN | 2.77M | 2.39M |
| Equation list | 1.76M | 1.38M |
| Statistics list | 1.39M | 1.00M |
| Graph&Table function list | 1.85M | 1.46M |
| Graph&Table table | 1.61M | 1.23M |
| System | 1.55M | 1.17M |
| Catalog DOWN | 0.93M | 0.93M (draws no full-screen fill) |
| popups, Settings, HOME RIGHT | 0.15–0.30M | same |
| Graph pan (y=x²−2x−3, sin x, 2x+1) | 6.8M, 381 evals | press 6.4M; each repeat 2.8–2.9M, 36 evals (item 2) |

By the estimate, list and history steps come to about 25–30 ms on the calculator, which is inside 50 ms. I left the
Catalog alone, because its step is cheaper than Calculate's history step. If any screen is slower than 50 ms on the
calculator, the stall rule makes it go at its own frame rate, with no keys queued up and nothing moving on after you
let go (ez2test keys-no-burst).

## 2. Graph&Table Explore removed; held arrows pan, faster the longer they are held

**What was wrong.** Graph tab > TOOLS > Explore (G3, src/gt_clear.c, 1,477 lines) was a second graph screen with its
own keys. It duplicated what the normal graph screen and Graph Solve already do (north star rule 2: one obvious way).
Moving round a graph meant one 36-dot step per press, so getting across took many presses.

**What changed.**
- gt_clear.c is deleted. The exact-value code Graph Solve uses (exact roots and turning points in blue, its cache, the
  method picking) moved unchanged into **src/gt_exact.c**.
- Explore is gone from the Tools list, which is Casio's 7 rows again (View Window, Graph Solve, Trace, Modify, Zoom,
  Sketch, Pan), in the window and in Full Screen.
- **Holding an arrow on the graph pans continuously.** The steps come at the OS repeat (500 ms, then 20 a second).
  With + on, each step grows the longer the arrow is held:

  | held for | step | screen widths (378 dots) per second |
  |---|---|---|
  | 0–1 s | 36 dots | 1.9 |
  | 1–2 s | 72 dots | 3.8 |
  | over 2 s | 144 dots | 7.6 |

  - After 2 s held, the graph has moved 1,836 dots (4.9 screens). After 3 s it has moved 4,860 dots (12.9 screens).
    A student can get to any part of a graph in a couple of seconds, and can still stop on a single 36-dot step
    with a tap.
  - **Why bigger steps rather than faster repeats:** the repeat rate is the OS's and has to stay Casio's. A pan frame
    also costs more than any list step, so more frames a second would only fall behind.
  - **Why these step sizes:** they are multiples of 36, so the 3-dot sampling grid of the curves lines up and kept
    values can be reused (next point).
  - With + off it is Casio's: 36 dots a step however long the arrow is held (north star rule 5).
- **Quick frames while an arrow is held.** y_curve samples every 3rd column. On a repeat (gt_pan_quick), it keeps
  the sampled values of the last frame and shifts them by the step, so it evaluates only the new columns: 36 evals
  instead of 381. Each held step costs 2.8–2.9M instead of 6.4–6.8M.
  - The cache is used only when nothing but the window has changed (content_key: everything in graph_key except
    xmin/xmax/ymin/ymax) and the shift is a whole number of samples.
  - 120 ms after the arrow is let go (GT_QUIET_MS), the exact picture is drawn again.
  - On these graphs the quick frame is pixel-identical to the exact one (cleartest pan-right, pan-around, zoom-pan
    compare a still-held frame with the frame from the same number of presses).
- **Graph Solve: TOOLS > Show Working** (+ on) on a Root, Max, Min, Intersection or Y-ICEPT result.
  - It shows Explore's old Working view (FORMAT there): y=, then y=0: / Equal y: / dy/dx=0:, the method
    (Factorise, Quadratic formula with b²−4ac, ...), x=, y=, and for a turning point d²y/dx² with "<0: maximum" or
    ">0: minimum".
  - This is gt_point_working() in gt_exact.c. Where no exact x is known it says "No exact working for this point.".
  - It is a TOOLS item on Casio's own result screen (rule 5). With + off, TOOLS there does what it did before.
- help.c: the Explore line is gone. Graph Solve's line ends "TOOLS on a result: Show Working.". No new hint was added.

**What Explore did, and where each thing is now:**

| Explore | now |
|---|---|
| move round the graph with the arrows | held arrows on the graph itself, accelerating (+ on) |
| + / − zoom | Casio's own + / − on the graph (unchanged; same picture as Tools > Zoom > In / Out) |
| jump between points of interest (roots, turning points, crossings, y-intercept) with exact labels | Graph Solve: Root / Max / Min / Intersection / Y-ICEPT, exact values in blue (already there; now the one route) |
| FORMAT: the Working for a point | Graph Solve result > TOOLS > Show Working |
| x: trace | Tools > Trace (held arrows repeat there too) |
| pinned point labels | Trace and Graph Solve's OK marks |
| light numbered grid, anti-aliased curves | dropped: looks only (rule 7) |
| its help line | removed |

**How it was checked.** cleartest.py was rewritten from 23 checks to 28. The old ones compared Explore frames
(cleartest_expected.txt and cleartest_cost.txt are deleted). The new ones check:
- no Explore in Tools, in the window and in Full Screen (first, first-full);
- held pans and a still-held quick frame give the same frame as presses (pan-right, pan-around, axis-off, zoom-pan);
- + / − zoom give Tools > Zoom's picture (zoom-in, zoom-out);
- Graph Solve's exact points (points, points-step, points-walk, points-zoom);
- Trace, and a held arrow in Trace (trace, trace-edge);
- Show Working on a root, a minimum, an intersection, x³−3x, sin = cos in Degree, a straight line and a maximum
  (working, asymptotes, asymptotes-z, ends, degrees, one-line, letter);
- BACK and Trace after a held pan (back, back-trace);
- the help (help);
- + off gives no Show Working and steady 36-dot steps (vanilla-tools, vanilla-steps: 3 s = 52 presses);
- + on acceleration (fast-steps: 3 s = 135 presses' worth, fast-up).

Some check names are the old view names, kept so the history reads.

## Other tests changed

- **inp1test.py:**
  - it checks for (500, 50) instead of (500, 125);
  - its held-DEL case now expects one press;
  - its gap check allows each repeat to be within one 16 ms scan of 50 ms, with the mean within 2 ms;
  - it stays 95 of 95.
- **ux2test: two reference frames re-recorded**, help-graph.png and help-commands.png. The reason is that the help
  text changed: the Explore line went and "Show Working" was added, so the help scrolls to different lines. I
  re-recorded them with run.sh's environment (SIM_VANILLA=1 SIM_RAD=1). ux2test stays 134 of 134.
- tests/README.md: the Explore (G3) section now describes the held-key tokens and where Explore's jobs went.

## North star (trial) notes

- Rule 2 (one obvious way) and rule 7 (less is better) were what decided Explore. Every job it did already had a
  Casio route, or now has one on Casio's screen, so removing it left nothing a student needs without a home.
- Rule 5 and the brief's "speeds up the longer it is held" pull slightly apart. Casio's graph pans in fixed steps.
  I kept the acceleration to + on, so + off stays the plain OS. If Sayer wants the plain feel with + on too, it is one
  line in gt_graph_key.
