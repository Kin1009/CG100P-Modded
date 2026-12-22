# REPORT v103power: powering off and on, one clean change, Start in CG100+ that holds

Sayer, 20 Dec 20:18: "speed of powering off and powering on, fixing the double flash, booting straight into cg+ is
finnicky". For CG100+ 1.1.0.

Branches (nothing pushed, flashed, copied to a calculator, published or released):
- `cg100-addins` branch `v103power` (this one, from main 234a15ab): CG100+ and the OS hook payload it writes
  (`CUHOOKS.BIN`, so it reaches calculators through Add apps / Update CG100+, no re-flash).
- `cu-loader` branch `v103power`, worktree `~/dev/cu-loader-v103power` (from v1release 407987a), commit 4081873: the
  loader's power-on start paints black first. Reaches calculators as mpm.bin through Add apps. `tests/run-all.sh`: all
  8 PASS.
- `cu-loader` branch `v103power-reflash`, worktree `~/dev/cu-loader-v103power-reflash` (from v103power 4081873),
  commit a69b2ed: **needs a re-flash: Sayer decides. Never merge.** See "Needs a re-flash" below. `tests/run-all.sh`:
  all 8 PASS.

Inbox: `~/dev/cg100/inbox-v103power.md` was looked for before each major step and before finishing; it never existed,
so no inbox notes were acted on.

How it was measured: cgemu (the 1.0.0 OS image with the storage unlock from Sayer's dump, private) with a trace driver
(`cgos/tests/v103power_emu/main.go`) that logs every change of the panel and of the OS's backlight duty, 5 ms slices.
A frame sent while the backlight duty is 0 or the panel is off is not seen; the tables count only what is seen. cgemu
runs 45 M instructions a second, so CPU-bound steps are slower there than on the calculator; waits (sleeps, the OS's
own delays) are the same.

## Before and after (cgemu ms)

| path | main (before) | v103power |
|---|---|---|
| Cold start, Start On: ON to CG100+'s HOME | 2545 | **2395** |
| ... Casio's HOME on the panel before black | 15 | 10 (the OS draws it before the start event: re-flash only) |
| Cold start, Start Off: ON to Casio's HOME | 2125 | 2125 (the OS's own start) |
| SHIFT AC in CG100+ (Effect CG100+): to dark | 1065, a white blink at 1045 | **1035, nothing after the black** |
| ... ON: the screen | white 5-35, then the screen **with SHIFT's arrow** 35-45 | white 5-35, the screen at 35 |
| SHIFT AC in CG100+, Effect Off: to dark | 95 (black, busy circle, white seen) | **10** |
| SHIFT AC in Calculate: to dark | 1100 (busy circle, white seen) | **1035** |
| ... ON | the screen with SHIFT's arrow 35-50 | the screen at 35, no arrow |
| SHIFT AC on Casio's HOME (Start Off): to dark | 1105, white blink | **1075**, none |
| SHIFT AC on Casio's HOME, Effect Off: to dark | 60, white blink | **40**, none |
| ON after an off on Casio's HOME, Start On: CG100+'s HOME | 970 | **820** |
| ... Casio's HOME on the panel before black | 15 | 10 |
| Auto Power Off in CG100+: to dark | 210 | 180, nothing after the black |
| Auto Power Off on Casio's HOME, Start On, then ON | 970 | **820** |
| Power-off Effect Casio | the OS's own off | unchanged (Casio's own, rule 5) |

The ON after an off inside CG100+ was already at its floor: CG100+'s screen goes back the moment PowerOff returns
(35 ms). The 30 ms of white before it is the OS's own wake (LCD init); only an image change removes it.

## 1. The double flash

**What was wrong.** Traced frame by frame, every off ended with a visible flash and some ONs had a stale frame:
- The OS's PowerOff paints its work area white (02.20 0x80307040 -> 0x8007B9A4) about 20 ms before its own backlight
  off (0x8030746A): after CG100+'s black picture end, a white blink. The save's file writes before it also put the
  OS's busy circle on the black screen (Calculate, Effect Off). The same at the end of the payload's picture outside
  CG100+.
- At ON in CG100+, the screen came back with SHIFT's arrow (SHIFT AC is how it was switched off) for 10-15 ms until
  the redraw: HOME's own indicator in one place, an editor's (Calculate, Equation, Graph&Table, Base-N) in another.
- At power-on (Start On), Casio's HOME stayed up 15 ms while the loader read CUSTART.BIN and scanned the add-ins, before
  its black.

**What changed.**
- `cgos/src/keywait.c` `power_off`: once the screen is black, `os_hw_dark()` sets the backlight duty to 0 (as the OS's
  own panel off starts) before the save, the log and PowerOff. The OS's wake sets the user's level again (0x80074A7E
  writes it unconditionally; checked in the disassembly).
