# REPORT nov1fix1: the 8 finished branches merged, Casio's EXE kept (6 Dec 2026)

Branch nov1fix1 (from main 62ddbc2). Inbox: ~/dev/cg100/inbox-nov1fix1.md did not exist at any step (checked before the merge, before the full run and before finishing), so no notes were acted on.

## What changed

### 1. Merges (in the brief's order; main had none of them)
inp1, bat1 clean; rig1, inp2, ex1, nov0fix1: tests/baseline.txt only (every suite line kept); nov0fix2: catalog.c, baseline, pfix4 frames; nov0fix3: calc.c, baseline, pfix3/pfix4/tpl1/ux2/ux7 frames.

- **catalog.c search_fill()**: nov0fix2's `|| !searchable(i)` score line, then ex1's topic_first loop, then nov0fix2's leads loop (as the scratch notes had it).
  One more fix the merge needed: ex1's topic_first promoted integrate() only when integrate() already matched (`score[i] < 255`); with nov0fix2's whole-word keyword match, "are" no longer matches integrate()'s keyword "area", so "are" listed parea() first (ex1test failed). It now promotes integrate() whenever it is searchable. "area" and "are" list integrate() first again (ex1test 57/57).
- **calc.c, EXE/OK on an empty line**: INP2's branch kept (Casio, measured: runs the last calculation again); nov0fix3's "EXE opens Working" branch removed. See item 2.
- **Reference frames**: taken from one side during the merge, then re-recorded from the merged build and proved (see "Frame proof").

### 2. The Working route: "TOOLS: Working" (rule 5)
Chosen: **TOOLS**, one key press plus one EXE. It reuses the route that already existed (Calculate's TOOLS > Show Working), and the CG+ forms' TOOLS lists already have Show Working first, so it is the same route on every result screen.
- **Calculate history** (+ on): the grey row under the newest answer with Working now reads "TOOLS: Working" (was "EXE: Working"). When the answer TOOLS acts on has Working, TOOLS opens with **Show Working highlighted**; Casio's items keep their order and digit badges (TOOLS 5 still picks it). Keys: `TOOLS EXE`.
- **Equation > Solver result** (+ on, when the CAS solved it): the grey row reads "TOOLS: Working". TOOLS on the result screen (which did nothing in the clone) opens a Tools list with one item, Show Working. Keys: `TOOLS EXE`. EXE on the result does nothing again, as on the OS.
- **CG+ forms** (Binomial, Small Angles, Sign Change, Fixed-Point, ...): nov0fix3 shows their Working under the answer with no key, so nothing changed there.
- **EXE / OK on an empty Calculate line**: Casio's repeat, + on and + off (INP2).
- Help page line: "Under an answer with a method, a grey row says TOOLS: Working."
- + off: no grey row, TOOLS is Casio's 4-item list opening on m×n, the Solver result has no Tools list.

### Key by key (what a student presses)
| Screen | Before (nov0fix3) | Now |
|---|---|---|
| Calculate, CAS answer with Working | EXE on the empty line opened Working | `TOOLS EXE` opens Working; EXE runs the line again (Casio) |
| Calculate, plain answer | EXE repeated it (INP2) | same; TOOLS opens on m×n as before |
| Equation > Solver result | EXE opened Working | `TOOLS EXE` opens Working; EXE does nothing (Casio) |

### 3. Tests rewritten for the merge (counts kept or raised)
- **nov0fix3test** 34 -> 38: the EXE cases use `TOOLS EXE`; added 4 cases: EXE on the empty line after factorthm and after integrate runs the calculation again with no Working, EXE on the Solver result shows no Working, TOOLS on the Solver result lists Show Working. Its Q18b keys reached integrate() by list position, and since nov0fix2 changed the list that landed on partfrac(). They now type the word "integral". The + off reference "calculate sqrt 8, EXE on the empty line" was re-recorded: INP2's measured repeat now shows a second entry.
- **nov0fix1test** 37: Q14a typed signchange() through "sign", and since nov0fix2 that search opens Equation > Sign Change (signchange() is no longer listed). The same printed x³=e^(6−2x) now goes into the form: f(x)=x³−e^(−2x+6), f(0)=−403.4287935, "a root lies in 0<x<4". Q12's keys opened Recursion through "periodic" EXE EXE HOME 7. Since nov0fix2, "periodic" opens Recursion itself, so the keys now start at HOME 7 (the same Recursion table as on nov0fix1's tip).
- **nov0fix2test** 136: "sec" expects nov0fix1's entry name `sec()  1/cos x`, still first.
- **ex1test** 57: the two integral Working cases scroll down twice, because nov0fix3 put F(b)−F(a) one row lower under its new F(2)−F(0) line. The line and its value are unchanged.

