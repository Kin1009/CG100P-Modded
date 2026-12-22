# REPORT v1apps2: Memory, Statistics OK, CSV files of any size, the ask panel's corner

Branch v1apps2 in ~/dev/cg100-addins-v1apps2: v1apps (f04dccdb) with main merged in (7d680742, merge
27e5af7e, no conflicts). Part of 1.0.0. Nothing was flashed, copied to a calculator, pushed or published.

## Inbox

~/dev/cg100/inbox-v1apps2.md did not exist at the start, before each major step (the Memory app, the full
suite run) or at the end. No inbox notes were acted on.

## 1. Memory app (HOME I)

**What was wrong.** HOME's Memory opened CG100+'s "Not built yet" stub (apps.c).

**What changed.** `cgos/src/memory.c` (new) draws the app as OS 02.20 does. Everything was measured on
the fx-CG100 emulator running Casio's own OS 02.20 from a reset machine (cgemu `--state-in`, storage
holding only the files each test put there).

- **Main Memory tab.** The status bar shows "N Bytes Free": 61440 on a reset calculator, minus every
  group except ALPHA MEM and SETUP. "Main Memory" is in blue. The groups are listed by name with icon,
  name, ':' and size; a group that holds items has a chevron, and the lit row has its badge. Six rows
  show, the list wraps at both ends, and the scrollbar is the OS's.
  - Groups and sizes as the OS gives them:
    - ALPHA MEM 696 and SETUP 200, always.
    - LISTFILE: LIST n is 36 + 12 per element, and LISTFILE k is the sum of its lists.
    - MAT_VCT: MAT X and VCT X are 36 + 12 per element.
    - The apps' own groups, once the app has been used:
      - SYSTEM (Calculate): 44, plus 52 + 4 per token for each history line (64 for "1+2", 68 for "3x45").
      - DIST 744.
      - TABLE 56 and Y=DATA 40 (Graph&Table).
      - RECURSION 236.
      - NUMINEQ 72, once a degree is chosen.
      - STAT 1164 and Y=DATA 152 (Statistics).
  - OK on LISTFILE or MAT_VCT opens it; BACK leaves it with the group lit.
  - Tools: Backup > (Save Backup Data, Load Backup Data), Save As, Delete.
  - Delete asks "Delete?" (OK / Cancel, title row 49) and the data goes for good:
    - ALPHA MEM's A-Z, r and theta become 0 (the group stays, at 696, as on the OS).
    - SETUP is reset to the default setup.
    - A list, a list file, a matrix or a vector is emptied.
    - SYSTEM empties Calculate's history; SYSTEM then disappears until Calculate is opened again, as on the OS.
    - An app's group is hidden until that app is used again (see below).
  - An app's group shows when either is true:
    - The app was used in this session. main.c and the sim mark it when it opens
      (`memory_app_opened`), and Num Ineq marks itself when a degree is chosen. Statistics is marked
      when it opens: on the OS, STAT comes with a chosen type, and CG100+ always has one.
    - The app's state is in CG100P.VAR: Calculate's history, Distribution's, Recursion's or
      Statistics' record, or Num Ineq's record with a degree.

    The marks are kept in RAM only. A stored mark would make opening and leaving an app that changed
    nothing write CG100P.VAR, and vartest forbids that: an earlier version of this job broke it. Deleting
    an app's group hides it until the app is used again. Its saved state stays, so Statistics and the
    others keep their setup.
- **Storage Memory tab** (NEXTTAB / PREVTAB):
  - The status bar shows "N KBytes Free", or "N Bytes Free" under 10000000 (measured: 7598080).
  - "SMEM" is in blue; inside a folder, its path follows in black ("SMEM \\AB").
  - Folders come first, then files by name whatever the case. Each file's icon depends on its kind
    (csv, g4m, picture bmp/g3p/g4p, E-CON s4n/s4t, any other).
  - Sizes as the OS writes them: under 10000 in bytes, then whole K, then whole M, cut not rounded
    (10000 is "9K", 1048575 "1023K", 1048576 "1M").
  - "No Data" shows when the folder is empty.
  - Tools: Load, Folder > (Make Folder, Rename Folder), Detail, Delete. An empty folder offers only
    Folder > Make Folder.
    - Make Folder: "Folder Name:" with the alpha lock on; the new folder is then lit.
    - Rename Folder: "Rename:" holds the old name, cursor at the start.
    - Delete: "Delete?". A folder goes with everything in it; the cursor stays on the same row.
    - Detail: name, kind ("CSV File", "Memory File", "Python File", "Bitmap File", "Picture File",
      "E-CON5 File", "Unavailable File") and "Size(Byte):N". Arrows show that more files come before or
      after; UP and DOWN step through the folder's files; BACK returns to the list on that file.
    - Load on anything but a .g4m file says "Invalid Type", as the OS does.
  - Free space is counted as the OS counts it: each file rounds up to 4 KB clusters and each folder
    takes one, out of the reset calculator's 13800 KB. In cgemu with CGOS.g3a and mpm.bin stored,
    CG100+ said 12148 KBytes Free and Casio's Memory app said 12148 too.
