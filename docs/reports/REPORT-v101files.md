# REPORT v101files: My files without the installer

Branch `v101files` (from main c47d8efc). Sayer, 18 Dec 15:33: "I don't understand why only through the
installer it will work"; 15:34: "or you can go to the My files app inside the calc and it prompts you to plug in".

My files now works like a USB stick: plug in, choose USB Flash, drag files into the "My files" folder, eject,
and they are listed, as they are, with no index. Notes, tables and pictures (PNG, JPEG, BMP) open on the
calculator; PDFs and pictures it cannot read say to use Casio Unlocked. Add files (TOOLS, and OK on the
empty list) waits for the cable and then opens the OS's own USB Flash popup from inside CG100+.

Inbox: `~/dev/cg100/inbox-v101files.md` was checked before each major step and before finishing; it never
existed, so no inbox notes were acted on.

Other repos: none touched (no cu-loader, cgemu or gint branch was needed).

## 1. The folder

**What was wrong.** My files read only `\CUDB\`, through `INDEX.TXT`, which only the installer writes, and
lib/files.c refused any name that was not 8.3, so a folder a person could find and fill on a computer could
not be read.

**What changed.**
- The folder is `\fls0\My files\` (`MYF_DIR`, cudb.h), the plain name the brief asked for. Long names and
  the space were checked through the OS's own file calls first, in cgemu:
  `--file 'a.txt:My files\Photo of board 2024.txt' --ls 'My files\*'` listed the file (type 1, 12 bytes), and
  every later cgemu run read photos from `My files\Board photo.jpg`.
- lib/files.c: a folder part of a path may be a long name (`valid_long`, Latin-1 allowed); new
  `file_find_all()` (OP_FINDALL) lists a folder with long names, marking names over 40 characters
  (`cut` 1) and names with letters above U+00FF (`cut` 2). `file_find()` is unchanged. The sim has the same
  call (scandir, UTF-8 to Latin-1).
- cudb.c `read_index()`: `\CUDB\INDEX.TXT` as before, then `My files\INDEX.TXT` if there is one (its titles
  and order; the index is not listed), then every other file of both folders, sorted by title
  (`cudb_natcmp`: capitals ignored, "data 9" before "data 10"); names in other letters ("??") last. Hidden
  files (`.`-names, `._` Mac files, `Thumbs.db`, `desktop.ini`) and folders are left out. Titles come from the
  file name without its extension (`cudb_title_of`), at most 40 characters. Kinds by extension
  (`cudb_kind_of`, cudb_parse.c). At most 250 files a folder, 400 entries in all, on the heap (`CUDB_LIST`).
- Opening My files makes the folder (`file_mkdir`), so it is there the first time the calculator is plugged in.
- A sixth list icon (a plain page) for files that do not open.

**How it was checked.** v101filestest `list`: the order of 11 files with spaces, a 66-character name, `é`,
a Japanese name, a `.docx`, a `.pdf`, hidden files and a subfolder; UP wraps to the end; an INDEX.TXT in
the folder; `\CUDB\` (made with tools/cudb.py) and My files together; 200 files ("Note 1".."Note 200",
natural order, under 3 s in the sim). cgemu: the folder made by `--file` is read and its photo opens.
Making the folder from CG100+ is checked in the sim (`add: My files makes its folder`); in cgemu `--ls`
needs the OS idle and CG100+ could not be left in this setup, so that one is a DEVICE-TODO line.

## 2. Pictures read on the calculator

**What changed.** New `cgos/src/cudb_img.c` (own code, GPL-3.0-or-later): PNG, JPEG and BMP decoders that
read the file in 64 KB pieces (32 KB if memory is short) and scale while they read, so a 12 MP photo never
exists at full size. All their buffers are on the heap (the giac build's static RAM is tiny, REPORT-v1db.md
section 7): static RAM grows by 4 bytes in all (`pcache`, cudb.c).
- PNG: a streaming inflate (32 KB window), all colour types and depths 1-16, palettes, tRNS, alpha over white.
  Interlaced: "Can't open this picture: convert it with Casio Unlocked (interlaced PNG)".
- JPEG: baseline and extended Huffman, 8-bit, grey/YCbCr/Adobe RGB, any H/V sampling, restart markers, EXIF
  orientation (a phone's portrait photo stands up), scaled in the DCT (8, 4, 2 or 1 pixels a block) before
  the box filter. Progressive, CMYK, 12-bit, lossless and arithmetic: the same message with the reason.
- BMP: 1/4/8/16/24/32 bits, plain or bitfields, both row orders; RLE: the message.
- GIF, WebP, HEIC, TIFF: listed as pictures, the message names the kind. PDF: "PDFs need converting: add
  them with Casio Unlocked on a PC." Other kinds: "Can't open this kind of file. These open: .txt .md .csv
  .png .jpg .bmp". A name too long, or in letters the calculator lacks: says to rename it on a computer.
- The viewer: decoded to fit 768 x 432 (+ zooms to twice the screen), retried at screen size if memory is
  short; the status bar's busy icon turns while it reads; AC stops it; the last picture is kept while My
  files is open (BACK, OK again is at once). Its messages now show over the list, not over the blank busy
  screen.

**Speed (cgemu, 45 M instructions a second).** First build: a 12 MP 3.2 MB phone JPEG took 19.5 s
(instrumented: 2.8 s reading, 16.7 s decoding). Then: the bit reader kept in local variables, one 9-bit table
that decodes a code and its value together (as stb_image), end-of-block and DC codes in that table too, a
2 x 2 IDCT, the file built -O2 (the add-in is -Os), 64 KB reads. Output is bit-identical to before
(compared on the host). Now, final build, busy icon off between screenshots:

| file | cgemu |
|---|---|
| 12 MP phone JPEG, 3.2 MB, EXIF portrait, 4:2:0 | 7-8 s (was 19.5 s) |
| phone screenshot PNG 1170 x 2532 | 2.5-3 s |
| 12 MP PNG (4032 x 3024) | about 14 s (all 36 MB of rows must be inflated and unfiltered) |

The brief asked for "a few seconds". cgemu's 45 M is calibrated on OS code running from flash
(casio-emu RECON_NOTES: the real clock gives about 100 M); CG100+ runs from a RAM copy, so a calculator is
probably quicker, but that is not shown here: DEVICE-TODO lines ask for the real times. Making JPEG much
faster would need hand-written SH-4 for the Huffman loop (it is about 30 instructions a coefficient now).

**How it was checked.**
- v101filestest `dec`: 20 variants (PNG rgb/rgba/palette/grey/16-bit/1-bit, JPEG 4:4:4/4:2:2/4:2:0/grey,
  EXIF 3/6/8, BMP 24/8/1/32) at 768 x 432, 384 x 193 and 300 x 200 against PIL's box resize: mean error at
  most 4 at 1:1, 12 scaled (22 for 1-bit art); phone-size files (generated: 12 MP JPEG q80 with EXIF 6, a
  1170 x 2532 screenshot, a 12 MP PNG) within error 10 and in time on the host; 12 broken or unsupported
  files give the right answer and reason (a JPEG cut in half still shows its top half).
- v101filestest `open`: each kind opened from the list in the sim, with the messages above; delete in My
  files removes the file.
- Fuzz: `sim --cudb-fuzz SEED N FILE...` (new) mutates picture files (and the first 1 KB harder) and decodes
  each at one of three sizes; a failure is a crash, a sanitizer report, an answer without a reason, or a
  picture outside the size. Under ASan + UBSan (`-fno-sanitize-recover`): 23,000 tries on 20 seeds,
  0 failures, after two fixes it found: a left shift of -1 when a 16-bit quantisation table is cut short
  (UB), and five PNG paths that said "damaged" without a reason (now "cut short" / "bad data", and
  cimg_decode never returns a failure without one). The suite runs 3,000 tries each time.

## 3. Add files and USB Flash from CG100+

**What was asked.** An "Add files" entry that says "Plug in the USB cable", puts the calculator into USB drive
mode when the cable goes in, as the OS's USB Flash does, and comes straight back to My files after.

**What was found (OS 02.20, read locally only).** The OS's "Select Connection Mode" popup is the function at
0x800E9310 (no arguments). GetKey's event dispatcher (0x8022DD40) calls it for event 0x756A, which the OS's
cable check (0x802943DA) posts when the USB state (0x8C07894C) says a cable came in. It saves and restores
the keyboard state and the screen under the popup itself, and on USB Flash runs the whole mass-storage
session (choice 1: 0x800E9404 on) before it returns. The OS's own "is the cable in" (0x8029434C, which USB
Flash checks before it starts) is one port bit: `*(u8 *)0xA4050162 & 2`. An add-in on gint never waits in
the OS's GetKey, which is why the popup never appeared inside CG100+.

**What changed.** New `lib/usbflash.c`: `cg_usb_cable()` reads that bit (no OS call, so it can be polled);
`cg_usb_flash()` copies CG100+'s screen to the OS's VRAM and calls 0x800E9310 inside one
`gint_world_switch()`, the way lib/power.c calls PowerOff. Both run only on 02.20 with the stock bytes (FNV-1a
of 0x800E9310..0x800E98A0 and of the cable check, and the port in its literal pool); on any other OS they
do nothing and Add files shows the steps from HOME instead. My files > TOOLS > Add files (and OK on the empty
list) shows "1. Plug the USB cable into this calculator and a computer. 2. Choose USB Flash. 3. On the
computer, drag files into the "My files" folder, then eject." and "Waiting for the cable...", checks the bit
every 200 ms, and opens the popup the moment the cable is in (EXE opens it at once too, in case a cable is
not seen). When the popup or the USB session ends it goes straight back to My files and reads the folder
again. The empty list now says where files go: "Put notes, tables and pictures in the "My files" folder:
connect the cable, choose USB Flash, drag them in. [OK]: Add files".

The user still picks USB Flash in the OS's popup (one EXE): calling the popup keeps the OS's own checks and
screens rather than copying its USB Flash steps into CG100+.

**How it was checked.**
- cgemu (no USB in the emulator): Add files shows "Waiting for the cable..." (the bit reads 0); EXE opens the
  OS's "Select Connection Mode" (USB Flash / OS Update / Screen Receiver) over the Add files screen; EXIT
  closes it and leaves My files on screen; USB Flash with no cable returns quietly to My files.
  Three key problems were found there and fixed in `cg_usb_flash()`:
  - the EXE that opened Add files' popup was still held when the popup started, and the OS took it as a
    press of USB Flash (with no cable it returned at once, as if nothing happened): lib's real
    `(key_wait_release)()` now runs before the switch (os.h's macro of that name only marks keys held);
  - in a fresh session a press made during My files' file calls (the OK that opened it) was still pending
    in the OS's keyboard driver and closed the popup at once: its pending flag (u32 0x8C0788C4, set by the
    driver at 0x8029ADCE and tested by the OS's key wait at 0x8029C07A; both literal pools are checked in
    `known()`) is cleared before the call;
  - the EXIT that closed the popup reached CG100+ too and left My files: Add files waits for the release
    after the call.
  - `cg_clock_os()` runs before the world switch, as for every other OS call (clk1test checks it).
  After these, in the giac build (the one that ships, run under cu-loader flash3 as v1giactest does): EXE
  opens the popup, one EXIT closes it and My files is on screen, a second EXIT leaves My files. In the
  normal build the first key pressed in the popup is lost (EXIT needs two presses; AC does not close it,
  though AC does cancel OS Update's "Receiving..." screen): this is the gint-cu "lost first key" after key
  wake (KIUINTREG left at 0x48), fixed only in the giac build's gint (v1giac df52741), so it is not changed
  here.
- The sim: `SIM_USB` (0 no cable, 1 cable in, -1 an OS not known) and `SIM_USB_FILE=host:name` (a drag) stand
  in for the OS; v101filestest `add`: the empty screen, OK and TOOLS 3 open Add files, BACK returns, cable in
  runs USB Flash at once and comes back with the new file listed, an unknown OS gets the HOME steps.
- The real USB session, the cable bit and the return can only be checked on a calculator: DEVICE-TODO.

## 4. Docs

docs/cudb.md: a new first part, "The "My files" folder (no installer)": putting files there, what is listed
and how titles and order work, the table of extensions, names, an index in the folder, the formats read and
not read, limits and the measured times; the CUDB part is unchanged below it.

## 5. Tests

- New suite `tests/v101filestest.py` (110 checks; run.sh, baseline.txt `v101filestest 110 110`), with its own
  frames in tests/v101files_ref/ (list, empty, tools, add files waiting and on an unknown OS, a picture, the
  PDF, other-kind and can't-open messages).
- v1dbtest: 269 of 269. Two of its frames were re-recorded, each changed by this job on purpose:
  `my_tools` (TOOLS has a third item, Add files) and `my_empty` (the new empty text; `my_no_folder`
  compares with it). Every other My files frame is unchanged.
- Full `tests/run.sh`: see section 7.
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`, 0 errors.

