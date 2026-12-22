# REPORT v101fix: CG100+ 1.0.1 hotfix

Branch **v101fix** in this repo (worktree ~/dev/cg100-addins-v101fix, from main 029cf5ae). The job is Sayer's brief of
18 Dec 2026 (15:07/15:12, after 1.0.0 shipped at 15:01), plus every note in ~/dev/cg100/inbox-v101fix.md. The inbox
was re-read before each major step and again before this commit.

**Other repos: none.** No branch was made anywhere else. cu-loader is untouched, as the brief asked. These were
only read: the giac core (~/dev/khicas-cg100-v1giac, build/light/giaccore), the toolchain (~/dev/cg100/toolchain-v1hw)
and the 1.0.0 loader (~/dev/cu-loader-v1release/build/mpm.bin).

**Not done by me:** nothing was flashed, copied to a calculator, pushed, published or released.

## Checks at the end

- **`cd cgos && tests/run.sh`: ALL AT BASELINE.**
  - The baseline only went up: calctest 1867 → 1875, v1hookstest 47 → 59, opt1test 392 → 393.
  - New suites: v101apptest 86, v101listtest 45, v101boottest 14, v101settest 88, v101darktest 18.
  - v1osapptest (61) is gone. v101apptest (86) checks the new route.
- **Calculator builds: 0 errors.**
  - `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos` → cgos/CGOS.g3a. Its warnings were all there before.
  - `tools/build-giac.sh` → cgos/CGOS-giac.g3a.
  - `CG_ROM_MIB=8 CG_TOOLCHAIN=~/dev/cg100/toolchain-v1hw ./build.sh hwbig` is for v1hwtest (69/69).
- **The cgemu suites** (v101boottest, v101settest, v101darktest; v1giactest as before):
  - They run Casio's OS 02.20 with the storage unlock and the 1.0.0 loader. The flash is private: ~/dev/cg100/v101fix/p100, mode 700.
  - Each CG100+ build is put in the storage and started from the loader's list, as on the calculator.
  - The harness is cgos/tests/v101emu.py. The driver is cgos/tests/v101boot_emu/main.go.
  - No Casio frame, state or OS byte is in the repo. Casio's HOME is only compared with itself within one run.

## Item 1: the OS-app hand-off removed

**Before.** In 1.0.0 (v1osapp), HOME's Spreadsheet, Geometry, Prob Sim, Conic Graphs, Python and E-CON5 left CG100+
for Casio's own app through the loader.

**Changes:**
- **apps.c:**
  - The apps not built are weak stubs: `STUB(fn, index)` shows "Not built yet." and `LATER(fn, index)` shows "Coming in a future update." (`app_coming`).
  - A real definition of the function replaces its stub, so v101sheet and v101probsim slot in with no other change.
  - Spreadsheet and Prob Sim are STUB. Geometry, Conic Graphs, Python, E-CON5, Financial, Dyna Graph and 3D Graph are LATER.
- **Hand-off code removed** from lib/cg.h and lib/sys.c (the request to the loader), main.c and apps.h (`os_handoff`),
  and the simulator (cg.h, sim.c, SIM_OSAPP).
- **The tour's first page** said "All of Casio's apps, plus tools for". It now says "Casio's calculator, plus tools for".
  No help or tour text says CG100+ opens Casio's apps.
- **v1osapptest.py and v1osapp_emu/ are deleted.** **v101apptest.py (86 cases)** checks each of the nine, extras on and off:
  - opened by its badge key, and by the arrows and EXE;
  - its page appears and CG100+ is not left;
  - HOME and BACK come back to HOME with the cursor on the app;
  - the source checks (no hand-off left in lib, the sim or cgos).
- **Device check:** one DEVICE-TODO line.

## Item 2: one width for every list

**Before.** The right end of the lit bar and the scrollbar position differed from list to list. Some bars stopped short with
no scrollbar ("weird indent"). Thumbs were 4 px, or sat inside the edge. HOME used Casio's thumb at x 374–377.

