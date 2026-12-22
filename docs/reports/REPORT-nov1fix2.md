# REPORT nov1fix2: no wrong answer read off a result; forms take the question's letters (6 Dec 2026)

Branch nov1fix2. **Start: main did not have nov1fix1** (`git merge-base --is-ancestor nov1fix1 main` failed) and nov1fix1 had its commit (REPORT-nov1fix1.md), so I ran `git merge --no-edit nov1fix1` first (fast-forward to 1e790aa) and built on that.
Inbox: ~/dev/cg100/inbox-nov1fix2.md did not exist at any step (checked before the work, before the full run and before finishing), so no notes were acted on.

All keys below start at HOME (`SIM_APP=os`, + on, Degree). {word} = the word's letter keys in SHIFT CATALOG's search.

## 1. Newton-Raphson start index (Q13c): the wrong answer is gone
- **Before:** the form's rows were f(x)=, x₁=, Steps=, Start as. The novice typed 0 into "x₁=" and read **x₃=0.7503638678** (wrong; x₃ is 0.7391). EXE skipped "Start as".
- **Now** (Newton-Raphson and Fixed-Point): the rows are **f(x)=, Start as:, x₀=, Steps=**.
  - EXE on "Start as" opens its list (x₀, x₁), as Casio's selection rows do. EXE in the list picks the lit item and moves on to the value row.
  - The value row's label follows the pick ("x₀=" or "x₁="), so the student sees the question's letter before typing the value. Results number from that start, as before.
  - Start as is x₀ at first (it was x₁): AQA 7357/1 Jun23 Q13c and Jun25 Q15c both start at x₀. A student whose question says x₁ sees the list and picks it (`EXE DOWN EXE`).
- **Novice keys now:** `1 SHIFT CATALOG {newton} EXE XTT MINUS COS XTT SHIFT LPAR 0 EXE EXE EXE 0 EXE EXE EXE`
  - f(x) as printed, EXE → Start as; EXE opens the list; EXE picks x₀; 0 EXE; EXE (Steps 4); EXE runs.
  - Result: x₀=0, x₁=1, x₂=0.7503638678, **x₃=0.7391128909**, x₄=0.7390851334. Scrolling shows f'(x)=sin(x)+1, "Each step: new x = x − f(x)/f'(x)" and the formula line with the numbers put in.
  - **One key longer than before** (7 keys after "=0" instead of 6): the EXE that opens the list. The old path's extra EXE skipped Start as, which was the cause of the wrong answer.
- **Test:** 8 key paths that never pick x₁ (the novice's, the critique's old keys, DOWN past Start as, NEXTTAB, OK, BACK out of the list, a digit typed on Start as) never show a row x₃=0.75036…; only picking x₁ gives it, and then the rows start at x₁=0, which is right for that question.

## 2. "Find the values of A and B" (Q16a): A=1/8, B=1/8
- **Before:** Math ERROR "Can't solve this exactly: Equation > Solver gives a decima" (wrong advice, cut off).
- **Now:** when an equation in x has capital letters A, B (C) on one side and a fraction partfrac can split on the other, Calculate answers in the question's form: **A=1/8, B=1/8**. It is checked numerically at six points before it is shown.
  - Engine: `cas_pf_letters` (cas_tools.c). It reuses `cas_partfrac` as the gate, multiplies by the fraction's own bottom, puts in each root of the bottom (cover-up), then x=0, 1, −1, … while a letter is left (repeated factors).
  - No new command: it is in the plain equation route (EXE on an equation), before the other solvers.
- **Keys:** `1 FRAC 1 DOWN 1 6 MINUS 9 XTT SQUARE RIGHT RIGHT SHIFT LPAR FRAC ALPHA XTT DOWN 4 MINUS 3 XTT RIGHT PLUS FRAC ALPHA FRAC DOWN 4 PLUS 3 XTT RIGHT EXE`
  - Shows "A=1/8, B=1/8" with the grey "TOOLS: Working" row. `TOOLS EXE` opens the Working:
    - Times the bottom: 1=A(3x+4)+B(4−3x)
    - x=4/3: 1=8A, A=1/8
    - x=−4/3: 1=8B, B=1/8
  - A repeated factor also works: (3x+1)/((x−1)²(x+2)) = A/(x−1)+B/(x−1)²+C/(x+2) gives A=5/9, B=4/3, C=−5/9.
