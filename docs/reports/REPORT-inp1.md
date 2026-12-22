# INP1: lag spikes, keys replayed after a spike, EXE on Equation, SHIFT+AC off

Branch inp1, from main 62ddbc2. Sayer's note (5 Dec 20:00): "random lag spikes, input lag, it spamming the same input
after a lag spike, pressing EXE to go to the next page on Polynomial and other tools", plus 20:28: SHIFT + AC (OFF)
from any screen. No inbox notes came in (~/dev/cg100/inbox-inp1.md never existed during the job).

Every suite in tests/run.sh is at or above its baseline. The new tests/inp1test.py passes 95 of 95. vartest went from
152 to 153 (one new check: below). The calculator build is clean (0 errors): CGOS.g3a is 1,355,940 B, against
1,355,204 B for main (+736 B).

## 1. What caused the "random lag" and the repeated keys

Two things in the shared code, neither tied to one app:

- **Every key repeated, EXE and digits included.** lib/keys.c started an auto-repeat for any key held more than
  350 ms, then every 60 ms. It also set the repeat deadline when the key went down. So when a key was held through
  a slow step, the deadline had passed by the time the program looked again, and the repeat fired at once, then
  every 60 ms. (A Trig Solve result or a Graph Solve answer is a slow step on the calculator.) A student pressing
  EXE firmly on a slow screen got a second EXE (or more) right after the screen came back. That is the "spamming
  the same input after a lag spike". Casio's OS doesn't repeat EXE or digits at all: in the emulator a digit,
  DEL, LEFT or EXE held for 2 s gives one press.
- **The pause save landed where the next key was.** keywait.c wrote the whole state file (remove, create, write,
  through an OS world switch) 1.5 s after the last key. On the calculator that's a flash write. A 1.5 s pause is
  a student reading the next part of a question, so the write often started just as the next key came, and that
  key waited for it.

The CPU cost of keys didn't change and wasn't the cause. Typing keys cost 1.2–1.5M (host instructions, sim
SIM_COST) on every screen measured: Calculate, Polynomial, Simultaneous, Trig Solve.

### The 20 worst keys (costtest, all 579 keys; cost in host instructions)

| # | sequence, key | before | after | evals |
|---|---|---:|---:|---:|
| 1 | gt-zoom #11 1 | 18.66M | 18.65M | 1518 |
| 2 | trig-isect #3 4 | 17.92M | 17.69–19.0M (noise, below) | 1736 |
| 3 | gt-gsolve #15 OK | 14.03M | 13.97M | 1084 |
| 4 | trig-view #4 1 | 9.40M | 9.40M | 501 |
| 5 | gt-gsolve #6 OK | 8.56M | 8.52M | 427 |
| 6 | trig-solve #11 NEXTTAB | 8.38M | 8.38M | 0 |
| 7 | trig-root #4 OK | 7.96M | 7.92M | 708 |
| 8 | trig-isect #4 RIGHT | 7.66M | 7.66M | 0 |
| 9 | gt-tools-vwin #10 BACK | 7.52M | 7.52M | 393 |
| 10 | os-gt #2 5 | 7.24M | 7.24M | 381 |
| 11 | gt-linear #6 OK | 6.96M | 6.95M | 381 |
| 12 | gt-graph-first #2 OK | 6.96M | 6.95M | 381 |
| 13 | gt-viewwindow #26 BACK | 6.96M | 6.95M | 381 |
| 14 | gt-pan #15 OK | 6.88M | 6.88M | 381 |
| 15 | gt-pan #2 RIGHT | 6.79M | 6.79M | 381 |
| 16 | gt-linear #11 DOWN | 6.76M | 6.76M | 381 |
| 17 | gt-zoom #8 OK | 6.76M | 6.76M | 381 |
| 18 | gt-linear #12 UP | 6.76M | 6.76M | 381 |
| 19 | gt-pan #5 DOWN | 6.75M | 6.75M | 381 |
| 20 | gt-pan #1 RIGHT | 6.75M | 6.75M | 381 |

All 20 are graph plots and graph solves; perf2 already worked on them. This job didn't change what they compute.
What it changed is that they can no longer turn a held key into a burst of keys. The trig-isect #3 count moves
between 17.69M and 19.0M from run to run on both main's sim and this one: that is the counter under load, not a
change. `costtest`: 579 keys, 0 slower than the baseline.

### The key layer, before and after (inp1keys.c: lib/keys.c with a made-up clock and key matrix)

