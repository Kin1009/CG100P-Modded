# BOOT2: no white at power-on, CG100+'s own power-off, and a Boot Screen setting

Branch boot2, from main 1ca541d. From Sayer, 8 Dec 20:51, on build d1aac83: "the poweroff is still the vanilla one,
and theres a tiny white flash right when boot happens". The boot screen itself ("heat") is unchanged.

**Inbox notes.** I acted on the one note in ~/dev/cg100/inbox-boot2.md (Sayer, 21:01). It asked for a way to turn
the boot screen off: "Boot Screen: On/Off", default On, next to Start in CG100+, saved like SI_BOOTSTART, tested in
both states. That is section 3. I read the inbox again before the calculator build and before this report; nothing
else had come in.

**Results:**
- **Suites: ALL AT BASELINE.** Every suite in tests/run.sh is at baseline.
- **New test: tests/boot2test.py, 59 of 59.** It is in run.sh's list through baseline.txt.
- **Four older tests were changed.** Each checked the old code by its exact text or file layout. Each now checks the
  new route, and no test has fewer cases (section 5).
- **Calculator build: 0 errors.** The files this job changed give no warnings. CGOS.g3a is 1,497,764 B, under 2 MiB.
- Nothing was flashed, copied to a calculator, pushed or released.

## 1. The white flash at ON

### What was wrong: found in the OS's code, not guessed

I disassembled the stock 02.20 image (cu-loader testdata, with the same tool pwr1test uses). On ON, PowerOff
(0x80306F50) runs its wake, 0x80307420, before it returns to CG100+:

1. Display off and on, the LCD hardware reset (0x80074E22) and the port set-up.
2. **LCD init with 1 (0x80073FB0(1)).** On the new panel this init also sets the backlight duty to 0xD2, so the
   backlight is lit. Then its tail (0x8007405C) does three things:
   - fills the whole panel (0..395 x 0..223) **black**: 0x8007BA80(0, 4);
   - fills **6..389 x 0..215, the OS's own 384 x 216 screen, white**: 0x8007BA80(-1, 3). The colour is the
     constant `mov #-1,r4` at 0x8007406C. The fill goes by DMA straight into the panel's memory (0x8007C57A), not
     through any VRAM;
   - draws the frame (0x8007C4E0), then **Display ON** (0x800747F6: command 0x29, then a wait of 20 delay units).
3. The user's backlight level (0x80074A7E).
4. The rest of PowerOff, then the return.

**PowerOff(1) puts nothing over that white.** PowerOff(1) is the call with the off message, which CG100+ used.
Only PowerOff(0) ends with Bdisp_PutDisp_DD (0x8007B4DE, at 0x80307348).

**Then boot1 took a while to draw.** Back in CG100+, boot1 did all of this before anything reached the panel: the
TLB repair, the link, a key scan, the backlight, the battery, a copy of the 177 KB screen, then the boot's first
frame (about 1.46M SH-4 instructions, about 12 ms at 118 MHz). All that time the OS's lit white rectangle, in its
black border, was on the panel. **That is the flash.** Before boot1 nobody could see it, because the screen that
came next was CG100+'s own, which is mostly white.

**What the brief's guesses came to:**
- **VRAM:** this white comes from no VRAM, so making the VRAM black cannot change it.
- **Backlight:** it cannot be kept dark through the wake. The OS's level setter clamps the level to 1..5, and level
  1 is still lit.
- **The OS paints first:** yes. It paints the white itself, with a constant, before CG100+ has control.

### What changed

- **Black the moment PowerOff returns.** lib/power.c has a new hook, `cg_power_wake`. It runs right after
  gtlb_repair() (add-in RAM is readable again) and before the link, the keys, the backlight, the battery, the copy
  and the first boot frame. CG100+ uses it to send its VRAM, black by then, to the panel past the theme
  (__real_dupdate).
- **The OS's own last frame is black too.** Before the off CG100+'s VRAM is made black, so the OS screen that
  lib/power.c fills from it is black. The off is now PowerOff(0) (section 2), which puts that screen on the panel at
  its very end. So the OS itself also covers its white with black.
- **What is left: the OS's own window.** It runs from its Display ON to its last PutDisp, inside PowerOff, before
  CG100+ runs. It is at least the 20-unit wait after Display ON. If a unit is 1 ms (~/dev/cg100-bl/REPORT.md calls the
  unit a guess), that is about 20 ms. Before boot2 the flash was this window plus all of CG100+'s part above.
- **So the flash is shorter, not proven gone.** Only the real calculator can say whether 20 ms of white is still
  seen. One DEVICE-TODO line asks exactly that.
- **Removing it completely needs the OS changed.** That is one instruction in the Casio Unlocked image, `mov #-1,r4`
  -> `mov #0,r4` at 0x8007406C, so the wake fills its area black. It would also change Casio's own wake to black
  before its screen, which nobody would notice in practice. I did not do it: the brief says not to patch the OS. It
  is Sayer's call.

