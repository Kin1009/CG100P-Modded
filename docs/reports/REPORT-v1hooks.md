# v1hooks: more OS hooks for 1.0.0

Branch `v1hooks` (worktree ~/dev/cg100-addins-v1hooks), from main 84812f65 (v1merge: v1imp + v1small + v1pwr).
cu-loader branch `v1hooks` (worktree ~/dev/cu-loader-v1hooks), from v1pwr 536304e. Sayer, 17 Dec: "other OS hooks
other than power-off; as many that are useful". Users reflash once for 1.0.0, so every hook worth having must be in
this image.

## 1. Candidates (written before building)

Every address is OS 02.20 (02.00 is found the same way when a hook is built). "Site" is the literal word a hook would
change (layout 1: only literal words change, never an instruction). Found by disassembling the stock image
(sh-elf-objdump, cu-loader testdata) and cross-referencing every `mov.l @(disp,pc)` and `bsr`; where it says
"emulator", the hooked image was booted in cgemu (Casio's boot code + OS 02.20 from Sayer's dump, the hook area and
words put in, the OS checksum kept right; private, in /tmp, never committed).

| # | candidate | OS routine (02.20) | what users get | risk | cost | decision |
|---|---|---|---|---|---|---|
| A | **Start in CG100+ at power-on** (the startup screen) | The OS start-up, 0x803A3F18: system start 0x803A4988 (storage check etc.), then one call `0x803A5840(r4)` through the literal **0x803A400C** (loaded once, at 0x803A3F70), then the endless app loop (`bsr 0x803A433C`, HOME). This runs once per OS start: a battery change, a reset, and **the restart after about an hour off** (pwr1's deep branch), i.e. every morning. | CG100+ already has System > CG100+ > Start in CG100+ and writes \\fls0\CUSTART.BIN, but **nothing reads it**: boot1 left the loader side as a plan (cu-loader boot1, PLAN-boot1.md). A student who set it On still gets Casio's HOME every morning. With the hook, an OS start ends in CG100+ (its boot picture, tag 0x20), as the setting says. | Low-medium: runs at every OS start. The hook calls the stock routine first, then only posts one key event (the OS's own poster, 0x8022D5E6, as GetKey uses it) when CUHOOKS.BIN has the entry and it is not Exam Mode; HOME's own key loop then hands it to the proven TOOLS blob, in HOME's own context. Emulator: posting from there reaches HOME's dispatcher (0x803A468C) and starts mpm.bin once. | Medium: hook + blob code for the event + loader power-on mode (mpm.bin, installed by the installer: no reflash needed for it) + CG100+ file entry. | **Build** |
| B | **Power-off in the two modal loops** v1pwr left stock | 0x801E2902 (literal 0x801E2A14) in 0x801E282A, the storage "Optimization was stopped" dialog (Continue / Initialize); 0x801F692C (literal 0x801F6AC0) in 0x801F64D0, a second two-choice storage dialog. Both `jsr PowerOff` with r4 = 1. | The same CRT close in two rare storage-repair dialogs. | The hook reads a file from storage while the OS is in a storage-repair dialog. | Tiny (two slots, same stub). | **Not built**: rare screens, and reading storage there is the one place it could hurt. Stock off is right for them. |
| C | **Low-battery warning off** (Sayer 15 Dec 22:16) | BatteryCheck 0x802B5562: on low (17) or dead (18) batteries it shows the dialog 0x802B5198 ("Warning / Low Batteries! / Please Replace", 3 s) through the literal **0x802B56EC** (loaded once, 0x802B55AA) and then **refuses** the action unless on external power (0x8029434C). Its callers guard the data link, System > Reset and storage actions (bat2). The OS has no other low-battery warning. | Turning the OS's dialog off cannot be done safely: skipping only the dialog leaves the refusal silent (a save or a link just does nothing); skipping the check lets storage be written on low batteries, which is what the refusal protects. CG100+'s own warning (shown once when the batteries first read low, with the extras on) is the one Sayer sees daily; that one gets the setting. | OS side: storage corruption or silent failures. | CG100+ side: small. | **Build the CG100+ setting** (Low Battery Warning On/Off). **OS dialog not hooked.** The dead-battery power-off (key loop, PowerOff(0), 0x8029CC1C) is untouched. |
| D | Battery icon in the OS's status bar (CG100+'s reading) | BatteryIcon 0x80396DA8 calls UpdateBatteryState (0x8029CC2C) through the literal 0x80396EC4 (loaded once, 0x80396DAC). | Nothing new: CG100+'s icon (bat2) **is** the OS's own reading (UpdateBatteryState, the same thresholds and kept state); the OS's bar already shows it. A smoothed reading ("jumps back up after a rest") is not built in CG100+ either (v1small: waits for Sayer's call after a same-minute comparison). | A per-draw hook needs resident code (no file read per draw); the reading is also the input of the OS's own protections (C, dead-battery off). | Medium. | **Not built** (nothing to bring over yet). The site is noted here for when Sayer decides. |
| E | USB connect / "Receiving" screens' look | "Select Connection Mode" (string 0x801A687E, message table), "Data Receiving..." 0x80488290 (4 users, 0x801BDACC..0x801BE224). | A CG100+-styled link screen. | Casio screens keep Casio's look (North Star rule 5); USB code paths are where the storage unlock's hardest bugs were. | Medium. | **Not built.** |
| F | Screenshot key chord | The OS already has one: SHIFT ×10 (GetKey's chord routine 0x8022D220, modifier 2 or 4 with key 12: 0x8007E28A, 0x802EE50C), saving to storage (System > Capture Format). CG100+ copies it (capture.c). | Nothing new. | - | - | **Not needed.** |
| G | Auto Power Off timing | The OS keeps it as a u32 in half-seconds at 0xFD8017BC (1200 or 7200; 44 readers), set by its Power Properties (0x803A02E4); CG100+ reads and writes the same word (keywait.c). | More choices than 10 / 60 min. | No hook needed to set another value, but Casio's own Power Properties screen would then show a value it does not have (rule 5), and nothing in the OS was proven to accept other values. | Small. | **Not built.** |
| H | A launch key that opens CG100+ from anywhere | No single call site: GetKey's chord routine 0x8022D220 tests fixed (modifier, key) pairs with branches (SHIFT AC, the ×10 pair); a new chord needs a new branch (an instruction change) or GetKey itself hooked (every key of every app through our code). The startup hook's machinery (A) could carry it later: an event posted to HOME starts CG100+ in HOME's own context. | One chord to CG100+ from any app. | High (GetKey runs every key everywhere). | High. | **Not built**: needs Sayer's pick of the chord and a GetKey hook of its own. Today: HOME, TOOLS, EXE on CG100+. |
| I | The OS's HOME in CG100+'s theme | HOME draws through the OS's own routines and puts the VRAM on the panel (0x8007B4DE); a recolour needs code that runs on every HOME frame, resident in RAM. | HOME in the student's theme. | High: every frame, resident code, RAM that the OS may use. | High. | **Not built.** |
| J | HOME's start-up PowerOff(1) (0x803A4A12, after the storage check), the dead-battery PowerOff(0) | as v1pwr | - | storage and battery protection paths | - | **Left stock** (as v1pwr). |
| K | Anything in Exam Mode, its LED, log or exit | - | - | - | - | **Skipped outright.** Every hook built here checks IsExamMode and is stock there. |

So this job builds **A** (the hook) and **C**'s CG100+ setting, in layout 1 with no layout change: A takes slot 2
(id 2), its switch is an entry in CUHOOKS.BIN written by CG100+ exactly as power-off's.

Two changes from the plan while building: the setting is called **Battery Warning**, not "Low Battery Warning" (19
letters run into the switch: a switch row fits 18, v1imp's rule), and A's key is its own event code (0x75F7), not
TOOLS: the first emulator try posted TOOLS, and the OS's start-up longjmp came back through the routine a second time,
so the loader got a second TOOLS and left at once.

## 2. A: Start in CG100+ at a cold start (the start hook, table id 2)

**What was wrong.** System > CG100+ > Start in CG100+ wrote \\fls0\CUSTART.BIN (boot1), but nothing opened CG100+ at
power-on: the loader only runs when TOOLS is pressed on HOME, and it never read the file. A student who set it On got
Casio's HOME every morning and had to press TOOLS, EXE.

**What changed.**

cu-loader, branch v1hooks (commit 8255bcf, NOTES.md "Start hook"):

- src/blob/hooks.S `start_hook`, slot 2 of the layout-1 table (id 2, flags 0, site 0x803A400C on 02.20 /
  0x8033F038 on 02.00). It calls the OS's start routine first, exactly as the OS called it, and keeps its r0. Then
  it does nothing more unless all of these hold: setjmp value 0 and start byte 0 (a real power-on, not the
  start-up's own error recovery and not HOME from an app), no cable, not Exam Mode, and a good CUHOOKS.BIN that
  has an entry with id 2. Then it posts one key, 0x75F7, through the OS's own poster (0x8022D5E6, as GetKey uses
  it) and returns. HOME's own key loop then hands it to the TOOLS blob in HOME's own context.
- src/blob/blob.S: 0x75F7 goes the TOOLS way (the same Exam Mode check, the same mpm.bin load) but calls the loader
  with r4 = 'CUPW'. TOOLS still passes 0.
- src/poweron.c (new) and src/calc/os_calc.c, start.S: with 'CUPW' the loader runs its power-on mode instead of the
  menu. CUSTART.BIN must be exactly 32 bytes, "CUSTART1", then a non-empty NUL-terminated, NUL-padded add-in name
  that is in the add-in list (any case). The screen is filled black and that add-in is launched with tag 0x20 = 1
  (the tag CG100+'s cg_power_on_start() already reads: black, then HOME). Anything wrong means nothing is drawn and
  you get Casio's HOME. Leaving CG100+ goes back to Casio's HOME.
- tools/make-os.py proves the new site before writing an image. It checks the routine and the poster by FNV-1a,
  checks the word's loads at exactly the listed pcs, each followed by a jsr with `mov.b r7,@r1` in its delay slot,
  and checks the poster's target. On 02.00 the start-up's error recovery loads the same word with byte 1; the hook
  does nothing for it.

CG100+ (this branch):

- oshook.c: CUHOOKS.BIN now also has an entry with id 2 when Start in CG100+ is On (with the extras) and the image's
  table has id 2. With both wanted it holds id 1 then id 2, and the payload moves to 16 + 32 × 2 = 80. With
  Power-off Effect Casio and Start On it holds only id 2 (48 bytes). With both off there is no file. A v1pwr image
  (no id 2 in its table) still gets exactly v1pwr's file. `oshook_present()` now returns which ids the table has
  (the simulator's SIM_OSHOOK is that mask: 1 = v1pwr image, 3 = v1hooks image).
- sysapp.c: the Start in CG100+ switch now syncs CUSTART.BIN and then CUHOOKS.BIN.

**Off = stock.** With no file, a file without id 2, a bad file, a cable, Exam Mode, or any non-power-on entry, the hook
has called the OS's routine as the OS would and returns its r0. Nothing else is read or written apart from the file
check (and not even that for the cheap refusals). check-hooks.py proves this for every one of those cases on both images.

**How it was checked.**

- cu-loader `tests/run-all.sh`: **8/8 PASS** (1 build, 2 nav 32, 3 screens 15/15, 4 make-os both versions + refusal,
  5 static, 6 launch, 7 exam, 8 hooks: "2 tables; 36 ways to the stock off; 20 hooked offs; 30 start runs; 7 OS call
  sites; 95 runs, all as expected").
  - check-hooks.py: 15 start cases per image in tests/sh4.py. They cover a post for id 2, for [1, 2], and for id 2
    as the last of 8, and nothing for longjmp 1/2, byte 1, cable, Exam Mode, no file, bad magic, layout 2, n 0,
    n 9, a short file, or no id 2. Each run checks the routine called once with r4-r7 as given and before anything
    else, its r0 returned, r8-r15 kept, files closed, and writes only on the stack. The OS's own call sites are
    stepped too: 02.20 0x803A3F70 with byte 0; 02.00 0x8033EF7C with byte 0 and 0x8033EFA8 with byte 1.
  - check-os.py: the blob's 0x75F7 test sits beside TOOLS, and the Exam Mode check still guards both.
  - host/launch.c: 11 CUSTART.BIN cases in power-on mode. A good file, the name in another case, and another add-in
    each launch that add-in once, with tag 0x20 = 1, on an all-black screen. 31 or 33 bytes, bad magic, an unknown
    name, an empty name, no NUL, junk after the NUL, or a folder character start nothing and draw nothing. Also
    covered: no file, an add-in run from flash (tag in its list), the menu afterwards (no tag), and Exam Mode
    (nothing).
- **Byte-reproducible**: two cu-loader builds gave the same sha256 for all 7 outputs (both OS images, blobs, hooks,
  mpm.bin).
- v1hookstest.py sections 3-4. CG100+'s own CUHOOKS.BIN for each combination of the two settings, on a v1hooks
  image, a v1pwr image, a stock image and with the extras off. A file that is already right is not written again.
  Then the files CG100+ wrote are read by the real 02.20 and 02.00 images' hook code in sh4.py: the start hook
  posts for both files with id 2 and not for the id-1-only file or HOME-from-an-app. The power-off hook still
  calls CG100+'s payload (mode 1) from the two-entry file, then PowerOff(0) with everything put back. For the
  id-2-only file it does the OS's own PowerOff(1).
- Emulator (cgemu: Casio's boot code and OS 02.20 from Sayer's dump, the built image's hook area, blob and three
  words put in, checksum kept right; private, /tmp only, never committed):
  - No CUHOOKS.BIN: stock start, no post, no loader.
  - With this branch's mpm.bin, CGOS.g3a, CUSTART.BIN and CG100+'s two-entry CUHOOKS.BIN: one post, HOME's
    dispatcher gets r5 = 0x75F7, the loader runs once, CG100+'s HOME.
  - A file with only an unknown id (9): stock, and TOOLS opens the Add-ins menu.
  - A bad CUSTART.BIN: the loader runs once, draws nothing and returns, and Casio's HOME is intact (EXE opens
    Calculate; HOME from an app posts nothing; TOOLS opens the menu).

**What users see** (cgemu, panel captured every 10 ms; docs/shots/v1hooks/start-sequence.png): Casio's white start-up
(0-2.13 s, unchanged), Casio's HOME for one frame (about 20-30 ms; it was about 300 ms until the loader filled the
screen black before loading CG100+), black for 0.3 s while CG100+ loads, then CG100+'s HOME at 2.46 s. The HOME flash
cannot be removed from the hook side: HOME draws once before its key loop takes the posted key. Whether it shows on
the real panel is a DEVICE-TODO line.

**For whoever merges.** The power-on mode is in the v1hooks loader only. An mpm.bin without it (the shipped 0.5.15
loader, or flash3's giac kit loader) shows its menu at a cold start when CG100+ has written id 2. It does no harm, but
the 1.0.0 mpm.bin must carry poweron.c (the installer installs mpm.bin; no reflash is needed for it).

## 3. C: Battery Warning (System > CG100+)

**What was wrong.** CG100+'s own "Low Batteries! / Please Replace" box (bat2: shown once when the batteries first read
low, with the extras on) could not be turned off. Sayer asked for the low-battery warning to be switchable (15 Dec). The
OS's own BatteryCheck dialog is not hooked (section 1, C).

**What changed.**

- settings.h/.c: SI_BATTWARN, appended last (On by default; a CG100P.CFG from before it loads as On).
- sysapp.c: a switch row "Battery Warning" under Power, after Start in CG100+.
- settings search: "battery", "low battery", "warning" and the other keys listed.
- batt.c: it warns only when the setting is On. The battery icon, the dead-battery off (PowerOff(0) after the save) and
  batt_check()'s refusals are unchanged.

**How it was checked.** v1hookstest.py sections 1-2:

- The row is in its place and lit by TAN UP OK + 5 DOWN.
- It is hidden with the extras off.
- It is On fresh and for an old CFG; OK flips it and it is saved in the last slot.
- Search finds it (row 2 for "battery", row 1 for "warning"), and EXE opens the same page as the route.
- On: the warning appears and is held 3 s.
- Off: no box and no hold at 10, 20, 30 or 40 s, and the screen is the same as with good batteries.
- Off: a dead battery still powers off.

## 4. Suites, build, previews

- `cd cgos && tests/run.sh`: **ALL AT BASELINE**, 97 suites. New in run.sh and baseline.txt: **v1hookstest 47 of 47**.
- Two suites needed updates because of the new row, each proven against main's sim (main 84812f65, built in a
  throwaway worktree; TEXTLOG and pixel diffs per key):
  - opt1test: 3 recorded screens of 382 changed, now 382 of 382. In the "theme" run the CG100+ page's scrollbar
    thumb changed (18 px, x 380-382), with the same text. In nov4/q10bii#2 the catalog scrollbar for "te" and
    "ter" changed (3 and 6 px, x 349-351). In nov5/q15aii#0 "low" now also lists "Battery Warning  System > CG100+"
    (one row, y 173-188). Nothing else in any of the three changed. opt1_screens.txt was re-recorded with
    `--update`, and the diff is only those 3 lines.
  - v1imptest: "scrolled to the end" now needs 9 DOWN (11 in Advanced), because 8 no longer reached Exact ln and e.
    Now 59 of 59.
- Calculator build (`PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`): **0 errors**, CGOS.g3a
  1,610,504 bytes (sha256 05285f6c…). The warnings are the old ones (cas_cmd, statmath.h and others), none in changed
  files.
- With SIM_VANILLA=1 (the extras off) nothing new shows: the row is hidden, no file is written, and no warning
  (v1hookstest checks each).

Previews (daily-seen screens), docs/shots/v1hooks/:

| file | what |
|---|---|
| start-sequence.png | the cold start with Start in CG100+ On (cgemu, this build): the four stages side by side |
| start-1-casio-startup-2030ms.png | Casio's start-up (unchanged) |
| start-2-casio-home-2130ms.png | the one frame of Casio's HOME before the loader blacks the screen |
| start-3-black-2160ms.png | black while CG100+ loads |
| start-4-cg100plus-home-2460ms.png | CG100+'s HOME, 2.46 s after power |
| settings-battery-warning-light.png, -dark.png | System > CG100+ with Battery Warning lit (sim, 2×) |

## 5. Real-calculator checks

10 lines "v1hooks: …" in ~/dev/cg100/DEVICE-TODO.md:

- the stock start without id 2
- the cold start with Start On, and how visible the HOME flash is
- a short off / HOME from an app does not reopen CG100+
- leaving CG100+, and TOOLS still working
- cable in
- Exam Mode (never from the rig)
- the old loader with the new image
- the Casio + Start combination
- 02.00
- Battery Warning On/Off

## 6. Branches (nothing pushed, flashed, copied or published)

| repo | branch | from | commits |
|---|---|---|---|
| cg100-addins | v1hooks (~/dev/cg100-addins-v1hooks) | main 84812f65 | the candidates list (2670a9a0), the build (this commit) |
| cu-loader | v1hooks (~/dev/cu-loader-v1hooks) | v1pwr 536304e | 8255bcf (start hook, blob 0x75F7, loader power-on mode, make-os.py proofs, tests, NOTES.md) |

The emulator flashes and driver stay in /tmp (mode 700) and hold Casio's bytes. None of it is in any repo.

## 7. Inbox

~/dev/cg100/inbox-v1hooks.md did not exist at the start, before building, or before finishing. No notes acted on.

## 8. North Star

Rule 5: no Casio screen changes. With the extras off CG100+ writes no hook file and shows no new row. With no file, or
in Exam Mode, the OS starts exactly as stock. The posted key reaches HOME's own dispatcher like a key press. Rule 8:
a cold start with Start in CG100+ On now needs no keys, and the warning a student found noisy can be switched off.
