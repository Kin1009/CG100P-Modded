# REPORT-v1hw: hardware unlocks for 1.0.0

Job v1hw (Sayer, 17 Dec 2026: "display and ram unlocks if they were possible, cpu cache unlocks, in general"). Branch
v1hw of cg100-addins (~/dev/cg100-addins-v1hw, from main ca048946), with v1hw branches of cu-loader and gint-cu (G).
Nothing was flashed, copied to a calculator, pushed or published. The inbox (~/dev/cg100/inbox-v1hw.md) did not exist
at the start, before each major step or before finishing, so there were no notes to act on.

## Results at a glance

| | before | after | how checked |
|---|---|---|---|
| RAM for the giac build (heap, emulator) | 6,182,112 B (flash3 loader, same gint); 6,167,664 B in REPORT-v1giac | 6,242,680 B: +60,568 B over the same gint, +75,016 B over v1giac's build | v1hwtest (giac_mem read in cgemu) |
| Static RAM an add-in may link (gint-cu) | 512 KiB (start crashed past it) | 1 MiB (1019 KiB link limit), under any Casio Unlocked loader | HwBig/HwBigF in cgemu, RAM and flash mode, two loaders |
| The loader's RAM map that add-ins see | 8 × 64 KiB at 0x8C160000, free RAM from 0x8C200000 | the same (only flash mode gains an area) | loader run-all 8/8, literal scan of 60 add-ins |
| CPU caches | on, copy-back, everywhere (CCR 0x105 from the OS's start-up) | the same: nothing left to turn on | v1hwtest on 4 OS images |
| Stale cache after a storage write in flash mode | possible (no flush on any storage path) | the OS's own full flush after each write | v1hwtest, history saved and reopened from flash |
| gint VRAM on the fx-CG100 (giac build) | uncached (P2): every pixel a separate SDRAM access | cached (P1, copy-back), DMA kept coherent | v1hwtest frames; speed is a device check (no cache model in cgemu) |
| Bus/flash wait states, display refresh, colour depth, OS-wide hook | | not changed (reasons in items 3 to 5) | |
| Suites | | `tests/run.sh` ALL AT BASELINE, v1hwtest 69 of 69 (new) | |
| Calculator build | | `./build.sh cgos` 0 errors, CGOS.g3a 1,900,904 B; giac build 0 errors, 4,993,056 B | |

## Items: what was wrong, what changed, how it was checked

### 1. RAM

**Facts (all four images: 02.20 and 02.00, stock and Casio Unlocked, v1hwtest section 1, plus the emulator):**

    0x8C000000-0x8C160000  cleared at cold boot: the OS's data and its stack. Add-ins run on that stack
                           (r15 0x8C15FDxx in HwBig)
    0x8C160000-0x8C1E0000  the add-in's user RAM: the loader's eight 64 KiB pages (UTLB 55-62)
    0x8C1E0000-0x8C4F0000  the OS's per-app scratch: a bump pointer [0x8C0A19AC] from 0x8C1E0000, cleared at
                           each app start (02.20 0x802B5AAE). The running app holds the bottom of it: HOME
                           0x8C1E0000-0x8C1E2C00, the Add-ins app (the one an add-in runs in) 0x8C1E0000-0x8C1EB000
    0x8C200000-...         the loader's free RAM (tag 0x10/0x11), to the code (RAM mode) or the page table
    0x8C7E0000             flash mode's page table (64 KiB reserved, 4 bytes a page used)
    0x8C7F0000             the loader

No OS code names RAM at 0x8C4F0000 or above. X/Y/IL RAM are the OS's scratch (the power-off message overwrites
them), so they are not handed out.

**What was wrong and what changed:**

- **The page table's unused tail was never handed out** (flash mode). For the giac build that's 60,572 B: the table
  needs 4 bytes a page. cu-loader v1hw gives it as a second 0x10/0x11 pair. gint names it `_ld2`, and CG100+'s
  `cg_ram_free` and the giac memory words count it (lib/sys.c, cgos/src/giac_fb.c). RAM mode is unchanged.
