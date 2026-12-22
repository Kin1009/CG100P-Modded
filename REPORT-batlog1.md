# BATLOG1: a battery diary

Branch batlog1, from main f624787. Sayer, 9 Dec 13:08: fresh alkalines on 1/3 (yellow) after one day, back to 2/3
after an off and ON; "one tick on one day is still too fast". This job only measures. The savings come in later
jobs, from what the log shows.

No inbox notes came in. ~/dev/cg100/inbox-batlog1.md did not exist at the start, before each major step, or at the end.

Results:
- **Every suite in tests/run.sh is at baseline (ALL AT BASELINE).** The new tests/batlogtest.py passes 105 of 105
  and is in baseline.txt. bat1test 109/109, bat2test 155/155 and vartest 153/153 are unchanged.
- **The calculator build has 0 errors.** CGOS.g3a is 1,571,808 B, under 2 MiB (main: 1,565,020 B, so +6,788 B).
  The gint-cu build (toolchain-gint1) also builds: 1,576,756 B.
- Nothing was flashed, copied to a calculator, pushed or released. The two device-only things (the cable
  message and the real ADC/RTC) are in DEVICE-TODO.md as batlog1 lines.

## 1. The log

**What is recorded:** one entry every 5 minutes while CG100+ is on. There is also one when CG100+ starts, one just
before every off (SHIFT AC, Auto Power Off, dead batteries) and one just after every ON.
- The entries are taken only in the key waits' idle steps, as the battery icon's readings are. None is taken while
  a key is being handled.
- The 5-minute steps keep their own clock. A key does not push them back.

**One entry is 16 bytes** (cgos/src/batlog.h):

| field | what |
|---|---|
| t | the calculator's clock (RTC), seconds since 1 Jan 2000 |
| reading | the OS's raw battery value, 0..1023, or USB (65535) / not read (65534) |
| awake_s, asleep_s | since the entry before: seconds the CPU worked, and slept in the key waits |
| x | timed and off entries: seconds dimmed since the entry before. ON entries: minutes switched off. Start entries: minutes since the last entry |
| kind | timed, start, on, off |
| light | CG100+'s backlight level 0..34 |
| flags | dimmed now, extras on, Power Mode, battery type |
| level | the OS's battery state then (3, 2, 1, 17, 18). It is 0 on ON entries: the OS has just reset it to 3 and not read it yet |

**The reading** is the OS's own:
- lib/battery.c has a new `cg_battery_raw()`. It calls the ADC reader that UpdateBatteryState calls: 0x8029381A on
  02.20, 0x8022FB9E on 02.00, with r4 = 1, through one world switch.
- That reader reads channel 1 twice, shifts each right by 6 and averages them. bat2test already runs it in the
  SH-4 interpreter.
- Its bytes are inside the part of the OS that bat2 already fingerprints, so no new OS code is trusted.
- It follows the same rules as the level: nothing with the cable link open (that entry is marked **USB**, and
  the OS skips the reading then too), and nothing in the rig's sandbox.

**Awake and asleep:** lib/sys.c now counts the time the CPU sleeps (`cg_slept_ms()`) in three places:
- the tick sleep;
- gint-cu's tickless wait;
- `cg_sleep_ms`.

Awake time is the clock's time minus that. The OS's power-off counts as neither: the ON entry starts the count again.

**Dimmed time:** keywait.c now keeps the total time the backlight has been dimmed (`os_dim_total_ms()`).

**Size:**
- The RAM ring holds **1024 entries = 16,384 B** (bss).
- In CG100P.VAR it is one record, T_BATLOG: a 6-byte record head, an 8-byte log head, then 16 B per entry. That is
  **16,398 B at most**. After one normal day it is a few hundred entries, about 4–6 KB.
- 1024 entries covers about 3.5 days switched on without a break. At 5 hours on a day it covers two weeks (60
  timed entries plus a few offs and ONs a day). The oldest entries are dropped first.
- At 6 or more hours a day, two weeks would need more room. Raising BATLOG_N costs 16 B of RAM per entry.

