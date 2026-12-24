# v200ci: GitHub tests every pull request

Every pull request, and every push to `main`, now goes through 6 of GitHub's free machines that run the suites as far as they go with
nothing of CASIO's: about four fifths of all checks. One page at the end says which suite got worse, which check, what it said before the
change and what it says now.

**It has not run on GitHub yet.** It was rehearsed: the workflow file's own steps, in clean Ubuntu 24.04 containers with 4 processors each.
What to look at when it first runs is below.

## A better path

- **One `check()` for all suites.** Each of the ~230 suites has its own way of printing a failure. So the page compares counts, and finds the
  changed lines by comparing texts. With one shared helper (name of the check, passed, what it needs), a check could say itself "this needs the
  OS image", and the numbers in `public.txt` would not be needed. That is a job of its own, over every test file; nothing here is lost by it.
- **Checks against a picture that could be checks of text.** Most of what is skipped compares pixels with CASIO's font. Where a check is really about
  words on the screen, reading them (SIM_TEXTLOG) would make it run on GitHub too. Worth doing when a suite is touched anyway.

## How it works

Three ways were looked at:

1. Only the suites that need no image. There are almost none: the simulator itself reads CASIO's fonts out of the image and does not start without it.
2. Give GitHub the image in some hidden form. Not allowed, and rightly.
3. **A stand-in for the image, made from this repository alone** (`cgos/sim/standin.py`): the same shape of file, with the free fonts of `lib/` in
   the places where the simulator looks. Everything but pixels then behaves as it does with the real one: answers, method lines, search, keys, crashes. This is what was built.

A check that needs the real screen fails there. `cgos/tests/public.txt` has for each suite how many checks pass, how many don't, and what those need.
They are counted as **skipped**, never as passed, and a suite is worse if fewer pass *or more fail* than its line says. Names of all 30,000 failing checks could
have been recorded instead; that list would change with every job. Counts, plus a run of the commit before when something is worse, say the same.

The workflow (`.github/workflows/build.yml`):

- **build**: the add-in, its parts and the simulator, once; the size and printf checks as before.
- **suites**, 6 machines: each unpacks that build and runs a sixth of the suites, shared out by how long they take.
- **result**: the page. Only if something is worse are those suites also run on the commit before, so that what was red already is listed apart, as not this change's fault.
  On `main` that is red too.

A pull request from a fork gets a read-only token and no secrets; there is no `pull_request_target`; every action is pinned to a commit; a newer push stops the older run;
only standard runners. The only things uploaded are our own builds and the results. The emulator and the image are named nowhere in it but in the comment that says never to put them there.

`cgos/tests/run.sh --public` does the same on a PC, in a copy with an empty home folder. `run.sh --touched` ends by saying if `public.txt` needs a new line.

## Numbers

Clean containers, on the tree this branch has now (with `main` of 24 December, 16:40):

| | |
|---|---|
| suites | 235 in baseline.txt, 217 of them run on GitHub (the other 18 can check nothing there) |
| checks passed | 118,443 |
| checks skipped (OS image, frames, emulator, giac, instruction counter) | 30,878, a fifth |
| the add-in and the simulator built | 194 s |
| each of the 6 parts | 308 to 335 s, one 551 s; 924 to 1,089 CPU seconds each |
| the commit before, when something is worse | 200 to 300 s more |
| the builds handed to the 6 machines | 45 MB |

Together that is about 13 minutes here, 18 when something is worse. The PC was shared with other work (three containers at a time, load 30 to 130), so GitHub's own machines may well be faster:
their add-in build takes 90 s today, against 194 s here. Whether the whole is under 10 minutes is only known after the first run. If it isn't, more parts help (up to 20 machines at a time are free): change the matrix and the two "6"s.

## The rehearsals

- **This branch**: all 8 jobs went through. The page named three suites as worse, because new themes had just come from `main` with checks that need the real screen or the counter, and
  more passed than before in each. Those numbers are recorded now, and the page made again from the same results says every suite is as it should be.
- **A fault planted on purpose** (a common factor of 7 is not cancelled any more, one line in `cas.c`): `result` failed and named 10 suites, with the check, what it expects and what it got,
  for instance `rootpat(x^3-7x^2+14x-8, ...)` giving 28/7, 14/7, 7/7 in place of 4, 2, 1.
- **A suite red before the change**, in the same rehearsal: listed apart under "Not this change's fault".
- The rehearsals found two mistakes of the kind that only shows in a fresh checkout: `disttest` needs a folder that only `run.sh` made, and `--public` on a PC with giac gave higher numbers than GitHub would. Both are mended.
- With the real OS image: every suite this change touches, at its baseline (`run.sh --touched`).

## Leftovers

Tests left folders in the temporary folder, 38 GB at one time. Every suite was looked through; about 100 test files made such folders or named `/tmp`.

- `import scratch` (`cgos/tests/scratch.py`): everything a test puts in a temporary place goes into one folder, deleted when it ends, fails, or is stopped.
- `runsuites.py` gives each suite a temporary folder of its own and deletes it, also when the run is stopped or whoever started it is killed. **A suite that leaves something there fails.**
- After a `--touched` or full run the work folders in `tests/out/` are deleted as well (`CG_KEEP=1` keeps them).
- `groupstest` fails a test file that names `/tmp` or `/dev/shm`, or makes temporary files without `scratch`.
- `v200crashtest` left a folder in `/dev/shm`, which is memory, at every run (54 were there). Mended.

Tried: a suite that leaves a file (run.sh says FAIL and names it), one that dies, a run stopped halfway, its parent killed with -9: nothing was left.
What older runs left in the temporary folders was not touched, as other work may be using it.

## Seen on the way

- No check that runs on GitHub notices a wrong heading in a triangle's method lines ("Angle A: the cosine rule" changed to "the sine rule", `x_mech.c`), nor `gcd` in
  `cas_lines.c` or `area_gcd` in `cas_int.c` always giving 1. The first was tried on nine suites, the last on all of them. Each needs a check.

## When it first runs on GitHub

1. Do all 8 jobs start, and does `build` upload `built` (about 45 MB, deleted after a day)?
2. The times. They should be under 10 minutes together; a part of the six that takes much longer than the others means the seconds in `public.txt` don't fit GitHub's machines: record them from there.
3. The page of the job `result` (Summary): "Every suite is as it should be". A suite that is worse there and not in the rehearsal depends on the machine: look at what it says before changing its line.
4. "Passed only at the second try": the names there are suites with time limits that are too tight for those machines.
5. The first pull request from a fork: that it runs at all may need one click ("Approve and run"), GitHub's rule for people who are new.
6. If `result` should be able to stop a merge, make it a required check in the repository's settings.

## Joined with

`ref_index.py` came to `main` from another job on the same day: a suite without the OS's frames says "skipped N". Both now work together: `public.py` leaves the frames out and lets the suites say so,
`score.py` knows both that line and the leftovers.

## Not tested

- The real GitHub run (above). The cache of the compiler and the artifacts were copied by hand in the rehearsal.
- Nothing here changes the add-in: no source file of it was edited (only the simulator's sim.c: a clearer message without an image, and a switch that hides the instruction counter), and nothing was put on a calculator.

## Notes acted on

The inbox note about the one shared main: merged it without a lock, set `CG100_OS` before the suites, nothing pushed, nothing private in the commits.

## For the next jobs

A job that adds checks or a suite should run `cgos/tests/run.sh --public --update SUITE` and commit `public.txt`; without it GitHub says "not in public.txt yet", which fails nothing.
