# REPORT nov0fix3: the method lines on the result screen the novice reaches (6 Dec 2026)

Brief: nov0 critique (AQA 7357/1 June 2024, played by a student with zero maths knowledge) lost 9 marks on Q13a, Q18b and Q7
because every Working was behind TOOLS > Show Working, which no screen names. Sayer: "no Working in Equation > Solver".
North star order 3, rule 4. Inbox: no ~/dev/cg100/inbox-nov0fix3.md at any check, so no notes acted on.

## The one route (what I chose, used everywhere)
- **Calculate (CAS commands, and Casio's templates that have CG+ Working): one grey row under the newest answer,
  "EXE: Working".** EXE (or OK) on the empty input line opens that answer's Working. Casio does nothing on EXE with an
  empty line (the clone did nothing there), so no Casio key changes what it does. With + off there is no Working, no
  grey row, and EXE stays a no-op (frames match main: see tests).
  - Why EXE, not FORMAT: FORMAT on a Calculate answer is Casio's exact <-> decimal (worktest checks it on every kind of
    answer). Taking it would change a Casio key (rule 5) and lose decimals.
  - Why not the lines inline in Calculate: integrate and dsolve have 5-15 rows; inline they push the answer off the top.
  - Only the newest answer gets the row (EXE on an empty line can only mean one answer). Older answers: select, TOOLS > Show Working.
- **CG+ setup forms (Result tab): the Working's rows under the answer**, in the Working font, scrollable with the
  form's own scrollbar, as Show That already did. No key needed. A row the Result already shows (same text, or the same
  left side: f(0)=-403.429 under f(0)=-403.4287935) is not shown twice; lists are written (3, -2), not {3,-2}.
  Sign Change keeps only its own rows (f(a), f(b), the conclusion: they are its method; its Working only repeated them).
  Show That, Verify, Induction, Transformations already showed their Working as their rows: unchanged.
