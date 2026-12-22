# v110fixes: what Sayer found on their calculator, 21 Dec 2026

Branch v110fixes, main merged up to ec539a79 (v110merge2, v110geom, v101geom2, v110conic). No other repository was
changed: no v110fixes branch exists anywhere else, and the installer payload needs no new CUHOOKS.BIN (CG100+ writes
that file itself).

**What is not proven:** the freeze was found in the code and shown on a simulated USB host. It has not been seen to
happen, or to be gone, on the calculator. cgemu has no USB host. DEVICE-TODO has the checks.

## 1. HOME's search hint

* Was: v110search's magnifier and "CATALOG" in HOME's status bar.
* Now: gone. HOME's bar is Casio's, pixel for pixel. CATALOG on HOME still opens the search.
* The tour's second page keeps "[CATALOG] On HOME: search, like tangent". Every new user passes it unless they press
  Skip. The tour's version number is unchanged, so it shows again for nobody who finished it.
* Checked: v110fixtest compares the bar with + off in Light, Dark, OLED and Full Screen, and opens the search.

## 2. Full Screen in the tour

* Was: no such choice.
* Now: "Your first choices" has Theme, Full Screen, Power Mode, Start in CG100+, Question on HOME, then Start. Full
  Screen is On when there is no CG100P.CFG. With one, its value is kept, On or Off. It is the same setting as Display
  Settings' Full Screen.
* The simulator keeps it Off unless SIM_FULLDEF=1, so no other suite's frames moved.
* Checked: onbtest (174, was 160): new setup, switched off, an existing file with it off and on.

## 3. Copying your own calculation

* OS 02.20 in cgemu: UP lights the calculation; OK only puts the light out; SHIFT 0 does nothing there. With + off
  CG100+ does exactly that.
* With + on: OK puts the lit calculation in the input line, at the cursor, and in the clipboard, as OK on an answer
  does. SHIFT 0 on a lit calculation or answer opens Clipboard > Copy, and SHIFT . then pastes it at once.
* Calculate is the only app with a history (Base-N has none). The giac build uses the same code.
* Checked: v110fixtest: 9x9x9 EXE UP UP, OK, EXE; edited to 648; pasted in a new Calculate line, Graph&Table and
  Equation's Solver; fractions. Help says it in one line; HOME's search COPY finds it.

## 4. The white line under Vector

* Cause: Casio's tab bar picture ends one row early. Its last row is the page's white from the active tab on. In a dark
  theme that row was drawn in the page's lit colour.
* Now: in every theme that row belongs to the bar. Light is untouched (it is Casio's own picture).
* Also fixed, same place: in Casio's frame a dark theme's tab bar went pale behind a popup.
* Checked: v103themetest (123, was 111) looks for a light run on the bar's last row in every theme, in the apps with
  tabs, Full Screen on and off. It fails on main.

## 5. The freeze

* Most likely cause: Casio's OS must never run while the USB module is powered. CG100+ asked "is a host connected",
  which is false while a computer is still asking who the calculator is, and after every return from the OS. So the
  battery reading (every 10 s), a file save or the power-off could enter the OS in the middle of that.
* Every OS call also closed the link and opened it again at once. That is the 28 reconnections in the HP's log, and each
  one was another chance to hit the first fault.
* Closing the link could also wait for ever if a transfer had been cut off.
* It fits what was seen: a dimmed last picture, SHIFT AC dead, USB errors on a half-finished reconnect.
* Now (lib/linkplan.h): everything that enters the OS holds the link closed first, going by "is the module powered". An
  unused link stays closed after an OS call and opens again only after 10 s without a key, waiting longer each time
  (20 s up to 5 min). One in use is back within half a second. Transfers give up after 2 s.
* A hang now leaves its name for the error log ("stopped in: the USB link"), with no flash writes while idle.

One simulated hour each, the real lib/remote.c on a host that connects like the HP:

| | main: openings | main: OS run with USB powered | now: OS run with USB powered |
|---|---|---|---|
| a save every 30 s | 120 | 19 | 0 |
| a host still connecting | 67 | 71 | 0 |
| a link in use | 61 | 60 | 0 |
| a charger | 40 | 120 | 0 |

* Checked: v110linktest (31) for the above. v110idletest (54) in cgemu, with no computer attached: HOME, Calculate,
  Graph&Table, Display Settings, the tour's last page, Power-off Effect Off and Casio, and the giac build in HOME and
  Calculate; each left 40 s, 6 min and 11 min, then a key, SHIFT AC or ON.
* The same cases on v110conic's builds (main's code) in HOME, Calculate and Graph&Table, normal and giac: no freeze
  there either. So cgemu cannot reproduce it, and idling alone, without a computer on the cable, is not the cause.

