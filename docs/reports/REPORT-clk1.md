# CLK1: power modes and a dynamic CPU clock

Branch clk1, from main a0686ad. Sayer, 7 Dec and 8 Dec 16:53 (~/dev/cg100/TODO.md: "CPU clock up while a long
solve/graph runs, down while idle; a Power mode setting (Battery saver / Normal / Fast)").

No inbox notes came in: ~/dev/cg100/inbox-clk1.md did not exist at the start, before the tests, or at the end.

Results:
- **Every suite in tests/run.sh is at baseline (ALL AT BASELINE).** The new tests/clk1test.py passes 83 of 83 and is
  in baseline.txt.
- **The calculator build has 0 errors.** CGOS.g3a is 1,494,308 B (bat2's report gives 1,492,944 B for main; +1,364 B), under 2 MiB.
  None of the files this job touched gives a warning. The hello add-in still builds on the changed lib.
- Nothing was flashed, copied to a calculator, pushed or released.
- 11 device checks were added to ~/dev/cg100/DEVICE-TODO.md (lines starting "clk1:").

## 1. The fx-CG100's clock, from its own OS

What the brief asked to find first. Everything below was read from OS 02.20 (os-2.20.bin and cu-loader's stock image
876). OS 02.00 (stock image 875) has the same bytes at the same addresses for all of it. clk1test checks each point
on both images by decoding the instructions; it does not trust these addresses.

**Registers** (SH7305 CPG, as gint names them; the SH7724 manual's layout with gint's corrections):
- FRQCR at 0xA4150000:
  - KICK is bit 31; STC (bits 29-24) gives PLL ×(STC+1);
  - IFC (23-20) is the CPU divider, SFC (15-12) SuperHyway, BFC (11-8) the bus, P1FC (3-0) the peripherals;
  - each divider is 2^(n+1).
- FLLFRQ at 0xA4150050: 32768 Hz × FLF, halved when SELXM (bit 14) is set.
- LSTATS at 0xA4150060: bit 0 is set while the PLL relocks.

**What the OS sets at start** (0x800202C0, called from the reset path; the boot code at 0x80000xxx has the same code):
1. PLLCR &= ~6.
2. FLLFRQ = 0x4384: FLL ×450, 14.7456 MHz. Then it waits for LSTATS.
3. FRQCR = (FRQCR & 0x000F00F0) | 0x8F001102. Then it waits for LSTATS.
   - That is PLL ×16 = 235.93 MHz, with CPU /2, SuperHyway /4, bus /4 and peripherals /8.
   - Read back, the register is 0x0F011112.

| Clock | OS (start-up) | Runs |
|---|---|---|
| Iφ CPU | 117.96 MHz | the code |
| Sφ SuperHyway | 58.98 MHz | the on-chip bus |
| Bφ bus | 58.98 MHz | flash (CS0), SDRAM (CS3), the LCD controller |
| Pφ peripheral | 29.49 MHz | TMU timers (CG100+'s cg_ms, key repeat, sleep_us), USB module registers |

- The bus settings are set at 0x80020260: CS0BCR 0x36DA0400, CS2BCR 0x36DA3400, CS3BCR 0x36DB4400, CS5ABCR 0x17DF0400,
  CS0WCR/CS2WCR 0x3C0, CS3WCR 0x24D1, CS5AWCR 0x203C1.
- This start-up clock is exactly gint's fx-CG100 "F1" preset (FRQCR, FLLFRQ and every bus register).
- The RTC (32768 Hz crystal) and the key scanner's own clock (ez2: 8192 Hz) do not come from the CPG.

**The OS never changes the clock after start.**
- The literal 0xA4150000 (FRQCR's address) appears only inside the start-up code (below 0x80030000).
- Every FRQCR write the test can find writes one of two values:
  - 0x8F001102, the start-up value;
  - 0x8F101103, the OS's own **slow clock** (0x80020910): CPU /4 = 58.98 MHz, SuperHyway and bus unchanged, peripherals
    /16 = 14.75 MHz, and different CS6 wait states.
- The slow clock and its partner 0x8002096C are reached only from a switch at 0x80020A2C. I found no caller of that
  switch (no literal, no bsr), so as far as I can tell the slow clock is dead code.

**What gint and the community give (used as hints only):**
- gint's fx-CG100 F4 (what OutRun ships, and what CGDoom plays at on Sayer's fx-CG100, per ~/dev/cgdoom-cg100/docs)
  is FRQCR 0x1F001203:
  - PLL ×32 = 471.86 MHz;
  - CPU /2 = 235.93 MHz, SuperHyway /4 = 117.96 MHz;
  - bus /8 = 58.98 MHz and peripherals /16 = 29.49 MHz, which are the OS's.
- F4 also shortens four bus timings: the CS0/CS2/CS3 idle cycles (BCR) and the flash wait states (CS0WCR 0x3C0 → 0x2C0).
- gint makes its F5 the same as F4 on this calculator ("clearly the Graph Math+ cannot handle the higher bus speed").
- CalcLoverHK's Ptune4 F5 (bus 118 MHz) makes some units fail or flip bits.

**What is safe, and what I chose:**
- **Fast is the only step up that leaves every peripheral clock alone.**
  - The bus must stay at 58.98 MHz and the peripherals at 29.49 MHz, and the dividers are powers of two. So the PLL
    can only be ×16 (the OS's) or ×32.
  - ×32 with CPU /2 is F4's FRQCR, which also has a field record on this calculator model.
  - clock.c uses **F4's FRQCR only, with every bus register left at the OS's own values**. The flash, SDRAM and LCD
    therefore see exactly the cycles they see under the OS. That is stricter than F4, which also shortens the four
    bus timings above.
- **Battery Saver changes nothing but the CPU divider:** /4 instead of /2, FRQCR 0x0F111112, CPU 58.98 MHz.
  - That is the slow clock's own CPU divider (1:1 with SuperHyway, as the OS's slow clock writes it).
  - The PLL, SuperHyway, bus and peripherals are not touched, so no timer needs rescaling.
- **Normal never writes a register.**

## 2. What changed

**lib/clock.c, clock.h (new)**
- `cg_clock_frqcr()` (pure) gives the FRQCR for each level. It refuses (returns 0) unless the clock found at start has
  exactly the OS's fields (0x0F001102 under the mask 0x3FF0FF0F) and FLLFRQ 0x4384. The OS's reserved bits
  (0x000F00F0) are kept, as the OS's own code keeps them.
- `cg_clock_hz()` (pure) gives a clock's frequency.
- `cg_clock_init()` (from cg_init) reads the OS's clock before anything is changed: gint's
  `cpg_get_overclock_setting`, and `clock_freq()` must also say CPU 117.96, bus 58.98, peripheral 29.49 MHz.
  - It is skipped on a safe start (DEL held at launch). Then nothing in clock.c ever writes. That is the way back if a
    mode ever misbehaves on a calculator: safe start, then set Normal.
- Writes go through gint's `cpg_set_overclock_setting()`, the routine CGDoom and OutRun use. It:
  - waits for DMA and the display, and masks interrupts;
  - holds 18 flash wait cycles during the change;
  - writes FLLFRQ and FRQCR, kicks, and waits for the PLL lock;
  - writes the bus registers back (here, the OS's own values);
  - rescales the TMU timers if Pφ moved (it never does here).
  - Going back to the OS writes exactly the structure read at start.
- The modes:
  - `cg_clock_mode()`: Saver lowers at once; Normal and Fast go to the OS's clock.
  - `cg_clock_work()`: a key starts work, and Fast raises.
  - `cg_clock_wait()`: from cg_idle(), the key wait. Fast drops back to the OS's clock after
    **CG_CLOCK_DROP_MS = 250 ms** of waiting, so typing and a held arrow (a key every 50 ms) don't relock the PLL at
    every key. A long solve's own time does not count.
  - `cg_clock_os()`: the OS's exact clock now. It writes nothing if the clock is already there.
- **USB:** while the USB module is powered (link open, with or without a host), every mode stays at the OS's clock, and
  remote.c's `link_open()` drops to it before `usb_open`. So the clock is never changed with the link open. USB at
  other clocks is untried, and a change syncs gint's drivers, USB's included.
  - The catch: Fast does nothing while the cable is in.

**lib: the OS's clock before every OS call and on every way out**
- files.c's `os_call` (every file read, write and delete) calls `cg_clock_os()` first. **No flash access ever happens
  at a changed clock.**
- So does power.c before the OS's PowerOff (SHIFT AC, Auto Power Off, dead batteries), and battery.c before
  UpdateBatteryState.
- sys.c: `cg_quit()` (leaving CG100+, or starting another add-in) restores the OS's clock first. So does the exit
  destructor (abort and the SHIFT+7+3+AC kill chord).
- gint's CPG driver also puts the OS's clock back around every world switch and at exit (`drv_cpg` hsave/hrestore). The
  explicit calls make this hold without relying on that flag.

**cgos**
- settings: `SI_POWERMODE` ("Power Mode": Battery Saver / Normal / Fast), **default Normal**. It is saved in CG100P.CFG
  (an added value: old files keep Normal).
  - `settings_power_apply()` maps it to the clock. With CG100+'s extras off (the plain Casio OS) it is always Normal,
    whatever is saved.
  - main.c applies it after the settings load; rigcfg.c re-applies it when the rig switches extras.
- keywait.c `os_key_filter()`: every key CG100+ takes calls `cg_clock_work()`. This happens after the SHIFT+AC
  check, so an off is never preceded by a raise.
- sysapp.c **System > Battery Settings** gets a second row, **"Power Mode: Normal"**, CG100+'s own like Power
  Properties' "Start in CG100+", and only with the extras on.
  - UP/DOWN select it; OK opens Casio's list popup "Power Mode:" (current one ticked); the pick is saved and applied.
  - Why here: Power Properties already fills the screen with three two-line rows. Battery Settings is the page a student
    whose battery runs down would open.
  - With the extras off, the page is Casio's one row, pixel for pixel the real OS's (bat2_ref/bat_page.png).
- Nothing was added to Help or as a hint (rule 7). The words on the row and in the popup say what they do.

**Simulator**
- sim.c builds the real lib/clock.c (`#include`, CG_CLOCK_HOST: a register file of its own instead of the CPG), so
  every harness that builds sim.c has it.
- `SIM_CLOCKLOG=1` prints each clock write (`CLOCK high|os|low <FRQCR> at <ms>`) and each file write or delete.
- The sim's key wait, pauses and cg_idle call `cg_clock_wait()`. Its file calls and off call `cg_clock_os()`, as
  lib's do.

## 3. The power modes

| Power Mode | While CG100+ works | While it waits for keys | Never |
|---|---|---|---|
| Battery Saver | CPU 59 MHz | CPU 59 MHz | above the OS's clock |
| **Normal (default)** | the OS's clock | the OS's clock | any clock register write |
| Fast | CPU 236 MHz (from the key that starts the work) | the OS's clock (250 ms into the wait) | raised while the USB link is open, during any OS call, at exit or power-off |

- "Until the calculator check passes, Normal must mean the OS's own speed": it does, and stays so. If Sayer's checks
  pass and Normal should raise too, that is one line in `settings_power_apply()`.
- **Battery Saver will probably save little.**
  - The CPU already sleeps between keys in every mode (bat1), and a sleeping core is not clocked.
  - Without a lower voltage, a slower CPU uses about the same energy per job.
  - The big battery wins were bat1's idle sleep and pwr1's real power-off.
  - Saver is what the brief asked for, at the one safe step down. A current meter is the only way to know (DEVICE-TODO).

## 4. Safety

- **Frequency steps used:** two, each justified above.
  - Fast is F4's FRQCR (field record on fx-CG100s) with the OS's bus timings, so the bus and peripherals see the OS's
    exact clocks.
  - Saver is the OS's own slow-clock CPU divider with nothing else moved.
  - Nothing is raised or lowered from a clock that isn't exactly the OS's start-up one.
- **Restore on every exit path:** cg_quit, the exit destructor (abort, kill chord), before PowerOff, before every file
  call and the battery reading, and before the USB link opens. gint's own restore is a second layer.
- **No flash write at a changed clock:** every flash access is an OS call through files.c's `os_call`, which drops
  first. The test checks that every world switch in lib has `cg_clock_os()` before it, and that in the sim every
  FILE line comes at the OS's clock.
- **Worst case:**
  - If this calculator cannot run its CPU at 236 MHz, Fast can freeze it: in the PLL lock wait (interrupts masked), or
    as a crash or hang while working.
  - Or it computes wrong digits silently, which is the worst outcome under the north star. That is why the device
    checks compare answers between Normal and Fast.
  - **RESET (the button on the back) recovers it.** The OS's start-up code sets FLLFRQ and FRQCR itself (0x800202C0),
    and no clock value is stored anywhere that survives a reset.
  - If "Start in CG100+" is on with Fast saved, start with DEL held (safe start: the clock is never touched), then set
    Normal.
  - Normal, the default, cannot hit any of this: it never writes a clock register.

## 5. How it was checked

**tests/clk1test.py (83 cases, in run.sh via baseline.txt)**
- **lib (35):**
  - lib/clock.c built with -Wall -Wextra -Werror and run through ctypes;
  - each level's FRQCR and the four clocks it gives;
  - bus and peripheral clocks equal to the OS's in every mode;
  - unknown start clocks and FLLFRQs refused;
  - Normal: 20 s of keys, waits and OS calls write nothing;
  - Fast: up on work, still up 249 ms into a wait, back to the OS's exact FRQCR and FLLFRQ at 250 ms, at once for an OS
    call, never with the USB link open;
  - Saver: low, the OS's clock for an OS call, never with the link open;
  - 300 random runs of 60 steps each, keeping every rule at every step.
- **os (16) and gint (3):** both stock images:
  - the start-up FLLFRQ and FRQCR writes, decoded from the instructions;
  - the only two FRQCR values the OS ever writes;
  - no FRQCR literal outside the start-up code;
  - the start-up bus values;
  - gint's F1 = the OS's start-up clock; gint's F4 FRQCR = Fast's, and the four bus registers F4 also changes (which
    clock.c keeps).
- **src (10):**
  - every world switch in lib drops first;
  - cg_init reads the clock before the timer starts, and not on a safe start;
  - cg_idle is the wait; cg_quit and the destructor restore;
  - the link opens only at the OS's clock;
  - the key filter raises only after the SHIFT+AC check;
  - main.c applies the mode after loading;
  - no other file touches the CPG.
- **sim (19)**, a student's keys from HOME: TAN (System), 6 DOWN, OK (Battery Settings), DOWN, OK (the popup):
  - the row and the popup; Casio's page unchanged with the extras off;
  - a whole Normal session (Calculate, a pause save, SHIFT+AC and ON) with no clock write;
  - Fast picked and saved, and next session: up at the first key, down during a 1 s pause, up again, every file write
    and the off at the OS's clock;
  - Fast changed to Saver straight after a key: the OS's clock before the save, low after;
  - a Saver session low from the start and never high;
  - Fast saved but the extras off: never touched; back to Normal: never touched.
- The sim's time moves in 0.5 s blink steps during a pause, so it shows the drop between 250 and 500 ms; the lib
  cases pin it to 250 ms.

**Mutation checks** (done by hand, then reverted):
- Taking `cg_clock_os()` out of files.c fails the src case.
- Letting Normal raise fails 6 cases (lib, random runs, sim).

**Suites and builds**
- `tests/run.sh`: ALL AT BASELINE. recurtest needed lib/clock.c in its harness, which is why sim.c includes it.
- `./build.sh cgos` and `./build.sh hello`: 0 errors.

**Not checkable here:** the real clock change on the calculator (PLL lock, stability at 236 MHz, the speed-up, the
timings at each speed). These are the 11 "clk1:" lines in ~/dev/cg100/DEVICE-TODO.md:
- each mode and its setting surviving a restart;
- Normal unchanged;
- Fast's speed-up on a long job, with answers compared to Normal;
- timing: 10 s of cursor blinks, key repeat, the 30 s dim, in each mode;
- 10 minutes of Fast;
- exits, the off and USB after Fast;
- a save straight after a long job;
- the kill chord;
- Saver (and current draw if a meter is to hand);
- the safe-start escape.
- **The cable must be out for Fast to do anything**, so the rig cannot measure the speed-up.

## 6. Notes on the rules (trial)

- Rule 5 (Casio screens keep Casio's look): the new row follows BOOT1's precedent, a CG100+ row on a Casio System page,
  hidden with the extras off.
  - The page is a one-line-row page, so the row reads "Power Mode: Normal" instead of Power Properties' two-line
    name/value style.
- No novice critique asked for this job: it comes from Sayer's to-do. A student never needs it for marks. It is only
  reached by someone looking in System for battery or speed.
