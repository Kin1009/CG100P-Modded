# REPORT v1osapp: HOME opens Casio's own app for the apps CG100+ doesn't build

Branch **v1osapp** (this repo, from main 00d60ad5) and cu-loader branch **v1osapp** (from v1hooks 8255bcf).
Job: Sayer, 18 Dec 2026, for CG100+ 1.0.0.

**What a user sees now.** On CG100+'s HOME, Spreadsheet (B), Geometry (G), Prob Sim (H), Conic Graphs (8), Python (D)
and E-CON5 (L) open **Casio's own app**, on its first screen, as if it had been opened from Casio's HOME. CG100+'s HOME
shows its busy mark for a moment (the usual save on the way out), then the app appears. Casio's HOME is never shown
in between. In the app, HOME is Casio's HOME, with its cursor on that app. **TOOLS then goes straight back into
CG100+**, with no Add-ins list, and the history and variables are as they were. Financial, Dyna Graph and 3D Graph
keep their "Not built yet" page. Under an older loader (the one the installer ships today) the six show a short page:
"Leave CG100+ and open Spreadsheet / from Casio's HOME / HOME or BACK returns".

shots/v1osapp/handoff-sequence.png (cgemu, Casio's OS 02.20, a frame every 10 ms):

| 20 ms | 340 ms | 780 ms |
|---|---|---|
| CG100+'s HOME, B pressed | CG100+ saving (busy mark) | Casio's Spreadsheet |

## Item 1: how to make the OS open a given app when an add-in returns

**What was there.** Nothing: the loader always returned to Casio's HOME or to its own menu.

**What was found (02.20 by disassembly, then in cgemu; 02.00 by the same patterns).**
- **HOME's key dispatcher.** It is at the hook site 0x803A468C. EXE (0x7534) starts the app at HOME's cursor
  through 0x803A403C(position). That function runs **0x803A3D64**, HOME's own may-this-app-start check (IsExamMode and a
  per-kind list), then longjmp(main, 2). The badge keys go the same way.
- **HOME's RAM.** The cursor is a u16 at 0x8C0B130C (02.00: 0x8C0AFE2C). The app table is at 0x8C0B132C (02.00:
  0x8C0AFE4C): 32-byte entries in the Country's order, name pointer first, a null entry after the last.
- **The names.** They come from the OS's ROM table, 02.20 0x8072A5BC: @SSHEET, @GEOM, @PROBSIM, @CONICS, @PYTHON,
  @E-CON5 and the others.
- **Key posting.** The key poster the start hook already uses (02.20 0x8022D5E6, 02.00 0x801D2AFE) puts an event in
  the OS's 16-entry key FIFO (0x8029C938). **The first choice works:** set HOME's cursor, post EXE, return. HOME then
  opens the app itself.
- **No "start app N" call needed.** The direct call (0x803A403C) would bypass HOME's loop state, and was not needed.

**What changed (cu-loader v1osapp).**
- **The add-in's request.** Info tag 0x21 gives the add-in a 16-byte buffer. The add-in writes "@NAME" and returns
  -0x4F.
- **Opening the app.** The loader finds the name in HOME's table, writes the cursor and posts EXE with the MMU off.
- **No OS image change.** Both OS images are byte for byte v1hooks' (sha256 below).
- **Proofs before tag 0x21 is given.** Both key posters are proved by FNV-1a of their bytes (0x277D773B and
  0xC477DA0F, the same in 02.00 and 02.20). HOME's code must load the cursor and table addresses from its own literal
  words (02.20 0x803A4594 / 0x803A459C, 02.00 0x8033F598 / 0x8033F5A0).
- **Table entries.** Their names and routines must point into the OS's ROM.
- Details are in cu-loader NOTES.md, "Hand-over to Casio's apps".

**02.00.** The same code with 02.00's addresses, proved the same way. It is checked on the host (host/launch.c) only:
there is no 02.00 emulator. A DEVICE-TODO line covers it.

## Item 2: the loader

- **Request.** Tag 0x21 = the address of a 16-byte buffer in the loader's bss. It is listed only when HOME is proved,
  and cleared before every launch, so a stale request can't fire.
