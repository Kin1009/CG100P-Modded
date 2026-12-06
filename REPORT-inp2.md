# INP2: keys that acted unlike the real OS on the exam screens, and the cursor

Sayer, 5 Dec: "overall input parity still isn't the same as Casio's, there are big holes everywhere" and "the
cursor can go invisible when exiting apps". Every difference found is in ~/dev/cg100/INPUT-PARITY.md (app,
screen, key, Casio, CG100+, status).

Branch: inp2 has rig1 and bat1 (which has inp1) merged in first. None of them was on main: the chain left them
UNMERGED because main had uncommitted changes. inp2 builds on inp1's key layer, as the brief says. The bat1+rig1
merge had one conflict, in tests/baseline.txt (both added a line), and kept both lines.

## How it was compared

- The same keys went into the real OS (the emulator, CDP 9335, US region, started and stopped in each
  foreground batch) and into the simulator (SIM_APP=os, + off, Radian), from HOME. The emulator gets the US
  HOME badge, the sim the UK one.
- 75 cases, 110 frames: Calculate (line, history, OK on a result, errors, popups, Catalog), Equation (Type list,
  Polynomial, Simultaneous, Solver), Graph&Table (list, rows, View Window, graph, table), Statistics (List Editor,
  Setup), Distribution (list, form, result).
- Each emulator frame is the closer of two shots 450 ms apart, so a cursor caught in its off phase doesn't
  count. Each difference was looked at, and the case was dropped where the emulator's own state was to blame:
  Equation reopens with the last degree and unknowns, and the emulator sometimes drops a key at 350 ms per key.
- The tools are in cgos/tests/inp2probe/ (README there).

## What changed, key by key

### Calculate (calc.c)
- **EXE or OK on an empty input line after a result** runs the last calculation again, as on the OS. With
  Ans+1 that gives 3, 4, 5 ... It used to do nothing. With no history it still does nothing (measured).

### Graph&Table (gt_func.c)
- **BACK on the View Window** that opens when NEXTTAB goes to the Graph tab returns to the Function list, with
  the lit row kept (measured). It used to close the window and draw the graph. Draw (OK on its row) still draws.
- **PREVTAB from the Table** opens the View Window over the Table, not over the Function list, and BACK goes
  back to the Table.
- **RIGHT, OK or EXE on a lit function row** opens it with the cursor at the start, as on the OS: then 2 on
  y1=x gives y1=2x. It used to put the cursor at the end (y1=x2). LEFT still opens it at the end, which matched
  the OS already.

### Statistics (stat.c)
- **DEL on a list's last value** deletes it, and the new last value is lit, as on the OS. It used to light the
  empty row below. DEL on a middle value is unchanged, and matched the OS already.

### Equation (equation.c)
- **No cursor on the value being typed for a Polynomial or Simultaneous cell.** On the OS that line has none:
  8 frames over 2 s, never a cursor. Its place is still worked out, so a long value still scrolls with ◀ and ▶
  (field_line).

### The cursor, in every input line (math2d.c/.h, keywait.c, popup.c, sim.c; calc.c's own blink removed)
Before, only Calculate's cursor blinked, with its own timer and its own redraw (BAT1's box copy). Every other
input line had a fixed cursor: the Solver line, Graph&Table rows, Statistics cells, Distribution fields and
CG100+'s forms. On the OS they blink. The emulator shows Graph&Table rows and Statistics cells alternating.

The blink state now lives in one place, `m2_blink` (math2d.h):
- **Drawing.** Each time math2d draws a cursor it keeps the cursor's box, the pixels under it and the pixels of
  it. At the end of that top-level `m2_draw`, it draws the expression again without the cursor over the box and
  keeps that picture. That covers INS's |>, which takes the place of the next character, and anything drawn
  over the cursor after it. Only the rows the expression covers are saved and put back.
- **Blinking.** The one key wait every app uses (`os_key_wait`, keywait.c) swaps the box every 0.5 s and sends
  only the box to the display (`cg_update_rect`: no layout, no whole frame). It does this only while the cursor
  is live:
  - it was drawn since the last key (a key-count stamp), and
  - the screen there still shows it.

  With no live cursor there is no timer at all: HOME, lists, results, graphs.
- **Keys.** Any key shows the cursor again at once, and the app draws its next frame.
- **Popups.** Every popup's dimmed background drops the cursor (`popup_dim`), so nothing blinks behind a popup.
  A box that something else has drawn over is never blinked, because of the "still on the screen" check.

So the cursor is drawn and blinking in the right place after HOME and back to an app, BACK out of TOOLS,
Catalog, VARIABLE or SETTINGS, AC, an error, SHIFT+AC then ON, the pause save, a restart (SIM_STORE) and with +
on. It never blinks behind a popup or on a screen without an input line. inp2test checks each of these.
Calculate's `wait_key` is now just the shared wait.

The sim's BLINK key (and PAUSE=, for time passing) drive the same state, so every suite sees the same blink.

## Tests