**Changes.** The shared helpers in os.h:
- `list_end(has_scrollbar)` is `FR_W-1` (x 383; 395 in Full Screen) with no scrollbar, and `FR_W-5` (x 379) with one.
- `LIST_SB_X` (`FR_W-2`) places the 3 px thumb flush at x 381–383.
- Popups: `POP_BAR_END` is 351, or 347 beside the popup's own thumb (`popup_scrolls`, set by popup.c while a scrolling list draws).

Every list takes its x from these: calc.c, catalog.c, cudb.c, database.c, dbconst.c, dist.c, equation.c, gt_func.c, help.c,
home.c, memory.c, numineq.c, onboard.c, popup.c, recur.c, solver.c, stat.c, sysapp.c, varmenu.c, x_basen.c, x_eqx.c,
x_formula.c and x_freebody.c. The rule holds with SIM_VANILLA too, as the brief says.

**Proof that the moves are strip-only:**
- **tests/v101stripcheck.py** compares every PNG that differs from HEAD with its old self.
  - Every changed pixel must lie in `conform.list_strip_mask`: x 374–383 under the status bar, the popup strip, Full Screen and the cgemu panel offsets.
  - Run with these six allows: `python3 tests/v101stripcheck.py --allow '*onb_ref/page1*' --allow '*onb_ref/page3.png' --allow '*search-welcome.png' --allow '*v1giac_ref/exit-first-exe.png' --allow '*v1giac_ref/off-on.png'`
  - Result: **513 frames moved: 507 only in the strips, 6 outside.**
  - The six outside are explained further down: onb_ref page1 (×2) and page3 change the tour text; search-welcome and the two v1giac HOME frames show HOME's new Question cell.
- **tests/v101replay.py** covers the four suites that keep only frame hashes (inp2test, nov0fix2test, nov0fix3test, worktest).
  - Every sim call is logged through a wrapper and replayed on main's sim and this tree's.
  - Result: **336 unique calls: 114 the same, 218 strip-only, 0 outside** (4 SIM_STORE calls skipped).
- **opt1_screens.txt** (hashes, `opt1test --update`) moved for both reasons, the strips and the Question cell. Its routes use badge keys, so they open the same apps as before.

**Suites whose reference frames moved, and why:**

| Suite (frames) | Moved | Why |
|---|---|---|
| homes4 / homes3 / homes2 | 92 / 77 / 41 | the lit bar and thumb on HOME's lists (strip) |
| tpl1, ux9, pfix2, tok, pfix4, ux7, ux, pfix3, ux6, pfix1, perf2 | 42, 37, 31, 25, 25, 22, 20, 15, 12, 12, 7 | strip |
| v1db_ref | 28 | strip (Database lists) |
| v1giac_ref | 16 | strip; the spinner gone (item 4); exit-first-exe and off-on: the Question cell (re-recorded from the new giac build) |
| onb_ref | 6 | strip; page1 tour text (item 1); page3 the Question line; search-welcome shows HOME's Question cell behind it |
| v1inst_ref | 5 | strip |
| hash lists: homes2/3/4, inp2, nov0fix2/3, perf2, pfix1–4, tpl1, ux7, ux9, worktest, opt1_screens | – | strip (proved by v101replay or by their PNGs); opt1 also the Question cell |

**New suite: v101listtest (45).**
- The cases are every list screen: + on, + off, and Full Screen for HOME, scrolled HOME, System > CG100+, Database constants, My files and the Catalog.
- The bar's end and the thumb's columns are found in the pixels. Source checks: the helpers exist, and list_end is used ≥ 30 times.

