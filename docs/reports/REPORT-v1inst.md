# REPORT v1inst: the Casio Unlocked 1.0.0 installer

Job v1inst of 1.0.0. Branches (no others were made, nothing pushed, flashed, copied to a calculator or published):
- **cg100-addins `v1inst`** (~/dev/cg100-addins-v1inst, from main 1e48b475): this report, `cgos/tests/v1insttest.py`,
  the My files punctuation fix in `cgos/src/cudb_parse.c`, `docs/shots/v1inst/`.
- **cg100-installer `v1`** (~/dev/cg100-installer-v1, from mountfix f3562f5 = 0.5.17; not rel15's "Private payload"
  commits, not the uncommitted files in ~/dev/cg100-installer): f3a06b7, ca5e702, 403fa81.
- **cu-loader `v1inst`** (~/dev/cu-loader-v1inst, from v1hooks 8255bcf): no commits; the payload's loader and OS images
  were built there.

Release notes for Sayer, the calculator checks and the exact release steps: **~/dev/cg100/V1-RELEASE.md**.
Calculator checks: 12 `v1inst:` lines at the end of ~/dev/cg100/DEVICE-TODO.md.

## Inbox

~/dev/cg100/inbox-v1inst.md did not exist at the start, before each major step, or at the end (last read 17 Dec,
just before the final commit). No inbox notes were acted on.

## 1. The 15 MB storage unlock is the jailbreak

**What was wrong.** The 15 MB storage was an opt-in tick with an intro screen and an "EXPERIMENTAL, barely tested"
banner. A tick on an 875 or off 02.20 was refused with an error. The logs from 10-15 Dec show 27 storage OS writes:
26 done, 1 stopped at 73% and recovered, no bricks.

**What changed** (installer src/ui.rs, job.rs, layout.rs, selftest.rs).
- Jailbreak writes the 15 MB storage by default. The first screen's tick is now **"Legacy storage (4.7 MB)"**:
  "Keeps the storage the calculator came with. Without it, a model 876 on 02.20 gets 15 MB." The Jailbreak row reads
  "Installs the add-in menu and makes the storage 15 MB."
- The intro step and the EXPERIMENTAL banner are gone. The files and refusal texts now speak of ticking or unticking
  Legacy storage.
- `job::plain_unless_220`: an 875, or an 876 not on 02.20, gets the normal jailbreak quietly. One Status line goes to
  the log; the user sees no error.
- The Done screen says what was written: "The storage is 15 MB.", or for an 876 that fell back, "The storage
  stayed 4.7 MB this time: press Jailbreak once more to make it 15 MB."
- The first screen gives the time honestly: "Jailbreak takes 3 to 8 minutes (8 when it makes the storage 15 MB),
  Restore about 3". The Ready screen says 8 minutes when the storage is blanked even with no files to save.

**How it was checked.** Selftest, new cases:
- an 875 gives Done(M875), OS only, files untouched, and the status line;
- an 876 on 02.00 gives Done(M876) with the plain jailbreak image and "off 02.20";
- an 876 on 02.20 with files gives NeedFiles, nothing written;
- the helper's message lines round-trip.

The old "storage unlock on 02.00 / on an 875" refusal cases were removed. All the 15 MB storage cases from storage1
still pass.

Previews: `found.png`, `storage-tick.png`, `storage-save.png`, `storage-writing.png`, `storage-done.png`.

## 2. Payload: all hooks, the 1.0.0 CG100+, the giac build

**What was wrong.** 0.5.17 carried the 0.5.13 loader and hook, and CG100+ b0977ba.

**What changed.**
- OS images and mpm.bin: built in cu-loader `v1inst` = v1hooks 8255bcf (flash mode FLASH1-3, v1pwr's power-off hook,
  the start hook). `./build.sh` gives the same sha256 as cu-loader-v1hooks' own build (mpm.bin 5905bab3…,
  02.20 image 4a6828c5…, 02.00 image 6d6d37d5…); `tests/run-all.sh` passes 8/8.
- CG100+: main 1e48b475. That is every 1.0.0 job merged so far: v1giac, v1hooks, v1db, v1solve2 and the rest.
  v1hw is finished but **not merged** (its check after merge failed, v1hwtest 49 of 65), so it isn't in the payload;
  V1-RELEASE.md step 2b says what to rebuild if it merges.
