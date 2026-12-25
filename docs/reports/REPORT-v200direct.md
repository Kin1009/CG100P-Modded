# v200direct: ON starts CG100+ itself, not through Casio's HOME (CG100+ 2.0.0)

## In short

- **Press ON and Casio's OS goes straight from its own start-up into CG100+.** Casio's HOME is no longer built, hidden and
  told by a pretend key press to open CG100+. It comes up only when you leave CG100+.
- **It is 0.15 s sooner every time** (emulator): 0.55 s after an hour off instead of 0.70, 0.59 s after switching off on
  Casio's HOME instead of 0.74, 2.19 s after a battery change instead of 2.34. A short off in CG100+ stays at 0.04 s.
- **Leaving CG100+ gives the same Casio HOME as a normal start.** 20 Casio apps opened from it, five screens each, are the same
  picture for picture. So are a changed setup, a graph, Python and Auto Power Off, and what HOME keeps in memory.
- **Leave CG100+, switch off, press ON: CG100+ again**, by the same straight way.
- **It is as safe as before.** A missing or damaged file, a crash, or DEL held at ON gives Casio's HOME, lit. Old and new parts
  still work together in all eight mixes.
- **It needs the new OS image flashed**, the same one 2.0.0 needs anyway. **Nothing here has run on a real calculator.**

One choice for Sayer, best made before the 2.0.0 image is final: ON with a USB cable in (section 5).

![ON, before and now](../shots/v200direct/start.png)

(OLED: [start-oled.png](../shots/v200direct/start-oled.png). "v200boot" is the start as it was before this job.)

## 1. How it works now

Casio's start-up calls a small routine when it has finished its own preparations and is about to go to HOME. Casio Unlocked already
had a hook there. Until now the hook only posted a key; HOME came up unseen, took the key and ran the loader. Now the hook
runs the loader itself. When CG100+ is left, the hook returns and the OS goes on to HOME as at any start.

Three ways were weighed:

| way | verdict |
|---|---|
| **the hook runs the loader, just before HOME** | **chosen.** Files, settings, clock and keyboard are ready, it runs on the same stack as from HOME, and what comes after is the OS's own next step |
| earlier, before the OS checks its own image | no. It would save 1.3 s after a battery change, but that check is the only one that finds a bad flash, and the storage isn't ready |
| starting without Casio's OS | no. Files, USB, switching off and the battery reading are all the OS's work |

### What the OS does first, and why it stays

| step | time | stays or goes |
|---|---|---|
| system start: clocks, ports, screen power | 0.09 s | stays, everything needs it |
| opens the storage (twice after a battery change) | 0.5 s, 0.3 after an hour off | stays: a wrong table here loses files |
| adds up its own image, only after a battery change or reset | 1.3 s | stays: the only check of a flash |
| clears the Casio apps' 3.1 MB of memory | was 0.11 s, **now 0.03** | stays, made faster: Casio's apps expect it |
| settings, clock, screen, battery type, a look over Main Memory | 0.04 s | stays: switching off, the battery and saved settings use it |
| low-battery message | none normally | stays: you should see it |
| **the hook: loader, CG100+ read in** | 0.06 s | |
| **CG100+ to its first screen** | 0.07 to 0.11 s | |
| the apps' stack; HOME: title, icons, cursor, the app of the last off | was 0.07 s | **moved: only when CG100+ is left** |

CG100+'s calls into the OS (files, switching off, battery, USB, OS Update) were checked against what HOME sets up. They look at only
three things, and the hook sets those as HOME does and puts them back, except that the keyboard stays on:
- "HOME is running". Without it, the HOME key in one of Casio's own boxes over CG100+ would start a second HOME.
- The keyboard switched on.
- The status bar switched on. Without it, the bar behind Casio's USB box over CG100+ was empty. The comparison found this one.

### What was only the cover

| part of v200boot | now |
|---|---|
| the pretend key, and the way it was posted so HOME stayed unseen | **gone** |
| forgetting the Casio app that was open at the off | stays, for a new reason: leaving CG100+ should give HOME, not yesterday's app |
| black instead of white when the screen switches on | stays: it is the OS's own, long before any of our code |
| busy circle off until the first key wait | stays, for the same reason |
| the loader painting black | stays (5 ms), for calculators with an older image |

## 2. Times

Emulator, the same CG100+ build with both images, 5 ms steps, Start in CG100+ On.

| ON after | v200boot | now | OLED before | OLED now |
|---|---|---|---|---|
| a battery change or reset | 2340 ms | **2190** | 2390 | **2240** |
| an hour off in CG100+ | 695 | **545** | 695 | **545** |
| an off on Casio's HOME, short or long | 735 | **585** | 790 | **635** |
| an off in a Casio app, short or long | 735 | **585** | 785 | **635** |
| a short off in CG100+ | 35 | **35** | 35 | **35** |

v200boot's own report says 2410 and 820 ms: CG100+ itself has become quicker since. With Start in CG100+ Off, Casio's HOME is
sooner too: 2080 ms instead of 2165 after a battery change, 480 instead of 560 after an hour.

