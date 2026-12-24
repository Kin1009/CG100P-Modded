# How CG100+ is put together

CG100+ is a **core** and **parts**. The core (`CGOS.g3a`) is what everyone needs all the time: HOME, Calculate, graphs, input,
drawing, search, settings. A part is a subject or an app that is opened now and then. Parts are files of their own beside the core
(`CG*.CGP`). They stay in storage until they are opened, and take no RAM until then.

| file | what | needs |
|---|---|---|
| `CGOS.g3a` | the core | |
| `CGMATHS.CGP` | A-level Maths: the symbolic maths (exact answers, equations, the Working), Solve a Question, the formula forms | |
| `CGPYTHON.CGP` | Python: Casio's MicroPython 1.9.4, and 1.29 with the extras on | |
| `CGSCI.CGP` | Chemistry, Biology and Physics in Database | |
| `CGGCSE.CGP` | GCSE Maths: Exam Board GCSE and its question types | `CGMATHS.CGP` |
| `CGCS.CGP` | Computer Science (AQA 7517) in Database, and Base-N's TOOLS | |
| `CGDISC.CGP` | Discrete (AQA Further Maths 7367, and what Edexcel's and OCR's Decision ask beyond it) in Solve a Question | `CGCS.CGP` |
| `CGAPPS.CGP` | The Geometry and Financial apps | |
| `CGGIAC.CGP` | giac: exact answers for what CG100+'s own maths can't do. 3 MB, so only with the 15 MB storage unlock | `CGMATHS.CGP` |

There is **one build**. People differ only in which parts are on their calculator (below). giac is a part too, but not made like the others: "giac", below.

## Adding a subject or a big app: how to add one

It goes in a part, not in the core. What it costs everyone is its names and key words in the core (GCSE Maths: 31 KB for 250 KB, Computer Science: 5 KB for 109 KB).

1. Its source files are its own (`cgos/src/sci_gcse.c` is an example). What the rest of CG100+ calls of it is ordinary functions.
2. `cgos/CMakeLists.txt`: a pack in `LATE` (`gcse=src/sci_gcse.c.obj`), and a file in `PARTS` (`CGGCSE.CGP=gcse`). A file may have several packs;
   each is opened by itself. The build finds every call into it and makes its stub.
3. `cgos/parts-info.json`: its title and one line for people, what it needs, whether it is there by default.
4. Lists and searches show it while it is closed: `PART_KEEP(table) = {...}` beside the table, `PART_KEPT(table)` where the list is made
   (`cgos/src/parts.h`). The build copies the texts into the core, so there is no second list to look after.
5. It may not be installed. Rows of it: only if `PART_THERE(name)`. An app of its own: `if(!PART_READY(name, behind)) return;` says why it
   can't be opened. An extra to something else (an exact form beside a decimal): `PART_QUIET(name)`, and nothing is said.
6. `tests/latetest.py` (no pointer into it is left outside), `tests/partstest.py` (its files on the emulated calculator),
   `tests/noparttest.py` (CG100+ without it): add its case to the last two.

**What may not go in a part:** what runs at every key or frame, what runs from an interrupt, and what is needed to show an error. Nothing
outside a part may keep a pointer to its code or constants: `latetest.py` looks for those. File calls are the core's, with the core's buffers.

**The limit.** The build stops when the core is over 2 MiB (`ROM_K`), and prints core, parts and all of it. That is well under what the
loader copies to RAM (3,633,152 bytes), on purpose: what the core takes, the heap loses, and Python, the pictures and the parts live there.
A part has no limit but the storage. If the core is at its limit, something in it belongs in a part.

## Which parts belong together

A part may call another one's functions; then it needs that file.

| | calls | without it |
|---|---|---|
| Solve a Question, formula forms | the symbolic maths, each other | in one file for that reason |
| Python 1.29 | Casio's 1.9.4 (the shell's helpers) | in one file |
| Chemistry, Biology, Physics | the core only | |
| Computer Science | the core only | Base-N's TOOLS says so |
| GCSE Maths | the symbolic maths | no Exam Board GCSE |
| Discrete | Computer Science's screens (`cs_run_for`: it hands over its topics for the length of the call) | no Further: Discrete |
| Geometry, Financial | the core only | the app says so; its rows are in no search |

An AQA A-level student needs the core and A-level Maths. Physics, Chemistry, Biology, Computer Science, GCSE and Python are choices. **The default is all of them:**
nobody loses what CG100+ 1.0 had. Edexcel and the further types share their code with AQA's (one solver, one table), so they are not files of
their own.

**A part that isn't installed is not an error.** Its rows are in no list, menu or search. What needs it all the same says one plain line
(“Can't open Python / It isn't installed”). An Exam Board of GCSE counts as AQA until the part is there again; the setting stays. Copy the file to the
calculator and it is there the next time its list is opened: nothing to switch on.