| what happens | main | inp1 |
|---|---|---|
| a digit held 2 s | 28 digits | 1 |
| EXE held 2 s | 28 EXEs | 1 |
| EXE held 1.1 s while its solve takes 1 s | 3 EXEs (2 fired the moment the solve ended) | 1 |
| RIGHT held through an 800 ms step | repeats the moment the step ends, then every 61 ms | next repeat 500 ms after the step |
| RIGHT held on a screen where each step takes 150 ms | back to back, no gap | one every 278 ms (150 ms of work + 125 ms) |
| a key tapped and let go during a 1 s step | dropped | dropped (not replayed) |
| a key pressed during a 1 s step and still held after | once | once |
| RIGHT held 2 s | first repeat at 357 ms, then every 61 ms | first repeat at 500 ms, then every 125 ms |

## 2. What changed, key by key

### Any screen (lib/keys.c, shared by every add-in)
- **Held keys:** only UP, DOWN, LEFT, RIGHT and DEL repeat: after 500 ms, then every 125 ms
  (`key_repeats()`, `KEY_REPEAT_FIRST_MS` / `KEY_REPEAT_NEXT_MS` in cg.h). Digits, EXE, OK, AC, the operators and
  the menu keys give one press however long they're held. Graph&Table's + and − zoom no longer repeat either.
- **After a slow step:** a gap of more than 100 ms between two key scans (`KEY_STALL_MS`) means the program was busy.
  A key held through it starts its wait again: 500 ms if it hadn't repeated yet, 125 ms if it was already repeating.
  Nothing fires the moment the screen comes back, and a key pressed and let go during the busy time is never seen.

### Any screen (cgos/src/keywait.c)
- **Pause save:** now after 5 s without a key (was 1.5 s). Leaving CG100+, SHIFT+AC and the start-up load still save
  at once. Leaving an app still saves at the next pause, as since perf2.
- **SHIFT then AC = OFF**, on HOME, in every app and in popups. It's handled once, in `os_key_filter()`, which
  every key goes through (the sim's keys too):
  1. SHIFT shows its indicator as before.
  2. AC saves the state: the open app's record and the file, if it changed. The save also records which app is
     open.
  3. The screen goes black and the backlight goes off. Every key except ON is ignored.
  4. ON brings back the same picture. The app then gets a second SHIFT, so SHIFT (and ALPHA after SHIFT) is off,
     as on the OS after ON.

  SHIFT SHIFT AC, or SHIFT, another key, then AC, is a plain AC.
- **Started again after an off** (after a reset or a battery change; vars_resume, kept in the file's META record):
  CG100+ opens the app that was open, as SAVE1 saved it, instead of HOME. HOME then shows that app lit.
  If CG100+ was turned off on HOME, it starts on HOME.

### Equation > Polynomial and Simultaneous (equation.c), checked against the emulator
- Typing a value and pressing EXE stores it and goes to the next cell, as before. Simultaneous goes on to the next
  row's first cell. On the last cell the value is stored and the cell stays lit.
- **EXE with nothing typed now solves**, from any cell, and shows the Result tab, as on the OS. It used to move to
  the next cell, and on the last cell it did nothing. With all zeros it's Math ERROR, as on the OS.

### Equation > Solver (solver.c)
- EXE on the equation goes to Solve for (as before).
- **A pick in the Solve for popup (EXE or OK) now goes on to the next line** (the value of the unknown), as on the OS.
  It used to stay on Solve for. So EXE, EXE, EXE from the equation reaches the value row as Casio's does.

### CG100+ forms (Trig Solve and the other x_eqx forms, Formula Solver)
Not changed. They already follow one EXE flow (UX8): EXE confirms the field and moves down, and the last field
leads to Execute, where EXE runs. inp1test checks that Trig Solve's EXE … EXE gives the same result as NEXTTAB.
Casio's own Distribution form opens a popup row on EXE. That was seen in the emulator and CG100+ already does it.

## 3. Checked against the real OS (emulator, CDP 9335)

The shared emulator wasn't running. It was started and stopped inside each probe script, in the foreground.

| screen | keys | sim vs emulator |
|---|---|---:|
| Polynomial, after 1 EXE | DOWN OK OK 1 EXE | 0 px |
| Polynomial, last cell | … MINUS 3 EXE 2 EXE | 0 px |
| Polynomial, EXE solves | … 2 EXE EXE | 0 px |
| Polynomial, EXE on the first cell (Math ERROR) | DOWN OK OK EXE | 0 px |
| Simultaneous, row wrap | OK OK 1 EXE 2 EXE 3 EXE | 0 px |
| Simultaneous, last cell | … 6 EXE | 0 px |
| Simultaneous, EXE solves | … 6 EXE EXE | 0 px |
| Solver, EXE on the equation | DOWN DOWN OK x = 2 EXE | 0 px |
| Solver, pick moves on | … EXE EXE EXE | 0 px |
| Calculate after SHIFT AC (ON) | 1 2 + 3 SHIFT AC ON | 0 px |

The PNGs are in tests/inp1_ref/, and inp1test compares against them.
- **Repeat:** the emulator's keys don't repeat when held (2 s on 1, DEL, LEFT or EXE gives one press), so Casio's
  rate couldn't be measured there.
- **Off:** the emulator doesn't draw an off state. After SHIFT AC its screen is the same line with SHIFT gone, and
  after ON it's the same screen and state.

## 4. Tests

- **inp1test.py (new, 95 checks):**
  - the key layer (13);
  - SHIFT+AC on 21 screens: HOME, Calculate (line, history, Tools, Catalog, Settings, ALPHA), Equation (Type,
    Polynomial editor, typing in a cell, Result, Solver), Trig Solve, Graph&Table (Function, Graph, Table),
    Statistics, Distribution (list and form), Recursion, Num Ineq. Each checks a dark screen, keys ignored while
    off, the screen back after ON and SHIFT off;
  - the save and the resume, with SIM_STORE;
  - 9 EXE-flow frames against the emulator, plus Trig Solve.
  - It's added to baseline.txt as 95 of 95.
- **vartest:** "every kind" read back a META record of layout 1 (2 bytes). CG100+ now writes layout 2, which adds a
  byte for the app to resume, so that record is expected to change. The new check is that it reads back
  [2, list file, 0]. Older files still load: layout 1 has no resume byte. 152 → 153.
- **run.sh:** every suite at or above baseline. No reference frame changed.
- **Outside run.sh:**
  - simulttest 12/12.
  - costtest: 579 keys, 0 slower.
  - formtest 481/486, the same 5 fails on main's sim (typing, typing_tall_top, typing_tall_bottom,
    loss_letters_form, slope_filled), so they were already there.

## NOT VERIFIED (needs the calculator)

- **The repeat timing (500 ms, then 125 ms)** is the fx-9860/CG SDK's default (Bkey_Set_RepeatTime 20 × 25 ms,
  5 × 25 ms), because the emulator can't hold a key. The repeat set (cursor keys and DEL) is also from the older
  OSes. Hold DEL, an arrow and a digit on the real OS and compare. The values are one place in lib/cg.h.
