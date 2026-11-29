# C4: Distribution commands in the evaluator

## Done and exact
- All 23 commands of Catalog > Distribution, plus NormPD (All), with scalar values: Normal, t, chi-squared, F,
  Binomial, Poisson, Geometric, Hypergeometric; PD, CD and Inv. Also P( Q( R( and t( (All).
  Code: `cgos/src/fn_dist.c`. Maths: distmath.h.
- All the manual's examples, and random cases against SciPy to 10 significant digits (fndist_ref.txt; the TR has
  no SciPy, so this run used the stored values).
- Argument counts, ranges and errors **measured on the real OS 02.20 in Calculate**:
  - NormPD and NormCD let you give mu without sigma. InvNormCD with 2 or 3 numbers is (p, mu[, sigma]);
    a number for the tail needs all 4.
  - Casio's errors: `Out of Domain`, `Input value must be integer`, `Wrong argument size / relationship.`
    (Lower > Upper; n or M > N), `No Data` (t( with no 1-Variable result), `Syntax ERROR`.
  - **The Distribution app's input ranges do not apply in Calculate.** BinomialPD(3,100000,0.5),
    PoissonPD(1,1000), GeoPD(1,0), GeoPD(1,0.000005), HypergeoPD(1,201,300,400) and
    NormPD(1,0,10^10) all give values. The first run of this package rejected them, which was wrong.
  - An inverse with p = 0 or 1 gives -9.99x10^99, 9.99x10^99 or 0, as the OS does.
  - Outside the support, the PD is 0.
- Result variables p, xInv, x1InvN, x2InvN, zLow, zUp, tLow, tUp, typed from Catalog > Variable Data >
  Distribution (2p works). *xInv is stored too.
- The discrete-inverse **warning dialog** (Area, xInv, Area-unit, *xInv, OK). When p = 1 the unit is 0.1.
  BACK closes it on the real OS.
- Catalog P( Q( R( now evaluate; before, they gave Syntax ERROR. A typed P( is still the variable P times a
  bracket. No mkcatalog.py change was needed: every item was already listed.
- fndisttest also compares 18 screens pixel for pixel with real-OS frames
  (`tests/fndist_frames/`: 4 warnings and the screen after BACK, 6 error panels, results and typed names;
  boxes are in index.json, and the blinking cursor is masked in history screens). It also types every item
  from the Catalog in the simulator.
- Size: distmath's functions were `static` in a header, so the maths was compiled into dist.c, stat.c and
  fn_dist.c. It is now compiled once (new `distmath.c`); the maths is unchanged and disttest is 226/226.

## Scores (before = main 8a0ad11 as merged -> after)
simtest 263/273, disttest 226/226, gttest2 348/453, eqtest 239/239, stattest 486/488, evaltest 20057/20066,
calctest 1638/1907, vartest 89/89, catalogtest 655/657: all unchanged.
fndisttest 1733/1733 -> **1815/1815** (baseline updated).

## CGOS.g3a
613,728 B (main 8a0ad11) -> 617,348 B: **+3,620 B**. It was +18,248 B before the maths was shared.
Main has since gained 500ab2c (cas.h, cas_tools.c, castest.c, a new cases file), which is not merged here. It
touches no file this branch changed.

## Shared-file lines added
- calc.c: `#include "fn_dist.h"`; error_popup splits a message at a newline (two lines at y 86 and 104);
  in execute(), `ev_reason = NULL;` and `dist_warn.pending = false;` before evaluating, dist_error_name()
  choosing the error text (2 lines), and `if(dist_warn.pending) dist_warning_show(draw_screen);`.
- catalog.c: includes fn_dist.h and stdio.h; 4 lines at the top of cat_token_ascii() call
  dist_token_ascii(); in insert_item(), `&& !dist_token_ascii(s)` makes `p` a token.
- stat.c: `#include "fn_dist.h"` and one line, `dist_set_one_var(one.mean, one.sd);`, after 1-Variable.
- distmath.h: the shared functions lost `static`; prototypes added; the bodies are under DM_IMPLEMENTATION.
  New file distmath.c.
- tests/baseline.txt: fndisttest.

## NOT VERIFIED
- **The shared emulator stopped taking keys at about 14:10** (stuck on HOME, status "UK"; retried until 14:13).
  I did not try to reset it. My last working call ended at about 14:05. The next one, which typed
  InvGeoCD(0,0.5) and BinomialCD(-1,5,0.5), already showed only HOME. **Someone should check the emulator.**
  My calls only used Calculate and cleared its history (AC, then OK on "Delete All?").
  Not checked because of this:
  - InvGeoCD(0,p) and InvHypergeoCD(0,...) (we give the lowest value in the support);
  - a CD with Lower omitted and a negative Upper (we give 0);
  - AC on the warning (we close it, like BACK). OK, EXE and 1 are the dialog's OK row; only BACK was measured.
- t( after a real 1-Variable calculation: not run on the OS, because it means editing the shared lists. The
  simulator runs one app at a time, so the stat.c -> t( link is not tested either. The formula is the manual's.
  The result is kept only while CG100+ is running.
- The warning's number format for p with more than 10 figures, or under Norm2, Fix or Sci (we use Norm1,
  10 figures). Only p = 0.7, 0.376953126 and 1 were measured.
- Which error the OS reports first when a line has two faults (we check: integer, n/M > N, domain, Lower > Upper).
- Error text outside Calculate: Graph&Table and other apps keep their own error handling.

## Known differences and what is left
- Parameters beyond what distmath handles give Out of Domain, although the OS answers (ChiPD(1,10^16) is 0 on
  it). Limits: n <= 1e9, lambda and df <= 1e7.
- List arguments and list results, including BinomialPD(n,P) and BinomialCD(n,P), which return lists on the
  OS. Here they say Math ERROR; their parameters are still checked first.
- Scrolled history (not this package): when Calculate's history overflows, calc.c draws it 2 px lower than
  the OS does. I saw this while comparing frames, so those frames were captured from an empty history.
