# REPORT-v101tlb: the normal CG100+ without lib/tlb

Job v101tlb (1.0.1 hotfix, 18 Dec 2026). Branch v101tlb of cg100-addins (~/dev/cg100-addins-v101tlb, from main
029cf5ae; main 1de8755c, with v101fix, merged in at the end so that it merges cleanly). Nothing was flashed, copied to
a calculator, pushed or published. No other repository was changed and no v101tlb branch was made anywhere else. I
only read cu-loader-v1release, gint-cu-v1hw and gint-cu, and ran cgemu from ~/dev/cg100/v1giac. The inbox
(~/dev/cg100/inbox-v101tlb.md) did not exist at the start, before any major step or at the end, so there were no notes
to act on.

## Results at a glance

| | before (main) | after (v101tlb) | how checked |
|---|---|---|---|
| GPL-2.0-only code in the normal build | lib/tlb (5 files, copied from CGDoom by port.py), plus two short functions that followed CGDoom's closely | none | v101tlbtest source checks, a line-by-line overlap scan against CGDoom's src/gint |
| GPL-2.0-only code in the giac build | no lib/tlb (left out since v1giac), but the same two short functions | none | the same |
| Keeping CG100+'s code mapped while the OS runs (RAM mode) | lib/tlb: snapshot, pinning below MMUCR.URB, a repair after every OS call | lib/codemap.c + codemap.S: pages mapped on demand in both worlds, from one page table | cgemu on OS 02.20, including a test build that drops every code TLB entry before each OS call |
| Toolchain for the normal build | the shared cgdoom-cg100 toolchain (upstream gint) | toolchain-v1hw (gint-cu v1hw 32e7a3e), the giac build's | gint1test, v1hwtest, every suite |
| Licence page | a popup in the giac build only | System > Version > TOOLS > Licence in both builds, saying where all of the source is | v101tlbtest, v1giactest; sim and cgemu frames |
| Suites | | `tests/run.sh`: ALL AT BASELINE (see "Tests"); v101tlbtest 42 of 42 (new) | |
| Calculator builds | | `./build.sh cgos` 0 errors, CGOS.g3a 1,916,828 B; giac build 0 errors, 5,004,744 B | |

## 1. lib/tlb removed: what it did and what does it now

**Wrong.** cgos is GPL-3.0-or-later and lib/ is LGPL-3.0-or-later, but every normal build linked lib/tlb: tlb.c,
tlbh.S, tlbplan.c and tlb.h, copied from CGDoom's src/gint by lib/tlb/port.py. CGDoom is GPL-2.0 only, which can't be
combined with GPL-3 code.

**What lib/tlb did.** In RAM mode the loader copies CG100+ into RAM and maps it with 64 KiB TLB entries at 0x00300000.
The OS's own TLB-miss handler knows nothing about those pages. So if the OS evicted one while it ran (inside a file
call, the power-off or the battery read) and then touched CG100+'s code, the calculator crashed. lib/tlb guarded
against that in layers:
1. At start it took a snapshot of the UTLB entries that mapped the image, and installed a TLB-miss handler that
   reloaded them from the snapshot. That covered gint's world only.
2. **Pinning.** It moved those entries into the slots just below MMUCR.URB and lowered URB under them, so that neither
   the OS nor gint could replace them. A P2 "executor" in tlbh.S did the moves with interrupts masked, never leaving
   two entries for one page.
