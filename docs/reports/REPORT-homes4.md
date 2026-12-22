# REPORT-homes4: A-level setups inside Calculate, Recursion, Statistics and Graph&Table

Branch homes4 (from main d785275), worktree ~/dev/cg100-addins-homes4. Worked alone. No calculator, USB or main touched.
Pattern: tpl1's form engine (src/x_eqx.c): Setup of labelled fields, TOOLS > Input Descriptions, Execute builds the
Calculate command and runs cas_line (cas_keep_ans), labelled Result rows, FORMAT, TOOLS > Show Working (ux4's rule).
Everything is behind the + toggle (os_extras); with it off every menu touched here is Casio's (tested).
Items 1 and 2 of the brief are both built, so no homes5 was queued.

The forms stay in x_eqx.c (22 new entries in its form table). Moving the engine to its own file was considered and
not done: run_cmd, the rows and the Working are one static block shared by all 50 forms, and splitting it would have
touched every earlier form for no change on screen. Entry points are new functions in x_eqx.h.

## What was built

**Calculate > TOOLS** (extras only): after Show Working come Integration Methods, Expansions, R Form, Show That, then
CG100+ Help (the list scrolls; 10 rows). In Complex Mode a+bi a Complex Series row comes before CG100+ Help.

| Entry | Fields (empty = default) | Result rows |
|---|---|---|
| Integration Methods > By Substitution | f(x)=, u= (in x), "Limits (empty: none)" From=, To= (both or neither) | Integral=(x²+1)⁴/4+c, or Integral=547/30 (FORMAT 18.23333333) |
| > By Parts | f(x)=, u= (empty: chosen for you), limits | Integral=x²ln(x)/2-x²/4+c (label above when wide); Integral=π |
| > Match a Form | f(x)=, From=, To=, Form: (e.g. K ln A; empty: the exact value) | Integral=ln(4/3), or K=1, A=4/3 (letters as typed) |
| > Mean Value / RMS Value | f(x)=, From=, To=, Show it is= (optional) | Mean value=3, "Equal to the answer given: 3" / "NOT the answer given: 4"; RMS value=√2/2 |
| Expansions > Binomial | a=, b=, n=, Terms= (4; 1 to 12) | (2+3x)⁵= then 32+240x+720x²+1080x³+... in rising powers, wrapped a few terms a row; n=-1/2: also "Valid for \|x\|<1/2"; FORMAT: 1-x+1.5x²-2.5x³ |
| > One Term | f(x)= (a bracket to a power), Power of x= | Term=240x², Coefficient=240 |
| > Maclaurin | f(x)=, Up to power= (3; 1 to 12) | sin(3x)=3x-9x³/2+... |
| > From Known Results | f(x)=, Up to power= (3; 1 to 8), Estimate at x= (optional) | ln(1+2x)= 2x-2x²+8x³/3+..., Valid for x>-1/2 and x≤1/2; √(1+x) ..., Estimate=2019901/2000000 |
| R Form | heading a sin x+b cos x, a=, b=, Form: R sin(x+α) / R sin(x-α) / R cos(x+α) / R cos(x-α) | 5sin(x+tan⁻¹(4/3)), R=5, α=tan⁻¹(4/3), (FORMAT) Max at x=..., Min at x=...; Degree: α=53.13010235° |
| Show That > Show That | Start:, Target: | Shown / Equal, Not Shown / Not Equal / Cannot Reach Form, then each step (its name in blue, the line) |
| > Identity Check | Left side:, Right side: | Identity + "The two sides agree for every x" / Not an identity + where they differ |
| Complex Series (a+bi) > Geometric | Term= (in K and x), From k= (0), To k= (empty: for ever) | Sum=(4-2cos x)/(5-4cos x) |
| > With nCr | Term= (what each nCk multiplies), n= | Sum=cos(nx/2)(2cos(x/2))ⁿ |

**OK on any of these Results puts the answer in the Calculate line** (exact, or the decimal when FORMAT shows it) and
goes back to Calculate; EXE then keeps it in the history. The Result's last row says so in blue ("OK: put it in the
Calculate line"). A word answer (Shown, Identity) and a list of letters (K=1, A=4/3) have nothing to paste.

**Recursion > TOOLS** (the formula list; after Delete): Series Sum (Term= in R, From r= (1), To r= -> Sum=n(n+1)(2n+1)/6,
Sum=385) and Induction (Term=, Sum to n= -> Proved / Step Fails, then the steps: n=1: left side=1, right side=1, Assume
true for n=k ..., True for all n).

**Statistics > Calc (setup) > TOOLS**: Input Descriptions, Linearise a Model (Model: "Power, log y on log x" /
"Exponential, log y on x", x₁=, y₁=, x₂=, y₂= -> y=3x², y=2(3)ˣ; Working: "Power model: y = axⁿ, so log y = log a + n log x",
"A straight line, gradient n", n=..., a=...).

**Graph&Table**:
- Function tab, cursor on a y= row > TOOLS > Transformation (row 8): From: / To: picked from the y= functions
  (y1=x², y2=(x-2)²+3; From is the row the cursor was on, To the next) -> Translation, c=-2, d=3, "Translation by the
  vector (2, 3)"; Stretch (y), k=2 ...
- Graph tab > TOOLS > Graph Solve > Range (row 9): Graph: (the first graph that is on), From=, To= -> "For these x, the
  range is" -4≤f(x)≤5; Working: the ends, the stationary point, least and greatest.
- On a Param row > TOOLS > Cartesian / Area / dy/dx (rows 8, 9, 0): x=, y= filled from the row each time (editable);
  Area adds From T=, To T= -> y=2√x, Area=32/3, dy/dx=1/t.

**Also changed (shared with Calculate's typed commands)**
- rform's Working writes α, not θ (tan α=4/3, α=tan⁻¹(4/3)), as R sin(x+α) is written (cas_trig.c). worktest's t11
  golden updated to α, and worktest's code table learned α.
- linmodel's Working had "y=ax^n" / "y=ab^x" with carets: now 2D powers on two short lines (cas_tools.c).
- Results of the new forms show lists as (2, 3) not braces, and a negative decimal coefficient gives its term the sign
  (1-0.5x, not 1+-0.5x).

## How to reach each, key by key (simulator key names)

Calculate (Real, Radian). TI = `TOOLS DOWN DOWN DOWN DOWN DOWN EXE` (Integration Methods), TE = `TOOLS` + DOWN×6 + `EXE`
(Expansions), TR = `TOOLS UP UP UP EXE` (R Form), TS = `TOOLS UP UP EXE` (Show That).
- By Substitution: TI `EXE 2 XTT LPAR XTT SQUARE PLUS 1 RPAR POW 3 RIGHT EXE XTT SQUARE PLUS 1 EXE NEXTTAB` -> Integral=(x²+1)⁴/4+c.
  Definite: TI `EXE XTT LPAR 2 XTT PLUS 1 RPAR POW 4 RIGHT EXE 2 XTT PLUS 1 EXE 0 EXE 1 EXE NEXTTAB` -> 547/30; FORMAT; TOOLS EXE = Working; OK = into the line.
- By Parts: TI `DOWN EXE XTT SHIFT EXP XTT RPAR EXE NEXTTAB` (x ln x); definite `... XTT SIN XTT RPAR EXE DOWN 0 EXE SHIFT 7 EXE NEXTTAB` -> π.
- Match a Form: TI `DOWN DOWN EXE 1 FRAC XTT LPAR XTT PLUS 1 RPAR RIGHT EXE 1 EXE 2 EXE` then NEXTTAB (ln(4/3)) or
  `ALPHA LPAR SHIFT EXP ALPHA XTT RPAR EXE NEXTTAB` (K ln A -> K=1, A=4/3).
- Mean Value: TI `DOWN DOWN DOWN EXE XTT SQUARE EXE 0 EXE 3 EXE 3 EXE NEXTTAB`. RMS: TI `UP EXE SIN XTT RPAR EXE 0 EXE SHIFT 7 EXE NEXTTAB`.
- Binomial: TE `EXE 2 EXE 3 EXE 5 EXE NEXTTAB`; n=-1/2: TE `EXE 1 EXE 2 EXE MINUS 1 FRAC 2 EXE NEXTTAB`.
- One Term: TE `DOWN EXE LPAR 2 XTT PLUS 1 FRAC XTT RIGHT RPAR POW 6 RIGHT EXE 2 EXE NEXTTAB`.
- Maclaurin: TE `DOWN DOWN EXE SIN 3 XTT RPAR EXE NEXTTAB`. Known Results: TE `UP EXE SHIFT EXP 1 PLUS 2 XTT RPAR EXE NEXTTAB`;
  estimate: TE `UP EXE SQRT 1 PLUS XTT RIGHT EXE DOWN 0 DOT 0 2 EXE NEXTTAB`.
- R Form: TR `3 EXE 4 EXE NEXTTAB`; R cos(x-α): TR `3 EXE 4 EXE EXE DOWN DOWN DOWN EXE NEXTTAB`.
- Show That: TS `EXE FRAC SIN 2 XTT RPAR DOWN 1 PLUS COS 2 XTT RPAR RIGHT EXE TAN XTT RPAR EXE NEXTTAB` -> Shown.
  Identity Check: TS `DOWN EXE SIN XTT RPAR SQUARE PLUS COS XTT RPAR SQUARE EXE 1 EXE NEXTTAB`.
- Complex Series: `SETTINGS 2 2 BACK` (a+bi), then `TOOLS UP UP EXE`; Geometric `EXE LPAR 1 FRAC 2 RIGHT RPAR POW ALPHA LPAR RIGHT COS ALPHA LPAR XTT RPAR EXE NEXTTAB`;
  With nCr `DOWN EXE COS ALPHA LPAR XTT RPAR EXE ALPHA 8 EXE NEXTTAB`.
- Recursion (SIM_APP=recur): `TOOLS 2 ALPHA 6 SQUARE EXE DOWN ALPHA 8 EXE NEXTTAB` (Σr²); `TOOLS 3 ALPHA 6 SQUARE EXE ALPHA 8 LPAR ALPHA 8 PLUS 1 RPAR LPAR 2 ALPHA 8 PLUS 1 RPAR DIV 6 EXE NEXTTAB` (induction).
- Statistics (SIM_APP=stat): `NEXTTAB TOOLS 2 DOWN 1 EXE 3 EXE 2 EXE 1 2 EXE NEXTTAB` (power); `NEXTTAB TOOLS 2 EXE 2 DOWN 1 EXE 6 EXE 3 EXE 5 4 EXE NEXTTAB` (exponential).
- Graph&Table (SIM_APP=gt): `XTT SQUARE EXE LPAR XTT MINUS 2 RPAR SQUARE PLUS 3 EXE UP UP TOOLS 8 NEXTTAB` (Transformation);
  `XTT SQUARE MINUS 4 XTT EXE NEXTTAB OK TOOLS 2 9 DOWN 0 EXE 5 EXE NEXTTAB` (Range);
  Param row: `UP EXE EXE 3 BACK DOWN XTT SQUARE EXE 2 XTT EXE UP TOOLS` then 8 (Cartesian) / 9 `DOWN DOWN 0 EXE 2 EXE` (Area) / 0 (dy/dx), NEXTTAB.
- Every Setup: TOOLS EXE = Input Descriptions. Every Result: FORMAT, TOOLS EXE = Show Working, BACK = the Setup, HOME = HOME
  (from Recursion, Statistics and Graph&Table too: xq_home passes it back).

## Tests
- New suite **tests/homes4test.py: 364 of 364** (added to baseline.txt): 121 frames against homes4test_frames.txt (each
  looked at, as contact sheets; PNGs in tests/homes4_frames/), the text drawn on 48 of them (labels, descriptions, hints,
  errors), "no [ ] { } or command name" on all 121 (and no ^ outside the Working's 2D rows), and 22 behaviours (FORMAT
  twice is back, BACK keeps the Setup, fields kept, Execute = NEXTTAB, OK pastes and EXE keeps it, HOME from Calculate /
  Recursion / Graph&Table, Degree R Form, extras off: no new rows in any of the seven menus, Real mode: no Complex Series).
- **tests/run.sh: ALL AT BASELINE** after two expected changes (34 suites incl. homes4test; no number lowered):
  - ux2test help-tools-menu (Calculate TOOLS scrolled to CG100+ Help, extras on) changed only because the menu gained
    rows. Proof: with the new rows forced off (a temporary HOMES4_OFF filter in calc.c, removed again) ux2test passed
    134/134 against the old frame; the frame was then re-saved (ux2test.py help-tools-menu --update).
  - worktest t11 rform: θ -> α in the golden (the intended Working change above); 87/87.
- Outside run.sh: formtest 486/486, fbtest 130/130, tooltest 340/340, castest 3000/3000, inttest 84/84, rformtest 8/8,
  sertest 12/12, bintest 9/9, pftest 12/12, ineqtest 33/33, simulttest 12/12, trigtest 62/62, odetest 35/35.
- costtest: 517 keys, **3 slower**: Recursion TOOLS then DOWN / DOWN / UP in the Tools popup (74k -> 148-158k each;
  the TOOLS key itself 2.35M -> 2.43M). The popup now has 6 rows on a formula, one more than fit, so it scrolls and
  redraws its list. Baseline not rewritten.
- Calculator build `./build.sh cgos`: no errors; no warnings from the files touched (the statmath.h unused-function
  and popup.c blit warnings come from other files, as before). **CGOS.g3a 1,224,580 B (homes3's figure) -> 1,240,768 B** (+16,188).

## NOT VERIFIED
- Nothing on the real calculator or in the emulator (brief: no calculator). The new screens are CG100+'s own; their look
  copies the Formula Solver / tpl1 setups.
- The setups opened from Recursion, Statistics and Graph&Table draw Calculate/Equation's status bar (eq_blank), not that
  app's own (Graph&Table's has no √π icon); Sayer should judge.
- Speed on the calculator (each Execute runs one CAS command, as in Calculate).
- Installer caps: raw 1,240,768 B; the packed size / 10 MB tar.xz were not rebuilt (refresh-installer.sh runs after merge).
- A wide decimal series row can still be cut at the right edge (√(1+x) FORMAT: "+..." is clipped); exact rows wrap.
- R Form in Degree: α and Max/Min carry °, the main row 5sin(x+53.13010235) does not.
- Linearise a Model: two points only (the brief's "or the lists" and y=ae^kx are not there; the CAS has two models).
- Series Sum is not added to Formula Solver > Pure.
- "They differ at 0.37" (Show That / Identity) is the CAS's line: it does not say x=.

## Left / next
- costtest: a sequence for the new setups; consider re-baselining the 3 Recursion popup keys.
- Linearise a Model from two Lists (the Statistics list editor's columns), and y=ae^kx.