### 4. New suite: tests/nov1fix1test.py (17 cases, in baseline.txt)
The brief's novice paths from HOME (SIM_APP=os, + on, Degree) on the merged build. Answer and method lines are read in order from SIM_TEXTLOG/SIM_MATHLOG:
Jun24 Q5 (x=90, 270), Q6 (7(3x²+5)(x³+5x)⁶ + grey row; [W] "Chain rule"), Q13a (factorthm; [W] f(−1/2)= 4(−…=0), Q14a (f(x)=x³−e^(−2x+6), f(0)=−403.4287935, a root lies in 0<x<4), Q16 (h=0.4, Estimate=−4.448, Area=4.448), Solver (K=0, Other roots: K=1/4, grey row; [W] the Working; EXE on the result shows no Working), Jun23 Q5a (h=0.6, Estimate=2.331513), Q15a (max (4, 2) + grey row; [W] scrolled "dy/dx = 0: 4Y-2x = 0").
Plus: EXE on the empty line after Q6 repeats it with no Working; TOOLS 5 still works; Calculate (SIM_APP unset) `2 PLUS 3 EXE EXE` gives two entries of 2+3 = 5 with + on and with + off.

## Test figures
- tests/run.sh: **ALL AT BASELINE** (puttest 20/20 after `./build.sh cgos`, as known).
- inp1test 95/95, bat1test 109/109, rigtest 27/27, inp2test 81/81, ex1test 57/57, nov0fix1test 37/37, nov0fix2test 136/136, nov0fix3test 38/38, nov1fix1test 17/17.
- Each branch tip alone: catalogtest 655/657 (the same 2 failures as main), toktest 547/547, uxtest 513/513. The merge is the same.
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, CGOS.g3a 1,377,148 B.

## Frame proof (51 PNGs + frame lists in perf2, pfix2, pfix3, pfix4, tpl1, ux7, ux9, worktest, catalog_frames, tok, ux, ux2)
Method: every sim call the failing suites made (2429 distinct calls, logged by wrapping the sim) was replayed on main, on each of the 8 branch tips and on the merged build. The last screen's text was compared.
- 275 frames differ from main:
  - 156 equal one branch tip's frame exactly: nov0fix2 97, nov0fix3 30, nov0fix1 16, inp2 12, ex1 1, 2 shared by several.
  - 112 differ only by text that some branch added or removed:
    - 82 nov0fix3 alone: its new Working rows, with the grey row now "TOOLS: Working";
    - 21 ex1 + nov0fix3;
    - the rest ex1 or nov0fix2 combined with another branch's lines.
  - 7 needed tracing:
    - 4 sec/cosec search frames: nov0fix1 renamed the entries `sec()  1/cos x`, `cosec()  1/sin x` and lists them in field searches; nov0fix2's own frames had the old names.
    - Trapezium from "trapezium" with a function: nov0fix2's route plus nov0fix3's "Ordinates:" Working row under the answer.
    - "uₙ: CATALOG > Recursion": nov0fix1's hint, reached through nov0fix2's Recursion route.
    - Trig Solve from Calculate with a final EXE on the empty line: nov0fix3 opened Working there; the merge keeps INP2's repeat (item 2).
- No call has a branch-changed frame that the merge put back to main's (nothing lost).
- The 8 catalog_frames/cg100-algebra-* differ from nov0fix3's by 240 px each: the grey row "EXE: Working" became "TOOLS: Working".

## NOT VERIFIED
- Whether TOOLS on the real OS's Equation > Solver **result** screen does anything (the clone did nothing; not measured). If it opens something on the OS, the one-item list should become an item added to that list.
- That opening Calculate's Tools with Show Working highlighted feels Casio-like: the order is Casio's, but Casio always opens on the first item (measured only in the sense that the clone did).
- Nothing was run on the real calculator (no rig, no USB): DEVICE-TODO candidates are TOOLS EXE on a factorthm answer and on a Solver result.
- formtest (outside run.sh) was not run.

## Left
- Sayer: the main checkout's untracked bright/, rescue/, storfix/ still block the chain's merge of this branch (not touched).
- The Solver's grey row is drawn on the title row when the other roots fill the screen (nov0fix3's layout, unchanged).
- Calculate's SETTINGS > FORMAT key: Menu also lists Show Working (UX4). It is a second route, left alone.
- The critique's other items (nov1fix2: Newton x₀/x₁ wrong answer, statpts x=2y, partfrac words; nov1fix3: integrals/equations in Show That; Two Points screen) are their own briefs.
- North-star note: rule 5 cost the novice one key here (EXE alone was the easiest Working key). TOOLS EXE is still short, and the grey row names it, so I don't think the rule made things worse.
