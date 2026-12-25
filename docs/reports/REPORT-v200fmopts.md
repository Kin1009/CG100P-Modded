# REPORT v200fmopts: the Further Maths options of every board, part of CG100+ 2.0.0

Branch v200fmopts. It has v200aqafm (AQA's Further Maths) and main of 24 December, with v200core's parts and v200disc's Discrete, in it. No other repo has a branch of this job. Nothing was flashed, copied to a
calculator, pushed or published. Everything was run in the PC simulator, and some of it again in the emulator of the calculator's processor.
**None of it was run on a real calculator.**

## A better path first: Further Maths needed the parts, and has them now

On its own this job could not have been built: Solve a Question's tables had outgrown the shared area, and the add-in was about 303,000 bytes over what the
loader copies to RAM. No squeezing finds that. Main has since got v200core's parts, main is merged here, and all of Further Maths is in the maths part:

| | bytes |
|---|---|
| core, CGOS.g3a | 1,844,984 (252,168 left under 2 MiB) |
| the maths part, CGMATHS.CGP | 1,545,728 |

**So a calculator needs CGMATHS.CGP from the same build**, or these pages aren't there.

Structure of the code: the new types are in headers of their own that x_solve.c includes (`x_fmopts.h`, `x_fmopts2.h`, `x_fmopts3.h`, `x_fmopts4.h`, `x_fmstat.h`,
`x_fnum.h`). A separate C file would have needed dozens of the solver's helpers made public, and Python scripts would have been no use to someone who knows no maths.

## 1. The short version, for Sayer

32 new kinds of question in Solve a Question, and more rows in a dozen that were there. They are sorted by topic, not by board: groups are asked by four
boards and there is one Groups page. Type the paper's own word on HOME (SADDLE POINT, CAYLEY TABLE, LEIBNITZ, PGF) and its page comes first.

| Option | How much is covered now | What is missing |
|---|---|---|
| **OCR MEI Extra Pure (Y435)** | Nearly all: recurrence relations, groups, matrices with Cayley-Hamilton, surfaces | Reflections under the paper's own names; "every subgroup is abelian but the group isn't"; a section's letters matched to a line that is given |
| **OCR MEI Numerical Methods (Y434)** | Nearly all: root methods, midpoint, trapezium and Simpson with extrapolation, differences, polynomials through points, errors, spreadsheet formulae | "Comment on" sentences in the question's own story |
| **OCR MEI Further Pure with Technology (Y436)** | For practice only: this exam is sat at a computer. Section 4 | Slope fields |
| **OCR A Additional Pure (Y545)** | Nearly all: sequences, number theory, groups, vector products, surfaces, reduction formulae | A number base that is a letter |
| **OCR A Statistics (Y542) and Mechanics (Y543)** | What they have beyond MEI and AQA: rank tests with the normal approximation, estimators, normal sums, further collisions | Nothing found in the June 2022 papers |
| **Edexcel Further Pure 1 (3A)** | Nearly all: t-formulae, Taylor, Leibnitz, series solutions, conics, vectors, substitutions | A triangle's area made from points on a conic |
| **Edexcel Further Pure 2 (4A)** | Nearly all: groups, number theory, counting, w-plane, recurrences, reduction, Cayley-Hamilton | Proofs in words |
| **Edexcel Further Statistics 1 and 2 (3B, 4B)** | Nearly all: generating functions, geometric and negative binomial tests, power, RSS, two means, F test, estimators | |
| **Edexcel Further Mechanics 1 and 2 (3C, 4C)** | Nearly all: successive collisions, walls along any vector, density that varies, on top of what was there | |

"Nearly all" means: a question of each of its topics in section 2 was typed in the simulator and gave the lines a mark scheme wants. It doesn't mean that every
question ever set on it does. Sketches, "explain" and "criticise the model" stay with the student.

**The honest score.** One unseen paper of four options was sat once, from HOME, and marked before anything it showed was fixed:

| Paper | First time | Now, worked out, not sat again |
|---|---|---|
| Y435 June 2024 | **47** of 60 | about 52 |
| Y434 June 2024 | **33** of 60 | about 48 |
| 9FM0/3A June 2024 | **53** of 75 | about 71 |
| Y545 June 2024 | **22** of 75 | about 66 |

**Believe the first column.** The second only says that the fixes work: the lost parts were typed again on the new build and marked. An unseen Y545 would get
something in between. One marker, the same helper that made the fixes. The other options were not sat; their June 2022 papers were read for what they ask.

![pure](../shots/v200fmopts/pure.png)

![numerical methods, statistics, mechanics](../shots/v200fmopts/numerical-stats-mechanics.png)

## 2. The list: every topic, who asks it, what it is worth

Marks are a rough range per paper, from the papers read. Y435, Y434 and Y436 have 60 marks, the others 75. "Before" is with AQA's Further Maths already in.

| Topic | Asked by | Marks | Before | Now |
|---|---|---|---|---|
| Recurrence relations: first and second order, letters, limits, periodic ones, proof | Y435, Y545, FP2 | 6-15 | missing | works |
| Groups: Cayley tables, orders, subgroups, isomorphism, symmetries, pairs, axioms, Lagrange | Y435, Y545, FP2 | 6-15 | missing | works; names of reflections awkward |
| Surfaces z=f(x,y): partial derivatives, stationary points and their kind, tangent planes, sections, contours | Y435, Y545 | 7-18 | missing | works; sections awkward |
| Eigenvalues, diagonal form | Y435, FP2 | 10-15 | works | works |
| Cayley-Hamilton: Mⁿ and M⁻¹ from it | Y435, FP2 | 3-6 | missing | works |
| Number theory: Euclid, congruences, Fermat, orders, residues, divisibility, bases | Y545, FP2, Y436 | 5-15 | missing | works; base with a letter missing |
| Counting | FP2 | 5-8 | missing | works |
| Vector and triple product, planes from two lines, direction cosines | Y545, FP1 | 6-15 | partly | works |
| Reduction formulae, arc length, surface area | Y545, FP2 | 8-20 | partly, with wrong answers | works |
| t-formulae: identities, equations, integrals | FP1 | 8-16 | missing | works |
| Taylor series, Leibnitz, series solution of a DE | FP1 | 5-12 | missing | works |
| l'Hôpital, inequalities | FP1 | 5-8 | works | works |
| Differential equations by a substitution | FP1 | 13-17 | missing | works |
| Conics: from a focus, e or a directrix | FP1 | 7-14 | partly | works; triangle on a conic missing |
| Loci and the w-plane | FP2 | 10-13 | loci only | works |
| Root methods: bisection, false position, secant, Newton, x=g(x), relaxation | Y434 | 8-14 | partly | works |
| Midpoint, trapezium, Simpson, extrapolation, order, secure figures | Y434 | 12-18 | partly | works |
| dy/dx by differences; Newton's and Lagrange's polynomial | Y434 | 8-12 | missing | works |
| Absolute and relative error; spreadsheet formulae | Y434 | 8-12 | missing | works |
| Euler, modified Euler, Runge-Kutta | FP1, Y436 | 5-6 | Euler | works |
| Generating functions | FS1 | 14 | missing | works |
| Geometric and negative binomial: tests, critical regions, power, central limit | FS1 | 11-24 | partly | works |
| Regression with RSS, residuals | FS2 | 7 | partly | works |
| Two means, pooled; paired t | FS2 | 12-20 | missing; paired works | works |
| One and two variances, F | FS2 | 8 | missing | works |
| Estimators: bias, variance, the best one, the greatest value | FS2, Y542 | 8-15 | missing | works |
| Rank-sum, sign test, normal approximation | Y542 | 6-10 | missing | works |
| Another collision: a wall, a third ball, for which e or k | FM1, Y543 | 8-10 | missing | works |
| Walls along any vector, impulse, energy | FM1 | 8-10 | partly | works |
| Centre of mass, density that varies | FM2 | 6-11 | uniform only | works |
| Springs, circles, SHM, variable force, power, dimensions | FM1, FM2, Y543 | most of the rest | works | works |

## 3. What was wrong, what changed, how it was checked

"Test" is `cgos/tests/v200fmoptstest.py`: 97 questions with their own numbers typed from HOME. `v200fmopts_check.py` works every one of those answers out
again without the program, with SymPy, exact fractions or by trying every case (179 checks).

### Wrong answers

| Was | Now | Checked |
|---|---|---|
| x=g(x) that runs away said it converges | it says that it runs away | test (fix, fixd) |
| Arc length: a cardioid and a cycloid gave 0, a letter a was dropped, an astroid stopped the program | right, with the letter | v200aqafmtest, and worked out again |
| "6 decimal places are secure" when 3 were; "agrees to 0 decimal places" | only the figures the last values agree on, by the scheme's rule | test (mtg, seq, qua) |
| A recurrence that isn't linear, or a rod of length 0, read memory nobody had written: a wrong answer or a crash | an empty answer of the exact maths is 0; the rod says Math ERROR | test (logi2, zero); 2,119 sequences of keys in a simulator that checks each memory access, on the merged code: clean |
| Spearman with ties: only the formula, which is not exact then | r of the ranks too, and as the answer with Edexcel | test (ties) |
| "Choose from each group" took a total that isn't the groups' | it says what the groups have | test (total) |

### Answers cut off at the edge, in every type

A sentence too long for the big letters ran off the screen: "First above 5: ▷", "Direction: 45° abov▷", "Extrapolated 0.▷". The end was the answer. An answer row with words in it
is now wrapped in the Working's letters. This is for A-level types too. Formulae still scroll with RIGHT as before. *Checked:* all suites; the frames of eight recorded
A-level questions changed, and those were looked at before and after.

### New pages

Those marked "missing" or "partly" in section 2. Each gives the answers first and then the lines a scheme marks. Many check their result by numbers
before they show it.

### Finding

- Further types have "Further:" in front, come after the A-level ones in Question's list, and A-level words open A-level pages first. 60 everyday words were compared with the build before: the
  A-level rows kept their places.
- Each topic is found by every board's word for it (rank-sum, Wilcoxon and Mann-Whitney; Leibnitz and Leibniz). No board's name is on any screen.
- The search did more work with so many types. It now skips types by a word's first two letters, and stops at a list's best match. v110searchtest's limit holds.
- With the new types there, eight science phrases (OVERALL ORDER, DIGITAL SIGNAL and others) fell below too many maths rows. They are in their forms' key words now. scitest is at its baseline.

![search](../shots/v200fmopts/search.png)

## 4. Y436, Further Pure with Technology, honestly

The exam is sat at a computer with graphing software, a spreadsheet, a CAS and a programming language. **CG100+ can't replace that, and no page was built for this option.**
What it can do for practice:

| Part (about 20 marks each) | With | What is missing |
|---|---|---|
| Families of curves | Dyna Graph's sliders, implicit and polar graphs, Key Points, Rational Function for asymptotes | nothing explains a cusp; describing what changes is the student's job |
| Number theory by programs | the Python app; the congruence, Fermat and Euclid pages to check a program's output | proofs |
| Differential equations | Euler, modified Euler and Runge-Kutta (up to 400 steps), Spreadsheet | **slope fields and isoclines: nothing draws them.** That would be a graph type of its own |

## 5. Tests and builds

- **New: `v200fmoptstest.py`, 156 checks**, in run.sh and baseline.txt.
- Raised: lettertest to 3806 (letters typed in the new forms), v200qpicstest to 412 (their pictures). None lowered.
- Changed because there are more types or a form got more rows: PGDOWN or DOWN counts in v110edexceltest, edxstatstest, oct21stattest and edxhunttest, the last keys of a few
  questions in v110fmpuretest, v110fmmechtest and v110fmstatstest, the list of Further pages in v110auditmathstest, and 23 lines of the AQA search list in
  `edxsearch_aqa.txt`. Two of those lines changed for A-level: SOLVE INEQUALITY lists the inequality pages, CONTINUITY CORRECTION finds χ² with Yates.
  In two lists of `gcseboard_alevel.txt` (HAS CHANGED, MASS OF A) one science row is one place lower. purehunttest reads an answer that is on two lines now. Expected answers are the same everywhere. In lettertest, Edexcel's "Total of two X" is one row further down.
- One mistake of this job was found by edxfix5test after the merge and mended: a pdf in t (f(t)=t/2) gave Syntax ERROR, because the form has 18 rows now and the copy made
  for a question in another letter had 16.
- Builds: `./build.sh cgos`, `tools/build-giac.sh`, `tools/build-codemap-test.sh` and `CG_ROM_MIB=8 ./build.sh hwbig` pass, no errors and no new warnings in this job's files.
- The giac build has little static RAM left; 3 KB of the search's tables went to the heap for it.
- All suites were run once on a trial copy of this merge: 214 of 221 at baseline. Of the other seven, six are mended or were caused by the copy's place, and one had
  one check more than its baseline. The full run on the finished commit is made as the last step, and its result is given with the hand-over, not here.
- Memory: 2,119 sequences of keys, this job's test and edxfix5test in a simulator that checks each memory access: clean, on the merged code.
- In the emulator, normal build with its parts beside it (the trial copy): eight questions right. With the giac build, before the merge: 16 questions gave the simulator's
  answers, each on screen within 1.5 seconds of the last key.

## 6. For Criftal

- Answer rows with words are wrapped when they are too wide, in Edexcel's forms too (Two-Way Table, Projectile, Variable
  Acceleration, F=ma, Speed-Time Graph, Parametric Curve, Locate a Root). Eight recorded pictures in lettertest are new.
