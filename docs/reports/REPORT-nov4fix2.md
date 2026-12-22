# REPORT nov4fix2: a model in t with π inside sin, and inequalities a novice can type

Branch `nov4fix2` (from main 283ac99). Brief: critiques/nov4.md item 2 (AQA 7357/1 June 2020 Q8a 2 marks, Q8b 3, Q4b 2: 7 marks, two WRONG answers).
Inbox (~/dev/cg100/inbox-nov4fix2.md): checked before each major step and before finishing. It was missing every time, so I acted on no notes.

## What changed

### 1. WRONG ANSWER fixed: FMin / FMax / Solve / SolveN take the letter typed and read π inside sin in radians (+ on only)
- **The variable.** If a function has no x and exactly one other letter, that letter is the variable. This covers Casio's Function Analysis commands FMin, FMax, Solve, SolveN and d²/dx² (fn_solve.c `fun_of`). So H = 3.87sin(2π(T+101.75)/365)+11.7 is worked in T.
- **Radians.** A sin, cos or tan with π inside its bracket is evaluated in radians, whatever Settings > Angle says (`fn_pi_trig`). This is the same rule as Trig Solve's for a range in π. Without π, Degree stays Degree.
- **The answer** keeps Casio's {x, value} form: **{172, 783/100}**. Before, it was {7/4, 11.8183}.
- **TOOLS > Show Working** (the "TOOLS: Working" row appears under the answer):
  - π inside sin: radians
  - Minimum at T = 172
  - value = 3.87sin(3π/2) + 11.7 = −3.87 + 11.7 = 7.83 (M1 "uses sin = −1 … −3.87 + 11.7"). The 3π/2 is drawn as a 2D fraction.
  - If "H=" is typed first, as in `FMin(H=3.87sin(…)+11.7,0,350)`, the line reads "H = 3.87sin(3π/2) + 11.7 = …".
  - FMax gives "Maximum at T = …" in the same way.
  - The value line is written for a model A·trig(u) + D. Any other function gets one line instead: "value at T = …: …".