- **SHIFT+AC on the device.** It is not the OS's power-off:
  - no PowerOff call is known for the fx-CG100 (gint's table has 0 for it, which is why `gint_poweroff()` crashes);
  - the loader may not make new OS calls;
  - the OS's own GetKey handles SHIFT+AC only for keys it reads itself.

  So CG100+ saves, turns the backlight off with lib's `backlight_off()` (the OS's own first power-off step, already
  used for dimming), draws a black screen and sleeps 50 ms between key scans until ON. To check on the device:
  - the panel looks off;
  - ON brings back the same screen;
  - the current drawn while "off", which is surely more than a real off: the CPU still wakes at 250 Hz and the LCD
    controller stays on;
  - the OS's own auto power-off still can't run while CG100+ is open (bat1).
- **The pause save at 5 s:** how long the flash write really takes on the device wasn't measured (the sim has no
  clock). If the batteries come out within 5 s of a change, that change is lost (it was 1.5 s).
- Graph&Table: SHIFT on a function row opens the row for typing (CG100+ already did this). After OFF and ON the row
  stays open with SHIFT off. Not compared with the OS.

## Left

- **A real power-off:** find the OS 02.20 PowerOff routine (the code GetKey runs on SHIFT+AC, or the OS's auto
  power-off). Then `os_hw_off()` (keywait.c) can call it through a world switch, after the same save. bat1 needs
  the same thing for auto power off.
- **Casio's busy indicator:** while a long step runs, the OS shows a busy mark. It wasn't measured in the emulator
  (a slow calculation needs setting up), and CG100+ shows none.
- **Graph costs:** the graph plots (6.7–18.7M, the whole top 20) are unchanged. gt_clear.c already keeps and shifts
  its columns on a pan, yet a pan step still evaluates 381 times. Worth a look in a graph job.
- **For inp2 (parity):**
  - Casio's Solver popup is titled "Solve for:", in a smaller, left-aligned panel. CG100+'s is a big centred
    "Solve for".
  - On Casio's Solver an empty equation + EXE gives "No Variable". CG100+ opens the line for typing.

## Files

- lib/keys.c, lib/cg.h, README.md: repeat set and timing, the stall rule, the KEYS_HOST hook for the test.
- cgos/src/keywait.c: os_key_filter, os_power_off, os_hw_off, os_resume_app; IDLE_MS 5000.
- cgos/src/os.h, main.c, home.c (home_select), vars.c/.h (vars_resume, META layout 2): the resume.
- cgos/src/equation.c (EXE solves), cgos/src/solver.c (a pick moves on).
- cgos/sim/sim.c: keys through os_key_filter; the off state (keys ignored until ON); the resume in SIM_APP=os.
- cgos/tests/inp1test.py, inp1keys.c, inp1_ref/ (11 emulator PNGs), baseline.txt, vartest.py.