**Flash writes:** none of its own.
- The log goes into every write of CG100P.VAR, as the last record.
- The sums that decide whether the file changed leave the log out, so a new entry never causes a write.
- An off with nothing else changed writes nothing. Its entries stay in RAM, because CG100+ keeps running through
  the OS's off, and go into the next write.
- There are two exceptions, where the RAM copy would otherwise be lost: leaving CG100+ (main.c) and the off for
  dead batteries (keywait.c). These write the log if the file is missing entries.
- batlogtest checks the same keys with and without a log: the same number of writes.

**Not recorded:**
- On an OS whose battery reading is unknown, nothing is recorded (and nothing is written).
- With CG100+'s extras off it still records, and Casio's screens show none of it.

## 2. The screen

Route: System > Battery Settings > Battery Log (TAN, 6 DOWN, OK, DOWN DOWN, OK).
- It is a third row under Battery Type and Power Mode, shown only with the extras on, like Power Mode.
- With the extras off the page is the OS's one row (bat2test still compares it with the OS: 0 px).

The page has these parts:
- **The graph:**
  - It shows the reading over the whole log, against the clock.
  - The battery type's thresholds are drawn as dotted lines, labelled 3, 2, 1 and Low (the icon's bars above each
    line). The Ni-MH lines move to 465, 447, 429 and 402.
  - There is no line across an off.
  - The first and last entries' dates are under the graph.
- **Four plain lines**, worked out from the entries alone:
  - "Each hour on: reading down 5.3" (or "up", or "the same"). This is the drop between readings while switched on,
    divided by that time.
  - "Each hour off: reading up 0.3". This is from each off entry to the ON entry after it.
  - "CPU awake 0.4% of the time on".
  - "Backlight 85%, dimmed 30% of the time". This is the level when not dimmed, as a share of the brightest.
  - Under one hour of data a line says "not enough data yet". With no readings the page says "No readings yet: one
    is taken every 5 minutes while on". On an unknown OS it says so plainly.

The numbers in the menu font come out as "5 . 3": that is the OS font's fixed-width digits and point, as Casio
draws them.

## 3. To the PC

