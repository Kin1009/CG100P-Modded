# REPORT v110slider: sliders for letters in graphs

Branch `v110slider` (worktree `~/dev/cg100-addins-v110slider`, from main febd8094). One commit with everything and
this report.

No other repo or branch was used, so there are no v110slider branches elsewhere. A throwaway detached worktree of main
febd8094 (`/tmp/v110s/main`) built main's simulator and giac build for the A/B checks below. It has been removed.
Nothing was flashed, copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v110slider.md`): looked for at the start, before each major step and before finishing. It
never existed, so there were no notes to act on.

## Read this first: the 2 MiB, and a merge note

Main's CGOS.g3a was **2,096,680 B, 472 B under the 2 MiB** that gint1test, batlogtest, v1giactest, v101tlbtest and
v101crashtest check. The sliders could not fit. So first I made room without taking anything out:

* `x_eqx.c`: every Question form had a `field_t f[MAXF]` (16 rows × 20 B) built into it, so the 97 forms took 31 KB
  of flash, mostly empty rows. Each form now points to an array of its own size: `field_t const *f`, written as a
  compound literal `(field_t const[]){ ... }`. The forms that were copied and changed at run time (`fform`, `tform`)
  copy their rows into a static array of their own first. **This saved 17,392 B.** Question's forms are unchanged
  (opt1, homes, v1 suites all at baseline). A `#pragma GCC diagnostic` around the table keeps the build as quiet as
  main's: the rows leave `tag` out (NULL), as before.
* **Merge note:** a branch that adds or edits a form in the old syntax (`"Title", N, {`) must write
  `"Title", N, (field_t const[]){` instead, or it will not compile.

Now: **CGOS.g3a 2,088,784 B, 8,368 B under 2 MiB** (main −7,896 B; the sliders themselves are ~9.5 KB).
The giac build (CGOS-giac.g3a): static RAM (.data+.bss+.gint.bss) **506,464 B against main's 505,616 B (+848 B)**,
in a `ram` region that is 1019 KiB since the v1hw toolchain. My first version added 7.3 KB: two 3 KB copies of the
letters (`value_t[26]`). Those now share one buffer, `gt_vars_spare`, with draw_graph's thin-curve copy that was
already there. v1giactest (the giac build booting in cgemu) passes 52/52.

## 1. Sliders in Modify (Graph&Table > Graph tab > TOOLS > Modify, + on)

* **What was wrong:** Casio's Modify already moves one letter by its Step with LEFT/RIGHT and redraws, with the
  previous curve thin. But it shows the letters only as `A=0`. It has no range and no idea of where the value
  sits. It never says what changed, and a whole redraw per key costs ~2.1–2.3 M instructions in the sim. A student
  doing A-level transformations (y = a f(b(x + c)) + d) had to work out the words from the picture.
