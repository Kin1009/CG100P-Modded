# BAT1: battery

Branch bat1. Sayer, 5 Dec 20:39: "the battery is going down fast" (CG100+ in daily school use).
No inbox notes came in (~/dev/cg100/inbox-bat1.md never existed during the job).

**inp1 is in this branch.** inp1 finished at 06:51, but the chain left it unmerged ("main has uncommitted
changes": the untracked bright/, rescue/ and storfix/ folders in ~/dev/cg100-addins). Auto power off needs
inp1's off route, so bat1 starts with `git merge inp1`. Merging bat1 merges inp1 too.

Results:
- Every suite in tests/run.sh is at baseline (ALL AT BASELINE).
- The new tests/bat1test.py passes 109 of 109 and is added to baseline.txt.
- costtest: 579 keys, 0 slower.
- The calculator build has 0 errors. CGOS.g3a is 1,359,432 B (inp1: 1,355,940 B; +3.5 KB).
- The hello add-in still builds on the changed lib.

## 1. What kept the calculator busy

### Wake-ups per second on the calculator, any screen, nobody pressing a key

| source | main | bat1 |
|---|---:|---:|
| lib's clock (sys.c tick; it also watches the kill chord) | 250 | 62.5 (CG100+ sets 16 ms; lib's default stays 4 ms for the other add-ins) |
| gint's keyboard timer (for getkey(), which nothing here uses) | 128 | 0 (stopped in cg_init) |
| the key wait's 8 ms sleeps (a timer set up and torn down each time) | 125 | 0 (the key scan rides on the clock tick: cg_idle) |
| **total** | **≈ 503** | **62.5** |
| while "off" (SHIFT+AC, auto power off): clock + gint keys + 50 ms scans | ≈ 398 | 15.6 (64 ms tick) |

Each wake-up is a few microseconds of CPU, so this part is small in absolute terms. The bigger costs were
these four:
1. The backlight never dimmed.
2. Nothing ever turned the calculator off.
3. The USB module stayed powered, with or without a cable.
4. Calculate redrew the whole screen twice a second for the cursor blink.

### What each screen does in 10 s with no key (the sim, PAUSE=10000)

"Wakes" means the app's own timers. "Frames" means whole-screen dupdate()s.

| screen | main | bat1 |
|---|---|---|
| HOME; every Equation screen (type, Polynomial, typing, Result, Solver, Trig Solve); Graph&Table Function / Graph / Table; Statistics; Distribution list and form; Recursion; Num Ineq; System; Calculate's Tools, Catalog and Settings | 0 wakes, 0 frames | 0, 0 |
| Calculate input line (the cursor blinks) | 20 wakes, 20 whole redraws: 25.4M instructions | 20 wakes, 1 whole redraw, then 18 boxes of 3 × 22 px: 2.0M instructions |
| Calculate with a history line picked (UP) | 20 wakes of a 500 ms timer that did nothing | 0 |
| Calculate's long-result viewer | 20 wakes of the same do-nothing timer | 0 |

How these were measured:
- **bat1:** the sim's new PAUSE token with SIM_PAUSELOG.
- **main's Calculate rows:** main's sim (no clock) with 20 BLINK tokens; instructions from SIM_COST, minus the same keys without the blinks.
- **main's do-nothing timers:** read from the code (`while((k = key_wait_timeout(500)) < 0) {}`, and wait_key's `continue` when a history line is picked).

### The rest of item 1 of the brief