- **Exit code.** OSAPP_EXIT = **-0x4F**. gint keeps main()'s value in an `int8_t` (gint-cu start.c,
  gint_exitcode). The first try used 0x4F53, which came back as 0x53, and the loader showed its menu. -79 is neither 3
  nor 0x40+n, so an older loader takes it as a normal exit.
- **Return record.** After posting, the loader writes 32 bytes at P2 0xAC7FFFE0: "CURT", the add-in's file name and
  an FNV-1a sum. The next TOOLS (menu_run) checks it, erases it and launches that add-in once. A power-on start
  erases it. loader.ld asserts the bss ends below it.
- **Power-on starts.** With Start in CG100+ on, the hand-off and the way back behave the same (checked in cgemu, below).
- **Casio's HOME never on screen.** EXE is posted with **the next poster** (02.20 0x8022D5F8, 02.00 0x801D2B10, column
  -6). GetKey takes such an event without first putting VRAM on the screen (0x8022D890), so Casio's HOME is never
  shown. With the start hook's poster (column -2), Casio's HOME showed for about 0.38 s between CG100+ and the app
  (found from the 10 ms frame sequence).
- **Tests.** cu-loader tests/run-all.sh: **8/8 PASS**. host/launch.c covers:
  - 8 good names and 8 bad requests
  - a code with no request, and a stale request
  - a child's request (0x40+n)
  - HOME not proved, and Exam Mode at the post
  - 7 return-record cases, a second hand-over from the returned add-in, and a power-on start erasing the record

## Item 3: CG100+

- **The six icons.** They now go through `casio_app()` (cgos/src/apps.c, weak like the stubs, so a real build of
  any of these apps replaces it). With tag 0x21, it waits until every key is up and sets `os_handoff`, then returns
  GO_QUIT. main.c ends CG100+ as it always does (app record, variables, battery log, backlight, cg_quit) and then asks
  for the app (`cg_osapp_request`, lib/sys.c), returning CG_OSAPP_EXIT. This is the same in vanilla mode
  (SIM_VANILLA), since nothing here depends on the extras.
- **Older loader (no tag 0x21).** The short page above appears. HOME or BACK goes back to CG100+'s HOME, on that app
  (previews: older-loader-page-light.png and -dark.png).
- **Stubs.** Financial, Dyna Graph and 3D Graph are unchanged ("Not built yet"), even with tag 0x21.
- **lib.** `cg_osapp_available()` and `cg_osapp_request()` share `load_info_tag()` with `cg_power_on_start()`.
  The buffer must be aligned and in RAM. The name must be '@' plus A-Z 0-9 '-', 2 to 15 chars; it is copied with
  its NUL.
- **Sim.** SIM_OSAPP=1 stands for a loader with tag 0x21. The sim saves as main.c does and prints `LEAVE CG100+`
  and `OSAPP <name>`.

