# REPORT v200core: a core in RAM, subjects in files of their own

CG100+ is now a core that the loader copies to RAM (**1.8 MB instead of 3.6**) and five parts that stay in storage until they are opened: A-level Maths, Python,
Sciences, GCSE Maths, Computer Science. Nothing was cut. GCSE Maths (Criftal's #168 to #172) and all of Computer Science are in the normal build,
which had no room for them. How it works, how to add a subject and the ways that were compared: [docs/ARCHITECTURE.md](../ARCHITECTURE.md).

**None of this was run on a real calculator.** It ran in the emulator with Casio's OS and the loader, and in a strict model of the processor's
caches. The checks for a calculator are in the device list, opening times first.

## A better path

- **One build for everyone.** The giac build is a second build only because giac is 3 MB of code. As a part that *runs in place from flash* (its
  pages in the page table, nothing copied) it would be one more file on the calculators with room for it. What it needs: the page table made again after
  every write to storage, because the OS moves files. It is a job of its own.
- **Pages of 64 KiB for the core** would mean fewer misses in the processor's page table. Speed per key is as before without it, so it was left.

## Result

| | before | now | giac build before | giac build now |
|---|---|---|---|---|
| `CGOS.g3a` | 3,623,780 | 1,827,312 | 7,497,796 | 5,000,520 |
| parts | | 2,063,936 | | 2,064,096 |
| bytes copied to RAM | 3,595,108 | 1,798,640 | 0 | 0 |
| free heap at HOME | 830,976 | 3,288,528 | 4,962,792 | 5,051,964 |
| free heap with a Python script | 39,928 | 1,919,772 | 3,778,416 | 3,683,208 |
| HOME after a start | 795 ms | 714 ms | 763 ms | 749 ms |
| first opening of Solve a Question | 67 ms | 379 ms | 66 ms | 443 ms |
| the next | 67 ms | 68 ms | 67 ms | 68 ms |

"Before" is main as it was when this job joined it, without GCSE Maths. All parts, first and second opening: ARCHITECTURE.md, Numbers.

- **What costs time:** the first opening of a part after a start. A-level Maths takes about 0.3 s (0.14 s for its symbolic half alone), the others 0.05 to 0.13 s. After that
  each is as quick as before or quicker (Chemistry: 11 ms, was 143).
- **A Python script** starts in 52 ms (102 the first time). The 15 ms of the normal build before is no time to compare with: the script did not run there, the import failed for want
  of memory (below). In the giac build, where it ran, it is 180 ms, was 234.
- **Speed per key: the same.** `perfbench`: 37 sequences, 99 to 102 %. `costtest`: the same keys over the old baseline as on main. Exact answers
  take as long as before (four kinds of equation, 98 to 101 %).
- **The limit now** is on the core: the build stops above 2,097,152 bytes and prints core, parts and the sum. 269,840 are left.
  A new subject goes in a part, which has no limit but the storage.
- **Storage:** everything is 3,891,248 bytes, 267,468 more than before with GCSE (249 KB) and all of Computer Science (108 KB) in it. The core with A-level
  Maths alone is 3,115,392.

## How it was built

- **Parts have addresses of their own**, and memory only while they are open. So two that are needed at once just work: GCSE Maths calls the symbolic maths, Python 1.29 calls
  1.9.4. When memory runs short, the one unused longest is closed, never one that is being called.
- **Calls need no care in the code.** The build finds each call into a part and puts a counted stub in the core. A call from part to part costs one jump.
- **Lists and searches don't open parts.** The build copies the names and key words into the core (64 KB, from the same tables, so there is no second list).
- **A part's variables** are on the heap too, from its first opening on. With everything of both sides in, static RAM was 42 KB over its 512 KiB in the giac build;
  now 92 KB are free there and 176 KB in the normal build.
- **The loader was not changed.** The core is a smaller add-in like any other: the 1.0 loaders copy it to RAM and start it, and the newest loader starts old add-ins and old CG100+ as before.

## What must hold, and what checks it

| | |
|---|---|
| A part of another build is never run | The core knows each part's length and sums, and all files of a build carry one mark. Damaged, cut off, other build, missing: one plain line, and CG100+ goes on (`partstest`, `noparttest`) |
| The files change while CG100+ runs (cable, Memory app, rig) | What is open goes on, what is opened next is checked (`partstest`) |
| Files are read only when a part is opened | Counted in the emulator: one look and one read at an opening, none at a key (`partstest`) |
| Nothing old in the caches | A model of the caches that is stricter than the calculator: 10.5 million instructions from parts, 0 stale (`partscachetest`). It finds the fault when the write-back is taken out |
| No pointer into a closed part | Read from the finished build, all of it (`latetest`). Also: no part calls a file function |
| Too little memory | Closes what isn't used, else says so (`partstest`) |
| Both builds | `partsgiactest` is the same for giac |
| Off and on with a part open | `packstest` |
| The loader | `loadertest`: the released loader and the newest, old add-ins and new; `rigtest`: the order of sending |

![Messages](../shots/v200core/missing.png)
*A part that isn't there, is of another version, is damaged, or has no memory left.*

![Lists](../shots/v200core/lists.png)
*Lists and searches with parts missing: their rows are not offered.*

## Found on the way and mended

- Python took all of the heap for itself. An import then failed with "no module named", though the file was there. It leaves 128 KB now.
- HOME gave back the maths' memory at every start, and so opened that part at once. That bit is in the core now.
- The giac build said "Not enough memory" under the loader that runs from flash, as there is no second page table there. It uses the rest of the first.
- The Catalog and the search offered solve( and factor( with A-level Maths missing. Now they don't.
- Three copies of the search's scores on static RAM are one, on the heap.

## Still in the core, and why

For the jobs on size and speed after this one. Code by file, in KB:

| | |
|---|---|
| Runs at keys or frames: stays | geom 95, gt_graph 78, gt_sketch 25, gt_func 24, eval 50, calc 46, math2d 22, menuanim 21, catalog 28 |
| Apps that could be parts | stat 53, dist 27, recur 25, g3d 24, sheet 24, probsim 23, equation 21, eqroots 19, sysapp 20, cudb 19. Each opens at once now; as a part its first opening would cost some tens of ms (an estimate from the sizes: Computer Science, 108 KB, takes 48), and its state has to be kept in the core. Geometry (95) is the first to take |
| Database's frame and pages | sci.c 32 and about 30 more. Tangled with the search; about 60 KB for it all, judged not worth it yet |
| Python's shell and editor | python.c 21: its file list and editor are used without a script running |
| Names and key words of the parts | 64: that is what makes search work with closed parts |
| Pictures | about 95, packed; boot, HOME and themes need them at any time |
| Languages, fonts | in use at every frame; those not chosen could be a part each |

## For the installer

Not changed in this job.

- `parts.json`, written by the build beside `CGOS.g3a`, lists each file with its title, one line for people, size, checksum, what it needs and whether it is on by default. All are on by
  default: nobody loses what 1.0 had. Offer A-level Maths, Python, Sciences, GCSE Maths, Computer Science as choices; GCSE Maths brings A-level Maths with it.
- **Order of an update: parts first, the core last.** Cable out in between: the old core still starts and says that the new parts are of another version.
- **One button that repairs:** compare the marks (`CGSET:` in the core, byte 16 of each part) and copy what differs. Never leave parts of an old build
  behind: an unticked subject is deleted.
- Storage needed: the sum of the chosen files; `parts.json` has the numbers. The limits in the installer for one CGOS.g3a (900 KiB by cable) need a look.
- By hand: copy all files to the calculator's top folder, in any order.
- **A single file that unpacks itself** was looked at, by numbers only: 3,891,248 bytes, and while it unpacks 2,063,936 more, 5.96 MB together. That does not fit the 4.7 MB of a new
  calculator, and the loader would run it from flash. The separate files are the better way.

## For the SDK

`lib/codemap.c`, `lib/coldlink.py` and `lib/cg100.cmake` changed: parts as files, their stubs, their variables. cg100-sdk has older copies; an add-in that has no parts builds as before.

## For Criftal

- GCSE Maths and Computer Science are parts now. New questions go in the same files as before; `docs/ARCHITECTURE.md` says how to add a subject.
- A force pointing left: both sides had mended its direction, in two ways. The answer gives both now, "126.87° from i" and "53.13° above -i". `fix7mechtest`
  forbids the wrong words more exactly for that.
- Solving for a factor of an identity: both mends are in, one after the other.
- `gcseboardtest`: rows 8 and 9 of Database and two frames recorded again, because Computer Science has a row of its own now. None of its 279 lists differs otherwise.
- A towed pair can be on a hill now (#169), so its form has one more row: `v110maths2test` (June 2023, Q19b) presses DOWN once more. The answers are the same.
- Tests that count DOWN keys to a row break with each new row: letters or the search are safer.
- A printf in `x_paper2.h` (t_proof) has an argument too many: a warning, harmless.

## Branches and tools elsewhere

- cu-loader: a branch `v200core` without a commit of its own. Nothing pushed.
- `cgos/tools/rig.py` sends the parts before the core. **A copy of it kept elsewhere has to be replaced by it**, or a reload leaves parts of another build on the calculator.

## Notes that came in meanwhile

One, about the change to one shared `main`: this branch has main and Criftal's pull requests up to #172 in it, as that change needs; AGENTS.md has its new wording
for pull requests; the earlier join on another branch was not merged, as asked.

## The last run

All 219 suites of `cgos/tests/run.sh` at baseline or above in one full run on this commit, with main merged; no baseline went down and four suites are new (`partstest`,
`partsgiactest`, `noparttest`, `partscachetest`; `latecalltest` is in the run now). The four calculator builds (normal, giac, test, hwbig) have 0 errors. cu-loader's own
checks (`tests/run-all.sh`): all eight pass, code unchanged.