- **Keys polled without sleeping:** none in the apps. Only lib's key waits polled (8 ms sleeps), and inp1's off loop (50 ms).
- **Redraws when nothing changed:** only Calculate's blink (above).
- **Cursor blink and exam badge timers:**
  - The blink is the only UI timer.
  - Its 2 a second now copies a small box and sends just that box to the display (cg_update_rect → gint's r61524_display_rect).
  - The first blink after a key draws the screen without the cursor once, as before, and keeps the box where the two pictures differ. bat1test checks the box pictures are the same as full redraws on six kinds of line.
  - There are no exam badge timers in CG100+.
- **The cable link:**
  - Before, cg_init() opened it at every start and it stayed open: the USB module, its PHY and its clock were powered all day.
  - Now cg_idle() closes it within 1 s when VBUS (INTSTS0.VBSTS) is low. It then looks again every 10 s, opening the link for about 10 ms to read VBUS.
  - A cable with no host (a charger) is let go after 30 s and looked at again after a minute.
  - Unplugged, the link closes at the next check.
  - All of this runs only from key waits, never during a calculation or a transfer.
- **Overclock:** none. Nothing in lib or cgos touches the CPG.
- **Background CAS work:** none. The CAS runs only on a key; nothing evaluates while CG100+ waits.

## 2. The OS's power features

All of this happens only in key waits, so a calculation or a file write is never cut off.

- **Dim:**
  - After the OS's Backlight time (System > Power Properties: 30 s by default, 1 or 3 min) with no key, the backlight goes to the OS's own dimmed state (backlight_dim()).
  - Any key brings back CG100+'s level, and the key also does what it does (as on the OS).
  - The idle time counts from the last key. After a step of more than 1 s (a slow solve) it counts from when the result shows, so the screen doesn't dim the moment the result appears.
- **Auto Power Off:**
  - After the OS's Auto Power Off time (10 min by default, or 60) CG100+ turns off by inp1's SHIFT+AC route: save, dark screen, backlight off, ON brings the same screen back.
  - It now also slows the clock to 64 ms and lets the cable link close.
  - backlight.c gained a "dimmed" flag. Without it, an off that followed a dim would have come back at the dim level.
- **The OS's settings in RAM (OS 02.20), found in the OS's code:**
  - Auto Power Off is the u32 at 0xFD8017BC, in half-seconds: 1200 = 10 min, 7200 = 60 min. The OS's Power Properties screen (0x803A02E4) writes it directly.
  - Backlight is the u8 at 0x8C0B11BC, in 30 s steps: 1, 2, 6. Its setter is 0x8029CD54, and the key loop dims at 60 half-seconds per step.
  - 0x8C0B11BA is Battery Settings (Alkaline / Ni-MH), not a power setting.
  - On another OS, or with a value out of range, CG100+ uses the OS's defaults: 10 min and 30 s.
- **System > Power Properties in CG100+:**
  - Before, this row of the System Manager did nothing.
  - It is now Casio's page: two rows (name, then the value right-aligned), and the popups with the current choice checked, the bar on the first row, and 1/2/3 to pick.
  - It writes the OS's own settings, so CG100+ and the OS always agree.
  - All six frames are 0 px from the emulator (tests/bat1_ref/).
  - The popup is a new compact one (popup_choose in popup.c): the panel fits the rows and the title is left-aligned. It is the same style inp1 noted for Equation's "Solve for:", so inp2 can reuse it.
  - This is Casio's own screen, made to work, not a CG100+ addition (rule 7).
  - Route from HOME: TAN (System), 5 × DOWN, OK.

## 3. How it is measured

- **The sim's PAUSE token:** `PAUSE=<ms>` in a key script means nothing is pressed for that long.
  - The sim now has a clock (cg_ms), and the app's timers fire during the pause.
  - The idle steps come at their times through the same keywait.c code the calculator runs: os_idle_next() and os_idle_step() (the pause save, the dim, the off).
  - SIM_PAUSELOG=1 prints one line per pause: app wakes, frames, boxes, box pixels, instructions (with SIM_COST). It also prints a line for each DIM, UNDIM, POWER OFF and POWER ON event, with its time.
  - SIM_DIM_S and SIM_OFF_S stand in for the OS's settings.
- **tests/bat1keys.c:** lib/keys.c on the host with a clock that moves one tick per cg_idle(). It counts the sleeps and key scans while the key waits wait.

## 4. Tests

- **bat1test.py (109 checks):**
  - The key layer:
    - 10 s with no key = 625 sleeps of 16 ms and one scan per tick;
    - 20 ms and 16 ms taps are seen;
    - the repeat comes at 512 ms;
    - lib's default tick is still 4 ms.
  - The 22 screens above, with no work while idle. Calculate blinks at exactly 2 a second, with at most 1 whole frame per pause.
  - The blink's box pictures equal full redraws (cursor on and off) on plain, fraction, power, scrolled, history and mid-line cursors. The old BLINK token gives the same pictures.
  - Dim at 30 s, 60 s and 180 s, and never with 0. A key undims and acts. Each key restarts the idle time.
  - Off at 10 and 60 min: dark screen, keys ignored, ON gives the same screen, keys work after it. Calculate turns off too.
  - The pause save at 5 s.
  - Power Properties: 6 emulator frames at 0 px; 2 picks at once; BACK changes nothing.
  - From HOME as a student would: 60 Min. picked turns off at 60 min, 10 Min. again at 10; Backlight 1 Min. and 3 Min. dim then; the setting holds in Calculate.
- **inp1keys.c:** its model of the key wait now sleeps one 16 ms tick (cg_idle). inp1test still passes 95 of 95.
- **Outside run.sh:** costtest 0 slower.

## NEEDS THE REAL DEVICE (also in ~/dev/cg100/DEVICE-TODO.md, for rig1)

- **Actual current draw:** idle on HOME and on Calculate, main vs bat1, and CG100+'s "off" vs the OS's own off. None of the savings above is a measured current.
- **Dimming:** the dim level, and coming back at CG100+'s custom level, including dim → off → ON.
- **Auto power off:** fires at 10 min, and follows a 60 min setting made in the OS.
- **Power Properties:** what CG100+ writes shows in the OS's System, and survives an OS power-off.
- **The cursor box update:** r61524_display_rect on the real panel (both display types, Full Screen).
- **With gint's key timer stopped:** typing, repeat, the kill chord and file saves still work. Fast typing at the 16 ms scan loses no key.
- **USB:** the link closes with no cable; plugged in later, cg100-remote connects within ~10 s; VBSTS reads 1 within 10 ms of usb_open.
- **Dim after a slow step:** it comes 30 s after the result shows, not at once.

## Left

- **A real power-off.** CG100+'s off (inp1's, used by auto power off) is a dark screen: the CPU still runs in sleep mode with its clocks on, and the LCD panel is still powered. It costs far more than the OS's off, so a CG100+ that turned itself off in a bag still drains, over days instead of months. The fix is the OS 02.20 power-off (0x8030746A, resume 0x80307420) through a world switch. The handoff defers new OS calls to a device session Sayer can watch.
- **Lower still:** 62.5 wake-ups a second remain because the keys are polled. The OS can sleep until the key-scan interrupt instead. gint has no driver for the KEYSC interrupt, and one set up wrong can hang the calculator, so it was not tried without a device.

## Files

- **lib:**
  - sys.c: cg_tick_ms, cg_idle, cg_update_rect, gint's key timer stopped.
  - keys.c: the key waits sleep with cg_idle.
  - remote.c: the link only while a cable is in.
  - backlight.c: the dimmed flag.
  - cg.h and README.md updated to match.
- **cgos/src:**
  - keywait.c: the idle steps (dim, off, save), the OS's settings, the busy-step rule.
  - main.c: the 16 ms tick.
  - calc.c: the blink box, no timer when nothing blinks, and the viewer waits for a key.
  - sysapp.c: Power Properties.
  - popup.c: popup_choose.
  - os.h.
- **cgos/sim:** sim.c (clock, PAUSE, counters, settings), cg.h.
- **cgos/tests:** bat1test.py, bat1keys.c, bat1_ref/ (6 emulator PNGs), baseline.txt, inp1keys.c.