* **What changed** (all with + on; + off is Casio's screen, see 4):
  * **A thin bar for each letter**, next to Casio's `a=1` rows: an 80-px track with end ticks and a zero tick, and a
    rounded thumb in the row's colour (magenta for the row selected, as Casio's selected row). The default range is
    −5 to 5, plus the current value if it lies outside. LEFT/RIGHT move by the Step and stop at the ends. A typed
    value outside the range widens the range to it.
  * **TOOLS > Slider Range** (a 4th row in Modify's Tools, after Copy, Zoom and Pan): a Casio form with `amin` and
    `amax` for the selected letter. It only accepts min < max.
  * **Kept with the graph:** the ranges and the Step are saved in CG100P.VAR (new app record VA_APP_SLIDER = 13, a
    slot unused on every branch) and are there next time.
  * **Sensible start:** a letter that multiplies its graph (the graph is flat at 0 and not at 1) and is 0 starts at
    1. So y=a(x+c)²+d opens as y=x², not as a flat line. The other letters stay as they were.
  * **Letters as the formula draws them:** lowercase a, b, c when Lowercase Letters is on, capitals when it is off.
  * **The transformation in words** at the top, for the selected letter, from the graph with that letter at its
    neutral value (0, or 1 if it multiplies) to the graph now:
    * "Translation by the vector" with the column vector (−2 over 0, 0 over 1), drawn in curved brackets;
    * "Stretch parallel to the y-axis, scale factor 3" (or the x-axis, scale factor 1/2), as p/q fractions up to
      twelfths, else 10 digits;
    * "Reflection in the x-axis" / "Reflection in the y-axis";
    * a negative factor: "Reflection in the x-axis and a stretch parallel to the y-axis, scale factor 2";
    * when the line that stays put is not an axis (d≠0 in a(x+c)²+d), the words name it: "scale factor 2, with
      y=1 fixed", "Reflection in the line y=1". **Correctness choice:** "stretch parallel to the y-axis, scale
      factor 2" alone would be wrong there (that stretch keeps the x-axis, not y=1), and a wrong answer is the
      worst outcome.
    * The words are only shown when they have been checked numerically for this graph: the graph is sampled at 12
      x values (at least 4 in its domain) at the letter's value, its neutral value and 3 probes. The kind (TY, SY, TX,
      SX) must hold at every point, and factors and shifts are snapped to exact fractions. Anything else (x²+ax, xᵃ,
      a letter in two graphs, graphs other than y=) shows no words, never guessed ones.
  * **Live, only what changed:** while Modify moves a letter, the background, axes, grid and every graph that
    does not use it are drawn once and kept (a key without the letters). Each key redraws only the moving curves and
    the thin "before" curve, and the samples of the last value are kept, so going back is free.
* **How checked:**
  * `tests/v110slidertest.py` (new, in run.sh, 90/90). It runs **30 word cases**, from y=a f(x), f(bx), f(x+c),
    f(x)+d with x², x³, sin, cos, eˣ, ln, 1/x, a/x, |x| and ax+b, including negatives, fractions, fixed lines
    (y=2, x=−1) and cases that must say nothing (x²+ax, xᵃ, a(x−a)²). **Every description shown is checked against the formula in Python at 200 x values**: the graph at the
    letter's value must be exactly the plain graph translated, stretched or reflected as the words say. It also
    covers bars and thumbs by pixel, stops at ±5, typed 8 widening, Tools' 4th row, the Slider Range form,
    Step 0.5, persistence through SIM_STORE, a=1 at the start, lowercase, two graphs, and a letter in two graphs
    showing no words.
  * **The kept pictures equal a full redraw** (SIM_SLOW=1, no caches) for 6 key sequences in Light, Full Screen,
    Dark and OLED.
  * **Speed** (SIM_COST, instructions a key, + on against Casio's own Modify with + off), y=a(x+c)²+d:

    | key | + on (sliders) | + off (Casio's Modify) |
    |---|---|---|
    | RIGHT | 1.35 M | 2.10 M |
    | RIGHT | 1.47 M | 2.34 M |
    | LEFT | 1.26 M | 2.34 M |
    | DOWN (next letter, words) | 1.46 M | 2.34 M |
    | UP | 1.36 M | 2.34 M |

    The test fails if LEFT/RIGHT ever cost as much as Casio's, UP/DOWN more than 15% over, or a LEFT/RIGHT step reaches 1.6 M.
    A formula memo while classifying (`gt_memo`: the formula is parsed once, not per point) took DOWN from 3.0 M
    to 1.46 M.

## 2. Finding it

* **HOME search:** new entry **"Sliders  Modify"** (catalog.c screens[], appended last so no row moves). Keywords:
  slider, sliders, modify, animate. EXE says "Graph&Table, Graph tab: TOOLS > Modify (a, b, c in y=)". The words
  transformation, translation and stretch are left to the existing Transformation entry. The test types SLIDER
  from HOME and opens it.
* **Help:** one line on Help's Graph&Table page: "TOOLS > Modify: a slider for each letter in y= (a, b, c).
  LEFT/RIGHT move it; the words at the top name the transformation."
* **Novice route** (test): HOME 5, type the formula, Graph tab, TOOLS 4, DOWN, LEFT LEFT: the translation words.
* No Settings row: none was needed.
* + off: no Sliders in search, no extra Tools row (checked).

## 3. Re-recorded frames and baselines

* `cgos/tests/opt1_search.txt`: 44 of its 63 search runs re-hashed. In all 44 the only difference is the one new id
  61489 (Sliders), and only in lists for queries under 4 letters ("i", "s", "de", "li", "er", "id", ...), where the
  search matches letters inside labels. Every other id is in main's order. Checked by diffing main's and the
  branch's SEARCH logs line by line, then regenerating only that file (opt1's other parts untouched; 396/396).
* `cgos/tests/v110slider_frames/` (new): 6 frames of Casio's Modify with + off, **recorded with main's simulator**.
* `baseline.txt`: `v110slidertest 90 90` added. No other baseline changed.

## 4. Seamless and untouched

* **SIM_VANILLA=1 (+ off) is the OS:** Modify with + off matches main's simulator frame for frame (6 frames: open,
  RIGHT, DOWN, sin, six letters, Tools). Capitals, no bars, no words, three Tools rows, no stop at 5.
