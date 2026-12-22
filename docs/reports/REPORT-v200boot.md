# v200boot: ON goes straight into CG100+, and longer power times (CG100+ 2.0.0)

## In short

- **Press ON and you see dark, then black, then CG100+.** No white, no Casio start-up screen, no busy circle, no Casio HOME.
  That holds after a short off, after hours off, after a battery change or a reset, and also after switching off inside
  Casio's own apps. Before this, that last one could open Casio's Calculate instead of CG100+.
- **How long it takes** (emulator): 0.04 s after a short off in CG100+; 0.8 s after more than an hour, or after switching
  off outside CG100+; 2.4 s after a battery change. The speed is about what it was. What has gone is what you saw meanwhile.
- **It needs the new OS image, flashed once.** CG100+ 2.0.0 on a calculator with a 1.0.x image starts exactly as today,
  with the white screen. The new image also works with an older CG100+ or loader.
- **A bad file can't leave it dark.** With the loader, the start file or CG100+ missing, cut short, damaged or crashing,
  Casio's HOME comes up, lit. **DEL held while pressing ON** always gives Casio's HOME.
- **Auto Power Off goes from 1 minute to 3 hours, Backlight from 10 seconds to 10 minutes.**
- **Nothing here has run on a real calculator.** What to look at there is at the end. OS 02.00 (model 875) has no emulator:
  its changes are only checked byte by byte.

Two choices for Sayer are in section 4: the 1.3 s Casio's OS spends checking itself, and the restart after an hour off.

![before and after](../shots/v200boot/before-after.png)
![OLED](../shots/v200boot/oled.png)

