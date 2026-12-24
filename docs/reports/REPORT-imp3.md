# REPORT imp3: one join of Criftal's pull requests #150 to #167 with CG100+ 2.0.0

**Left out: #168 (GCSE Maths) and what stands on it, #169 to #172.** GCSE Maths alone adds 268,332 bytes to CGOS.g3a, and this build has 9,364 left:
about 259,000 bytes are missing. Job v200core makes the room and joins them. **Until then Criftal's newest mends of wrong answers wait with them** (REPORT-edx-fix7 and
-fix9 on public main: mechanics for both boards, halves that round down, inverses without a domain, and more).

Branch imp3. Everything up to #167 (public main f3a9c1a2) is in, with Criftal's own commits, which stay theirs. The two joins of the same work, Criftal's in
#150 and ours in job imp2, are one now. The public commits were taken over on the branch `imp3-public` of this repo; no other repo was touched. Nothing was
flashed, copied to a calculator, pushed or published: **none of this was run on a real calculator**. The checks for one are in the device list.

## 1. Result

| | |
|---|---|
| Suites | all 206 suites at baseline or above in one full run on this commit; no baseline went down |
| CGOS.g3a | 3,623,788 bytes; 3,633,152 is the most the loader copies to RAM: 9,364 are left |
| Static RAM | `_euram` 0x0816f530: 66 KB free of the 512 KiB (limit 0x08180000). The giac build, where nothing is packed: 0x0817f0e0, 3.9 KB free |
| Heap | the packs take 603 KB of it (before the last two jobs of main came in: 473): Python and the rest have about 130 KB less |
| Calculator builds | normal, giac, test and hwbig: 0 errors. The warnings are the two mains' own: helpers of statmath.h that a file does not use, and a printf in x_paper2.h with an argument too many (harmless) |
| Rows, types, search words, tests | none of either side is lost: the list has all types of both (Logs in a and b, the same form under two names in the code, once), each suite has the higher of its two baselines |

## 2. Fixed memory

This was the thing to get right. The add-in's tables and text are packed in the file and unpacked when an app needs them. Where to?

| | The pull requests | Job imp2 | Now |
|---|---|---|---|
| What is packed | tables, text and the sciences' machine code; Solve a Question and the sciences take turns in one area | text only, all of it unpacked after the start | as in the pull requests |
| Where it is unpacked | static RAM | the heap | the shared area and five large packs on the heap, the small ones in static RAM |
| Static RAM with everything of both sides in | 890 to 990 KB: does not run, the loader maps 512 | under 512 | 445 KB |
| CGOS.g3a before main's newest jobs | | 3,616,036 bytes without #150 to #167 | 3,607,560 with them |

So Criftal's packing is kept, and only the place changed: `lib/codemap.c` takes one block of the heap before `main()` and shows it at fixed addresses
(from 0x00680000, past the largest image). Code in a pack runs there too. The build stops if a pack outgrows the area.

What that led to:

- **Power-off animation.** It draws frames ahead, and with the tables on the heap there was room for fewer: three frames came 16 ms late. It
  draws three of them where the packs lie, which nobody reads while the screen goes off (the third not while a program runs).
  What an open app may read is unpacked again while the last frames go out and once the screen is dark, so ON is as quick as before. SHIFT AC with CRT: off after
  959 ms (main: 957), no frame late; of the other three styles measured, one is 39 ms later than main's (500 ms) and two are the same.
- **Keys right after a start.** Unpacking takes up to 0.1 s, and nothing looks at the keys then: PULLEY typed at once came out as PULEY. Up to 12 keys tapped meanwhile are
  kept and handed on in order, also one that goes down just as CG100+ turns to wait for the next. [All letters at 150 ms a key](../shots/imp3/typed-at-once.png), 0.45 s and 4 s after the start.
- **First search.** Solve a Question's tables and the sciences' names are unpacked in the first quiet moments after the start, no longer at the first letter.
- **Python 1.29** prints decimals with a function of 1.9.4, whose tables could still be packed. It asks for them first now.

