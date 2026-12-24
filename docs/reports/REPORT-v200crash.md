# REPORT v200crash: the crash hunt over all of CG100+ (2.0.0)

Branch v200crash. No other repo was touched. Nothing was flashed, copied to a calculator, pushed or published. Everything here ran in the
PC simulator or in the emulator (Casio's OS 02.20 running the calculator build): **none of it was run on a real calculator**.
Inbox notes acted on: the size note of 24 December (next paragraph).

**Size: with main of 24 December merged in, the normal calculator build is 128 bytes over** the 3,604,480 bytes of code the loader copies to RAM, so
it does not build until the job that makes room is in (main alone has about 1 KB left). Nothing was dropped or squeezed for it.

- On the merged code: all 175 suites that don't start Casio's OS are at baseline, but for one check each in v110colourtest and latetest. Both look
  into the calculator build that isn't there. The giac and test builds are made, and v101crashtest passes on them (the normal half on the build below).
- Just before that merge, with everything of main up to the sciences and Edexcel's forms: the calculator build has 0 errors, and every suite,
  the emulator's too, is at baseline. Three first fell short and passed when run again: two in Python ran out of time on a busy PC, and
  v101crashtest had a giac build made in an old build folder (it passes on a clean one, made after the merge).
- Still to run once there is room: the thirteen long emulator suites on the merged normal build, as v200join does.

## In plain words

**19 faults found, all fixed.** (The coin toss in Prob Sim that started this was already fixed on main.) Twelve of them could stop CG100+, freeze it, or
write over other data without a word, which shows up as a crash somewhere else later. The other seven are small.

**These a normal person could have hit:**

- **`solve(1/` and then EXE**, an unfinished fraction: the worst one. It took the whole emulated calculator down, not just CG100+.
- **Simultaneous (Curves) with surd answers, solved twice**: CG100+ stopped with its error screen. An ordinary A-level question.
- **The Trapezium Rule with 8 strips, or a table of about 8 or more y values**: it wrote past its line. An ordinary A-level question too.
- **TOOLS on the table beside a graph** after its points were drawn.
- **e to a power of e to a power ...**, about ten deep, or powers of powers in brackets: froze.
- **A trig equation over a huge range** (0 to 99999999999): froze. Over 0 to 1234567: crashed.
- **Matrix Answer > TOOLS > With Letters**, **a series of a product** such as (1+x²)sin x, and **Base-N numbers with 23 or more places**: wrote past their lists.

Three of these were tried on the old build with Casio's OS in the emulator and really stopped it: `solve(1/`, the surds and the powers. The
Trapezium Rule, the split table and With Letters did not stop it there with the keys I tried, but did write where they should not. On the new build
all six come through and the next app opens.

![Before and after: the surds question solved again (old build, new build); solve(1/ and the Trapezium Rule with 8 strips (new build)](../shots/v200crash/before-after.png)

**What is still open:** a PC cannot prove that nothing is left. See "What this cannot show". The real-calculator checks are in the list for them.

## What was wrong and what changed

"Checked" is the same for all unless it says more: the shortest key list failed on the memory-checked simulator before and is clean now, and is
kept in `cgos/tests/v200crashtest.py` (67 checks, in run.sh).

| # | Where | What was wrong | What changed |
|---|---|---|---|
| 1 | Any maths command | An expression that could not be read is number 0 in the list of expressions, and place 0 was never filled in | Place 0 is the number 0. Unfinished typing is a Syntax ERROR (diff(1/ and others said Math ERROR) |
| 2 | Equation, Simultaneous (Curves) | A solution's other surd form was kept as both exact and decimal, and freed twice by the next solve | Kept once. The screen is the same |
| 3 | All 2D maths | The size of what is inside a power was measured again at every level, so each level multiplied the work | Each size is measured once per drawing. Same pixels; 20 levels at once |
| 4 | Trig equations | The Working went through every turn in the range | More than 256 turns are not listed |
| 5 | Trig equations | With its memory full, a step used two values that were never set | It checks |
| 6 | Trapezium Rule | The line with the values put in (72 letters) was added to past its end | New helper `txtadd.h` stops at the end; a line too long to show is left out, as was meant |
| 7 | Graph&Table, table beside a graph | Eleven rows in a list of ten | Eleven |
| 8 | Series | A polynomial's coefficients written into a list of two | Room for all |
| 9 | Matrix, With Letters | 26 places, and the Answer is the 27th | 27 |
| 10 | Base-N, floating and fixed point | Place values of 23 or more places longer than their text | Longer text |
| 11 | Commands: transformations, range, substitution | Divided by 0 when every coefficient was 0, a decimal was read as a fraction, or nothing was left of a polynomial; the lowest whole number has no opposite | Each is checked |
| 12 | Solve a Question, motion with vectors | "Parallel to" with a k part read a third number out of two | Three |
| 13 | Matrix letters, twenty long graphs in the Linear Model list, four more lines | The same as 6, only with very long typing | The same helper |
| 14 | Power Off, effect Rings | Its outer edge read past the table of square roots: random brightness at the edge, no crash. Also in the OS hook's copy | The table reaches the edge |
| 15 | Financial, graphs | A huge amount beside a tiny scale overflowed | Limited to far off the screen |
| 16 | Geometry | Points of a damaged file overflowed | The same |
| 17 | Periodic table, sort by symbol | Letters after a symbol's end were compared | Only its own letters |
| 18 | Implicit curves | A test for "not a number" read a number while changing it, which compilers may do in either order | Written in order |
| 19 | Chemistry, Mean Titre | The same as 6, with five titres of about 26 digits | The same helper |

How 3 was checked: pictures at 3 to 14 levels are identical to the old build's. 17 was found by a different check (clang's, for memory never
set) and has no case in the suite, as gcc's checks do not see it.

The same mistakes were then looked for everywhere: every fixed-size list with an end mark or a counter, every place a text is added to
(89), every division in the exact-number code that the fuzz reached, and every pointer kept to a formula in Equation's results. That reading,
not the random keys, found the Trapezium Rule.

## The tool, and how to run it again

One command, about 25 minutes, for the last check before 2.0.0:

    python3 cgos/tests/crashhunt.py

It builds the simulator with memory checks, makes the tour, then random keys, changed maths commands and damaged save files. Each finding is cut
to its fewest keys and written to `cgos/tests/out/crashhunt/findings.md`; the exit code is 1 when there is one. `--minutes 60` hunts longer,
`--seed` changes the keys.

Also new: the ordinary simulator now stops when a text is added to past its end, so every suite catches that mistake from now on.

## What was covered

| Ground | How | Findings left |
|---|---|---|
| Every app on HOME, its tabs, menus, TOOLS, forms, pop-ups, settings, Prob Sim's activities | About 150 suites on the memory-checked build; their 46,377 key lists cut to 1,285 that reach the same code: the tour | 0 |
| The sciences, Edexcel's forms, letters in forms and binomials (new on main during this job) | Their ten suites on the memory-checked build | 0 |
| Random keys | About 66,000 runs, 88,000 places in the code; the last 7,300 with main as of 23 Dec, 20:38 | 0 |
| Maths commands and Solve a Question (all types), contents changed: huge, tiny, wrong type, empty, cut off, very long | About 43,000 runs, mostly of 20 lines each; the last 13,700 clean but for the two long ones under "What this cannot show" | 0 |
| Every theme, Full Screen on and off | The tour, one theme a route | 0 |
| Languages: French, Spanish, Portuguese, Italian, Dutch | The tour, one language a route | 0 |
| HOME, AC, BACK, SHIFT AC and ON, and automatic off, pressed near the end of each route, then on with it | The tour. This found the surds | 0 |
| Storage: every read, write or call failing; no storage at all | The tour, twice | 0 |
| Settings and variables saved by older versions | The tour | 0 |
| Damaged save files | Changed bytes, cut, erased: about 13 minutes in three hunts, 4,300 runs in the last | 0 |
| Damaged pictures, notes, tables, lists in My files | 11,000 files | 0 |
| Too little memory | The tour with less memory than each route needs, 7,710 runs | see below |
| Power-off and start animations, menu animations, + on and off | In the tour and the random keys; all six power-off effects also in the suite | 0 |
| giac behind the maths | 350 routes | 0 |
| Memory never set | The tour on clang's memory check | 0 |
| Small stack | The tour with 420 KB; the calculator has about 370 KB below HOME (measured in the emulator), HOME itself uses 21 KB | 0 |

The tour and the hunts reach 4,514 of 5,354 functions. Most of the rest is My files' readers and typed-in tools, which the suites and the
command stage run instead.

**Too little memory.** With memory refused, 14 places do not ask whether they got it and stop. I left these. The popups' pictures are unpacked
at the start, when all memory is free. Otherwise the calculator has about 5 MB free after the start, and the most any route
took was about 1.6 MB there (Python's 1 MB included). Nothing grows without end either: 220 routes repeated nine times only grew by Calculate's
history, which stops at 30.

## What this cannot show

- **Interrupting a sum or a drawing half way.** The simulator hands over the next key when the program asks. AC *between* steps is covered, AC at any moment is not.
- **Byte order and odd addresses.** The emulator runs the real build; only the riskiest six went through it here (and what the emulator suites in run.sh do).
- **Time.** Two odd equations take 1 to 2 s on the PC, so long on the calculator. They do end.
- **The real panel, USB, battery and RESTART.**

## For Criftal

- Periodic table (dbtable.c): row 17 above, a tiny fix in the sort by symbol. Nothing to do.
- Chemistry, Mean Titre (sci_chem.c): row 19, one line. Edexcel statistics, the joint table (x_solve_stats.h): the same helper, as a precaution.
- For new code: add to a text with `txt_add` (txtadd.h), not with `n += snprintf(t + n, sizeof t - n, ...)`. The simulator stops on the mistake.
- Row 8 was found by Kin1009 as well (#149).

## Other notes

- The Matrix Undo copy now starts at a multiple of 8. Only the PC minded.
- The Start-up Animation asked for its work area after its picture buffers had taken the free memory, and only just fitted: the 65 bytes of
  row 14 were enough for it not to play at all (found by v200animtest in the full run, before it reached main). It now asks first.
- Speed (costtest.py): the same as main, 0.015% more over all 579 keys, no key more than 1.4%.
- CGOS.g3a before the last merge: 3,610,596 bytes (the loader takes 3,633,152), 0 errors. After it: 128 bytes of code over, see the top.
