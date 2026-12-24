# REPORT v200size: 352 KB less storage, and parts open faster

CG100+ with all its parts takes **4,011,296 bytes, was 4,363,308** (−8.1 %). Every feature, language, question type, picture and animation is still there: the same code and
data, packed better. The first opening of a part is 6 to 20 % quicker than before.

**None of this was run on a real calculator.** It ran in the emulator with Casio's OS, and the unpacker also instruction by instruction in a test.

## Room left on a 4.7 MB storage

| 4,739,072 bytes of storage, in blocks of 4 KB | free before | free now |
|---|---|---|
| CG100+ with every part, and the loader's file (mpm.bin) | 344,064 | **696,320** |
| the core and A-level Maths only, and the loader | | 1,646,592 |

**Does Update CG100+ need room for the old and the new at once?**

- **In USB Flash mode: no.** Each file is written over its old one, so an update needs only what CG100+ has grown by. The loader's old file stays as `mpm.bin.bak` (16 KB).
- **Over the link to a running CG100+ (`rig reload`, the installer's cable update): nearly.** A file larger than 900 KB packed waits in `PUTPART.BIN` beside the old one. For the core
  that is 753,664 bytes, **57 KB more than is free with every part installed**. It says that there is no room and changes nothing. With one part less (Python: 208 KB) it fits. USB Flash is the way
  for a full calculator.

## The two numbers

| | before | now |
|---|---|---|
| Core, `CGOS.g3a` (storage, and RAM all the time) | 1,793,332 | 1,793,600 |
| Parts (storage) | 2,569,976 | **2,217,696** |
| **Together** | **4,363,308** | **4,011,296** |
| giac build: core / parts / together | 4,973,620 / 2,569,788 / 7,543,408 | 4,973,888 / 2,217,444 / **7,191,332** |

The goal in the brief, under 3,604,480 bytes so that the loader copies it to RAM, was met by v200core: only the core is copied, 1.76 MB.

## What was done

**1. The parts are packed in a better format** (about 177 KB). They were LZ4, which reaches 64 KB back; Solve a Question is 1.5 MB. The new one is LZ4's idea with a reach of 256 KB, a shorter form for near
matches and none at all for a distance used twice in a row (`lib/host/lzpack.c` describes it). The packer weighs every way to cut the bytes.

**2. The code is compiled so that it packs well** (about 175 KB). Two passes of the compiler shuffle registers and the order of instructions. The code is no shorter for it (0.4 %), but no two
places look alike any more. They are off for the question types, the forms, Computer Science and Discrete. For the symbolic maths, Geometry and Financial only the registers are left alone: the order is there
for speed on the real processor, which the emulator can't show.

**3. The unpacker is in assembler** (`cgos/src/unlz.S`). The first version in C made first openings 24 % slower. Now they are quicker than with LZ4. The files' check sum is quicker too.

| | before | now |
|---|---|---|
| `CGMATHS.CGP` A-level Maths | 1,545,420 | 1,281,172 |
| `CGGCSE.CGP` GCSE Maths | 249,072 | 229,152 |
| `CGPYTHON.CGP` Python 1.9.4 and 1.29 | 221,476 | 207,768 |
| `CGSCI.CGP` Chemistry, Biology, Physics | 197,112 | 181,412 |
| `CGAPPS.CGP` Geometry, Financial | 138,972 | 125,496 |
| `CGCS.CGP` Computer Science | 110,096 | 98,372 |
| `CGDISC.CGP` Discrete | 107,828 | 94,324 |

## What it costs: nothing that was measured

In the emulated calculator, first opening after a start / the next:

| | before | now |
|---|---|---|
| HOME after a start | 667 ms | 667 ms |
| Solve a Question | 534 / 75 ms | **455** / 75 ms |
| x²=9 in Calculate | 209 / 67 ms | 188 / 67 ms |
| a Python script | 107 / 57 ms | 100 / 57 ms |
| a Chemistry form | 76 / 11 ms | 63 / 11 ms |
| a GCSE type | 133 / 10 ms | 107 / 10 ms |
| a Computer Science form | 56 / 8 ms | 51 / 8 ms |

- **Exact answers:** five equations (two quadratic-like, a cubic, a quartic, sin x = 1/2) take the same time within 1 ms.
- **Heap:** opening a part takes one block as before: its unpacked size, 0.4 % and at most 8 KB more. Free at HOME: 3,337,064 (3,337,068). With Solve a Question open: 1,701,056 (1,704,284).
- **Too little memory:** as before. Parts that nothing runs in are closed, else one line says "Not enough memory" (`partstest`).
- **Static RAM:** unchanged.

## What takes the space

`cgos/tools/sizes.py [BUILD]` prints this for any build, `--files` by source file. Storage in bytes; code, tables, pictures and text are what they are in memory.

| | code | tables | pictures | text | storage before | storage now |
|---|---|---|---|---|---|---|
| Solve a Question | 1,077,020 | 420,898 | 16,050 | | 1,060,933 | 868,884 |
| Symbolic maths | 439,386 | 45,708 | | | 376,530 | 323,662 |
| Add-in base, gint, C library | 198,998 | 38,407 | 5,726 | 133 | 242,956 | 243,264 |
| GCSE Maths | 249,868 | 74,554 | | 131,200 | 248,947 | 229,028 |
| Chemistry, Biology, Physics | 185,994 | 299,649 | | 408 | 241,893 | 226,194 |
| Calculate, input, answers | 206,646 | 3,672 | 256 | | 210,574 | 210,574 |
| Statistics, Distribution | 152,636 | 3,837 | 136 | | 156,609 | 156,609 |
| Packed text, names of the parts | 9,468 | 4 | 140,752 | | 150,224 | 150,224 |
| Graph & Table | 144,452 | 1,847 | 68 | | 146,367 | 146,367 |
| HOME, search, start | 102,480 | 4,317 | 23,755 | 13,628 | 144,180 | 144,180 |
| Database, My files | 91,644 | 1,166 | 46,232 | 5 | 139,047 | 139,047 |
| Python 1.29 | 138,802 | 29,507 | 9,629 | 128 | 136,059 | 127,606 |
| Formula forms | 149,932 | 37,664 | 582 | | 146,165 | 126,845 |
| 3D Graph, Conics | 102,474 | 1,290 | 10,177 | | 113,941 | 113,941 |
| Computer Science | 91,932 | 61,777 | 96 | | 109,951 | 98,227 |
| Discrete | 105,248 | 33,950 | 28 | | 107,674 | 94,171 |
| Spreadsheet, Matrix, Vector, List | 83,212 | 814 | 7,153 | | 91,179 | 91,179 |
| Geometry | 110,422 | 9,076 | 46 | | 98,474 | 88,925 |
| Settings, System, themes | 72,052 | 4,489 | 4,240 | 1 | 80,782 | 80,782 |
| Python 1.9.4 | 95,880 | 20,351 | | 424 | 85,092 | 79,849 |
| Equation, Inequality | 61,570 | 80 | | | 61,650 | 61,650 |
| Pictures of all apps | 532 | 1,092 | 56,301 | | 57,925 | 57,925 |
| Probability Simulator | 24,858 | 3,229 | 11,405 | | 39,492 | 39,492 |
| Financial | 41,076 | 7,437 | 913 | | 40,785 | 36,863 |
| Python app | 30,160 | 1,398 | | | 31,558 | 31,558 |
| Fonts | 1,920 | 520 | 11,166 | | 13,606 | 13,606 |

The tool goes by names of files and symbols, so tables against pictures is approximate ("Packed text" stands under pictures). Its sum is within 1 % of the files.

## A limit that holds

`sizetest` is in `run.sh`. It prints this table and the files, and fails when the core or everything together is more than 1 % over `cgos/tests/sizes.txt` (17,936 and 40,112 bytes from here).
Growth that is meant: `cgos/tests/sizetest.py --update`, and say in the pull request what it is for. The check's message says so too.

## How it was checked

- **`unlztest`** (new, 132 checks) runs the built unpacker instruction by instruction: every number of literals and length of match around where a byte more says it, each kind of distance at
  both its ends, matches that run into themselves. It also fails if a byte is written outside or a register is not given back.
- The build unpacks each part again and compares it, and checks that it never overtakes its own packed bytes in memory.
- `partstest` 183, `partsgiactest` 123, `partscachetest` 53 (nothing old in the caches), `noparttest` 96, `latetest` 1856, `loadertest` 9: as on main.
- `perfbench --same` against main's simulator: 862 of 862 screens are the same. No screen was changed, so there are no pictures with this report.
- The four calculator builds have 0 errors.

## What was left, and why

| would save | what | why not now |
|---|---|---|
| about 95 KB of storage, 235 KB of RAM | Statistics, Distribution, Recursion, 3D Graph, Spreadsheet, Probability Simulator, Equation as parts | the best next step for the core. Each would take some tens of ms at its first opening, and its state has to stay in the core. The core has 303 KB of room |
| about 40 KB of both | the names the core keeps of closed parts, packed | the search reads them; those files are being changed in another job |
| about 21 KB | the order of instructions left alone in the symbolic maths and Geometry too | may cost speed on the real processor, and the emulator can't tell |
| 16 KB | near distances that are even count double in the format | a slower unpacker for 0.7 % |
| about 1 % of the parts | the compiler's newer register allocator (`-mlra`) | not trusted on this processor |

## Question for Sayer

- Nothing was found that saves a lot by giving something up. The largest single choice stays which parts are ticked: Python 208 KB, GCSE Maths 229 KB, Sciences 181 KB.

## For the installer

- Its cable update must expect "no room" when every part is there (above), and offer USB Flash.
- `parts.json` is unchanged in form. In a part's file the last number of a row says how it is packed: 2 now, 1 was LZ4. Nothing outside the build reads it.

## Notes that came in meanwhile

One (24 Dec 20:05): only the biggest and safest savings, and leave alone what other jobs are changing. Followed, with one exception: `parts.c` had to change where it unpacks and sums (two functions,
nowhere near the other job's lines). No branches in other repositories.