- **inp2test.py (new, 81 checks, in baseline.txt):**
  - 11 fixed differences against the emulator's frames (tests/inp2_ref/, 0 pixels apart in either blink phase);
  - 5 behaviour checks: Ans moves on, PREVTAB/BACK back to the Table, Draw still draws, DEL on a middle value,
    LEFT;
  - 22 input lines that blink, each with its frame recorded (inp2test_frames.txt);
  - time passing (PAUSE), a key in the off phase, a restart;
  - 15 screens where nothing may blink: popups, Catalog, an error popup, a history line lit, lists, results,
    the View Window, the graph, and Equation's cell value.
- **tests/run.sh:** every suite at baseline (puttest needs cgos/CGOS.g3a built first: 19 of 19 before the build,
  20 of 20 after).
- **One reference frame changed:** perf2test "polynomial cell long" (eeee2caf945a194d → 8e1d70ed27a4aa3c). The
  only change is that the cell's value no longer shows a cursor. That was measured on the OS (inp2_ref/
  eq_cell_typing.png is the emulator's frame, which inp2test matches at 0 px).
- **bat1test:** the same 109 checks. While the Equation cell's cursor blinked, its "equation-typing: nothing runs
  while idle" check failed. With the cell's cursor gone, as on the OS, it passes again; only its comment changed.
  bat1test's other blink checks (Calculate, 0 frames, box copies only) pass with the shared blink.
- **arrtest** (INS frames, both phases): 22 of 22, now through the shared blink.
- **Outside run.sh:**
  - costtest: 579 keys, 0 slower than the baseline. The settle pass costs one extra draw of the line with the
    cursor, which stays under the 15% limit.
  - formtest: 311 of 486, the same on main (62ddbc2) and on this branch before any inp2 change (inp1 reported
    481). Something on main or in the environment, not inp2; not looked into.
  - simulttest 12 of 12.
- **Calculator build:** `./build.sh cgos`, 0 errors, CGOS.g3a 1,360,872 B.

## NOT VERIFIED (needs the calculator)

- **The blink on the device:**
  - its 0.5 s timing (cg_ms);
  - that `cg_update_rect` of a 3×22 box looks right on the panel;
  - the cost of the settle pass (a malloc of the expression's rows, about 22-60 × 396 × 2 bytes, and one extra
    draw of the line) on a slow input line.

  The sim has no real clock.
- **The blink period on the OS:** the emulator's samples look like 0.5 s on and 0.5 s off, but this wasn't timed.
- **EXE on an empty line when the last history line is an error, a Mat Result or a list window:** it runs that
  line again, which raises the same error or opens the same window. Not compared with the OS.
- **The + toggle:** I couldn't find its key path in the sim quickly. It closes like any popup, and "+ on" is
  covered (calc-plus-on, trig-solve-field), but toggling it and coming back isn't tested.
- **Statistics Setup tab:** the emulator, with no type chosen, opens a "Select Type" popup on NEXTTAB. CG100+
  always has Calculate Statistics chosen. This depends on state: a fresh OS may start like CG100+, and stattest
  matches the scrape.

## Left

- Distribution result graph:
  - EXE on the OS shows x-axis numbers and a ^ mark in the title bar (its purpose isn't clear from one frame);
    CG100+ opens Enter Value.
  - The y axis is labelled every 0.1 on the OS, every 0.2 here (looks).
- Graph&Table Table: the OS draws a blue closing bracket right of the last column; CG100+ doesn't (looks).
- Not probed yet:
  - G-Solve (Root, Max, Intersection) and Trace keys;
  - Equation result pages after a real solve (the emulator's remembered state got in the way);
  - Statistics result pages;
  - Catalog search with several letters;
  - PGUP/PGDOWN.

  inp2probe is ready for them; mind the emulator's state, and use small batches.
- formtest 311 of 486 on main (see Tests).
- Rules trial: no rule made things worse here. Rule 5 ("Casio screens keep Casio's keys") settled every case;
  none of the changes touches a CG100+ extra.

## Files

- cgos/src/calc.c: EXE/OK repeat; Calculate's own blink removed (wait_key is the shared wait).
- cgos/src/gt_func.c: View Window BACK back to the tab it came from, drawn over that tab; rows open at the start.
- cgos/src/stat.c: DEL on the last value.
- cgos/src/equation.c: no cursor on the cell's value (m2_cursor_off).
- cgos/src/math2d.c/.h: m2_blink (box, under/on pictures, settle pass, live check, set, key), m2_cursor_off.
- cgos/src/keywait.c: os_key_wait blinks a live cursor; a key shows it (wait_done).
- cgos/src/popup.c: popup_dim drops the blink.
- cgos/sim/sim.c: BLINK and PAUSE drive the shared blink; a key shows it.
- cgos/tests/inp2test.py, inp2test_frames.txt, inp2_ref/ (11 emulator frames), inp2probe/; baseline.txt
  (+inp2test 81); perf2test_frames.txt (one frame); bat1test.py (a comment).
- ~/dev/cg100/INPUT-PARITY.md (outside the repo).