- **gint kept 16 KiB at the end of user RAM for a stack the fx-CG100 never uses.** The loader calls the add-in on
  the OS's stack. gint-cu now gives those 16 KiB to `_uram`, but only when r15 really is outside user RAM.
- **gint named every loader area `_ld1`.** The counter was never incremented, so only the first area could be
  found by name. Fixed (e59f2b2).
- **512 KiB of static RAM was only a convention.** gint-cu's link limit is now 1019 KiB (1 MiB less the VBR's 5 KiB).
  An add-in linked past 512 KiB moves its own user RAM in `start()`, before it touches any variable. It does this
  only under the Casio Unlocked loader's own map: signature MPM0, the eight pages at 0x0C160000, free RAM from
  0x8C200000 with at least 1 MiB + 64 KiB in it, euram within 1 MiB.
  - `uram_remap` runs through P2 (its physical address | 0xA0000000, 256-aligned, 136 bytes), so no TLB lookup is
    needed for its own instructions while the UTLB changes. It drops the UTLB entries for 0x08100000-0x081FFFFF and
    loads entry 55 with one 1 MiB page at 0x0C200000. It uses the loader's own sequence (MMUCR.URC, PTEH, PTEL,
    ldtlb) and puts PTEH and MMUCR back afterwards. Entry 55 is above the 0-53 that MMUCR.URB = 54 lets the
    loader's miss handler and the OS replace.
  - kinit then starts the first area 1 MiB further on and adds the old 512 KiB (0x8C160000-0x8C1E0000) as an area,
    so the heap loses nothing.
  - Elsewhere (the fx-CG50's OS, another loader) `start()` returns -1 with nothing written. Before this, the add-in
    crashed with a TLB error.
  - The loader invalidates the TLB at every launch, so the move lasts only while that add-in runs.
- **Tried and taken back:** at first I changed the loader itself to map one 1 MiB page at 0x8C200000. Its free RAM
  then started at 0x8C300000, and a second area ran 0x8C160000-0x8C200000. Three things were wrong with it:
  - **Its second area ran into OS memory in use.** The emulator showed the OS's scratch pointer at 0x8C1EB000
    while an add-in runs, so 0x8C1E0000-0x8C1EB000 is live.
  - **It broke add-ins that name the old map.** A literal scan of the 60 g3a files on the TR found gpSP, Gba and
    MarioKart using 0x8C200000-0x8C6F58A0 by address as their ROM buffer, JTMM naming 0x8C160000 (its user RAM's
    physical address), and KhiCAS with data linked at 0x8C2xxxxx. Under that map they would write over their own
    static data.
  - **It gave no heap:** the 1 MiB page came out of the free RAM.

  So the loader map is the old one again (cu-loader 629ded3), and the move is the add-in's own choice (gint-cu
  d33188a).

**Checked:** v1hwtest sections 1-3 and cu-loader tests/run-all.sh (8 of 8; host/launch.c pins both info lists).
In the emulator:
- The giac build has 6,242,680 B of heap under the v1hw loader against 6,182,112 B under flash3's, with CG100+
  using the same (1,163,844 / 1,163,792 B).
- HwBig (600 KiB static, RAM mode) and HwBigF (the same plus 3.6 MiB of constants, so it runs from flash) start
  under both loaders and show the same thing: "Static 600 KiB: OK", 1024 KiB of user RAM, the old 512 KiB as an
  area, the stack outside every area. HwBig's frame is identical under both loaders.
- The OS's scratch pointer while the giac build and HwBig run is 0x8C1EB000: above the old user RAM, below the
  free RAM.
- The giac build (static 501,760 B) does not move.

### 2. CPU caches

**Facts:** the OS's start-up (02.20 0x802834D8, 02.00 0x8021F85C) calls 0xA0020446, which sets CCR = 0x105: the
instruction and operand caches on, copy-back, for P1 and U0. 0xA0020434 (0x103, write-through) is used only on the
update, diagnostic and reset paths. Flash mode's code pages are mapped cached (PTEL 0x17C, C = 1), so the I-cache
already covers flash. **There is nothing left to turn on, for CG100+ or OS-wide.**