## 6. Settings where Casio would put them

| Setting (was in System > CG100+) | Now in |
|---|---|
| Theme, Full Screen, Power-off Effect | System > Display Settings |
| Large Text, Colour-blind Safe, Question on HOME | System > Display Settings |
| Power Mode, Start in CG100+ | System > Power Properties |
| Battery Warning | System > Battery Settings |
| Answer Form, Unlimited Integers, Exact ln and e, Error Reasons, Lowercase Letters | Calculate > SETTINGS, after Casio's nine |
| giac Digits (giac build, Advanced only) | Calculate > SETTINGS |
| Level (giac build only) | stays: System > CG100+ |

* The normal build has no CG100+ page any more: System ends at User Name, as Casio's.
* Typing a setting's full name in search now lists it first, with its page. Some names were not on the first screen
  before.
* Saved values are kept: v110fixtest pins every value's place in CG100P.CFG. With + off each page has Casio's rows only.
* Also fixed: Help's status bar said Rad in Degree.

## 7. Inbox: power-on flash

* Cause: when it is switched on, the OS paints its area white and lights the backlight about 30 ms before CG100+ is back.
* Now: those two OS steps run from a checked copy in RAM, with a black fill and the backlight off. CG100+ lights it
  once its own screen is up. If any OS byte differs from 02.20's, or the loader gives no RAM for it, the OS's own
  power-off is used and the flash stays.
* Checked frame by frame in cgemu: from ON the first thing seen is the screen that was left, at 40 ms, in all cases above. On main's build the
  same check fails in each of the five cases run: a frame is seen at 5 ms, before the screen at 35 ms.
* **Not fixed: a full start with Start in CG100+ On** (after a reset, or a long off). The OS draws its own white start
  and up to 10 ms of Casio's HOME before any add-in can run. That needs a one-byte change in the OS image, so a
  re-flash: it is ready on cu-loader's branch v103power-reflash, for Sayer to decide.

## 8. Inbox: cg100-remote

* shot sends what the panel shows, in the theme's colours.
* New: ls, get=, rm= and log (CG100+'s error log and the battery log), with --help lines.
* The tool is cgos/tools/cg100-remote. The copies in ~/dev/cg100/bin and on the HP are the old ones and were not
  touched. log needs batlog.py beside it, compressed put= needs lzpack.py.
* Checked: v110linktest runs the tool against the real link code.

## 9. Inbox: User Name

* The OS keeps it in its own flash log and shows it on its power-off message, bottom right. CG100+ kept a separate
  copy nothing read.
* Now CG100+ reads and writes the OS's own record, and its power-off picture shows both lines in Casio's place and
  letters. A name typed in the old CG100+ page is taken over when that page is next left.
* Found while looking at the pictures: a line ending in a letter like O was cut by two pixels. Fixed, with a check.
* Checked: v110ontest (25); the letters compared pixel by pixel with Casio's message in cgemu.

## Suites and builds

`tests/run.sh`: ALL AT BASELINE, 145 suites. The full run had two below: ux6test still took the old way to Error
Reasons, and v1hwtest's four HwBig frames print the first free address (960 bytes later, lib's new state). The route was
changed, the frames re-recorded, and both rerun with the suites edited since; no code changed after the full run but comments.

Baselines raised: opt1test 400, onbtest 174, v1imptest 80, v103themetest 123. New: v110linktest 31, v110idletest 54,
v110ontest 25, v110fixtest 81. None lowered.

Builds, 0 errors: CGOS.g3a 2,091,892 B (5,260 B under 2 MiB, after packing Catalog's help text),
CGOS-giac.g3a 5,179,664 B, hwbig, the code-map test build.

Re-recorded after looking: batlog (2), onb (4), v101index (4), v101set (3), v1giac (2), v1hw (4) and opt1_screens (HOME's
bar, search's page names, System's scroll bar).

## Pictures (docs/shots/v110fixes/, all looked at)

* daily.png: power-off with and without a name, User Name, HOME in five looks and with + off
* on.png: the first frame seen at ON in cgemu, six screens
* tour.png: the six pages, Full Screen on and off, the choices in four themes
* settings.png: every changed page, search, three themes
* copy.png: copying 9x9x9 and pasting it
* tabs.png, tabs-zoom.png: the tab bar before and now

## Inbox notes acted on

All of them: the three on the freeze, link mode / remote, the power-on flash, User Name.
