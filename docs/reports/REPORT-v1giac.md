# REPORT-v1giac: giac in CG100+ for 1.0.0, run from flash

Branch `v1giac` (from main, main merged in again at 651087cf as inbox-v1giac.md asked).
The giac build is built as the real 1.0.0 CG100+ (Sayer, inbox 17 Dec 02:00), not a side build.
CG100+ with giac, built by `tools/build-giac.sh`, is 4,700,776 B. It is too big to copy to RAM, so it runs from flash
through Criftal's loader (cu-loader flash3) and gint-cu's flash mode. In the emulator, running Casio's OS 02.20 with the
15 MB storage unlock, it starts, answers what giac adds, saves, powers off and on, and restarts. Every Casio screen and
daily screen looks exactly as in the normal build. Four things that only a giac build has, or that the giac toolchain
brought, were wrong and are fixed: items 1-4.

**Inbox notes acted on (both):**
- 00:39, main session: main merged in (conflicts in .gitignore and baseline.txt, both sides kept).
- 02:00, Sayer: "giac in CG100+ and cgos going GPL-3 is fine. Build the giac build as the real 1.0.0 CG100+
  (not a side build), and say in the report what has to be published as source." See items 3-4, sections C and E.

## Results at a glance

| check | result |
|---|---|
| `cd cgos && tests/run.sh` | **ALL AT BASELINE**, 97 suites (puttest 20 -> 23, v1giactest new: 50) |
| calculator build, `./build.sh cgos` (cgdoom toolchain) | 0 errors, CGOS.g3a 1,610,356 B (no giac in it, under 2 MiB) |
| the 1.0.0 giac build, `tools/build-giac.sh` | 0 errors, cgos/CGOS-giac.g3a 4,700,776 B |
| v1giactest (emulator: the giac build itself on OS 02.20 + storage unlock + flash3) | 50 of 50 |
| every screen suite run on sim-giac instead of sim | all at baseline except what the Level row and giac's own answers change (section B) |

## The build (how the 1.0.0 CG100+ is made)

`tools/build-giac.sh` copies cgos/ and lib/ into build-giac/ (git-ignored) and runs `build.sh cgos` there with two
environment settings:
- `CG_GIAC`: khicas-cg100's giac core. Its branch v1giac, 6f252bd, `make VARIANT=light core` gives build/light/giaccore.
- `CG_TOOLCHAIN=~/dev/cg100/toolchain-v1giac`: gint-cu branch v1giac, df52741 = Criftal's flash3 0ea7954 + item 2.

The result is copied to cgos/CGOS-giac.g3a; on the calculator it goes in as CGOS.g3a. `./build.sh cgos` and its
CGOS.g3a stay as they were: the same command as before, with no giac in it.

`lib/cg100.cmake` refuses `CG_GIAC` with a gint that has no GINT_CU_FLASH. Such a build would link, then crash at the
first code page outside RAM. In a giac build `cg_flash_mode()` is the constant true (`lib/cg.h`), and lib/tlb is left
out (item 1).

## Items: what was wrong, what changed, how it was checked

### 1. lib/tlb (CGDoom, GPL-2.0) was still linked into the giac build
- **Wrong:** `lib/cg100.cmake` tested `if(A_GIAC AND "$ENV{CG_GIAC}")`. In CMake a quoted path inside if() is false,
  so the filter never ran. After main's merge the giac ELF had gtlb_init, gtlb_repair and 8 other lib/tlb symbols.
  v1giactest caught it: "the giac build has none of lib/tlb in it".
- **Changed:** the path is read into a variable first (`set(giac ...)`, `if(A_GIAC AND giac)`).
- **Checked:** `sh-elf-nm` on the giac ELF has no gtlb symbol; v1giactest's build cases pass. The normal build still
  links lib/tlb, as before.