**What was wrong:**
1. **Flash mode: stale cache after a storage write.** The giac build runs from flash. A storage write can move
   blocks its pages are read from (FLASH3's `cu_fscall` refreshes the page table), but the OS never flushes the
   caches on any storage path: only PowerOff names its full flush. Stale lines of a moved page could be executed or
   read: wrong code or a wrong answer. gint-cu now runs the OS's own full flush, 0x800204EA, after every storage
   write that goes through `cu_fscall` (`cu_cache_flush`). It runs through P2 with IMASK 15, and only after an
   FNV-1a check of its code (154 bytes in three ranges: 0x56573EC4, the same in all four images).
2. **gint drew into uncached VRAM.** On the fx-CG100, gint's VRAM was used through P2, so every pixel drawn and every
   VRAM read went to SDRAM on its own. CG100+ reads VRAM a lot: the theme recolour reads every row, the trace copies
   the whole screen, and pixel tests and the catalogue read it too. boot.c's own measurement says an uncached write
   there costs about 14 cycles.
   - gint-cu now uses P1 (cached, copy-back) for both VRAMs on the fx-CG100. Other models keep P2.
   - The DMA does not see the cache, so before every transfer `dma_setup` writes back a P1 source line by line
     (`ocbwb`) and purges a P1 destination (`ocbp`), then `synco`. That covers the panel uploads,
     `dupdate_rect`'s bands, `dma_memset` in `dclear`, and the USB pipes.
   - CG100+'s own cache code was checked against this. theme.c's `row_p1` drops lines only for a P2 VRAM. boot.c's
     power-off works on the P1 alias, which is now the VRAM itself, and its `ocbp`/`ocbi` do the same as
     before. Its `ocbi` of the still comes after the upload's `ocbwb`, so no drawing is lost.

**Measured:** cgemu has no cache or bus-timing model (`ocb*`/`icbi` are no-ops), so it cannot show a speed
difference. It does show that every frame is unchanged: v1hwtest's giac frames equal v1giac's references, and the
daily screens equal v1giac's shots pixel for pixel (D). The speed before and after is a device check (DEVICE-TODO
"v1hw: speed of cached VRAM"), and I give no number for it here. The normal build (cgdoom toolchain gint) is not
changed: its VRAM stays uncached.

### 3. Bus and flash wait states: not changed

clk1 keeps the bus at 58.98 MHz in every power mode: OS FRQCR 0x0F011112, Fast 0x1F011213 doubles only the CPU. So
the OS's wait states (CS0BCR 0x36DA0400, CS0WCR 0x3C0, CS3BCR 0x36DB4400, CS3WCR 0x24D1) match the clock they were
set for. Making them shorter needs the flash and SDRAM parts' timing, and I have no datasheet proof for either part.
A wait state too short gives silent bit errors, which here means wrong answers or corrupt storage, the worst
outcome under NORTH-STAR. Nothing was built and no DEVICE-TODO line was added.

### 4. Display

- DMA uploads and partial updates were already there: gint-cu's `dupdate` DMA and `dupdate_rect` bands, and
  CG100+'s theme frame buffer sent by one DMA.
