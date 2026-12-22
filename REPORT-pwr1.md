# PWR1: a real power-off (SHIFT AC and Auto Power Off)

Branch pwr1, from main 8ee836f. Sayer, 8 Dec 15:47: "we need cg+ to properly power off, it just drained my
batteries after i powered it off from shift ac, on". Also TODO.md's "battery still doesn't work".

No inbox notes came in (~/dev/cg100/inbox-pwr1.md never existed during the job).

Results:
- **Every suite in tests/run.sh is at baseline (ALL AT BASELINE).** The new tests/pwr1test.py passes 88 of 88 and is
  added to baseline.txt.
- **The calculator build has 0 errors and 0 warnings.** CGOS.g3a is 1,475,088 B (main 1,474,520 B: +568 B), under
  2 MiB. The hello add-in still builds on the changed lib.
- Nothing was flashed, copied to a calculator, pushed or released.

## 1. What was wrong

SHIFT AC and Auto Power Off in CG100+ (keywait.c, from inp1 and bat1) were not a power-off:
- CG100+ saved, turned the backlight off and drew a black screen;
- then it kept scanning the keys for ON, every 64 ms.

The CPU never stopped, and the panel and its controller stayed powered. So an "off" calculator in a bag drained
its batteries in hours. That is what happened to Sayer, and almost certainly the "battery still doesn't work" in
TODO.md: bat1's savings were all for when the calculator is on.

The old comment gave two reasons for not using the OS's off:
- "no PowerOff call is known for the fx-CG100". True: gint's table has 0 for it, so gint_poweroff() jumps to 0.
- "the loader may not make new OS calls". That rule is for the loader (mpm.bin). CG100+ is an add-in, and it
  already calls the OS on every save: BFile_* through gint's world switch (lib/files.c). Calling PowerOff the same
  way needs no change to the loader.

## 2. What the stock OS does on SHIFT AC (found in OS 02.20 and 02.00)

I disassembled the OS images and traced from Auto Power Off's own counter. The OS's Power Properties setting is
the u32 at 0xFD8017BC; its countdown is at 0x8C0788E8. That led to **PowerOff = 0x80306F50 (02.20) / 0x802A2428
(02.00)**.

The OS's callers, all with r4 = 1:

| Caller | 02.20 | 02.00 |
|---|---|---|
| SHIFT AC, in GetKey | 0x8022D2CE | 0x801D27E6 |
| Auto Power Off, in the key loop | 0x8029C5EE | 0x8023892A |
| HOME | 0x803A4A12 | 0x8033FA14 |

PowerOff has 10 callers in 02.20 and 9 in 02.00. 02.00's function was found the same way, from its GetKey SHIFT AC
site. Its calls line up one-for-one with 02.20's.

What PowerOff(1) does, in order (02.20 addresses):
1. Draws the OS's off message (0x8030753E). It first saves the OS's VRAM into on-chip RAM and the SPU's RAM, draws
   a box (the user name if one is set, or the Exam Mode notice), shows it for about 1 s, then puts the VRAM back.
2. Turns the panel off (0x8030746A): backlight duty 0, then display off.
3. Sleeps until ON. The sleep step (0x80306C64) sets the RTC's periodic interrupt, writes STBCR = 0 and runs
   `sleep`. A variant (0x80020808, in flash) also puts SDRAM into self-refresh. Each tick it asks "ON pressed?"
   (0x802943A6).
4. After ON: panel on (0x80307420), the backlight back at the OS's level, then it returns to its caller (GetKey
   then returns 2).
5. Its other branch: if it is left off long enough (it counts RTC seconds to 3600, so about an hour), or a
   low-battery check (0x8029CBCC) fires, it takes a deep branch (0x8030735E). From there ON restarts the OS (its
   reboot entries jump to 0xA0020080), so it never returns. This is the stock calculator's own behaviour.

## 3. What changed

**lib/power.c, power.h (new): `cg_power_off()`**
- **Picking the address:** `cg_power_off_addr()` returns PowerOff's address for the OS that is running, or 0. It
  must be OS 02.20.0000 with gint's CASIOWIN API 3, or 02.00.0000 with API 2. And the function's bytes in flash
  (up to the next function, literal pools included: 0x4D0 / 0x4AC bytes) must have exactly the stock FNV-1a
  checksum. Any other OS, or a single changed bit, gives 0. It is a pure function, so the test runs it on the real
  images.
