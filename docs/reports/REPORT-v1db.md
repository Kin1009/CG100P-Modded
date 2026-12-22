# REPORT v1db: Database as OS 02.20, and My files (people's own notes, sheets, tables, pictures, PDFs)

Branch v1db in ~/dev/cg100-addins-v1db, from main 20246446 (Merge branch 'v1apps3'). Part of 1.0.0.
Nothing was flashed, copied to a calculator, pushed or published. Every OS measurement below was made in
cgemu running Casio's own OS 02.20 (HOME DOWN DOWN DOWN RIGHT RIGHT RIGHT OK opens Database there).
No other repository was changed: no v1db branches elsewhere.

## Inbox

~/dev/cg100/inbox-v1db.md did not exist at the start, before each item, before the commits or at the end
(last read 17 Dec, just before this report). No inbox notes were acted on.

## 1. Database: the app itself

**What was wrong.** HOME > Database was the placeholder "Not built yet. HOME or BACK returns."

**What changed.** `cgos/src/database.c` (new): the Database menu as OS 02.20 ("Database" title, Periodic
Table and Fundamental Physical Constants with their icons and the > marks; UP/DOWN go round; OK, EXE or RIGHT open;
BACK and HOME as the OS). With + on, a third row **My files** (a folder icon) opens people's own files
(item 4); with + off (SIM_VANILLA) the menu is the OS's, two rows. The pictures the screens need (the table's
base, series outlines, zoom labels, dialogs, icons; 59 pictures, 106,315 bytes in the add-in) are measured
from the OS's frames into `cgos/assets/db/*.png` and packed by `cgos/tools/mkdb.py` into `db_assets.c`
(palette + LZ, unpacked to RGB565 only while Database is open, freed on the way out).

**How it was checked.** tests/v1dbtest.py (new; in run.sh via baseline.txt `v1dbtest 222 222`): 180 OS cases
replay keys from HOME in the sim (SIM_APP=os, SIM_VANILLA=1, keys starting SQRT = the Database icon on the
UK HOME) against the OS's frame for the same keys in cgemu (`tests/v1db_ref/cases.json` keeps both key
lists): **all 180 are 0 pixels different**. The only mask is the element photo on the details screens
(192-383 x 24-119, see Deviations).

## 2. Fundamental Physical Constants

**What changed.** `cgos/src/dbconst.c` (new). The six categories (Universal, Electromagnetic, Atomic &
Nuclear, Physico-Chemical, Adopted Values, My Drawer); each list with the symbols as the OS draws them, "="
and the value (10 significant digits, Norm 1, the maths font's ᴇ); the lit row's badge; OK the description
dialog (name, Symbol, Unit); TOOLS: Edit (or a digit starts a new value; "Syntax ERROR" on a bad one),
Store (Store Alpha Mem.: the letter dialog, the value goes into A-Z for Calculate), Initialize (one or All),
Add to / Delete from My Drawer, "No Data" in an empty My Drawer.

**How it was checked.** 20 flow frames + all 39 list rows (pcl_*) + all 39 description dialogs (pcd_*) at
0 px against the OS. Edited values and My Drawer survive SHIFT AC / restart (v1dbtest "saved: an edited
constant comes back").

## 3. Periodic Table

**What changed.** `cgos/src/dbtable.c` (new). The whole table as the OS: 118 elements + L* / A* cells, the
cursor ring, the header (symbol, No., weight; "Lant./No.57~71", "Acti./No.89~103"), the status line
("[OK]:Detail", "[OK]:Jump to La/Ac"), RIGHT/LEFT/UP/DOWN with the OS's own wrapping rules; + (zoom: 7 x 6
cells, its window rules), the Lanthanoids / Actinoids screens; the details screen (kind, series,
configuration, caption, the black "Weight :" bar and badge); TOOLS: Series (six outlines), Clear, Store,
Initialize Weight, Search > Name / Symbol (A-Z lists with each letter's first element badged, a letter key
jumps), Atomic No., Weight ("Not Found" over the dimmed dialog); details' TOOLS: Edit (digits and the point
inserted, 12 at most), Store, Initialize, 1↔[1] (brackets shown).