### How it was checked (boot2test "os", "off")

- **The OS facts, from the 02.20 image (8 checks):**
  - the wake runs LCD init with 1, before the backlight level;
  - the fill order (black area 4, white area 3, the frame, Display ON);
  - area 3 is 6..389 x 0..215;
  - the fill goes by DMA to the panel;
  - Display ON waits 20;
  - PowerOff(0) copies the applied backlight level over the user's, and the message path does not;
  - PutDisp at the end happens only for r4 = 0;
  - the off message clears the screen and puts it up.
- **The sim models PowerOff's frames as read above** (SIM_FRAMELOG: one line per frame, SIM_FRAMEDIR: PPMs). On
  SHIFT AC then ON, from the off to the boot's first frame the panel gets only these frames:
  - the OS's wake paint;
  - the OS's black screen;
  - CG100+'s black, the moment PowerOff returns;
  - the boot's first frame, which has no white.

  No white pixel appears anywhere in that stretch except the OS's own wake paint. After the boot, the screen is the
  one from before the off.

## 2. CG100+'s power-off picture

### What was wrong

SHIFT AC and Auto Power Off showed the OS's off. Its off message (0x8030753E) saves the OS screen, clears it white
(Bdisp_AllClr_VRAM), draws its picture and shows it for about a second: "the vanilla one".

### What changed (src/boot.c, boot.h, keywait.c, theme.c, lib/power.c)

It is the boot backwards, in 0.94 s, in the boot's own renderer, colours and quality:

