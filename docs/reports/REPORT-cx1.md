# REPORT cx1: complex numbers, polar entry, angles, Pol/Rec and relations in Calculate

Branch cx1 (from main 3fe7b7e), 1 Dec 2026, about 80 minutes. FEATURES.md gap 3 and live bug 3: the Catalog typed these
commands and the evaluator said Syntax ERROR (evx_cplx and evx_logic were empty stubs).

## What is done

All new functions and operators are registered through ev_register* in the new file **cgos/src/fn_cplx.c**
(evx_cplx() and evx_logic()); eval.c only got hooks (listed below).

1. **Catalog > Complex Number** (all checked against the real OS):
   - Abs: the |z| template: |3+4i| = 5, |1+i| = sqrt(2) (exact).
   - Arg: in the angle unit, exact at multiples of 15 degrees: Arg(1+i) = (1/4)pi, Arg(-1) = pi, Degree 45, Gradian 50;
     range -pi < theta <= pi.
   - Conjg(1+i) = 1-i, ReP(1+2i) = 1, ImP(1+2i) = 2.
   - >r<theta and >a+bi: postfix, change only how this answer is shown: 1+sqrt(3)i >r<theta = 2<(1/3)pi,
     2<pi/3 >a+bi = 1+sqrt(3)i (OS, manual).
2. **Polar entry** (SHIFT 8): r<theta is an operator at priority 9 (between nCr and x / ÷), theta in the angle unit;
   r or theta complex gives **Invalid Polar Form** (new EV_POLAR). Complex Mode r<theta checked on 15 values against the OS:
   sqrt(-1) = 1<(1/2)pi, (1+i) = sqrt(2)<(1/4)pi, 3+4i = 5<0.927295218, 1-i = sqrt(2)<-(1/4)pi, -1-i = sqrt(2)<-(3/4)pi,
   -2 = 2<pi, 5 = 5, 2<(pi/3), 2<30 (Radian) = 2<-1.415926536, 0.5+0.5i = (sqrt(2)/2)<(1/4)pi (exact after a decimal: the OS
   does this), 1.5+2i = (5/2)<0.927295218, and in Degree: 1<90, sqrt(2)<-45, sqrt(2)<-135, 2<30.
   FRAC after the polar mark takes only what follows it (2<pi FRAC 3 is 2<(pi/3), as the OS).
3. **Complex arithmetic** (OS): a+bi parts are shown exactly where the OS does: (1+i)^8 = 16, sqrt(-3) = sqrt(3)i,
   sqrt(i) = sqrt(2)/2+sqrt(2)/2 i, e^(i pi) = -1, i^i = 0.2078795764, ln(-1) = pi i, (-8)^(1/3) = 1+sqrt(3)i in a+bi
   (-2 in Real), (-4)^0.5 = 2i, sqrt(0.5)+i = sqrt(2)/2+i (a root stays exact after a decimal), 0.5+0.5i stays decimal,
   (1+2i)÷(3-4i) = -0.2+0.4i (no fraction typed: decimal, as for real answers; with the fraction template -1/5+2/5 i).
   Real mode: sqrt(-3), ln(-1), log(-1), (-4)^0.5 and sin(i) are **Non-Real ERROR** (OS; sin(i) is Non-Real in a+bi too);
   a complex input still gives a complex answer (2<3 in Real: two-line a+bi answer, OS). The first error of a line now
   stands, as on the OS ((4-5)÷sqrt(-2) and ln(sqrt(-2)) were Math ERROR, now Non-Real ERROR).
   Complex values keep their parts as doubles (eval.h says im is never exact); the exact forms are found again from the
   doubles (cx_exact: a fraction to 1/10000, +-sqrt of one, or a multiple of pi/12, to 1e-11).
