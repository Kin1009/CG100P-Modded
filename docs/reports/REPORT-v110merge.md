# REPORT v110merge: five 1.1.0 branches merged into one

Branch **v110merge** in ~/dev/cg100-addins-v110merge, from main `6e7ec3df` (Merge branch 'v110implicit'). Part of
CG100+ 1.1.0. Nothing was flashed, copied to a calculator, pushed, published or released; GitHub, Discord and the Pi
were not touched. The merged branches were only merged, never changed. No emulator frame, OS byte, dump, save-state
or storage file is committed (the shots below are all from the sim).

**Inbox:** ~/dev/cg100/inbox-v110merge.md did not exist at the start, before each merge, before each full run or at
the end, so no notes were acted on.

**Other repos: none changed, no v110merge branch anywhere else.** These stay as branches, as the brief says (listed
for Sayer, not merged):

| repo | branch | head | note |
|---|---|---|---|
| ~/dev/cu-loader | v103power | 4081873 | the loader side of v103power |
| ~/dev/cu-loader | v103power-reflash | a69b2ed | needs a re-flash of the loader; never merge |
| ~/dev/cg100-installer-v110files | v110files | 8639afc | the installer's fromcalc (copies tables off the calculator); v110filestest runs it when built |

## Result

- `cd cgos && tests/run.sh` (with go on PATH, after the calculator, giac, hwbig and codemap-test builds):
  **ALL AT BASELINE** after every merge, and at the end (see the table). New: **v110mergetest 36 of 36**. Every
  merged suite is in baseline.txt at its branch's number or higher: v103powertest 42, v110searchtest 368,
  homesearchtest 48, onbtest 160, v110dailytest 81, v110filestest 42. No number was lowered.
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, CGOS.g3a
  **2,088,740 B, 8,412 B under 2 MiB**.
- `tools/build-giac.sh`: **0 errors**, CGOS-giac.g3a 5,176,608 B; static RAM .bss 502,736 + .data 7,312 +
  .gint.bss 560 = 510,608 B (inside the 1019 KiB ram region; v1giactest 52/52 starts it from flash).
- Also built for the suites: hwbig (`CG_ROM_MIB=8 CG_TOOLCHAIN=~/dev/cg100/toolchain-v1hw ./build.sh hwbig`,
  v1hwtest) and `tools/build-codemap-test.sh` (CGOS-cmtest.g3a 2,095,652 B, v101tlbtest).