## 6. Previews (docs/shots/v101files/)

| file | what |
|---|---|
| 1-empty.png | My files with no files: where they go, [OK]: Add files |
| 2-add-files-waiting.png | Add files, waiting for the cable |
| 3-add-files-unknown-os.png | Add files on an OS CG100+ does not know: the steps from HOME |
| 4-tools.png | TOOLS: Search, Delete, Add files |
| 5-list.png | a folder as dragged in: long name, spaces, é, kinds |
| 6-picture.png | a JPEG opened |
| 7-cant-open-picture.png | a progressive JPEG: the message over the list |
| 8-pdf.png | a raw PDF |
| 9-other-kind.png | a .docx |
| 10-cgemu-busy.png | cgemu: a 12 MP photo loading, busy icon |
| 11-cgemu-phone-photo.png | cgemu: the 12 MP portrait photo, upright |
| 12-cgemu-screenshot.png | cgemu: a phone screenshot |

The cgemu screenshot of Casio's own popup over Add files is not committed (it is Casio's screen); it was
seen in cgemu as described in section 3. This job does not change the power-off, start-up or HOME screens.

## 7. Suites

Full `PATH=$HOME/.local/go/bin:$PATH tests/run.sh` (20 Dec, 14:16), after rebuilding all the images it uses
(`./build.sh cgos`, `tools/build-giac.sh`, `CG_ROM_MIB=8 CG_TOOLCHAIN=~/dev/cg100/toolchain-v1hw ./build.sh
hwbig`, `tools/build-codemap-test.sh`): **ALL AT BASELINE**, v101filestest 110 of 110, v1dbtest 269 of 269,
clk1test 84 of 84 (it found the missing `cg_clock_os()` in the first full run), v1giactest 52 of 52.
onbtest scored 159 of 159 against a baseline of 154 of 154; that suite is not touched by this job, so its
baseline was left for its owner. The suites below 100 % (stattest2, numineqtest, recurtest, v1apps3test,
v101sheettest, v101probsimtest and others) are at their baselines, as on main.

Calculator builds: normal `CGOS.g3a` and the giac build, 0 errors; giac static RAM 499,808 of 0x7AC00
bytes (2,976 spare).

## 8. DEVICE-TODO (~/dev/cg100/DEVICE-TODO.md, lines starting "v101files:")

The folder made by opening My files and seen on a PC; the popup appearing by itself when the cable goes in;
USB Flash from it, dragging three files, ejecting, and coming back with them listed; EXIT from the popup;
what the popup does when the OS will not start USB Flash; real times for the 12 MP JPEG, a screenshot and a 12 MP PNG, and AC stopping
one; 200 files; long names; the giac build opening a 12 MP photo without running out of memory.
