# v200cable: the USB cable, made calm (CG100+ 2.0.0)

## In short

- **CG100+ no longer plugs itself in and out.** With a cable in on HOME it appeared and vanished at the computer up to 55 times a minute.
  That is what the computer's log full of errors was. It is 0 now: with the settings as they come, a computer sees nothing until you choose.
- **Every step looks like Casio's.** The question is one box that belongs to the screen under it. After the choice you see Casio's own pages,
  the same pixels as from Casio's HOME, with nothing of ours left round or under them. Pictures of before and after are below.
- **The screen says what is true.** A plugged-in cable is called "Plugged in", not connected. CG100+'s own link is off unless you turn it on.
- **OS Update is inside CG100+ now**, in Link and in System > Version > TOOLS. USB Flash is in Link, in the box on HOME and in Add files.
- **Something changes for cg100-remote and the rig:** choose HOME > Link > When plugged in > Remote once on each calculator. Section 6.
- **Nothing here has run on a real calculator.** All of it was checked in the emulator with Casio's OS 02.20, in the simulator, and against a model of a computer.
  The emulator can't show whether the USB Flash drive comes up at the first try. That is the first line of the calculator checks.

## A better path

Two things were built wrongly, and mending each symptom would not have helped:

1. **Nobody owned the cable.** Our link, Casio's USB Flash, the storage calls and the battery readings each switched the USB module by themselves.
   Now `lib/cable.c` owns it. Every call into the OS goes through one door, `cg_os_run()`, and Casio's sessions through one other, `cg_usb_session()`.
   Screen Receiver, the next job, becomes a third kind of session there. How it works: docs/ARCHITECTURE.md, "The USB cable: one owner".
2. **gint left the pull-up on.** After closing, `usb_close()` leaves "I am plugged in" in the registers, and gint puts those registers back after every call into the OS.
   CG100+ now clears them first. The right place is gint itself. v200real has that change on a gint branch; both can be in at once.

gint also leaves the USB module's clock running after an OS call, as it always has. Switching it off from our side costs 3 ms of work each time, so it was left. A gint that
does not touch a module nobody uses would save that and the clock.

## 1. The cable going in on HOME

- **Was:** CG100+ opened its own link by itself and closed it at every save and battery reading. Through the fault above, the computer saw a device come and go:
  55, 43 and 21 changes in a minute in three runs, often with nobody answering. Casio's USB Flash started in the middle of that.
- **Now:** the box comes once, within 1.3 s, and no device is seen before the choice. BACK closes it, and it stays away until the cable has been out.
  Pulling the cable out while the box is up closes it.
- **Checked:** v200usbtest counts every change of the pull-up, with both builds (normal and giac), light and dark, Full Screen on and off.

## 2. How it looks

- **Was:** Casio's pages were drawn over ours. In Full Screen and in dark themes, parts of our screen stayed round and under them.
- **Now:** the page is emptied to Casio's own before Casio draws, and ours comes back whole afterwards.
- **Checked:** every picture sent to the panel between the answer and Casio's last page was compared with Casio's own HOME doing the same. Below the status bar they are equal.
- The empty page can stand for 0.8 to 1.6 s (in the emulator) while a build with giac is summed up, to see later whether it was replaced. It is clean, but it is a wait.

| Step | Before and after |
|---|---|
| HOME, dark, Full Screen | ![](../shots/v200cable/home-full-dark.png) |
| HOME, dark | ![](../shots/v200cable/home-dark.png) |
| HOME, light | ![](../shots/v200cable/home-light.png) |
| HOME, light, Full Screen | ![](../shots/v200cable/home-full-light.png) |
| Link | ![](../shots/v200cable/link.png) |
| My files, Add files; OS Update | ![](../shots/v200cable/files.png) |
| Link's states (new) | ![](../shots/v200cable/link-states.png) |

## 3. The pull-up only while somebody answers

- **Was:** on during storage calls, battery readings and restarts, with the interrupts off.
- **Now:** off before every call into the OS, at start, at restart, at power off and before a part is opened. A link that a
  computer is using is back at the next key wait. One that nobody uses is back 2 s after the first save, and after each further one later, up to 5 minutes.
