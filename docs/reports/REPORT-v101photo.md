# REPORT v101photo: the Periodic Table's element photos, read from the OS

Branch v101photo in ~/dev/cg100-addins-v101photo, from main 029cf5ae. Part of the 1.0.1 hotfix (Sayer, 18 Dec
15:07: "periodic table is missing images"). Nothing was flashed, copied to a calculator, pushed, published or
released. Every OS measurement was made in cgemu running Casio's own OS 02.20 from Sayer's dump.

## Inbox

~/dev/cg100/inbox-v101photo.md did not exist at the start, before each step or at the end: no notes acted on.

## 1. The photo on the details screen

**What was wrong.** Database > Periodic Table > OK on an element: Casio's OS draws a photo of the element at
192-383 x 24-119; CG100+ left it white (REPORT-v1db.md: "the OS keeps them in a format CG100+ cannot read"),
and the v1db reference frames were masked there.

**How the OS stores and draws them (found).**
- In cgemu, a probe (cgemu repo, branch v101photo: `emu_go/photo_probe_test.go`) logged every flash read
  while the OS drew Fe's details. Besides code, it read one 16-byte record (0x8057d6e0) and then 24,190 bytes
  one at a time from 0x80577860, which start `78 DA`: a **zlib stream** (RFC 1950/1951, best compression).
- The record: width 192, height 96, 16 (bits a pixel), 9, 0 (u16 u16 u16 u8 u8, big-endian), then the
  stream's size and its address (u32 u32). The OS reads it at 0x802f921c and inflates the stream with its
  zlib (0x800dd0be, an output callback writing the rows) to (192, 24) of VRAM.
- The stream inflates to 36,864 bytes: 192 x 96 RGB565, big-endian, row by row. Python's zlib on the OS's
  bytes gives Fe's photo at **0 px** from the OS's screen.
- 118 pointers at **0x8072d87c** (02.20), element n at entry n-1, point to the records. There are 79
  records: some elements share one (B/As/Tl; N/K; Sr/Dy; Rh/Pd; and one for Tc, Pm, Po, At, Fr-Pa and
  Np-Og).

**What changed.**
- `cgos/src/inflate.c` / `.h` (new, CG100+'s own code from the RFCs): a small zlib decoder (stored, fixed and
  dynamic blocks, Adler-32 checked, every length and distance bounds-checked). The output buffer is its
  window; its tables (about 1.3 KB) are malloc'd while it runs. No static data (the length/distance tables are
  const, in ROM).
- `cgos/src/dbtable.c`: finds the table at 0x8072d87c (all 118 records checked: 192 x 96, 16, kind 9, the
  stream inside the OS and starting 0x78), or, on another OS version, by the scan dbtable.c already does for
  the names and records. On the details screen the element's stream is inflated into a 36,864-byte heap
  buffer, drawn at (192, 24) (at_right: flush with the right edge in Full Screen, as the weight bar), and kept
  while the details (and their Tools, Edit, Store popups) are open; detail() frees it on the way out. If
  anything does not check out (no table, a damaged stream, no memory) the place stays white, as before.
  Nothing of Casio's is copied into CG100+: the photos are read from the OS at run time, as the names,
  weights and fonts are.
- Themes: the photo is shown in its own colours (`theme_raw_rect`). Mapped like an icon it came out inverted
  with blue stripes (theme.c took its dark parts for lit rows). Under a popup the dimming drops that, so a
  dimmed photo is themed like the rest (shot 08).
- Static RAM: +16 bytes (.bss 304,064 -> 304,080 in the normal build; .data unchanged). The giac build starts
  (v1giactest 50 of 50).
- Speed (cgemu, the calculator build, 45 M instructions/s): from OK to the finished details screen 150 ms
  (main without the photo: 50 ms; Casio's own OS: 160 ms). Leaving and opening again decodes again.

**How it was checked.**
- New suite **tests/v101phototest.py** (in run.sh via baseline.txt, `v101phototest 190 190`):
  - inflate.c built for the host with ASan + UBSan: 8 payloads (empty to 300 KB, text, random, zero runs,
    RGB565 gradients) x zlib levels 0/1/6/9 and the fixed / Huffman-only / RLE strategies: all exact; a
    buffer one byte short, a wrong Adler-32, a broken header: -1; 2000 damaged streams: no crash, no read
    past the end.
  - **All 118 elements** in the sim (Database > Periodic Table > the element > OK, keys from HOME): the
    photo region is exactly what Python's zlib makes of the OS's own stream, read from os-2.20.bin at test
    time (nothing stored), and the element's name is on screen.
  - Full Screen: Fe's photo at x 204-395. Dark and Femboy themes: the photo in its own colours, the page
    themed; Tools over it: no crash, the photo dimmed.
  - A damaged photo, a broken table entry, a record of the wrong size (each in a temporary copy of the
    OS image): the photo stays white, everything else as the OS's frame, no crash.
  - v1db_ref: no masked case, no magenta pixel left, at least 10 more elements.
- **v1dbtest** (222 -> 269): the 11 masked frames (details of H, He, Fe, Ce, U, Og, Tools, Edit, Edit 5,
  1<->[1], Store) now carry the OS's photo, recorded from cgemu on the real OS. Outside the old mask each new
  cgemu frame was checked equal to the old reference (0 px), except d_h_edit, d_h_edit5 and d_h_store where
  the cgemu run caught the edit cursor in its other blink phase (66 px, the cursor only): for those the OS's
  photo was pasted into the old frame. 17 new elements' details from cgemu (d2_*: Li, B, N, O, Na, Cl, Cu,
  Br, Tc, Ag, I, Eu, Au, Hg, Pb, Ra, Pu: every block, both f-rows, shared records): all at **0 px** with no
  mask. In the final calculator build in cgemu (not the sim), Fe's photo is 0 px from the OS's (shot 06).