- Both builds are packed: `./build.sh cgos` (CGOS.g3a, 1,900,900 B) and `tools/build-giac.sh` (CGOS-giac.g3a,
  4,991,308 B). v1giac passed (v1giactest 50/50), so the giac build goes in.
- The packing is the repo's own `tools/pack-payload.sh`, plus one line for CGOS-giac.g3a.
- apps.rs: a 15 MB drive gets CGOS-giac.g3a written as CGOS.g3a (it runs from flash, which needs the 15 MB storage);
  a 4.7 MB drive gets the normal build. Update CG100+ picks the same way. The cable route refuses both builds (over
  900 KiB packed), so it is USB Flash.
- Add apps replaces mpm.bin only when it's one of our own older loaders (`OUR_OLD_LOADERS`: 0.5.11-0.5.12,
  0.5.13-0.5.17, the flash3 test). It keeps mpm.bin.bak and leaves anyone else's menu alone.

**How it was checked.**
- `tools/prove-storage.py` on the new pair: OK. v8's 67 storage bytes are identical; the other differences are only
  the hook (0x22d444-0xb014b3) and the OS checksum.
- `tools/prove-stock.sh`: STOCK PROVEN. `tools/selftest-parity.sh`: PARITY OK.
- Selftest, new cases: the giac build unpacks, its SHA-256 is right, and it is over 2 MiB. On a 15 MB fake drive the
  giac CGOS, the new loader and mpm.bin.bak land; the same drive read as 4.7 MB is not "installed". Update on 15 MB:
  already there, nothing written. The old-loader list is checked.
- The selftest's check "the stock image differs from the jailbreak only in the hook" failed on the v1hooks images.
  They differ by 1,348 bytes: the hook block to 0xB014B3 and v1pwr's two power-off pointers (0x22D444/0x29C7F0 on
  02.20, 0x1D295C/0x238B2C on 02.00, cu-loader tools/make-os.py). The check now allows exactly those and lists any
  other offset.

## 3. My files: "Add files" in the Apps step

**What was wrong.** People could only make My files with cg100-addins' tools/cudb.py (Python and pdftoppm).

**What changed.**
- **src/cudb.rs** (new) implements docs/cudb.md version 1:
  - Notes: .txt, and .md without maths. A UTF-8 byte-order mark is kept; Windows-1252 becomes UTF-8; CRLF becomes LF.
  - Formula sheets: .md with `$…$`. Tables: .csv (a quoted cell running over a line end is refused).
  - Pictures (.png/.jpg) through the `image` crate, with size and memory limits: see-through parts go on white, the
    picture fits 1152 x 648, and it shrinks until a page is at most 1 MB.
  - PDFs through **hayro** (pure Rust, MIT/Apache): 768 wide (576 or 384 if a page is over 1 MB), at most 999 pages
    and 16 MB.
  - Each conversion runs on its own thread inside `catch_unwind`.
  - On the drive:
    - 8.3 names are unique against everything already in \CUDB\;
    - INDEX.TXT is merged line for line and written last;
    - the same file again is left out;
    - a newer index, 200 entries or a 32 KB index are refused before anything is written.
- **apps::install_all**: one space check for the apps and the files together. Nothing is written if both don't fit.
  The files go after the apps, and every file is read back.
- **UI**: the Apps step has an **Add files** button (in Add apps too, so files can be added without reflashing).
  - It shows a drop area ("Drop files on this window") with **Choose files**, the system dialog.
  - Each file gets a row: the type it became, its title, its size, notes such as "24 pages" or "made 1152 x 648",
    or in red why it can't be added, and a × to remove it.
  - Under the rows: the total, and the space line for apps and files together.
  - Copy waits while files are being read.
  - Dropping files anywhere on the window works.
  - Done says "Your 5 files are in CG100+: Database, then My files."
- CLI: `casio-unlocked cudb DIR FILE...`.