- **Error texts:**
  - An equation with more than one unknown letter now says "Can't solve this exactly: / more than one unknown" (no Solver advice). One unknown: "Can't solve exactly. A decimal: / Equation > Solver".
  - Two other reasons were too wide for the box and are reworded: statpts "Can't solve dy/dx=0 exactly: / Graph Solve: turning points"; eval.c "A number can't follow a value: / put × between them".
  - Test: `sim --width` (new) measures every ev_reason text in src/*.c (80 texts) the way calc.c's error_popup lays them out; all fit (rows at x=72 end by 352, the box ends at 358). The old "gives a decimal" text was 289 px wide (it ended at 361).
- **+ off:** with SIM_VANILLA=1 the same keys show the clone's Casio result, **0**, not a Math ERROR (in Calculate "=" compares the sides, and A=B=0). That path is untouched (cas_line has no command there). The suite checks it shows 0 and no CG+ text.

## 3. Binomial Expansion takes the bracket as printed (Q1); binterm() merged
- **Before:** the rows were a=, b=, n=, Terms= under an "(a+bx)ⁿ" picture. "One Term" was a separate Expansions item, and binterm() was in the search.
- **Now:** the rows are **Bracket=** (typed as printed, any order or letters: (2x−3)⁷, (2+3x)^(1/2), (2x+3/x)⁶), **Terms=**, then a small heading "One term (empty: none)" over **Power of x=**.
  - With Power of x filled in, the result is "Term=128x⁷" and "Coefficient=128", with binterm's Working (Term r, Power of x, So r).
  - The Working's first row lists what was typed: "Bracket=…, Terms=…".
  - I first named the field "One term: power of x="; it was cut off at the screen edge, and the suites ban "^" in drawn text. So it is a heading plus "Power of x=", the LIMITS pattern other forms already use.
- **Keys (Q1):** `1 SHIFT CATALOG {coefficient} EXE LPAR 2 XTT MINUS 3 RPAR POW 7 RIGHT EXE EXE 7 EXE EXE`
  - Bracket, EXE; EXE (Terms 4); 7 EXE (Power of x); EXE runs.
  - Result: **Term=128x⁷, Coefficient=128**.
- **"+−" removed:** a continuation row that starts with a negative term showed "+−15120x³". eq_rows read the row into an 8-byte buffer, which came back empty, so it always put "+" in front. With a whole-row buffer, (2−3x)⁷'s third row is "−15120x³".
- **Removed:**
  - binterm() is not in the search any more (mkcatalog.py nosearch; catalog_data.h regenerated). Searching "binterm" finds Binomial Expansions (its words now include "binterm").
  - binterm() can still be typed: the command and the CATALOG All list are unchanged.
  - "One Term" is gone from Calculate > TOOLS > Expansions: Binomial's Power of x does that job. The list is Binomial, Maclaurin, Small Angles, From Known Results; the search topics keep their forms.

## 4. Implicit stationary point: the y equation (Q15a)
- **Now:** after y=x/2 is put into the curve (x=0 or x=4), the Working also eliminates x:
  - Or put x = 2Y: 2Y³−4Y(2Y)+(2Y)²=0
  - So 2Y³−4Y²=0
  - Y²(Y−2)=0
  - so y = 0 or y = 2
- It is added only when dy/dx=0 makes y the subject and gives x as a polynomial in y (x=2y). Then the y equation is a polynomial, so no extra lines appear for cases like x=4/y (pfix4test Q11 keeps its frames).
- **Keys:** `1 SHIFT CATALOG {stationary point} EXE XTT SQUARE PLUS 2 ALPHA MINUS POW 3 RIGHT MINUS 4 XTT ALPHA MINUS SHIFT LPAR 0 EXE` shows max (4, 2) and the grey row. Then `TOOLS EXE` (nov1fix1's Working route), then DOWN ×11 shows the lines above.
- The substituted line's terms come out in the CAS's order (2Y³ first), not the printed order.

## Tests
- **New: tests/nov1fix2test.py, 36 of 36** (added to baseline.txt). It replays the four paths from HOME and checks the answers and the lines named above. It also covers:
  - the x₃ sweep and Fixed-Point from x₀;
  - Q16a with + off;
  - the A, B, C case, and the no-fit case;
  - "+−" on (2x−3)⁷ and (2−3x)⁷;
  - (2x+3/x)⁶ Power of x=0 → 4320;
  - search "coefficient" (no binterm) and "binterm";
  - every Math ERROR reason's width.
- **tests/run.sh, all suites: ALL AT BASELINE.**
  - homes4test is 367 (was 364): the 5 One Term cases became 5 Binomial Power of x cases, with more text checks.
  - puttest is 20/20 after `./build.sh cgos`; it is 19/19 before the .g3a exists, as noted in memory.
- **Suites rewritten for the moved fields (same case count or more):**
  - pfix3test 72: Start as picked with `EXE EXE` / `EXE DOWN EXE`; "from x1 (default)" became "from x1 (picked)".
  - ux8test 114: EXE-flow counts are 5 for Newton/Fixed-Point and 3 for Binomial; Ans in x₀; Steps.
  - tpl1test 141; nov0fix1test 37 and nov0fix2test 136: the novice Fixed-Point/Newton keys now pick x₁ as their questions say.
  - nov0fix2test: "coefficient" now checks that binterm() is gone.
  - nov0fix3test 38: Binomial typed as a bracket.
  - homes4test, ux9test 55 and pfix1test 67: the bracket field; One Term gone.
  - uxtest 513: binterm is now a "gone" name whose search finds Binomial Expansions.
- **Reference frames re-recorded, with reasons:**
  - **pfix3 (5), tpl1 (newton setup, descriptions, working, steps-out-of-range; fixed point descriptions):** Start as moved above the value row. The Working's first row lists the fields in the new order. The x₁ results kept the same hash: tpl1 "newton result" and "fixed point result" are unchanged, and pfix3 "from x1 (picked)" equals the old "(default)" frame.
  - **homes4 binomial result frames ((2+3x)⁵, 6 terms, n=−1/2, FORMAT) and ux9's two result frames:** 54 pixels differ, all in the left side's closing bracket (x 92–107). It is now the bracket as typed (the 2D editor's bracket) rather than a built ")" character.
  - **binomial setup / descriptions / terms 0 / working; expansions popup (homes4, pfix1):** the new rows, the Working's first row "Bracket=…", and One Term gone.
- Build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, CGOS.g3a 1380024 bytes.

## NOT VERIFIED
- Nothing was run on the real calculator (no calc or USB, by the brief).
- The real OS's answer to the Q16a line in Calculate with + off. The clone gives 0 (= as a comparison); I did not measure the real OS.
- Whether a real student reads "Power of x=" under "One term (empty: none)" as "the coefficient of x⁷". The critique's wording was "Term in x^k", but "^" is banned in drawn form text and the long label did not fit.
- The one-unknown text "Can't solve exactly. A decimal: / Equation > Solver" is measured by `sim --width` but I found no input that reaches it on screen.

## Left
- EXE opens the list only on Start as. Other choice rows (R Form's Form:, Linearise's Model:, Transformations) still need OK/RIGHT (UX8's rule). Making every selection row open with EXE would be more Casio-like and consistent, but it would change those suites' keys.
- The novice Newton path is one key longer than before (the EXE that opens the list).
- The Binomial expansion lists rising powers even when the bracket is printed as (2x−3)ⁿ. Questions that ask for "the first terms in descending powers" are not covered.
- The "Or put x=…" line's terms are in the CAS's order, not the printed order.
- North-star note: rule 3 ("fields named in the question's language") argues for "Term in x⁷"-style labels, but the form's label font has no superscript k. The heading plus "Power of x=" is the closest fit I found.