*Checked:* new suite `packstest` (49): both builds, normal and giac, in the emulator with Casio's OS: HOME, 1+2, a question, Chemistry, off and on, and both again; every
frame of the normal build is the simulator's, and giac's are the same. Also with keys pressed at once after a start. `latetest` (903), `latecodetest` (21:
code in the packs, with a strict model of the processor's caches) and `latecalltest` (6) pass; the last two look at the new addresses. `v200snaptest` and
`v200animtest` time every frame of the power-off.

## 3. Which of the two joins

| Where both had joined the same thing | Kept | Why |
|---|---|---|
| List of question types | Criftal's, and Binomial: One Coefficient from ours | It asks more questions rightly, and hides from each board what the other form does better |
| Answers mended in #152 to #167 | Criftal's, all | A wrong answer is the worst |
| Arc and Sector, Edexcel | exact answers in π first, as imp2 had it | #150 gave 6.283185307 |
| Locate a Root, Edexcel, by iteration | f(x) may stay empty, as imp2 had it | the question only gives g(x) |
| Search in HOME | ours: each kind of row is scored once a letter | see below |
| Packed tables | Criftal's, in our memory | section 2 |
| Help lines, search words | both | |

![Edexcel, before (public main) and now](../shots/imp3/before-after.png)

The dearest letter of "area of the shaded region", million instructions:

| | first joined | now | main today |
|---|---|---|---|
| HOME's search | 7.9 | 4.4 | 7.3 |
| Calculate's search | 5.5 | 2.5 | 5.4 |

## 4. Faults fixed on the way

| What was wrong | What changed | Checked by |
|---|---|---|
| Edexcel's Arc and Sector gave decimals for an angle in π | 2π, 6π-9√3 | imp2test, both boards |
| Edexcel's Root wanted f(x) for an iteration | optional, and the row says so | imp2test |
| A long line of the Working with no place to break was cut inside a number: (-0.115384615, then 4) | It goes to the next line before the number | imp2test: no number is cut in any of its questions |
| Letters lost when typing at once after a start (104 start times and speeds tried in the emulator: none lost) | section 2 | packstest |
| The giac build's static RAM, with everything of both sides in, was 8 KB past the 512 KiB | the text of Input Descriptions and what a search keeps of the science forms are on the heap | v1hwtest |
| Python 1.29's decimals right after a start | section 2 | latetest |
| Implicit: the row "At x" did not say that x or y is enough | It says so | imp2test |
| A variable used before it had a value in a Further Maths form | It has one | the compiler's warning is gone |

imp2test now asks the forms both boards have, with each board: 306 questions, the answers worked out in the test, every row filled in at least once.

## 5. main, merged in

- **Unlimited Integers and the pictures of Question's list** (v200kinbig). The four types only the pull requests have (Functions f and g, Crossings, Logs with Letters,
Proof) show the pictures that job had already drawn for them. v200qpicstest knows which types Edexcel's list leaves out, and Edexcel's search tests read the shortened names back.
- **Rows cut off at a page's edge** (v200edges). Its smaller packing was for text kept as one block; the packs here are one stream each, so it is not used.
- Frames recorded again: Database's (a shorter scroll bar, the list has more subjects), Angle Between Vectors' (Criftal's "angle ABC" lines), one of
  partial fractions (now with the question's own brackets, (2-3x) not (3x-2)), HwBig's (one address moved by 16 bytes), and lettertest's, whose answer texts were compared with the ones before.
- **Everyday A-level questions** (v200aqamaths). Both sides had bettered the same six forms; each is one form with what both could do: F = ma (the
  resultant's angle with i, and its bearing), Factor Theorem (a factor with a letter of its own), Tangent (its own letter, and "where y ="), Log Graphs (points on the
  graph, or the line itself), Parametric (the answer is called dy/dθ or dy/dt), Motion with vectors. Both sides' tests pass on them.
- **Computer Science** (v200cs). HOME's search ranks its tools behind the sciences', or first when its own words are typed. Its texts were copied out one by one at
  each use; here they are a pack like the others.
- **Room for these two.** With the first the build was 11,744 bytes over the limit. The code of the algebra and mechanics forms went into Solve a
  Question's pack, and Computer Science's text and number tools into one of their own. Nothing was removed. It cost the 130 KB of heap in section 1.
- v200crash and v200aqafm (Further Maths) are not in main as this is written, so not in here.

## 6. For Criftal

What of yours changed, and why:

- **The packs' memory.** The packs are as you made them, but Solve a Question, the sciences, catalog, formula and both Pythons are unpacked on the heap, not in static RAM. With our
  apps beside yours static RAM would have needed up to 990 KB. `LATE`, `SHARE` and `LATE_CODE` are used as before; `HEAP` in `CMakeLists.txt` is new.
- **Arc and Sector, Locate a Root** (Edexcel): section 3.
- **Tests.** latecodetest and latecalltest look at the new addresses, and latecalltest no longer takes a constant behind a call that never returns for a call. lettertest's recorded answers
  were made again: none of yours is gone; the differences are ours beside yours, or a line that breaks elsewhere. Two lines of edxsearch_aqa.txt show our search's order.
- **Rows a choice makes idle** are skipped by DOWN now (v200aqamaths). Your suites count every row, so they run with `SIM_ALLROWS=1`, which shows them all; no expected answer changed.
- **Taken from your final files, not commit by commit:** eval.c, eval.h, fn_solve.c and ux7test.py were changed and changed back in public, so a check of single commits can't see them.

Seen, not changed: the printf warning in x_paper2.h; a stray file with a strange name in `cgos/src`, in both mains.

## 7. For the SDK

`lib/codemap.c` and `.h` (the packs' pages, `cg_codemap_ram`), `lib/cg100.cmake` (SHARE, HEAP, SHARE_ROOM, LATE_CODE, which now also takes a pack of HEAP; HEAP's order is where the packs lie, LATE's when they are unpacked) and `lib/coldlink.py` changed. The SDK's copies need the same.

## 8. Inbox

- 23:00, size: under the limit; nothing was removed. When main's last two jobs took it over, its two steps were used in its order: the flag (it helped only x_formula; on 17 other files it cost 4.8 KB), then LATE.
- 23:21 and 23:28, GCSE Maths: left out, as the top of this report says.

## 9. Left

- #168 to #172, for v200core.
- On a real calculator: the lines "imp3" in the device list (start, typing at once, off and on with an app open, how smooth the power-off is).