* **Light screens not touched are pixel-identical to main**, + on and + off: Graph with and without letters, Trace,
  Graph TOOLS, Table, View Window, Key Points, Sketch, HOME, Dyna Graph (4 states), HOME search lists. The only
  screen that differs is Help's Graph&Table page (its new line and longer scroll bar).
* **Daily screens** (power-off animation, black, ON, HOME): identical to main (pixel diff empty).
* Every theme and Full Screen: see the sheet below. Words, vector, bars and thumbs are legible in Light, Dark, OLED,
  Full Screen and Dark Full Screen, and the kept pictures equal a full redraw in each (test).

## 5. Pictures (docs/shots/v110slider/), all looked at

* `sliders.png`: 21 screens: start (a=1), stretch, reflection, translation by (−2,0) and (0,1), stretch with y=1
  fixed, reflection in y=1 with stretch, sin(bx) b=2 and b=−1, Tools, Slider Range, Step 0.5, + off Modify and
  Tools, Dark, OLED, Full Screen, Dark Full Screen, HOME search "SLID" and its EXE, Help.
* `daily.png` / `daily-before.png`: the daily screens on this branch and on main (identical).

## 6. Suites

`cd cgos && tests/run.sh`: **ALL AT BASELINE**, v110slidertest 90/90 included (first full run: everything but
opt1, see 3; after the fixes, every suite at baseline). **One timing note:** in the last full run v101tlbtest hit
run.sh's 900 s timeout (exit 124) under the parallel load. It passed in the first full run and 42/42 on its own
(`tests/run.sh v101tlbtest`), which takes close to that limit. It runs CGOS-cmtest.g3a in cgemu, which does not open
Graph&Table's Modify, so I read it as load, not the branch. Calculator build: 0 errors (warnings as on main). The
CGOS-giac, CGOS-cmtest and hwbig builds succeed.

## 7. Device-only (DEVICE-TODO.md, one line each)

The speed of a held key, legibility at arm's length, persistence after power off, and the giac build starting.

## Notes on the rules

* NORTH STAR "wrong answer worst" decided the fixed-line wording and the rule that words are only shown after a
  numerical check. The cost is that some letters (one in two graphs, mixed transformations) show no words.
* "Light screens untouched stay pixel-identical" clashes in one small place: a new Help line lengthens the page, so
  the scroll bar on its first screen moves. I took that as part of the feature.
* Not done (left for later, simpler is better): words for several letters combined, and Dyna Graph is still the
  OS's stub in CG100+, so there was nothing there to break (checked identical).
