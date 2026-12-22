# BOOT3: no power-on screen; a red CRT power-off that can be turned off

Branch boot3, from main f624787. Sayer, 9 Dec:
- "we need to remove our power on screen and only have a power off one, and make ours nicer than it is rn in terms
  of jankness";
- "power-off can also be disabled, like doesnt show at all, just instant, and can our power off screen js be the
  still image, and then a crt close, like the power off on old tvs, but red";
- on the mockup (~/dev/cg100/spec/poweroff-crt): "yep looks good js do general improvements before actually pushing";
- "bc people are gonna be seeing this every day, js remember".

**Inbox notes.** ~/dev/cg100/inbox-boot3.md did not exist at the start. I looked again before the tests, before
the calculator build and before this report; it never appeared. No notes were acted on.

**Results:**
- **Suites: ALL AT BASELINE.** Every suite in tests/run.sh is at or above baseline.
- **boot1test: 63 of 63** (was 56). It is rewritten for the new route: ON goes straight to the screen, and the mark at
  rest is kept (section 5).
- **boot2test: 71 of 71** (was 59). It is rewritten for the CRT close and the new setting.
- **bat2test: 155 of 155.** One source-text check quoted boot2's line; it now quotes the new one (section 5).
- **No reference frames were re-recorded.** No suite's screens changed.
- **Calculator build: 0 errors, no warnings in the files this job changed.**
  - **CGOS.g3a is 1,569,576 B**, under 2 MiB by 527,576 B.
  - **It is not smaller: +4,568 B** against main's 1,565,008 B (built from `git archive main`). Section 1 has the
    breakdown.
  - **RAM goes down instead: .bss is 284,656 B, 4,640 B less than main's.**
- **Renders:** ~/dev/cg100/spec/poweroff-crt/final/ (section 6).
- Nothing was committed, flashed, copied to a calculator, pushed or released.

## 1. The power-on screen is gone