### 2. After leaving CG100+, the first EXE in the loader's list did nothing (gint-cu key wake)
- **Wrong:** HOME, TOOLS, OK (Exit CG100+), then EXE on CG100+ in the Add-ins grid: nothing happened, and only a second
  EXE started it. The normal build starts on the first EXE.
  - I narrowed it down with three extra builds of plain CG100+ on the gint-cu toolchain:
    from RAM (same bug), padded to run from flash (same bug), and with the key wake off in lib/sys.c (no bug).
  - Cause: the OS's key interrupt handler writes KIUINTREG's enables as 0x48 when idle and 0x76 while a key is held
    (it then waits for the scan that shows the release). The add-in starts while the launching EXE is still held
    (0x76). gint-cu's key wake (src/cu/clock.c) acknowledges as the idle OS would (0x48) and clears every flag, so
    back in the OS that release scan never interrupts it, and the OS takes the next EXE for the one still held.
    The emulator's KEYSC model (casio-cg100 emu_go/keysc.go) is reverse-engineered from the OS's own handler and shows
    the same states.
- **Changed (gint-cu branch v1giac, df52741):** the KEYSC driver gets hsave/hrestore for KIUINTREG's enable byte, so each
  world gets back the enables it left. The status flags are not touched: writing 0 there clears none, so a release
  scan that happened meanwhile still reaches the OS. Only with GINT_CU on CG hardware. gint's startup tests: 96 PASS.
- **Checked:** in cgemu, exit then one EXE restarts CG100+, for the giac build and for the plain gint-cu build
  (v1giactest `exit-first-exe`). This would have hit any gint-cu build of CG100+, not only giac's.

### 3. A cable upload of CGOS.g3a would have overwritten the code CG100+ was running from
- **Wrong:** `rig reload` and the installer's "Update CG100+" over the cable save the new CGOS.g3a from inside the running
  CG100+ (lib/putrecv.c). Run from flash, CG100+'s code *is* CGOS.g3a's blocks, and after every storage write the loader
  maps the pages to the file's current blocks (cu-loader FLASH3, cu_flash_refresh). So the code would change
  underneath it halfway through the save: a crash, and a half-written CGOS.g3a.
- **Changed:**
  - putrecv asks its caller `put_io_running(name)`. lib/remote.c answers true only in flash mode, for the add-in's own
    file (`cg_app_file`, "CGOS.g3a" in cgos/src/rigcfg.c).
  - "putb" for it gets **error 7**, before any data and with nothing in storage changed. Other files still go in.
  - The new file then goes in by USB Flash (drive mode), the way the flash3 kit and the installer's normal install
    copy files.
- **Checked:** puttest 20 -> 23: the running CGOS.g3a refused at its putb, storage untouched with no OS call, another
  file still saved in parts. v1giactest: the wiring is in the source and linked into the giac ELF.
- **For v1inst:** the installer's cable update gets "error 7" from a giac CG100+; it has to copy by USB Flash.

