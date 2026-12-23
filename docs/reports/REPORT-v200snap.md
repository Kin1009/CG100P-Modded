# v200snap: off and on at once (CG100+ 2.0.0)

Branch `v200snap`, from main, main merged back in (up to v200country). SHIFT AC shows its picture at once, a save never holds
a key up, ON takes keys from its first moment, and nothing typed is lost when the power goes in the middle.

**Nothing here has run on a real calculator.** Times are from Casio's OS 02.20 in an emulator (cgemu) with CG100+ in it. The
emulator has no caches, so a real calculator's times differ. Its flash was changed for this job to take the time the chip's
data sheet gives (5.5 ms to write a 4 KB block, 275 ms to erase a sector); before, writing cost nothing. A second, pessimistic
setting (84 ms a block) is given where it matters. Nothing was flashed, copied to a calculator, pushed or published. There was
no inbox note.

![the power-off effect, before and now](../shots/v200snap/effect-before-after.png)

## Before and after

| ms | before | now |
|---|---|---|
| **SHIFT AC**: AC down to the first changed picture | 68 | **1** (7 to 14 inside a 6 s sum) |
| the effect's frames | 11 to 59 apart | **every 16**, no gap (39 frames) |
| AC to dark | 1029 | 792 to 808 |
| AC to the panel off | 1213 | 952 (1140 to 1370 once, when a file is made for the first time) |
| SHIFT AC, Power-off Effect Off: to dark | - | 87 |
| SHIFT AC in a sum of 6 s: to off | after the sum | 1140 |
| **The pause save** after a sum: the longest time keys wait | 151 (1775 with slow flash) | **15** (172 with slow flash) |
| a file made for the first time: the longest piece | - | about 113, once |
| **ON** to the screen: Light / Amber, OLED | 38 / 61 | 35 / 35 |
| 7 pressed 0, 20, 40, 60 ms after ON: answered after | lost | 65, 46, 26, 22 |
| ON while the effect runs: to the screen | not looked at until off | 15 |
| **ON after more than an hour** (the OS starts again): to the last screen | 925 | 745 |
| ... 7 pressed from about 730 ms on | lost | typed |

## Point by point

**1. Measuring on the real one.** *Was:* no way to know what a real calculator does. *Now:* CG100+ notes the times in RAM: AC to
first change, dark and off; what ran when SHIFT and AC came and how long it held them; each save's length, longest piece and
how often it gave way; ON to screen, first key, its answer and idle. The last 50 of each go into CG100P.VAR with the next save
that happens anyway. There is no setting, and it never writes by itself. `cgos/tools/cg100-remote log` prints them:

![the timings](../shots/v200snap/timings.png)

*Checked:* packed, read back and cut short on the PC; a real entry of each kind found in the emulator's flash.

**2. SHIFT AC.** *Was:* a battery reading, a copy of the screen and the picture's drawing came before anything changed. The
frames were drawn as they were shown, so slow ones lasted longer. *Now:* the picture is ready before the key; later frames are
drawn ahead while the first stands still, and a timer shows them. Battery log, save and error log come after dark.

The look is the same, but **the first part is shorter: 176 ms still instead of 300**, and the two short stops (at the closed
line, at the dot) are gone, because standing still felt like waiting. In all 780 ms instead of 952.

*Checked:* SHIFT AC every 50 ms over a sum, its redraw, the pause save and a battery reading in Amber. Then, at wider steps, in
Light, OLED, Femboy Dark, Full Screen, with the effect Off and in the giac build. The first change came at 1 ms in every one. The
test fails above 30 ms (60 while flash is written).

![the effect in three themes](../shots/v200snap/effect-themes.png)

**3. Nothing holds a key.** *Was:* the pause save was one call of 151 ms, and a key in it waited. *Now:* a save starts only a
second after the last key and never with SHIFT or ALPHA pending (after 60 s it does start). It is written in 4 KB pieces, keys
are looked at between them, and a key stops it. It goes into a second copy (CG100P.VA2, CG100P.CF2) and counts only once whole.
Nothing is written when nothing changed. The battery reading, the logs and the cable's link wait for quiet too.
SHIFT AC during a long sum or integral typed in Calculate stops it as AC does, and switches off; the line is there at ON.

