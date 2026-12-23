# REPORT imp2: Criftal's eight pull requests beside the 23 December jobs, for CG100+ 2.0.0

Branch imp2. Pull requests #141 to #148 (Edexcel mechanics, algebra, calculus and statistics; Chemistry, Biology and Physics in
Database; the letter guard) are in, whole, with Criftal's own commits. Beside them: AQA Paper 2 and Paper 3, the three Further Maths
jobs, the languages, and what landed on main while this ran: the animations, the Prob Sim and tab bar fixes, held keys and their glide,
MicroPython 1.29 beside 1.9.4, the binomial expansions (v200binom), and the faster test run. No other repo was touched, so there are no imp2 branches elsewhere. Nothing was flashed, copied
to a calculator, pushed or published: **none of this was run on a real calculator**. The checks for one are in the device list.

## 1. Result

| | |
|---|---|
| Suites | ALL AT BASELINE: all 186 suites in one full run on this source, main (with v200binom) merged in |
| CGOS.g3a | 3,616,036 bytes: 3,587,360 of code, 17,120 less than the loader copies to RAM (main: a file of 3,327,256) |
| Static RAM | 89 KB free (`_euram` 0x08169970, limit 0x08180000; the brief wants 15) |
| Free RAM while it runs | about 640 KB less than main: 256 KB for the larger program, 390 KB for the unpacked text (section 2) |
| Calculator build | 0 errors, no new warnings |
| Keys' cost (costtest) | the same as main for 579 keys. Four graph keys read up to 3% dearer in the simulator, and that is the PC: the same code with its data moved by 512 bytes reads main's number |

**17 KB are left, about one job's worth.** Then the build stops and says so. Ways to make room: packing in pieces of 32 KB instead of 16
saves 7.6 KB, but each step of the unpacking takes 19 ms instead of 10; more files in `LATE` cost free RAM, where the power-off animation has 44 KB to
spare. After that something has to go, or the file runs from flash with slower saves.

## 2. The size limit (inbox note, 11:22)

The note says to raise the limit and keep everything, so there is no build switch for the sciences. The limit is 0x370000 bytes **of code**, the
most the released loader copies to RAM; the file has 28,672 bytes of header and icons before that, so it may be 3,633,152. It was 3 MiB.

**With MicroPython 1.29 merged it was 3,783,584 bytes and ran from flash.** That way was tested, as the note asks: start, HOME, a
calculation, off and on, a restart, on the released loader and two later ones, with 15 MB and 4.7 MB of storage (v101tlbtest, 44 of 44). It works. But after
every write to storage the loader looks up again where the file lies, so **every save and switching off takes about 0.4 s longer**
(v200animtest: SHIFT AC dark after 1.3 s, 1.0 allowed; 161 of 167). So it was brought back under the limit, with nothing dropped:

- The strings of the forms, the search and the sciences (386 KB) are packed in the file (148 KB): "LATE" in `CMakeLists.txt`,
  `src/coldstr.h`. They are unpacked after HOME is on the screen, about 10 ms at a time while no key is down, 230 ms in all. Who types at once waits only for
  what is needed: every function of those files unpacks the rest first.
- Unpacked they lie on the heap, not in static RAM. That is why 89 KB of static RAM are free now.
- The heap is smaller for it. Python still gets its 1 MiB. **The power-off animation did not get enough**: it draws frames ahead, had room for 5 instead of
  9, and its seventh frame came 16 ms late (v200snaptest, 51 of 52). Its first picture now lies where the packed text was, which nobody
  reads again. Every frame is on time, and the screen is black after 789 ms (main: 793).
- The build stops when the code is over the limit and says what to do. docs/DEVELOPING.md says how to make room.
- Suite latetest, 31 of 31: every function another file calls is guarded; the calculator's own build in the emulator, through the search
  and through Database, also with the keys pressed 450 ms after the start, shows the simulator's picture pixel for pixel.
