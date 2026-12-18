# REPORT v1onb: a first-start welcome tour for CG100+ 1.0.0

Branch v1onb in ~/dev/cg100-addins-v1onb, from main 77923046 (Merge branch 'v1hw'). Part of 1.0.0.
Sayer, 17 Dec 22:38: "we should prolly have an onboarding screen".
Nothing was flashed, copied to a calculator, pushed, published or released; GitHub, Discord and the Pi were not
touched. No other repository was changed: **no v1onb branches elsewhere** (the emulator check reads
~/dev/cu-loader-v1hw's built mpm.bin and ~/dev/cg100/v1giac's cgemu and storage, read only).

## Inbox

~/dev/cg100/inbox-v1onb.md did not exist at the start, before each major step or before finishing (last read 18 Dec
00:51). No inbox notes were acted on.

## Results at a glance

| check | result |
|---|---|
| `cd cgos && tests/run.sh` | **ALL AT BASELINE**, 108 suites; new **onbtest 162 of 162** (run.sh via baseline.txt) |
| calculator build `./build.sh cgos` (cgdoom toolchain) | **0 errors**, CGOS.g3a 1,905,760 B (main/v1hw: 1,900,904 B; +4,856 B) |
| the 1.0.0 giac build `tools/build-giac.sh` | **0 errors**, CGOS-giac.g3a 4,997,884 B; static RAM .bss+.data+.gint.bss 496,656 B (v1hw's limit 1 MiB; still under the old 502,784 B) |
| the calculator builds in the emulator (cgemu, Casio's OS 02.20) | the tour at a first start, page 6, and "started again: HOME" are 0 pixels from the simulator's; the giac build's page 3 the same (onbtest section 10) |

## 1. The tour: when it shows

**What was wrong.** CG100+ had no onboarding: a new user landed on HOME with no idea what was new, where it was, or
how to get back to Casio's own screens.

**What changed.**
- `cgos/src/onboard.c`, `onboard.h` (new): `onb_run()` (the tour) and `onb_first_start()`.
- `settings.h` / `settings.c`: **SI_WELCOME**, a value (not a row) appended after SI_BATTWARN in CG100P.CFG: the tour
  version this CG100+ has shown (`ONB_VERSION` 1). Factory value 0. Because it is appended, a CG100P.CFG from any
  older CG100+ (fewer values, or the old 12-byte "CG12" file) reads 0: **an update shows the tour once too**, and
  keeps every other setting. A later version can show a new tour by raising ONB_VERSION.
- `main.c`: `onb_first_start()` right after the resume check, before HOME (and before the Femboy splash line):
  shown only when the extras are on and SI_WELCOME < ONB_VERSION. **Never with the extras off** (vanilla).
- Leaving the tour **any way** (BACK, HOME, OK on Start, HOME inside the Theme picker) sets SI_WELCOME and saves
  CG100P.CFG, the same way every setting is saved (`calc_save_settings`).

**How it was checked.** onbtest sections 1, 3, 4, 7 and 10: a first start (no CG100P.CFG) opens page 1; a CFG from
before the tour (count short of SI_WELCOME, whatever its last byte held) and an old CG12 file show it; an update keeps
the older file's Power Mode; a file with the flag set and the other suites' start go to HOME; BACK and HOME on every
page and OK on every page end on HOME's exact start frame with the flag saved; after BACK, HOME, OK x6 or a skip
from page 4, the next two starts are HOME; vanilla never shows it and saves nothing. In cgemu, the real calculator
build from an empty storage shows the tour, and BACK, Exit CG100+ (HOME TOOLS 1), EXE on CG100+ starts it again
straight at HOME: the flag was written and read back on the SH-4 (big-endian file, its checksum).

## 2. The pages

Six pages, one screen each, no scrolling. CG100+'s own look: the System pages' status bar and blue maths-font title
at y 24 (as System > CG100+), the Help page's menu-font rows, Casio's selection bar and chevrons on the last page.
A key is drawn as a small **key cap** (its name in the OS's small font in a rounded box), so the words match the
keyboard. The foot: "[BACK] Skip" left, the **page dots** in the middle (the page shown a blue pill), "Next [OK]"
right. **RIGHT, OK or EXE** go on, **LEFT** goes back, **BACK or HOME leave from any page** straight to HOME
(the CG100 has no EXIT key: BACK is its exit). No full stops at row ends: the menu font draws "." as a wide cell
(help.c drops them for the same reason).

| page | title | rows (as drawn) | where each claim was checked |
|---|---|---|---|
| 1 | Welcome to CG100+ | CG100+'s mark (its add-in icon: white plus, small orange plus); "All of Casio's apps, plus tools for / A-level and GCSE maths / Casio's keys and menus work as always: / CG100+ only adds to them" | NORTH-STAR rule 5 |
| 2 | Keys that matter | HOME: Every app; CATALOG: On HOME: search, like *tangent*; SHIFT ALPHA: The words above the keys; TOOLS: On an answer: Show Working; FORMAT: Exact answer or decimal; SHIFT TOOLS: Help, in Calculate | sim: home.c (CATALOG on HOME = search), Calculate's TOOLS menu on an answer lists "Show Working" (TEXTLOG), help.c (FORMAT, SHIFT TOOLS) |
| 3 | Solve a Question | "Whole exam questions, part by part / CATALOG on HOME, type *question*, OK / Pick the type, fill in what it gives: / every answer, with the Working to write"; **in a giac build only**: "Behind it all, *giac* checks the answers / and does the maths CG100+'s own can't" | REPORT-v1solve.md item 1, REPORT-v1solve2.md; REPORT-v1giac.md, giac_fb.h (giac_same, giac_value_ok: the checks); the giac rows follow `giac_on()` |
| 4 | Also new in 1.0.0 | *Database*: Periodic Table, Constants, / and My files: your own notes and PDFs; *Power Mode*: Battery Saver, Normal, Fast; *System > CG100+*: every CG100+ switch, / some for the whole calculator; Search finds any setting by its name | REPORT-v1db.md; sysapp.c pm_names; REPORT-v1pwr.md (Power-off Effect outside CG100+), REPORT-v1hooks.md (Start in CG100+ at power-on); SET2's settings search |
| 5 | Casio and exams | "Casio's apps look and work as Casio's / Plain Casio: HOME TOOLS OK, then HOME / Back: TOOLS on Casio's HOME, then EXE / *Exam Mode*: CG100+ never runs in it / Leave CG100+, start it on Casio's HOME / Practise on Casio's own apps for exams" | home.c (TOOLS: "Exit CG100+?"), cu-loader menu.c (HOME or BACK in the Add-ins list returns to Casio's HOME; EXE starts the add-in), REPORT-v1hw.md line 149 ("Nothing runs in Exam Mode: the loader refuses to call any add-in there") |
| 6 | Your first choices | see 3 | |

**How it was checked.** onbtest section 2: the six titles in order by RIGHT, OK and EXE; LEFT back on pages 2-6, LEFT
on page 1 and RIGHT on page 6 stay; each page's dot lit and the others grey (pixels); every drawn row ends inside
the screen (SIM_TEXTW), in normal and Full Screen; page 2 names the six keys; page 5 says how to leave CG100+ and
names Exam Mode; no giac rows without giac; sim-giac's page 3 has them, inside the screen. Section 9 pins 12 frames
(tests/onb_ref/: every page, page 6 with Power Mode lit, page 1 Full Screen, page 2 Dark, Help, search, Exam Mode).

## 3. The last page: first choices

Three rows as System > CG100+ draws them (maths font, 24 px rows, Casio's lit bar, value and chevron, the toggle),
a one-line hint in blue for the lit row, and a **Start** button (a Casio button, black when lit). **Start is lit
first, so OK on every page ends the tour.**
- **Theme** (Light shown): OK opens System's own Theme picker (`sys_theme_page()`, sysapp.c's `theme_page`), saved
  as there. Hint: "Colours of every screen: Light is Casio's".
- **Power Mode** (Normal): OK opens Casio's list popup "Power Mode:"; a pick is saved and applied
  (`settings_power_apply`), as System > CG100+ does. Hint: "Fast: quicker answers, more battery use".
- **Start in CG100+** (Off): OK flips it, saved, the loader's CUSTART.BIN and the OS hook's file synced
  (`settings_start_sync`, `oshook_sync`), as System > CG100+ does. Hint: "On: the calculator switches on in CG100+".
- **Start**: hint "Change these any time: System > CG100+".

Why these three: there is no user-facing vanilla switch on the calculator. "CG100+ Mode" was removed in cbb9d912
("No master switch"); `os_extras` is false only in the simulator (SIM_VANILLA) and the rig. So the brief's "theme or
vanilla" became: Theme (Light is Casio's colours), and Start in CG100+ (switch on into CG100+ or Casio's HOME); page 5
says how to get the plain Casio calculator (Exit CG100+). I did not add a master switch back.

**How it was checked.** onbtest section 5: the rows, values and hints (each hint inside the screen in normal and Full
Screen); DOWN from Start goes round to Theme; Power Mode's popup, Fast saved in CG100P.CFG and shown on the page and
afterwards on System > CG100+; Start in CG100+ On writes CUSTART.BIN, Off deletes it; the Theme picker opens, a pick is
saved and returns to the page, BACK keeps Light, HOME leaves for HOME with the flag saved; BACK in the Power Mode popup
keeps Normal.

## 4. Opening it again: Help and search

**What changed.**
- **Help** (Calculate: SHIFT TOOLS, or TOOLS > CG100+ Help): a new row "OK opens the welcome tour"; OK opens the tour
  and BACK (or Start) returns to Help. EXE, BACK, AC and HOME still close Help (OK closed it before).
- **Search** (HOME's CATALOG, and Calculate's SHIFT CATALOG): a row **Welcome Tour**, the last of the screens list (no row
  before it moves), scored by its own words only, like Solve a Question: *welcome, tour, getting, introduction, intro,
  onboarding, tutorial, guide*. "getting started" finds it by GETTING. Left out on purpose: **help** and **new**
  (opt1test's corpus types both; "new" on the way to NEWTON: every list there must stay main's) and **started**
  (its stem is STARTING's: "starting value" in a numerical-methods question would have listed it).

**How it was checked.** onbtest section 6: Help says it, OK opens page 1, RIGHT moves, BACK and Start come back to Help,
EXE still closes Help, TOOLS > CG100+ Help then OK works too; HOME search for welcome, tour, getting started,
getting, introduction, tutorial, guide lists Welcome Tour first and OK opens it; BACK from it is HOME's start frame;
Calculate's search lists it; tangent, solve, area, stationary points, normal distribution, differentiate, exam,
theme, power, new, newton, help, start, starting value never list it. searchtest 692, homesearchtest 47 and
opt1test 392 are unchanged.

## 5. Exam Mode on CG100+'s HOME

**What was wrong.** HOME > Exam Mode in CG100+ showed "Not built yet. HOME or BACK returns." The tour tells a student
that Exam Mode is Casio's own and starts from Casio's HOME; CG100+'s own Exam Mode cell contradicted it and left them
stuck.

**What changed.** `apps.c`: with the extras on, Exam Mode's page says "Exam Mode is Casio's own: CG100+ / never runs in
it / OK leaves CG100+, then press HOME / and open Exam Mode on Casio's HOME / BACK or HOME returns". OK returns GO_QUIT,
which leaves CG100+ exactly as HOME > TOOLS > Exit CG100+ does (the Add-ins list, where HOME is Casio's HOME). With the
extras off: the placeholder as before. The function is **weak**, like the stubs, so the private exam1 branch's own
exam_run still wins when main is merged into it.

**How it was checked.** onbtest section 8: the text, its rows inside the screen, BACK returns to HOME, OK leaves (in the
simulator's loop: HOME again), the extras off still the placeholder, the weak attribute in the source; frame pinned.

## 6. Every other suite starts at HOME

- **Simulator** (`sim.c`): SI_WELCOME is set to ONB_VERSION after the settings load unless **SIM_ONBOARD=1**, which
  keeps what was saved (no file: a first start). The simulator's HOME loop calls `onb_first_start()` as main.c does.
  No other suite sets SIM_ONBOARD, so none sees the tour.
- **Emulator suites** (v1giactest, v1hwtest run the calculator builds in cgemu from an empty storage, where a real first
  start now shows the tour, as it should for a user): `tests/onbcfg.py` (new) writes out/onb_seen.cfg, the factory
  settings with the flag set, packed big-endian as the SH-4 writes them, and both put it in the storage with
  `--file ...:CG100P.CFG`. A factory CFG behaves as no file (Degree, Lowercase Letters On, Light, backlight 0).
  In the full run before this file existed, v1giactest was 22 of 50 and v1hwtest 63 of 69 (the tour on their frames);
  with it, 50 of 50 and 69 of 69. (The very first run also lacked CGOS.g3a, the giac build and hwbig in this new worktree:
  puttest, gint1test, batlogtest and parts of opt1test/v1hookstest need them; all at baseline once built.)
- **v1hookstest**, one check rewritten (same count, 47): it asserted Battery Warning was the *last* CFG slot; with
  SI_WELCOME appended it now asserts the slot is the one right after giac Digits and that the file holds every slot
  (the older-file-loads-as-On check below it is unchanged).
- **ux2test**, 3 frames re-recorded (help-first, help-shift-tools, help-graph): the Help page gained its one row
  "OK opens the welcome tour", so the rows under it and the scrollbar moved by one row; looked at old against new,
  nothing else differs. Re-recorded under run.sh's environment (SIM_VANILLA=1 SIM_RAD=1 SIM_LOWER=0). 134 of 134.

## Shots (shots/v1onb/, for Sayer's review before 1.0.0)

| file | what |
|---|---|
| 01-page1-welcome.png | page 1, a first start |
| 02-page2-keys.png | page 2, the key caps |
| 03-page3-solve-a-question.png | page 3, normal build (no giac rows) |
| 04-page4-new-in-1.0.0.png | page 4 |
| 05-page5-casio-and-exams.png | page 5 |
| 06-page6-first-choices.png | page 6, Start lit |
| 07-page6-theme-lit.png | page 6, Theme lit, its hint |
| 08-page6-power-mode-popup.png | Power Mode's list popup over page 6 |
| 09-page6-start-in-cg100-on.png | Start in CG100+ switched On, its hint |
| 10-page6-theme-picker.png | the Theme picker opened from page 6 |
| 11-page1-fullscreen.png | page 1, Full Screen |
| 12-page2-dark-theme.png | page 2, Dark theme |
| 13-help-ok-opens-tour.png | CG100+ Help with its new row |
| 14-search-welcome.png | HOME search "welcome" |
| 15-search-getting-started.png | HOME search "getting started" |
| 16-exam-mode-in-cg100.png | Exam Mode on CG100+'s HOME |
| 17-emulator-first-start-real-os.png | the calculator build's first start in cgemu on Casio's OS 02.20 |
| 18-emulator-started-again-home.png | the same storage after BACK, Exit CG100+ and EXE: HOME |
| 19-emulator-giac-build-page3.png | the 1.0.0 giac build's page 3 in cgemu, with its giac rows |

## Device checks

Seven lines added to ~/dev/cg100/DEVICE-TODO.md (prefix "v1onb:"): the first start and never again on the calculator,
an update over an existing CFG, the power-on start with Start in CG100+ On, the first choices taking effect, the key caps
and logo on the real panel, rig replays on a calculator that has not dismissed the tour yet, and Exam Mode's OK route.

## After merging

- **The installer payload must be rebuilt from main after this merges**: v1inst ran before v1onb, so its CGOS.g3a has
  no tour.
- rig: a calculator whose CG100+ has not shown the tour yet takes the first replayed keys into it; dismiss it once
  (BACK) first (DEVICE-TODO line).

## Notes against the north star

- Rule 7 ("hints only where someone would otherwise be stuck"): the tour is shown once, every page is skippable with one
  key, and it holds only what a new user cannot find by looking (search on HOME's CATALOG, Exit CG100+, Exam Mode,
  where the switches are). Nothing on any other screen changed. I think the rule holds.
- "BACK/EXIT skips": the fx-CG100 has no EXIT key; BACK and HOME both skip.
