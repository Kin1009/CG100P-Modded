# REPORT-addin-size: a smaller CGOS.g3a

Branch addin-size: main 9522766b (Biology, Chemistry's second round) and restore-merge fa9e852e (v110maths3 with our work).
Nothing was run on a calculator or in an emulator: this PC has none. What was run is the simulator, and the linked add-in's bytes.

## Sizes

| build (same toolchain) | CGOS.g3a |
|---|---|
| sci-bio 41af931c, where this began | 2,771,748 |
| ... with step 1 | 2,696,932 (-74,816) |
| main 9522766b | 2,796,096 |
| ... with step 1 | 2,722,244 (-73,852) |
| origin/main ce029170 (without our work; for the start only) | 2,926,188 |
| restore-merge 1da942fe | does not link: rom over by 126,988 (the lead's figure) |
| ... with step 1 | does not link: over by 19,492 on the first link, before the packed text is in |
| ... x_solve and x_eqx packed | 3,158,640 |
| ... catalog packed | 3,127,708 (-30,932) |
| ... `-fno-inline-small-functions` for the forms' files | 3,114,968 (-12,740) |
| ... x_alg, x_mech, x_freebody, x_statnotes packed too, for the start | 3,118,120 (+3,152) |
| **with restore-merge fa9e852e** | **3,118,812: 26,916 under 3,145,728** |

The limit counts the whole file; its header is 28,676 of it, so the linker's "overflowed by" is that much too kind.

## Where the bytes are (this build)

| | bytes |
|---|---|
| code | 2,636,460: x_solve.c with its headers 501,226, cas\*.c 370,730, libraries 241,694, gt_\*.c 141,696, science 108,996, geom\* 94,924, x_formula 74,620, stat 51,664, eval 50,072, x_eqx 48,134 |
| constants | 446,756: the packs and the text 217,000, pictures (already deflated) about 125,000, the rest tables, fonts, libraries |

## What was done

1. **Late packs.** `LATE name=files` in CMakeLists.txt: all constants of those files, tables and text, are deflated on their own by
   lib/coldlink.py and unpacked once, at the first way in (`LATE(name);`, src/coldstr.h). The files with the forms need no change.
   The tables hold addresses; the packed bytes are last in .rodata, so nothing they point to moves, and coldlink checks that the
   second link gives the same bytes.
2. The files that v110maths3 had left unpacked for the start's sake (x_solve, x_eqx, catalog, x_formula) are such packs.
3. `-fno-inline-small-functions` for the forms' files. About 60 other flags were tried on four files: nothing else over 1 KB.

## Costs

| pack | in the file | RAM once unpacked | first use | time, ESTIMATE |
|---|---|---|---|---|
| solve | 87,695 | 253,040 | Solve a Question, Equation's list, HOME's search | 39 ms |
| sci | 42,294 | 139,668 | Database, HOME's search | 22 ms |
| catalog | 23,339 | 55,012 | Catalog, the search, a command's help | 9 ms |
| formula | 11,985 | 35,332 | Formula Solver, Free Body | 6 ms |
| python | 9,205 | 20,848 | the interpreter's start | 4 ms |
| notes | 4,125 | 9,520 | assumptions and comments in Statistics | 2 ms |

- The times are not measured: they scale REPORT-v110learn's 20 ms for 129,536 bytes in the emulator. The first letter in HOME's
  search after a start unpacks three packs: about 70 ms, once.
- **The start** unpacks 98,560 bytes; ce029170 unpacks 99,440. That is counted from both links. v200snaptest's timing part needs the
  emulator, so the time itself was not measured. The file is 192,624 bytes longer than ce029170's, and the loader copies it.
- **RAM**: the room is static, reserved whether a pack is unpacked or not. Static RAM is 947,808 of 1,043,456 bytes (95,648
  free). Over 512 KiB gint-cu moves the add-in's RAM to a 1 MiB page (REPORT-v1hw.md: tried in the emulator, not on a calculator).
  sci-bio's build was over it already (584 KB); ce029170 is not (399 KB). **Try this on a calculator first.**
  Python's and giac's heaps are malloc'd as before; the heap was not measured. The giac build has no packs.
- **Short of memory**: unpacking can't fail. The decoder's 9 KB are static, so there is no message to show and no half state.

## How it was checked

- tests/latetest.py (new, 370): every function and table of a pack that another file uses asks first; and a simulator in which the
  packs can't be read until asked for shows the same screens as the ordinary one on some 300 ways in: HOME's search, Database,
  each HOME app, Python, two languages, and starts after each kind of screen was left. The start asks for no pack.
- inflate.c, compiled for the PC, gives each pack's exact linked bytes from the packed ones, and those are in CGOS.g3a.
- 18 suites, NO SUITE WORSE THAN MAIN. v200snaptest 26 of 52 here, as main: the rest needs the emulator.

## What is left, for Physics and GCSE

With step 1 in, both add 268,760 bytes (2,722,244 to 2,991,004), not 355,000. So about 242,000 more are needed, and 8,000 for
the search.

1. **RAM comes first.** Their tables and text are 274,048 bytes more unpacked: 178,000 over the static limit. Subjects and `solve`
   have to share one area. HOME's search reads names from all of them at once, so it needs a list of names and words of its own
   (about 40 KB, estimate). Saves no bytes in the file.
2. **The limit itself.** The loader copies up to 3,604,480 bytes to RAM; 3 MiB is the project's own margin. That is a decision
   for the maintainers, and the only thing found here that is as large as the need.
3. x_solve.c's 501,226 bytes of code: its deflated size is 368,991, but unpacking it needs that much RAM. Moving forms to tables, as
   sci.c does, is the real saving; not estimated.
4. The flag of step 3 for the link-time optimised files: 10,000 to 25,000 (guess), but it reaches the CAS and the evaluator, so speed
   must be measured.

## Packs that take turns (addin-ram2, on origin/main c56d7613)

Fixed RAM, from the linked files: **1,000,672 to 867,008 bytes** (limit 1,043,456). The file: 3,245,476 to 3,247,976.
Trial merge with sci-phys 9e8a2081, gcse-all 977a5ff7 and gcse-fix ac6dad87: **898,864 bytes**, 144,592 free. Its file is 3,625,936
bytes, 41,936 over the limit of 3,584,000: that is still to be found. The index is then about 52 KB for 376 forms.

- One area, as large as `solve` (290,964), holds one of: `solve`, `lab` (Chemistry and Biology), `phys`, and later `gcse`.
- A pack has one address and the same bytes each time, so its own files' pointers are good whenever their code runs. `LATE(name)` lasts
  until its function returns, and then puts back the pack that was at work outside. Equation names that go to other files are copies.
- Database and HOME's search read an index on the heap: 16 KB for 136 forms (counted from the texts), kept once made. Making it takes
  a copy of each pack on the heap for a moment (135,588 bytes for `lab`); without the memory the pack is read in the area instead.
  If the index's own memory is refused, HOME's search ends with the row "Science: not enough memory", which opens Database: every form
  still opens there. The next search or visit to Database tries again. tests/scitest.py plays it (SIM_NOINDEX: how many are refused).
- ESTIMATES (6.5 MB/s, as above): `solve` 45 ms, `lab` 21 ms, each time one replaces the other; the index 21 ms, once. The start
  unpacks none of them.
- latetest.py (852): a pack that was replaced can't be read (any read stops the simulator); 475 trips between Solve a Question's and the
  science screens (HOME, BACK, menus on top, another language, a start after leaving) show the same text and pictures as the ordinary
  simulator; at each change all writable memory but the stack is searched for pointers into the pack that goes. A planted stray pointer in static memory
  and one on the heap were found, and a read of a replaced pack.
- Not run on a calculator or in the emulator.