- **The screen during the off:** before the call, CG100+'s screen (the middle 384 x 216 of the panel) is copied
  into the OS's own VRAM (0xAC000000). The OS's off message then goes over CG100+'s screen, as it does over an OS
  app, and ON shows that screen until CG100+ redraws.
- **The call:** exactly like the file calls in files.c. The remote link is closed around it,
  `gint_world_switch(GINT_CALL(PowerOff, 1))` runs it, and `gtlb_repair()` comes after.
- **The rig:** while the rig replays keys (`cg_files_sandbox`), `cg_power_off()` does nothing and returns false.
  A real off would cut the link, and the rig must be able to press ON.

**cgos/src/keywait.c**
- `os_hw_off()` calls `cg_power_off()` first.
- When it returns (ON was pressed):
  - one key scan takes in the ON key, so lib's keys are as the old loop left them (a held ON is not a key for
    the app);
  - CG100+'s own backlight level is applied on top of the OS's, as at start-up in main.c.
- Otherwise (another OS, a rig replay) the old dark loop runs, unchanged.
- `os_power_off()` no longer blacks the screen itself: the OS's off or the fallback does. The save before the
  off, the kept picture, the redraw after ON and the second SHIFT are as before.
- The comment at the top is rewritten.

**lib/backlight.c:** `backlight_init()` now clears the "dimmed" flag. It reads the live state again, and is
called again after the OS's off.

**cgos/sim/sim.c:** the simulator's `os_hw_off()` blacks the screen itself now (it can't run the OS). What the
simulator shows is the same as before.

Auto Power Off and the dim are unchanged; Auto Power Off simply goes through the new off. bat1's dim → off → ON
case still comes back at CG100+'s level: `backlight_set(os_backlight)` after ON, with the OS's level when
os_backlight is 0.

## 4. Why this is safe (no brick risk), the worst case, and how to recover

- **Nothing is written to flash by us,** and nothing of the OS is patched. CG100+ calls an OS function the same
  way it calls BFile_Open dozens of times a day.
- **It is the OS's own code doing the stock thing:** the same function, argument and order as SHIFT AC on HOME.
- **Wrong OS or wrong bytes → nothing happens.** Only a byte-exact stock PowerOff is ever called; anything else
  keeps the old dark off.
- **The save comes first.** vars_idle() writes the open app's state and the file before the call, as since inp1.
- **The MMU (the one thing that could upset an add-in mapped by the loader):**
  - PowerOff itself never writes MMUCR or the TLB.
  - Following its calls 5 deep on the normal path finds one MMU write, 0x8005B210, a TLB flush that only runs if
    an OS flag (0x8C04CF99) is set.
  - BFile_Open, BFile_Create, BFile_WriteFsync and BFile_Close all reach the same function. BFile_Open reaches it
    through the same 0x801F6C04. CG100+ already survives it on every save, with gtlb_repair() after.
- **One thing found and left out:** on resume, PowerOff can enter Casio's factory DIAGNOSTIC MODE screen
  ("Factory Use Only!"), but only when a factory key combination is held at ON. A stock calculator does the same.
- **Worst case:** the calculator does not come back on ON (a hang in the OS's off or resume that the host checks
  could not see).
  - **Recovery:** the RESTART button on the back reboots the OS (or take a battery out). Nothing is lost: the save
    came first.
  - Then start CG100+ from TOOLS: it opens the app that was open (vars_resume).
  - If it ever happens, the next build can go back to the old off. Set `cg_power_off()` to return false (one
    line), or hold the rig sandbox.
- **The deep branch** (after about an hour off, or low battery): ON restarts the OS to Casio's HOME, as on a stock
  calculator. CG100+ is gone until started again, and then it reopens the saved app.

## 5. How it was checked (tests/pwr1test.py, 88 checks, in run.sh)

These use the stock images from cu-loader's testdata, as the other stock-image tests do.

