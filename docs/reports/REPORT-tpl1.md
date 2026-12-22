# REPORT-tpl1: A-level extras inside the Equation app (Trig Solve, Simultaneous Curves, Circle, Numerical Methods)

Branch tpl1 (from main 75d1be3, ux4 merged), worktree ~/dev/cg100-addins-tpl1. Worked alone. No calculator, USB or main touched.

## 1. The map: ~/dev/cg100/EXTRAS-HOMES.md
Every CG100+ extra (73 Catalog commands, Formula Solver, Free Body, the Statistics / Graph&Table / Calculate extras) with
its home inside a Casio app and its input fields. No new app is needed. Single-argument CAS operations stay typed in
Calculate. The binomial test's home is Distribution > Binomial > TOOLS (ux6) and Statistics > Hypothesis Test; zⁿ = w and
complex polynomials stay on Calculate EXE in a+bi mode (ux3).

## 2. What was built (src/x_eqx.c, new; hooks in equation.c, cas_cmd.c, cas.h, cas_tools.c)

The Equation app's Type list goes on below Casio's Simultaneous / Polynomial / Solver with four CG100+ entries
(extras only; with the + toggle off the list is Casio's three rows, pixel for pixel):

    Trig Solve                 (picture: sin x=a)
    Simultaneous (Curves)      (y=ax / xy=b)
    Circle                     (a circle)   -> popup: Through 3 Points / From its Equation
    Numerical Methods          (x=g(x))     -> popup: Sign Change / Newton-Raphson / Fixed-Point Iteration / Trapezium Rule

The list scrolls three rows at a time with the Solver's scroll bar; the second tab reads "Setup" on an extra.
Each entry opens a **Setup** tab in the Formula Solver's look: blue title, one row per field ("Eq:", "From=", "x₁=" ...),
black lit row with the pencil, an Execute row, Setup / Result tabs. UP/DOWN move, EXE/OK/RIGHT edit what is there,
a typing key starts a new value, DEL/AC empties a field, EXE on Execute or NEXTTAB solves, BACK goes back to the
Type list (fields are kept while CG100+ runs). SETTINGS works on the Setup (to change Degree/Radian).
**TOOLS > Input Descriptions** on every Setup: Distribution's panel (five lines, UP/DOWN, OK), one or two plain lines a
field. **Result** tab: labelled rows, FORMAT toggles exact/decimal, UP/DOWN scroll, TOOLS > Show Working (ux4's viewer,
title "Working: <form>", first row = what was given), BACK to the Setup.

The maths is the Calculate commands' own (the setup builds trigsolve(...), simult(...), circle3(...), circle(...),
signchange(...), newton(...), fixedpt(...), trap(...) and runs cas_line), so the answers, ux3's rejected roots and ux4's
Working are the same as in Calculate. New: `cas_keep_ans` (Calculate's Ans is not changed by the Equation app),
`cas_last` (the answer as a tree, for the labelled rows), `cas_to_decimal` (FORMAT). Error reasons that name a
command's arguments are replaced by "Check each field"; an empty field gives "Missing Value / Fill in Eq:".

| Entry | Fields (empty = default) | Result rows |
|---|---|---|
| Trig Solve | Eq: (in x or θ), From= (0), To= (360° / 2π / 400 by the angle unit; the unit is written at the right) | "Every root in 0≤x≤360°:" then x=30°, x=90° ... (θ= when θ is used); roots rejected where the equation is undefined in blue with the reason ("Rejected: x = 0, 360" / "A denominator is 0 there: sin(x)=0"); "No Solution" |
| Simultaneous (Curves) | Eq1:, Eq2:, Eq3: (empty: two letters) | "Solution 1", x=−4, y=−3, "Solution 2" ... (x before y, exact surds; FORMAT decimals) |
| Circle > Through 3 Points | x₁ y₁ x₂ y₂ x₃ y₃ | Centre=(3, −2), Radius=5, (x−3)²+(y+2)²=25, x²−6x+4y+y²−12=0; on a line: "Math ERROR / The points are on a line" |
| Circle > From its Equation | Eq: (x and Y; x from the x key is read as X) | Centre=, Radius= (2√2 ↔ 2.828427125), (x−1)²+y²=8 |
| Sign Change | f(x)=, a=, b= | f(2)=−1, f(3)=16, "Sign change and f continuous: a root lies in 2<x<3" (or "Same sign: no root shown", or not continuous) |
| Newton-Raphson | f(x)=, x₁=, Steps= (4; 1 to 20) | x₁=2, x₂=2.1, x₃=2.094568121 ... |
| Fixed-Point Iteration | g(x)=, x₁=, Steps= (4) | x₁ ... x₅, then "|g'|<1 there: it converges" |
| Trapezium Rule | f(x)=, a=, b=, Strips= (4; 1 to 50) | Estimate=0.34375, "Curve convex (f''>0): an overestimate" |

Also changed: Newton-Raphson's Working (cas_tools.c, also seen from newton( in Calculate) now writes each step as a
mark scheme does, "x₂ = 2 − (−1)/10 = 2.1" with the fraction in 2D, after "Each step: new x = x − f(x)/f'(x)"
(was the single line "x(n+1) = x(n) - f(x(n))/f'(x(n))").

## How to reach each, key by key (simulator key names)

Equation app (HOME, Equation). From the Type list (Simultaneous lit):
- **Trig Solve**: DOWN DOWN DOWN EXE. CRITIQUE-1 task 1 in Degree: `SIN 2 XTT RPAR DIV SIN XTT RPAR PLUS COS 2 XTT RPAR DIV COS XTT RPAR SHIFT LPAR 3 EXE NEXTTAB` → x=104.4775122°, x=255.5224878°, Rejected: x = 0, 360 (A denominator is 0 there: sin(x)=0). TOOLS EXE: Working. sin 2x = cos x: `SIN 2 XTT RPAR SHIFT LPAR COS XTT RPAR EXE NEXTTAB` → 30°, 90°, 150°, 270°. Radian: sin x = ½ → π/6, 5π/6, FORMAT → 0.5235987756, 2.617993878. θ: `COS SHIFT 2 RPAR SHIFT LPAR MINUS 1 FRAC 2 EXE MINUS 1 8 0 EXE 1 8 0 EXE NEXTTAB` → θ=−120°, 120°.
- **Simultaneous (Curves)**: DOWN×4 EXE; `ALPHA MINUS SHIFT LPAR XTT PLUS 1 EXE XTT SQUARE PLUS ALPHA MINUS SQUARE SHIFT LPAR 2 5 EXE NEXTTAB` (Y=x+1, x²+Y²=25) → (−4, −3) and (3, 4).
- **Circle**: DOWN×5 EXE, then EXE (Through 3 Points): `6 EXE 2 EXE MINUS 1 EXE 1 EXE 0 EXE MINUS 6 EXE NEXTTAB` (Sayer's circle3 photo) → Centre=(3, −2), Radius=5. Or DOWN EXE (From its Equation): `XTT SQUARE PLUS ALPHA MINUS SQUARE MINUS 6 XTT PLUS 4 ALPHA MINUS MINUS 1 2 SHIFT LPAR 0 EXE NEXTTAB`.
- **Numerical Methods**: DOWN×6 EXE (= UP UP EXE from the top), then 1 Sign Change / 2 Newton-Raphson / 3 Fixed-Point Iteration / 4 Trapezium Rule. x³−2x−5: `XTT POW 3 RIGHT MINUS 2 XTT MINUS 5 EXE`, then 2 EXE 3 EXE NEXTTAB (sign change), or 2 EXE NEXTTAB (Newton). Fixed point g = (2x+5)^(1/3): `LPAR 2 XTT PLUS 5 RPAR POW 1 DIV 3 RIGHT EXE 2 EXE NEXTTAB`. Trapezium x², 0 to 1: `XTT SQUARE EXE 0 EXE 1 EXE NEXTTAB`.
- On any Setup: TOOLS EXE = Input Descriptions. On any Result: FORMAT, TOOLS EXE = Show Working, BACK.

## 3. Tests
- New suite **tests/tpl1test.py: 141 of 141** (in baseline.txt): 48 frames against tpl1test_frames.txt (each looked at, as
  contact sheets; PNGs in tests/tpl1_frames/), the text drawn on 18 of them (SIM_TEXTLOG: labels, rejected roots and
  their reason, descriptions, errors), "no [ ] { } or command name" on all 48, and 12 behaviours (FORMAT twice is back,
  BACK keeps the Setup, fields kept, DEL, Execute = NEXTTAB, UP wraps to the last extra, To follows the angle unit,
  extras off: Casio's three types and wrap, no scroll bar).
- tests/run.sh: **ALL AT BASELINE** (27 suites incl. tpl1test; no number lowered). tooltest 340/340, costtest 470 keys
  0 slower.
- formtest 402/402 and fbtest 130/130 after re-saving **12 frame hashes** (formtest 10: the Formula Solver lists, fbtest 2:
  menu_entry, home_back). They changed only because the Type list behind those popups gained entries (its scroll bar
  shows through the dimmed background). Proof: with the new entries forced off (a temporary TPL1_OFF switch in
  ntypes(), removed again) both suites passed 402/402 and 130/130 against the old hashes.
- Calculator build `./build.sh cgos`: no errors, no new warnings (popup.c's unused blit as before). **CGOS.g3a 1,092,476 (ux4's figure for main) →
  1,112,116 B** (+19,640; zstd -19: 670,453 B). titletest checks no star in a printf format.

## NOT VERIFIED
- Nothing on the real calculator or in the emulator (brief: no calculator). The new screens are CG100+'s own, so there is
  no real-OS frame to compare; the look copies the Formula Solver / Solver / Distribution panel code.
- The text pictures for the four new Type rows (sin x=a, y=ax / xy=b, the circle, x=g(x)) are drawn as text, not cut
  from an OS image; Sayer should judge them next to Casio's three icons.
- Speed on the calculator (each Execute runs one CAS command, as in Calculate).
- Installer caps: raw 1,112,116 B; the installer's own packed size / 10 MB tar.xz were not rebuilt (refresh-installer.sh
  runs after merge).
- costtest has no sequence for the new entries yet (README: a new menu gets one); its baseline was not rewritten.
- Simultaneous (Curves) answers keep the letters as typed (x from the x key, Y from ALPHA); x and X typed together are two
  letters.

## Left / next
- The next batches are ready as briefs: ~/dev/cg100/brief-homes2.md (Calculate Vector tab > Lines & Planes, Matrix with
  letters, Equation > Polynomial > TOOLS: divide / factor theorem / root patterns), brief-homes3.md (Equation >
  Differential Equation + Form a DE; Distribution: Discrete table, Continuous pdf, least n, r-th success),
  brief-homes4.md (Calculate > TOOLS: Integration Methods, Expansions, R Form, Show That; Graph&Table, Statistics,
  Recursion leftovers). Queued as "homes2 high", "homes3 high", "homes4 high" before plan02 in chain-queue.txt.
- The form engine sits in x_eqx.c; homes4 is told it may move it out for Calculate's TOOLS forms.
- Trig Solve's Working still has the CAS's "In one function: (…)=0" line for a single-function equation (ux4's rule says no
  "=0" forms; it is cas_trig.c's line).
- Sign change works out f(a), f(b) to 10 figures; a mark scheme writes 3-4 (FORMAT does not shorten them).
