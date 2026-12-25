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

## The science subjects' code in their packs (size3)

Bytes of CGOS.g3a:

| step | CGOS.g3a |
|---|---|
| main bffa0b66 (PR 164) | 3,405,732 |
| the packs as Deflate64 (`pack64` in tools/deflate.py; matches from 64 KB back) | about 5,500 less |
| the code of Chemistry, Biology and Physics in their packs (`LATE_CODE`) | about 40,600 less |
| that code compiled for what deflates best (four options in CMakeLists.txt) | 12,272 less |
| all three | **3,347,332** (-58,400) |

285,820 under the limit of 3,633,152 (tests/loadertest.py). On Solve a Question the first two options cost 2,800 bytes: its
code isn't in a pack, so only its length counts.

- **How.** A pack may hold machine code behind its constants, linked to run where it is unpacked. src/coldstr.h has the rules. After each
  unpack the data cache is written back and the instruction cache dropped for those lines (coldstr.c).
- **Who can call a function that isn't there?** Nobody by name: lib/coldlink.py ends the build if a file outside the pack names one, or
  if anything but the file's own code and constants holds an address of one. The forms' table is the only way in.
- **RAM.** As before: fixed RAM 892,080, 151,376 under what the linker allows. The area is as large as its largest pack, Solve a
  Question's (309,800; Chemistry and Biology 240,528, Physics 191,428). It may have 319,488 (`SHARE_ROOM`): a pack that outgrows that ends
  the build with its name and size, and the old CGOS.g3a stays.
- **Time**, unpacking in the emulator's CPU at 45 million instructions a second, measured on a build of 23 December before PR 158: Solve a
  Question 145 ms (152 before), Biology and Chemistry 133 (67), Physics 91 (62). Once at each change between them. The start unpacks none
  of them.

How it was checked:

- tests/latecodetest.py, the real add-in in the emulated calculator with a strict model of the two caches. A round: a form, a menu on top,
  the Catalog over it, Solve a Question with a menu, the form again. Mixed: each subject and Solve opened after each other one, menus on
  top, each switched off and on. Every picture is compared with a build that has the code in the ROM:

  | session | build | pictures, all the same | instructions run from the packs |
  |---|---|---|---|
  | Chemistry, 6 rounds | this one | 36 | 7,938 |
  | Biology, 6 rounds | this one | 36 | 5,781 |
  | Physics, 6 rounds | this one | 36 | 8,370 |
  | mixed, 13 openings | this one | 30 | 4,951 |
  | Chemistry, 20 rounds | 3,587,628 (main 4cf36737 with GCSE Maths) | 121 | 78,001 |
  | Biology, 20 rounds | 3,587,628 | 121 | 20,717 |
  | Physics, 20 rounds | 3,587,628 | 121 | 17,419 |
  | mixed, 22 openings | 3,587,628 | 50 | 29,942 |

  The reference for this build is main's own. No instruction was stale in the model or run before it was written back. With the cache
  instructions switched off the model complains, as it should.
- Switched off and on in a form and in its result (Physics, the build with GCSE Maths): both as they were.
- tests/latetest.py: the packs' functions can't run in the simulator until their pack is asked for.
- Every pack of this CGOS.g3a, read by src/inflate.c, is byte for byte what was linked.
- tests/latecalltest.py: all 88,208 calls in the built add-in go to the start of a function.
- Tried and dropped: the linker's `-relax` (up to 18,208 bytes) makes some calls land behind the start of a function, and that build crashed
  at its start. LZMA packs smaller but takes 300 to 650 ms for the large packs. About 60 more compiler options for the packed code: under 400.

## With GCSE Maths (size3-gcse)

| build | CGOS.g3a | fixed RAM |
|---|---|---|
| main 7c69c13c (PR 165) | 3,347,332 | 892,080 |
| size3-gcse 8a5cceac: with gcse-final a0904086 | 3,620,016 | 937,952 |
| ... and the statistics notes' code in a pack that shares the area (size3-notes 2927f1eb) | 3,614,988 | 928,432 |
| all of it joined: gcse-join3 5767d406 | 3,623,192 | 929,488 |
| with the last Solve fixes: edx-fix9 d0bd8d2d | **3,630,124** | **929,776** |

