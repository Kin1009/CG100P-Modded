# REPORT-opt1: one big optimisation pass

Sayer, 8 Dec 16:53: "one huge optimisation pass". The goal: everything a student does feels instant, and CGOS.g3a
gets smaller where that costs nothing. No result may change: every suite ALL AT BASELINE, every screen pixel for
pixel the same.

Measured first (PERF-BEFORE.md), then the worst first, algorithms before micro-tuning. The before/after numbers
for every benchmark and the size are in PERF-AFTER.md.

## Where the work is

| What | Where |
|---|---|
| Benchmark | cgos/tests/perfbench.py (new): 31 sequences from HOME plus the 194 novice key files; `--same` / `--compare` two runs |
| Screen hash per key | cgos/sim/sim.c: the COST line gains the FNV-1a hash of VRAM (12th field) |
| Search | cgos/src/catalog.c (search_fill, words_score, find_in, item_name) |
| Line cache | cgos/src/eval.c (ec_*, fn_apply, ev_value) |
| Glyphs | cgos/src/osfont.c (prop_char, math_char), cgos/src/math2d.c (glyph1, rom_at) |
| Graph dots | cgos/src/gt_graph.c (dot3) |
| Shared pictures | cgos/src/art.c, art.h (new); badges.h; calc.c, dist.c, equation.c, gt_func.c, gt_setup.c, settings.c, stat.c |
| Packed images | cgos/tools/mkpacked.py, cgos/src/packed_assets.c (regenerated) |
| Tests | cgos/tests/opt1test.py (new, 382 checks) + opt1_*.txt; ez2test.py (one check rewritten, see below) |
| Value check mode | cgos/sim/sim.c `--value`: ev_value on stdin lines over 40 x values, Radian and Degree |

## Results

- `cd cgos && tests/run.sh`: **ALL AT BASELINE** (opt1test 382 of 382 added; every other suite as before)
- CGOS.g3a: **1,565,020 B** (main: 1,566,840 B, so 1,820 B smaller), 0 errors, under 2 MiB.
- perfbench `--same`: **6946 of 6946 screens the same as main's**, and the same number of frames in every
  sequence.
- The novice corpus: 37,468M instructions before, 10,041M after (27%).

## Per item

### 1. The search: a letter cost 7-70M (now 2-5M)

**What was wrong.** Every letter typed into SHIFT CATALOG's search re-scored every Catalog item and every
screen. For each item, search_fill asked screen_score for each screen again. That is a pure function of the
query, but it was worked out once per item instead of once per query. words_score split the query into words
and checked them against the filler list twice per item. item_name scanned the Catalog table to find each item's
row. find_in ran the costly stem test before the cheap prefix test that rejects nearly every word. A query of
several words ("area of the shaded region") cost up to 73M a letter. The 15 costliest keys in all the critics'
files were letters typed into the search.

**What changed.**
- The screen scores are worked out once per search_fill.
- The query is split once and kept until it changes. Long words are cut at 31 characters and the rest goes on as
  the next word, as before. Filler words are dropped only when the query names something, as before.
- item_name reads a row table built once, keeping the same first matching row the scan found.
- find_in tests the prefix before the stem.

**How it was checked.**
- Under the sim, `SIM_SEARCHLOG=1` prints each search's whole result list. The same log was added to a copy of
  main's tree.
- 57,994 result lists from both builds were compared and are identical. They came from 2,171 queries and
  1,559 words typed letter by letter, in 126 runs.
- opt1test keeps 63 of those runs as md5s, plus a cost bound per letter (< 10M; main: 18-54M) and per word
  (< 4M; main: 7-19M).

### 2. Graphs, Table, G-Solve: each function re-parsed for every point

**What was wrong.** ev_value parsed the function's text from the start for every x: about 130 points a curve,
thousands per Graph Solve. That was most of the cost of a pan step (6.7M), a graph draw (6.9M), a Root (18.6M)
and the Table.

**What changed.** A small line cache (4 lines), checked first in ev_value:
- It reads the text once into a list of steps: numbers, variables, the four operations, powers, functions,
  implicit multiplication.
- It replays the list with the parser's own calls (v_add, v_mul, v_pow, and the function bodies, now
  `fn_apply`), in the same order, on the same values. So every result is bit for bit the parser's.
- It takes only what it can replay exactly. Lists, matrices, sigma, derivatives, integrals, add-in functions,
  Ans, i, factorial, degree marks and anything unusual go to the parser.
- On any error during a replay, the parser runs the line again from the start. Its error, error reason and
  position are the ones the user always saw.
- It is off while a value is being injected, inside a nested evaluation, and for text over 127 characters.
- The function table lookup also checks the first letter before comparing the whole name.

**How it was checked.**
- `sim --value` evaluates each line over 40 x values in Radian and Degree. `SIM_NOEVCACHE=1` turns the cache
  off.
- 12,176 expressions were run with the cache on and off: 1,178,160 output lines (value bits, ok and error reason),
  identical. 236,484 of them were values; the rest were errors.
  - The expressions come from a random generator (/tmp/opt1/gen.py, four seeds): deep nests of every function
    the evaluator knows, mixed(), RndFix, implicit products and powers.
  - Each seed adds 44 lines the cache must refuse or that must fail: lists, matrices, i, Ans, factorial,
    degrees, unbalanced brackets, 1/0, ln(0), 10^400, tan(90).