- **Equation > Solver (Casio's screen), + on only:** Casio's Eq / K=0 / Lft=0 / Rgt=0 rows are drawn exactly as before.
  Under them: "Other roots: K=1/4" (every other real root the CAS finds, exact), and the grey "EXE: Working"
  (under the rows when it fits, else right-aligned on the title row). EXE on a solved result opens the Working:
  the equation, "Lft-Rgt=0: 80K-320K²=0", "Root found: K=0", "Check: Lft=0, Rgt=0, so Lft=Rgt", "Other roots: K=1/4".
  (EXE on an unconverged result is still Casio's Continue.)
- TOOLS > Show Working stays as a second route (Calculate item 5, forms item 1). No screen depends on it.
- Help page line changed to: "Under an answer with a method, a grey row says EXE: Working."

## Missing lines added
- **factorthm** (cas_tools.c): before "f(-1/2)=0", the substituted line in written order with -1/2 bracketed:
  f(-1/2)= 4(-1/2)³+8(-1/2)²+11(-1/2)+4=0 (powers as raised templates, the fraction as a fraction).
  Not a factor: f(2)= (2)³+2(2)+3=15 then "Not 0, so not a factor".
- **Every definite integral** (cas_int.c cas_defint, and the letter-limit route in cas_cmd.c; the integral template
  goes through the same code): after F(x), "F(4)-F(0)=(2×9^(5/2)/5-9^(3/2)/3)-(2/5-1/3)", then F(b)-F(a)=1322/15.
  Each power's base is worked out (2×4+1 = 9), the power kept; a term with no such power is worked out; the terms of
  a sum are kept, bracketed. Examples: F(π)-F(0)=1-(-1); F(K)-F(1)=(K³/3+K)-(1+1/3); F(1)-F(0)=e²/2-1/2.
  New display flag cas_show_asis (cas.h) for that row only: 9^(5/2) not √59049, numbers not put over one denominator,
  2×9^(5/2) not 29^(5/2). Not done for |..| splits (each part's own F) or infinite limits (they already have limit rows).
- **Show That with a surd in a two-term bottom** the target has not (cas_tools.c): "Multiply top and bottom by
  (1-√2√n)/(1-√2√n)", the single fraction ((2√2√n+3)(1-√2√n))/(1-2n), "Expand the top: (3-4n-√2√n)/(1-2n)",
  "Multiply top and bottom by -1: (4n+√2√n-3)/(2n-1)", "As required". The conjugate keeps the leading positive term
  ((√3-1) -> multiply by (1+√3)). In the Show That form these taught lines are drawn as maths (they were linear text).

## Removed
- "OK: put it in the Calculate line" (every form opened from Calculate; OK still pastes).
- "Calculus: x in radians" on Small Angles (its approximations are radian ones by nature). Kept on the DE and
  integral forms and in Calculate, where it warns that a Degree setting was not used (ux7test checks those).
- TOOLS > Show Working as the only route (see above).

## Key by key (what the student presses; SIM_APP=os from HOME, + on, Degree)
- Q13a: `1 SHIFT CATALOG EXP XTT SQRT DIV 9 6 DOWN EXE 4 XTT POW 3 RIGHT PLUS 8 XTT SQUARE PLUS 1 1 XTT PLUS 4 COMMA 2 XTT PLUS 1 EXE`
  -> "Factor", grey "EXE: Working". Then **EXE** -> Working: factorthm: Factor: 2x+1, Put x=-1/2,
  f(-1/2)= 4(-1/2)³+8(-1/2)²+11(-1/2)+4=0, f(-1/2)=0, "f=0, so by the factor theorem this is a factor: 2x+1".
- Q18b: `1 SHIFT CATALOG DOWN DOWN DOWN DOWN EXE LPAR 4 XTT PLUS 1 RPAR LPAR 2 XTT PLUS 1 RPAR POW 1 FRAC 2 RIGHT RIGHT COMMA XTT COMMA 0 COMMA 4 EXE`
  -> 1322/15, grey "EXE: Working". Then **EXE** -> Integrate term by term, F(x)=2(2x+1)^(5/2)/5-(2x+1)^(3/2)/3,
  F(4)-F(0)=(2×9^(5/2)/5-9^(3/2)/3)-(2/5-1/3), F(b)-F(a)=1322/15 (DOWN for the last two rows).
- Q7: critiques/nov0/q7.keys (…EXE EXE DOWN DOWN DOWN) -> Shown, Start, "Multiply top and bottom by", (1-√2√n)/(1-√2√n),
  the fraction over 1-2n, "Expand the top:" on screen; three more DOWN: (3-4n-√2√n)/(1-2n), "Multiply top and bottom
  by -1:", (4n+√2√n-3)/(2n-1), "As required".
- Solver: `2 DOWN DOWN EXE 8 0 ALPHA LPAR SHIFT LPAR 4 MUL 8 0 ALPHA LPAR SQUARE EXE NEXTTAB` -> Casio's K=0, Lft=0,
  Rgt=0, then "Other roots: K=1/4" and grey "EXE: Working" (title row: no room under the fraction). **EXE** -> the Working above.
- Forms: Binomial Expansion -> "Expand (a+bx)ⁿ with a = 2, b = k, n = 5" under the answer; Small Angles -> "Small angles:
  sin(3x) ≈ 3x, cos(4x) ≈ 1-(4x)²/2, tan(2x) ≈ 2x", "Substitute: …", "Expand: …" (DOWN); Fixed-Point -> x₂…x₅, then
  "Iterate: xₙ₊₁ = 3-3ln(xₙ)/2", "x₂ = g(4) = 0.9205584583" …, g'(x), cobweb (DOWN).

## Tests
- New tests/nov0fix3test.py: **34/34**. The four novice paths from HOME with SIM_TEXTLOG/SIM_MATHLOG (answer, grey row,
  each method line, at most the one named key EXE; Q7 by scrolling), the four forms with no TOOLS step and without the
  removed hints, Solver x+1=3 (no Other roots) and x²=9 (Other roots: x=-3), the grey row only on the newest answer and
  never on a plain answer, TOOLS > Show Working still works, 7 CAS Working checks (sin, letter limit, e^2x integrals;
  factor theorem with a whole number and a non-factor; two rationalising Show Thats), and 7 **+ off frames equal to
  main's** (Solver result, Solver + EXE, Calculate 80K=4×80K², √8 + EXE on the empty line, √8 FORMAT, the integral
  template, Solver x²=9). The main hashes (tests/nov0fix3_vanilla.txt) were recorded from main's sim built from
  `git archive main` in /tmp (`--record SIM`).
- tests/run.sh: **every suite at baseline**, nov0fix3test added to baseline.txt (34 34). puttest reads 19 of 19 until
  cgos/CGOS.g3a exists (its 20th case packs it); after the calculator build it is 20 of 20.
- ./build.sh cgos: 0 errors, CGOS.g3a 1,360,764 B (no warnings in the files touched).

### Reference changes (re-recorded after looking; reasons)
All + on screens; none is a + off (Casio) frame:
- Grey "EXE: Working" row under a Calculate answer with Working: toktest 9 answer frames, uxtest 4, ux2test 6,
  catalogtest's 8 emu/cg100-algebra-* frames (regenerated; catalogtest has no --update), worktest 1 (rform decimals).
- The Working's rows under a form's answer (and a scrollbar where they run past the screen): homes2 27, homes3 38,
  homes4 38, tpl1 18, ux9 17, pfix2 12, pfix3 14 (also the integral's new limits row), pfix4 10, ux7 12, pfix1 3
  (Show That Q10a: the taught rows), perf2 3 (Solver: Other roots + grey row).
- cqtest_expected.txt: 19 integrals gain the "F(b)-F(a) with limits" row (re-written with the SymPy venv).
Test logic changed (same number of checks or more):
- perf2test: Solver x²=9 + on vs + off moved from SAME to DIFF (+ on now adds "Other roots: x=-3").
- ux8test: two "same answer" frame comparisons now compare the frame above the Working (same_head): the Working follows the input as typed.
- as2test: the integral template's Working check looks for the new "F(4)-F(1)=(" row (F(b)-F(a)=11 is on the next page).
- pfix1test: Small Angles result now must NOT show "Calculus: x in radians". homes4test: "by substitution indefinite"
  expects "dU/dx=2" (its Working) instead of "OK: put it in the Calculate line".
- pfix3test (2 cases) D(9) -> D(10), ux7test DE first order D12 -> 2 DOWNs, pfix4test Q11b D(6) -> D(3): the rows
  they look for moved by the added rows.

## NOT VERIFIED
- On the real calculator (not touched, as the brief says): only the sim and the clean build.
- That EXE on an empty Calculate line, and EXE on a solved Solver result, do nothing on the real OS 02.20 (the clone
  does nothing there; I did not find a measurement of it). If Casio does something there, the key must change.
- The grey colour 0x7BEF is my choice, not a measured Casio grey.

## Left
- The Working row "det=4x-6" under "det A=4x-6" (Determinant) and the Fixed-Point "x₂ = g(4) = …" rows repeat a row
  above in another form; the dedupe catches only the same left side.
- Show That rationalising: when the expanded fraction is already the target in another form (e.g. (4+2√3)/2 for
  2+√3) no "Simplify:" row is added (the CAS sees them as equal).
- factorthm on a polynomial of degree above 8 keeps only "f(a)=value" (no substituted line).
- Calculate: the grey row is on the newest answer only; an older one needs selecting + TOOLS > Show Working.
- The search (SHIFT CATALOG) is still announced nowhere (critique "For Sayer").

## Rule check
Rule 5 and "one obvious way" pulled against each other: the one key had to be one Casio leaves unused on these screens,
so it is EXE on the empty line rather than FORMAT. Rule 4 is met for the four nov0 paths. No rule made it worse.