**lib (27, with the check that the images are there): lib/power.c compiled on the host with -Wall -Werror and run
on the images.**
- Both stock images give the right address, and so do both Casio Unlocked images (what the calculators run).
- Every other API number is refused, and so are the 02.20 name on the 02.00 image and the other way round.
- OS 02.10, 01.00, 02.21, 03.00 and no version are refused.
- One flipped bit in any of 7 places in each function is refused (code, middle, literal pool, last byte). A byte
  just outside the range doesn't matter.

**sites (8):** in both images, the SHIFT AC, Auto Power Off and HOME call sites load PowerOff's address and call it
with `mov #1,r4` in the delay slot.

**body (28): a static walk of PowerOff's code in both images.**
- Every call it makes has a known target.
- It calls the off message, panel off, sleep step, ON check and panel on, in that order.
- The sleep step contains `sleep` and the STBCR write.
- PowerOff itself never touches MMUCR or the TLB.
- Every MMU write its normal path can reach (5 calls deep) is also reached by BFile_Open.
- The call left out is the DIAGNOSTIC MODE screen, checked by its string.

**run (14): PowerOff(1) itself run in cu-loader's SH-4 interpreter (tests/sh4.py), for 02.20 and 02.00.**
- Every function it calls is stubbed and recorded. Peripheral and on-chip memory are plain RAM.
- With ON on the 3rd look:
  - it returns to its caller with r8-r14 and r15 as they were;
  - the order is off message, panel off, sleep, panel on;
  - it slept 3 times and turned the panel on once, with no deep branch and no factory screen.
- With ON on the 10th look it slept 10 times and still returned.
- With the low-battery check set it takes the deep branch itself.

**sim (6):** the simulator's off (standing in for the OS's).
- SHIFT AC on HOME → dark panel; ON → HOME exactly as before.
- Calculate: keys while off do nothing, and the frame after ON equals the same keys without the off.
- Auto Power Off at 10 min.
- The file is written before the off.
- Started again, CG100+ opens the app that was open (the deep-branch case).

**src (5):**
- os_hw_off tries cg_power_off() before the old loop and applies CG100+'s backlight after it.
- The fallback loop is still there.
- lib/power.c makes exactly one world switch, with the link closed around it and gtlb_repair() after.
- No code calls gint_poweroff().

I also read the compiled code. `_cg_power_off` in the calculator ELF passes the looked-up address in r4 and 1 in
r5 to `gint_world_switch`, and copies 216 rows of 768 bytes from gint_vram + (6, 4) with a 792-byte stride into
0xAC000000.

What was not checked: the OS's off and resume running for real. Only the calculator can show that the panel goes
dark and unlit, that the current falls to the stock off's, and that ON comes back.

## 6. NEEDS THE REAL DEVICE (also in ~/dev/cg100/DEVICE-TODO.md, "pwr1:" lines)

- **Watched first run:** SHIFT AC on HOME and in Calculate. The OS's off message shows about 1 s over CG100+'s
  screen, then the panel is black and unlit. ON brings the same screen back.
- **The battery test:** SHIFT AC, leave it 8 h, then ON. The battery level is as after a stock off, and ON works.
- **Nothing lost:** after ON, and after a long off where the OS restarted (CG100+ from TOOLS reopens the app).
- **Auto Power Off** (10 and 60 min), and dim → auto off → ON at CG100+'s own backlight level.
- **The cable:** with the cable in, the remote reconnects after ON.
- **Current draw** against Casio's own off, if a meter is to hand.
- **An OS 02.00 calculator,** if one is to hand.
- **rig1's line about the off was updated:** the rig can no longer wake a really-off calculator; only its
  sandbox keeps the old dark off.

bat1's line "a real power-off ... needs a watched session" is replaced by these.

## 7. Files

- lib: power.c, power.h (new), backlight.c.
- cgos/src: keywait.c.
- cgos/sim: sim.c.
- cgos/tests:
  - pwr1test.py (new, 88 checks);
  - pwr1os.py (new: the image disassembly and call walker it uses; it needs the toolchain's sh-elf-objdump and
    caches its output in /tmp);
  - baseline.txt (pwr1test 88 88).

## 8. North star note

This job is about the calculator surviving the school day, not about any paper question. No screen, wording or key
of Casio's changed. With the + toggle off nothing differs, apart from SHIFT AC now doing what Casio's SHIFT AC does.
The trial rules did not get in the way here.
