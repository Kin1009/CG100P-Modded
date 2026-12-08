# BAT2: the battery level

Branch bat2, from main 18046d2. Sayer, 8 Dec 17:22: "battery level fix".

No inbox notes came in. ~/dev/cg100/inbox-bat2.md did not exist at the start, before each major step, or at the end.

Results:
- **Every suite in tests/run.sh is at baseline (ALL AT BASELINE).** The new tests/bat2test.py passes 155 of 155
  and is added to baseline.txt. pwr1test still passes 88 of 88: two of its source checks were rewritten for the
  new `cg_power_off_with()` (same number of cases).
- **The calculator build has 0 errors.** CGOS.g3a is 1,492,944 B, under 2 MiB.
- Nothing was flashed, copied to a calculator, pushed or released.

## 1. What was wrong

The battery icon at the left of every status bar is part of the status-bar pictures, which were scraped from the
OS with full batteries. So CG100+ always showed a full battery, on every screen, whatever the batteries were doing:
- A student got no sign of flat batteries until the calculator died.
- CG100+ never turned itself off on dead batteries as the OS does (CG100+ does not run the OS's key loop).
- System > Battery Settings did nothing in CG100+, so the battery type (which sets the thresholds) could only be
  changed by leaving CG100+.

## 2. How OS 02.20 (and 02.00) gets the battery level

Found in the OS images (cu-loader testdata), by disassembly and by running the functions in cu-loader's SH-4
interpreter. Nothing was written to any hardware for this.

**One function: UpdateBatteryState, 0x8029CC2C (02.00: 0x80238F68).** Everything in the OS that shows or checks
the battery calls it:
- the status bar's BatteryIcon (0x80396DA8; 02.00 0x8033207C),
- the key loop's dead-battery check,
- BatteryCheck (the warning, below),
- PowerOff.

**What it reads: the ADC.** 0x8029381A(1) (02.00 0x8022FB9E):
- It reads channel 1's data register 0xA4610084 twice, about 0.2 ms apart.
- It shifts each reading right by 6 (a 10-bit value) and averages the two: (a + b) >> 1.
- It waits on the OS's ADC busy flag first (RAM 0x8C0AFCF8, and bit 15 of 0xA4610088).
- There is no power IC: the OS compares the raw value with fixed thresholds.

**Thresholds.** The returned state is the icon. v is the averaged ADC value; the tests are `v > threshold`. Both OS
versions use the same numbers:

| Battery type (System > Battery Settings) | 3 (full) | 2 | 1 | 17 (low batteries) | 18 (dead) |
|---|---|---|---|---|---|
| Ni-MH (type 2) | v > 465 | v > 447 | v > 429 | v > 402 | otherwise |
| Alkaline (type 1), or never set (0) | v > 475 | v > 429 | v > 383 | v > 347 | otherwise |

**The kept state.** The OS keeps the last state in RAM (0x8C0788C2; 02.00 0x8C0773E2):
- Between 1 and 3 the state only goes down: a higher reading returns the kept one.
- 17 and 18, once read, stay until the OS sets the state back to 3, which it does at start and in PowerOff.

**The battery type.** A RAM byte, 0x8C0B11BA (02.00 0x8C0AFCDA). The getter is 0x8029CD3A.
- The setter (0x8029CD18) stores 1 or 2; anything else stores 0.
- It also writes the same value to 0xFD8017C8.

**The icons.** BatteryIcon draws one of four 13×19 pictures at (2, 1):
- They are at 0x80717EB8 + 133·n (4 bits a pixel, the palette at 0x803EC120).
- 3: white, full. 2: a white lower half. 1: a yellow bottom. 17 and 18: empty, with a red outline.

**When the OS reads it.**
- On every status-bar draw (BatteryIcon is in the status-bar routine, 0x80396A0C, which GetKey also calls).
- In the key loop about every 0.5 s (0x8029CBDC, the same loop as Auto Power Off).

**What the OS does when the batteries are low or dead.**
- **Dead (18):** the key loop's check turns the calculator off at once with PowerOff(**0**), which has no off
  message (0x8029CC1C).
- **Low (17):** only the icon changes.
- **The warning:** BatteryCheck (0x802B5562) shows the dialog 0x802B5198 for 3 s (3000 × a 1 ms delay):
  - title string 0x11A "Warning", lines 0x118 "Low Batteries!" and 0x119 "Please Replace";
  - no key is taken, and the key buffer is cleared after;
  - the OS's VRAM is saved and put back around it;
  - it then refuses what was asked, unless the calculator is on external power (port 0xA4050162 bit 1).
- **Where the warning appears.** It has 31 callers, all guarding an action:
  - the data link ("Select Connection Mode", Receiving),
  - System > Reset,
  - storage actions (copy, delete, Store In / Recall From, file save, Python file delete),
  - storage repair at start.
- The OS's periodic warning (0x8029CAC8) is dead code in 02.20: its gate (0xFD8013C8 + 4) is only ever 0.
- The OS's own BFile writes (which CG100+'s saves use) do not check the battery.