- **Doubled commas.** The hint shows "FMin(function, from, to)", and a novice who types COMMA over the template's own commas gets `FMin(…,0,350,,)`. With + on this now gives **Syntax ERROR** with the reason "The commas are already there: / ► moves over them" (the glyph is Casio's E69E ►). Solve( gets the same reason. Casio's COMMA key does what it always did.
- **solve() (CG+) and EXE on an equation.** With π inside a trig bracket, the CAS reads radians and the Working starts with "π inside sin: radians". In Degree, `solve(model=14)` now gives the radian roots (…, 43.77972499, 300.220275, 408.779725, 665.220275, …). Before, it said "No Solution".
- SolveN(model=14) with T in Degree gives the same radian roots (checked by hand in the sim, not in the suite).

### 2. "exceeds" and inequalities whose solution repeats (Q8b)
- **Search.** These words now list **solve() first**: "exceeds", "more than", "greater than", "less than", "below", "above", "inequality", and "at least" / "at most" when they are the whole query. A lead rule matches whole words only. "at least one" keeps leastn() first, and "least value" doesn't go to solve().
- **solve() of an inequality whose trig bracket is ks + c with π in k (a period).** It works over two periods from 0 (cas_ineq.c `periodic`). TOOLS > Show Working:
  - π inside sin: radians
  - Equation: 3.87sin(2π(T+101.75)/365)+11.7=14 (M1 "forms equation H = 14"; decimals shown as typed)
  - Repeats every 365
  - Roots: {43.77972499, 300.220275, 408.779725, 665.220275} (A1 "at least two correct values of t")
  - Holds / Fails for each piece
  - Lasts 408.779725 − 300.220275 = 108.55945 (A1 "Subtracts")
- **Answer:** {0≤T<43.78, 300.22<T<408.78, 665.22<T≤730}. Each piece's ends are given to 5 s.f., so a whole piece fits on one row. The full digits are in the Working.
- **A row under the answer:** "Each lasts 108.55945".
- Inequalities with no π in the bracket keep the one-turn rule (CQ1), unchanged.

### 3. Typing > < and |…| (Q4b)
- **Casio's own places**, from the sim's Catalog (a clone of OS 02.20):
  - **> < ≥ ≤ ≠** are in CATALOG > All (▲ from the top) > Symbol (▲ from All's top). Keys for ">": `CATALOG UP EXE UP EXE` then DOWN ×6, EXE.
  - **|x|** is CATALOG > Numeric Calc > Absolute Value: `CATALOG DOWN DOWN DOWN EXE EXE`.
  - The in-field search also finds "> Greater Than (>)" and "< Less Than (<)" for "greater than" / "less than" (Casio's own items, already there).
- **One line where the novice is (rule 7).** While the bracket of solve() is empty, the hint's 2nd row still shows Casio-style "equation: like 2ln x=ln(x+6) or x²<3x". Once something is typed, that row reads **"> <: CATALOG All>Symbol  |x|: Numeric Calc"**. ≥ ≤ sit next to > < in the same list. They are not named because of the width.
- **solve(4−|2x−6|>2)** gives **{2<x<4}**. The Working is:
  - Critical values: {2,4}
  - **|2x−6| = 2: x = 2 or x = 4** (new: one |u| in the inequality, the same size at every critical value)
  - Fails: x<2, Holds: 2<x<4, Fails: x>4

## Keys (from HOME, + on, Degree; {word} = the search letters)
- **Q8a:**
  - `1 SHIFT CATALOG {minimum} EXE` → FMin(,,) is first.
  - `3 DOT 8 7 SIN FRAC 2 SHIFT 7 LPAR ALPHA DIV PLUS 1 0 1 DOT 7 5 RPAR DOWN 3 6 5 RIGHT RPAR PLUS 1 1 DOT 7 RIGHT 0 RIGHT 3 5 0 EXE` → **{172, 783/100}**, then the "TOOLS: Working" row.
  - `TOOLS EXE` → the three lines above.
  - The same with COMMA for RIGHT → Syntax ERROR, "The commas are already there: ► moves over them".
- **Q8b:**
  - `1 SHIFT CATALOG {exceeds} EXE` → solve() (only).
  - Type the model as above. The hint row now names "> <: CATALOG All>Symbol".
  - `CATALOG UP EXE UP EXE DOWN DOWN DOWN DOWN DOWN DOWN EXE 1 4 EXE` → {0≤T<43.78, 300.22<T<408.78, 665.22<T≤730}, "Each lasts 108.55945".
  - `TOOLS EXE` → the Working above.
- **Q4b:**
  - `1 SHIFT CATALOG {inequality} EXE 4 MINUS` → the hint row names "|x|: Numeric Calc".
  - `CATALOG DOWN DOWN DOWN EXE EXE 2 XTT MINUS 6 RIGHT`, then the ">" keys above, then `2 EXE` → **{2<x<4}**.
  - `TOOLS EXE` → "|2x−6| = 2: x = 2 or x = 4".

## Removed (+ on search only; both stay typable)
- **zsolve()** (Further Maths, z and z*) is no longer under "solve" / "solving" / "solution". "complex roots" and "complex conjugate" still find it.
- **Min() / Max()** (of a list) are no longer under "minimum" / "maximum". FMin / FMax head the list, then minX/minY (maxX/maxY) and statpts(). "list" in the query keeps them.
- The tests for the new lists are in nov4fix2test: "solve" and "solve the inequality" have no zsolve; "complex roots" keeps it; "minimum" and "maximum" have no Min(/Max( and start with FMin/FMax. No old suite checked those lists (ux6test's "COMPLEX ROOTS → zsolve" still passes).

## Old suites changed (case counts unchanged)
- **cqtest_expected.txt**, 2 golden lines: solve(abs(x−3)<5) and solve(abs(2x+1)>3) now have the new line "|x−3| = 5: x = −2 or x = 8" (and "|2x+1| = 3: x = −2 or x = 1") after "Critical values". Answers unchanged. 397 of 397.
- **tok_frames/solve-typed.png** re-recorded (`SIM_VANILLA=1 SIM_RAD=1 python3 toktest.py solve-typed --update`). Proof: a pixel diff against the old frame changes only rows 174–189, the hint's 2nd row, which now reads "> <: CATALOG All>Symbol  |x|: Numeric Calc" because "x²−4" is typed. toktest_expected.txt is unchanged. 547 of 547.
- No other reference frame changed.

## Test figures
- **nov4fix2test 55 of 55** (new, added to tests/baseline.txt). It replays from HOME (SIM_APP=os, Degree) and checks:
  - Q8a: the answer, never 11.8183 or 7/4, the 3 Working lines in order, H= naming, the COMMA path's error and its reason, FMax.
  - solve(model=14) in Degree: no "No Solution", the radian roots, the Working's reading line.
  - Q8b: "exceeds" → solve() first, the hint row, the answer pieces, "Each lasts 108.55945", the 7 Working lines in order, the Equation line.
  - Q4b: "inequality" → solve() first, the hint row once typing (and the example while empty), {2<x<4}, the |2x−6| line.
  - The 8 inequality words, "at least one" (leastn) and "least value" (not solve).
  - The removals, and "minimum number of hours" → FMin.
  - No line past the screen edge on the Working/hint frames.
  - x in Radian: {172, 783/100} as before. + on, Degree, no π: no radian line.
  - SIM_VANILLA=1: Casio's FMin via CATALOG > Function Analysis gives 11.8183 with T (Casio's own reading) and no Working row; with x it is not 172 (degrees as set).
- **tests/run.sh: ALL AT BASELINE** (66 suites).
  - The first run showed wa1test with NO SCORE because its host harness doesn't link eval.c (my first cas_ineq.c called ev_num_text; it now uses snprintf "%.5g"/"%.10g").
  - puttest was 19/20 before the calculator build, as expected (memory).
- **Calculator build:** `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`, **0 errors**. CGOS.g3a is 1,464,988 bytes.

## Brief deviations
- **The letter is T.** ALPHA DIV types a capital T (Calculate has no lower-case t key), so the lines read "Minimum at T = 172" and "300.22<T<408.78".
- **The brief's "408.77" and "108.55" are truncations.**
  - The roots are 300.220275 and 408.779725, and the difference is 108.55945. Both appear in full in the Working and the note row.
  - The answer list rounds them to 5 s.f. (300.22, 408.78). 408.78 is the correct 2 dp value, not 408.77. The suite checks the true values.
- **Q8b's answer lists the pieces in two periods from 0** (0 to 730). The brief asks for "the intervals in one period and the next". The full piece is 300.22<T<408.78. The ones that touch 0 and 730 are cut by the range.
- **The hint row names > < only.** ≥ ≤ are next to them in the same Symbol list. With all four, the row was cut at the screen edge.

## NOT VERIFIED
- The real calculator: not touched (as briefed). The emulator was not used. The Catalog > All > Symbol and Numeric Calc > Absolute Value positions are the sim's clone of OS 02.20 (the scrape has the Numeric Calc > Absolute Value item; All > Symbol's list was not in the scrape).
- SolveN / Solve( / d²/dx² with a single letter and π inside sin: checked by hand in the sim (SolveN gives the radian roots), not by a suite case.
- The ► glyph (E69E) in the error popup's menu font: the code is verified in Casio frames (glyphs.json), but I didn't look at this popup frame itself.

## Left
- "Nearest minute" (7.83 h = 7 h 50 min, Q8a's A1) and "maximum number of consecutive days" (108 whole days, Q8b's last A1) are not converted. This is the "decimal places / minutes" question in critiques/nov4.md's For Sayer.
- "consecutive days" still gives No Match, and "maximum number of consecutive days" still lists FMax first (nov4fix1 kept that). "exceeds" is the route.
- solve(model=14), the equation, still lists 16 radian roots from −1416 to 1395 rather than the roots in two periods.
- The ∫ and d/dx templates keep their own rule (UX7: radians when the trig has x). They were not given the free-letter rule.
- Other critique items (nov4fix3: Σ with letters; implicit with a constant; f⁻¹; single trapezium; decimal places) are outside this brief.

## Rules (trial) note
- Rule 7 vs rule 3/4: the cheapest way to make ">" reachable was a hint row that names where Casio keeps it, which is a long Catalog walk (▲ All, ▲ Symbol, ▼×6). A novice would be better served if the in-line search (SHIFT CATALOG inside the field) listed "> Greater Than" for "exceeds" too. I didn't add that because the brief asked for one route.