- **For the SDK:** `lib/codemap.c` and `.h` (the pages mapped again at Exit, section 5; the unpacked text's pages), `lib/cg100.cmake` and
  `lib/coldlink.py` (LATE; COLD is off only in a build with giac, not above ROM 3) changed. The SDK's copies need the same.
- The loader copies the whole file at a start: 5.5 to 6 KB a ms in the emulator. The start-up limits in
  v103powertest and v200boottest already count the file's size (from the pull requests).
- The installer had two caps when last looked at (1 December): 10 MB for the Linux download and 900 KiB packed for the cable. Not looked at here.

## 3. Form rows

Where both sides had added rows to a form, a row number could mean two things. Edexcel's rows now start where the shared form ends
(`xs_own_rows`), not at a number of their own: Two Events, Normal and Binomial Distribution had the same numbers on both sides.

**The proof is a new suite, tests/imp2test.py: 280 of 280.** It asks the 29 forms both sides changed, with each board. Between its
questions every row of every form is filled in; a row no question fills is a failure. The answers are worked out in the test from the
question's mathematics, not taken from CG100+. It also checks that no name is in a board's list twice, that the search gives each board its
own rows, and that a form filled in with one board is empty with the other.

## 4. One tool for one task

Pictures: [one-row-a-board.png](../shots/imp2/one-row-a-board.png).

The 11:33 note says which of two to keep. Where it prefers Criftal's form for a task AQA already had (projectiles, ladders and slopes,
crossings), **AQA keeps the form it had** and Edexcel gets Criftal's, as the brief wants AQA unchanged. Each board sees one row for each.

| Task | Kept | Why |
|---|---|---|
| Given that (P(A given B)) | One set of rows and lines for both; Edexcel adds "only A", "only B" and the "given not" rows | Criftal's joined with ours covers the most |
| Partial fractions | One engine and its lines for both; Edexcel adds "Integral=", to find a letter | The working is the same |
| Proof | Ours, with Criftal's seven other statements under it for Edexcel | Ours finds the proof; his statements were not in it |
| First principles, sin and cos | Criftal's | It does 3sin(2x) too. The limit at a point was added from ours |
| Functions; roots and crossings | One row a board: ours for AQA, Criftal's for Edexcel | His has strict domains, fg(value) and any two curves; ours is shorter for AQA's questions |
| Projectiles; Forces on a Slope | One row a board, the same way | Criftal's takes letters and a point on the path. Both do landing above and below the start |
| Circle: tangents, a line that touches | Ours, both boards | Criftal's had no lines for tangents from a point |
| Arc and Sector | Ours first, both boards | Exact answers in π. Edexcel's gave decimals |
| Vectors | One row a board; Points and Shapes stays | Shapes is a different task |
| Transformations | Ours; Edexcel also has Image of a Point | One gives the curve, the other a point |
| Venn diagram | Both: with Letters (his, Edexcel), Three Sets (ours, both boards) | Different questions |
| Two-way table | Ours is the general one; his is "Two-Way Table, Venn" | Different questions |
| Binomial: One Coefficient, Find k (v200binom) | One, both boards | None of the pull requests had it. HOME's search finds it first with either board |
| Speed-time and velocity-time graphs; logs; models | Both | Different questions |

## 5. Wrong or missing answers, fixed

Before and after: [before-after.png](../shots/imp2/before-after.png). Dark and OLED: [themes.png](../shots/imp2/themes.png).