- The full backlight range was done in cg100-bl (34 steps, within the OS's own driver limits).
- What v1hw adds is the cached VRAM (item 2).
- Not changed: panel refresh/frame rate and colour depth. Both mean R61524 panel registers the OS sets and I can't
  prove other values safe for. The VRAM is already RGB565, the panel's 16-bit bus format.

### 5. OS-wide through the hook table: not built

There is no OS-wide cache unlock to offer: the OS already runs with both caches copy-back. The RAM is the OS's own.
A clock unlock OS-wide (clk1's Fast through a hook slot) would run the OS's own flash program/erase and USB code at
a CPU clock it was not written for, where a cycle-counted timeout is possible. That is not proven, and clk1's own
device checks are not done yet. So no hook slot is used and the hook table (layout 1) is unchanged. OFF = stock
still holds, because nothing was added.

**Safety, all items:**
- Nothing is permanent. CCR, the bus and the clock are not touched. The UTLB move lasts only for that add-in's run.
  `uram_remap` puts MMUCR and PTEH back. The cache flush is the OS's own routine.
- No flash writes were added.
- Nothing runs in Exam Mode: the loader refuses to call any add-in there (run_code/run_flash check it first,
  unchanged).

## A. The test: cgos/tests/v1hwtest.py (69 checks; in run.sh and baseline.txt as "v1hwtest 69 69")

1. **OS facts on the four images** (32 checks): CCR setters and which one start-up calls, the flush's hash and that
   only PowerOff names it, the scratch clear, no literal at or above 0x8C4F0000, the cold-boot clear.
2. **Sources** (20 checks):
   - **cu-loader:** the old map, the tail pair, host test expectations.
   - **gint-cu:** flush after `cu_fscall`, the flush's hash check, the stack reserve, the ordering in `start()`,
     `uram_move`'s conditions, the P2 remap, kinit's areas, `dma_setup`'s cache work, VRAM P1 only on the
     fx-CG100, the link limit.
   - **CG100+:** `theme.c` P2-only drops, `cg_ram_free`, `build-giac.sh`.
   - **The built files:** `_uram_remap` aligned and under 256 bytes, HwBig's euram, the giac build's euram.
3. **Emulator** (17 checks, cgemu with Casio's OS 02.20, private):
   - the giac answer from flash under both loaders;
   - HwBig/HwBigF under both loaders;
   - history saved from flash and back;
   - SHIFT AC + ON;
   - Exit and one EXE;
   - the normal build under both loaders;
   - the OS's scratch while two add-ins run;
   - the heap under both loaders.

`--record` writes only tests/v1hw_ref/ (four HwBig frames). The giac frames compare with v1giac_ref.

## B. The normal suites

`cd cgos && tests/run.sh`: **ALL AT BASELINE** (every suite, v1giactest 50 of 50 with the new giac build, v1hwtest 69
of 69). cu-loader `tests/run-all.sh`: PASS 8 of 8 (build, nav 32, screens 15/15, make-os, static, launch, exam,
hooks 95 runs). gint-cu `cu-build.sh`: 96 startup executions PASS. Calculator build
(`PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`): exit 0, 0 errors, CGOS.g3a 1,900,904 B.

## C. Measures (emulator, OS 02.20 in cgemu)

| | flash3 loader | v1hw loader |
|---|---|---|
| giac build `_uram` (free, used) | 0, 22,308 | 0, 22,312 |
| giac build `_ld1` | 5,018,320, 1,141,484 | 5,018,264, 1,141,532 |
| giac build `_ld2` (the table's tail) | none | 60,572, 0 |
| total heap | 6,182,112 B | 6,242,680 B (+60,568) |
| HwBig (RAM mode) | 600 KiB static OK, user RAM 1024 KiB, free 5,634 KiB | the same |
| HwBigF (flash mode) | free 5,699 KiB | free 5,759 KiB (+ the tail) |

Against REPORT-v1giac's numbers (`_ld1` 6,159,792 + `_uram` 7,872 = 6,167,664 B) the giac build now has 75,016 B
more: the table's tail plus the 16 KiB stack reserve.

## D. Daily screens (top polish bar): previews in docs/shots/v1hw/

The giac build under cu-loader v1hw in cgemu. Each "same as" means pixel-identical (PIL compare).

| file | what |
|---|---|
| 01-home-v1hw.png | HOME (same as v1giac 03-home-giac.png) |
| 02-poweroff-still-v1hw.png | SHIFT AC: the still (same as v1giac 05-poweroff-1-still-giac.png) |
| 03-poweroff-squash-v1hw.png, 04-poweroff-line-v1hw.png, 05-poweroff-dot-v1hw.png | the power-off animation through cached VRAM: no torn or stale rows |
| 06-poweroff-off-v1hw.png | off (same as v1giac 10-poweroff-6-off-giac.png) |
| 07-wake-home-v1hw.png | ON: HOME (same as v1giac 11-wake-home-giac.png) |
| 08-exit-ask-v1hw.png | HOME TOOLS: "Exit CG100+?" (the same under the normal build, under flash3's loader and with v1giac's own giac build; v1giac's 13-exit-ask-giac.png was taken over another screen) |
| 09-exit-loader-v1hw.png | the loader's list after Exit (same as v1giac 14) |
| 10-restart-one-exe-v1hw.png | one EXE: CG100+ again (same as v1giac 15) |
| 11-hwbig-ram-mode-moved-to-1mib.png | HwBig: 600 KiB static, user RAM moved to 1 MiB, the old 512 KiB an area |
| 12-hwbigf-flash-mode-moved-plus-table-tail.png | HwBigF from flash: the same, and the table's tail |
| 13-hwbigf-flash3-loader-moved.png | HwBigF under flash3's loader: moved too |
| 14-giac-answer-v1hw.png | integrate(√x/(1+x)) from flash |
| 15-history-kept-after-restart-v1hw.png | history saved from flash (each storage write now flushes) and back (same as v1giac 16) |

## E. What 1.0.0 needs around this

- **The giac build is made on ~/dev/cg100/toolchain-v1hw** (gint-cu v1hw 32e7a3e). tools/build-giac.sh uses it by
  default now. This gives the flush after storage writes, cached VRAM, the 16 KiB and the 1 MiB static limit.
- **cu-loader v1hw's mpm.bin (629ded3) is optional.** It adds only the table's tail (60 KB for the giac build),
  everything else works under flash3's loader, and it is byte-compatible for every other add-in. The OS images are
  the same as v1hooks'.
- **The normal build is unchanged:** cgdoom toolchain, uncached VRAM, 512 KiB.
- **On the calculator:** the lines starting "v1hw:" in ~/dev/cg100/DEVICE-TODO.md (8):
  - the giac build under both loaders;
  - third-party add-ins under the new mpm.bin;
  - HwBig/HwBigF;
  - cached VRAM on every screen and theme, then its speed against v1giac;
  - an hour of saves from flash;
  - battery at idle.

## F. Branches

| repo | branch (worktree) | commits |
|---|---|---|
| cg100-addins | v1hw (~/dev/cg100-addins-v1hw) | this |
| cu-loader | v1hw (~/dev/cu-loader-v1hw), from v1hooks 8255bcf | 4e34e7a (the 1 MiB map, taken back), 629ded3 (old map, the table's tail, NOTES.md "V1HW: RAM") |
| gint-cu | v1hw (~/dev/gint-cu-v1hw), from v1giac df52741 | fa70038 (cache flush, stack reserve, start check, link limit), e59f2b2 (`_ld` names), 7008118 (check first in `start()`), 0f305f6 (cached VRAM, DMA coherence), d33188a (user RAM move), 32e7a3e (docs/cu.md) |

Also ~/dev/cg100/toolchain-v1hw (a copy of toolchain-v1giac with gint-cu v1hw installed; bin/fxsdk and its links point
at itself), and ~/dev/cg100/v1hw (cgemu save-states: private, Casio's OS bytes; mode 700).

## G. The rules (trial)

No rule made things worse. "The wrong answer is the worst" decided two things:
- **Bus wait states (item 3):** not built, because a too-short wait gives silent bit errors.
- **The cache flush after storage writes (item 2.1):** added, because stale code after a block move is a
  wrong-answer risk the OS never guarded against.

The one trial that made things worse was mine: the first loader map (item 1). It is gone, and the reasons are in
NOTES.md "V1HW: RAM" so it isn't tried again. "Casio screens unchanged with extras off" holds: nothing here changes a
screen, and the daily screens are pixel-identical to v1giac's.