## 3. What changed

**lib/battery.c (new).** `cg_battery_level()` calls the OS's UpdateBatteryState, as files.c and power.c call the OS:
- **The world switch:** one gint_world_switch() and gtlb_repair() after.
- **The byte check:** only on 02.20.0000 (CASIOWIN API 3) or 02.00.0000 (API 2). One FNV-1a hash covers five parts,
  which must be exactly the stock bytes:
  - UpdateBatteryState with the setter and getter after it;
  - the ADC reader and its helpers;
  - the getter's and setter's literal pool;
  - the copy's setter;
  - the copy's address.
- **When it does not read:** in the rig's sandbox, and while the cable link is open. An OS call with the link open
  freezes the calculator (files.c), and closing the link every 10 s would break it. The last level stays.
- `cg_battery_type()` and `cg_battery_set_type()` read and write the OS's own type byte and its copy, exactly as
  the OS's getter and setter do (two RAM bytes, only on a checked OS).

**lib/power.c.** `cg_power_off_with(message)` gives PowerOff's r4: 0 for the dead-battery off. `cg_power_off()` is
`cg_power_off_with(1)` as before.

**cgos/src/batt.c (new): the icon, its refresh and the warning.**
- **The icon:** batt_frame() runs at every frame and every rect sent (theme.c's dupdate and cg_update_rect wrappers,
  and the simulator's). Wherever the 13×19 box at the frame's (2, 1) holds one of the OS's four icons exactly (in
  Casio's colours), it is replaced with the icon of the level last read. So every screen shows the real level
  without being redrawn, and with themes too: the box is in Casio's colours in VRAM.
- **Before any reading** (another OS, the rig, the simulator without SIM_BATT) nothing changes.
- **Readings:**
  - at start (main.c, before the first screen);
  - every 10 s in the key waits (keywait.c's idle steps, the same timer as the dim and Auto Power Off);
  - at the first key wait after ON.
  - Never on a key.
  - When the level changes, only the icon's box is sent to the panel (one 247-pixel rect).
- **Dead (18):** keywait.c's `os_power_off_dead()` saves, as SHIFT AC does, then calls the OS's PowerOff(0), as the
  OS's key loop does. After ON the level is read again at once, so dead batteries turn it off again.
- **The warning:** batt_warning() is the OS's dialog:
  - the Warning box (the sign, "Warning", the dotted rule, the two lines), the screen dimmed under it;
  - held 3 s with no key taken (keys pressed meanwhile are dropped);
  - then the screen as it was.
  - batt_check() is the OS's BatteryCheck(0, 1), ready for when CG100+ has a screen the OS guards (it has none
    yet: no Reset, data link or storage screen).
  - With CG100+'s extras on, the warning also shows once when the level first reads low (17 or 18) since start or
    ON, so a student knows before the calculator turns off. With them off (SIM_VANILLA), as on the OS: none.

**System > Battery Settings (sysapp.c), as the OS's (code at 0x8039E150; frames in tests/bat2_ref/).**
- One row, the current type, selected, with a chevron.
- OK opens Casio's list popup "Battery Settings:" (the current type checked, the bar on the first row).
- The pick, even the same type, goes to the OS's Warning question, "Battery capacity detection / depends on battery
  type. OK?", with OK and Cancel.
- OK sets the type. Cancel, BACK, AC and LEFT do not.
- The type is the OS's own: the same in and out of CG100+, and the icon's thresholds follow it.

**Two Casio-screen fixes found on the way, both from the bat2_ref frames:**
- **popup_choose (popup.c).** With the bar on any row but the first, the OS draws a dotted rule under the title, as
  popup_list already did. This shows in Power Properties' popups too.
- **The System Manager row icon (sysapp.c).** Highlighted, the battery icon's black charge stays black (it was
  inverted to white).

**Simulator (sim.c).**
- `SIM_BATT=3` (or 2, 1, 17, 18) is the OS's state at every reading. `SIM_BATT=3,2,17` gives one value per reading,
  and the last one stays.
- `SIM_BATT_TYPE` and `SIM_BATT_EXT` set the battery type and external power.
- `SIM_HOLDSHOT=1` gives the picture held during the warning.
- The pause log has `BATT n at t`, `HOLD 3000 at t` and `POWER OFF (batteries) at t`.
- Without SIM_BATT the simulator is as before. That is why every existing suite is unchanged.

## 4. The OS call: is it safe?

- **The function and its callees are known.** Its call tree (6 levels, both images) has no MMUCR or TLB write
  (bat2test). It makes no call through a computed register.