| state | commit | full run | time | CGOS.g3a |
|---|---|---|---|---|
| start + v101tlbtest change (v103theme2 already in main) | b066589f | ALL AT BASELINE | 680 s | 2,090,852 B |
| + v103power | 0e8abf4d (+ be7ccce7 inflate, cb745a52 run.sh) | ALL AT BASELINE | 869 s (another lane's suites ran at the same time, load 77) | 2,091,848 B |
| + v110search | f2e959f5 | ALL AT BASELINE | 678 s | 2,083,576 B |
| + v110daily | 606b327c | ALL AT BASELINE | 708 s | 2,094,480 B |
| + v110files | fcee4bf9 | ALL AT BASELINE | 577 s | 2,088,740 B |
| final (v110mergetest 36, this report) | this report's commit | ALL AT BASELINE, 135 suites | 433 s | 2,088,740 B |

## The merges (in the brief's order)

| # | branch (head) | conflicts | how resolved |
|---|---|---|---|
| 1 | v103theme2 (e18b47d2) | none | already in main (v110trace's merge brought in c76a760d): `git merge` said "Already up to date" |
| 2 | v103power (85cf33b0) | baseline.txt | both sides' lines, the higher number (main's themetest/femboytest/theme2test/onbtest, v103powertest 42) |
| 3 | v110search (322b226e) | baseline.txt; opt1_screens.txt; opt1_search.txt | baseline as above (homesearchtest 48, onbtest 160, v110searchtest 368); the opt1 files re-recorded after checking (below) |
| 4 | v110daily (89ce807c) | baseline.txt; mkpacked.py; packed_assets.c; dist.c; stat.c; equation.c; home.c; opt1 files | below |
| 5 | v110files (88972c4f) | baseline.txt; catalog.c; help.c; opt1 files | below |

**v103power.** Its own test needed one change on main: v103powertest's host check of the packed images read every
block as LZ, but main's v110implicit tabs are zlib streams; it now skips zlib blocks (the top bit of the length), as
assets_unpack does. Its start-time limits (cold 2420 ms, restart 840 ms) then failed by 10 ms with main's zlib tabs:
see "Start time" below.

**v110search.** On main it went **7,036 B past 2 MiB** (2,104,188 B). v110daily packs HOME's lit tiles (home_sel)
as zlib; that change was brought in here, byte for byte as v110daily's packed_assets.c (opt1_packed.txt's home_sel
line is v110daily's), so the next merge has the same bytes. 2,083,576 B. v110implicittest's route to Circle,
Inequality from HOME's search changed (CIRCLE now lists five rows; the row is DOWN x3, not UP).

**v110daily.**
- mkpacked.py / packed_assets.c: the zlib set is the union, and the generated code calls zinflate_packed (below).
- dist.c / stat.c: v110daily's Clipboard offer first (`dist_offer()` on the result screen, `stat_offer()`), then
  v110search's `hs_key()` (a key the search consumed is skipped). equation.c: both blocks.
- home.c: v110search's HOME flow (the search popup, catalog_home_exit, the lit app) runs inside v110daily's
  `os_home_nest(true/false)`, and an app the search opens goes into Recent (`home_opened`) and clears the forced
  HOME (`os_home_clear`) as main.c's loop does for apps opened from the grid.
- **A bug neither branch caught:** HOME pressed in a search list (HOME's, Calculate's SHIFT CATALOG, Solve a
  Question's types) did nothing on v110search, and with v110daily's forced HOME the list was redrawn about 40 times.
  catalog.c's two search loops now leave on K_HOME as on AC/BACK; v110daily's own branch had the same fault.
  v110mergetest checks it (HOME goes HOME, the list is not drawn again).

**v110files.**
- catalog.c: v110implicit's "Circle, Inequality" entry stays, then files' "Save as CSV  My files" and "Open a CSV
  My files", last, so every entry before keeps its id.
- help.c: files' CSV lines stay at the end of "#Statistics and Distribution", before v110daily's "#Every app".
- It went **1,144 B past 2 MiB** (2,098,296 B). mkpacked.py now keeps six more images as zlib: mem_icons, ps_tabs,
  sheet_tabs, recur_tabs, dist_tail, dist_poptail: the six that save the most for their size (57 KB raw, 9.5 KB
  saved; the decoder is about as fast as LZ per byte since the inflate change). 2,088,740 B. v103powertest stays 42/42 (cold 2405 ms, restart 820 ms).

## Start time, the inflate change and the 2 MiB budget

Every packed image is unpacked at every start. With main's zlib tabs, v103power's restart was 850 ms against its
840 ms limit, and with home_sel zlib (needed for size) cold start was 2445 ms against 2420 ms. So:
- **inflate.c (be7ccce7):** codes up to 9 bits are decoded by one table look-up (FASTB), longer ones bit by bit as
  before; runs copy with memset (distance 1) or memcpy (no overlap); decode and the copy loop are built at O2. On the
  host it gives the same bytes as the old decoder on 2,800 streams, broken ones included, and is 2-3x faster.
- **zinflate_packed (f2e959f5):** the packed images (built into the add-in) skip the Adler-32 pass; the Periodic
  Table's photos, read from storage, keep it (zinflate).
- Result: cold 2405-2410 ms, restart 820 ms, under v103powertest's limits; a throwaway build without home_sel's
  inflate showed that image was the cost (2395 / 805).

| | bytes | under 2 MiB |
|---|---|---|
| main at the start (6e7ec3df) | 2,090,852 | 6,300 |
| v110search merged, before home_sel zlib | 2,104,188 | -7,036 |
| v110files merged, before the six zlib images | 2,098,296 | -1,144 |
| final | 2,088,740 | 8,412 |

v110mergetest checks the decoder on the host (ASan): python's zlib streams of every kind and the nine packed zlib
images decode right with both entry points; 2,424 broken streams never write past the buffer; no flipped bit is
taken for the image.

## v101tlbtest: load and structure, not any branch

Timed alone on main before any merge: **648 s and 942 s** in two runs. Each of its 18 emulator runs spent ~1.3 s on
the work and the rest booting and waiting; 8 of them ran one after another though they need nothing from each other.
Per run on main: 55-67 s (the giac one 116-129 s). The merged states gave the same per-run times, and in full runs
it finished at 589, 608, 642, 594, 633 and 586 s: **no branch made it slower and it never hung.**

Fixed (b066589f), same 42 checks: the runs go in three stages on a thread pool: the 13 independent ones at once (the
exit-os run, the 10 cases, cm-exit-a, giac-flash), then the three `-d` runs and cm-exit-b, then cm-exit-c. **Alone
on main: 200 s, 42/42.** In full runs it now ends at about 580-640 s, well inside run.sh's limit.

run.sh (cb745a52): each suite's timeout is now `${SUITE_TIMEOUT:-1800}` s. With two lanes' suites running at once
(load 77 on 24 cores) v1giactest took 868 s; the old limit was too close for that. Run nothing else heavy beside a
full run and every suite ends far sooner.

## Things that did not fit together, and what I did

1. **2 MiB (twice):** home_sel zlib brought forward in the search merge; six more zlib images in the files merge
   (above).
2. **Start time:** the faster inflate and zinflate_packed (above).
3. **HOME in a search list:** fixed in catalog.c (above).
4. **LINE in HOME's search (opt1 nov5/q4#2):** files' "Colour-blind Safe" row makes the list scroll, and "Sketch
   Line" loses its "Graph&Table Settings" label. The label is dropped by the existing width rule, never cut off
   (rule 2), so I left it. Seen in docs/shots/v110merge/settings-search.png.
5. **Search noise, left for a follow-up:** v110daily's "Recent Apps" row comes up for AP (Arithmetic Progression),
   and Recent Apps / Undo, Redo show for a moment while typing "AREA OF THE SHADED RE" (opt1's corpus). The right
   rows are still first once the word is typed. Suggest: daily's rows match only whole words.
6. **Colour-blind Safe and the slider thumb:** the graph lines (implicit, slider, trace) take the safe colours; the
   slider's thumb and picked-letter text stay Casio's magenta. They are a cursor, not a graph line, so I left them.
   It's in the device list.
7. **v110implicittest's route** to Circle, Inequality (DOWN x3, not UP) because v110search's list has more rows.

## Generated references: re-recorded from the merged code, every change explained

- **opt1_screens.txt / opt1_search.txt**, each merge after an A/B against the state before it:
  - search: start-up, home, open-apps and theme's 7th frame changed, all equal to v110search's (the CATALOG hint).
  - daily: 20 sequences changed. Each is daily's new search rows (Recent Apps, Undo/Redo, Copy an Answer), the
    list's scrollbar thumb (x 349-352, same text), or nov0/q12a's HOME in Recursion.
  - files: a sim with files' two CSV entries taken out gives the old search lists exactly (0 differences). The
    other changed screens are the list's or the CG100+ page's scrollbar thumb (x 349-352 / 381-384, same text) and
    the LINE list (4. above).
- **opt1_packed.txt:** only the changed images' lines, by hand (home_sel; dist_poptail, dist_tail, mem_icons,
  ps_tabs, recur_tabs). `--update` would also add sheet_status/sheet_tabs lines that main does not have, so it is
  restored after --update.
- **onb_ref/help-first.png:** Help is longer with daily's and files' lines, so its scrollbar thumb moved (x 381-384,
  y 29-31); nothing else in onbtest changed.

## New tests

**v110mergetest.py (36, in run.sh and baseline.txt)**:
- the inflate harness;
- source checks: FASTB, zinflate_packed vs zinflate, mkpacked's nine zlib images, run.sh's 1800 s, v101tlbtest's
  stages;
- HOME's search with daily: HOME in HOME's and Calculate's search lists; Binomial opened by the search, then its
  result, Clipboard Copy and paste into Calculate; HOME, then Recent, then EXE back to the result; NORMAL's facts
  card; UNDO/RECENT/CLIPBOARD find daily's rows;
- files with the rest: CSV and COLOUR from HOME's search; Large Text in daily's Clipboard and Recent; Colour-blind
  Safe in implicit, slider and trace graphs (Trace checked to be Trace); daily's undo and redo on an implicit row.

## Shots (`docs/shots/v110merge/`, all looked at)

- `daily-startup.png`, `daily-home.png`, `daily-home-dark.png`, `daily-home-full.png`, `daily-poweroff.png`:
  the daily screens as PNG previews (start-up is HOME's first frame with the search hint; power-off ends black).
- `daily-screens.png`: the above plus HOME with Large Text + Colour-blind Safe and HOME + off (Casio's, no hint).
- `daily-poweroff-sequence.png`: the power-off effect (logo, CRT line, dot, black, OS off).
- `home-together.png`: HOME's hint and Question on HOME, the NOR list, HOME back from it, Binomial from search,
  daily's Clipboard over it, Recent in Light/Dark/Large Text, EXE back to the result, theme2's Theme picker (and
  with Large Text), search UNDO.
- `settings-search.png`: search CSV and its card, COLOUR and the CG100+ page it opens (Question on HOME with the
  Accessibility rows), LARGE, the page with Large Text on, Clipboard in Large Text, the LINE list.
- `graph-together.png`: implicit circle + y=x standard / Colour-blind Safe / Dark; sliders standard / Colour-blind
  Safe / Large Text; Trace on y2 standard / Colour-blind Safe; the function list's boxes; Table's CSV Save As and
  Complete!; Table's Tools in Large Text.
- `undo-gt.png`: daily's undo and redo on an implicit row in Graph&Table.

## Real calculator only (lines in ~/dev/cg100/DEVICE-TODO.md, "v110merge:")

Cold start and restart time with nine zlib images and the new inflate; HOME in search lists; Binomial from search,
then Copy and paste; Large Text in Recent/Clipboard and Colour-blind Safe on the implicit/slider/trace graphs; the
giac build starting and searching.

## Main has moved since this branch started (for whoever merges v110merge)

main is now b76d74f7 (Merge branch 'v110learn'). A dry run (`git merge-tree`, nothing written) of main into
v110merge conflicts in catalog.c, database.c, packed_assets.c, mkpacked.py, ux2test.py, baseline.txt and the three
opt1 files. Both sides changed mkpacked.py's zlib set:
- v110learn: stat_tabs, eq_tabs, ps_icons, dist_icons, mem_icons, ps_tabs, sheet_tabs, eq_icons, recur_tabs;
- here: home_sel, stat_tabs, eq_tabs, mem_icons, ps_tabs, sheet_tabs, recur_tabs, dist_tail, dist_poptail.

Their union is 12 images, so both CGOS.g3a's size and v103powertest's start times need measuring after that merge.
main's tip builds with 0 errors at 2,089,156 B (measured from a /tmp export); its own savings overlap with this
branch's, so the two can't be added up. I didn't merge main: it was not in the brief.
