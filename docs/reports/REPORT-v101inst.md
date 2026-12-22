# REPORT v101inst: My files obvious in the installer

Job v101inst (1.0.3). Sayer, 18 Dec 15:33: "the installer needs updating to make that more obvious". Until now the
only way to put files in My files from the installer was to drop them on the window during Apps or Add apps, which
nobody found, and everything was converted into CG100+ 1.0.0's `\CUDB\` form even though CG100+ now reads its own
"My files" folder (v101files).

Inbox: `~/dev/cg100/inbox-v101inst.md` was checked before each major step and before finishing; it never existed,
so no inbox notes were acted on.

**Branches**
- cg100-installer: branch `v101inst` from `v1` 4ecb4f2, worktree `~/dev/cg100-installer-v101inst`, commit 1ae5359.
  Not merged, not released, nothing pushed, no tag, no deploy.
- cg100-addins: branch `v101inst` (this report): the CG100+ marker, the new suite, previews.
- No other repo touched.

## 1. "Add files" on the first screen, its own short flow

**What was wrong.** The first screen offered Jailbreak, Restore stock OS, Add apps and Update CG100+; My files was a
second button ("Add files") inside the Apps step, so it could only be found by someone already copying apps. The Done
screens, README.txt and the site said nothing a student would act on.

**What changed (installer src/ui.rs).**
- First screen: a row **Add files**: "Puts your notes, tables, pictures and PDFs in CG100+ > Database > My files.
  Choose USB Flash for this." and an **Add files** button in the row of actions. It is lit in every mode (files can be
  picked before the cable goes in); the others stay as they were. The five buttons are a little narrower so they fit
  the 720 px window. The opening lines name it too ("...or USB Flash to add apps, add files or update CG100+";
  "Press Add apps, Add files or Update CG100+.").