- CG100+'s own v1db frames own/saved_weight.png and own/saved_brackets.png (H and He details) re-recorded:
  checked to differ from the old ones only inside 192-383 x 24-119 (0 px outside).

## 2. The weight on the details screen (found by the new frames)

**What was wrong.** The new Na and Au frames were not 0 px: the details' "Weight :" showed the OS's string
as typed (22.98976928, 196.966570), the OS shows 22.9897692 and 196.96657.

**Measured on the OS (cgemu).** The details show the weight as a number: at most 10 characters, digits cut
not rounded (F 18.998403163: 18.9984031; P 30.973761998: 30.9737619; Cs 132.90545196: 132.905451),
trailing zeros dropped (Ge 72.630: 72.63; Te 127.60: 127.6; Dy 162.500: 162.5). An edited weight the same
(1.50: 1.5; 007.10: 7.1; 0.0: 0; 5.: 5), and from 10^10 and under 0.01 a mantissa of 6 characters and x10
with a two-digit exponent (12345678901: 1.2345x10^10; 0.000012: 1.2x10^-05). The table's header keeps the
string as typed (checked for 13 elements and 4 edits: CG100+ already matched).

**What changed.** `weight_shown()` in dbtable.c, for the details' bar only (the x10 glyphs as eval.c's).

**How it was checked.** v1dbtest dw_* (9 elements' details and their table headers) and dwe* (8 edits and
4 headers): all 0 px against the OS's frames.

## Deviations from the OS

- Store in Spreadsheet writes `\<name>.csv` (unchanged from v1db: CG100+ has no Spreadsheet app).
- A theme shows the photo in its own colours (CG100+'s themes are not Casio's).
- Not checked: other OS versions (02.00 in cgemu was not run). On 02.00 the scan looks for the table the same
  way; if it is not there, the photo stays white (DEVICE-TODO).

## Notes for Sayer

- The v1db_ref frames now contain Casio's photos (as they already contain Casio's screens) and so do the
  preview shots. If the public cg100-plus mirror should not carry them, export-public could leave
  cgos/tests/v1db_ref/d*_*.png out. No photo is stored anywhere else in the repo.
- Job v101fix also re-records v1db_ref frames (list widths): cases.json may need a hand merge
  (this branch only removes the "mask" keys and adds d2_*, dw_*, dwe* cases).

## Suites and builds

- `cd cgos && tests/run.sh` (18 Dec 20:34, after the last code change, with CGOS.g3a, CGOS-giac.g3a and hwbig built):
  **ALL AT BASELINE**, 112 suites; v101phototest 190 of 190 (new), v1dbtest 269 of 269 (was 222), v1hwtest 69 of 69,
  v1giactest 50 of 50, puttest 23 of 23, gint1test 123 of 123.
- Calculator build (`PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`): 0 errors, no warnings
  in inflate.c or dbtable.c; CGOS.g3a 1,909,552 B. Giac build (tools/build-giac.sh): CGOS-giac.g3a 5,001,516 B.
  hwbig built for v1hwtest (CG_ROM_MIB=8, toolchain-v1hw).

## Real-calculator checks (~/dev/cg100/DEVICE-TODO.md, "v101photo:")

Fe's photo and the screen's speed; 10 elements across the table and the Tools popup over a photo; a dark
theme; another OS version; the giac build from flash.

## Previews (docs/shots/v101photo/)

- 01-iron-os-main-v101photo.png: Fe's details: the OS, main (white), this branch
- 02-elements-1.png, 03-elements-2.png, 04-elements-3.png: H, O, Cu / Ag, Eu, Au / Pu, Og, Tc in the sim
- 05-iron-full-screen.png: Full Screen, the photo flush right
- 06-iron-calculator-build-cgemu.png: the calculator build in cgemu (Full Screen, as on Sayer's calculator)
- 07-weight-os-main-v101photo.png: Na, Au, two edited weights: the OS, main, this branch
- 08-iron-dark-theme-and-tools.png: Dark theme, and Tools over the photo

None of these is a daily screen (power-off, startup, HOME are untouched).

## Other repositories

- ~/dev/cg100/casio-emu/casio-cg50 (cgemu): branch **v101photo** (worktree ~/dev/cg100/casio-emu/casio-cg50-v101photo),
  commit 1844134: the photo probe (investigation only; nothing of Casio's in it). Local, not pushed.

## Commits

bfe034ef (code and tests) and the commit after it (this report and the previews), on branch v101photo only.