**A bug found on the way, and fixed.** In cgemu, Casio's Spreadsheet opened with a stray fraction mark (and choosing
it with EXE opened Spreadsheet's "Select Type" popup).
- **Cause.** The key that chose the app was still held while CG100+ saved on the way out. That save is an OS file call
  (gint's world switch), and the OS's own keyboard driver runs inside it. The driver recorded the held key as a press
  (02.20 0x8C0788C0, found with a write watchpoint), and the next app took it as its first key. Nothing went through
  the key FIFO, so the loader can't clear it cleanly. This happens on the real calculator too.
- **Fix.** `casio_app` waits with lib/keys.c's own `(key_wait_release)()`. os.h's `key_wait_release()` macro only
  marks the key as held, which is why the first fix attempt did nothing.
- **Tests.** v1osapptest's tap, held-key and arrows+EXE checks fail without the fix.

**Not done: the HOME cursor when coming back.** CG100+'s HOME after TOOLS has its cursor on Calculate, as at every
CG100+ start, not on the app you left from. Keeping it would need a new saved field; Casio's HOME, the one seen
first, does keep it.

## Item 4: Exam Mode

The hand-off can't get round anything the OS restricts:
- **No add-ins in Exam Mode.** The loader doesn't start add-ins there at all (examlock), so CG100+ can't run and can't
  ask.
- **The loader checks again.** It posts only when exam_state() == EXAM_OFF (osapp_go).
- **HOME's own check.** The post is a plain EXE on HOME, so HOME's own check (0x803A3D64: IsExamMode and the per-kind
  list) runs exactly as for a user's EXE. The loader never jumps into an app itself.
- **Exam Mode stays Casio's.** CG100+ asks for the six apps only, never @EXAM. The v1onb Exam Mode page is unchanged.

cgemu has no Exam Mode. The host test covers the loader's check, and a DEVICE-TODO line covers the calculator.

## Item 5: tests

**New suite tests/v1osapptest.py, 61/61** (in run.sh through baseline.txt):
1. **sim.** Each of the six apps by its badge, with the extras on and off, asks for the right OS app once and
   ends CG100+. The arrows+EXE route works too. The hand-off saves as leaving does: Calculate's history is written as
   CG100P.VAR.
2. **page.** The older-loader page for each of the six. BACK and HOME go back to HOME on Spreadsheet. The page is the
   same with the extras off.
3. **stubs.** Financial, Dyna Graph and 3D Graph still show "Not built yet".
4. **src and lib.**
   - The request comes after cg_quit(), and the key wait is lib's.
   - The exit code is the same in lib and sim, and fits an int8.
   - The constants match cu-loader's, and the Exam Mode condition is there.
   - lib's tag 0x21 reader runs in a host harness: 11 names, no tag, unaligned, no list, past the end.
5. **emu: cgemu with Casio's OS 02.20** (Sayer's dump), the v1osapp mpm.bin and this CGOS.g3a. The driver is
   tests/v1osapp_emu/main.go; the test builds it in ~/dev/cg100/v1osapp (mode 700).
   - Each of the six opens Casio's app with **the same frame as EXE on its icon in Casio's HOME**. One key is posted
     (EXE), HOME's cursor is on the app, and the return record is valid.
   - **The scrape's reference frames match exactly at RGB565** for five (Spreadsheet a151f8e1, Conic Graphs 50aed0f9,
     Python 2db557b6, Geometry 7dbafa72, Prob Sim 57e859f0). E-CON5's scrape frame is the web emulator's "Not
     supported", so it is compared with the stock frame only.
   - For each app, HOME is Casio's HOME on the app, and TOOLS is CG100+'s HOME, with the record erased.
   - Frame every 10 ms: only CG100+'s HOME, then the app. Never Casio's HOME, and the event is in column -6.
   - Arrows+EXE: no Select Type. FRAC held 0.8 s: no fraction mark.
   - Python with its whole heap used (9**9999: MemoryError): the record is still there and TOOLS goes back.
   - **Cold start with Start in CG100+ on.** The v1hooks OS image was spliced into the dump, with CUSTART.BIN and
     CUHOOKS.BIN (id 2). The boot ends in CG100+'s HOME; FRAC opens Spreadsheet, and HOME then TOOLS comes back.
   - **The giac build** (the 1.0.0 CG100+, run from flash, on v1giac's storage-unlocked flash) hands off to
     Spreadsheet, and HOME then TOOLS comes back.
   - **Older loader** (v1hooks mpm.bin): the page appears, nothing is posted, and BACK returns.

**boot1test** now also extracts `load_info_tag()` (cg_power_on_start uses it). It is still 63/63, with the same cases.

**`cd cgos && tests/run.sh`: ALL AT BASELINE** (110 suites; v1osapptest 61/61 new). This worktree first needed its
own builds: CGOS-giac.g3a (tools/build-giac.sh) for v1giactest/v1hwtest/onbtest, and hwbig/ for v1hwtest. Without
them those suites fall below baseline, and that is not a regression.

**Builds.**
- `./build.sh cgos` with the cgdoom-cg100 toolchain: **0 errors**, CGOS.g3a 1,906,772 B.
- tools/build-giac.sh: CGOS-giac.g3a 4,998,928 B. Static RAM is unchanged from main's giac build (.bss 489,232,
  .data 6,864).