- Pictures: the OS's icons, badge, chevron, Detail arrows, the tab bars and the status bar's battery
  were cut from OS frames into `cgos/assets/mem_*.png` and packed by tools/mkpacked.py.
- `lib/files.c`:
  - New `file_rename` (BFile_Rename, which the toolchain's gint already maps for the CG100).
  - Names may be three folders deep (`A\\B\\C\\NAME`), as the Memory app makes them.
  - The path buffer grew from 72 to 100 characters.
  - The sim has the same functions (`cgos/sim/sim.c`), and its mkdir and delete now handle folders inside folders.

**Not done, and why.** Main Memory's Save As, Backup (Save and Load) and Storage's Load of a .g4m file
say "Use the OS's own / Memory app for this". The same pattern is already used where CG100+ leaves a job
to the OS: System > Reset > Storage. These need Casio's g4m format. Its layout is known from files the
OS wrote (ALPHAMEM.g4m 772 B, LIST1.g4m 128 B, BACKUP.g4m 1016 / 1208 B), but the 16-bit check word at
offset 0x1C is not. Byte and word sums (plain, inverted, negated, from several starts) and the common
CRC-16 polynomials all failed. A file CG100+ wrote would most likely be refused by the OS, so none is
written. The apps' groups have the OS's sizes but are only shown, not saved as data.

**How it was checked.** v1apps2test has 61 new Memory frames, each the real OS's frame and compared at
0 pixels:

| Case | Frames | What it covers |
|---|---|---|
| sm | 27 | Storage: Tools, Folder submenu, Make Folder AB, inside AB, Load "Invalid Type", Detail and its arrows, Delete, Rename AB to CAB, delete the folder |
| mm | 15 | Main Memory with Lists 1 and 2: LISTFILE group, Tools, Backup submenu, Delete LIST 2, Delete ALPHA MEM, tabs |
| sx | 9 | Twelve kinds of file: every icon, scrolling, wrap at both ends, the scrollbar, Detail on .py and .s4t |
| ag | 7 | The apps' groups after Calculate "1+2", Distribution, Graph&Table and Recursion: delete DIST, delete SYSTEM, SYSTEM back at 44 after Calculate opens |
| sizes | 3 | Sizes 9999 to 2097151 (bytes, K, M), and "Bytes Free" under 10000000 |

The calculator build also ran the app in cgemu (CGOS.g3a on Casio's OS through the real BFile calls).
Make Folder AB, a folder D inside it, Rename AB to CAB, deleting CAB with D inside it, and deleting a
file all worked, and the free space went up and down by 4 KB a step. The device checks are in
DEVICE-TODO.md (4 lines).

## 2. Statistics List Editor OK / EXE

**What was wrong.** OK or EXE on a cell, the SUB row or a list header opened a cell editor or a type popup.

**What changed.** On OS 02.20 with a type already chosen, OK and EXE (without typing) only switch to the
Setup tab. stat.c `key_list` now calls `to_setup()`. The OS's "Select Type" popup opens by itself only
on a never-used calculator; CG100+ always starts with Calculate Summary Statistics.

**How it was checked.** v1apps2test has 19 frames (ok_t1..ok_t9: on a cell, the SUB row and headers, after
typing and without), recorded from the OS and compared at 0 px.

## 3. CSV files of any size

**What was wrong.** A CSV file was read whole into one buffer, and built whole in RAM before being written.

**What changed.** csvio.c reads through a small source that fetches 8 KB parts (`file_read_part`) and
parses in two passes. It writes by counting the bytes first, then writing 8 KB parts with the new
`file_write_part_exact` (lib/files.c: exact size, no pad byte), moving the progress bar for each part.
A failed write deletes the half-written file. The largest buffer is 8192 bytes, whatever the file's size.

**How it was checked.**
- In cgemu, a 999 x 5 CSV (52630 B): the OS's Statistics loaded it and saved it as FILE1.csv (53633 B).
  The old and new CG100+ builds both wrote the same bytes as the OS.
- In cgemu, a 999 x 26 CSV (268531 B): the OS says "Memory ERROR" (its 61440-byte Main Memory). Both
  CG100+ builds load and save it, and their outputs are identical (273748 B).
- v1apps2test checks both saves byte for byte (`saves`: big5 against the OS's file, big26 against
  CGOS.g3a's) and that the buffer never passes 8192 bytes (`heaps`, SIM_HEAPLOG).
- DEVICE-TODO.md has a line for the 999 x 26 file on the real calculator.

## 4. popup_ask's 2 px corner

**What was wrong.** v1appstest allowed 2 px on i_over1 and i_over2: the stretched ask panel's corner
pixels.

**What changed.** popup.c `stretched_panel` paints those two pixels black, as the OS has them. The
allowance is gone: v1appstest.py has no tolerance code, and cases.json has no "tol".

**How it was checked.** v1appstest 247/247 at 0 px.

## Found on the way: the giac build's static RAM

`tools/build-giac.sh` failed to link: region `ram` overflowed by 13920 bytes. Most of that was already
there from v1apps (csvio.c's file lists, 8208 B; the Website page's QR matrix, 2401 B), and memory.c
added 4625 B. All three now use the heap:
- csvio's lists are allocated while a CSV dialog is open.
- Memory's item table is allocated while the app is open.
- website.c builds its QR code in its caller's own buffer.

That freed 15.1 KB of static RAM.

## Tests and builds

- `cd cgos && tests/run.sh` in this worktree, after `./build.sh cgos` and `tools/build-giac.sh`: exit 0,
  all **102 suites at baseline** (49701 checks passed, none below). The only baseline change is
  **v1apps2test 25 → 86** (61 Memory frames added).
- An earlier full run flagged two suites. Both were fixed before the run above:
  - vartest 152/153. Opening Calculate and leaving it wrote CG100P.VAR because of the first, stored
    version of the app marks; they are now RAM only.
  - v1giactest 49/50. The OS's busy spinner was caught mid-turn in one frame while 100 suites ran at
    once; the giac result itself was identical. It passed 50/50 in the next run.
- v1apps2test (new for this job, in run.sh through baseline.txt): 80 frames at 0 px (19 Statistics OK, 61
  Memory), 2 byte-for-byte CSV saves, 4 heap checks.
- v1appstest 247/247 at 0 px (no tolerance left).
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: exit 0, **0 errors**,
  18 warnings, none in a file this job changed. CGOS.g3a is 1660528 bytes (13.8 KB more than before the
  Memory app).
- `tools/build-giac.sh`: exit 0 (CGOS-giac.g3a 4750996 bytes). Before the static-RAM fix above it did not link.

## Device checks (~/dev/cg100/DEVICE-TODO.md)

- v1apps2: Statistics, a 999 x 26 CSV, Load then Save As (time each; the OS itself says Memory ERROR).
- v1apps2: Memory > Storage Memory's free space against Casio's Memory app on the same calculator.
- v1apps2: Make Folder AB, a folder D inside it, Rename AB to CAB (seen on a PC over USB).
- v1apps2: Delete a folder with files in it; delete a single file.
- v1apps2: Main Memory sizes with lists; Delete LIST 2 and ALPHA MEM, and what Statistics and Calculate show after.

## Branches in other repos

- casio-emu: branch **v1apps2** in the worktree ~/dev/cg100/casio-emu/casio-cg50-v1apps2 (from v1apps
  ace708b), commit 76d6477. It adds cgemu `--state-in` / `--state-out` (a machine snapshot, mode 600,
  never committed), `--file` for `--os` runs, and the g3a state cache keyed on the state file. The tests
  here do not need it: they compare against the PNGs it recorded.

## Previews (docs/shots/v1apps2/, from the sim, which matches the OS frames at 0 px)

- 01-home-unchanged.png: HOME, unchanged by this job. The power-off and startup screens are unchanged too
  (no code of theirs was touched).
- 02-memory-main-memory.png, 03-memory-listfile-group.png, 04-memory-delete-ask.png
- 05-memory-storage-files.png, 06-memory-tools-folder.png, 07-memory-inside-folder.png, 08-memory-detail.png
- 09-memory-app-groups.png, 10-memory-sizes-k-m.png

## Not done

The optional rows 5 (Statistics Interaction Plot Trace, View Window on test graphs) and 7 (SHIFT or ALPHA
followed by a key that types nothing) were not started.
