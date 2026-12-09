# REPORT-gint1: the base CG100+ runs on (gint, toolchain, lib)

Sayer, 8 Dec 17:04: "i want the stuff we run on to be optimal as well, being generous
with what you add in case we need it in future".

## Where the work is

| What | Where |
|---|---|
| gint with the additions | ~/dev/gint-cu, branch **gint1**, commit 8bba4f2 (base b1b2f50 = the exact 4562f2a source in the shared toolchain). 22 files, +1428 lines. API: include/gint/cu.h, notes: docs/cu.md |
| Toolchain with it installed | ~/dev/cg100/toolchain-gint1 (`cp -a` of the shared one, paths and 31 symlinks re-pointed). gint reports itself as `2.11.0-cg100-4562f2a-cu-8bba4f2` |
| Shared toolchain | ~/dev/cgdoom-cg100/toolchain: **not changed** (gint1test checks it) |
| CG100+ | this branch: lib/sys.c, lib/keys.c, lib/files.c, lib/cg.h, new lib/idle.h; build.sh (`CG_TOOLCHAIN`); cucheck/ (device checks); cgos/tests/gint1test.py + gint1keys.c |

CG100+ uses the new features only under `#if defined(GINT_CU)`. With the shared toolchain,
lib compiles exactly today's code.

## Results

- `cd cgos && tests/run.sh`: **ALL AT BASELINE**, with the new gint1test (123 of 123)
  added to baseline.txt. Run on the build from the shared toolchain; the simulator
  defines no GINT_CU, so every screen suite runs today's code (gint1test checks this).
- CGOS.g3a, 0 errors with both toolchains:

  | | shared toolchain | toolchain-gint1 |
  |---|---|---|
  | before gint1 | 1,566,808 B | - |
  | after gint1 | 1,566,848 B | 1,571,908 B |

  Both are under 2 MiB (2,097,152 B).
- Builds against toolchain-gint1 (build only, from copies in /tmp, so no file in the real
  trees changed):
  - CGDoom: CGDoom.g3a 289,876 B, CGDoomHD.g3a 295,004 B, 0 errors, cu_* linked in.
  - Duet (~/dev/cg100-ports): Duet.g3a 159,408 B (152,072 B with the shared toolchain),
    0 errors. Minesweeper does not build with either toolchain: a missing asset in its
    own tree.
- cucheck/CUCheck.g3a (126,740 B): the calculator checks below, with numbers. It also
  builds with the shared toolchain, where it only says it needs gint-cu.
- gint's own startup tests (tests/startup in the SuperH simulator): 96/96 PASS on 8bba4f2.

## The 8 items

### 1. Power: power-off, deep sleep, key wake

- **Wrong:** `gint_poweroff()` on the fx-CG100 called entry 0 of gint's OS table, an
  address of 0. Sleep was always "until the next tick": CG100+'s 16 ms tick woke the CPU
  62.5 times a second even with nothing to do, because nothing else could wake it for a key.