### 4. A GPL-3 CG100+ showed no licence notice
- **Wrong:** GPL-3 section 5(d) asks a program with an interactive interface to show "Appropriate Legal Notices".
- **Changed:** System > Version > TOOLS lists **Licence** after Casio's OS Update. It is there only in a giac build with
  the extras (Casio's own list is unchanged, and so is a build without giac). It shows: "CG100+ is free software: /
  GPL-3.0 or later, no warranty. / giac (C) Bernard Parisse". It uses Casio's message box, as OS Update's answer does.
  Also: `cgos/COPYING` (the GPL-3 text), and README.md's licence note now says cgos is GPL-3.0-or-later from 1.0.0.
- **Checked:** v1giactest: in sim-giac the list has OS Update and Licence, and the text is right; with SIM_VANILLA the
  list is OS Update only; the build without giac has no Licence. The emulator frame is `licence`.
  apps1test (Version > TOOLS against the real OS frame) still passes.

### 5. Smaller changes
- pwr1test and boot2test check lib/power.c's text for `gtlb_repair();` right after the power-off world switch. In flash
  mode there is no table to repair, so the line is now `if(!cg_flash_mode()) gtlb_repair();` (the same in
  lib/battery.c; lib/files.c's protect info is empty in flash mode). Both regexes accept that guard: the same cases,
  checking the same order.
- giac_fb.c: `giac_mem[11]`, giac's cost where the emulator can read it (cgemu `peek=`): number of calls, the
  heaps' free, used and peak bytes, last and longest call in ms, and CG100+'s own use before giac's first call.
  It is only in calculator giac builds; nothing reads it on the calculator.
- casio-cg100 branch v1giac (cgemu):
  - Criftal's `--file` patch (e89c3b9), applied before the restart.
  - b14bcfb: `peek=ADDR:WORDS`, plus up to 300 s for the warm start, because a wiped 15 MB storage is formatted first.

## A. The emulator proof (v1giactest, 50 cases)

The setup:
- Sayer's OS 02.20 dump, with the storage-unlock OS (15 MB storage) written over it and the storage wiped
  (~/dev/cg100/v1giac, PRIVATE).
- `--file` puts cu-loader flash3's mpm.bin (1e6949e) into storage; `--g3a` puts in the giac build as CGOS.g3a.
- The novice's keys from HOME. Each case's last frame must equal its reviewed frame in `cgos/tests/v1giac_ref/`, and
  giac_mem says whether giac was asked.

**What giac adds (answers CG100+ alone doesn't give), on the calculator build:**

| question (Calculate, SHIFT CATALOG, the command) | answer | giac's time (emulator) |
|---|---|---|
| ∫ √x/(1+x) dx | 2√x − 2tan⁻¹(√x) + c | 253 ms |
| ∫ 1/(x⁴+1) dx | the ln / tan⁻¹ form (4 terms) | 166 ms |
| ∫ 1/(2+cos x) dx | giac's jump-free tan⁻¹ form | 188 ms |
| ∫ x²eˣ sin x dx | eˣ(sin x(x²/2 − 1/2) + cos x(−x²/2 + x − 1/2)) + c | 147 ms |
| ∫₀¹ √x/(1+x) dx | (4 − π)/2 | 252 ms (2 calls) |
| ∫ sin x / x dx | "No exact integral" (giac's Si(x) isn't CG100+'s: turned away, not shown wrong) | 253 ms |
| solve x⁴ − 10x² + 1 = 0 | {−√2−√3, √2−√3, √3−√2, √2+√3}, exact | 180 ms |
| solve x⁴ + x + 1 = 0 | No Real Roots (+4 complex roots) | 62 ms |
| limit (1+x)^(1/x), x → 0 | e | 43 ms |
| simplify √(3+2√2) | 1 + √2 | 40 ms |
| simplify (2^(x+1) + 2^x)/2^x | 3 | 86 ms |
| Advanced: giac(IFACTOR(2^67−1)) | 193707721 × 761838257287 | 5,513 ms |

I checked every answer by hand. ∫ x² (`int-native-x2`) is answered by CG100+ itself, and giac isn't asked.

**The giac build as the everyday CG100+ (all from flash):**
- `exit-first-exe`: Exit, then one EXE restarts it (item 2).
- `kept-after-restart`: Calculate's history, saved from flash, is there after Exit and a restart. giac_mem starts
  again at 0, which shows it really is a new run.
- `off-on`: SHIFT AC, then ON brings HOME back.
- `licence` (item 4) and `advanced-ifactor`.
- `loader-0515-refuses`: the loader that ships today (0.5.15, no flash mode) says "Can't start CG100+ / It's too big"
  and starts nothing.

**Same as the normal build, frame for frame** (docs/shots/v1giac/00-normal-vs-giac.png): startup, HOME, the power-off
still, wake to HOME, Calculate after wake, and the restart after Exit. The power-off animation is the same animation;
its frames are sampled at slightly different moments.

## B. The normal suites

- `tests/run.sh`: **ALL AT BASELINE** (97 suites). Baseline changes: puttest 23 (item 3) and v1giactest 50.
- I also ran every suite with **sim-giac in place of sim** (giac1test and v1giactest left out, since they compare the
  two). The calculator's giac build is this CG100+ code with giac behind it. Everything stayed at baseline except:
  - **System > CG100+ starts with the Level row in a giac build** (Student/Advanced, with "Advanced adds: giac commands"
    under it; a build without giac hides the row, since Advanced adds nothing there: int1). Every suite that counts
    DOWN keys on that page lands one row higher:
    - boot1, boot2, clk1, v1imp, v1pwr, v1merge, batlog, theme2 lose cases;
    - themetest and femboytest stop, because their theme pick didn't save;
    - opt1test's `theme` sequence fails for the same reason;
    - its `nov5/q15aii#1` fails because CATALOG search for L also lists "Level  System > CG100+".
    This is the design, not a fault. On the calculator every earlier DEVICE-TODO line that counts DOWN on that page
    needs one more there (a DEVICE-TODO line says so).
  - **cqtest 394/398:** giac gives tidier or exact answers where CG100+ alone gave something else. All four are correct:
    - solve(x³ = 3x+1): 2cos(π/9), 2cos(5π/9), 2cos(7π/9) instead of decimals (x = 2cosθ gives cos 3θ = ½);
    - simplify(sin x / cos x) = tan x;
    - simplify(sin²x/(1 − cos x)) = 1 + cos x;
    - simplify(1/(√5+√2)): the same answer; the host's libgiac printed "#Primes 2" on stderr, which isn't on screen.

## C. Measures (emulator: OS 02.20 in cgemu at 45 M instructions per second; the calculator's own pace is in DEVICE-TODO.md)

| | normal build (RAM) | giac build (flash) |
|---|---|---|
| file | 1,610,356 B | 4,700,776 B (RAM limit 3,604,480 B; under CG_ROM_MIB 8) |
| .text / .rodata | 1,205,952 / 369,316 B | 4,081,228 / 583,256 B |
| static RAM (.data + .bss, gint's 512 KiB area) | 307,808 B | **494,160 B: 30 KB left** |
| startup, EXE in the Add-ins grid to HOME settled (`tests/v1giacmeasure.py`) | 290 ms | 290 ms |
| heap `_ld1` (the loader's free RAM) | | 6,159,792 B in all; CG100+ uses 1,126,416 B; after a Student giac call 1,127,644 used, peak 1,132,192 (giac's peak about 6 KB above CG100+'s own), 5.03 MB free |
| heap `_uram` | | 7,872 B used (full) |
| giac call | | 40-253 ms for the Student answers above (4 s limit, AC stops it sooner); 5.5 s for IFACTOR(2^67−1) in Advanced (no limit) |

- HANDOFF-CRIFTAL's ~3.5 MB was KhiCAS's whole RAM use. giac behind CG100+'s screens needs very little heap for these
  questions; the cost is in flash (+3.09 MB) and static RAM (+186 KB).
- **The static area is the tight one:** a future job that adds big static arrays to the giac build will hit 512 KiB.
  The fix is the README's own rule: malloc big arrays.

## D. Daily screens (top polish bar): previews in docs/shots/v1giac/

| file | what |
|---|---|
| 00-normal-vs-giac.png | HOME, startup, wake, Calculate after wake, the power-off still, the restart after Exit: normal build beside giac build (identical) |
| 01-startup-loader-giac.png, 02-startup-home-giac.png | EXE in the Add-ins grid (the OS's busy mark), then CG100+'s HOME, 290 ms after EXE |
| 03-home-giac.png | HOME |
| 04- to 10-poweroff-*.png | SHIFT AC: before, the still, the squash, the line, the dot, the 20 ms OS frame (below), off |
| 11-wake-home-giac.png, 12-wake-calculate-giac.png | ON: HOME as left; Calculate opens |
| 13-exit-ask-giac.png, 14-exit-loader-giac.png, 15-restart-one-exe-giac.png | Exit CG100+?, the grid, one EXE: HOME (item 2) |
| 16-history-kept-after-restart-giac.png | Calculate after a restart: the history saved from flash |
| 17-version-tools-licence-giac.png, 18-licence-giac.png | Version > TOOLS: OS Update, Licence; the notice (item 4) |
| 19-giac-answers-emulator.png | the reference frames of section A |

**Found, not changed (main has it too):** at the hand-over to the OS's PowerOff(0), at the end of the power-off effect,
the emulator shows the OS's empty app frame (white work area, 384×192) for about 20 ms (09-poweroff-5-...png). Sampled
every 10 ms it shows up in the normal build, a plain gint-cu build and the giac build alike, so neither giac nor flash
causes it. boot3's DEVICE-TODO line already asks for any white flash at power-off to be watched on the panel; I added a
v1giac line pointing at this frame.

## E. Licence: what shipping the giac build means, and what has to be published as source

Sayer has decided: cgos is GPL-3 from 1.0.0. What follows is what that decision requires.

**The binary is GPL-3.0-or-later as a whole.** giac's files say "GPL ... version 3 ... or any later version". Everything
else in the giac build can be combined with GPL-3:
- CG100+'s own code (cgos), the base library lib/ (LGPL-3.0, which allows GPL-3);
- uSTL (MIT), libtommath (public domain), libbf (MIT);
- gint (its README: "you may use it for any purpose, share it, modify it, and share your changes": no formal licence
  file, but nothing that conflicts);
- GCC's libsupc++/libgcc (the GCC Runtime Library Exception).

KhiCAS's own interface files (main.cc, console.cc, …, labelled "GPL 2" by Parisse) are **not** in giaccore
(`ar t libgiaccore.a`: giac's k*/y*/z* files, input_parser, libbf, sha256 and the giac_cg glue only), so the open
KhiCAS GPL-2 question in REPORT-khicas1.md doesn't touch this build.

**lib/tlb (CGDoom, GPL-2.0, "version 2" with no "or later") is not in the giac build** (item 1). That matters:
GPL-2-only code can't go into a GPL-3 program. The **normal build without giac still links lib/tlb**, so giving that
build away as GPL-3 would need CGDoom's authors to allow "or later", or lib/tlb left out (README's licence note says this).

**Source that has to be offered with every copy of the giac build (the "Corresponding Source", GPL-3 section 6):**
1. **cgos and lib/** from cg100-addins at the release commit (this branch after merge):
   - cgos/src, cgos/assets, cgos/tools, cgos/hook (the CUHOOKS.BIN payload it writes), cgos/CMakeLists.txt;
   - lib/ without lib/tlb (it isn't in the build, but publishing it doesn't hurt);
   - build.sh, tools/build-giac.sh, lib/cg100.cmake, lib/fonts and the font/asset tools.
   GPL-3 counts "the scripts used to control compilation" as source.
2. **giac's core as built:** khicas-cg100 branch v1giac (6f252bd; giaccore since 2040ca8). That means khicas/ (Parisse's
   mpnew.tgz, imported unmodified), ustl/, tommath/, giaccore/ (giac_cg.cc, giac_cg_os.c, giac_cg_glue.cc, giac_cg.h),
   the Makefile's `core` target, uSTL's config.h for SH4, and LICENSE.GPL3 and UPSTREAM.md (credits).
3. **gint-cu as linked:** branch v1giac (df52741 = Criftal's flash1-3 + item 2), with cu-build.sh.
4. **The toolchain as a build recipe:**
   - cgdoom-cg100's tools/build-toolchain.sh (GCC 16.2.0, binutils, fxSDK, fxlibc), plus the toolchain-v1giac recipe:
     the same, with gint-cu v1giac installed by cu-build.sh.
   - GCC itself is a "System Library" / general-purpose tool and needs no offer.
   - **fxlibc** (the C library, linked statically): I could not find its licence file on this machine. Check it is
     GPL-compatible before release.
5. **Installation Information (GPL-3 section 6, "User Products"):** a calculator is a consumer product, so whoever gives
   CG100+ for it must also give what's needed to install a modified CGOS.g3a. Today that means:
   - the storage-unlock jailbreak and the flash loader (cu-loader flash3's mpm.bin), as the public installer gives them;
   - the README steps: USB Flash, copy CGOS.g3a.
   Nothing is signed or locked, so publishing the steps is enough.

The cu-loader (mpm.bin) and the OS images are separate programs that start CG100+, not part of it, so CG100+'s GPL
doesn't reach them. GPL-3 doesn't change the separate question of Casio's own pictures and text that cgos copies.
v1inst's brief (2c) puts the credits and V1-RELEASE.md's source list in the installer job; this list is the input for that.

## F. What 1.0.0 needs around this (for Sayer and v1inst)

- **Only an 876 on 02.20 with the 15 MB storage unlock and the flash3 loader runs the giac build.** With today's loader
  (0.5.15) it is refused with words. The normal build is the only CG100+ for calculators that can't take the unlock
  (v1inst's "Legacy"), and it has the lib/tlb licence question above.
- The installer has to copy the giac CGOS.g3a by USB Flash, not "Update CG100+" over the cable (item 3: error 7).
- The flash3 loader is Criftal's (cu-loader flash3, 1e6949e); there is no cu-loader branch of mine.
- On the calculator, the lines in ~/dev/cg100/DEVICE-TODO.md starting "v1giac:" (14 lines):
  - the kit;
  - start time, against the normal build;
  - giac's answers and their time, and a hard one with AC;
  - Exit and one EXE, then saving from flash;
  - power off and on, and a 30-minute session;
  - the Level row's extra DOWN, Advanced;
  - Licence, the old loader refusing it, the cable update refused;
  - watching for the white power-off frame.

## G. Branches

| repo | branch (worktree) | what |
|---|---|---|
| cg100-addins | v1giac (~/dev/cg100-addins-v1giac) | this |
| gint-cu | v1giac (~/dev/gint-cu-v1giac): flash3 0ea7954 + df52741 | item 2; Criftal's flash1/flash2/flash3 fetched from his bundle as branches; main untouched |
| khicas-cg100 | v1giac (~/dev/khicas-cg100-v1giac), 6f252bd | the giac core built for this (no change in this run) |
| casio-cg100 | v1giac (~/dev/casio-cg100-v1giac): e89c3b9 (Criftal's --file), b14bcfb | cgemu peek= and the warm-start wait |
| cu-loader | none (flash3 used as Criftal left it, ~/dev/cu-loader-flash3) | |

Also: ~/dev/cg100/toolchain-v1giac (the toolchain with gint-cu v1giac) and ~/dev/cg100/v1giac (cgemu binary, the flash
image with the storage-unlock OS, save-states: PRIVATE, Casio's OS bytes). Criftal's KhiCAS-full-flash.g3a (reference) wasn't
needed. Next to it in the handoff folder there is a KhiCAS-full-flash.g3a.infected-bak from 01:46 that I didn't make or use.

## H. The rules (trial)

No rule made things worse here. One observation: "No new menus, commands or words in Student because of giac" and the
Level row. A giac build shows Level (the tube setting itself) with "Advanced adds: giac commands" in Student, which a
build without giac hides. That is the one setting NORTH-STAR says picks the tube, so it reads as right. It just means
the giac build's System > CG100+ is one row longer than the screens the suites pin.
