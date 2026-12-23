# v200py129: Python is MicroPython 1.29 (CG100+ 2.0.0)

Branch `v200py129`, from main, main merged back in. No other repository was changed. The interpreter comes from Kin1009's
pull request #149, taken over by hand onto today's main; the commits carry their name.

**In short.** With the + on, the Python app runs MicroPython 1.29 for everybody: no switch, no extra file. With the + off
it is Casio's 1.9.4, as before. Scripts written for Casio's Python print and draw the same. New: files, statistics,
fractions, datetime, json, re and more, all in CATALOG.

**Size, please read.** CGOS.g3a is **3,307,052 B** (main: 3,119,680), under the 3,604,480 B the loader copies to RAM, so it runs
from RAM as before. The contributors' branch imp2 is not in main yet and is 3,590,032 B by itself. **With both merged the
file will be about 3.78 MB: too big for RAM, so it would run from flash**, and `ROM` in `cgos/CMakeLists.txt` has to go up.
A build padded to 3,840,028 B was tried in the emulator: it starts, HOME answers a key as fast (first frame after 1 ms), Python
opens in 0.15 s instead of 0.05, and scripts take 0.1 to 0.2 s longer at their start. imp2 has a way to keep text packed until
it is needed (LATE); the two interpreters could go there (not tried here).

**Nothing here has run on a real calculator.** The checks ran in the simulator and in an emulator with Casio's OS 02.20 and
the loader. Nothing was flashed, copied to a calculator, pushed or published.

| Casio's 1.9.4 (+ off) | 1.29 (+ on) |
|---|---|
| ![](../shots/v200py129/stats-before.png) | ![](../shots/v200py129/stats-after.png) |
| ![](../shots/v200py129/files-before.png) | ![](../shots/v200py129/files-after.png) |
| ![](../shots/v200py129/turtle-before.png) | ![](../shots/v200py129/turtle-after.png) |

## 1. One Python for everybody

*Was:* 1.9.4 with the + on too, without f-strings, files or most libraries. *Now:* both interpreters are in the add-in; every
global of 1.29 has a `p29_` in front (`cgos/mpy129/rename.h`, made by `cgos/tools/mkmpy129.py`), so they don't meet. The +
decides which one runs. Scripts stay in Casio's place.

*Checked:* `tests/v101pythontest.py` (1719) compares the app with the + off with frames of the real OS: unchanged. The source
was compared with the official v1.29.0: the files that differ are the ones named in `cgos/mpy129/CHANGES`, with the reason.

## 2. Old scripts don't notice

*Was:* 1.29 writes decimals with other last digits, words its errors differently, puts `time` or `json` in the way of a script
of that name. *Now:* decimals, error words and the order of import are Casio's. `async`, `await`, `time`, `os` and `json` are
free as names.

*Checked:* `tests/pycmptest.py` runs every script on both interpreters and compares every character of the output: 797 checks,
over 250 scripts (205 written for this, the rest run on OS 02.20 before) and 537 expressions recorded on OS 02.20. It also checks itself: that output is caught, and that a difference
is seen. 16 drawings with every function of `casioplot`, `turtle` and `matplotlib.pyplot` give the same picture on both
(`tests/py129test.py`). The example scripts of Casio's manual were run privately: the same pictures.

What is not the same, and why:

| | Reason |
|---|---|
| A missing colon or a wrong indent names the line it is on; 1.9.4 the one after | 1.29 is right |
| `random()` without a seed differs from run to run; Casio's starts the same each time | a game should not repeat |
| `round(1234, -2)` is 1200, not 1234 | Python's answer (Casio's pyplot still gets the old one, for its axes) |
| One `print` longer than 509 characters works | it is an error on 1.9.4 |
| A function can call itself about twice as deep | more room for calls |
| `open()` opens files; new string methods, three-argument `pow`, `1_000`, f-strings, `:=` | they are errors on 1.9.4 |

## 3. Libraries

Kept as they were: `math`, `random`, `turtle`, `matplotlib.pyplot`, `casioplot`. New from MicroPython: `cmath`, `time`, `os`,
`os.path`, `open()`, `json`, `re`, `struct`, `binascii`, `array`, `collections`, `heapq`, `sys`, `io`, `gc`, `errno`.

Written for CG100+ (`cgos/mpy129/pylib/`), and what each takes in the add-in:

| Module | KB | | Module | KB |
|---|---|---|---|---|
| datetime | 3.6 | | functools | 0.7 |
| statistics | 1.9 | | string | 0.3 |
| fractions | 1.7 | | itertools | 1.2 |

`math` got `gcd lcm comb perm prod fsum hypot dist cbrt`, `random` got `shuffle sample choices gauss normalvariate`, `re` got
`findall` and `split`.

CATALOG lists 22 groups of new names with the same line of help as Casio's.

*Checked:* `tests/py129libtest.py` runs 88 scripts here and in the PC's Python and compares the output.

*Not there:* `cmath`'s `tan`, `acos` and the like; `str.zfill`, `ljust`, `title`, `capitalize`; `format(date, "%Y")`
(`date.strftime("%Y")` works).

**numpy:** not started. A small one (arrays of numbers in one and two dimensions, `+ - * /`, slices, `sum`, `mean`, `dot`,
`linspace`, `zeros`) would be a job of its own in C. My guess, from the size of the modules above, is 25 to 40 KB in the
file; nothing was measured. Matrices are in the Matrix app already, so the gain is mostly for scripts copied from a computer.

