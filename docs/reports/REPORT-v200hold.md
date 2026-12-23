# REPORT v200hold: keys that repeat while held, lists that scroll fast (CG100+ 2.0.0)

Branch v200hold. No other repo was touched. Nothing was flashed, copied to a calculator, pushed or published. Everything here ran in the
PC simulator or in the emulator (Casio's OS 02.20, both builds): **none of it was run on a real calculator**.
No inbox notes came in for this job.

## 1. Holding keys

**Was:** only the four arrows repeated while held (and DEL, with CG100+'s extras). The page keys and the zoom keys did one step a press.

**Now (extras on):** PAGE UP and PAGE DOWN repeat wherever they move through something, and so do + and - as zoom. The first repeat comes
400 ms after the press, then one every **150 ms**. That is six to seven pages a second: my estimate of what can still be read
in passing, and slow enough at the start that an ordinary press does not turn into two pages. It was not tried in the hand, so it is on the
list for the real calculator. Both times are constants in `lib/cg.h`.

- **A screen asks for it.** After a page key has moved something and there is more to go, the screen calls `key_hold_on()`. Nothing asked
  means one press, one step, so no switch or choice can start to flicker.
- **The end of a list holds.** A held arrow or page key stops at the first or last row, and only a fresh press goes round. Held DOWN went
  round and round before. The lists do this through one helper (`list_step`).
- **Letting go stops at once.** The next repeat is only made when the program asks for a key and the key is still down, so slow drawing
  queues nothing.
- **+ off:** exactly as before: the arrows repeat, held DOWN goes round, nothing else repeats.

![Question's list opened; DOWN held for 5 seconds now; the same before: it had gone round](../shots/v200hold/question-held.png)

### Which keys repeat

| Screen | PAGE UP / DOWN |
|---|---|
| Popup lists: TOOLS, Settings and its search, FORMAT, any list in the popup window | repeat |
| Catalog, its search, HOME's search, Solve a Question | repeat |
| HOME's grid, Help, CG100+ page in System, Memory's lists | repeat |
| Calculate: history, Working | repeat |
| Graph&Table's table, Recursion's table, Statistics (lists, form, results), Distribution (choice, setup, list results) | repeat |
| Spreadsheet (a page of rows), Financial's list of modes | repeat |
| Python editor and shell | repeat |
| Database: My files, notes, tables, pictures and PDF pages, lessons, the list of elements | repeat |
| Formula forms: what each input is | repeat |
| My theme's brightness (also + and -) | repeat |
| Graph&Table full screen, Financial's graph full screen | one step: a switch |
| 3D Graph: pages, pairs, which graph is traced | one step: a choice that goes round |
| 3D Graph: cross-section | one step (see Proposals) |
| Choices that go to the first or last (popup choices, Distribution's tail, Statistics' sampling popups) | one step |
| Equation's cells, Graph&Table's and Recursion's editors, Financial's setup, the periodic table | one step: first / last |
| Two-line choices (Spreadsheet, User Name), Python's character strip | one step |

**+ and - (zoom)** repeat on every graph (Graph&Table, Recursion, Statistics, Conics), 3D Graph, Geometry, and pictures in My files. They
stop at the zoom limit; a graph's window stops repeating before the numbers get out of hand. A typed + or - never repeats.
Digits, letters, OK, EXE, BACK, AC and the menu keys never repeat.

A few small forms still go round while an arrow is held, as before: the cells of Equation's and 3D Graph's grids, Conics' setup rows, a
value being typed in Statistics or Distribution, and the histogram's three settings.

### Proposals (not done)

- 3D Graph's cross-section slider moves with the page keys: holding would help, but the graph is drawn again for each step.
- PREV TAB / NEXT TAB held in a PDF, as the page keys now do.

## 2. Lists that scroll slowly

**Was:** each step in the Catalog's window unpacked the whole panel again pixel by pixel, named, translated, measured and drew every row,
and sent the whole screen. The popup lists (TOOLS, Settings) drew all their rows when they scrolled.

**Now:** a step draws the row that was lit and the row that is. A scroll moves the rows that stay and draws the new ones. The panel, the
top line and the scrollbar are drawn only when they change, only the changed lines go to the screen, and the names on show are kept. Drawing
a glyph or a filled box is also cheaper everywhere. All of it is in one place in `catalog.c` (`win_begin`, `win_rows`,
`win_end`), and a search row is drawn by one function (`search_row`), where a picture can be added later.

### Instructions for a step

Simulator, thousands. Goals: 150 inside the window, 250 for a scroll or a page.

| List | Before: step / scroll / page | Now: step, at most | Now: scroll or page, at most | Worst language or theme |
|---|---|---|---|---|
| Solve a Question | 893 / 898 / 945 | 57 | 161 | 61 / 176 |
| HOME's and Calculate's search | up to 987 | 55 | 202 | 60 / 231 |
| Catalog | up to 956 | 90 | 179 | 106 / 210 |
| Catalog > All | up to 846 | 67 | 139 | 72 / 145 |
| Settings | 334 / 770 / 810 | 98 | 224 | 107 / 239 |
| Settings' search | 326 / 781 / 807 | 98 | 219 | not measured |
| Formula list | 335 / 762 / 744 | 94 | 181 | not measured |

"Worst" is the highest of French, Spanish in a dark theme, a dark theme and Large Text.

### A held DOWN

Emulator, Question's list. The emulator runs the normal build from RAM and the giac build from flash, but it does not make flash slower to
read, so **the two builds gave the same times**. What flash costs on the real calculator is not measured. The emulator is set to 45 million
instructions a second, and at that speed the old list nearly kept up. So the same was run at a third and about a sixth of that speed:

Light. The two slower speeds were run before Menu Animations were merged; the first line was run again after, with the same result:

| Emulator's speed | Before: key to screen | Before: between steps | Now: key to screen | Now: between steps |
|---|---|---|---|---|
| 45 M/s | 31 ms | 33 to 35 ms | 2 ms | 30 ms |
| 15 M/s | 93 ms | 97 ms (10 a second) | 6 ms | 31 ms (32 a second) |
| 8 M/s | 175 ms | 221 ms (4 to 5 a second) | 10 ms | 31 ms (32 a second) |

In a dark theme the colours are mapped on top of that. The simulator's cost of a key leaves this out, so it was measured on its own:

| Dark theme, at 45 M/s | Before | Now |
|---|---|---|
| Instructions for the theme's colours: step / scroll | 1,400 / 1,830 thousand | 570 / 737 thousand |
| Key to screen | 71 ms | 16 ms |
| Between steps, held | 85 to 90 ms (11 a second) | 30 ms (Femboy Dark too) |

Most of it was the dimmed screen on both sides of the popup, worked out again for each row. Now only the popup's inside is mapped. The
dark themes were not run at the slower speeds: at 15 M/s a step would take about 40 ms by these numbers, so there the 30 ms pace would not hold.

Both builds, no step dropped at 50 ms or 30 ms. Held PAGE DOWN: the first repeat after 406 ms, then 150 ms each. At the end of the hold the
emulator's screen was the same, pixel for pixel, as the same row drawn as a whole frame: Light and a dark theme in both builds, Femboy Dark
in the normal one.

**With the new Menu Animations:** they compare each frame with the one before. A single press still glides, as a whole frame. A held key's
repeats were never animated, so those take the quick way, and the kept frame is brought up to date.

### Opening the list, and typing

Question's list opens for 3.13 M instructions (was 3.44 M). A typed letter costs 2.1 to 2.5 M (was 2.8 to 3.3 M). What is left is
the search itself: comparing words, looking for typing mistakes and trying to solve what was typed. That was left alone.

### Other long lists: for v103perf

These draw a whole page each step, a different cause. Thousands of instructions a step, now:

| List | A step |
|---|---|
| HOME, to another page of the grid | 2,393 (inside a page 298) |
| Formula form | 1,080 |
| Calculate's history | 1,000 |
| Spreadsheet | 1,004 |
| Database's first list | 985 to 1,112 |
| Physical constants | 965 |
| Statistics' lists | 932 |
| Periodic table | 860 |
| Python's list of files | 847 |
| My files | 777 |

## 3. Tests

- **v200holdtest (new, 169 checks).** The key code of the calculator itself on a clock (first repeat, pace, letting go, slow drawing,
  the extras off); keys held in the simulator (repeats, screens that don't, the ends, the + off); 84 random walks in seven lists, in Light, a
  dark theme, Femboy Dark, French, Spanish in a dark theme and Large Text, where **every frame is compared pixel for pixel with a full redraw**, and
  every changed pixel must be in the part sent; and the cost limits above, the themes' too.
- **costtest:** of 579 keys, none costs over 3% more than on main, but for one that varies by 10% between runs of the same build (finding
  intersections of two trig graphs: 16.1 to 17.8 M; the work counted is the same). The total is 11% lower. Keys above the old baseline: 173 on
  main, 17 now.
  Its check of kept pictures: 629 of 629 frames the same.
- **A crash found on the way:** the quicker glyph drawing wrote outside the screen for a label at a huge coordinate (a damaged Geometry
  file, v101geom3test). Fixed before the first commit.
- **Tests changed:** searchtest, v1trigtest, v110searchtest and v110maths1test read the words drawn after a key. Only changed rows are
  drawn now, so they run with `SIM_SLOW=1`, which draws everything. v110searchtest also compared the cost of a letter at HOME with Calculate's
  as a ratio (1.4). Both got cheaper by about the same amount, so the ratio rose; the limit is now 2 M over Calculate's and 8 M in all (14 M before).
- No reference frame was recorded again.
- **The last full run**, with main 82629a6a9 merged: every suite at its baseline. Calculator build: 0 errors, no new warnings,
  CGOS.g3a 3,119,684 bytes (limit 3,145,728: **26,044 left**). The giac build is 6,261,648 bytes.

## 4. For the maintainer

- `lib/keys.c` and `lib/cg.h` gained `key_hold_on()` and its two times. cg100-sdk has the same lib: the change is needed there too, and
  was not made.
- For a real calculator: the pace of the held page keys and zoom, the Question list in the giac build, and that sending only part of the
  screen shows no tearing. They are on the list of device checks.