**How it was checked.**
- Selftest, 18 new "my files" checks:
  - kinds by extension; the row packets against docs/cudb.md;
  - a Windows-1252 note, sheet vs note, CSV;
  - a PNG round trip (see-through to white, RGB565); a 3000 x 2000 JPEG to 972 x 648;
  - a two-page PDF built in the test (sizes, a blue box where the page puts it);
  - bad files refused with a reason: broken PNG, broken PDF, empty, binary .txt, a folder, .mp3, 2 MB .txt, missing;
    half a PDF and a PNG named .jpg don't panic (hayro rebuilds the first, the second is a picture);
  - space: one byte short is refused with nothing written, exactly enough works; the same files again copy nothing;
  - the merge keeps a comment line; a taken name becomes RESULTS2.CSV;
  - a newer index, a non-index, 200 entries and 32 KB are refused;
  - 8.3 names and titles;
  - install_all: one byte short of apps + files writes nothing (not even the app); a newer index stops the app copy
    too; exactly enough copies both.
- **cgos/tests/v1insttest.py** (new; run.sh and baseline.txt `v1insttest 28 28`) runs the installer's `cudb` command:
  - on Notepad text, a sheet, a CSV, a see-through PNG, a 2400 x 1800 JPEG, a vector + Helvetica PDF and 3 bad files;
  - **tools/cudb.py check passes**; an opaque picture is **byte for byte** what tools/cudb.py writes, and the
    see-through one has the same pixels;
  - a second run merges, a third copies nothing, the reference writer can add to the installer's folder and the
    installer then reads it back;
  - **the sim opens every file in Database > My files**: 10 frames, with list, note, sheet, table, both pictures,
    PDF page 1, zoom, page 2 and the merged list. All match.
- The PDF page was compared by eye with pdftoppm's render of an AQA mark scheme: the same layout.
- Previews: `myfiles.png`, `myfiles-empty.png`, `myfiles-done.png`, `apps-wait.png`, `addapps.png`.

## 4. Notes from a PC showed "?" for quotes and dashes (CG100+)

**What was wrong.** Found by v1insttest's first frames. A Notepad or Word note's curly quotes, dashes and "…" came
out as "?" in My files ("Learn the ?trig identities? first? it?s"). The fonts have none of those characters.

**What changed.** `cudb_parse.c` (`casio_of`) now maps them to the nearest ASCII:
- the en and em dash and the minus sign become -;
- ‘ ’ ′ become ' and “ ” « » ″ become ";
- … becomes ...; • and · become *;
- the no-break and thin spaces become a space.

£ still shows "?": there's no £ glyph in the fonts.

**How it was checked.** v1insttest's note frame uses that text. `note-quotes-before.png` is main's sim and
`note-quotes-after.png` is this branch. v1dbtest is still 222 of 222, including its broken-note and fuzz cases.

## 5. Licence and credits (cgos GPL-3 from 1.0.0)

**What changed.**
- **App**: CG100+'s credit line is "Casio Unlocked. With 15 MB storage: giac by Bernard Parisse, GPL-3.0."; the link
  is "Source". The footer adds "and giac by Bernard Parisse".
- **Site** (tools/site-src/index.html.in):
  - a giac credits row; CG100+ linked as "GPL-3.0-or-later from 1.0.0"; the footer names both licences;
  - "How it works" gives the 8-minute and 15-20-minute times;
  - new "Storage" and "Your own files" facts.
- **Public README**:
  - a 15 MB storage bullet replaces the experimental one; there's a My files bullet;
  - credits for giac and hayro; the vendored blade-graphics is described; the layout gains src/cudb.rs;
  - the licence section points to cg100-plus for CG100+'s GPL-3 source.
- `vendor/blade-graphics` gets its MIT text (the published crate has no licence file).
- **V1-RELEASE.md** lists the source to publish: cgos+lib with build.sh and tools/build-giac.sh (publish-chain.sh
  exports only cgos/ and lib/ today), khicas-cg100 v1giac and gint-cu v1giac (**neither has a remote yet**), and the
  toolchain recipe. fxlibc, REPORT-v1giac's open question, is CC0.

**Found, for Sayer to decide (V1-RELEASE.md).** The normal CG100+, the one 4.7 MB calculators get, still links lib/tlb
(CGDoom, GPL-2.0 only). It can't be given away as GPL-3. The credit line claims GPL-3.0 only for the giac build.