| time | what happens |
|---|---|
| 0-220 ms | The screen, as the theme shows it, cross-fades into the mark at rest (the boot's still picture: red C, white "CG100", red +). |
| 220-820 ms | The boot from its still picture back to 0 ms, twice as fast. The letters go, the + first, sinking as they fade. The glow goes down, the stripes go back up, the sheen crosses back. The C turns away edge-on and recedes. |
| 820-940 ms | What is left fades to black. The last frame is exactly black. |

How it is drawn:
- **The mark at rest** is drawn whole into VRAM first (about 20 ms, while the screen still shows).
- **The cross-fade** is mixed row by row from the kept screen copy and that VRAM. It goes to the panel through
  theme.c's DMA strips (new theme_send_rows), so it needs no second 177 KB buffer.
- **The backwards part** uses boot_frame's dirty boxes, as the boot does.

**Then the save** (it used to come before the off, so the picture now starts at once). Then the OS's real off:
**PowerOff(0)**. That is the same function as before, without its message: BAT2's off for dead batteries. After a
black picture, the message would have been a white screen for a second.

**One side effect of PowerOff(0), found and guarded.** It begins with "user backlight level = applied level"
(0x80306FFC..0x80307006). The message path does not do this. CG100+'s dim writes 0 into the applied byte
(lib/backlight.c apply()), and Auto Power Off nearly always comes after the 30 s dim. So the student's Backlight
Level would have come back as 0. lib/power.c now makes the two bytes agree before the switch, for PowerOff(0) on
02.20 only. This also fixes the same latent fault in BAT2's dead-battery off.

**Keys:**
- **SHIFT AC:** keys are not looked at during the picture. Off means off, and nothing pressed is typed.
- **Auto Power Off:** any key stops it at once. The screen comes back lit, the key does what it does (handed on like
  the boot's key), and the idle time starts again. ON stops it and types nothing.
- **In the sim,** a key written `!KEY` is one pressed while the picture plays. A key without the `!` comes after
  the off, so the older suites' "PAUSE=600000 ON" means what it meant.
- **Dead batteries:** no picture, as before. The OS's quiet off now runs over a black screen.
- **With the extras off:** exactly the OS's off, as before: PowerOff(1) over a copy of the screen, no picture, no
  boot.

### How it was checked

**boot2check.c (render: 10 checks, 12 cases in boot2test with the build and the count):**
- the cross-fade is the screen exactly at 0 ms, between the two after that, then the mark;
- the backwards part drawn by changes equals it drawn whole: within 1 step at 16 ms frames, 2 at 37 ms;
- every pixel is black at the end, for 5 different frame steps;
- it starts on the mark when there was no memory for the screen copy.

**The sim frames (off, keys, vanilla):**
- the first frame is the screen exactly, including its SHIFT indicator, and also in the Dark theme;
- the picture passes through the mark at rest: the C red, the wordmark white, the + red;
- then the C is small, with no white;
- 60 frames, 0.94 s, the last one black;
- PowerOff(0) runs over a screen with 0 of 82944 pixels lit;
- the order is the picture, then the save (FILE WRITE), then the off;
- from HOME as well;
- Auto Power Off: it plays, then the off at 10 min;
- stopped by a key: no off, and the screen equals "dimmed, then the key";
- stopped by ON: nothing typed, and no off straight after;
- the off comes again 10 min after the key;
- a key during SHIFT AC's picture changes nothing;
- dead batteries: no picture, and a black OS screen;
- with the extras off: the OS's frames only.

I looked at a contact sheet of every second frame before settling the timings.

## 3. Boot Screen: On/Off (Sayer's inbox note)

**What changed:**
- **SI_BOOTSCREEN** is appended after SI_LOWER (FACTORY = 1, On). An older CG100P.CFG has one value fewer and
  loads with it On.
- **System > Power Properties** has a fourth row, "Boot Screen:", Off/On, in Casio's list popup, like Start in
  CG100+. It shows only with the extras.
- **The page scrolls.** Four 48-px rows do not fit, so with the extras the page shows three and scrolls a row at a
  time. It uses the System Manager's scrollbar, with the thumb now in proportion: 112 px for 3 of 4.
- **Casio's own two rows** (extras off) are unchanged; bat1test still compares them with the real OS.
- **Off means:** no boot screen after ON or at a power-on start, and no power-off picture. The off is the OS's own,
  PowerOff(1) over the screen, as before boot2.
- **Still no white flash with it Off.** The wake hook puts the screen back, as the theme shows it, the moment
  PowerOff returns, instead of waiting for the rest of CG100+'s wake-up.

**How it was checked (boot2test "setting", 13 checks):**
- the novice route from HOME (TAN, 5 DOWN, OK, UP) shows Boot Screen On;
- 3 DOWN and UP reach the same scrolled page;
- the scrollbar is there;
- with the extras off, two rows;
- Off is kept in CG100P.CFG;
- Off: SHIFT AC gives the OS's off message and PowerOff(1) over the screen, with no picture;
- Off: the frame put up at wake is the screen, with no boot after it, also in the Dark theme;
- Off: Auto Power Off the same, and no boot at a power-on start;
- On again brings the picture back;
- a CG100P.CFG from before the setting loads with it On.

## 4. Simulator (cgos/sim/sim.c)

- **os_hw_off models the OS's PowerOff frames** for SIM_FRAMELOG: the off message (r4 = 1), dark, the wake paint,
  and PutDisp (r4 = 0). It logs "OS PowerOff(r4): its screen N of 82944 pixels not black", then runs the wake hook.
- **gint's VRAM is now kept across the off,** as on the calculator. The OS never touches it. The dark dump for a
  script that ends while the calculator is off stays.
- **New:** sim_frame / sim_frame_shown, and sim_off_key_next (the `!KEY` convention).

## 5. Tests changed (same number of cases)

- **pwr1test** "os_hw_off tries the OS's power-off first" and **bat2test** "the dead off is PowerOff(0)": both
  matched the literal `cg_power_off_with(!off_quiet)`. They now check `cg_power_off_with(os_power_off_message())`,
  and bat2test also checks that dead batteries still mean no message (`power_off_quiet = own || off_quiet`).
- **boot1test** "nothing when the extras are off": it matched `if(!os_extras) return;` in os_boot. It now checks
  `os_boot_screen()`, which is the extras and Boot Screen.
- **ez3test** "lower-oldfile" and "lower-savedoff": they edited "the last value" of CG100P.CFG as if it were
  Lowercase Letters. Boot Screen is last now, so they take Lowercase Letters' place from settings.h's list. Before
  this fix, savedoff failed and oldfile passed without testing what it says.
- **No reference frames were re-recorded.**

## 6. What only the calculator can confirm (DEVICE-TODO.md, "boot2:" lines)

- whether any white is still seen at ON;
- the picture's look and smoothness;
- Auto Power Off: plays, is stopped by a key, comes back 10 min later;
- keys during SHIFT AC's picture;
- the Backlight Level kept after a dimmed Auto Power Off;
- Boot Screen Off: Casio's off, the screen at once on ON, the Dark theme;
- the scrolling Power Properties page;
- the theme at the start of the picture;
- the remote reconnecting.

pwr1's first watched line now says it applies with Boot Screen Off.

## 7. Files

- **lib:** power.c, power.h (cg_power_wake, the level guard).
- **cgos/src:**
  - boot.c, boot.h: the power-off renderer and player;
  - keywait.c: power_off, the wake pictures, os_boot_screen;
  - theme.c: theme_send_rows;
  - os.h;
  - settings.c, settings.h: SI_BOOTSCREEN;
  - sysapp.c: the fourth row, scrolling.
- **cgos/sim:** sim.c.
- **cgos/tests:**
  - boot2test.py and boot2check.c (new);
  - baseline.txt (boot2test 59 59);
  - pwr1test.py, bat2test.py, boot1test.py, ez3test.py.

## 8. North star note

This job is about looks and calm: priority 5, with a little of 8 (no surprise flash). No answer, wording or Casio
screen changed.
- With the + toggle off, the off and on are exactly the OS's.
- With it on, Casio's Power Properties rows are untouched; CG100+'s own rows are added below them, as Casio's
  patterns allow.

The trial rules did not get in the way.
