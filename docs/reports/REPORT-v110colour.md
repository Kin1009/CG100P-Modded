# v110colour: optional 18-bit colour in the shared base (22 Dec 2026)

Add-ins can now show 262,144 colours instead of 65,536 by calling `cg_colour18_begin()`, `cg_colour18_update()` and
`cg_colour18_end()`. CG100+ does not use it, and its built program is byte for byte the same with and without this work.
It all works in the emulator. **Whether the real panel shows it is not known yet**: the emulator's 18-bit mode was written
for this job from other chips' datasheets, so only Sayer's calculator can confirm it (DEVICE-TODO, 5 lines).

## 1. The panel

**The brief's R61524 is not the panel in this calculator.** OS 02.20 has code for two panels and picks by the ID it reads
at 0xDA. 50 or 82 is the new one (gint: "New 2025-2026 displays"), which takes MIPI DCS commands. Anything else is the
R61524 with its numbered registers. An 876 is taken to have the new one (REPORT-emu1); its exact ID has not been read.

| | New panel (ID 50 or 82) | R61524 |
|---|---|---|
| Colour format | command 0x3A: 5 = 16 bits, 6 = 18 bits | register 0x003, bits TRI and DFM |
| The OS sets | 0x3A = 5, once, in its panel start-up (0x8007416C) | 0x003 = 0x00A0 (16 bits) |
| Anywhere else in the OS | no (searched the whole of 02.20's code) | not looked at further |
| This work | 18-bit supported | not touched, shows 16-bit |

The OS's whole start-up for the new panel was read by running its code (0x80073FB0) in a small SH-4 interpreter. Its vendor
commands (0xB9 = FF 52 98) look like Himax's. I found no public datasheet for that chip, nor for the R61524.

**How 18-bit pixels are sent** on a 16-bit bus: 2 pixels in 3 writes, `R1 G1`, `B1 R2`, `G2 B2`, each part in the top 6
bits of its byte. Three datasheets of the same kind of chip show the same layout for 0x3A = 6: Himax HX8357-D (fig. 4.12),
Himax HX8369-A (fig. 4.13), Ilitek ILI9486L (7.5.5.2). That is a plain R, G, B byte stream, so the DMA sends the buffer
as it is, in 32-byte blocks (8 rows = 297 blocks).

## 2. Why it is safe

The brief asked for the 16-bit format to be put back on end, exit, power-off, crash and before OS drawing. Instead of a
restore at each of those places, **the panel is in 18-bit format only inside the update call**:

- `band()` in `lib/opt/colour18.c` masks every interrupt, sets 0x3A = 6, sends at most 32 rows, sets 0x3A = 5, and lets
  interrupts back in. No OS call, popup, file, timer, kill chord, power key or screenshot can run in between.
- 5 is the exact value the OS's own start-up sends, so going back is the OS's own state.
- 0x3A only says how later pixels are read. The datasheets say it has no visible effect until pixels are written.
- Pixels are always sent in pairs, and nothing in the panel that survives a power cycle is written.
- A crash inside `band()` itself is the one gap: the way out of the add-in then sends 5 again. That line was not
  exercised, because nothing in `band()` can be made to crash in a test.
- RESTART runs the OS's panel start-up, which sends 5.
- At begin, the format is read back (command 0x0C) after setting 18 and after setting 16. If the panel answers and the
  answers are wrong, the mode is not used and the same calls show 16-bit colour.

## 3. How to use it

    if(!cg_colour18_begin()) return 1;        // a second frame buffer, 260 KiB; false: no memory
    cg_colour18_pixel(x, y, 0xFF8040);        // 0xRRGGBB
    cg_colour18_from_vram(0, 0, 395, 30, -1); // text and gint's drawing, copied from the normal screen
    cg_colour18_update();                     // or cg_colour18_update_rows(y0, y1)
    cg_colour18_end();

The manual is in `lib/cg.h`. `dupdate()`, `ui_message()` and the rest work as before at any time.
`lib/cg100.cmake` puts `lib/opt/` in an archive, so the code is linked only into an add-in that calls it.

What it gains: red and blue go from 32 steps to 64, green already had 64. Gradients, greys and photos band about half as
much. Flat colours and text look the same.

## 4. Speed

- A frame is 266,112 bytes against 177,408: 1.5 times the time on the bus, plus 7 short command sequences.
- The CPU waits for the whole frame, where `dupdate()` returns while the DMA works. Interrupts wait at most a seventh of
  a frame.
- **Not measured on a calculator.** The emulator does not time the bus (its 0.6 and 1.0 ms mean nothing). With
  badapple's estimate of 11 ms for a 16-bit frame, expect about 17 ms. The demo measures both and shows them.

## 5. The demo: colour18/Colour18.g3a

Build: `./build.sh colour18`. LEFT and RIGHT change page, BACK leaves.
- **Bars**: red, green, blue and grey from black, 16-bit above 18-bit, with both frame times.
- **Picture**: a dusk sky; OK shows the same picture in the other format.
- **Panel**: the panel's ID and what it read back; OK shows a popup and writes a file between two 18-bit frames.

Previews (from the emulator): docs/shots/v110colour/1-bars.png, 2-picture-18bit.png, 2-picture-16bit.png, 3-panel.png.

## 6. Tests

New suite `v110colourtest` (35 checks, in run.sh through baseline.txt):
- the OS's bytes: where 0x3A = 5 is sent, that nothing else sends it, the two IDs;
- the order mask, 18, 16, unmask in the source; no symbol of it in CG100+;
- the demo in cgemu under Casio's OS and the loader: every pixel of the bars and the picture in both formats; popup;
  file; leaving to Casio's HOME (same pixels as before); the kill chord; a forced crash after an 18-bit frame; a panel
  with an unknown ID. In all of them each change to 18 bits is followed by one back, both with interrupts masked, and
  OS code never wrote to the panel in the wrong format.

Not tested: power-off and wake while the demo runs (the demo has no power-off of its own; the argument is section 2).

CG100+ with and without the change, built with the same build id: the ELF files are identical. The .g3a files differ only
in the build minute in the header and the two checksum bytes that cover it.

Last full run (main merged up to open2): every suite in `tests/run.sh` ALL AT BASELINE, calculator build 0 errors, and
the identical-ELF check above repeated there. In the first full run v1pwrtest hit its own 900 s limit with the other
lanes running (46 of 46 alone and in the later runs). v110python landed on main during the last run: after merging it
the calculator build and v110colourtest, simtest, calctest, puttest, gint1test, onbtest,
v103powertest, v101pythontest, v1giactest, v101tlbtest and v1hwtest (all at baseline) were run again, not the whole of run.sh.

## 7. Branches and files

- cg100-addins `v110colour`: lib/opt/colour18.c, lib/cg.h, lib/cg100.cmake, colour18/, the suite, README.
- casio-cg50 (the emulator) `v110colour`, worktree ~/dev/cg100/casio-emu/casio-cg50-v110colour, from `v101photo`: the
  panel's pixel format, read-back and a log of who changes it. The suite needs this worktree (or `CG_COLOUR_EMU`).
- The emulator states with Casio's bytes are in ~/dev/cg100/v110colour (private, mode 700).
- **cg100-sdk has a copy of lib/** and needs the same three files (lib/opt/colour18.c, lib/cg.h, lib/cg100.cmake). Not done
  here: better after the calculator check.
- Inbox: two notes acted on. 12:45: the report and pictures are under docs/; nothing here was cut for the old 2 MiB limit.
  13:36 (Criftal's areas): nothing of theirs touched, nothing seen to pass on.
- Nothing was flashed, pushed or published.