- **What the call can write:**
  - the OS's kept-state byte;
  - the ADC's own control registers (0xA4610088 and the two after it), which the OS writes on every status-bar draw;
  - the OS's ADC busy flag.
- **It runs exactly as the OS runs it:**
  - in the OS's world, through the same world switch as every file call;
  - only when its bytes, and those of everything it relies on in the hash, are stock;
  - never with the link open, never in the rig's sandbox.
- **The type setter** writes two RAM bytes directly, the same two the OS's setter writes, and only on a checked OS.
  It is not called through a world switch: it is two stores.
- **Calling the OS's BatteryCheck dialog** would draw into the OS's VRAM and wait 3 s inside the OS world. CG100+
  draws the same dialog itself instead. The external-power test reads port 0xA4050162 directly, as 0x8029434C does
  (a read only).

## 5. Where CG100+ differs from the OS, on purpose

- **Refresh.** The OS reads on every status-bar draw and every 0.5 s. CG100+ reads every 10 s in the key waits, at
  start and after ON: the brief's "not on every key", and one world switch per reading. So CG100+ can change the
  icon up to 10 s after the OS would.
- **The warning with extras on** (once, when first low): an addition. The OS has no spontaneous warning in 02.20.
  With + off it is the plain OS.
- **The warning's panel height (114 px) is not measured.** The emulator cannot show low batteries (it is a native
  WASM build, not the OS image). Everything else in it is the measured Warning box of the OS's other warnings. On the
  DEVICE-TODO list.
- **No reading while the cable link is open** (the icon keeps its last level).
- **Not fixed:** the OS's System app reopens on its last page; CG100+'s always opens on System Manager. This was
  there before.

## 6. How it was checked

tests/bat2test.py, 155 cases (`-v` lists them):

| Part | What it checks |
|---|---|
| lib | battery.c on the host, on both stock images and both Casio Unlocked images: found only on the right version and API; one changed bit in any of the 5 parts refuses it (20 places for each OS); a byte just outside the ranges does not; the type byte's address is the literal the OS's getter and setter use |
| os | in both images: BatteryIcon calls UpdateBatteryState and draws the four pictures, which are batt.c's icons pixel for pixel in the OS's palette; the key loop calls PowerOff with r4 = 0; the setter writes the type and calls the copy's setter; the MMU walk; the strings CG100+ draws are the OS's (string table) |
| run | UpdateBatteryState in the SH-4 interpreter with the ADC stubbed: the state at both sides of every threshold, for Alkaline, never set and Ni-MH, in both OS versions (matching the table in §2); the kept-state rules (11 pairs); the ADC reader on a fake ADC reads 0xA4610084 twice, >>6, averaged |
| icon | every state on HOME and 8 apps, with + on and off: the OS's icon, nothing else on the screen changes; no SIM_BATT: the full icon as before; Full Screen; a theme |
| time | readings at 0/10/20/30 s; nothing drawn when unchanged; 30 keys: no reading; a change sends one 247-pixel rect and no frame; a reading after ON |
| warn | the box's text and its 3 s; once; none with + off; again after ON; the screen and the next key as without it; dimmed under, the status bar kept |
| dead | 18: the save, then off without the message (after the warning with + on, at once with + off); ON while dead: off again; new batteries: stays on; 17 does not turn it off |
| sys | the 8 emulator frames at 0 pixels; OK sets 2 or 1 (same type still asked); Cancel, BACK on the question, BACK in the popup, DOWN OK do nothing; the 2 key; the OS's type shown at start (2 and never set); from HOME with TAN as a student; BACK to System Manager; the icon on the page |
| src | keywait.c, theme.c and main.c are wired |

Reference frames: tests/bat2_ref/, from Casio's emulator (US unit, full batteries). These are the System Manager row,
the page for each type, the popup with the bar on each row and for each type checked, and the question with OK and
with Cancel selected. The emulator's battery type was put back to Alkaline batteries after.

## 7. What only the calculator can confirm

Nine lines in ~/dev/cg100/DEVICE-TODO.md:
- the icon against the stock OS at the same moment at full, half and low;
- the low warning box, and its size;
- none with + off;
- the dead-battery off;
- Battery Settings shared with Casio's System;
- the cost of a reading every 10 s;
- the cable-link case;
- an 02.00 calculator.

## Files

- lib/battery.c, lib/battery.h (new); lib/power.c, lib/power.h (`cg_power_off_with`)
- cgos/src/batt.c, cgos/src/batt.h (new); keywait.c, theme.c, main.c, sysapp.c, popup.c
- cgos/sim/sim.c
- cgos/tests/bat2test.py (new), cgos/tests/bat2_ref/ (8 frames), baseline.txt, pwr1test.py (two source checks)