| What was wrong | What changed | Checked by |
|---|---|---|
| **Two positive roots** of x²+kx+9=0 gave k>6 as well; those roots are negative | The sum and the product of the roots count too: k<-6 | imp2test, five equations |
| **Memory:** the Maclaurin series of eˣ(1+sin x) wrote 22 bytes past an array (found by Kin1009, #149) | The array is long enough. The other 220 calls of the same function were checked: none is too short | sertest: four such series against SymPy; it crashed before |
| Forces on a Slope: a letter for R or F was left out without a word, so m=0 | A stored letter is read as its number, another is refused with the reason | lettertest |
| Forces as Vectors: a letter for m gave no acceleration | a and v keep the letter | lettertest, imp2test |
| Exponential Model: the third way to give it meant two things | One number each | imp2test |
| A form filled in with one board kept its values in the other board's rows | It starts empty after the board changes | imp2test |
| Edexcel's Arc and Sector gave 6.283185307 | 2π | imp2test |
| Edexcel's Root wanted f(x) for an iteration that only needs g(x) | f(x) may be empty | imp2test |
| A stored letter was printed as a letter, or as "?", in Uniform Distribution and Model: a Formula Given | Its value is used | lettertest |

- **Memory, wider:** 21 suites that open every form and every science page were also run in a simulator built with AddressSanitizer:
  no report. That is the simulator, not the calculator build.
- **Leaving a large build:** quitting maps the add-in's pages again as the loader had them, but only 54 of the 55 a build may have now. Above
  3,538,944 bytes the last 64 KB stayed unmapped, and the calculator could stop with a TLB error at Exit or at the next start.
  `lib/codemap.c` maps all 55. In the emulator the test build crashed at five sizes out of five before, and starts again at all of them now
  (v101tlbtest, with a new check of the number).
- **Letters:** every number row of the new forms of the 23 December jobs has its case in lettertest: 3186 of 3186. The answers for AQA's
  and the shared forms' numbers are the same as before the merge.

## 6. HOME's search

With both sides' names in the lists, a letter cost up to 1.7 times Calculate's search, over v110searchtest's limit of 1.4 (366 of 368).
Now 368 of 368: what the finished words gave is kept while the next word is typed.

| | main | after the merge | now |
|---|---|---|---|
| "area of the shaded region", dearest letter | 1.32 | 1.62 | 1.38 |
| the other question over the limit | 1.35 | 1.69 | 1.31 |
| DEL and a letter in a long question, million instructions | 28.7 | | 16.4 |

The held-keys job then made drawing a list cheaper and the limit a difference: 2 M instructions over Calculate's search. The sciences were
0.3 M over it. A word already typed is now read once, and a form with no word that starts with the letter is passed over: 7.4 M for the
dearest letter, 7.5 M allowed.

The lists it finds are the same (opt1test; for the sciences, 25 questions typed letter by letter before and after).

## 7. Tests

- New from the pull requests: edxstatstest, edxmechtest, edxalgebratest, edxcalctest, scitest, lettertest. New here: imp2test and latetest. sertest was
  never in the baseline and is now, with 16 cases.
- baseline.txt has every suite of both sides; no number went down.
- v200binom and the letter guard both had a function `ev_letters`; the guard's keeps the name, the other is `ev_letters_in`.
- **Expected answers changed:** lettertest's were recorded again for the merged forms, and 15 screens for v200binom's new steps (main's own to the pixel); the Model form's differ only by "Increase=...%".
  v110maths2test's first principles for sin has Criftal's lines; v110fmpuretest's r=k has the letter guard's words; edxmechtest asks a letter
  for a probability, as the guard now reads the other one.
- **Frames changed, from the pull requests:** Database's list (v110polish_ref, v1db_ref) has the sciences; v110edexcel_frames has the new
  Ladder form and longer list; one line of opt1_screens.txt.
- The emulator driver (`v101boot_emu`) went on with half a file when the OS's own write failed, which it does for some file lengths right after
  System saves a setting. It tries again now. Seen as v200countrytest's five wrong frames.
- v200holdtest, 190 (170 on main): the sciences' lists and forms stop at their ends while an arrow or a page key is held, like every other
  list since the held-keys job, and their rows in HOME's search are drawn as the others are.
- The size checks of seven suites are the RAM limit (they were 3 MiB). v101tlbtest, 44, also knows a build that runs from flash; its test build leaves MicroPython
  1.29 out, for its own code on top leaves no room for both.

## 8. For Criftal

Seen, not changed:

- Edexcel's Range of k, Functions, Projectile and Slope lack what the AQA forms got on 23 December.
- Area with two lines through one common corner (y=x², y=2x, y=3x) says "no region here". The area is 19/6.
- The proof of the geometric series has the heading "write the sum twice"; that is the arithmetic one's method.
- Speed-Time Graph: Stages refuses a negative velocity.
- Forces on a Slope shows μ as 0.17656 when 4 s.f. is chosen.
- "Show it is at" rearranges only formulas that are linear in x.

And of ours: Function reads "x from 4" as x≥4, so a domain x>4 gets a closed end. Proof finds none for "n²-1 is a multiple of 8 when n is
odd" (multiple of 4 works). A Maclaurin series with 2+cos x under the line is refused.

## 9. Inbox

Both notes were acted on: 11:22 (sections 2 and 1) and 11:33 (section 4, and the memory bug in section 5).