**Previews:** docs/shots/v101fix/lists/*-before.png and *-after.png (20 screens).

## Item 3: "Start in CG100+" didn't work

**Cause, found in cgemu with the 1.0.0 chain.**
1. **The restart flag.** Casio's PowerOff keeps the OS in RAM: ON resumes it, and the loader's start hook only runs when the OS starts.
   - So after a short off from Casio's HOME, ON came back to Casio's HOME, whatever the setting.
   - CG100+'s start hook ran only after a cold start (or a long off).
2. **The exit key.** Leaving CG100+ ("Exit CG100+?" → EXE) let the EXE reach the loader's Add-ins list while still held down.
   - The list then started CG100+ again. With Start Off, CG100+ "would not stay closed".
   - Cause: cgos's os.h maps `key_wait_release()` to "mark the key"; lib's real wait is `(key_wait_release)()`.

**Fixes, all in CG100+, none in cu-loader:**
- hook/offhook.c: a new payload mode bit **HOOK_RESTART 0x100**.
  - With it, the power-off payload sets the OS's restart flag before PowerOff: the byte its deep branch reads, 02.20 0x8C073514, 02.00 0x8C072034 (`restart_os[]`).
  - The next ON then restarts the OS, the start hook runs, and CG100+ opens.
- oshook.c writes mode `| 0x100` into CUHOOKS.BIN when Start in CG100+ is On (the hook ids allow it).
- offhook_bin.c is regenerated (`sh cgos/hook/build.sh`).
- main.c: `(key_wait_release)()` before CG100+ ends, so no key is down when the loader takes over.

**Checks:**
- **v101boottest (14, cgemu).** Each screen after ON is compared with the same run's CG100+ HOME (left by the tour) or Casio's HOME (before the off):
  - Start On: off from Casio's HOME, ON → CG100+; a 30 s off → CG100+; off inside CG100+ → CG100+.
  - Start Off → Casio's HOME.
  - Start set in System > CG100+, then off from Casio's HOME → CG100+.
  - Start turned On, then switched off at once in Settings → CG100+ (the power-off save).
  - Power-off Effect Casio with Start On → CG100+.
  - Leaving CG100+ reaches Casio's HOME, with Start On and with Start Off.
  - The giac build: Start On → CG100+.
  - Source checks.
- **v1hookstest:** 47 → 59. The CUHOOKS.BIN layouts with 0x100, and the payload run on both OS images: it sets only that byte, for each mode.
- **Device checks:** short off on a real 02.20 and on an 02.00 (no emulator for that), and the exit after the tour. See DEVICE-TODO.

## Item 4: Settings toggles lag

**Cause.** Each toggle saved from inside the key:
- `calc_save_settings()` wrote CG100P.CFG.
- Start in CG100+ and Power-off Effect also wrote the loader's CUHOOKS.BIN and CUSTART.BIN.
- An OS file write blocks for 200 ms or more, and Casio's busy spinner appears on the status bar. In the giac build each toggle took 220 ms or more before it was redrawn.

**What REPORT-opt1.md missed:**
- It measured in the sim, counting x86 instructions per frame. There, a file write is a host `fwrite`: free, with no spinner.
- So it timed the redraw, not the OS file write behind every toggle. It never measured the settings toggles at all.
- Only the real OS (cgemu) shows that cost.

**Changes:**
- settings.c: `calc_save_settings()` now only sets `cfg_dirty`. `settings_files_later()` marks the loader's files too. `settings_flush()` writes what is marked.
- sysapp.c (Start in CG100+, Power-off Effect) and onboard.c (the tour's Start toggle) use `settings_files_later()`.
- **Saved later, never lost.** The files are written:
  - at the pause save (keywait.c `pause_save`, IDLE_MS = 5 s after the last key, with the variables);
  - when CG100+ is left (main.c);
  - before a power-off (keywait.c `power_off`).
- After the pause save, `dupdate()` runs when the OS was called. On 1.0.0 the spinner of every pause save (Calculate's variables too) **stayed on the status bar** until something else was drawn. Now it is cleared in about 100 ms.
- The sim's IDLE key and its end flush the same way.

**Timings.** cgemu, a frame every 10 ms, from the key to the row's change. The before columns are 1.0.0.

| Row | normal before | normal after | giac before | giac after |
|---|---|---|---|---|
| Full Screen | 40 ms + spinner | 20–30 ms | 220 ms + spinner | 20 ms |
| Start in CG100+ | 330–340 ms + spinner | 20 ms | > 600 ms (about 1 s) + spinner | 20 ms |
| Battery Warning | 30 ms + spinner | 20 ms | 220 ms + spinner | 20 ms |
| Lowercase Letters | 30–40 ms + spinner | 20 ms | 230 ms + spinner | 20 ms |
| Unlimited Integers | 30–40 ms + spinner | 20–30 ms | 220 ms + spinner | 20 ms |
| Error Reasons | 30–40 ms + spinner | 20–30 ms | 220 ms + spinner | 20 ms |
| Exact ln and e | 40–50 ms + spinner | 20–30 ms | 220 ms + spinner | 20 ms |
| Theme (picker opens) | 30 ms | 20 ms | 20 ms | 20 ms |
| Power-off Effect / Power Mode (pop-up opens) | 50–60 ms | 50 ms | 40–50 ms | 50 ms |
| Level (giac, pop-up) | – | – | 40 ms | 40 ms |

**Previews:**
- docs/shots/v101fix/toggle-giac-before.png: Battery Warning in the giac build: before the key, the spinner at 10 ms, redrawn at 220 ms.
- docs/shots/v101fix/toggle-giac-after.png: redrawn at 20 ms; the pause save's spinner 4 s later; cleared.
- toggle-start-before.png and toggle-start-after.png: Start in CG100+ in the normal build.

**New suite: v101settest (88).**
- **The sim, every row of System > CG100+:**
  - its key writes no file, and the pause writes CG100P.CFG once;
  - the change is kept after the pause, after leaving with no pause, and after SHIFT AC straight away (written before the off);
  - toggled twice: one write, the first value back.
- **cgemu, both builds, every row:**
  - the first changed frame within 60 ms for a toggle and 100 ms for a pop-up;
  - no spinner in the first second;
  - the status bar clean after the pause save.
- **The giac Digits frames** (next section) and source checks.
- **Run against 1.0.0's builds, it fails 18 cases:** the spinner during the key, 220–330 ms redraws, and the Digits frames. So it holds the gain.

## Inbox notes acted on (all of them)

### giac Digits pop-up (15:28)

**Before.**
- With five choices, `choose()` drew the compact pop-up. It holds four rows, so its fifth ran off the screen (y 229).
- Number keys 4 and 5 did not pick.

**Change.** popup.c: `n > 4` (it was `n > 5`) uses the list pop-up, as Settings' other longer T_LIST pop-ups do:
- the same panel, title at the left, row spacing, check mark, lit row and number badges;
- all five rows on the screen, and keys 1–5 pick.

The row shows the chosen value ("50 ›"), the same way the Level row shows its value.

**Shots:** docs/shots/v101fix/digits-before.png, digits-after.png, digits-4-before.png, digits-4-after.png, digits-row-before.png and digits-row-after.png (cgemu, giac build).

**Test:** v101settest compares giac-digits, giac-row50 and giac-digits-lit with tests/v101set_ref/. These frames are CG100+'s own drawing over CG100+'s settings. It also checks that the pop-up's bottom edge is above y 212.

### Dark theme: stray lines on HOME that outlive the theme (15:28–15:31)

**Not reproduced in cgemu:**
- It has no data-cache model.
- In the sim and cgemu, every per-key Dark HOME frame was clean, before and after the fix.

**What a theme keeps in this run's memory, the hypothesis:**
- theme_present maps changed rows into a frame buffer kmalloc'd from `_ld1` and written through its P2 (uncached) alias.
- If cache lines of that block were dirty from earlier use, a later write-back puts old pixels over new frames: lines.
- They would stay until CG100+ restarts and the buffer is allocated afresh, which matches the notes.
- Also, find_lit/frame_bars tag colours in VRAM.

**Fixes, for every theme:**
- theme.c get_fbuf: the new buffer's cache lines are written back and dropped (`ocbp` over the block, through its P1 address) before the first P2 write.
- theme_set: switching to Light untags all of VRAM, so Light (which presents VRAM as it is) can never show a tag colour.
- keywait.c: after a wake, `theme_dirty(0, DHEIGHT-1)`, so the whole frame is mapped again.

**New suite: v101darktest (18, cgemu, both builds, Dark and Midnight):**
- the theme on, HOME roamed (arrows, PGDOWN/PGUP, an app and back), then Light: HOME equals HOME after CG100+ is left and started again (a clean full redraw);
- the theme on, SHIFT AC, ON: HOME equals a clean start in that theme;
- the themed HOME was really themed;
- no tag colours in the Light frames;
- source checks.

**Device check:** the lines on hardware. See DEVICE-TODO.

### Solve a Question is too hidden (16:35)

**1. The HOME cell.**
- **Placement.** "Question" (badge **0**) is at position 1, right after Calculate, with + on only.
  - It sits where a student starts: next to Calculate, and before Equation, Distribution and the A-level tools it uses.
  - Badge 0 was free; 1–9 and A–L were taken.
- **Look.**
  - The icon (assets/home_solve.png, packed) was drawn to the HOME cells' standard: a navy question sheet with a folded corner and text lines, and an orange "?".
  - It uses Casio's cell palette, 16 colours, with the same lit tile as the other cells.
  - The label is "Question", baked in like Casio's labels. "Solve a Question" is 112 px wide and a cell holds 90.
- **Behaviour.**
  - 0 or OK on the cell opens Solve a Question. BACK returns to HOME on the cell.
  - home.c maps cells to apps (`cell_item`, `app_cell`), so every app after it moves one cell along. Badge keys are unchanged.
  - With + off, HOME is Casio's own, unchanged (docs/shots/v101fix/home-plus-off.png).
- **Previews:** home-before.png (1.0.0), home-question.png, home-question-lit.png, home-question-dark.png and home-question-midnight-giac.png.

**2. The welcome tour.**
- The tour already has a "Solve a Question" page (what it does, in two lines).
- Its "how to open" line now reads "On HOME: Question, by Calculate, or [0]". It was "[CATALOG] on HOME, type question, [OK]".
- Previews: tour-solve-before.png and tour-solve-after.png.

**Suites updated:**
- onbtest frames: page3 and search-welcome.
- opt1test screens.
- v1giac_ref: two HOME frames.
- The HOME routes in clk1, dtable, level, normgt, notes, tail, theme2, themecost, ux6, themetest and femboy.
  - With the new cell, "HOME RIGHT×n OK" opened a different app. These routes now use badge keys (`HOME 2` …).
  - System is reached by its badge key (`TAN`).
- **theme2test, "switching" cost.**
  - It first failed (Femboy 1,387,160 > 1,330,000) after its SWITCH route was changed to badge keys.
  - That route had dropped the cheap arrow-move HOME frames from the average, so it measured something else.
  - SWITCH now keeps its arrows, one RIGHT more per app.
  - Femboy is 1,177,605 and Dark 1,131,732 per frame (main: 1,266,924 and 1,214,470).

## Daily screens (polish bar), docs/shots/v101fix/

All are from cgemu, normal build:
- home-question.png: HOME after start-up.
- home-question-lit.png
- startup-home.png: CG100+'s first frame.
- poweroff-1/2/3.png: the CG100+ power-off effect: logo, CRT line, dot.
- wake-home.png: HOME after ON.

**Checked by eye, frame by frame:**
- the Question icon's line weights, its badge and its lit tile against Calculate and Equation;
- the label's baseline;
- HOME's thumb flush at x 381–383;
- no spinner left on HOME or Settings;
- no stray pixels after the off.


## Device-only checks

10 lines prefixed "v101fix:" are in ~/dev/cg100/DEVICE-TODO.md:
- Start after a short off;
- 02.00;
- the exit after the tour;
- Dark lines on hardware;
- toggles and the save spinner;
- giac Digits;
- the HOME cell;
- list edges;
- the stub pages.
