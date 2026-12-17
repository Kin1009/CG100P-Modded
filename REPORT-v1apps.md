# REPORT v1apps: the rest of the apps for 1.0.0

Branch v1apps (from main 1f8e235). Job brief: ~/dev/cg100/brief-v1apps.md. Not chemistry or physics apps;
Database is job v1db's (next in the chain), Exam Mode stays private (branch exam1).

## 1. What CG100+ still has stubbed, partial or missing vs OS 02.20

Sources: `cgos/src/apps.c` (the weak "Not built yet" stubs), APPS-AUDIT.md (apps1, 9 Dec), KEYS-STATUS.md (keys1:
6 rules missing, 218 not checked, 324 n/a in apps not built), TODO.md "keys1 remaining" / "apps1 remaining",
REPORT-gt4.md and REPORT-s2.md "known differences", the real-OS captures in ~/dev/cg100/emu/ref/scrape.

Estimate: S = under half a job, M = about one job, L = one to two jobs, XL = three jobs or more (a job = one
chain helper run like this one). "Met" = how often a student meets it (A-level/GCSE, Casio's own manual order):
daily, often, sometimes, rarely.

### Built apps: tabs and menus still missing

| # | App > where | What the real OS does / what CG100+ does | Met | Est. |
|---|---|---|---|---|
| 1 | HOME > SETTINGS key | OS opens the full-screen "Get Started" / Website page (text "Website", "ID: xxxxxxxx", a QR code on the right; LEFT/RIGHT set the brightness, BACK returns). CG100+ does nothing. KEYS.md L47-49, L111. | often (the key is on HOME) | S-M |
| 2 | Calculate > Matrix tab > TOOLS > CSV > Load / Save As | OS: picks a CSV file in Storage with a file list, loads it into the highlighted matrix; Save As asks a file name and writes it (System > CSV Format's separators). CG100+: the menu opens, does nothing. KEYS.md L181-182. | sometimes | M (shared with 3) |
| 3 | Statistics > List editor > TOOLS > CSV > Load / Save As | Same as 2 for a list (Load fills from the selected list; Save As writes the list). CG100+: menu only. | sometimes (data from a teacher / PC) | S once 2 exists |
| 4 | Graph&Table > Table with Graph | Half-window graph: Trace, Zoom and Sketch do nothing; BACK there does not hide the tabs (REPORT-gt4.md). **Done in v1apps3 (REPORT-v1apps3.md).** | sometimes | M |
| 5 | Statistics > two-way ANOVA / test graphs | Interaction Plot: Trace does nothing; View Window on test graphs does nothing (REPORT-s2.md). | rarely | S |
| 6 | Graph&Table > Function tab, r= / Param / X= rows | Header still "Type: y=" (a fixed picture), labels not bold, Param lacks its empty Yt row; a Line row's Tools still has Change Symbol; long typed rows don't scroll sideways (REPORT-gt4.md). **Done in v1apps3 (REPORT-v1apps3.md).** | sometimes (parametric is A-level) | S-M |
| 7 | Graph&Table: SHIFT/ALPHA then a key that types nothing | CG100+ drops the SHIFT; not measured on the OS (TODO.md keys1). | rarely | S |
| 8 | Every built app: KEYS-STATUS "open" rules | 218 rules of Casio's manual not yet checked key by key (TODO.md "keys1 remaining", by section). Most are expected to hold; each needs a sim check and, where wrong, a fix. | (mixed) | L (check only), more for fixes |

### HOME apps not built ("Not built yet. HOME or BACK returns.")

| # | App (badge) | What the OS has | Met | Est. |
|---|---|---|---|---|
| 9 | Memory (I) | Main Memory list (data groups, sizes), Storage Memory file browser, TOOLS Backup / Save As / Delete / Folder / Detail. 14 reference frames. Its Storage browser is the same list CSV Load (2, 3) needs. | sometimes (freeing space, deleting a file) | M |
| 10 | Prob Sim (H) | Coin Toss, Dice Roll, Spinner, Marble Grab, Card Draw, Random Numbers; Setup, animated result table and bar chart, Bias, Store, Settings. 45 frames. Casio's random generator unknown (results can't match the OS number for number; the screens can). v1apps3: not started; what is left is in REPORT-v1apps3.md section 3. | sometimes (GCSE probability, experimental vs theoretical) | M-L |
| 11 | Conic Graphs (8) | 16 conic forms (parabola, circle, ellipse, hyperbola), coefficient form, Execute, graph with G-Solve / Trace / Zoom / Sketch. 124 frames. Circles (A-level coordinate geometry): Graph&Table already draws them since v1graph. | sometimes (circles) | L |
| 12 | Spreadsheet (B) | 26 x 999 cells, formulas, fill, sort, CATALOG spreadsheet functions, copy/paste, CSV, statistics and graphs from cells. 159 frames. | sometimes (GCSE/A-level data, iteration tables) | XL |
| 13 | Financial (F) | Simple / Compound Interest, Cash Flow, Amortization, Conversion, Cost/Sell/Margin, Days, Depreciation, Bond; solve-for, graph, Settings. 87 frames. | rarely (GCSE compound interest is done in Calculate / Recursion) | L |
| 14 | Dyna Graph (A) | Setup tab (built-in functions, coefficient range, speed, Looping), Function tab, animated graph (KEYS.md L95-96). 90 frames. | rarely (teacher demos) | M-L |
| 15 | 3D Graph (9) | Function tab (Z=, sphere, plane, line, cylinder templates), 3D graph with rotation, Trace, Zoom, View Window. 52 frames. | rarely (not in AQA 7357) | L |
| 16 | Geometry (G) | Pointer drawing, construct / transform / measure, animation. 130 frames. | rarely | XL |
| 17 | Python (D) | MicroPython file list, editor, shell, casioplot / turtle / matplotlib. 27 frames. A MicroPython port is a job of its own (size and licence). | sometimes (GCSE CS students) | XL |
| 18 | Database (C) | Job **v1db** (next in the chain): not in this job. | | (v1db) |
| 19 | Exam Mode (K) | Private by design (branch exam1); stays a stub on main. | | n/a |
| 20 | E-CON5 (L) | Needs Casio's EA-200 sensor kit; the emulator shows only "Not supported in this emulator". Cannot be checked. | never (no sensor) | n/a |

### Order of the work (most-met first, the brief's two named items at the top)
1. Matrix CSV Load / Save As, with the Storage file list it needs (2), and the same for Statistics lists (3).
2. HOME > SETTINGS Website page with the calculator ID and QR (1).
3. Then by how often a student meets them: Memory (9, reuses the file list), Table with Graph tools (4), Prob Sim (10),
   Conic Graphs (11), Spreadsheet (12), Function-tab r=/Param fixes (6), Financial (13), Dyna Graph (14), 3D Graph (15),
   Statistics small gaps (5, 7), Geometry (16), Python (17), the 218 open KEYS rules (8).

What this job finishes and what goes to briefs v1apps2 / v1apps3 is in section 3.

## 2. What was built and fixed

How the OS was measured: the real OS 02.20 in cgemu (casio-emu branch v1apps, a copy of the flash in a mode-700
/tmp directory), with files the probe itself wrote (`--file`) and the files the OS wrote read back (`--get`).
Every reference frame and file in the repo was made that way and shows only files the test put there. cgemu's HOME
is in US order, the sim's in UK order: the keys were mapped (HOME 2 -> 4, LPAR -> TAN). 199 frame cases and 16
written files, all in `cgos/tests/v1appstest.py` (tests/v1apps_ref/csv/cases.json).

| # | Item | What was wrong | What changed | How it was checked |
|---|---|---|---|---|
| 1 | HOME > SETTINGS: Website page (row 1) | SETTINGS did nothing; System > User Name showed zeros. | website.c: the OS's page, "Website", "ID: <the calculator's ID>", the wes.casio.com QR (version 8-L, the OS's own encoder: mask choice included); LEFT/RIGHT the backlight by OS steps, kept; AC/BACK/HOME back to HOME. User Name shows the same ID. (commit bf4c199) | 7 real-OS frames with made-up IDs at 0 px; the QR of 180 IDs module for module against the real OS's; keys one by one. |
| 2 | Calculate > Matrix > TOOLS > CSV > Load (row 2) | The menu did nothing. | csvio.c: the OS's file list (folders first with a chevron, then .csv files, both sorted without case, @MainMem and other files hidden, long names shown 8.3-style "verylo~1.csv", "No Data" when empty, BACK out of a folder to its row), a progress panel, then the matrix editor. Read rules as measured: UTF-8 BOM skipped; CRLF, LF, CR; a blank line is a row of zeros; a missing cell is 0; the OS's number grammar ("e5", "-", "." are 0, "1e" is 1, "007" is 7); anything else is "CSV error / in row [r] / or column [c]" with the OS's numbering; over 999 rows or the column limit "Invalid Data Size"; at or over 1E100, or a non-zero under 1E-99, an error. An error leaves the matrix as it was. | 97 Matrix Load frames at 0 px (e_*, h_*: errors, scrolling lists, folders, empty folders, every grammar case). |
| 3 | Matrix > TOOLS > CSV > Save As (row 2) | Did nothing. | The OS's Save list (ROOT, then folders; a folder shows "Save \\DATA" and one row), the File Name dialog (8 letters and digits, alpha lock on at the start with its status icon, ALPHA/SHIFT ALPHA as the OS, DEL before the cursor or after it at the start, AC clears, the cursor blinks), "[Mat_A.csv] / Already Exists / Overwrite OK?", the progress panel, "Complete!". Numbers as the OS writes them: 10 significant digits truncated, trailing zeros cut, plain from 1E-9 to under 1E10, else d.dddE+NN; every row ends CRLF; the separator and decimal comma of System > CSV Format. Nothing happens on an empty matrix (as the OS). | 16 files the OS wrote, byte for byte (31 number forms in one file, odd sizes, semicolons, decimal comma, sub names); the dialogs' frames at 0 px (cursor frames with the sim's BLINK key where cgemu caught it off). In cgemu with CGOS.g3a itself: load from a folder and a long name, save "1,2/3,4", a 3-byte "5" CRLF, and an overwrite of a longer file leaving only the new bytes. |
| 4 | Statistics > TOOLS > CSV > Load (List / File) and Save As (row 3) | Menu only. | Load > List fills from the cursor's list (columns past List 26 dropped), Load > File clears every list, fills from List 1 and puts the cursor at List 1 row 1; each list as long as its last number, 0 in the gaps. Save As writes List 1 to the last list with numbers, an empty cell where a list is shorter; with Import Sub Name On a quoted header row first (names cut to 8), and a quoted header row on load becomes the sub names (an unquoted field there: "Invalid Type", over the progress panel as the OS). | Frames at 0 px; the written files byte for byte (m6, m7, o5, p0, q0-q2, r0). |
| 5 | System > CSV Format > Import Sub Name On | CG100+ had no note. | The OS's "Attention / Only letters and numbers / are allowed for sub name ." (the (!) sign, one OK), each time On is picked; OK, EXE, BACK or AC then set On. HOME leaves it Off with the note waiting: opening System again next shows it again (another app in between drops it). | 10 frames at 0 px (att_*), including HOME then 1 then System (still Off). |
| 6 | System Manager's place | It always kept its row, even after another app (apps1test asserted that, reusing a frame not measured for that path). | As the OS: the row is kept only when System is opened again next; another app in between starts it at Reset; a page left with HOME opens again as it was (CSV Format on its row). | sm_a ... sm_g frames at 0 px; apps1test's case now compares with the real OS's frame for its own keys (LPAR UP HOME 1 HOME LPAR, apps1_ref/sys_manager_after_app.png), and its Import Sub Name case presses OK for the Attention note first. |
| 7 | Statistics List Editor headers | "List 10" ... "List 26" with a space, and a long sub name ran into the next cell. | "List10" (no space from 10 on, measured) and a sub name keeps only the letters that fit its cell ("abcdefgh" shows "abcdefg"). | l10, l19, p_q5, n_st25 frames at 0 px. |
| 8 | Number display near the top of the range (every app) | 9.9999999999×10^99 was shown as 1×10^100, a number the calculator cannot hold. | numfmt.c: a carry to 10^100 is not made; it shows 9.999999999×10^99 as the OS does (Calculate, the matrix editor). | calc_e99 and e_E991 frames at 0 px. |
| 9 | Popups shared by the above | (numineqtest's os/delall-cancel frame failed on main: no dotted rule over OK with Cancel lit.) | popup_ask: titles of several lines (4 px lower, measured) and the dotted rule over OK once Cancel is lit; the file lists' own dotted rules and scrollbar (125 rows) where the OS draws them differently from other lists; folder/document icons; the File Name cursor joins the shared blink. Other popups are unchanged: the first full run caught "No Data" drawn on the Variable popup (it draws its panel with no rows first; vartest, ux8test): "No Data" is now drawn only on the file lists. | All suites (section 5). |
| 10 | Storage access (lib/files.c, sim.c) | No way to list a folder, long names refused, writes padded to an even size. | file_find (names, folders, sizes; one folder level), names up to 40 characters, file_write_exact (no pad byte). The sim does the same over SIM_STORE. | cgemu runs with CGOS.g3a (row 3); DEVICE-TODO lines for the calculator. |

Previews (sim, SIM_VANILLA): shots/v1apps/01-settings-website-page.png, 02-home-unchanged.png (HOME itself is not
changed by this job), 03-matrix-csv-load-folders.png, 04-matrix-csv-load-scrolled.png, 05-csv-error-row-column.png,
06-matrix-after-100-columns.png, 07-save-as-file-name.png, 08-save-as-already-exists.png, 09-save-as-complete.png,
10-statistics-load-sub-names.png, 11-system-csv-format-attention.png.

Known, not fixed here (in brief v1apps2): Statistics' OK key in the List Editor opens Setup's "Select Type" on the OS
but edits the cell in CG100+ (an older difference: frames k_file3, k_save5, n_sub2, n_se2, n_se3 are left out of the
tests for it); popup_ask's panel paints 2 white pixels at its lower right corner where the OS leaves the screen behind
(i_over1, i_over2 allow 2 px); a save or load needs the whole file twice in RAM, so a 999 x 26 table may give "Memory
ERROR" on the calculator (DEVICE-TODO).

## 3. Done here, and the briefs for the rest

Done: rows 1, 2, 3 (and the System, Statistics and number-display fixes found while measuring them).
Brief ~/dev/cg100/brief-v1apps2.md: Memory app (9), Statistics OK key, CSV files of any size, the 2-px corner, then rows 5 and 7.
Brief ~/dev/cg100/brief-v1apps3.md: Table with Graph (4), Function-tab rows (6), then Prob Sim (10).
Both are in ~/dev/cg100/chain-queue.txt after "v1apps high", before "v1db high".
Left in section 1 for Sayer to queue: Conic Graphs (11), Spreadsheet (12), Financial (13), Dyna Graph (14), 3D Graph
(15), Geometry (16), Python (17), the 218 open KEYS rules (8).

## 4. Other repos, inbox, device checks

- casio-emu: worktree ~/dev/cg100/casio-emu/casio-cg50-v1apps, branch **v1apps** (from 5292c82), commit ace708b:
  Criftal's cgemu-file patch (--file, --keylog, two probe tests) plus --get NAME:FILE, --ls PATTERN, one folder level
  in --file, and the Bfile_GetFileSize / Bfile_ReadFile syscalls for the fx-CG100. Not merged, not pushed.
- Inbox: ~/dev/cg100/inbox-v1apps.md did not exist at any check (09:05, 10:11, 10:44 before finishing): no notes to act on.
- DEVICE-TODO.md: 7 v1apps lines (the ID and QR against Casio's own page, a phone scan, the backlight keys, a saved
  file on a PC, a long-named file in a folder, a 999 x 26 table, an overwrite).


## 5. Results

- `cd cgos && tests/run.sh`: ALL AT BASELINE (full run on the final code, 10:40). v1appstest 32 -> 247 (199 real-OS
  frames for CSV, System and the number display, 16 files the OS wrote, byte for byte); numineqtest 191 -> 192
  (os/delall-cancel, see row 9); apps1test 108 of 108 with its System case corrected (row 6).
- Calculator build: `./build.sh cgos` exit 0, 0 errors (CGOS.g3a). The new code has no warnings of its own.
- In cgemu with this CGOS.g3a on the real OS 02.20: CSV Load from a folder and from a long-named file, Save As
  (10-byte and 3-byte files), and an overwrite of a longer file, each read back with --get.