- Proof > Standard has "A log is irrational" now, with both boards, below √2's.
- `HS_LABEL` (it was `HS_EDX_LABEL`) is 205, not 160: the types' numbers had reached it. A new type past 205 stops the build.
- The macro TO of the Further files is TO_ now; it clashed with the row name TO in x_paper2.h.
- The search was kept from giving Further pages for PROVE COSEC, ROOT DECIMAL PLACES and ABOUT TO SLIP; the A-level pages come first there.
- Nothing in Edexcel's A-level, GCSE or science tools was changed beyond that and the eight search phrases.

## 7. For the record

- Inbox: there was no note for this job.
- Papers: June 2024 of Y434, Y435, Y545 and 9FM0/3A are used up. June 2022 of 9FM0/3B, 3C, 4B, 4C, Y542 and Y543, and Y436 of June 2022 to 2024 were read, not sat.
- Still missing, most marks first: slope fields (Y436); a triangle on a conic (3 marks, FP1); a base that is a letter (3, Y545); names of reflections and abelian subgroups (up to 6, Y435).
- The new pages are in English in the other five languages.
- Discrete's own pages (v200disc) are in this branch too. Its report lists groups and binary operations as missing, the paper's largest topic: "Further: Groups, Cayley Table"
  and "Further: Binary Operation a*b" are those pages. No Discrete paper was sat with them.
- Checks that need a real calculator are in the maintainer's device list.