- Its own steps, **Connect, Add files, Done** (`Step::MyFiles`, `mine_mode`), nothing else copied:
  - "Add files to My files." Until the drive is there: "Plug in the calculator and choose USB Flash on its screen. You
    can pick the files meanwhile." (OS Update mode and CG100+'s cable link each say how to get to USB Flash.)
  - A big drop area ("Drop files here", what it takes, **Choose files...**, which opens the system's file chooser with
    several files at once; drag over turns it red). Folders dropped add the files in them.
  - The list of what will be copied: kind, the name it will have on the calculator, its size (or "On calc" when the
    calculator already has it), what was done to it ("made 576 x 432 (it was 4032 x 3024)", "24 pages, made into
    pictures for the calculator"), or in red why it can't go. Each row has x to remove it.
  - "6 files, 1.9 MB, ready to copy." and the space line ("Needs 1.8 MB of the 9.9 MB free on the calculator.", red
    with "Remove a file from the list." when it doesn't fit). **Back** / **Copy**.
  - Copying (progress bar), then Done: "Your files are on the calculator. 5 files copied and checked. Unplug the
    cable, then open CG100+ > Database > My files. (CG100+ is in HOME, then TOOLS.)" with **Add more** and **Quit**.
  - Errors reuse the copy's own: not enough space ("...then remove a file from the list or delete files from its
    storage"), refused (250 files), copy failed, couldn't eject (Eject button).
- Every other Done screen except Restore's (Jailbreak, Add apps, Update CG100+ both ways) ends with one plain line,
  "Add files puts your notes, tables, pictures and PDFs in CG100+ > Database > My files.", and has an **Add files**
  button beside Quit.
- The Apps step keeps its Add files panel (now with the same big drop area), for someone who wants their files to go
  with a jailbreak in the same plug-in. It is the same list and copy; the first screen is the route shown first.
- README.txt (one line: "Add files: puts your notes (.txt, .md), tables (.csv), pictures (.png, .jpg) and PDFs in
  CG100+ > Database > My files. Choose USB Flash."), the site's index (tools/site-src/index.html.in, "Your own files":
  one line), the public README and the installer's HANDOFF.md.

## 2. Files as they are, converted only when the calculator can't read them

**What changed (installer src/myfiles.rs, new; src/cudb.rs; src/apps.rs).**
- The folder is `My files` on the drive (cgos MYF_DIR), no index. Files keep the names they had, made into names
  CG100+ opens (lib/files.c `valid_long`): Latin-1 letters (é stays; Greek and the like become _), none of
  `\ / : * ? " < > |` (":" becomes "-", curly quotes plain ones), no dot or space first, at most 40 characters with
  the extension. A different file of the same name goes as "Name 2.txt"; the same bytes already there are not
  copied again; at most 250 entries in the folder (CUDB_FIND).
- As they are, byte for byte: .txt, .md, .csv (UTF-8), and PNG, JPEG and BMP pictures CG100+ decodes
  (`calc_reads` mirrors v101files' cudb_img.c: PNG not interlaced; JPEG baseline/extended 8-bit grey or colour;
  BMP uncompressed, rows up to 32 KB) of at most 4 x 768 x 432 pixels (e.g. 1536 x 864). A damaged picture is caught
  here (decoded once), not on the calculator. A PNG named .jpg goes as .png (the calculator goes by the extension).
- Converted:
  - PDFs: to `.cui` (one picture a page, the same writer as before), "Name.cui";
  - pictures over that size: fitted into 768 x 432 (the most CG100+ draws: twice the screen, so + still zooms),
    the EXIF turn applied (a phone's portrait photo stands up); photos (JPEG, WebP) as baseline JPEG q90, others PNG.
    A 12 MP phone photo becomes about 60 KB instead of 3 MB and opens at once instead of in 7-8 s;
  - pictures it can't decode at any size: progressive and CMYK JPEGs, interlaced PNGs, RLE BMPs, GIF, WebP, TIFF
    (new in the app: the image crate's codecs gpui already builds). HEIC: refused with "save it as a JPEG first";
  - Windows-1252 text (Notepad on a UK PC): to UTF-8, the only text CG100+ reads.
- **Which CG100+ is on the calculator.** 1.0.0 to 1.0.2 read only `\CUDB\` through INDEX.TXT. The installer reads
  the drive's CGOS.g3a: CG100+ from this branch on carries the marker `"CU-MYFILES 1"` (cgos/src/cudb.c
  `cudb_caps`, kept by an empty asm use so LTO and --gc-sections can't drop it; both calculator builds checked); the
  first v101files builds without it are known by their "PDFs need converting" message. No CGOS.g3a: the folder
  (whatever CG100+ goes on later reads it). A CG100+ without either: everything the old way into `\CUDB\` with
  INDEX.TXT (src/cudb.rs, unchanged apart from taking BMP/GIF/WebP/TIFF and applying the EXIF turn), and Add files
  says "This calculator's CG100+ is older than 1.0.3, so the files are converted for it. Press Back, then Update
  CG100+, to have them copied as they are." In the Apps step, when CG100+ is ticked, this app's own CG100+ decides.
  If the form changes (another calculator plugged in, CG100+ unticked) the files are converted again.
- CLI `casio-unlocked myfiles DIR FILE...` does what Add files does on a folder standing in for the drive
  (`cudb DIR FILE...` is unchanged, for v1insttest).

**Not changed here: the installer's payload still holds CG100+ 1.0.2 (ab02a7ff).** It reads only `\CUDB\`, so with
this branch as it is, files that go with a CG100+ copied in the Apps step take the old form (correctly for that
CG100+). The release has to refresh both builds from a cg100-addins main with v101files and this branch
(refresh-installer.sh does CGOS.g3a; CGOS-giac.g3a as in V1-RELEASE.md). Add files itself goes by the calculator's
own CG100+ and needs nothing more.

## 3. How it was checked

- Installer selftest: +22 checks (`myfiles_checks`, fixtures in src/testdata/ made with PIL and ImageMagick): the
  marker and the old/none cases, the names, text byte for byte (CR LF kept) and Windows text to UTF-8, .md sheet or
  note, CSV, six refusals with reasons (binary, empty, a quoted line end, .mp3, a damaged PNG, HEIC), PNG/JPEG/BMP byte
  for byte, a mislabelled PNG, `calc_reads` both ways, a 2000 x 1200 PNG made 720 x 432, a 1800 x 1000 EXIF-6 photo
  stood up at 240 x 432 (red at the top, blue at the bottom), progressive/CMYK JPEG, interlaced PNG and GIF made
  readable at the same size, a PDF as "Mark scheme.cui", one byte short refused with nothing written, exactly enough,
  the same files again (nothing), a different file of the same name numbered (once, though given twice), numbered
  names within 40 characters, 249 + 2 refused, apps + files in one space check, an old CG100+ on the drive -> CUDB.
- `tools/make-dist.sh` (both release builds, fat LTO): **selftest linux 264 checks PASSED, exe under Wine 263
  PASSED** (1.0.2: 242 / 241). Downloads: Linux tar.xz 16,607,232 B (1.0.2: 16,567,176), Windows zip 18,898,398 B
  (1.0.2: 18,620,258); both were already over 10 MB, which make-dist only notes ("link it, don't attach it"), so no
  size check fails. The +278 KB on Windows is the new picture codecs and encoders.
- cg100-addins `tests/v101insttest.py` (new, in baseline.txt: 40 of 40): the marker in cudb.c and in **both
  calculator builds** (CGOS.g3a, CGOS-giac.g3a); the installer's `myfiles` on a drive with no CG100+ (10 files under
  their names, ":" to "-", .gif to .png, .pdf to .cui, nothing else; a note, sheet, table and picture byte for byte;
  Windows text to UTF-8; a **4032 x 3024 phone photo with EXIF turn made 324 x 432, upright, under 80 KB**; a
  progressive JPEG made baseline; the PDF 2 pages; the same files again copy nothing; a different "Revision notes.txt"
  goes as "Revision notes 2.txt"), with this CG100+ (both builds: the folder) and with an older one (CUDB, INDEX.TXT,
  tools/cudb.py check passes, titles from the names); then the **sim lists them from HOME > Database > My files in
  A-to-Z order and opens each one** (no error message; the words of each note/table on screen), against CG100+'s own
  frames in tests/v101inst_ref/ (list, the PNG, the photo, the sheet, the PDF, the progressive JPEG, the Windows note),
  and lists and opens the old form too.
- v1insttest with this installer: 28 of 28 (the `cudb` command is unchanged).
- Screens: every new installer state rendered under Xvfb (tools/shot.sh, the demo states) and looked at; the first
  screen's buttons were too wide for the window with five actions (Jailbreak cut off) and were narrowed.
- `PATH=$HOME/.local/go/bin:$PATH tests/run.sh` (20 Dec 15:30), after `./build.sh cgos`, `tools/build-giac.sh`,
  `CG_ROM_MIB=8 CG_TOOLCHAIN=~/dev/cg100/toolchain-v1hw ./build.sh hwbig` and `tools/build-codemap-test.sh`:
  **ALL AT BASELINE**, v101insttest 40 of 40, v1insttest 28 of 28, v101filestest 110 of 110, v1dbtest 269 of 269.
  onbtest scored 159 of 159 against a baseline of 154 (as on main since v101files); not this job's suite, left for its
  owner. The suites below 100 % (v1apps3test, v101sheettest, v101probsimtest...) are at their baselines.
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, CGOS.g3a
  2,074,988 B; the giac build 5,162,896 B; both hold "CU-MYFILES 1".
- v101insttest needs an installer binary with the `myfiles` command: it looks in the v1 tree first, then this
  branch's tree (its target/ points into /dev/shm here, gone after a reboot: `tools/make-dist.sh` there rebuilds it),
  or `CU_INSTALLER`. Once the installer's v1 has this branch and is built, the v1 tree's binary is used.

## 4. Previews (docs/shots/v101inst/)

Installer (720 x 800, Xvfb + lavapipe, demo states):

| file | what |
|---|---|
| first.png | the first screen, nothing plugged in: the Add files row and button (lit) |
| storage.png | the first screen in USB Flash mode |
| addfiles.png | Add files before the cable: plug in, choose USB Flash; the big drop area, Choose files... |
| addfiles-drive.png | USB Flash, nothing added yet: free space |
| addfiles-ready.png | the list: names, sizes, "On calc", what was converted, one file refused; Copy lit |
| addfiles-list.png | the same while a PDF is still being read (Copy waits) |
| addfiles-old.png | a calculator with CG100+ 1.0.2: converted for it, the line saying so |
| addfiles-full.png | not enough space (red line, Copy dim) |
| addfiles-copying.png | copying |
| addfiles-done.png | Done: open CG100+ > Database > My files; Add more, Quit |
| done.png, addapps-done.png, update-done.png | the other Done screens with the My files line and Add files |
| myfiles.png | the Apps step's Add files panel (same drop area) |

Calculator (the sim, CG100+'s own frames from v101insttest): calc-list.png (My files as Add files filled it),
calc-open_photo.png (the 12 MP portrait photo, upright), calc-open_pdf.png, calc-open_sheet.png.

This job does not change the power-off, start-up or HOME screens (the only CG100+ change is the marker string).

## 5. DEVICE-TODO (~/dev/cg100/DEVICE-TODO.md, lines starting "v101inst:")

Add files on Windows end to end (drop four files, Copy, listed on the calculator, the photo upright and quick); the
same on Linux and both file choosers; a calculator with CG100+ 1.0.2 (CUDB, converted); a name with é and a
50-character name from Windows; pressing Add files before plugging in, then plugging in (USB Flash found, Copy lights;
OS Update says to replug).

## 6. Notes

- North star: nothing on the calculator changes for the student; the installer now names the task in the words a
  student has ("Add files", "notes, tables, pictures and PDFs", "My files") on the first screen and on every Done.
- The Apps step's Add files stays as a second way in (same list, same copy) because a first jailbreak is the one time
  the calculator is already in USB Flash with the app open; if Sayer prefers one way only, it is one button to remove.