What happens now:
- **ON, after SHIFT AC or Auto Power Off,** goes straight to CG100+'s screen. The moment PowerOff returns
  (lib's cg_power_wake), the screen kept at the off is put back. That is CG100+'s first frame (`os_wake_screen`,
  "cg-wake" in the sim).
- **A power-on start** ("Start in CG100+": the loader's tag 0x20 = 1) shows black at once:
  - `os_power_on_black()` runs in main.c right after the settings are read;
  - it shows black ("cg-start") before the files, the pictures and HOME;
  - HOME's first frame is next.

  Boot2's no-white work is kept. Black goes up as soon as CG100+ runs, so the panel shows nothing but black until
  CG100+'s first real frame, apart from the OS's own wake paint (REPORT-boot2.md, section 1).
- **With the extras off,** Casio's own screens only, as before.

The code that went:
- **boot.c:**
  - the turn, the sheen, the letter-by-letter wordmark, the stripes coming down;
  - the boot's fade and its player: `boot_frame`, `boot_play`, `boot_fade`, `boot_reset`;
  - boot2's cross-fade and reversed boot: `boot_off_start`, `boot_off_row`, `boot_off_frame`;
  - the dirty tracking and the back-face code.
- **keywait.c:** `os_boot`, `os_boot_screen`, `boot_next_row`, `os_wake_black`.
- **sim.c:** `SIM_BOOTSHOT`.
- **boot_geom.h:** the dead sine table, `boot_sin` (514 B). tools/mkboot.py no longer writes it.

**The mark-at-rest renderer is kept** as `boot_still()`. It is bit for bit boot2's still frame: boot1check hashes
it.

**Size, from the symbol table (sh-elf-nm):**

| | bytes |
|---|---|
| Gone (main's boot screen and boot2's off picture: `boot_frame` 6,368; `boot_play`, `boot_fade`, `boot_reset`, the four `boot_off_*`, `os_boot`, `os_boot_screen`, `boot_next_row`, `os_wake_black` 1,476; `boot_sin` 514) | -8,358 |
| The CRT close (`squash_row` 3,652; `beam_row` 2,620; `off_frame` 1,000; `off_begin` 1,004; `look_at` 776; `boot_off_play` 612; small helpers about 160) | +9,824 |
| `boot_still` on its own (4,136 B: in main it was inlined into `boot_frame`, so part of the 6,368 above) | +4,136 |
| Net, CGOS.g3a | **+4,568** |

The hot functions are built at -O2 (as theme.c's are), not -Os: larger, for the frame rate.

## 2. The new power-off

### What it looks like

| time | what happens |
|---|---|
| 0 ms | **A hard cut** to the mark at rest (the red C, white "CG100", red +, the glow), all 224 rows in one transfer. |
| 0-300 ms | Held. |
| 300-440 ms | **The squash.** The picture squashes to a line about the middle, faster and faster (ease-in, height x (1 - u²)). As it narrows it gets **brighter** (the rows add up, with a gain) and **redder** (green and blue fall away; red past full turns white). Black stays black. In the last frames the beam's hot core and glow come in. |
| 440-488 ms | **The line,** across the whole panel: a red-white core, a red rim, a red glow (sigma 4.5 px). |
| 488-632 ms | **The line shrinks to a dot,** faster and faster. The core thickens only at the very end. A wider halo (sigma 14 px) comes up as it closes. |
| 632-692 ms | **The dot is held:** red-white, with its glow and halo. |
| 692-952 ms | **The dot fades.** The core goes first (squared), then the glow and halo linger and go. |
| 952 ms | **Black, every pixel.** Then the save, then PowerOff(0) over black. |

The frame sheet (final/cg100plus-poweroff-crt-final-frames.png) has every frame.

### The choices

- **Hard cut, not a fade.** One full transfer of the still, then nothing until the squash.
  - **The jank was a fade.** Boot2's 220 ms cross-fade sent the whole panel in strips while mixing it, and that showed.
  - **A fade under 100 ms is only about 6 frames,** each a full-panel transfer at the busiest moment (the save is
    next). It would mostly show as a blend of two pictures, not as smoothness.
  - **The cut is one clean change.** An old TV's switch-off starts from a picture that is simply there.
- **The timing** follows the spec's mockup (300 / 130 / 150 / 250 ms) but is tuned:
  - ease-in on the squash and the shrink, like a collapsing deflection;
  - a short beat on the line (48 ms), so the eye catches it;
  - the dot held 60 ms before it fades;
  - a fade that is longer (260 ms) than the mockup's 250, with the glow outlasting the core, like phosphor.
  - **In all, 0.95 s** (the brief said about 1.2 s, tune it). Shorter felt better here: it is seen every day.
- **No bands.** Every colour goes through a 4x4 ordered dither into RGB565, including the glow tables, so the glow
  steps by one level at most between neighbours (boot2check checks it). Red past full spills into green and blue
  (a red-white core) rather than clipping flat.

### How it is drawn (boot.c: `off_begin`, `off_frame`, `boot_off_play`)

- **`boot_still()` draws the still into VRAM** (about 2.72M SH-4 instructions, about 23 ms at 118 MHz, while the
  screen still shows). It is sent to the panel at once: the cut.
- **`off_begin()` builds the tables while the still is held:**
  - it copies the two boxes the mark lies in (the C 41..147 x 68..156, the wordmark 162..354 x 98..127). Each pixel
    is packed as R | G << 11 | B << 22, so two rows' worth add up in one word;
  - for every box row, the columns where the mark is more than the glow;
  - the glow's light as ready-dithered pixels, 4 at a time;
  - the beam's glow and core tables.
  - **These 87 KB are taken only while it plays:** kmalloc from the loader's free RAM (_ld1), else the default
    arena, freed at the end. They do not stand in RAM; that is why .bss is smaller than main's.
  - **If there is no room,** it shows the still, then black: no CRT close, and no crash.
- **A frame draws only the rows lit now or lit in the frame before** (those go black). They go to the panel in
  **one DMA transfer** past the theme, 4-row aligned.
- **Rows that change:** the cut sends 224. The squash sends 224 to 72, the line 24 to 32, the dot 72.
- **Two buffers:** gint_vram and theme.c's frame buffer (already physical RAM for the DMA).
  - **A frame is drawn into one while the other goes to the panel:** `r61524_display(..., R61524_DMA)` waits for
    the transfer before.
  - **Drawing goes through the cache (P1).** Then its rows are written back and dropped (ocbp) just before the DMA.
    The still is read through P1 after an ocbi.
- **Timing:** a frame per 16 ms tick (62.5 a second). A late frame is sent at once, and the next is the one for the
  time it is then: the animation keeps to the clock and never slows down.

### What a frame costs, and the frame rate

Counted on an SH-4 interpreter (cu-loader's sh4.py) running boot.c built as on the calculator (-Os, the hot functions
-O2). The harness's memset is a plain loop; gint's is faster, so these counts run about 0.25M high on full frames.

| frames | SH-4 instructions | at 118 MHz (1 a cycle, as boot2 counted) |
|---|---|---|
| the still (`boot_still`), once, before the cut | 2.72M | about 23 ms |
| the tables (`off_begin`), once, while held | about 2.55M (2.74M counted, with the harness's plain copy of the cut, which the calculator does not make) | about 22 ms, inside the 300 ms hold |
| held (300 ms) | nothing drawn or sent | |
| the squash, worst (336 ms) | 1.58M | about 13.4 ms |
| the squash, others | 1.03-1.56M | 9-13 ms |
| the line | 0.10-0.16M | about 1 ms |
| the line shrinking, the dot, its fade | 0.67-0.70M | about 6 ms |

- **Frame rate: it should hold 62.5 frames a second throughout.**
  - **Each frame is drawn while the previous one is being sent.** The worst frame takes about 13 ms to draw, under
    the 16 ms tick.
  - **Only the squash sends a near-full panel,** and that is one transfer, like Light's dupdate.
  - **The transfer's time was not measured here.** It runs beside the drawing, not after it. A DEVICE-TODO line asks
    for a slow-motion film.
- **Getting there.** The first version cost 2.7M on the squash's worst frame, so roughly 40 frames a second at best.
  Three changes, each with the frames unchanged pixel for pixel, brought it to 1.58M:
  - the packed row sums;
  - drawing the mark only where it is more than the glow;
  - one combined scale-and-dither step, unrolled per dither column.
- **The sim's own count** (SIM_PANELCOST=1: an "OFFCOST <ms> <instructions> <rows>" line per frame, x86 instructions
  at -O1): squash 0.79-0.90M, line 0.07M, dot 0.38-0.55M.

### Kept from boot2

Each is tested in boot2test:
- **The save comes after the picture.** The order is "OFF played", then the file write, then POWER OFF.
- **PowerOff(0) over black:** the OS's screen is 0 of 82,944 pixels not black.
- **The backlight level guard** (lib/power.c, unchanged; src check).
- **Auto Power Off: any key stops it.** The screen comes back lit, the key acts, and the next off is 10 min after
  that key. ON stops it too, with nothing typed.
- **SHIFT AC ignores keys while it plays.**
- **Dead batteries: no picture,** the OS's quiet off over black.
- **Extras off: exactly the OS's off,** PowerOff(1) over the screen.
- **At ON, nothing but the OS's own wake paint, its black screen, then CG100+'s screen.** It is the screen as the
  theme shows it.

## 3. The setting: Power-off Animation

- **Where:** System > Power Properties, the fourth row (the page scrolls, as boot2's), "Power-off Animation: On/Off".
  It replaces "Boot Screen: On/Off".
- **Default On.** Hidden with the extras off.
- **Saved in CG100P.CFG like the others.** `SI_OFFANIM` takes `SI_BOOTSCREEN`'s slot (56).
- **Off is instant:** black at once (every pixel), no picture, no OS message, no white, then PowerOff(0). At ON the
  screen is put back straight away.

**What happens to a saved Boot Screen value:** it is read as Power-off Animation, in the same slot.
- **Boot Screen On** (or never changed) reads On.
- **Boot Screen Off** reads Off. In boot2, Off also turned the off picture off, so someone who chose Off gets no
  picture still, now instantly.
- **A CG100P.CFG from before boot2,** without the slot, loads with the default, On.

boot2test checks both kinds of file.

## 4. Files

- `cgos/src/boot.c`, `boot.h`: the still kept; the boot screen out; the CRT close and its players (sim and
  calculator).
- `cgos/src/boot_geom.h`, `cgos/tools/mkboot.py`: `boot_sin` out.
- `cgos/src/keywait.c`:
  - the off: animation, or black at once; the quiet PowerOff(0);
  - the screen put back at ON;
  - `os_power_on_black`, `os_off_anim`.
- `cgos/src/main.c`: `os_power_on_black()` after the settings are read, in place of `os_boot`.
- `cgos/src/os.h`, `settings.h`, `settings.c`, `sysapp.c`: the setting.
- `cgos/src/theme.c`: `theme_dma_frame()` / `theme_dma_frame_done()`, lending the frame buffer to the
  power-off. Boot2's strip sender `theme_send_rows` is gone.
- `cgos/sim/sim.c`:
  - the power-on black;
  - `sim_instructions()` for SIM_PANELCOST;
  - `SIM_BOOTSHOT` is gone.

## 5. Tests

- **boot1test.py, 56 -> 63.** Its boot-screen cases are rewritten to check the new route:
  - **render:** boot1check.c, 5 checks of the mark at rest:
    - boot2's picture exactly (FNV hash);
    - every pixel drawn;
    - the same when drawn again;
    - its boxes hold all of the mark;
    - the boxes are in the panel and apart.
  - **when:** no boot screen after SHIFT AC, Auto Power Off, an app started alone, every ON. A power-on start:
    black first ("cg-start", every pixel), then HOME as at a normal start. None with another tag or with the
    extras off.
  - **keys:** the first key after ON acts at once and is not lost. The same screen comes back, in System and in
    three themes.
  - **look:**
    - the still as the off's first frame: the red C, the white wordmark, the red +, black corners, the glow, the
      same in three themes;
    - the cut: the next frame is the same picture;
    - at ON: the OS's wake, its black screen, CG100+'s screen, nothing else, and themed;
    - at power-on: black, and no red C.
  - **setting** (Start in CG100+, unchanged) and **lib** are as before.
  - **src:** the boot screen's code is gone; main.c and keywait.c do what section 1 says.
- **boot2test.py, 59 -> 71.**
  - **render:** boot2check.c, 15 checks:
    - the still first and whole;
    - held with nothing sent;
    - drawn by changes = drawn whole, exactly, every frame: one buffer at 16 ms, two buffers in turn at 16 and 37
      ms, and late frames;
    - rows 4-aligned;
    - black at the end, every pixel;
    - black stays black outside the lit rows;
    - the squash narrower, brighter, redder;
    - the line;
    - the dot;
    - the fade dimmer every frame;
    - no bands;
    - from the line on, at most 72 rows a frame;
    - no room for its tables.
  - **os:** the 8 OS facts, unchanged.
  - **off:** sim frames:
    - the cut;
    - 19 held frames;
    - about 1 s;
    - the band narrowing every frame;
    - brighter and redder;
    - every CRT pixel black or red-first;
    - the line;
    - the dot;
    - the fade;
    - black at the end;
    - the SIM_PANELCOST lines;
    - PowerOff(0) over black;
    - only the OS's wake before the screen at ON;
    - no white before the off;
    - from HOME;
    - in Dark.
  - **keys:** 6, as before.
  - **setting:** 13:
    - the new row;
    - Boot Screen gone;
    - the page scrolls, with a scrollbar;
    - hidden with the extras off;
    - kept;
    - Off instant, black, quiet, in Dark too, and for Auto Power Off;
    - On again;
    - the two kinds of old CG100P.CFG.
  - **vanilla:** 2. **src:** 3.
- **bat2test.py:** its src case quoted boot2's `power_off_quiet = own || off_quiet;`. It now quotes
  `power_off_quiet = os_extras || off_quiet;`: with the extras the OS's message is never shown now, picture or
  not. The case count is unchanged (155).
- **baseline.txt:** boot1test 63, boot2test 71.

## 6. Renders

~/dev/cg100/spec/poweroff-crt/final/, drawn by boot.c itself on the host (README.md there):
- `cg100plus-poweroff-crt-final.mp4`: 62.5 fps, 3x, the Calculate screen, SHIFT AC, the off, black after;
- `cg100plus-poweroff-crt-final-slow4x.mp4`: the same at a quarter speed;
- `cg100plus-poweroff-crt-final.gif`: 2x, palette-dithered;
- `cg100plus-poweroff-crt-final-frames.png`: every frame with its moment;
- `cg100plus-poweroff-crt-final-close-1x.png`: the close at panel size;
- `frames/NNNN.png`: the exact frames.

## 7. Not done, and open

- **Nothing ran on a calculator.**
  - **The frame rate is an estimate:** instruction counts, plus a transfer not timed here.
  - **The cache and DMA handling is new for this path.** It follows theme.c's.
- **DEVICE-TODO.md** (~/dev/cg100) has ten boot3 lines:
  - each theme, the animation On and Off, watching for any flash, strip or stutter;
  - a slow-motion film for the frame rate;
  - ON and a power-on start;
  - Auto Power Off, stopped and not;
  - memory;
  - an old Boot Screen Off value;
  - which boot1/boot2 lines this supersedes.
- **The OS's own white wake paint at ON is unchanged.** REPORT-boot2.md, section 1 explains it: it is the OS's code,
  and removing it is a one-instruction OS patch that is Sayer's call.
- **The still takes about 23 ms to draw before the cut,** so SHIFT AC changes the panel about one and a half frames
  later than the key. Faster would mean keeping a 177 KB copy of the still in RAM all the time; I left it.
- **A small colour difference in the glow, in the last two squash frames.** Where the mark's columns are drawn from
  its own pixels, the glow in them is reddened like the mark. Beside them it is drawn from the glow table, which is
  not. The difference is at most 28/255 in green and blue, on a dim red glow. It is not visible in the frame sheets.