- opt1test keeps 1,244 of those lines, on against off.
- Every screen in perfbench and the suites is the same.

### 3. Glyphs: every key redraws the screen, one font bit at a time

**What was wrong.** Each character was drawn by looking up its font cell from the OS ROM address once per pixel
row, and every bit was walked to the end of the row, blank columns included.

**What changed.** prop_char, math_char and glyph1 find the cell once. They walk each row's bits only to the
last set one. The mask keeps the same columns, so glyphs wider than 16 columns still draw 16, exactly as before.

**How it was checked.** All screens are the same. Typing in Calculate went from 1.52M to 1.36M a key
(opt1test: typing < 1.45M).

### 4. Graph dots

**What was wrong.** dot3 clipped every pixel of its square on its own.

**What changed.** The square is clipped once.

**How it was checked.** The graph screens are the same (perfbench, gt suites).

### 5. Size: pictures copied into several files

**What was wrong.** Five small pictures were defined as `static` in 2 to 5 files each:
- the F-key badge strip `badge_fk` (528 B) and the pen strokes `stroke_art` (220 B), each in gt_setup.c,
  stat.c and settings.c;
- the fraction icon `frac_art` (64 B), in equation.c, gt_setup.c, stat.c and dist.c, and again as badges.h's
  `frac_icon_bits`;
- the mixed-fraction icon `mixed_art` (64 B), in five files;
- the More icon `more_icon[24]` (96 B), in calc.c and gt_func.c.

**What changed.** Each is defined once, in art.c, and declared in art.h. `frac_icon_bits` is `frac_art`. The
copies were compared word for word before they were removed. recur.c's own `more_icon[17]` is a different
picture and stays. The g3a is 2,168 B smaller.

**How it was checked.** opt1test checks each is defined only in art.c. All screens are the same.

### 6. Size: packed images stored twice

**What was wrong.** packed_assets.c had 134 arrays, and 51 of them repeated an earlier one. Most were the same
16-colour palette. Two images are the same picture under two names: status_list = stat_status, and
gt_lin_pick1s = gt_lin_icon1.

**What changed.** mkpacked.py writes each palette and packed-pixel array once. A later image whose array
matches points at the first. Each image is still unpacked into its own buffer, as before. Nothing writes to a
palette (they are const and flagged read-only). The g3a is 2,700 B smaller.

**How it was checked.**
- Regenerating with the old generator reproduced the committed file byte for byte, so the comparison starts from
  the committed file.
- The new file was parsed, and every one of the 67 images has the same header, palette values and packed bytes
  as main's.
- opt1test keeps an md5 per image (opt1_packed.txt, recorded from main's file) and checks no array appears twice.
- The sim draws its images from mkassets.py, not packed_assets.c, so the screen suites can't see this change. The
  per-image check is what covers it, plus a DEVICE-TODO line.

### 7. The search word cache in the file

The cache from item 1 first had an initial value, so its 1,376 B went into the g3a. It now starts at zero, which
is the empty query with no words: the same thing splitting "" gives. It went to bss, saving 1,376 B.

## Kept as they are

- **CAS answers.** Area's EXE (8.4M), Trig Solve's result tab (8.6M) and the costliest EXEs in the corpus
  (up to 22M) are the CAS doing the work. Each is many cas_eval calls, once per answer, not per key. Making them
  faster means changing the CAS's algorithms, which risks the answers. Wrong answer is the north star's first
  rule, so that is not a job for a speed pass.
- **HOME (2.4M at start-up)** is mostly the simulator's plain-C dsubimage of the icons. gint draws these in
  assembly, so the sim's count overstates it.
- **Off (SHIFT AC, 80M) and on (ON, 116M)** are the power-off and boot animations, fixed length by design.
- **Frames.** Every sequence pushes the same number of frames as before. Drawing less would change what the
  screen shows between keys, and each push is one DMA.
- **Dead code.** The build already drops unreferenced functions (`--gc-sections`). The statics the compiler
  calls unused were never in the file.

## Tests

- **opt1test (new, 382 checks, in run.sh and baseline.txt):**
  - screen hashes against main for every perfbench sequence and a novice corpus sample (opt1_screens.txt);
  - 63 search runs (opt1_search.txt);
  - the line cache on vs off over 600 expressions (opt1_exprs.txt);
  - cost bounds that main's build fails: search letter, search word, graph draw, pan step, Root,
    Intersection, typing (`OPT1_SIM=<main's sim>` shows them fail);
  - the 67 packed images and no array twice;
  - the shared pictures defined once.
- **ez2test, check cost-pan-step:**
  - It said a repeated pan step must cost less than the first, exact one.
  - The line cache made the exact step itself cheap: 6.6M on main, 2.3M now.
  - So "repeats cheaper than the exact frame" no longer measured what it meant to.
  - It now says the repeats are under 2.2M and under the exact frame (main's repeats: 2.8-2.9M; now 1.84M).
  - Same case count; it checks the same thing more tightly.

## Inbox

~/dev/cg100/inbox-opt1.md did not exist at any check (before measuring, before each optimisation step, before
the size pass, before finishing). No notes were acted on.

## For the calculator

Lines added to ~/dev/cg100/DEVICE-TODO.md (prefix "opt1:"). The sim counts x86 instructions. On the SH-4 without
an FPU, the graph and the line cache could gain more or less, and only the device can show whether the search
pause is gone.