4. **Catalog > Angle/Coord/Sexa**: the degree / radian / gradian marks as postfix operators (90 degrees in Radian =
   (1/2)pi, 30 degrees = (1/6)pi, (pi/2)r in Degree = 90, 100g = 90), Pol(1,1) = {sqrt(2), (1/4)pi} and
   Rec(2, pi/4) = {sqrt(2), sqrt(2)} as lists (lst1 is merged: they are real lists, ListAns), >DMS (2.5>DMS = 2°30'00").
   The sexagesimal entry mark (1°15° = 1.25) already worked.
5. **evx_logic**: = != < > <= >= at priority 13 (1 or 0), And at 14, Or and Xor at 15, Not( (OS: 3=3 is 1, 2=3 is 0,
   x^2-5x+6=0 is 0, 1 And 0 = 0, 1 Or 0 = 1, 1 Xor 1 = 0, Not(0) = 1, 1+1=2 And 3=3 = 1). SolveN / Solve / the CAS commands
   still read = and the inequality signs themselves: fntest 1852, ineqtest 33, cqtest 367, tooltest 340 unchanged.

## How to reach each thing (keys, UK simulator)

- i: SHIFT 9. Polar mark: SHIFT 8. Complex Mode: SETTINGS 2 then 1 Real / 2 a+bi / 3 r<theta. Angle: SETTINGS 1.
- Catalog > Complex Number: CATALOG 7, then 1 Abs (|z|), 2 Arg, 3 Conjg, 4 >r<theta, 5 >a+bi, 6 ReP, 7 ImP.
  (The US emulator lists ReP, ImP at 4, 5 and the conversions at 6, 7; the UK scrape and the simulator have the order above.)
- Catalog > Angle/Coord/Sexa: CATALOG XTT (badge A), then 1 degrees, 2 radians, 3 gradians, 4 Pol(, 5 Rec( (they type
  "Pol(,)": RIGHT moves over the comma), 6 the sexagesimal mark, 7 >DMS.
- =: SHIFT LPAR. And / Or / Xor / Not(: CATALOG SQUARE (All), then XTT 8 (A list, And), ALPHA 9 1 (Or), ALPHA PLUS FRAC
  (Xor), ALPHA 8 0 (Not()). != < > <= >=: CATALOG > All > Symbol.

## Tests

- New **tests/cplxtest.py** (in baseline.txt, run by run.sh): 2576 checks. (a) 106 fixed cases (OS answers and the
  manual's examples, result text where the form matters, errors), 1998 random complex expressions against Python's cmath
  in Real, a+bi and r<theta and Radian/Degree/Gradian (principal values; Real mode's Non-Real rule), 150 random
  relations/logic, 150 angle marks, 120 Pol/Rec against cmath.polar/rect; with N=1500, seeds 2, 4 and 8 pass all 8078
  checks and seed 7 fails only the pre-existing overflow 5/(e^(e^8)) (below). (b) **52 real-OS frames** in tests/cplx_ref/ (index.json: frame, what, keys, allowed
  pixels), taken on the emulator 1 Dec 2026, every pixel but the cursor: 48 are exact, 4 have an allowance (listed below).
- Suites (run.sh): ALL AT BASELINE. Raised: calctest 1830 -> 1858 and simtest 265 -> 267 (real-OS frames that now match
  because of the fraction-bar fix below), cplxtest new 2576. evaltest 20067, fntest 1852, mattest 3366, listtest 632
  unchanged.
- Golden suites keep their counts: tooltest 340/340, formtest 402/402 (alone; 255/255 engine), fbtest 130/130,
  castest 3000, inttest 84, trigtest 48, ineqtest 33, simulttest 12, odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8.
- costtest: 430 keys, 0 slower.
- **CGOS.g3a: 1,026,936 B before, 1,036,544 B after** (+9,608). Build has no " error".

### Test files changed (not mine), each checked
- evaltest.py line 28: log(~1) expected ERR3 (was ERR2): the OS gives Non-Real ERROR (frame cplx_ref/f3.png).
- ux2test.py line 99: "x^2-5x+6=0 EXE (vanilla) is the error it was" replaced: the OS gives 0, not an error (cplx_ref/f1.png).
- Goldens redrawn for the fraction-bar fix after looking at each old/new pair: tok_frames/integrate-answer.png,
  seriesx-answer.png; ux2_frames/eq-solve-trig.png, eq-solve-circle.png; catalog_frames/cg100-algebra-integral.png,
  cg100-algebra-series.png; 9 lines each of fbtest_screens.txt and formtest_screens.txt. In every one the only change is
  that text beside a fraction whose numerator has a root or a power ("X=", "=42.435", "+C", "x-") now sits on the
  fraction bar, and such lines are a few rows taller.

## Lines added to shared files

eval.h
- 26: EV_POLAR (appended to the error enum).

eval.c (each line marked CX1)
- 35-40: declarations of fn_cplx.c's cx_pow, cx_ln, cx_abs, cx_exact, cx_form.
- 253 (v_div), 328 (v_pow), 733 (built-in functions): if(err) return: the first error of a line stands.
- 336 (v_pow): complex base or exponent, or a negative base with a fractional exponent in a complex mode -> cx_pow.
- 737-740 (built-in functions): trig / hyperbolic of a complex value Non-Real; |z| -> cx_abs; ln / log of a complex (or of
  a negative in a complex mode) -> cx_ln; ln / log of a negative real Non-Real (was Math ERROR).
- 837 (postfix): '!' followed by '=' is the relation, not a factorial.
- 902 (implied): And, Or, Xor end an implied product.
- 912-918 store_ahead() and 925 (infix_level): a ">" followed by a store target to the end of the line is the store.
- 1118 (ev_message): "Invalid Polar Form".
- 1137, 1162 (ev_line): cx_form reset per line; >DMS shows the sexagesimal form.
- 1188-1190, 1205 (polar()): r and theta exact after a decimal too (OS).
- 1208-1218 cx_part() and 1230-1238 (show()): >a+bi / >r<theta override the Complex Mode for one answer; a+bi parts in
  their exact form.

math2d.c
- 721 (frac_geom): g.up = AXIS + inner_up(au): a fraction with a taller numerator keeps its bar on the text's axis.
  This changed an existing line. It is the OS's rule (frame n14 sqrt(2)/2+sqrt(2)/2 i, and 28 calctest + 2 simtest
  real frames that failed before now match; no real frame got worse).
- 1244: the polar mark's ASCII is now "`ang" (it was "<", the same as "less than"; calc.c's solvable_line also read it
  as a relation). Changed an existing entry.
- 1247: ASCII for the degree / radian / gradian marks (9C, AC, BC were all "?").
- 1427-1428 (chain_stop): the polar mark ends the run FRAC takes.

sim/sim.c
- 336: "@polar" for sim --eval (Complex Mode r<theta).

## NOT VERIFIED (no OS frame)

- != < > <= >= typed from Catalog > Symbol (only = was checked on the OS; the values are tested against Python).
- A relation with a complex side (i<1 gives Non-Real ERROR here).
- cos, tan, the hyperbolic functions and the inverse trig functions of a complex value (Non-Real here, as sin(i) is on the OS).
- >r<theta of a positive real (shown "5<0" here), >DMS of a complex value (ignored here).
- Gradian results of Arg / Pol / polar mode (values tested; no frame).
- The FORMAT menu (mixed fraction, sexagesimal, ENG) on a complex answer: ev_show's modes 3-6 use the real part only.
- Complex answers in Fix / Sci display modes.

## Known differences and what is left

1. **calc.c (not mine)**: on the OS, the polar mark typed first on an empty line puts Ans in front (Ans<3); CG100+ gives
   Syntax ERROR. Fix: add 0x7F54 to calc.c's automatic-Ans operator list (around line 797).
2. A top-level root with a flat fraction in a polar answer (sqrt(2)<(1/4)pi, sqrt(2)<-(3/4)pi) is drawn 1 row higher than
   the OS (frames n21, n23, n37: allowances 374 to 436 px; the line's own layout is identical). The line is placed by
   calc.c / m2_ink_up; not found in time.
3. An i in an exponent (e^(i pi), i^i) is drawn as the plain small i; the OS draws a small bold italic i (the small font
   has no 7F page; math2d.c line 198). Frames n15, n16: allowances 59 and 27 px.
4. The small-font ÷ in an exponent ((1÷3)) is 1-2 px off (seen while probing; not in the test).
5. ASCII ambiguities (m2_to_ascii writes the same text for two things): "!=" is "not equal" (as the CAS reads it), so a
   factorial followed by = ("3! = 4") reads as 3 != 4; and ">" before a lone variable, List, Mat, Vct or Dim( at the end
   of the line is the store, so "B > A" as a relation reads as B -> A. The real fix is distinct ASCII for the relation
   characters in math2d.c plus cas.c reading them.
6. Pre-existing: 5/(e^(e^8)) is 0 instead of Math ERROR (an overflow to infinity is divided away).
7. In a history of several lines, CG100+ scrolls 1 to 3 rows differently from the OS (calc.c); the test frames are
   single lines for that reason.
8. Base-N's lowercase and / or / xor / xnor / Not( / Neg( (Logic Operation menu) are not handled (no Base-N app yet).