- `cgos/hook/offhook.c` (the payload in `CUHOOKS.BIN`, rebuilt into `src/offhook_bin.c`): `panel_dark()` before each
  panel close, both panels (command 0x51, register 0x5A1), and on 02.20 the OS's duty shadow 0x8C04D7CC. On 02.00
  the shadow is not written: PowerOff's own panel off follows within milliseconds and the wake writes the level anyway.
- `keywait.c` `os_mod_unpatch`: the frame kept for ON has SHIFT's arrow taken out; where an editor drew the same icon
  itself, the plain status bar's colour (each row's right end) goes there.
- cu-loader `src/poweron.c`: black (and PutDisp) first, before CUSTART.BIN and the add-in scan; `fill_black()` (a word at
  a time) instead of `fill()`. If nothing starts, HOME draws itself again as before.

**How it was checked.** `v103powertest` (cgemu part): for every path, no frame is seen after the screen is black, ON
shows only the OS's white wake before the screen as it was, the screen is the same as later ones (no arrow), Casio's
HOME at most 10 ms at power-on then black then CG100+'s HOME with nothing between. Run against main's CGOS.g3a and
v1release's loader the same test fails 17 of those checks (white blinks, the arrow frames, 15 ms, 2545 / 970 ms).
Simulator: the backlight goes dark after the black frame and before PowerOff (HOME and Calculate); the wake frame is
the plain screen in HOME, Calculate, Equation, Statistics, Graph&Table, Distribution, 3D Graph (checked by hand;
Calculate in the test). `boot1test` (2 checks) and `boot2test` (5 checks) pinned the wake frame *with* SHIFT's arrow; they now expect the
screen without it (63 of 63, 72 of 72).

## 2. Speed

**What was wrong** (cgemu breakpoints on CG100+'s start, from the loader's black to HOME: 425 ms):
- `calc_load_settings` called `theme_set` twice, and each untagged the whole frame (about 40 ms a pass) even in Light,
  where nothing was tagged.
- `assets_unpack` (77 images, 812 KB, at every start) took 165 ms: the LZ copy went a byte at a time.
- `cg_init` waited for three clean key scans 10 ms apart (30 ms, a real wait on the calculator too) with no key down.
- (Off) nothing to cut: the save (settings, open files, CG100P.LOG) is all still done, now behind a dark backlight.

**What changed.**
- `cgos/src/theme.c` `theme_set`: untag only when the frame was tagged.
- `lib/putrecv.c` `cg_lz_unpack`: O2, a run of one byte by memset, a match a period at a time by memcpy (no overlap).
  165 -> 130 ms (the rest is the decoding itself; on the calculator about a third of that).
- `lib/sys.c` `cg_init`: `key_wait_release()` only when a key is down (`cg_load_tag()` added beside it for item 3).
- Loader: black first (above).

Result: cold start into CG100+ 2545 -> 2395 ms, ON after an off outside with Start On 970 -> 820 ms. Of the 2395 ms,
about 2120 is the OS's own start (its white screen with the busy circle) before anything of ours runs; then the loader
reads the 2 MB CGOS.g3a (60 ms) and CG100+ starts in about 200 ms. Not changed: the CG100+ power-off picture's length
(300 ms still + about 650 ms; Power-off Effect Off is the quick one, black in 10 ms).

**How it was checked.** `v103powertest`: the timings above as limits (cold 2420, restart 840, offs 1075/1110/20/70,
Auto Power Off 270, ONs 40); host: the unpacker gives the same bytes as a byte-at-a-time one for all 77 images and for
20000 random streams (the same -1 for bad ones); src checks for the theme and cg_init changes.

## 3. Start in CG100+, case by case

- **The setting not taking.** (a) On an OS image without the start hook (a calculator jailbroken before Casio Unlocked
  1.0 that only had Add apps / Update CG100+ since: those never flash the OS) the switch turned On and did nothing,
  silently. Now System > CG100+ and the welcome tour say "This OS can't start CG100+: flash it with Casio Unlocked"
  and it stays Off (`oshook_start_no`, `sys_start_no`). (b) A loader older than the start hook showed its menu at
  power-on: now "This loader can't start CG100+: Add apps with Casio Unlocked", told by the loader's hand-over tag 0x21
  (every loader since the start hook passes it; the one exception is the 17 Dec 1.0.0 dev loader, which Add apps
  replaces, so the advice still holds). (c) With CG100+'s extras off, Start is off by design (+ off is the plain Casio
  OS). (d) A switch is saved at the next pause save, the power-off or the exit (V101FIX, so toggles are instant): a
  battery pulled within seconds of the toggle loses it.
- **CUSTART.BIN missing or stale after an update or Update CG100+.** Both files (CUSTART.BIN, CUHOOKS.BIN) are compared and
  rewritten at every start of CG100+; the name in CUSTART.BIN is always CGOS.g3a, which the installer always uses (the
  giac build too, `v101boottest`); Update CG100+ copies only CGOS.g3a. A missing file comes back at the next start; a
  stale payload keeps working until then (it is self-contained).