- **GCSE Maths' code** is in its pack as far as the area has room: the largest functions first, 40 of 355 (`/fit` in CMakeLists.txt).
- **The statistics notes** had a pack of their own, for the text only. Now text and code share the area with the others: 5,028 bytes
  less, 9,520 of RAM. Every page that tests/notestest.py knows, scrolled too, in all six languages: 1,434, the same as main's.
- **Rounding.** The sciences' rule for figures near 100 % (sci.c, `fair_sf`) is switched off for GCSE Maths, which rounds as its papers do.
  As the code is now no GCSE form can reach that rule, so no test case can guard this.

### In the emulated calculator, with GCSE Maths and the notes

gcse-join3 24a446e3: 3,622,908 bytes, fixed RAM 929,488. Six rounds each, as above (a form, a menu, the Catalog, Solve a Question, the form again):

| session | pictures, all as the reference's | instructions run from the pack |
|---|---|---|
| Chemistry | 36 | 7,938 |
| Biology | 36 | 5,781 |
| Physics | 36 | 8,370 |
| GCSE Maths | 37 | 58,398 |
| the statistics notes | 36 | 221,333 |

None was stale in the model of the caches or run before it was written back; with the cache instructions switched off the model complains.
The reference is the same commit with no code in any pack. That is too long for the limit, so the Python interpreter's body was left out of it,
in a throwaway tree only; the sessions don't open Python.

gcse-join3 5767d406, the tip: 3,623,192 bytes, 9,960 under the limit, fixed RAM 929,488. The packs' functions, their lengths and addresses and
the area's address are those of 24a446e3, and lib/'s functions have the same lengths (207 of 375 sections of lib/ and the loader moved in the
ROM), so the five sessions above weren't repeated. The mixed session was, against a reference of the same commit:

| session | pictures, all as the reference's | instructions run from the packs | stale, before write-back |
|---|---|---|---|
| mixed, 32 openings | 71 | 105,819 | 0, 0 |

41 of its 42 checks passed. The other was the test's own: it wants the same result each time a form is opened, but in Hess: Same Products
the keys step the R/P cell on from where it was left, so -229 and -611 take turns, in the reference and in the ordinary simulator too.
latecodetest.py now picks only forms with the same result at the first, second and third opening. With that, on the same build: mixed, 32
openings, 42 of 42 (71 pictures, 103,274 instructions); Chemistry, 6 rounds, 13 of 13 (36 pictures, 4,023 instructions).

**The last build, edx-fix9 d0bd8d2d**: 3,630,124 bytes, 3,028 under the limit, fixed RAM 929,776 (113,680 free). The packs have the same
functions of the same lengths as in 5767d406, but the shared area lies 192 bytes higher, so all of them have new addresses and every session was
run again, against a reference of the same commit. All checks pass:

| session | pictures, all as the reference's | instructions run from the packs | stale, before write-back |
|---|---|---|---|
| mixed, 32 openings | 71 | 103,274 | 0, 0 |
| Chemistry, 3 rounds | 18 | 753 | 0, 0 |
| Biology, 3 rounds | 18 | 3,597 | 0, 0 |
| Physics, 3 rounds | 18 | 6,594 | 0, 0 |
| GCSE Maths, 3 rounds | 19 | 37,725 | 0, 0 |
| the statistics notes, 3 rounds | 18 | 130,612 | 0, 0 |

### What a Python script gets

The interpreter asks for its largest heap, then for 32 KB less each time until it gets one. Bytes, in the emulated calculator:

| build | after a start | after a long session |
|---|---|---|
| main before PR 165 | 491,520 | 491,520 |
| main with PR 165 | 524,288 | 491,520 |
| with GCSE Maths, nothing done | 491,520 | 425,984 |
| **8a5cceac, and with the notes in the area** | **491,520** | **491,520** |

- **Why less after a start:** the loader puts the code at the top of RAM, in steps of 64 KB, so a longer file takes from the heap. 524,288
  with GCSE Maths would need a file of 3,371,008 at most.
- **Why less after a long session:** the CAS kept its 220,000 bytes for good after its first use. HOME now takes them back (`cas_free`); the
  next use asks again, about 2,000 instructions.
