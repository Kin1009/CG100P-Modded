# V200BATCH: which tests run when

The tests took more of the PC than the work. The suites that run the emulated calculator were 58 % of a full run's CPU, every job ran them
several times, and every landing again. Now a job and its landing run what the change needs, and everything runs once for a few landings.

| CPU seconds | before | now |
|---|---|---|
| the 23 slow (emulator) suites, all of them | 7,501 | 2,990 |
| the 197 quick suites | 5,329 | 5,329 |
| one full run | 12,830 | 8,319 |
| what a job's change needs, mean of the last 290 landed jobs | 12,830 (always everything) | 6,911 |
| a job that runs its suites once at its end, and once more at its landing | 25,660 | 13,822 + its quarter of a full run on main, 2,080 = 15,902 |

"Before" for the slow suites was measured on the commit before this work, "now" in a full run of this branch while other jobs were busy; the quick suites
were measured once, in that run (nothing about them changed).
The mean is calculated: the rules applied to the files of each landed job, times the measured cost of each suite. It is not a measurement of new jobs.
About half of the old jobs (141 of 290) touched something that counts for all suites (main.c, the build, `lib/`), and a change like that still runs everything.

## How it works

- `cgos/tests/groups.txt` is the whole list: the slow suites with the paths each one guards, and what counts for all of them (`lib/`, the builds, the
  loader, the start). What isn't in it is a quick suite and always runs. A file nobody knows, or a change in lines that only the
  calculator's build compiles in a file nobody claims: every slow suite runs.
- `tests/run.sh --touched [BASE]` runs the quick ones and what the change needs, and says for each file why (`groups.py why`).
  `tests/run.sh` alone is still everything.
- A full run holds a lock. A second one says that it waits and for whom, sleeps in the kernel (no CPU), and they go in the order they came. If the same tree
  has passed meanwhile it doesn't run again. The kernel frees the lock if a run is killed.
- On the maintainer's PC a timer looks every 10 minutes. When 4 new things are on main, or 6 hours have passed with something new, one clean commit gets every suite at the
  lowest priority. If all pass, that commit is noted, with its builds. If a suite fails twice, that suite alone is run on the landings
  since the last full pass, by halves; the log names the suite and the landing, and a small job to mend it goes first in a free lane.
- A release, a dev build or anything for a calculator is made only from a commit with a full pass. The installer's script takes CG100+
  from there and nowhere else, and refuses if there is none.

## The ways weighed

1. **Paths by hand, unsure means all** (chosen). Readable, and a mistake makes a run too long, not too weak. A suite that uses the emulator and is
   missing from the list fails `groupstest`.
2. Which code each suite really runs, recorded (coverage). Exact on paper, but nearly every slow suite passes through the start and HOME, so it answers "all"
   for most changes, and the record is out of date after each merge.
3. Only the batch, no slow suites in jobs. The cheapest, but a break in the parts or the start would be found hours later, under other jobs.

## The dear suites

Most of their time was CASIO's OS starting from nothing, again and again, and CG100+'s first-start tour. `cgos/tests/emustore.py` now does each start once and
keeps the emulator's state on this PC (never in the repository: it holds CASIO's OS). The key is everything the state depends on: the emulator, the build, the parts, the flash.
A new build makes new states by itself. All suites keep every check. CPU seconds, from an empty store:

| suite | before | now | |
|---|---|---|---|
| v101darktest | 958 | 43 | one start for all its runs |
| v200boottest | 935 | 200 | the OS part of the start is shared; what it measures still runs whole |
| v200animtest | 562 | 217 | kept start, newer emulator core |
| v110idletest | 432 | 66 | kept start |
| v101tlbtest | 415 | 202 | kept start (the state has the TLB in it) |
| v200countrytest | 400 | 96 | |
| v101boottest | 366 | 27 | |
| v101settest | 340 | 68 | |
| v103powertest | 336 | 75 | |
| v200snaptest | 312 | 168 | |
| packstest | 221 | 26 | |
| v1hwtest | 204 | 114 | |

Left as they were: v1pwrtest (its own Python SH-4, runs only for its paths), partscachetest (needs the old core, which models the
cache), latetest (no emulator, pairs of simulator runs).

## Checked

- **Rehearsal** with stand-in suites, a made-up home folder and the real scripts: 25 of 25. A break is found and its landing named, two landings at
  once, a full run that waits, one that is killed, a failure that was only load.
- **The rehearsal of the switch to one main** with the changed scripts: 47, 47 and 49, none failed.
- **Against real failures.** For seven jobs of the last month where an emulator suite failed, the rules pick the suite that failed in six (each of them had touched the start, `lib/` or
  the build, so the answer there is "all of them", not a fine choice). The seventh changed only maths and
  failed v200animtest because the bigger file moved the timing; that kind of failure is what the full run on main is for.
- **The new run.sh for real**, every suite, four times before the last one. The slow suites were at full score each time. What it showed was mended:
  v110mergetest looked for the time limit's old words in run.sh (it now lets a suite hang and sees it ended); the quick suites started all 197 at once, now as many
  as the PC has threads (15 to 30 minutes by the clock instead of 45); and on a full PC a few quick suites failed (calctest, gttest2,
  v101pythontest; all at their baseline when alone). The cause: a suite allows a simulator run, say, 20 seconds by the clock, to catch one that hangs, and with five
  times more work than threads a run of 0.1 seconds can wait that long for its turn. The 1,000 Calculate runs draw the same bytes when 150 of them share one thread, so
  only the limit was wrong. These limits now stretch with how full the PC is, and are what they were on a free one. Suites below their
  baseline also run once more by themselves, and the output and the log of runs say which passed only then. Only a suite that fails both times fails the run.
- New suite: `groupstest` (66 checks). loadertest has one more (the giac build's static memory stays below its limit), v1mergetest finds its three commits by date, so it
  passes on the public history as well.

## Not checked

- The timer has run, but only to see that there is nothing to do: the first real full run on main comes after this lands. Naming a break has only been
  rehearsed, not done on a real one.
- Nothing was run on a real calculator. Nothing here changes CG100+ itself.

## Good to know

- Until that first full pass the installer's script refuses. That is meant.
- The quick suites are now the bigger part of a run. The dearest: v1smalltest 609, v200langtest 424, v103themetest 367, scitest 307. The next saving is there.
- No inbox notes came for this job.
