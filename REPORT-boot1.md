# BOOT1: CG100+'s boot screen, and "Start in CG100+"

Branch boot1, from main a6bc7fc (after pwr1). Sayer, 8 Dec 16:53: "a custom 3d cg100+ boot screen that looks super
high quality and clean".

No inbox notes came in. ~/dev/cg100/inbox-boot1.md never existed: I checked before the renderer work, before
the calculator build and suite run, and before this report.

Results:
- **Every suite in tests/run.sh is at baseline (ALL AT BASELINE).** The new tests/boot1test.py passes 56 of 56
  and is added to baseline.txt.
- **The calculator build has 0 errors.** No warnings come from the files this job touched. CGOS.g3a is
  1,488,704 B (pwr1: 1,475,088 B, so +13.6 KB: the renderer and its 7 KB of shapes), under 2 MiB.
  The hello add-in still builds on the changed lib.
- **The loader side of "Start in CG100+" is a plan, not code.** It is on cu-loader branch boot1
  (PLAN-boot1.md, 1 commit on exam-lock). Section 4 explains why. cu-loader's tests/run-all.sh passes
  7 of 7 there; no loader code, blob or OS image was changed.
- Nothing was flashed, copied to a calculator, pushed or released.

## 1. The boot screen (src/boot.c, src/boot_geom.h, tools/mkboot.py)

**What was wrong:** CG100+ had no boot screen. Switching on after an off from CG100+ showed the last screen
straight away.

**What changed.** The intro runs about 1.5 s on black, on the whole 396x224 panel, rendered live each frame in
fixed point (no float, no picture):

