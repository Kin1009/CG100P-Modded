# v1pwr: power-off for 1.0.0

Branch `v1pwr` (worktree ~/dev/cg100-addins-v1pwr), from main, with **v1imp merged in first** (19de7084: Criftal's
combo9, giac1, int1 and the Power-off Effect label are not on main yet, and this job builds on boot3's power-off and
v1imp's row). Nothing was flashed, copied to a calculator, pushed, published or released; GitHub, Discord and the Pi
were not touched; nothing from exam-private / Exam Mode exits was built, merged or used (the installer branches that
carry make-storage-patch.py also carry Exam Mode unlock code, so that script was not run: see 2.6). The Exam Mode
refusal in CG100+ is untouched. Inbox ~/dev/cg100/inbox-v1pwr.md did not exist at any check (start, before each major
step, before finishing): no notes acted on.

## Result
- `cd cgos && tests/run.sh`: **ALL AT BASELINE** (94 suites, final tree, 17 Dec 00:12). New: **v1pwrtest 46 of 46** (run.sh,
  baseline.txt). Nothing went down. puttest, batlogtest and one gint1test check need CGOS.g3a: they were short on the
  first run of the merged branch (no g3a yet) and are at baseline with the build below.
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, CGOS.g3a
  **1,609,012 B** (v1imp 1,586,756 B: +21 KB is the hook's payload, which CG100+ carries to write it to storage).
- cu-loader `tests/run-all.sh` on branch v1pwr: **8 of 8 PASS** (new step 8, hooks: 62 runs). The two patched images
  are byte-reproducible (built twice, same sha256).

## Branches
| repo | branch, worktree | from | commits |
|---|---|---|---|
| cg100-addins | v1pwr, ~/dev/cg100-addins-v1pwr | main + merge of v1imp (19de7084) | 53835e59, 03685bf4, this report |
| cu-loader | v1pwr, ~/dev/cu-loader-v1pwr | flash3 (1e6949e; flash3 is 6 commits past cu-loader main and is what the calculator's image was built from) | 061a400, d8cd811, 70a69d9, 536304e |

cu-loader-v1pwr has a `testdata` symlink to ~/dev/cu-loader/testdata, untracked, as flash3's worktree has.

## 1. SHIFT AC from CG100+ is the OS's own power-off
**What was wrong.** Nothing in behaviour: since pwr1 CG100+ hands its off to the OS's PowerOff (lib/power.c, a world
switch, the routine found by its bytes). What was missing was the proof the brief asks for: which routine the OS's
own SHIFT AC runs, and that CG100+'s call of it (r4 = 0, no message: CG100+ showed its own picture) is the same off
as the OS's (r4 = 1).

**What was proved, and how** (OS 02.20, the image's own bytes):
- The OS's SHIFT AC: GetKey loads PowerOff (0x80306F50) with the one mov.l at 0x8022D2CE (literal 0x8022D444) and
  calls it with `mov #1,r4`; Auto Power Off the same from the key loop (0x8029C5EE / 0x8029C7F0). cu-loader
  make-os.py proves each (the word holds PowerOff, exactly one mov.l loads it, jsr of that register with r4 = 1),
  and check-hooks.py steps the OS's own instructions from those mov.l's in sh4.py. 02.00: 0x801D27E6 / 0x801D295C,
  0x8023892A / 0x80238B2C, PowerOff 0x802A2428.
- CG100+ calls that same routine: lib/power.c finds it by FNV-1a of its 0x4D0 bytes (0x4DA0310D), as before.
- **PowerOff(0) and PowerOff(1) are the same off** (v1pwrtest.py, section off): PowerOff run in sh4.py with every
  routine it calls stood in (each returns 0; the calls are recorded in order). Both reach the same sleep step,
  0x80306C64 (the RTC's periodic interrupt, STBCR, `sleep`, until ON), with **the same 16 calls in the same order** from where the two paths
  join (0xA00204EA). Before the join they differ only as the code reads: PowerOff(1) shows its message (0x8030753E)
  and then 0x8029C648; PowerOff(0) instead calls 0x800747B8, 0x8007C492 and 0x801102A6(4) and copies the backlight's
  applied level to the user's (lib/power.c sets applied = user first, so nothing changes). PowerOff(0) is also the
  OS's own off for dead batteries (0x8029CD0C).
- Not provable on the host: the current drawn while off. A DEVICE-TODO line compares a night off both ways.

## 2. The OS hook: CG100+'s power-off outside CG100+
**What was wrong.** Switched off outside CG100+ (any Casio app, HOME, another add-in), the calculator showed Casio's
white off box, not CG100+'s picture (Sayer, 15 Dec: a hook in our OS image, so users reflash once for 1.0.0).

**What changed.**
- cu-loader `src/blob/hooks.S` (new, 960 bytes per version), placed by `tools/make-os.py` at 0xB01000, after the
  TOOLS blob's area; `build.sh` assembles it per OS version from one table of addresses.
- The two literal words that hold PowerOff for its PowerOff(1) calls (SHIFT AC in GetKey, Auto Power Off) point at
  the hook's two entries. **No instruction of the OS changes**: only those two words, the hook area, the TOOLS hook
  and blob, and the checksum (make-os.py refuses anything else; check-os.py checks it independently).
- The hook runs a **payload from storage**, `\\fls0\CUHOOKS.BIN`, which CG100+ writes. So the picture itself lives in
  CG100+, and a later CG100+ can change it with no reflash.

### 2.1 The hook table (layout 1), built so more hooks need no layout change
At 0xB01000 (read through 0xA0B01000 or 0x80B01000), fixed for good:

    +0   'CUHK'
    +4   u16 layout (1), u16 slots (16)
    +8   u32 OS tag (0x0220 / 0x0200)
    +12  u32 offset of the hook file's name (UTF-16) from the table
    +16  16 slots x 16 bytes: u16 id (0xFFFF: free), u16 flags,
         u32 site (the patched literal word), u32 stock (its stock value), u32 entry (its value now)

- Ids name hooks: **1 = power-off** (flags bit 0: Auto Power Off, else SHIFT AC). Slots 0 and 1 are used, 2-15 are
  erased flash. A later image adds a hook by taking free slots (and putting its code after this code, inside
  0xB01000-0xB01FFF), never by moving anything: an add-in that knows layout 1 finds the table by magic, layout and OS
  tag and its hook by id, on any later image.
- The **file** is multi-entry from the start, so later hooks share it:
  `'CUHF', u16 layout 1, u16 n (1..8), 8 bytes 0`, then n entries of 32 bytes
  `u16 id, u16 flags, u32 offset, u32 size, u32 link, u32 entry, u32 FNV-1a of the size bytes, 8 bytes 0`.
  A hook takes the first entry with its id.
- The **context** a payload is called with is versioned: `u32 size (32), u16 abi (1), u16 id, u32 flags, u32 OS
  tag, u32 r4, u32 area start, u32 area end, u32 payload size`; a payload checks size/abi/id and refuses others.
- Rules every hook keeps (make-os.py proves them per site): the site is a literal word holding a proven routine,
  loaded by exactly one mov.l, called by jsr of that register (with r4 = 1 for power-off). Not hooked on purpose:
  HOME's start-up PowerOff(1) (after the storage check), the modal loops' PowerOff(1) (0x801E2A14, 0x801F6AC0),
  every PowerOff(0) (the dead-battery off) and the syscall wrapper.
  cu-loader NOTES.md, "OS hooks (v1pwr)", has all of this.

### 2.2 What the power-off hook does
Every way to the stock off leaves the OS's call exactly as it was (every register, pr): r4 != 1; **a cable in**
(port 0xA4050162 bit 1: with USB or a charger no file is opened at all); **Exam Mode** (the OS's own IsExamMode);
no file; any check failing (magic, layout, n, a short read, no power-off entry, link not 0x8C000000, size 0 or over
0x28800, entry outside or odd, the sum).

Otherwise it takes **the scratch the OS's own off message takes at that moment** (0x8030753E: SPU init(1), a
0x23800-byte SPU block, the VRAM's 0x28800 bytes kept in that block + XRAM 0xE5007000 + YRAM 0xE5017000 + ILRAM
0xE5200000; the stock message overwrites all four and never powers the SPU down), reads the payload into the
VRAM's memory, **closes the file**, **masks every interrupt** (SR.IMASK 15: no OS timer may draw into the VRAM under
the payload's code), checks the sum, drops the instruction cache, purges the operand cache, calls the payload through
P1. Then SR back, cache purged, **the VRAM put back byte for byte**, and r0 = 0: PowerOff(0) (applied backlight =
user's first), anything else: PowerOff(1). On ON the OS puts its VRAM on the panel as it always does.

### 2.3 How it was checked
- cu-loader `tests/check-hooks.py` (run-all.sh step 8; both images in sh4.py, the OS's routines stood in):
  table and sites (2 per version); **36 ways to the stock off** (r4 0 and 2, cable, Exam Mode, no file, 12 kinds of
  bad file, a short payload read): PowerOff with the r4 given, r8-r15, pr and SR as called, VRAM as it was, nothing
  left open, no write outside the message's scratch / the stack / the backlight byte; **20 hooked offs** (both sites,
  actions 0/1/7, user levels 0/3/5): payload at 0x8C000000, context right, IMASK 15 during it, VRAM back, PowerOff(0)
  or (1), the applied level; a real SH-4 payload; **4 OS call sites** stepped into the hook with r4 = 1. 62 runs.
- `tests/check-os.py`: the allowed places now include the hook area and the two words (each held PowerOff in stock,
  points into the hooks now).
- Byte-reproducible: build.sh twice, the same sha256 for both images.
- Stock behaviour with no file: the 36 runs above; CG100+ writes the file only when the image's table says so (2.5).

### 2.4 The storage unlock patch
Its patch places (0x3AEF02.., 0x3AF0A8, 0x3AF2CE, 0x2E2D9A, 0x2E2CB4, 0x2E2D80, 0x73954C, 0x7397B6, 0x739612,
0x4E5708, 0x2D9698-0x2D96A0, 0x732A64/6A, 0x732BCE, 0x020114, 0xB00300-0xB00317) do not meet the hook's
(0xB01000-0xB013BF, 0x22D444, 0x29C7F0 on 02.20). Checked from the offsets only: the script lives on installer
branches that carry Exam Mode unlock code, which this job must not use. A DEVICE-TODO line covers the combination.

## 3. The power-off picture outside CG100+ (top polish bar)
**What changed.**
- `cgos/src/boot.c`: three row hooks (BOOT_ROW, BOOT_ROW_DONE, BOOT_ROWS) and off_begin / off_frame split into
  per-row pieces (off_boxes, off_still_row, off_tables, off_row). In CG100+ the hooks are nothing: **its frames are
  byte-identical** (boot1test 63, boot2test 72 unchanged; v1pwrtest compares every frame).
- `cgos/hook/` (new): `offhook.c` builds boot.c with BOOT_HOOK as the payload. There is no room for a frame (the
  area is 162 KB; a panel frame is 173 KB), so **every row goes to the panel as it is drawn**: the still while
  boot_still draws it (the boxes' pixels taken as it goes), then each frame's changed rows. The panel is driven by
  the CPU with gint's protocol for both panels (new: 0x2a/0x2b/0x2c; old R61524: HSTART..VEND, put back after).
  Frames are timed by the RTC's 128 Hz counter (the OS's timers are masked), one every 16 ms as in CG100+, a late
  one skipped as CG100+ skips it. Mode word: 1 the picture, 0 black at once (Power-off Effect Off).
  `hook/build.sh` -> `src/offhook_bin.c` (21,036 B code and data; 58,976 B with bss; + 99,112 B of tables =
  7,768 B to spare in the area).
- Found by running the real binary: the renderer writes pixel pairs, and the row buffer was only 2-byte aligned
  (an address error on the calculator); now 32-byte aligned.

**How it was checked** (v1pwrtest.py):
- On the host, the payload against CG100+'s own renderer: the still and **all 61 frames identical, every pixel**,
  on time; with a slow panel (120 us a row) 57 frames drawn, each identical to CG100+'s at its moment; Off: one
  black panel; the memory budget.
- **The real thing in cu-loader's interpreter**: the hooked 02.20 image's SHIFT AC entry, the CUHOOKS.BIN CG100+
  writes, the payload's own SH-4 code on an emulated panel and RTC, new panel and old panel: every panel it leaves
  between frames is one of CG100+'s frames (the still first, in time order, black last), PowerOff(0), the OS's VRAM,
  window registers and SR as they were, and **every instruction run was the hook's or the payload's** (tens of millions of
  instructions a run).
- hook/build.sh twice gives the same bytes and src/offhook_bin.c is what it gives from the sources now; the payload
  has no trapa, FPU, sleep or VBR.

**Known difference from inside CG100+:** CG100+ draws the still off-screen and sends it at once (a cut); outside
CG100+ it is drawn onto the panel top to bottom while it is rendered, an estimated 30 ms (no room for a frame). A
DEVICE-TODO line asks whether it reads as a cut. If not, the next step is a frame in the SPU's second RAM bank
(from 0xFE300000, which the OS's SPU init clears and the message's block does not take; how much of it is
free at that moment is to be checked), not done here because it can only be
checked on the calculator.

**Previews** (shots/v1pwr/, from the payload's own panel, every frame):
- `off-00-000ms.png` .. `off-60-952ms.png`: the 61 frames: the still (0-288 ms), the squash (304-432), the line
  (448-480), the line shrinking (496-624), the dot and its fade (640-944), black (952);
- `off-sheet.png`: all 61 on one sheet;
- `setting-1-row-cg100.png`, `setting-2-list.png`, `setting-3-row-casio.png`, `setting-4-row-off.png`,
  `setting-5-row-dark.png`: the setting (section 4), Light and Dark.

## 4. Power-off Effect: CG100+, Casio, Off (TODO.md, Sayer 15 Dec 22:15)
**What was wrong.** The setting was a toggle (On: CG100+'s picture, Off: instant black); Sayer asked for a third
choice, "Casio's own white off screen ... Hand over to the OS's own off screen, not a redrawn copy" (v1small left it).

**What changed.**
- System > CG100+ > Power-off Effect is a list: OK opens "Power-off Effect:" with **CG100+, Casio, Off** (1, 2, 3).
  Values in CG100P.CFG keep their meaning (0 Off, 1 CG100+, 2 Casio), so every saved file loads as before.
- Its choice shows on the row where a toggle's switch is, without a chevron: after "Power-off Effect" (to x 296) a
  value and a chevron have 4 letters' room; "Off" fits the maths font, "CG100+" and "Casio" are in the menu font, as
  long theme names are (v1imptest's fit checks pass in every state).
- **Casio**: SHIFT AC and Auto Power Off in CG100+ call PowerOff(1), the OS's own message over a copy of the screen
  (as with the extras off), no picture. keywait.c: `own = !os_off_casio() && !off_quiet`; dead batteries unchanged.
- `src/oshook.c` (new): `\\fls0\CUHOOKS.BIN` follows the setting, **only when the OS image has the hook table**
  (CUHK, layout 1, this OS version, a power-off slot): CG100+ -> the payload in mode 1, Off -> mode 0, Casio or the
  extras off -> no file. It is written or deleted only when it differs (header, size, sum and mode compared: no
  flash write at a normal start), the cable link paused around it as for CUSTART.BIN. At start (main.c, after the
  loader's start flag) and when the setting changes. The simulator has the hook with SIM_OSHOOK=1.

**How it was checked** (v1pwrtest.py, simulator): the row says CG100+ for a fresh CG100+; the list's title and three
names; 2 -> Casio on the row and slot 2 in CG100P.CFG; 3 -> Off; Casio: SHIFT AC is os-message, os-off, os-wake with
PowerOff(1) over the screen and no picture; Auto Power Off the same; CG100+ still plays the picture. The file: none
without the hook; written at start (mode 1, the exact bytes); its bytes pass the stub's rules; not rewritten at the
next start; Off -> mode 0; Casio -> deleted, nothing at the next start; CG100+ again -> mode 1; extras off -> deleted.

## Tests
- New **v1pwrtest.py** (46 checks; run.sh and baseline.txt): hook (10), build (4), setting (8), file (8), os (8),
  off (2), src (5); `--previews` writes shots/v1pwr.
- boot2test: OK on the row now opens the list: its Off / On-again steps pick 3 / 1; its keywait.c string follows.
  Same 72 checks. bat2test: its keywait.c string follows (155). opt1test: System > CG100+'s two screens in its
  theme sequence re-hashed (the row shows its value; the other 10 screens of that sequence and every other
  sequence unchanged).
- set2test.py (not in run.sh) gives 305 of 345 both on the merge (19de7084) and now, the same checks failing (its
  route assumes the Level row, hidden since int1): left as found.
- cu-loader: check-hooks.py (new, run-all step 8), check-os.py (allowed places), sh4.py (io registers, extra
  memory, stc/ldc sr, div1, rotcl/rotcr: what the payload and PowerOff need).

## DEVICE-TODO (~/dev/cg100/DEVICE-TODO.md, 11 lines "v1pwr: ...")
The hooked image boots and TOOLS works (also with the storage patch); no file = stock off box; the CRT close from
Calculate, Graph&Table and HOME with the screen back at ON; whether the still reads as a cut; Auto Power Off outside
CG100+; Off and Casio outside; cable in and Exam Mode = stock; wake (backlight level, battery icon, a second cycle);
a night off with the picture vs with Casio (battery / current); 02.00; another add-in's GetKey.

## Notes
- Deleting CG100+ leaves CUHOOKS.BIN, and the picture keeps playing outside it: pick Casio first, or delete the file.
  Reflashing a stock image ignores the file.
- The hook only ever replaces PowerOff(1)'s message: the sleep, the wake and everything after are the OS's.
- TODO.md's 15 Dec 22:15 item is marked done (pointing here).