## Item 6: what the installer needs for 1.0.0 (I did not touch the installer or its payload)

- **New mpm.bin:** ~/dev/cu-loader-v1osapp/build/mpm.bin, 14,240 bytes, sha256
  **a438fc44073646e1f04dbd14c92fd376479a058d62a0470dfd79e5c09b56f7e0**. It replaces payload menu-876.bin and
  menu-875.bin (today both are the v1hooks loader).
- **OUR_OLD_LOADERS** (src/payload.rs) must gain the loader it replaces, so Add apps upgrades calculators that have it:
  **5905bab3b6c497e789fc92450b20009af784fb83d749476c5620d49468bb9f83** (v1hooks, 12,736 B). The new one's sha256
  above goes into that list when a later loader replaces it.
- **OS images: no change.** cu-loader v1osapp builds the same images as v1hooks: os-2.20-cu-876.bin
  4a6828c5cf0ef881b4ba777cc6c340d87448af4f6a8086ed3debb6eb3b94065a, os-2.00-cu-875.bin
  6d6d37d527a381909506d7bcb41a0a9a6d5bb90ac37214a839122c4bf43e1185.
- **CG100+:** CGOS-giac.g3a and CGOS.g3a rebuilt from main once this branch is merged.

## Previews (shots/v1osapp/)

| File | What |
|---|---|
| handoff-sequence.png | the three stages below, side by side (cgemu, 10 ms frames) |
| handoff-1-cg100plus-home-chosen.png | CG100+'s HOME as B is pressed |
| handoff-2-saving.png | CG100+'s busy mark while it saves (the last CG100+ frame) |
| handoff-3-casio-spreadsheet.png | Casio's Spreadsheet, the next frame on screen |
| casio-apps-opened.png | the six apps' first screens after the hand-off |
| back-1-casio-home.png | HOME in Casio's app: Casio's HOME, cursor on Spreadsheet |
| back-2-tools-cg100plus-home.png | TOOLS from there: CG100+'s HOME |
| cold-start-handoff.png | cold start with Start in CG100+ on: CG100+, Spreadsheet, back in CG100+ |
| older-loader-page-light.png, -dark.png | the page under an older loader (sim, 2x) |

**Daily screens.** No pixel of power-off, start-up or HOME changed in this job. HOME's six icons only lead somewhere
new, and the start-up screens are checked by the cold-start case above. No Add-ins list shot is included.

## Real-calculator checks

Ten v1osapp lines were added to ~/dev/cg100/DEVICE-TODO.md:
- the six apps by badge, with no Casio HOME in between
- no stray first key (tap, hold, arrows+EXE)
- HOME, then TOOLS back in, then TOOLS again
- Python with a big script
- cold start with Start in CG100+ on
- SHIFT AC in Casio's app
- the older-loader page
- Exam Mode
- the three stubs
- 02.00 on an 875

## Branches in other repos

- **cu-loader: branch v1osapp**, worktree ~/dev/cu-loader-v1osapp, commit 4948536 (from v1hooks 8255bcf). Its
  testdata is a symlink to ~/dev/cu-loader-v1hooks/testdata, untracked and not committed.
- No other repos changed. The Casio Unlocked SDK's copy of lib/ (~/dev/casio-unlocked-sdk) does not have
  cg_osapp_* yet.

## Private material

The dump, save-states, flashes with the hook image spliced in, and cgemu's frames of Casio's apps (unless shown
above) are all in ~/dev/cg100/v1osapp (mode 700) and /tmp/osapp (mode 700). None of it is in any repo. The test
writes them there.

## Inbox

~/dev/cg100/inbox-v1osapp.md did not exist at the start, at each step, or before finishing. No notes, so none were
acted on.

## North Star

Rule 5 is met to the letter: Casio's screens are Casio's own app, untouched. Rule 8 ("nothing that surprises") is
why the stray first key and the 0.38 s Casio HOME flash were both fixed, not left.