- **The first start after the tour.** The tour's choice is written within the pause save; cgemu: the tour with Start On,
  then a cold start: CG100+ (`v103powertest` cold start uses exactly that flash).
- **HOME from a Casio app.** CG100+ no longer hands over to Casio's apps (apps.c), so a Casio app means CG100+ was left;
  HOME there is the OS's own key and opens Casio's HOME (rule 5). With Start On, switching off and on from anywhere
  outside CG100+ (SHIFT AC or Auto Power Off) comes back to CG100+ (820 ms, `v103powertest`, `v101boottest`).
- **A crash.** The crash screen: AC leaves to Casio's HOME (no loop if the crash is at start), RESTART restarts the OS
  and with Start On comes back into CG100+ (`v101crashtest`); DEL held at start is the safe start.
- **The old loader.** As (b) above.
- **The storage OS.** The image in cgemu is the 1.0.0 storage-unlocked one with the hooks: every case above was run on
  it.
- **The 875 OS 02.00.** No emulator: its sites come from the 02.00 patterns (restart byte 0x8C072034, the payload's
  dark without the duty shadow). DEVICE-TODO lines.
- **Cable in at power-on.** The image's start hook skips with a cable (frozen in the image): Casio's HOME. Re-flash only.

**How it was checked.** cgemu, an image with the hook table's magic swapped (byte sum unchanged): OK on the row shows
the message and the switch stays Off; on the real image OK turns it On with no message (`v103powertest`). Simulator:
`SIM_NOSTART=1` / `2` for both messages, in System and the tour (`v103powertest`).

## Needs a re-flash: Sayer decides

Branch `cu-loader` `v103power-reflash` (never merge). What only an OS image change can remove, measured in cgemu:
- **The OS's white wake (every ON).** The LCD init fills the OS's area white 30 ms before the screen comes back
  (02.20 0x8007464E, 02.00 0x80073D56: `mov #-1,r4` before the fill 0x8007BA80). The branch's make-os.py makes it
  `mov #0,r4` (black); check-os.py allows only that byte. cgemu with the byte poked: ON in CG100+, in Calculate and on
  Casio's HOME goes from dark straight to the screen at 35 ms: one clean change. Casio's screens are unchanged (it is
  only the moment before the OS's own redraw), but it is still a change to Casio's OS: Sayer's call.
- Not on the branch, listed for completeness: Casio's HOME for 10 ms at power-on (the start hook posts its event after
  HOME has drawn itself), the start hook skipping with a cable in, and the OS's start-up screen (about 0.5 s white with
  the busy circle) when ON restarts the OS outside CG100+.

## Tests

- New `cgos/tests/v103powertest.py` (42 checks; in run.sh and baseline.txt): src 8, host 2 (LZ), sim 9, cgemu 23.
  Its driver `cgos/tests/v103power_emu/main.go` (v101boot_emu with slice, t0, trace, bpt). The private work dir is
  `~/dev/cg100/v103power/emu/t` (mode 700; Casio's frames and states stay there). `CG_V103_G3A` / `CU_MPM_V103` run it on
  another build or loader.
- `boot1test`, `boot2test`: the wake-frame checks changed as above.
- `cd cgos && tests/run.sh`: ALL AT BASELINE (v101boottest 14, v1pwrtest 46, v1hookstest 59 among them; onbtest 159
  of 159, above its baseline of 154). The giac build, CGOS-cmtest.g3a and HwBig were built for it.
- cu-loader `tests/run-all.sh`: all 8 PASS on v103power and on v103power-reflash.
- Calculator build: `./build.sh cgos`, 0 errors.

## Previews (simulator, docs/shots/v103power/)

- `poweroff-1-still.png`, `poweroff-2-crt.png`, `poweroff-3-crt.png`: SHIFT AC in CG100+
- `poweron-home-after-shift-ac.png`, `poweron-calculate-after-shift-ac.png`, `poweron-home-dark-theme.png`: the first
  frame at ON (no SHIFT arrow)
- `startup-home.png`: started at power-on; `home.png`: HOME
- `start-in-cg100-on.png`, `start-in-cg100-no-start-hook.png`, `start-in-cg100-old-loader.png`,
  `tour-start-no-start-hook.png`: Start in CG100+

Emulator frames are not committed (Casio's screens).

## Calculator checks

`~/dev/cg100/DEVICE-TODO.md`, lines starting `v103power:` (9): no blink at the end of an off and no arrow at ON, Effect
Off, Start On from Casio's HOME and after a battery change (timed), Auto Power Off, Effect Casio, the 02.00 backlight
after ON, the message on a pre-1.0 jailbreak, the cable.

## North Star

Rule 5: with SIM_VANILLA every suite compares Casio's screens and stays at baseline; Power-off Effect Casio is left as
Casio's own off (including its own white at the end). Rule 1: Start in CG100+ says why it can't instead of doing
nothing. Rule 7: no new setting; the speed work removed waits rather than adding modes.
