# v110auditmaths: the last look at the maths apps (CG100+ 2.0.0)

Branch `v110auditmaths`, from main, main merged back in. No other repo was touched, nothing was flashed, copied to a
calculator, published or pushed. There was no inbox note (looked for before each big step).

Area: Calculate, Equation, Distribution, Statistics, Spreadsheet, Prob Sim, Financial, Python, Base-N, Database, the
exam board choice, Solve a Question and its Working.

Pictures: `docs/shots/v110auditmaths/before-after.png`: 26 of the faults, main on the left, this branch on the right.

![before and after](../shots/v110auditmaths/before-after.png)

New suite: `cgos/tests/v110auditmathstest.py`, **61 of 61; main before this job scores 6 of 61 on it**.

## 1. What was wrong and is fixed, worst first

**Answers**

1. **Forces on a Slope** took "up the slope" for a block at rest, so friction could point the wrong way. "From rest" is the
   first choice now: the direction is worked out from the forces, and a rough plane can hold the block still.
2. **Implicit Curve with no stationary points** (x²-3xy+y²=1) gave a Math ERROR and nothing else. dy/dx, the gradient, the
   tangent and the normal are there now, with "No stationary points" under them.
3. **Parametric Curve typed with the x,θ,T key** said "No point at this t": the key typed x where the form wants t. It types t
   there, and in Variable Acceleration.
4. **3²5 on one line was read as 3^25.** It is an error, as on the OS.
5. **Equation:** infinitely many solutions gives the general solution (X=2-Y, Y=Y); coefficients with a root or π
   stay exact (√2, not 1.414); the second root is (-3-√5)/2, not -(3+√5)/2; with a coefficient typed as a decimal
   the answer is a decimal first (6.6) and the fraction on FORMAT. All as the OS.
6. **Distribution:** very small probabilities, graph windows and scales follow the OS.

**Lost work**

7. **DEL on a lit row or column of the Spreadsheet emptied it.** It does nothing now, as on the OS; the lit row or column
   has its own Tools (Copy & Paste, Cut & Paste, Edit, Delete, Insert).
8. **Sort in Statistics moved one list and left the others**, so x and y no longer belonged together. It asks how
   many lists go together, as the OS.
9. **After an error the line typed was gone** in several fields. It stays, with the cursor where the reading stopped.
10. **Delete Line on the empty line** deleted the calculation above it.
11. **Undo after a list's name** also took back the value typed before it.
12. **HOME and back:** Database started at its menu again and Base-N had lost the number. Both open where they were left:
    the constant, the element, the line of Formulae. With the + off this is so only when the same app is opened again:
    that is what the OS does.

**Keys and things that did nothing**

13. Statistics: 5, CATALOG, x! typed 531. The Catalog works; so do a whole-list line on a list's name, Insert after the last value
    and View Window.
14. AC in Equation's editor did nothing: Delete All? now. LEFT and RIGHT go round the coefficients, PGUP and PGDOWN to the ends.
15. Menus close on the key that opened them (TOOLS, SETTINGS), from a list inside them too.
16. Prob Sim: RIGHT opens a value, digits are typed straight in. Periodic Table: a digit types a weight.
17. The Unit Circle takes π, and a long value no longer runs into the angles (0.51531° was 0.515 and 31°).
18. The Spreadsheet: 1⌟2, √ and powers on one line, so a cell's text is not cut; Fill starts with the cell; PGUP and
    PGDOWN; BACK leaves a lit row lit.
19. Fraction after a number: 2 before 3/4 shows its brackets on EXE, so the line reads as it was worked out.
20. Matrix size shows the size it has. A completed Python word has no space after it. BACK in Database goes back to a HOME
    search.
21. Search: MOMENTS lists the question first, above four magnetic moments; PRIME lists factor().

## 2. What was tried

* Every screen of the area from HOME in the simulator, and the same keys in the emulator with the real OS 02.20, picture
  against picture: menus, tabs, pop-ups, empty, huge and wrong input, BACK half way.
* Random keys on both, the same keys side by side; each difference was looked at.
* Answers against SymPy and mpmath, right after the fixes: events, binomial and normal models, correlation, moments,
  variable acceleration, vectors, rates, differential equations, parametric and implicit curves, 40 each of
  arithmetic and geometric series, sectors, two normal values, trapezium rule, Newton-Raphson.
* The formula pages (booklet, must know, GCSE, Edexcel, tables) read line by line: no mistake found.
* AQA, Edexcel, AQA again: 100 screens identical to the start.
* Every theme with the contrast check (1,596 screens), Full Screen, Full Screen with Large Text, + off.
* Power off and on in 72 places: the same screen comes back. A pop-up message closes, Python's letter lock goes off.
* 49 searches opened and left by BACK: all return to the search.
* Undo after Delete All, Sort, Insert, Delete and One Value.
* The four new forms of v110maths1 (Largest or Smallest, Circle, First Principles, Percentage Error) and Sequence, with right,
  empty, zero, negative and impossible values: 24 screens, every answer right, every error says what to do.
* **About 61,000 random key runs** in a simulator that checks memory, 19,000 of them on the merged code: no crash, no hang.

## 3. Suites changed

* `v101sheettest`, `v110dailytest`: they took A1 after HOME for granted; the OS does that only after another app. They open
  Calculate in between now.
* `opt1_screens.txt` (3 screens), `opt1_search.txt` (6 lists for PRI, PRIM and PRIME): the changes above.
* bat1test and v1fintest went up by one each. No baseline went down.

**Full `tests/run.sh` on the merged code: ALL AT BASELINE** (22 Dec, 17:26), with the emulator suites, giac and the
code-map test build. Builds: CGOS.g3a **2,311,156 B** (the limit is 3 MiB), the giac build and hwbig, 0 errors. **None of this was
run on a real calculator.**

## 4. Left, and why

* **After RESTART** the lists, the sheet and the coefficients are there; Calculate's lines are not, and a half-filled Solve a
  Question form comes back as HOME. Both need a new record: new work.
* **Equation, FORMAT on 0.0714285714:** the OS keeps the decimal, CG100+ gives 1/14. Kept: it is right and useful.
* **HOME and back with the + on** keeps every app's place, also after another app (the OS starts again). That was
  decided earlier for every app.
* An open pop-up is closed by HOME; the OS opens it again.
* Small differences from the OS: Spreadsheet's Tools > Grab is not there; SHIFT DEL has no insert cursor; "Select List No."
  accepts a minus sign (then says Out of Domain); an F distribution with 1 and 1 has another window; Solver's Recall
  leaves out brackets before a fraction; a matrix too large gives another message; Calculate's history scrolls 2 pixels
  differently.
* The greyed zoom sign under the Periodic Table is faint in ten light themes. It is a switched-off button.

**For v110auditgraph:** View Window, Graph&Table's table and Recursion still took a stacked fraction in a one-line field when
looked at; its own list says it has done these.

**For the maths lanes:** First Principles takes powers of x only. The AQA specification also asks for sin x and cos x. That is new
work, so it was left.

**For Criftal:** nothing seen. Chemistry, Biology, Physics and the new papers were not opened.

## 5. Only a real calculator can tell

The `v110auditmaths:` lines in `~/dev/cg100/DEVICE-TODO.md`.