(Casio's screens are shown as labelled boxes. The CG100+ frames are from the emulator.)

## 1. Times

Emulator, Start in CG100+ On, Light theme, 5 ms steps. "Before" is the 1.0.x image and loader with this CG100+.

| ON after | before: what is seen | before: CG100+ at | now: what is seen | now: CG100+ at |
|---|---|---|---|---|
| a battery change or reset | white and busy circle from 90 ms, Casio's HOME at 2130, black at 2145 | 2420 ms | black | **2410 ms** |
| more than an hour, off in CG100+ | white and busy circle from 55 ms, Casio's HOME at 540, black at 555 | 830 ms | black | **820 ms** |
| any off on Casio's HOME | the same | 820 ms | black | **825 ms** |
| any off in a Casio app | white, then **Casio's app, not CG100+** | never | black | **820 ms** |
| a short off in CG100+ | nothing | 40 ms | nothing | **40 ms** |

OLED is about 50 ms later each time (2465, 880, 90 ms). With Start in CG100+ Off, Casio's HOME comes as before with black
where it was white: 2125 ms after a battery change, 540 ms after an hour. With CG100+'s extras off, Start is off too, so it is that same start.

**Where the 2.4 s of a battery change goes:** 0.09 s dark system start, 0.5 s opening the storage, **1.3 s Casio's OS adding up
its own 11.5 MB image**, 0.15 s its settings, 0.07 s building HOME, 0.3 s loading and starting CG100+.

## 2. What changed

**The OS image** (`cu-loader`, needs the flash). `make-os.py` proves each place byte for byte on both OS versions before it
changes it, and `check-os.py` checks that nothing else differs.
- The white fill at every wake is black (from the earlier v103power-reflash branch).
- The busy circle is off until the OS first waits for a key.
- The start event no longer puts Casio's HOME on the screen first.
- After an off inside a Casio app, the OS no longer opens that app over the start. With Start Off it still does.
- The loader is run only if it is whole, and not when DEL is held at ON.

**The loader** (`mpm.bin`, comes with Add apps): it carries a sum of itself, it starts CG100+ only if that file's size and sum are
right, and it looks for DEL too, so DEL also works on 1.0.x images.

**CG100+**: `lib/power.c` accepts the new image's black wake, and the power times below.

The backlight is never touched by any of this: the screen is black, not switched off. So nothing can forget to
switch it back on, and no timeout is needed.

**With a USB cable in, ON still opens Casio's HOME** (now after black). That is on purpose: right after a flash the installer
needs Casio's "Select Connection Mode" question, and only Casio's HOME asks it.

## 3. If something is wrong

Each case was started from no power in the emulator:

| case | what happens |
|---|---|
| loader missing, cut short, one bit wrong, not a loader, empty | Casio's HOME at 2.2 s, lit, takes keys |
| start file missing, damaged, or naming an app that isn't there | the same |
| CG100+ missing, cut short, not an add-in, crashes at once, returns at once | the same (2.3 s if it had to be tried) |
| DEL held at ON | Casio's HOME at 2.2 s |
| CG100+ hangs before it draws | **black with the backlight on, as today.** RESTART with DEL held gives Casio's HOME |
| the OS's own start-up error | shows as before |

- Casio's HOME comes up at Casio's own backlight level, CG100+ at the one set in CG100+, as before.
- Damage in the middle of a CG100+ file of the right size is not found beforehand: checking 2 MB would slow every ON.
- Low-battery and storage messages wait for a key like every OS message, so they are not hidden. They were not forced in the
  emulator, only the image error was.
- **Old and new together:** all eight mixes of 1.0.x and 2.0.0 image, loader and CG100+ (1.0.3 was used) end in CG100+, lit,
  after a battery change, a short off and a long off.
- Exam Mode and its checks were not touched.

## 4. Two choices for Sayer (nothing changed)

**The OS checking itself, 1.3 s of a battery change.** It is Casio's only check that a flash went right: with it, a bad image
shows an error instead of crashing. **Leave it.** It only runs after a battery change or reset.

**The restart after an hour off.** Casio's off wakes briefly on a clock tick to look for ON. After 3600 seconds it stops
the tick and sleeps for good, and from there ON restarts the OS (0.8 s, not 0.04). To come back without
a restart it would have to go on ticking.
- The battery cost is not known: no report has a current for either sleep. It needs a meter in series with the batteries.
- As a rough scale only: each extra 0.1 mA would be 2.4 mAh a day, about 0.2% of a set of AAA cells (taken as 1000 mAh).
- **Leave it** for 2.0.0. The gain is 0.8 s, now spent on black, once per long break.

## 5. Auto Power Off and Backlight

![Auto Power Off](../shots/v200boot/auto-power-off-list.png) ![Backlight](../shots/v200boot/backlight-list.png)

System > Power Properties, with CG100+'s extras on. Casio's OS is given the nearest time it has. A later choice on Casio's own
screen wins. Backlight is never longer than Auto Power Off.

**One limit:** Casio's OS saves its times only as it switches off. Choose a time in CG100+, leave CG100+, then pull a battery out
before any switching off, and Casio's old time comes back.

**What long times cost.** The battery reports hold no currents, so this is worked out from Casio's rating of about 140 hours on
alkaline cells and 85 on Ni-MH (Casio's product page: 5 minutes calculating and 55 of display each hour). Each time the
calculator is left on until it switches itself off, that uses at most about:

| Auto Power Off | alkaline | Ni-MH |
|---|---|---|
| 10 min (Casio's shortest) | 0.1% | 0.2% |
| 1 hour (Casio's longest) | 0.7% | 1.2% |
| 3 hours | 2.1% | 3.5% |

So with 3 hours, forgetting it every day empties alkaline cells in about seven weeks.

Casio does not say how bright the display is in that rating. A long **Backlight** time costs more than the table: 10 minutes
keeps full brightness 20 times as long after the last key as 30 seconds. How much more is not measured. CG100+'s battery log
can show it: a week at each setting.

## 6. How it was checked

- New `cgos/tests/v200boottest.py`, 137 checks: Casio's real OS with the new image in the emulator, every change of the screen and
  the backlight in 5 ms steps. It fails if anything but dark or black is seen before CG100+'s first screen. It covers every way in,
  in Light and OLED, plus section 3's cases and the eight mixes.
- New `cgos/tests/v200timetest.py`, 90 checks, for the power times.
- `cu-loader` `tests/run-all.sh`: all 8 PASS.
- `tests/run.sh`, all 161 suites, with main (v200lang) merged in: ALL AT BASELINE.
- `v103powertest`'s cold start limit was 2420 ms in all. It is now 280 ms for CG100+'s own part (it takes 271, as on main) and 2440 in
  all. Casio's OS opens the storage up to 15 ms sooner or later by the length of CGOS.g3a alone: main's own file with 1388
  bytes added is 15 ms later too.
- Calculator build: 0 errors, CGOS.g3a 2,346,300 bytes (limit 3 MiB).

## 7. Branches and notes

Nothing was flashed, copied to a calculator, pushed or published.
- `cg100-addins` `v200boot` (this one, main merged in).
- `cu-loader` `v200boot`, worktree `~/dev/cu-loader-v200boot`. **The 2.0.0 image and mpm.bin must be built from it.** It contains
  `v103power` and `v103power-reflash`.
- No inbox note was found (looked for before each big step). Nothing for Criftal.

## 8. To look at on the real calculator

In DEVICE-TODO.md, all after the new image is flashed: each way in, with a stopwatch and an eye on whether the black glows in a dark
room; DEL at ON; a cable in; the times surviving an off; and all of it on a model 875 (OS 02.00).