- **Changed:**
  - `cu_poweroff()` calls the OS's own PowerOff, but only after its bytes hash to the
    stock value (pwr1's facts: 02.20 0x80306F50, 02.00 0x802A2428). The frame goes to the
    OS VRAM first and the OS clock comes back first. `gint_poweroff()` goes there on the
    fx-CG100.
  - Key-interrupt wake: the key scanner's own interrupt (event 0xBE0), used exactly as
    the OS uses it. Both OS images show the same thing: the handler masks itself
    (IMR5 = 0x80, IPRF[15:12] = 0) and acknowledges with KIUINTREG = 0x48 << 8 | low
    byte, and start-up writes KIUINTREG = 0x4800. gint-cu installs its own handler for
    0xBE0 and arms it one-shot: only with no key down, only while KIUINTREG still holds
    the OS's value (read, never written otherwise). The handler masks first, as the OS's
    does, and every wait ends with it masked, so a bad interrupt can fire at most once
    per wait.
  - Deep standby: nothing beyond the OS's own PowerOff. The SH7305 standby registers
    are not used anywhere in the OS code read here, so by the rules nothing was written
    to them.
- **Checked:** gint1test re-finds every KEYSC fact in **both** stock images by code
  pattern, not by address (02.20 / 02.00: mask helper 0x802940B2 / 0x802303F6, unmask
  0x802940C4 / 0x80230408, KIUINTREG 0x4800 at 0x8029AB60 / 0x80236EA4, event 0xBE0 →
  handler that masks first and acknowledges inside itself), then checks that gint-cu
  uses the same values. The PowerOff hashes are checked against the stock images and the
  Casio Unlocked builds.
- **Numbers (host model, gint1keys.c):** 10 s idle with no key: **10 CPU wake-ups instead
  of 625**. A key is seen when it goes down (at 3000 ms exactly, not at the next tick).
  A 20 ms tap is seen. Repeats stay 500 then 50, 50 ms. key_wait_timeout(777) is one
  sleep ending at 777 ms.
- **Fallbacks (also measured):** an interrupt that never comes gives today's behaviour
  (625 wakes) and is given up after 3 missed presses. One that fires with no key is
  given up after 8 empty wakes (633 wakes in 10 s). No key is lost in either case.
- **Risks:** this has not run on a calculator. If the OS changes KIUINTREG while the
  add-in runs, key wake turns itself off, and the policy (lib/idle.h) falls back to the
  tick. An off after about an hour restarts the OS, as stock does (PowerOff's own
  behaviour).

### 2. Tickless timing

- **Wrong:** `cg_ms()` counted 16 ms ticks, so it lost time across every world switch
  (file calls, PowerOff) and needed the tick running to count at all.
- **Changed:**
  - `cu_clock_*`: a free-running ETMU at 32768 Hz (the RTC crystal, unaffected by CPU
    speed or sleep) with wrap counting. Time spent in the OS world is added back from
    the RTC, never backwards. `cu_wait_until/ms`: a one-shot ETMU deadline plus an
    interrupt-cancellable sleep.
  - lib: `cg_ms()` is that clock when GINT_CU. `cg_idle()` and the new
    `cg_idle_for(ms)` sleep to the next real deadline: the repeat time while a key is
    held, the caller's timeout, at most 1 s, and the 16 ms tick if the key wake is not
    proved, USB is open, or a high clock must drop on time. While asleep the tick timer
    is paused and the kill chord is counted across the sleep.
  - `key_wait` and `key_wait_timeout` use it, so repeat and timeouts stay exact.
- **Checked:** gint1keys.c runs lib/keys.c on the host with a model of cu_wait_ms in three
  modes (works, never, storm). gint1test checks every number above, plus source checks that
  the old path is still what builds without GINT_CU. The clk1 suite's own idle check still
  passes (cg_idle still calls cg_clock_wait first).
- **Risks:** the ETMU and RTC behaviour across a real PowerOff is a calculator check
  (CUCheck page 6).

### 3. CPG driver, speeds, OS restore

- **Wrong:** gint's CPG restore ran on every world switch, both ways. It did a
  world sync, a PLL kick and lock wait, rewrote every bus register, and did an SDRAM
  mode write, even when nothing had changed. CG100+ does a world switch for every
  file call.
- **Changed:**
  - `cpg_set_overclock_setting` returns at once when all 10 registers already hold the
    setting.
  - `clock_cu_set(CU_SPEED_OS/FAST/SAVER)` uses clk1's measured presets: Fast is FRQCR
    0x1F011213 (gint F4 with the OS's reserved bits, 235.9 MHz), Saver is 0x0F111112
    (CPU /4, 59 MHz). Neither changes Pφ, so no timer needs rescaling. A speed changes
    only from the OS's exact start-up setting.
  - `clock_cu_restore` puts back exactly what the OS had; PowerOff and the battery
    calls call it first.
- **Checked:** gint1test (the early return compares all ten registers; the constants are
  clk1's; changes only from the OS's start-up values).
- **Numbers:** no host measurement is possible. CUCheck page 3 gives the per-switch
  time on the calculator, and page 4 the speed ratios (expected about x2.0 and x0.5).
- **Risks:** CG100+ itself still uses clk1's lib/clock.c. The two agree: clk1's presets
  are these.

### 4. Display

- **Wrong:** dupdate spun the CPU for the whole DMA (`dma_transfer_atomic`), and a
  partial update wrote every pixel with the CPU.
- **Changed:**
  - dupdate sleeps in `dma_transfer_wait`, but only when the DMA interrupt (level 3)
    can actually wake it: `!SR.BL && SR.IMASK < 3`. Otherwise it spins as before.
  - `dupdate_rect`: full-width bands go by DMA (32-byte blocks when the row count
    is a multiple of 4, 4-byte blocks otherwise).
  - `dvram_double()` / `dvram_single()`: double buffering, with the second VRAM in P1
    RAM used through its P2 alias.
- **Checked:** gint1test source checks; CGDoom and Duet build. **Numbers:** CUCheck page 2.
- **Risks:** CG100+ keeps its own `cg_update_rect` (CPU) and theme2's DMA frame. Using
  dupdate_rect in CG100+ is left for after the calculator check.

### 5. World switch and file calls

- **Changed:**
  - No CPG rewrite on an unchanged switch (item 3).
  - `gint_world_switch_batch(calls, n, results)`: several OS calls in one switch.
  - ILRAM/XRAM: CG100+'s .ilram is 176 B and .xyram is 0, so the per-switch copy was
    already trivial.
  - lib/files.c times every OS file call with cu_clock_us into cu_log (GINT_CU only).
- **Numbers:** CUCheck page 3 (one switch, one batch of 5, a missing-file stat).
- **Not done:** lib/files.c does not batch yet: each of its calls is a separate switch with a
  different OS state. It should change only once page 3 shows the switch is worth saving.

### 6. Diagnostics

- **Wrong:** gint's panic screen waited for EXIT/MENU/F1+F6, keys the fx-CG100 does not
  have, through a keyboard driver CG100+ stops, so a crash hung until RESTART.
- **Changed:**
  - A crash screen for the fx-CG100. It has its own 4 KiB stack and its own register
    save (the exception's PR is fixed up). It shows the exception name and code,
    PC/PR/TEA, SR/EXPEVT/TRA, r1-r15, 8 stack words when the address is readable, and
    the last 4 log lines. It is sent by the CPU (no DMA, no interrupts), reads AC from
    the key matrix directly and leaves with abort(); RESTART restarts.
  - `cu_panic_regs()`.
  - `cu_log`: a 4 KiB ring with "s.mmm" stamps, optionally also over fxlink USB
    (`cu_log_usb(true)`), read back with `cu_log_tail`.
  - `cu_perf_ticks/ns`: a TMU at Pφ/4 with wraps.
- **Checked:** gint1test source checks. **On the calculator:** CUCheck page 7 makes an
  address error on purpose.

### 7. Hardware discovery (read only)

- Battery: `cu_battery_state()` and `cu_battery_adc()` call the OS's UpdateBatteryState
  and its ADC reader (bat2's facts), only after a hash check over 5 parts (02.20
  0xB21A1FE2, 02.00 0x82515D40). gint1test re-hashes them on the stock images and the
  Casio Unlocked builds.
- RTC: both OSes address it at 0xA413FEC0, with RCR1/RCR2 at +0x1C/+0x1E, which is gint's
  base too (checked in gint1test). The clock in item 2 reads it.
- Backlight: already derived from the OS in CG100+ lib/backlight.c (PNDR 0xA4050138,
  the duty tables). gint1test checks that both OSes drive that port.
- `cu_os_api()`.
- No unknown register was written anywhere.

### 8. Unused RAM for the heap

- **Nothing new proved, so nothing added.** On the fx-CG100 gint's heap is today's:
  `_uram` (the rest of the add-in's static RAM) and the loader's `_ld1`..`_ld4`.
- Rejected:
  - The OS VRAM at 0xAC000000: PowerOff draws into it.
  - SPU RAM: 32-bit access only, so not usable as a general heap.
- Not attempted: the OS's own RAM use (0x8C000000 is referenced from 8 places, the OS
  VRAM from 18). Proving a range unused needs every access in the OS traced, or a
  read-only survey on the calculator: take a checksum of each 64 KiB block before and
  after an hour of normal OS use, and see which never change. That is left for after this
  calculator check; a guessed region is worse than none.

## Calculator checks

Ten "gint1:" lines in ~/dev/cg100/DEVICE-TODO.md. Seven are CUCheck pages (each gives
numbers); three compare the CG100+ gint1 build with the shared one (typing and repeat, an
hour idle on the battery ADC, files and PowerOff). Nothing was flashed, copied to a
calculator, pushed or released.

## Swapping the shared toolchain to gint-cu (after Sayer's calculator check; not done)

1. Back up the shared toolchain's gint (or all of it):
   `cp -a ~/dev/cgdoom-cg100/toolchain ~/dev/cgdoom-cg100/toolchain.pre-gint1`
2. Build and install gint-cu into it:
   `cd ~/dev/gint-cu && git checkout gint1 && ./cu-build.sh ~/dev/cgdoom-cg100/toolchain`
   (it runs the 96 startup tests first; the install replaces only
   share/fxsdk/sysroot/sh3eb-elf/{lib/libgint-cg.a, lib/fxcg50.ld, lib/fxcg50_fastload.ld,
   include/gint/} and lib/cmake/fxsdk/FindGint.cmake: 70 files).
3. Check it: `grep GINT_CU ~/dev/cgdoom-cg100/toolchain/share/fxsdk/sysroot/sh3eb-elf/include/gint/config.h`
   prints `#define GINT_CU 1`.
4. Pin the source for cgdoom's own rebuilds. tools/gint/source.env names a GitHub fork
   and commit (GINT_REPOSITORY, GINT_COMMIT, GINT_VERSION), and gint-cu has no remote.
   Either push gint-cu to a repository Sayer chooses and set those three lines to it
   (GINT_COMMIT = the full hash of 8bba4f2, GINT_VERSION = 2.11.0-cg100-4562f2a-cu-8bba4f2),
   or note in cgdoom's FORK/README that the toolchain's gint comes from ~/dev/gint-cu.
5. Rebuild and test: `cd ~/dev/cg100-addins && ./build.sh cgos && (cd cgos && tests/run.sh)`,
   and CGDoom's `fxsdk build-cg`.
6. Undo if needed: move toolchain.pre-gint1 back.

`build.sh` defaults to the shared toolchain, so nothing changes for anyone until step 2.

## Inbox

~/dev/cg100/inbox-gint1.md did not exist at the start, before each major step, or at the
finish. No notes were acted on.