## How a part gets into memory

Addresses are free, RAM is not. The add-in has a page table (lib/codemap.c, one word for each 4 KiB) that both the add-in's and the OS side's miss
handlers read. So **every part has addresses of its own**, from 0x00680000 up (giac's file: 0x01000000), and memory only while it is open. Two parts can
be open at once and call each other, for no part ever lies where another one is linked to.

1. Code outside a part calls one of its functions. What it reaches is a stub in the core (lib/coldlink.py makes one for each function of a part that
   anything else names). Open: the stub counts the call, jumps, and counts it back on return; a call from part to part is a jump alone.
2. Not open: one block of the heap, one read of the file, its bytes' sum compared with the one **the core was linked with**, unpacked (LZ4), data
   cache written back, instruction cache dropped. Then the jump.
3. It stays open. When memory runs short, parts that no call is in are closed, the one not used longest first. A part that another open one
   is being called from stays too.
4. A part that can't be opened is remembered: its stubs answer 0 (no rows, not found, false) without a look at storage, until its app is opened again.

A part's variables have addresses behind its code. They get memory from the heap at its first opening, set to 0, and keep it: they have their values while the
part is closed. (The core's own are in static RAM, which has 512 KiB for the add-in and gint together. The few variables of a part that something else names are
there too: lib/coldlink.py finds them.)

File calls hand control to the OS, so a part is read once, when it is opened, never at a key or a frame. A plain sum in Calculate
opens nothing; the first equation opens the symbolic maths.

## When core and parts don't fit

The core and its parts carry the same mark (8 hex digits, made from the code of all of them), and the core knows each part's length and sum. A file from another
build, a damaged or a cut-off one is never run: “It's from another version of CG100+” or “Its file is damaged”, and CG100+ goes on. This also covers a file that
is replaced, moved or deleted while CG100+ runs (a cable, the Memory app): what is open goes on, and what is opened next is checked.

An update copies the parts first and the core last. Cable out in between: the old core still starts and says that the new parts are of another version.
By hand: copy all the files, in any order. The file format is in `lib/coldlink.py` (`write_parts`); the installer reads `parts.json`, which the build writes.

## The loader

Nothing new is asked of it. The core is under its limit, so every loader that starts CG100+ 1.0 copies it to RAM as before. giac's file runs from flash,
but that is CG100+'s own doing: the loader doesn't know of it, and one without a flash mode (0.5.15) does as well.

## The ways that were compared

CG100+ had grown to 3,577,108 bytes of the 3,604,480 the loader copies, and every new subject meant squeezing bytes out of the others. Most of that RAM held things that were not in use.

| | A: one file, only its start copied | B: parts run in place from flash | **C: parts in files of their own** | D: all from flash, hot code in RAM | E: larger limit (1 MiB pages) |
|---|---|---|---|---|---|
| RAM all the time | as C | as C | **the core** | least | all, and growing |
| storage | as C | more: not packed | the core and the parts chosen | about 5 MB: not packed | all, and growing |
| opening the largest part | as C | a page table, about 270 file calls | read and unpacked once | nothing | nothing |
| asks of the loader | a new one, or it all runs from flash | nothing new | **nothing** | nothing new | a new one |
| after every write to storage | nothing | the page table again: the OS moves files | nothing | the page table again | nothing |
| people choose subjects | no | if in files | **yes** | no | no |
| goes wrong when | the file is replaced while it runs | as A, and at every write | core and parts of different builds: checked | every key slower | the heap is eaten |

For giac B was the only one left: 3 MB of code is too large to unpack into RAM. The next section says how the OS's moving of files was dealt with.

Deflate or LZ4: Python 1.29 (178 KB) opened in 185 ms from 118 KB of deflate and in 59 ms from 136 KB of LZ4, in the emulator. So LZ4.

## giac

giac (Bernard Parisse's, 3 MB of code) is asked when CG100+'s own symbolic maths has no exact answer. Its file is used where it lies in flash. Until 24 Dec 2026 it
was linked into a second build of CG100+, for calculators with the 15 MB storage. Columns "giac build" below are that one.

**It is a program of its own**, not a piece of the core's link: `cgos/giac/part.c` with giac's library and its own C library, linked at 0x01000000 by
`cgos/giac/giac.ld`. The two meet in one small header, `cgos/giac/giac_part.h`: a table of functions on each side (start, eval, halt; memory, clock, timer), and a
mark in the file, `GIACRUN1`, that changes when the header does. So the core is the same bytes whether giac's library was there or not, a core built by GitHub works with
a file built elsewhere, and an update of CG100+ needn't send 3 MB again.

**Its pages are mapped for one call and no longer.** The OS moves files whenever storage is written, also by itself, and running a page that has moved would run
whatever lies there now. There are too many writers to keep a list of (Python, the variables, My Files, the cable), so there is none. Before each sum
`src/giac_run.c` asks the OS where each 4 KiB of the file is, puts that in the page table, runs giac, and takes the pages out again. While giac runs nothing writes:
it has no file calls. That costs 47 ms for each question to giac, whose sums take 100 ms to some seconds.

**Checks.** The header (length, mark, its CRC) at every use. The whole image, 58 ms, before a file's first use, and again when the header is another, after a cable
session, and when CG100+'s own file calls touched it. Nothing of it is read at the start.

**Its memory** is the heap's: 176 KB of variables and blocks from 128 KB up, 300 KB for every sum tried. It is given back when parts are closed for want of
memory. If giac runs out itself, it is thrown out, all of it is freed, and the sum gets CG100+'s own answer.

**Without it** (no file, another mark, damaged, no memory) CG100+ answers as it does by itself, and says nothing at the sum. System > Version, TOOLS, Exact Maths
says whether it is there, and why not.

| | in the core's link, as the other parts | a second build, as before | unpacked into RAM | **a program of its own, in place** |
|---|---|---|---|---|
| builds to make, test and offer | one | two | one | **one** |
| the core with and without giac's library | two different files | two | two | **the same** |
| an update of CG100+ sends giac again | yes | yes | yes | **only if giac changed** |
| memory | 300 KB while it is used | 176 KB of it all the time | 3.3 MB, all there is | **300 KB while it is used** |
| after a write to storage | the pages again | the add-in's own code may have moved | nothing | **the pages again: at every use** |

Tests: `tests/giacparttest.py` (the file moved by us and by the OS, damaged, swapped, deleted between two sums; memory; AC), `tests/v1giactest.py` and `tests/giac1test.py`
(the answers), `tests/v200usbtest.py` (a cable session between two sums).

## Numbers

In the emulated calculator (45 million instructions a second), before (CG100+ with everything in one file, no GCSE) and now. "First" is the first opening after
a start: the part is read from storage and unpacked. "Again" is the next one. The real calculator's times for reading storage can differ.

| | before | now | giac build before | giac build now |
|---|---|---|---|---|
| `CGOS.g3a` | 3,623,780 | **1,827,312** | 7,497,796 | 5,000,520 |
| parts, all five | | 2,063,936 | | 2,064,096 |
| bytes copied to RAM | 3,595,108 | **1,798,640** | 0 (from flash) | 0 (from flash) |
| HOME after a start | 795 ms | 714 ms | 763 ms | 749 ms |
| free heap at HOME | 830,976 | **3,288,528** | 4,962,792 | 5,051,964 |

| first / again, in ms; free heap then | before | now | giac build before | giac build now |
|---|---|---|---|---|
| Solve a Question | 67 / 67; 778,612 | 379 / 68; 2,051,784 | 66 / 67; 4,910,428 | 443 / 68; 3,815,216 |
| one of its types | 11 / 11; 820,172 | 11 / 11; 2,093,340 | 11 / 11; 4,951,984 | 11 / 11; 3,856,772 |
| x²=9 in Calculate | 70 / 67; 600,524 | 207 / 66; 2,549,972 | 70 / 67; 4,732,232 | 271 / 66; 4,313,436 |
| a Python script | none: it failed for want of memory; 39,928 | 102 / 52; 1,919,772 | 234 / 238; 3,778,416 | 294 / 180; 3,683,208 |
| a Chemistry form | 143 / 143; 805,224 | 76 / 11; 3,006,076 | 11 / 11; 4,900,904 | 140 / 11; 4,769,512 |
| a GCSE type | not in it | 133 / 10; 2,764,412 | not in it | 196 / 10; 4,527,848 |
| a Computer Science form | 13 / 18; 808,440 (number tools only) | 56 / 8; 3,087,728 | 8 / 8; 4,901,992 | 119 / 8; 4,851,164 |

Storage, in bytes (`parts.json` of a build has them): A-level Maths 1,288,080, GCSE Maths 249,056, Python 221,412, Sciences 196,912, Computer Science
108,476. The core with A-level Maths, what an AQA A-level student needs, is 3,115,392; everything is 3,891,248.

With everything v200join brought and main had by then (24 Dec 2026, Discrete and every board's Further options too): the core 1,901,712 (195,440 left), A-level
Maths 1,545,596, all six parts 2,431,076; HOME after a start 672 ms, free heap there 3,202,356; Solve a Question 539 / 75 ms, as the Further Maths types made its
part 258 KB bigger; the rest within 5 ms of the table.

With Geometry and Financial in a part of their own, and their new cards: the core is about 130 KB smaller again.

With giac as a part too: the core 1,794,504 (302,648 left), all parts but giac 2,580,288, giac's file 3,134,688, everything 7,509,480. HOME after a start and the free
heap there are the same with and without giac's file: 667 ms, 3,334,580.

`tests/partsmeasure.py` makes these numbers.