| time | what happens |
|---|---|
| 0-880 ms | The C of the Casio Unlocked mark (from ~/dev/casio-unlocked/icon's casio.svg) turns in as a solid extruded in 3D: from 78° edge-on and tipped back 21° to face-on, coming closer (ease-out cubic). |
| 200-1100 ms | A soft red glow comes up behind it. |
| 520-1140 ms | A sheen crosses its face. |
| 880-1130 ms | Scanline stripes come down the C. |
| from 600 ms | "CG100" (Michroma, white) and a red "+" rise 6 px into place, letter by letter, 60 ms apart. |
| at 1200 ms | Everything stands still. |
| last 150 ms | A cross-fade into the screen that comes next. |

Colours are the brand's: black, white, red #ff1a08. Any key ends it at once.

- **Shapes**: tools/mkboot.py makes boot_geom.h, about 7 KB:
  - the C, flattened from the SVG to 98 points;
  - the 6 glyphs, emboldened 0.45 px;
  - a sine table and a Gaussian table.
- **3D**: the C's front and back outlines and one side wall per edge are turned and projected in
  perspective. Faces turned away are dropped and the walls are drawn back to front. The walls are lit
  (Lambert); the front face has a slight top-to-bottom fall-off.
- **Anti-aliasing**: 16 samples a pixel (4 sub-rows × 4, every sample at its own x, so every edge has 16
  levels). Every sample has exactly one owner, so shared edges leave no seams.
- **Dither**: an ordered 4×4 dither into RGB565, so the glow and the sheen have no bands.
- **Speed**: each frame redraws only what changed. On the calculator that box goes to the panel: whole rows
  by DMA, a narrow box by CPU.
- **How I judged the look**: from frames rendered to PNG (contact sheets of every 60 fps step). Each change
  below was made after looking at them:
  - a start angle that never shows the C mirrored;
  - bolder letters (Michroma's hairlines broke up at 26 px);
  - a hand-made + (the font's was thin);
  - the stripes coming in after the turn, not during it.

**Speed on the calculator's CPU.** The real frame rate cannot be measured here (no calculator attached:
DEVICE-TODO). Instead I ran the SH-4 build of boot.c in cu-loader's SH-4 interpreter (extended with the
instructions gcc uses) and counted instructions per frame:

| frame | before speed work | now |
|---|---|---|
| first frame (clears the panel) | 1.34M | 1.46M |
| early turn (16 ms) | 0.88M | 0.99M |
| 400 ms | 1.39M | 1.22M |
| 800 ms (turn + letters + glow + sheen) | ~2.6M | 2.21M |
| 1100 ms | 2.66M | 2.27M |
| still (1216 ms on) | ~0 | ~0 |

The speed work:
- per-row dirty spans;
- a glow look-up table redrawn on a quarter of the rows a frame (at most 1 colour step behind);
- active-edge lists;
- the front face's solid inside filled in runs;
- background runs;
- unrolled sample-buffer clears;
- finished letters not redrawn.

At 118 MHz the worst frames come to about 20-25 ms of drawing plus the transfer to the panel. My estimate is
**30-45 frames a second from 0.6 s to 1.2 s, and faster before.** That is below the 60 the brief aimed for.
The animation follows the clock, so a slow frame never slows it down, only makes it less smooth. The rest of
the cost is spread thin (edge pixels, rasterising, the glow rows, the panel transfer); no single piece would
give a big gain. A DEVICE-TODO line asks how smooth it looks. If it looks jerky, the next steps are a
narrower sheen, glow updates on fewer rows, or a fade without the stripes.

**Theme.** The boot screen is always in the brand's colours: it goes to the panel past theme.c's wrap
(__real_dupdate / __real_cg_update_rect). A red C mapped into Dark or Femboy's palette no longer looks like
the mark, so it keeps the brand colours. The fade at its end goes into the screen **as the theme shows it**
(theme_row of the kept screen), so there is no flash of Light colours.

**How it was checked**: boot1test.py, "render" and "look":
- the renderer alone on the host (tests/boot1check.c): drawn only where it changed, frame after frame, it is
  the picture drawn whole at that moment. Still frames are exact; frames in motion are within 1 colour step,
  at 16 ms and 37 ms steps (85 and 37 frames);
- it stands still before the fade (boot_frame returns 0 and draws nothing);
- the fade lands exactly on the next screen, in uneven steps too, and on black;
- frames from the simulator (SIM_BOOTSHOT=t):
  - almost black at 0 ms;
  - at rest: the C red in its bar, the wordmark white, the + red, the corners black, a faint red glow;
  - the same picture in themes 1-3;
  - moving at 800 ms;
  - mid-fade between the two;
  - the last fade step equal to the screen that comes back;
  - the same picture at a power-on start, fading to black there.

## 2. When it shows (src/keywait.c, src/main.c, lib/sys.c)

**What changed:**
- **After an off from CG100+** (SHIFT AC or Auto Power Off): os_power_off already keeps the screen across the
  OS's PowerOff. After ON, os_boot(keep) plays the boot and fades into that screen, which is then shown as
  before.
- **At a start by the loader at power-on**: main.c calls os_boot(NULL) (fade to black, then HOME) only when
  the loader's info list has **tag 0x20 = 1**. lib's new cg_power_on_start() reads gint_load_info safely:
  - the pointer must be in RAM and aligned;
  - it walks at most 16 pairs and stops at tag 0;
  - anything else means no.
- **A normal start from the Add-ins menu shows none.** Today's loader passes no tag 0x20.
- **With CG100+'s extras off** (Casio's own screens only, SIM_VANILLA) there is none: Casio's OS has no boot
  screen, and the North Star says that with + off it is plain Casio.
- **A key pressed during it** ends it and is **not lost**: the next key wait (both os_key_wait and
  os_key_wait_timeout) returns it first, through the usual filter. So a student who starts typing at once
  loses nothing. ON pressed again only ends it. Keys already held at ON never count.

**How it was checked**: boot1test.py, "when", "keys", "lib" and "src":
- it plays after SHIFT AC + ON, after Auto Power Off + ON, in an app started alone, and every time it is
  switched on;
- none on a normal start, before ON, with extras off, or for any tag value but 1;
- a key during it ends it, and "1, off, on, 2+3 EXE" gives the same screen as "12+3 EXE";
- after it, the same screen as before the off (Calculate; System with its selection; themes 1 and 2);
- cg_power_on_start() compiled from lib/sys.c on the host gives yes only for tag 0x20 = 1 before the end.
  No list, other values, no end, unaligned, or not in RAM all give no.

The older suites that switch off and on still pass unchanged (pwr1test 88/88, inp1test 95/95, bat1test
109/109). In the simulator a key next in the script skips the boot and stays in the script, which is exactly
what handing it on means. Sim time does not move during the boot, so every timed test is as before.

## 3. "Start in CG100+" (src/settings.c/.h, src/sysapp.c)

**What changed:**
- **The setting** is SI_BOOTSTART, added at the end of the saved settings, so old CG100P.CFG files still load.
  It is **Off for a fresh CG100+**.