3. **Repair.** After every world switch (files.c's os_call, power.c, battery.c: `gtlb_repair()`) it checked the
   slots and rewrote any missing entries, and URB too if the OS had changed it.
4. **Exit.** In a destructor it put each page back in the slot the loader gave it, dropped the other copies and put
   URB back.
5. **Safe start** (DEL held at launch): the handler only, with no executor.
6. **Numbers** for cg_protect_info(): pages, pinned, repairs, misses. tlbplan.c held the planning logic, tested on the
   host.

**What does it now (lib/codemap.h, codemap.c, codemap.S, all new, LGPL-3.0-or-later like the rest of lib/).** There is
no pinning and no repair. A page that is missing is mapped when it is first touched, in both worlds, from one table:
- **The table.** One PTEL word per 4 KiB page of the RAM copy (`_ld1` heap, P1). Its physical address comes from the
  loader's tag 0x11 and is checked against the TLB, page by page, before it is used.
- **gint's world.** The table is set into gint-cu's `gint_cu_flash_table/pages`. gint-cu's TLB-miss handler then maps
  the add-in's pages from it, the same way it already does for the giac build from flash.
- **The OS's world.** codemap.S is a 2 KiB exception table. It is copied 1 KiB-aligned into `_ld1` and runs from its
  P2 alias, so it never takes a TLB miss itself. Its address is written as the OS world's VBR in gint's saved CPU state
  (gint_world_os, the CPU driver), so each world switch gives the OS this table instead of its own. 0x100 (general
  exceptions) and 0x600 (interrupts) jump straight on to the OS's table. 0x400 maps a miss in
  [0x00300000, end of image) from the table (the loader's own vbr.S logic, entries 0-53 in turn, counted) and sends
  every other miss on to the OS.
- **Exit** (sys.c's destructor, before gint's kquit): a P2 routine with IMASK 15 drops every UTLB and ITLB entry of
  the image, loads the loader's 64 KiB entries again in slots 0..n-1 and sets URC after them. Then the OS's own VBR
  goes back into gint's saved state, so kquit gives the OS its own table.
- **Safe start:** the table only (gint's world), with no exception table of ours for the OS (as before: no executor).
- **From flash** (the giac build, or any build the loader runs from flash): codemap does nothing, because the loader
  and gint-cu already map the pages.
- **Numbers:** cg_protect_info() reports pages, misses, os_calls and safe_start. pinned and repairs stay 0.
  `cg_flash_mode()` is now true only when the table's first page is in flash, so cable self-update (putrecv) still
  sees RAM mode.

Also changed:
- lib/cg100.cmake now refuses a gint without GINT_CU_FLASH, with a message that names toolchain-v1hw. Its glob takes
  lib/*.S.
- build.sh defaults to ~/dev/cg100/toolchain-v1hw.
- files.c, power.c and battery.c lose their gtlb_repair calls.
- tools/build-codemap-test.sh builds CGOS-cmtest.g3a. It is the same build, except that just before each OS call it
  drops every TLB entry of the code, so the OS world *has to* take misses on CG100+'s pages. It is never shipped.

**Checked** (cgemu, OS 02.20, the 1.0.0 loader cu-loader-v1release, in RAM mode; v101tlbtest):
- On the 15 MB storage OS and on the 4.7 MB dump, CG100+ starts, does 1+2 = 3, restarts after Exit, and survives
  SHIFT AC / ON.
- The older loaders v1osapp, v1hw and flash3 start it too.
- The test build: the OS world took 22-27 misses on CG100+'s pages per run, codemap.S mapped every one, and CG100+ went
  on. History was saved and read back after a restart, and off/on was fine, on both storage sizes.
- The OS world's VBR is codemap.S's (0xAC2xxxxx) while CG100+ runs and the OS's own (0x80020F00) after Exit, read
  from gint's saved state.
- The giac build from flash leaves codemap out (g_os_side, g_blob and g_pages all 0).
- The normal build in ordinary runs: 461 pages, the OS-side table installed, 0 misses. cgemu's OS never evicted a page
  on its own, which is why the test build exists.
- Device checks: DEVICE-TODO.md, the lines starting "v101tlb:".

## 2. Two short functions that followed CGDoom's

**Wrong.** A line-by-line comparison with CGDoom's src/gint found two more functions, in files linked into *both*
builds, 1.0.0's giac build included:
- lib/files.c `write_all` followed CGDoom's files.c almost line for line.
- lib/sys.c `cg_image_size` followed CGDoom's memory.c `image_size`.

**Changed.** Both are written afresh: write_all as a different loop, and cg_image_size from a table of the four
loaded sections. What overlaps now is only API names, hardware constants and the OS's path format (16 lines in all,
facts rather than expression). files.c's header still says that the *approach* (a P1 bounce buffer) is CGDoom's,
which is credit, not copied code.

**Checked.** The overlap scan, and every suite that saves or reads files (vartest, the history suites,
v101tlbtest's restart cases).

## 3. Does the giac build still need lib/tlb? What that means for its licence (for Sayer)

No. The giac build never had lib/tlb in it. Since v1giac it runs from flash, where the loader and gint-cu keep its
code mapped, and lib/cg100.cmake left lib/tlb out of it. Its licence doesn't change: it is GPL-3.0-or-later as before,
because giac is GPL-3.0-or-later.

In plain words: before this branch, the *normal* CG100+ contained a few files taken from CGDoom, whose licence (GPL
version 2 only) doesn't allow mixing with CG100+'s (GPL version 3). Both builds also contained two short functions
written the way CGDoom wrote them. On this branch, neither build contains anything from CGDoom, so both can honestly
say "GPL-3.0 or later". 1.0.0, as released, had those pieces in it. 1.0.1 built from this branch doesn't.

**One gap to close before 1.0.1 is published (not done by me: no pushing):** both builds now use gint-cu v1hw
(32e7a3e), which is the public branch v1giac (df52741) plus 6 commits. 1.0.0's giac build was already built from v1hw.
The licence page points to gint-cu "branch v1giac", so the code on that public branch should be the code in the build:
push v1hw's 6 commits to the public v1giac (or point the page at a branch that has them).

**Also for 1.0.1:** the installer ships BadApple.g3a, built from this repository's lib/, so with lib/tlb in it. Rebuild
it from this branch before 1.0.1 goes out. Built here with 0 errors, and it starts and quits in cgemu. Hello,
BaseTest (demo) and CUCheck build with 0 errors too.

## 4. The licence page

**Wrong.** The licence notice was a three-line popup in the giac build only. It didn't say where the source is.

**Changed.** cgos/src/sysapp.c: System > Version > TOOLS > "Licence" in both builds (with + on; with + off, TOOLS
shows only OS Update, as Casio's does). It is one page in the narrow font, matching the cg100-plus README and NOTICE
(public commit 7976bc2):

    CG100+ is free software: GPL-3.0 or later,
    no warranty. Source:
      github.com/PointOfPressure/cg100-plus
      (lib/: LGPL-3.0 or later)
    giac (C) Bernard Parisse, GPL-3.0 or later,
    and gint-cu, both on branch v1giac:
      github.com/PointOfPressure/khicas-cg100
      github.com/PointOfPressure/gint-cu

BACK, LEFT, EXE or OK go back to Version, and HOME goes HOME. The menu font ran past the right edge, which is why it
uses the narrow font. README's licence note says the same.

**Checked.** v101tlbtest (sim and sim-giac: every line there, BACK to Version, the right-edge column blank, frame
v101tlb_ref/licence.png, hidden with + off), v1giactest (the same text, now in the normal build too). cgemu on the real
OS: docs/shots/v101tlb/07-licence.png.

## 5. Found on the way: Exit CG100+ started CG100+ again (already fixed by v101fix)

While timing Exit, the new build went from "Exit CG100+?" OK to the loader's Add-ins list and then started CG100+
again. A build with codemap switched off did the same, and main's did not. **Cause:** CG100+ saves on its way out
while OK is still down, the OS keeps that key as a press, and the Add-ins list takes it as EXE on CG100+. lib/tlb's
slower path to that save had hidden it in cgemu. Waiting for the keys to come up (`(key_wait_release)()`, lib's
real wait) before the save fixed it. v101fix had found and fixed the same bug on main the same day (its item 2), so
this branch takes main's fix in the merge and keeps no copy of its own. v101tlbtest's new case
`exit-os` (Casio's HOME, TOOLS, CG100+, HOME TOOLS OK, with keys at a person's pace: cgemu --os --raw) checks that
the Add-ins list stays (g_os_side 0, frame v101tlb_ref/exit-os-list.png). Before the fix the same exit keys left
g_os_side 1, meaning CG100+ was running again.

## Speed (cgemu, calculator time from the key to a settled screen, a frame every 10 ms; tests/v101tlbmeasure.py)

Main (1de8755c) built with the same toolchain (toolchain-v1hw, lib/tlb), against this branch; 1.0.0 loader, 15 MB storage OS:

| | main (lib/tlb) | v101tlb (codemap) |
|---|---|---|
| start (TOOLS on Casio's HOME, EXE) | 340 ms | 340 ms |
| integrate(x² eˣ sin x) EXE | 2190 ms | 2190 ms |
| Exit CG100+ (OK) to the Add-ins list | 400 ms | 400 ms |

The same to the 10 ms step in all three. (Before the merge with v101fix, against the same main, start was 300 ms here; v101fix's HOME adds the difference to both. Against main's own CGOS.g3a, built with the shared toolchain, start was 340 ms and integrate 2200 ms.) cgemu runs at a fixed 45 M
instructions a second, so how it feels on the calculator is a device check.

## Tests

- **New: v101tlbtest (42), in run.sh and baseline.txt:** source (lib/tlb gone, no gtlb names, no GPL-2.0 in lib/, the
  cmake refusal, the build.sh default, the toolchain has GINT_CU_FLASH, codemap's order in cg_init, destructor,
  flash and safe paths, cg_flash_mode, files/power/battery); builds (size, symbols, static RAM inside 512 KiB, the
  blob's size and its vectors at +0x100/+0x400/+0x600, no lib/tlb in either build); emulator (section 1's cases, and
  Exit with keys at a person's pace); licence (section 4).
- **Changed because lib/tlb is gone** (the same number of cases): batlogtest, boot2test and pwr1test checked that
  gtlb_repair() followed the world switch. They now check that nothing has to follow it. v1giactest: the cmake
  message, and the licence text now in both builds. gint1test: one check's name.
- **clk1test** counts every world switch in lib/ and wants cg_clock_os() before each. codemap.c's test-only switch
  (CG_CODEMAP_TEST) now has one too.
- **Frames re-recorded (looked at each one first):**
  - v1giac_ref/licence.png: the new Licence page instead of the popup.
  - v1hw_ref/hwbig-hw.png, hwbig-f3.png, hwbigf-hw.png, hwbigf-f3.png: HwBig prints its RAM. lib/tlb's static
    arrays are gone, so _uram starts 1,728 B lower (8C2A2B60 → 8C2A24A0), and Free RAM changes by a KiB or two (RAM
    mode 5634 → 5633 KiB: codemap's table and exception table; flash mode 5759 → 5761 and 5699 → 5701 KiB).
  - v101tlb_ref/: new (calc, exit-list, exit-os-list, giac-calc from the 15 MB storage OS; licence from the sim). After
    the merge with main, calc and giac-calc again: v101fix's Calculate draws its scrollbar outline differently (x 386-389,
    that column only).
  - No frame from Sayer's dump was committed: its cases only check that the run got there.
- **Suites:** `cd cgos && tests/run.sh` on the merged tree: **ALL AT BASELINE** (19 Dec 00:50, 116 suites; v101tlbtest 42 of 42).

## Behaviour that changes besides the above

The normal build is now on gint-cu (v1hw), as the giac build has been since 1.0.0. That brings gint-cu's crash log,
its VRAM handling (cached, kept coherent for the DMA), the key-wake fix, and its RAM areas (`_ld1`/`_ld2`) to the
normal build. Every screen suite still matches frame for frame. The power-off sequence is the same frames at the
same times as main's (cgemu, every 20 ms).

## Screens (docs/shots/v101tlb/, cgemu, OS 02.20, the 1.0.0 loader, the 15 MB storage OS)

| file | what |
|---|---|
| 01-startup-home.png | CG100+'s HOME right after TOOLS starts it |
| 02-calculate.png | Calculate, 1+2 = 3 |
| 03-power-off-1.png, 03-power-off-2.png, 03-power-off-3.png | SHIFT AC: the power-off effect at 260, 620 and 800 ms (the same frames and times as main's) |
| 04-on-again-home.png | ON after the off: CG100+'s HOME |
| 05-exit-ask.png, 06-exit-add-ins-list.png | HOME TOOLS: "Exit CG100+?"; OK: the loader's Add-ins list, which stays |
| 07-licence.png | System > Version > TOOLS > Licence |

## For the calculator

The lines starting "v101tlb:" in ~/dev/cg100/DEVICE-TODO.md (8): both storage sizes; saving, settings, Memory and
off/on while the OS runs under codemap's table; a long session; rig reload; safe start; speed; the giac build;
the licence page.