- Python: the format of its constants' pack changed with PR 165 (Deflate64); it unpacks to the same bytes, and the interpreter's code and place are unchanged.
- Checked in the simulator: 371 sessions with a visit to HOME between two uses, and 231 with Radian set and something opened over HOME
  (TOOLS, Settings, Recent, the search, Solve), give the same text and picture with and without it. Of the 231, 54 really gave the memory
  back and used the CAS again. What the CAS hands out are 16-bit numbers, not addresses, so no search of the memory can find one that
  was kept too long; these sessions are the evidence that none is.
- **If the memory can't be had again:** "Memory ERROR", in 232 sessions without a crash. Before, the title was "Math ERROR"; a free body's typed
  value said "Syntax ERROR", and Matrix Inverse "det=0: no inverse".

### The giac build

CGOS-giac.g3a builds with GCSE Maths: 7,516,692 bytes (main's 7,054,908). Its heap is not measured. It runs from flash, which needs a loader
that this PC doesn't have, so it was never started in the emulator.

### What could still be saved

Estimates from measured parts; none of it is done.

| what | file | fixed RAM | note |
|---|---|---|---|
| the Python interpreter's code in a pack that shares the area | about -37,900 | about -20,800 | an idea for whoever looks after Python; we left it alone |
| Formula Solver's and Free Body's code in such a pack | about -37,900 | about -38,000 | medium to high risk: Solve a Question reads their tables while its own pack is at work |
| catalog's code in its pack | about -8,000 | | |
| Solve a Question's code, as far as it fits | about -1,800 | | for 8,556 bytes of code moved |
| tables outside the packs | at most -25,500 | | spread over hundreds of small ones |

### Not on a calculator yet

**This has not run on a calculator.** The emulator has no caches of its own, and the model of them is ours: how the real ones behave is
what it can't show. For whoever wants to try it:

### Ten minutes on a calculator

Copy CGOS.g3a to the calculator, start CG100+. "Search" is the CATALOG key on HOME; its letters need no ALPHA. "Result" is the next-tab key.

1. **Biology.** Search MAGNIFICATION, OK on Magnification (Biology). 4.5 EXE, DOWN, 500 EXE, 1 EXE, Result: Actual size **9.0 µm**,
   uncertainty ± **2.00 µm**. TOOLS, BACK.
2. **Solve a Question.** HOME, search PROJECTILE, OK on Projectiles (Solve a Question). 20 EXE, 30 EXE, Result: the working comes to t = **2.0408** s. TOOLS, BACK.
3. **Physics.** HOME, search REFRACTION, DOWN four times to Refraction, Critical (Physics), OK. DOWN, 1.00 EXE, 1.52 EXE, 40.0 EXE, Result: **25.0°** (25.017).
4. **Off and on.** On that result SHIFT AC, wait 10 seconds, ON: the same screen. Previous-tab, off and on again: the values are
   still there. Result: 25.0° again.
5. **Chemistry.** HOME, search MOLES, DOWN to Moles (Chemistry), OK. 5.30 EXE, then Na2CO3 with its capitals (ALPHA for the letters) EXE, DOWN twice, 250 EXE,
   Result: **0.0500 mol**, **0.200** mol dm⁻³. CATALOG over the result, BACK: the result is still there.
6. **GCSE.** HOME, 1, SETTINGS, UP six times (Exam Board), EXE, DOWN to GCSE, EXE. BACK, HOME. Search PERCENTAGE CHANGE, OK on Percentage Change (GCSE Maths).
   DOWN twice, 12.5 EXE, 19.53 EXE, Result: Original amount **17.36**.
7. **Statistics notes.** HOME, 3 (Distribution), OK on Binomial, TOOLS, DOWN, OK: "Conditions: Binomial" with numbered lines. BACK.
8. Steps 2, 5, 6 and 7 again, quickly, three times.
9. **Python after all that.** HOME, open Python, run any script of yours that draws: it runs as before.
10. HOME, set the Exam Board back.

Look for: a crash screen or a restart, a frozen screen, wrong or strange text, another number than here, a wait you notice when a
form opens (it should be under a quarter of a second). Report: the step, what was on the screen (a photo), and CG100P.LOG from the
calculator's storage. If all of it is right, say so with the calculator's OS version.