*Checked, for safety:* the simulator cuts the power inside **every** storage call of a save, and again inside the next save. CG100P.VAR
(first, short and long), CG100P.CFG and the OS hook's file always load as the state before or the one after, never broken.

**4. ON.** *Was:* a key within about 60 ms of ON was lost, and in dark themes the first picture came late. *Now:* a key counts from
the first moment, also with ON still held. Battery reading, logs and file checks wait for a second without keys. After more than
an hour the OS starts again and CG100+ with it: the last screen is kept in 40 KB of RAM nothing uses, with a checksum, and shown
first. HOME comes back with the same app lit.

*Found on the way, fixed:* after an hour off, Calculate's history was gone, and so was a half-typed line. Both are kept now.

**5. ON during the effect.** The screen is back in 15 ms with nothing lost. This works up to the moment the OS itself switches off.

**6. The other ways off.** Auto Power Off uses the same path; a key stops it and is typed. Off outside CG100+ (the OS image's
hook) has the new timing, and its file is made again if a write of it was cut. With the + off, everything is Casio's as before.

## One place to start an effect

`cgos/src/offfx.h`: an effect is one `off_effect_t`: its name, how long the first picture stands, how long it runs, and
`prep` (before the key), `begin`, `frame` (at a given ms) and `end`. `off_effect()` in `offfx.c` picks one. Drawing ahead,
the even frames, ON and keys stopping it are done for every effect. The hook's payload (`cgos/hook/`) must be built again after
a change to `boot.c` or `boot.h`.

## Limits

- CAS and graph calculations have no stop: the picture comes at once and the screen is black after 2.5 s, but the calculator goes
  off only when the work ends.
- With Power-off Effect on Casio, nothing shows before the OS's message, as on the OS. The first off after a change of country or
  language is Casio's too (v200country).
- After more than an hour, a key pressed and let go before about 725 ms (CG100+ is still being loaded) is lost.
- Whether that RAM keeps the last screen on a real calculator is not known. If not, it is black first, as before; the timings say which.
- With the pessimistic flash setting, a key tapped wholly inside one 172 to 177 ms write can be lost (1 of 65 tries).
- In the giac build every storage write costs about 140 ms more of the OS's time.
- ON cannot call off an effect that runs outside CG100+.
- Showing the last screen from the loader already (at about 555 ms) would need a change in cu-loader. Not done.

## Checks

- New suite `v200snaptest`: 52 of 52, in `baseline.txt`. It needs the emulator branch below.
- `tests/run.sh` with main merged in: all 163 suites, ALL AT BASELINE.
- Suites whose expectations named the old timing, order of calls or files were changed to the new ones: vartest, settingstest,
  boot1test, boot2test, bat2test, batlogtest, v1pwrtest, v1hookstest, v101settest, v101darktest, v101crashtest, v103powertest,
  v110ontest, v200boottest, and four v1hwtest pictures (free RAM starts 16 bytes later). No baseline was lowered.
- Calculator build, giac build and simulator: 0 errors. CGOS.g3a is 2,359,784 bytes of 3 MiB.

## For the SDK

`lib/` changed in ways the SDK's copy will want: `files.c` (`file_create`, `file_write_at`), `keys.c` (`keys_raw`,
`keys_known`), `sys.c` (`cg_tick_hook`), `power.c` (`cg_power_black`), `remote.c` (`tlog`, the link waits for quiet).
Not copied there yet.

## Other branches

- The emulator, casio-cg50, branch `v200snap` (88821ce): flash writes and erases take time. Local, not pushed.

## For Criftal

Nothing found.

## Pictures

In `docs/shots/v200snap/`: `effect-before-after.png`, `effect-themes.png` (both from the simulator) and `timings.png` (an
emulator run, whose clock was not set).