- **Checked:** v110linktest runs the real `lib/cable.c` against a model of a computer that enumerates slowly, resets, gives up or never answers, over random orders of cable, keys, saves and calls.
  With the cure taken out, the test fails, as it should.
- **A bound in that test changed:** it allowed 8 openings of an unused link and allows 9 now, because the first pause became shorter (2 s).

## 4. Out, in again, asleep, a charger

- Casio's screens end when Casio ends them. Then CG100+ is back on the screen it was on, with its lit row, and no second box comes by itself.
- With a replaced CGOS.g3a, CG100+ starts again with the new one. If the file was deleted, it leaves for Casio's HOME.
- A charger or a sleeping computer looks like "Plugged in". CG100+ can't tell them apart from a computer before you choose, so it does not claim to.
- **Checked:** v200usbtest walks random orders of cable, keys and choices, and compares the screen and the keys afterwards.

## 5. The words

- Link: "Not connected", "Plug in the USB cable", "Plugged in", "Remote: not connected yet", "Remote: connected".
- "When plugged in" has three choices: Ask (as it comes), Nothing, Remote (cg100-remote).
- OS Update opens Casio's page at once and needs no cable first, as in Casio's System app. AC leaves it; Casio's code takes about 6 s for that.
- With the + off, everything is as Casio's.

## 6. What changes for others

- **cg100-remote and the rig:** CG100+ opens its link only with Link > When plugged in > Remote. cg100-remote says so when it finds no calculator. With Remote on, the box does not come.
- **The USB log:** `cg100-remote log` ends with the last things the cable did ("12.3 s ago: link opened"). It is in RAM only; nothing more is written into CG100P.LOG.
- **The installer:** nothing has to change. Its steps ask for USB Flash on the calculator's screen, and that is what the box offers. It used to notice CG100+'s own link and ask to leave CG100+
  first; with the settings as they come that no longer happens.
- **Other repositories:** none touched.

## 7. Cost of waiting

v200powertest passes with its numbers unchanged: HOME looks at the cable once a second, as before. Its cable check now counts our box, since Casio's is no longer opened there.

**Size:** this job adds 2,916 bytes to CGOS.g3a (1,819,948 of 2,097,152), within what the size suite allows.

**Memory:** the owner of the cable and its log take 768 bytes of static RAM in every add-in made with the base. The test add-in HwBig prints where its free
memory starts, so its four recorded screens were taken again; that address (and the KB free that follow from it) is the only difference.

## 8. What stays open

- **The drive itself.** The emulator's computer gets no answer from Casio's USB Flash code, on Casio's own HOME either (error -110 in both). So "the drive is there at the first try" is unproven.
- With Remote on, the emulator's computer sees CG100+'s link set up within 150 ms. A real cable, its bouncing plug and a real computer's timing are not in that number.
- Casio's own OS Update turns its connection off and on every few seconds while nothing answers. That is Casio's code, and the same from Casio's System app.
- v200real's fix for a computer's request sent twice is in gint, and not in this build yet.
- **Started by ON (v200direct):** CG100+'s box and Casio's USB Flash page are the same after such a start as in a CG100+ opened from HOME's list (v200boottest, 1 check more).
  A cable that is in while ON is pressed still means Casio's HOME. v200direct offers to let CG100+ ask there too; that is a change to the OS image, best made once
  this box has worked on a real calculator. Not done here.
- The checks for a calculator are in the maintainer's list, the drive first.

## Notes from Sayer acted on

- "Jank" meant the look: section 2, with before and after of each step.
- The link came and went for minutes while the screen suggested USB Flash: sections 1 and 5.
- USB Flash, OS Update and Screen Receiver inside CG100+: the first two are in; Screen Receiver has its place ready for the next job. System > Version > TOOLS opens the same OS Update as Link.
- v200power's change is merged, and its cheaper wait is used for every wait on the cable.
- v200real's registers are in `lib/cable.c`; its gint changes come with the toolchain.

## For Criftal

Nothing.

## For the SDK

New: `lib/cable.c`, `lib/cable.h`. Changed: `usbflash.c/.h` (`cg_usb_session(kind)`), `remote.c`, `linkplan.h`, `files.c`, `osuser.c`, `battery.c`, `power.c`, `cg.h`.
An add-in that does not define `cg_link_wanted()` keeps its link on, as before.