The element data (symbols, configurations, kinds, weights) and the 118 names and captions are **read from
the OS at run time** (records at 0x8069f58c and strings at 0x801a8be2 on 02.20, checked; else a scan of the
OS finds them), as CG100+ reads the OS's fonts: nothing of Casio's is copied into CG100+.

**How it was checked.** ~85 table, zoom, series, search, store and details frames at 0 px against the OS
(details masked at the photo only). In cgemu on the real OS (the calculator build, not the sim), Database >
Periodic Table and Te's details read the right name, configuration and weight from Casio's OS memory.

## 4. Saving a database, and the official one kept as Casio's

**What changed.** Edits are kept the CG100+ way (CG100P.VAR, record VA_APP_DB, written on change): edited
constants, My Drawer, edited atomic weights and the brackets shown. TOOLS > Store in the Periodic Table
writes `\<name>.csv` (number, symbol, configuration with UTF-8 superscripts, weight; CRLF) in the
storage memory, where Statistics' CSV Load and a PC read it.

**How it was checked.** v1dbtest saved: (SHIFT AC, a new run): a weight, the brackets and a constant come
back; Store writes AB.csv with 118 rows of the right shape.

## 5. My files: people's own files (+ on)

**What changed.**
- **Format** `docs/cudb.md` (CUDB version 1, with every limit): everything in `\fls0\CUDB\`, one
  `INDEX.TXT` (TYPE, FILE, TITLE per line; 200 entries, 32 KB). Notes (.TXT/.MD: headings, **bold**, lists,
  numbered items, quotes, rules), formula sheets (.MD with maths in CG100+'s syntax between `$`: fractions, powers, roots, abs,
  trig, ln/log, ∫, Σ, ≤ ≥ ≠, π θ, n!, drawn 2D as Calculate draws them), tables (.CSV, first row the
  headings), pictures and PDFs (.CUI: the PC renders each page to RGB565 with a simple run-length code and a page table). A newer
  version says "These files need a newer CG100+."; an unknown type opens to "Needs a newer CG100+".
- **PC side reference writer** `tools/cudb.py` (Python 3 + Pillow; PDFs with pdftoppm): what the Casio
  Unlocked installer (job v1inst) does; the tests build their files with it.
- **Calculator** `cgos/src/cudb.c`, `cudb_parse.c` (new): the My files list (an icon per type), OK opens;
  TOOLS > Search (letters typed; the titles containing them, "My files: C" in the title; "No title has this.") and Delete (OK/Cancel; deletes the
  file and rewrites INDEX.TXT without its line, comments kept). Viewers: notes/sheets scroll (PAGE UP/DOWN,
  64 KB at most, cut with a note); tables with frozen headings, scrolling both ways, a lit cell, TOOLS >
  Send to List (the column goes to List n in Statistics, numbers only, "Complete!"); pictures fit the
  screen, + / - zoom (fitted, then x1 to x4) and the arrows pan; PDFs fit the width, scroll, the next page follows,
  "title n/N" in the status bar. With no files: "No files yet. Add notes, sheets, tables, pictures and
  PDFs with Casio Unlocked on a PC."
- Found on the way: a table's column widths came from its first 200 rows only (columns overlapped further
  down): now from every row, a cell cut to its column; the scrollbar's thumb is at least 8 rows tall.

**How it was checked.** v1dbtest own (35): the menu with + on, the list, each viewer, search found /
nothing, Tools, Send to List and the list in Statistics, delete (the file and the INDEX.TXT line gone).

## 6. Fast with big files, safe with broken ones

**How it was checked.**
- Big: a 64 KB sheet to its end, a 999-row CSV (PAGE DOWN x130, then RIGHT), a 1152 x 648 picture zoomed and
  panned: each frame as recorded and each run under 30 s in the sim (v1dbtest big_*). Calculator speed:
  DEVICE-TODO.
- Broken (v1dbtest): an empty index, a damaged CUI (page table cut short: "File damaged"), a newer version,
  a missing file ("File missing"), a bad CSV, a binary "note", no CUDB folder: each a message, no crash.
- Fuzz: `sim --cudb-fuzz SEED N` mutates real index, note, sheet, CSV and CUI files and opens each in its
  viewer, drawing pages. v1dbtest runs 3000 (pages drawn > 0). Under ASan + UBSan (a separate sim build):
  seeds 101, 202, 303 x 10,000 files each with no error, and all 180 OS cases replayed with no error.

## 7. The giac build broke: its static RAM (found by v1giactest)

**What was wrong.** tools/build-giac.sh first failed to link ("region ram overflowed by 1872 bytes"); with
the search labels moved to the heap it linked but left 128 bytes between its static data and the 16 KB
stack, and in cgemu (cu-loader flash3) CG100+ crashed at start: the OS came back at its Language screen.

**What changed.** Database's search labels (1,888 B), constant values (312 B) and picture table (236 B) are
on the heap (malloc while in use, the values kept once loaded); `rows_of` is int8_t. The giac build now
leaves 672 bytes (main: 1,024).

**How it was checked.** v1giactest 50 of 50 (it was 7 of 31 with the crash; main's own giac build gave the
same 44+ emulator passes in a scratch worktree of main, since removed). Note for Sayer: the giac build has
only about 1 KB of static RAM spare over its stack on main too; the next few hundred bytes of static data
anyone adds will crash it at start the same way (v1giactest catches it).

## Deviations from the OS (each one CG100+ cannot do)

- No element photo on the details screen: the OS keeps them in a format CG100+ cannot read (white there).
- Store in Spreadsheet writes `\<name>.csv`: CG100+ has no Spreadsheet app (columns as the OS's A-D).
- My files is CG100+'s own, shown only with + on.

## Suites and builds

- `cd cgos && tests/run.sh` (17 Dec 17:15, after the last code change): **ALL AT BASELINE**, 104 suites; v1dbtest
  222 of 222 (new), v1giactest 50 of 50, puttest 23 of 23, gint1test 123 of 123. (puttest, gint1test and batlogtest
  only reach baseline with cgos/CGOS.g3a built, v1giactest with CGOS-giac.g3a: on an untouched checkout they
  fail the same way.)
- Calculator build (`PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`): 0 errors, no
  warnings in the new files; CGOS.g3a 1,814,216 B; the giac build 4.9 MB, under CG_ROM_MIB 8. The add-in is over the 900 KiB cable cap as main already was.

## Real-calculator checks (lines in ~/dev/cg100/DEVICE-TODO.md, "v1db:")

OS data read on the calculator (and on another OS version), an edited weight kept over SHIFT AC, Store CSV on
a PC, a constant stored into A, My files opening speeds with big files from Casio Unlocked, Delete on the
PC side, the giac build starting from flash.

## Previews (docs/shots/v1db/)

- 01-database-menu.png
- 02-constants-list.png
- 03-constant-detail.png
- 04-periodic-table.png
- 05-series-transition.png
- 06-zoom.png
- 07-lanthanoids.png
- 08-element-detail-fe.png
- 09-search-name.png
- 10-store-csv.png
- 11-database-menu-plus.png
- 12-my-files-list.png
- 13-note.png
- 14-formula-sheet.png
- 15-table.png
- 16-table-to-list.png
- 17-list-in-statistics.png
- 18-picture-zoom.png
- 19-pdf-page.png
- 20-search-found.png
- 21-damaged-file.png
- 22-delete-ask.png
- 23-no-files-yet.png
- 24-index-from-newer-version.png

01-10 are the sim with + off (as the OS); 11-24 with + on (My files). The pictures in 18 and 19 are the
tests' generated files. No Add-ins list frames.

## Commits

927444b0, bb32d2f3, 5caab37c and this report's commit, on branch v1db only.
