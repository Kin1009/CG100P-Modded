# REPORT-homes3: Differential Equations inside Equation, Discrete / Continuous inside Distribution

Branch homes3 (from main 86d8965), worktree ~/dev/cg100-addins-homes3. Worked alone. No calculator, USB or main touched.
Pattern: tpl1's form engine (src/x_eqx.c): Setup of labelled fields, TOOLS > Input Descriptions, Execute builds the
Calculate command and runs cas_line (cas_keep_ans), labelled Result rows, FORMAT, TOOLS > Show Working (ux4's rule).
Everything is behind the + toggle (os_extras); with it off the Type list, the Select list and the TOOLS menus are Casio's.

## What was built

**Equation > Differential Equation** (a fifth extra on the Type list, after Numerical Methods; picture dy/dx=f; the list
scrolls as tpl1's). EXE opens a popup: First Order / Second Order / Two Equations.

| Entry | Fields (empty = default) | Command built | Result |
|---|---|---|---|
| First Order | dy/dx= (in x and Y), "Starts at (empty: general)": x=, y= (both or neither) | dsolve(f[,x,y]) | y=..., then the method in blue: "Separate the variables" / "Linear: the integrating factor is" + IF / "Integrate both sides"; "A: any constant" when general; an implicit answer on two rows |
| Second Order | heading ay''+by'+cy=f(x); a=, b=, c=, f(x)= (empty 0), "When x=0 (empty: general)": y=, y'= (both or neither) | dsolve2(a,b,c,f[,y,y']), dsolvec(...,Y=,D=) when a, b, c have letters | y=..., "Auxiliary equation:" m²-3m+2=0 (also the Working's first line), "A, B: any constants" |
| Two Equations | dx/dT=, dy/dT= (each like 2x+3Y), "When T=0 (empty: general)": x=, y= | the numbers in front of x and Y found by differentiating, then dsolvesys(p,q,r,s[,x,y]) | x=..., y=... |

**TOOLS > Form a DE** on any of the three Setups (Input Descriptions, Form a DE): Proportional / Tank / Forces F=ma /
Linked Rates, each a small form in words:
- Proportional: Amount: (a letter, e.g. N), Rate: Proportional / Inversely proportional (a list), To: (e.g. N),
  Amount is Increasing / Decreasing, "To find K (empty: leave K)": Amount=, Rate= -> deprop(N, to, ±1/±2[, N=amount, rate]).
- Tank: Volume at start=, Flow in=, Flow out=, Salt in= -> detank(...).
- Forces F=ma: Mass=, Forces: (added, against the motion minus; V velocity, x distance), Write as dV/dT / V dV/dx /
  d²x/dT² / d(V²)/dx -> deforce(...).
- Linked Rates: Formula: (V=πH²), Rate known for: (V), Its rate= (5), When: (optional, H=3) -> derates(...).
Result: the DE (dN/dT=-N/20), blue "To solve it: TOOLS, Solve It". **Result TOOLS > Solve It** opens First Order filled in,
in the DE's own letters: "dN/dT=" (the equation, in the small font when it has a fraction), "T=", "N=" (dV/dx=, x=, V= for
V dV/dx). Its answer is in those letters (N=200/e^(T/20)); the Working starts "Solve with Y for N, x for T" (as Calculate's
dsolve(Ans)). A K left as a letter is kept (N=Ae^(KT), "A, K: any constants"; Calculate's dsolve(Ans) refuses that one).
d²x/dT² says "Second order: use Second Order"; a Linked Rates value (H=3) gives a number, so no Solve It.
Calculate's "To solve it: dsolve(Ans)" Working line is dropped here (a command name).

**Distribution** (Select list, after Casio's eight; Distribution's own tabs and status bar):
- Discrete (Table): a two-column editor, x | P(X=x) (UP/DOWN rows, LEFT/RIGHT columns, EXE edits the cell and moves on,
  a typing key starts a value, DEL/AC empties a cell and a row with both cells empty goes, up to 20 rows, Execute row).
  TOOLS: Input Descriptions, Fill From Lists (x from one List, P from another). -> dtable((x...),(p...)).
  Result: E(X)=, Var(X)=, SD= (and k= first when P has a letter). Working: x=(1, 2, 3), P=(...), then E(X)=Σxp, ...
- Continuous pdf: f(x)=, From=, To= -> cpdf(f,a,b). Result: k=, E(X)=, Var(X)=, SD=, median=.
- Binomial and Geometric > TOOLS, after ux6's Hypothesis Test: **Least n** (p=, Target=; p filled in from the Setup's p)
  -> leastn: "P(at least one)>0.95 when" n=29; **r-th Success** (r=, n=, p=) -> rth: "3rd success on trial 10:" P=.
FORMAT on every Result (a DE keeps e and decimalises its numbers: 0.5x-2e^x+1.25e^(2x)+0.75; the auxiliary equation stays
exact). cas_show.c: a flag (cas_show_fsign, set only for the DE screens) so a negative decimal factor signs its term
(-2e^x, not +-2e^x).

## Key by key (simulator key names; Y is ALPHA MINUS, K ALPHA LPAR, N ALPHA 8, V ALPHA 2, H ALPHA SIN)

Equation app, Type list (Simultaneous lit): **UP EXE** = Differential Equation popup.
- First Order: UP EXE EXE, `XTT ALPHA MINUS EXE 0 EXE 2 EXE NEXTTAB` -> y=2e^(x²/2), Separate the variables. TOOLS EXE:
  Working. General: `XTT ALPHA MINUS EXE NEXTTAB` -> y=Ae^(x²/2). Linear: `XTT PLUS ALPHA MINUS EXE NEXTTAB` -> y=-x+Ce^x-1,
  integrating factor 1/e^x.
- Second Order: UP EXE DOWN EXE, `1 EXE MINUS 3 EXE 2 EXE NEXTTAB` -> y=Ae^x+Be^(2x), m²-3m+2=0. With
  `XTT EXE 0 EXE 1 EXE` before NEXTTAB (f=x, y(0)=0, y'(0)=1) -> y=x/2+5e^(2x)/4-2e^x+3/4; FORMAT. Letters:
  `1 EXE 0 EXE ALPHA LPAR EXE NEXTTAB` -> y=Acos(Nx)+Bsin(Nx), N=√K.
- Two Equations: UP EXE DOWN DOWN EXE, `XTT PLUS 2 ALPHA MINUS EXE 3 XTT PLUS 2 ALPHA MINUS EXE NEXTTAB` ->
  x=Ae^(4T)+B/e^T, y=3Ae^(4T)/2-B/e^T; with `1 EXE 0 EXE` before NEXTTAB -> x=3/(5e^T)+2e^(4T)/5, y=3e^(4T)/5-3/(5e^T).
- Form a DE: on a DE Setup, TOOLS DOWN EXE, then:
  - Proportional EXE, `ALPHA 8 EXE DOWN ALPHA 8 EXE EXE DOWN EXE DOWN 1 0 0 EXE 5 EXE NEXTTAB` -> dN/dT=-N/20.
    TOOLS DOWN EXE (Solve It) -> First Order filled in; `DOWN 0 EXE 2 0 0 EXE NEXTTAB` -> N=200/e^(T/20).
  - Tank DOWN EXE, `1 0 0 EXE 3 EXE 2 EXE 6 EXE NEXTTAB` -> dx/dT=6-2x/(T+100); Solve It, `DOWN 0 EXE 0 EXE NEXTTAB`.
  - Forces DOWN DOWN EXE, `2 EXE 1 0 MINUS 2 ALPHA 2 EXE NEXTTAB` -> dV/dT=-V+5; Write as V dV/dx: `EXE DOWN EXE`.
  - Linked Rates DOWN DOWN DOWN EXE, `ALPHA 2 SHIFT LPAR SHIFT 7 ALPHA SIN SQUARE EXE ALPHA 2 EXE 5 EXE NEXTTAB` -> dH/dT=5/(2πH).
Distribution, Select (Binomial lit): **UP UP EXE** = Discrete (Table), **UP EXE** = Continuous pdf.
- Discrete: `1 EXE 0 DOT 2 EXE 2 EXE 0 DOT 5 EXE 3 EXE 0 DOT 3 EXE NEXTTAB` -> E(X)=21/10, Var(X)=49/100, SD=7/10.
- Continuous: `ALPHA LPAR XTT SQUARE EXE 0 EXE 3 EXE NEXTTAB` -> k=1/9, E(X)=9/4, Var(X)=27/80, SD=3√15/20.
- Binomial EXE TOOLS: 4 Least n, 5 r-th Success (Geometric DOWN DOWN DOWN EXE TOOLS: 3, 4). Least n
  `0 DOT 1 EXE 0 DOT 9 5 EXE NEXTTAB` -> n=29. r-th `3 EXE 1 0 EXE 0 DOT 2 EXE NEXTTAB` -> P=589824/9765625.

## Tests
- New **tests/homes3test.py: 335 of 335** (in baseline.txt): 97 frames against homes3test_frames.txt (each looked at, as
  contact sheets; PNGs in tests/homes3_frames/), the text drawn on 58 of them (labels, hints, method lines, errors:
  "Fill in both x and y, or neither", "Each must be like 2x+3Y", "Amount: one letter, e.g. N", "Fill in row 1"), "no [ ] { }
  or command name" on all 97, and 16 behaviours (FORMAT changes and twice is back, BACK keeps the Setup, fields kept,
  Execute = NEXTTAB, BACK from Form a DE, Solve It then BACK, the formed equation's letters, the table's DEL takes an empty
  row out, extras off: Distribution UP is F, no Least n in Binomial / Geometric TOOLS, Equation UP is Solver).
- **tests/run.sh: ALL AT BASELINE** (33 suites incl. homes3test; no number lowered). formtest 486/486, fbtest 130/130,
  tooltest 340/340, odetest 35/35, costtest 517 keys 0 slower.
- Frames re-saved only where a list gained entries (prove: with a temporary switch hiding Differential Equation, the two
  Distribution types and the two TOOLS items, every suite passed against the OLD hashes: run.sh at baseline with tpl1test's
  original file 141/141, formtest 486/486, fbtest 130/130; the switch was removed again):
  tpl1test 4 (Type list Trig Solve lit / Numerical Methods lit: the scroll bar; Circle and Numerical Methods popups: the
  list behind), formtest 10 and fbtest 2 (the Formula Solver lists over the Type list, as tpl1 found), ux6test 1
  (dist-tools: Binomial's TOOLS menu has Least n and r-th Success after Hypothesis Test). tpl1test's "UP from
  Simultaneous wraps to the last extra" now expects DOWN x4 (Differential Equation is last).
- Calculator build `./build.sh cgos`: no errors; only the warnings main has (statmath.h unused functions, popup.c blit).
  **CGOS.g3a 1,208,124 B (homes2's figure for main) -> 1,224,580 B** (+16,456; zstd -19: 728,616 B).

## NOT VERIFIED
- Nothing on the real calculator or the emulator (brief: no calculator). The screens are CG100+'s own; the look copies the
  Formula Solver / tpl1 forms and Distribution's lists. The pictures (dy/dx=f, a little x/P table, a hump) are drawn, not
  OS images: Sayer should judge them next to Casio's icons.
- Fill From Lists with lists stored (the simulator's tests have no lists; only "No List Stored" is tested).
- Second Order with only y(0) (or only y'(0)) is refused ("both or neither"): the CAS's dsolvec fails with one condition.
  With letters in a, b, c, f(x) must be a constant (CAS limit). Conditions are at x=0 only.
- The Working viewer opened from Distribution shows Calculate's status bar (working_view is calc.c's).
- In the Discrete Working, E(X)=Σxp shows Σ as a box in the small font (the CAS's own line; Calculate's dtable too).
  Two Equations' Working (the CAS's) writes its auxiliary equation in M; Second Order's own line uses m.
- A long answer is cut at the right edge (Second Order FORMAT: "...+0.75" goes off; UP/DOWN scroll rows, not across).
- Speed on the calculator (each Execute is one CAS command, as in Calculate). costtest has no sequence for the new entries.
- Installer caps: not rebuilt (refresh-installer.sh after merge).