- **lib/remote.c:** a new message, `batlog`. The answer is a "cg"/"batlog" message carrying the packed log (the same
  bytes as the file's record), or "batlog none". The add-in supplies the bytes through a weak `cg_remote_batlog()`.
- **~/dev/cg100/bin/batlog** (the repo copy is cgos/tools/batlog.py; batlogtest checks the two are the same file):
  - With no argument it pulls the log over the cable through cg100-remote's link. It saves
    `~/dev/cg100/batlog/batlog-YYYYMMDD-HHMM.csv` and `.bin`, then prints the summary.
  - `batlog FILE` reads a .bin, or a CG100P.VAR copied off the calculator.
  - The CSV has one row per entry: n, kind, clock, reading, note (USB / not read), icon, awake_s, asleep_s,
    dimmed_s, off_min, backlight, dimmed_now, extras, power_mode, battery_type.
  - Its summary is the screen's four lines (the same arithmetic: batlogtest compares the two on 120 made-up logs),
    plus the counts, the reading range and the thresholds.

## 4. Something the code already explains

Sayer's "went back up to 2/3 after an off and ON" is what the OS's battery state does by design (REPORT-bat2.md):
- Between 1 and 3 bars the state only goes down while on.
- The OS's PowerOff sets it back to 3.

So one low reading latches the icon for the rest of the session, for example one taken while the backlight is
bright and the CPU busy. The batteries also recover a little while off. The log records the raw reading under the
icon, the backlight and the CPU's state, so the next job can tell a real drop from a dip under load. Nothing is
concluded here before the real numbers come in.

## 5. Tests: batlogtest.py (105)

- **core:** batlog.c compiled on the host.
  - 1500 pushed: 1024 kept, the oldest 476 dropped first.
  - Pack and unpack byte for byte; bin/batlog decodes the same bytes.
  - Seven damaged or foreign records are refused with nothing changed.
  - Entries already in RAM are kept after the file's.
  - The summary equals bin/batlog's on 120 made-up logs, and on one log worked by hand.
- **lib:**
  - The ADC reader's address is found only on the checked stock 02.20 and 02.00 images, inside the fingerprinted
    bytes; it is 0 for another API or one changed byte.
  - cg_battery_raw's rules.
  - The three sleep counters.
  - The remote message.
- **sim:** new SIM_BATT_ADC, SIM_RTC, SIM_USB, SIM_LIGHT, SIM_BATLOGLOG and SIM_BATLOGOUT; sim.c documents them.
  - The start entry, then the 5-minute steps.
  - None on keys.
  - Off and ON entries around the OS's off, with the minutes off from the clock.
  - Auto Power Off.
  - USB entries.
  - Not read.
  - Nothing with no battery reading known.
  - Light and type.
  - Power Mode set to Fast in Battery Settings.
  - Casio-only still records.
  - 92 hours on wraps the ring at 1024.
- **file:**
  - No write for an off with nothing changed.
  - The log is saved in the file, last.
  - The same writes with and without a log.
  - The next start loads it and goes on after it.
  - The dead-battery off writes it.
- **page:** self-recorded frames in tests/batlog_ref/, checked by eye:
  - the three rows;
  - Battery Log selected;
  - the log at start;
  - a day (1 h on, 8 h off, 30 min on), reached from HOME with the keys above;
  - the same with Ni-MH;
  - Full Screen.
  - Also checked: its lines equal bin/batlog's, BACK, HOME, no reading known, only USB entries, and every line
    ends inside 384 px.
- **pc:** the CSV rows and the printed summary; a CG100P.VAR with and without a log.
- **size:** under 2 MiB.

The cable message and the script's pull from it are not tested here: there is no USB in the simulator. They are
DEVICE-TODO lines.

Outside run.sh:
- tests/keytest.sh does not build ("vars.h: No such file"). It has not built since keywait.c started including
  vars.h, before this branch, and it is not in baseline.txt.
- costtest was not run. The log adds nothing on a key, only one entry every 5 minutes in the idle steps.

## NEEDS THE REAL DEVICE (in ~/dev/cg100/DEVICE-TODO.md as batlog1 lines)

- Run a normal day on the batlog1 build, then pull the log with bin/batlog. Keep the CSV and .bin for the next job.
- The page after that day agrees with batlog's printout.
- The raw reading against CUCheck page 5's ADC value, and the icon against the thresholds.
- The RTC: a 30-minute off by a watch shows off_min 30. USB rows have no reading.
- No lag at the pause save with a few hundred entries in the file. An off with nothing typed makes no file write.
- 16 KiB more RAM: no out-of-memory in a heavy session. The log survives leaving CG100+ and starting it again.

## North star

This is measurement for the battery work, not a student tool, so most of the rules do not apply.

Rule 7 (a new entry needs a novice critique showing marks lost) cannot be met by any battery screen: no marks are
lost without it. The brief asked for the row, so it is there, but only with CG100+'s extras on.

When the Advanced tube exists, Battery Log is a natural candidate to move there, so the Student tube's System
screens are only Casio's rows plus Power Mode.

## Files

- **lib:**
  - battery.c/h: cg_battery_raw, cg_battery_adc_addr.
  - sys.c and cg.h: cg_slept_ms.
  - remote.c: the "batlog" message.
- **cgos/src:**
  - batlog.c/h (new): the ring, the entries, the summary, the page.
  - vars.c/h: T_BATLOG, the log out of the dirty sums, vars_save_log.
  - keywait.c: the off and ON entries, the timed step, dimmed time.
  - batt.c: the start entry.
  - main.c: the save on leaving.
  - sysapp.c: the row.
- **cgos/sim/sim.c:** the hooks and environment variables above.
- **cgos/tests:** batlogtest.py, batlog_ref/ (6 PNGs), baseline.txt (+ batlogtest 105 105).
- **cgos/tools/batlog.py**, installed as ~/dev/cg100/bin/batlog.