**How it was checked.** `tools/export-public.sh` was run into a temp folder: nothing refused, 277 files, and
make-storage-patch.py is not among them. In that export, `tools/stub-payload.sh` and `cargo check` (the public CI)
pass. The one clippy error (a non-octal file mode in a 0.5.14 test) is fixed.

## 6. Sargal's Linux bugs

1. **The mount fix** is mountfix's, in v1's base; it's unchanged.
2. **PANIC at blade-graphics vulkan/surface.rs:226, ERROR_SURFACE_LOST_KHR (KDE Wayland).**
   - **What changed.** `vendor/blade-graphics` is 0.7.1 with lines marked "Casio Unlocked patch":
     - a lost surface (when acquiring, or in reconfigure's capability, format and swapchain calls) marks the surface
       lost instead of `panic!`/`unwrap`;
     - `check_gpu_crash` treats SURFACE_LOST as a warning.
   - `vendor/gpui`'s blade_renderer:
     - acquires the frame before recording anything and skips a frame whose surface is lost;
     - the next draw makes a new surface from the window's handles (500 ms apart at most) and rebuilds the pipelines.
   - **How it was checked.** `CU_TEST_SURFACE_LOST=N` loses the surface at the Nth frame. On Xvfb with lavapipe
     (N=2 and N=6) the app stayed alive and printed "making a new one" and then "window surface made again". The
     next screenshot draws normally (`surface-lost-redrawn.png`). A real KDE Wayland test is in DEVICE-TODO.
3. **After the jailbreak.**
   - **What changed.** The Apps step's wait screen is now "The OS is on. Now choose USB Flash.": "SETTINGS, System,
     Version still reads 02.20: that's right, the jailbreak doesn't change it. The add-in menu (HOME, then TOOLS)
     only works after this step copies it." Done repeats the Version line.
   - **Checked:** `apps-wait.png`, `done.png`, `storage-done.png`.

## 7. Version 1.0.0, selftests, parity, stock

- Cargo.toml is 1.0.0 (`casio-unlocked version` prints casio-unlocked 1.0.0).
- Release builds as make-dist builds them (Linux opt z, Windows mingw):
  - **Linux selftest 242 checks PASSED**;
  - **Windows exe under Wine 241 PASSED** (the one fewer is an existing Unix-only check, an unreadable file in Save
    files);
  - **PARITY OK**, **STOCK PROVEN**, prove-storage OK.
- Downloads: about 16.5 MB tar.xz and 18.6 MB zip, under Pages' 25 MiB per file.

## Suites and the calculator build

- `cd cgos && tests/run.sh`: **ALL AT BASELINE**, 107 suites including v1insttest 28 of 28 (the last run's result is
  at the end of this report).
- `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: exit 0, **0 errors**, CGOS.g3a 1,901,152 B
  (with the cudb_parse.c fix).
- SIM_VANILLA=1: no Casio screen changed. The fix is in CG100+'s own My files, and run.sh's OS suites are at baseline.
- The top polish bar for daily screens (power-off, startup, HOME) doesn't apply: this job changed none of them.

## Previews (docs/shots/v1inst/)

| File | What |
|---|---|
| found.png, storage-tick.png | First screen: Jailbreak makes the storage 15 MB, the Legacy storage tick, the times |
| storage-save.png | Files come off first: "makes it 15 MB" |
| storage-writing.png | The 15 MB write |
| storage-done.png | Done: Version still 02.20, "The storage is 15 MB.", files back |
| apps-wait.png | After the OS write: Version still reads 02.20, the menu after USB Flash; Add files |
| addapps.png | Add apps with the Add files button |
| myfiles.png | Add files: drop area, Choose files, each kind, a refused file, one still reading, space |
| myfiles-empty.png | Add files before anything is dropped |
| myfiles-done.png | Done after copying 5 of your files |
| done.png | Done (plain) |
| note-quotes-before.png, note-quotes-after.png | A Notepad note on the calculator: ? before, " - ... after |
| surface-lost-redrawn.png | The window after its surface was lost and made again (Xvfb, lavapipe) |

## Last run

17 Dec 23:55, `cd cgos && tests/run.sh`: exit 0, 107 suites, **ALL AT BASELINE** (v1insttest 28 of 28, v1dbtest 222 of 222).