- **Where it shows**: System > Power Properties, as a third row "Start in CG100+:" with Off/On, drawn and
  picked exactly like Casio's two rows (Casio's list popup). It shows only with CG100+'s extras, as Display
  Settings' Full Screen and Theme do. Casio's own two rows, and bat1test's comparisons of them with the real
  OS, are unchanged.
- **The flag file for the loader**: when the setting is On, CG100+ writes \\fls0\CUSTART.BIN, 32 bytes:
  "CUSTART1" then "CGOS.g3a" NUL-padded. When it is Off, CG100+ deletes the file. The loader cannot read
  CG100P.CFG's format, so it gets this file instead. At each start CG100+ makes the file agree with the
  setting, and writes nothing when it already agrees.
- **Exam Mode and failing safe**: CG100+ never runs in Exam Mode (cg_init), so it never writes the file
  there. The loader plan checks Exam Mode three times and treats any doubt as a normal start (section 4).

**How it was checked**: boot1test.py, "setting":
- the row is there and shows Off on a fresh start;
- it is hidden with the extras off, and DOWN wraps on two rows there;
- opening the popup writes nothing;
- On writes exactly those 32 bytes;
- the setting is kept after a restart;
- Off deletes the file;
- DOWN OK in the popup also picks On, and BACK changes nothing;
- the novice's route from HOME is TAN (System), then 5 DOWN, OK, then 2 DOWN.

## 4. The loader side: why it is a plan (cu-loader branch boot1, PLAN-boot1.md)

**What blocks it:**
- **There is no hook at power-on.** The loader's only hook is the TOOLS case in HOME's key dispatcher, and
  switching on sends HOME no key.
- **PowerOff returns in unsafe places.** PowerOff (02.20 0x80306F50) is called from three places:
  - GetKey's SHIFT AC (0x8022D2CE, literal 0x8022D444), which returns inside whatever app was open;
  - Auto Power Off (0x8029C5EE, literal 0x8029C7F0);
  - HOME's start-up path (0x803A4A12, literal 0x803A4B70).

  The loader loads to 0x8C700000 and gives add-ins RAM from 0x8C200000. Only HOME is known to leave that
  RAM free, so starting the loader where GetKey returns in, say, Python could break things.
- **The cold start after a long off is not found yet.** After about an hour off the OS restarts and opens
  HOME, and the hook for that path still has to be found.
- **The proof standard.** Every existing hook was proved in the SH-4 interpreter on both stock images. A
  power-on hook needs the same proofs and a real calculator before anyone could flash it.

So doing it "safely" was not possible in this job.

**The plan:**
- **Small pieces at power-on.** Swap PowerOff's literal at the GetKey and Auto Power Off sites for a tiny
  blob entry. It calls PowerOff and then only sets a RAM flag.
- **Reuse the TOOLS path.** A second small entry on HOME's GetKey call turns the flag into a TOOLS press, only
  on HOME and only when IsExamMode is 0. The proven TOOLS path then loads mpm.bin in HOME's own context.
- **The loader's power-on mode** reads CUSTART.BIN. A good file starts that add-in with tag 0x20 = 1; any doubt
  returns to HOME with nothing drawn.
- **The cold start**: find HOME's cold-start entry and set the same flag there.

The plan also lists the make-os, sh4 and host tests and the device checks this needs. My estimate is about a
day, mostly reverse engineering and proofs.

**How it was checked:** cu-loader tests/run-all.sh passes 7 of 7 on the branch. That branch is exam-lock plus
the plan only. I disassembled the three PowerOff call sites quoted above from the stock 02.20 image.

## 5. Only a calculator can confirm (DEVICE-TODO.md, "boot1:" lines)

- how smooth it really is;
- the skip key handed on;
- the themes and the fade into them;
- no boot screen on a normal start;
- the Power Properties row and the file on the real storage;
- a long off.

## North Star

- **Novice**: it is one picture that plays and is gone. Nothing to learn, any key gets past it, and no
  keystroke is lost.
- **Casio screens keep Casio's look and keys**: Power Properties keeps Casio's two rows exactly. The new row is
  CG100+'s own, styled the same and hidden with + off.
- **With + off it is plain Casio**: no boot screen and no new row.
- **Fast and calm**: 1.5 s, only when switching on, never on a normal start. It is black, white and red with a
  slow ease and no flashing.
- **Nothing surprising**: it shows only when you switch the calculator on, the screen you left comes back, and
  "Start in CG100+" is Off unless you turn it on.