## 4. Files

*Was:* scripts could not reach files. The pull request brought `open()` and `os`; a second run after a script that left a file
open crashed. *Now:* that is fixed, and add-ins and the loader's files are shut to scripts as well. A file is held in memory and written whole when it is closed, flushed, or the script ends (also after an error or AC). An existing file is
replaced only once the new one is written and read back.

- Shut to scripts: CGOS.g3a and every add-in, CG100+'s and the loader's files, Casio's system folder. "CGOS.g3a is protected".
- Full storage: `OSError: [Errno 28] No space left on device`, the old file whole. Missing: `[Errno 2] No such file or directory`.
- Fixed on the way: files never closed in a loop (`open(n, "w").write(b)`) filled the memory after 1 MB in all; and one not
  closed, then opened again to write, was lost if the new one found no room.

*Checked:* 62 file checks and the protected names in `tests/py129test.py`; a storage filled by a script on the emulated
calculator: after 58 files of 200 KB the script was told there is no space, and went on.

## 5. Safe to run, and speed

*Was:* AC did not stop `sum(range(10**9))`, a long print, `10**3000000` or a slow pattern; brackets 3000 deep froze it.
*Now:* AC stops every one, and too deep or too big is an error message. Leaving Python gives all the memory back.

*Checked:* `tests/py129safetest.py` (64 checks) in the interpreter alone. The same 57 scripts on the emulated calculator, with its
real 48 KB stack (`tests/py129emu.py safe`): no crash, no write near the stack's end, and AC back in the Shell within 0.35 s
(most in 30 ms).

Time from Run to the end in the emulator (`tests/py129emu.py speed`; a real calculator's times differ, the ratio hardly):

| Script | 1.9.4 | 1.29 | | Script | 1.9.4 | 1.29 | |
|---|---|---|---|---|---|---|---|
| loop | 1902 ms | 1495 ms | 0.79 | printing 60 lines | 43 ms | 53 ms | **1.23** |
| while | 743 ms | 648 ms | 0.87 | big numbers | 200 ms | 198 ms | 0.99 |
| floats | 739 ms | 726 ms | 0.98 | primes | 3175 ms | 2667 ms | 0.84 |
| maths | 823 ms | 709 ms | 0.86 | turtle | 2547 ms | 2575 ms | **1.01** |
| lists | 586 ms | 566 ms | 0.97 | pyplot | 1634 ms | 1530 ms | 0.94 |
| calls | 225 ms | 213 ms | 0.95 | casioplot | 4234 ms | 4118 ms | 0.97 |
| strings | 1914 ms | 1826 ms | 0.95 | | | | |

The giac build runs scripts from flash: loop 1660 ms, turtle 2745 ms, and a list of 200,000 numbers fits there too.

Two are slower: printing by 0.17 ms a line, and turtle by 1 %. Eight files of the interpreter are built for speed (7 KB) to get there.

## 6. Size and memory

| | main | now | limit |
|---|---|---|---|
| CGOS.g3a | 3,119,680 B | 3,307,052 B | 3,604,480 B (RAM) |
| static RAM ends at, normal build | | 0x081650E0 | 0x0817C000 |
| static RAM ends at, giac build | | 0x08177FA0 | 0x08180000 |
| giac build | 6,261,644 B | 6,449,176 B | runs from flash |

- `ROM` was 3 MiB; it is 3480 KiB now, just under what the loader copies to RAM.
- Start, in the emulator: HOME 0.81 s after ON when the calculator starts CG100+ again (main: 0.80), 0.24 s after the loader's
  black at a cold start (0.23). The 10 ms are the copy of the longer file.
- Keys: 579 keys in every app cost the same as on main (`tests/costtest.py`, 1.000 times).
- **Room on a 4.7 MB storage:** 4,739,072 B less CG100+ leaves **1.43 MB** for the user's files (1.62 MB before). The installer
  writes over the old CG100+ in USB Flash mode and counts its space as free, so an update needs only the difference. From
  1.0.x (1,947,324 B) that is 1.36 MB free. This is from the installer's code and the sizes; no update was run.

## 7. The guide and the help

There was no guide page for Python. Now there is [docs/PYTHON.md](../PYTHON.md), linked from the README, and a Python part in
CG100+ Help (SHIFT TOOLS in Calculate). The new English lines are in `cgos/tools/langlist.txt` for the translators.

![](../shots/v200py129/help.png)

## Suites

The full `tests/run.sh` (176 suites) on this branch with main merged in (v200hold): **ALL AT BASELINE**.

New in `tests/run.sh`: py129test 130, pycmptest 797, py129libtest 88, py129safetest 64. `tests/py129emu.py` needs the private
emulator and is not in it. One frame of ux2test is reached with one RIGHT more (the help has a part more). recurtest, v1fintest and v1smalltest
link the simulator themselves: they take the second interpreter in too.

The calculator build has 0 errors and one warning (`gt_graph.c:608`), which main has too.

## Only a real calculator can tell

In DEVICE-TODO: how fast scripts feel, a file written and read, AC on an endless loop, the start, and an update on a 4.7 MB
storage.

No inbox notes came for this job.