About 70 ms of the gain is HOME, about 80 ms the faster clearing. The clearing is Casio's loop with four words a turn instead of one: eight
instructions changed in place. Both loops were run on the same filled memory and leave the same. On the real calculator its share
may be smaller, because memory itself is slower there than in the emulator.

**What is left, and could it be less?**
- **The 1.8 MB of CG100+ (50 ms).** It has to be in memory before it can run. The way to less is a smaller core.
- **The storage (0.3 to 0.5 s).** Casio's code, and the students' files are in it. Not worth the risk.
- **CG100+'s own 70 to 110 ms.** Unpacking its text and pictures. That is v200core's ground.

## 3. After CG100+ is left

The comparison is with the same calculator started by the OS's own routine, without the hook:
- HOME itself, and what it keeps in memory: state, cursor, list of apps, the app to open again.
- The whole memory and the device registers were compared once by hand. What differs is scratch: file buffers, stack
  leftovers, and the memory add-ins run in, which is the same after opening CG100+ from HOME.
- 20 Casio apps: the app's first screen, a key or two in it, its TOOLS menu, and HOME afterwards. The 21st icon, Exam Mode, was left
  out: nothing about Exam Mode is touched here.
- Setup changed in Calculate and seen in Equation, a graph drawn, Python, Auto Power Off by itself.
- Casio's USB box over CG100+: the same picture, HOME and BACK keys in it, then an off, ON and out to HOME.

**An add-in that asks for one of Casio's apps** (CG100+ itself no longer does) has no HOME to ask yet when it was started by ON. The loader
notes the name, lets HOME come up, and opens the app from there. TOOLS on HOME goes back to the add-in, as before.

## 4. If something is wrong

All cases of v200boot's table give the same result, up to 0.1 s sooner: loader missing, cut, damaged, not a loader or empty; start file
missing, damaged or naming nothing; CG100+ missing, cut, not an add-in, crashing or returning at once. Each is Casio's HOME, lit,
and it takes keys. A CG100+ that hangs before it draws is black with the backlight on, and RESTART with DEL held is the way out.
The OS's own start error still shows.

**DEL at ON may not have worked on the real calculator in v200boot.** The keyboard needs up to 25 ms after being switched on before it
sees a key, and v200boot looked after a few microseconds. The emulator sees a key at once, so it can't show this. DEL is now
looked at twice, the second time when CG100+ is read in, about 60 ms later.

**OS 02.00 (model 875)** now runs in the emulator too, with its panel black but its screen memory readable. The straight start works, and HOME
and 20 apps after it are as after a normal start. The suite repeats this with four apps. Every changed byte is also proved in both OS versions.

**CG100+'s kept screen.** CG100+ keeps the screen of a long off in memory behind the loader. A first version of this loader was 376 bytes
too long and wrote over it, which cost 45 ms and showed nowhere else. The loader is now 1 KiB shorter than that and its build
stops if it ever reaches that memory again.

## 5. ON with a USB cable in: a choice

Today a cable in at ON means Casio's HOME, not CG100+, because right after a flash the installer needs Casio's "Select Connection Mode"
box. That is unchanged.

**Can CG100+'s own box take over once v200cable is in? Yes, but only for a CG100+ that has it.** After the first flash there is no CG100+ on
the calculator, and after an update from 1.0.x there is an old one that doesn't ask at start. In both, Casio's HOME must still come.

So the way is a mark that the new CG100+ writes in its start file (the entry has an unused field) and the hook reads: "I ask about the
cable myself". Without it, all stays as now. It is a few instructions, but they are **in the OS image**, so to have it in 2.0.0 it must be
decided before that image is final. My recommendation: do it with v200cable, once its box has worked on a real calculator.

## 6. How it was checked

- `cgos/tests/v200boottest.py`, 176 checks (it had 137), all pass. New: HOME's code does not run before CG100+ is left; HOME
  and the apps after it; the USB box; the hand-over; the cable; OS 02.00. Its time limits are tighter: 2350 and 700 ms, not 2600 and 1000.
  One old check now also accepts CG100+ 1.0.3's own first 4 ms after a short off, a battery icon on black.
- `cu-loader` `tests/run-all.sh`: all 8 PASS. The hook, the loader's start, DEL seen late, the hand-over and both clearing loops
  are run for both OS versions.
- The emulator driver `v103power_emu` has two new steps, `until` and `dump`.
- Not possible in the emulator: a computer at the other end of the cable, the box that opens on Casio's HOME when the cable goes in, and the
  keyboard's 25 ms.

## 7. Branches and notes

Nothing was flashed, copied to a calculator, pushed or published.
- `cg100-addins` `v200direct` (this one).
- `cu-loader` `v200direct`, worktree `~/dev/cu-loader-v200direct`, from `v200core`. **The 2.0.0 image and mpm.bin must be built from
  it.** Image and loader should go out together; mixed they work too.
- No inbox note was found (looked for before each big step). Nothing for Criftal.

## 8. To look at on the real calculator

In DEVICE-TODO.md under `v200direct`, after the new image is flashed. First of all: ON after a battery change, DEL held at ON, then leaving
CG100+ and opening every Casio app.
