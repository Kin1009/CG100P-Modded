# REPORT-ux6: tests where the numbers are, hints in the student's words, Casio's traps (crit1 findings 5, 6, 7)

Branch ux6 (from main 68b33d6), worktree ~/dev/cg100-addins-ux6. Worked alone, about 40 minutes (07:25 to 08:05).
No calculator, USB, emulator or main touched. Everything new is an extra (os_extras) unless it says otherwise.
With SIM_VANILLA=1 no screen changed, and every vanilla suite is at its baseline.

## What changed, and how to see it (keys as the simulator names them)

### 1. Binomial test from Distribution (dist.c, stat.c)
- Distribution > Binomial > Setup > **TOOLS > Hypothesis Test** (row 3, after Input Descriptions and Conditions).
  - It opens Statistics' own Binomial Test form (`stat_binom_from`, a loop inside stat.c), with x, n and p taken
    from the setup. A range tail gives x = Lower.
  - The cursor starts on **H1**. H1 comes from the Tail: (X≥) gives p>, (X≤) gives p<, any other tail keeps the last H1.
  - Execute, Results and Tools work as in Statistics. BACK on the form goes back to Distribution. HOME goes HOME.
  - Statistics' own screen and test are put back afterwards; a Results tab comes back as its form.
  - Keys: `SIM_APP=dist OK OK 3 DOWN DOWN 2 1 EXE 2 5 EXE 0 DOT 7 EXE TOOLS 3`, then `DOWN DOWN DOWN DOWN 0 DOT 0 2 5 EXE NEXTTAB`.
  - Poisson: stattests has no Poisson test, so only Binomial gets the row (as the brief allows).
- Form labels (the same in Statistics' own form):
  - The tail row reads **"H1 :p>0.7"** with the form's p filled in. Its popup is "H1:" with p≠0.7 / p<0.7 / p>0.7. Before: "p :>p0".
  - The p row is "p". Before: "p0".
- Result: **"P(X≥21)=0.09047191"**. The tail is named by H1 (two-tailed: the side x is on). Before: "Prob =0.09047191" (t03-z-bsres).
  - A result name longer than the name column now pushes "=" and the value to the right instead of overprinting them.
  - I kept 8 significant figures, not the brief's "0.0905": Save Result needs the full value, and every other test
    shows its p that way.

### 2. χ² Two-Way: the table typed in place, Expected and Contribution tables (stattests.c)
- Observed row > OK: Casio's Mat A..Mat Z list, then a last row **"Edit Mat A"** (it names the chosen matrix). UP from
  Mat A reaches it.
  - It opens Calculate's matrix editor (`mat_ui_list_key`): Dimension m×n first when the matrix is empty, then the cells.
  - BACK returns to the χ² form.
  - Keys: `SIM_APP=stat NEXTTAB PGUP PGUP OK 3 PGUP PGUP DOWN OK 3 2 DOWN OK UP OK 2 EXE 3 EXE EXE 9 EXE 1 8 EXE 5 EXE 3 EXE 1 3 EXE 1 2 EXE BACK NEXTTAB`.
- Results > TOOLS gets **"Expected Frequencies"** and **"Contributions"**, then "Show Results" to go back.
  - Each is a row × column table in the ANOVA table's look ("Row 1", "Col 1"), with values to 4 d.p.
  - The lit cell's full value is shown at the bottom.
- OCR Y422 Jun22 Q10 (Observed 9 18 5 / 3 13 12): χ²=6.45080815, p=0.03973972, df=2, **E(Normal/High)=9.0667**, **(O−E)²/E=1.8240**.
  - The brief says 1.8241. Worked exactly the contribution is 1.824019608, which is 1.8240 to 4 d.p. (32·17/60 = 9.0666…;
    (5−9.0666…)²/9.0666… = 1.82402). The tests check 1.8240.

### 3. Level on every test form (stat.c)
- With the extras on, every Hypothesis Test form has a **Level** row before Execute (default 0.05). This includes χ² GOF,
  Two-Way, 2-sample, F, ANOVA and LinReg; before, only Z1 and T1 had it.
- The conclusion lines already used this Level; it is now on the screen (t14-j-chires2's hidden 0.05).

### 4. Hint bar and Catalog labels (tools/mkcatalog.py, catalog.c, catalog.h, help.c; catalog_data.h regenerated)
- **Row 1** shows the name and the arguments in words, with the optional ones after "then, if you like:".
  - Example: "solve(equation, then, if you like: variable)".
  - When that is too wide even in the condensed font, it uses ", if you like:" instead. trigsolve and integrate are like this:
    "trigsolve(equation, if you like: variable, from, to)".
  - The condensed OS font (OSF_NARROW) is used only for plain-ASCII rows, because it has no θ, σ or superscripts (it drew "G" for θ).
- **Row 2**: "name: an example from a real question". Optional arguments get "(can leave out)" when it fits.
  - The trig from/to follow the angle unit: "from: 0 (in degrees now)", "to: 2π (in radians now)".
- Argument names changed: f became function / expression / bracket / fraction / quadratic / polynomial / pdf;
  letter became variable; term became r-th term; x0, y0 became start x, start y (dsolve), y(0), y'(0) (dsolve2), x(0), y(0) (dsolvesys).
  Some examples:
  - "dy/dx: typed with Y: like xY/(4-x²)"
  - "a: the number in front of y''"
  - "H1: 1 p≠ 2 p< 3 p> (none: from x)"
- Arguments that had no note now have one ("volume: a letter or a number", "list: like List 1", "u: a vector").
  An argument typed 'x' had an empty row 2 before; it now says "a value or an expression".
- Error messages and the Help page use the short form without [ ]: "integrate(function,variable,from,to)".
  - The Help page now uses the worded form, and its line "[ ] marks what can be left out" now reads
    'What comes after "if you like" can be left out'.
- Catalog labels:

  | Before | After |
  |---|---|
  | R Form (Rsin(x+θ)) | Harmonic Form: Rcos, Rsin |
  | dY/dx=f(x,Y) | Solve dy/dx = ... |
  | aY''+bY'+cY=f(x) | 2nd-Order DE: y(0), y'(0) |
  | aY''+bY'+cY=f: Conditions | 2nd-Order DE: Any Conditions |
  | x'=px+qy, y'=rx+sy | Coupled DEs: dx/dt, dy/dt |
  | Implicit dY/dx | Implicit dy/dx |

- Search keywords: all old ones kept. Added "cubic roots complex roots" to solve, "complex roots" to zsolve and
  "cubic roots" to rootpat. "harmonic" (rform) and "critical region" (binomtest) were already there.
- cat_arg_t's note is now 64 bytes and mkcatalog's note limit is 60 (rform's four forms did not fit in 44).

### 5. Recursion and Graph&Table traps (recur.c, gt_table.c, gt_func.c, gt.h)
- A formula with x (the XTT key's 0x90) gets a note when it is entered: **"x is not uₙ here: / uₙ is in CATALOG > Recursion"**.
  For an aₙ=f(n) type it says n instead.
  - Keys: `SIM_APP=recur UP OK 2 2 DOWN 0 DOT 8 XTT PLUS 7 0 EXE`.
- Setup > First Term u₁ (or v₁) moves Table Start from 0 to 1 (and End to Start+5 if End would not be past Start).
  Before, the Table said "Invalid Setting" (t09-n-table).
  - Keys: the same, then `OK 4 0 0 EXE NEXTTAB` gives a table from n=1.
- With Error Reasons on (Calculate > Settings > Error Reasons), Recursion's Invalid Setting now names the setting:
  - "Table Start 0 is before u₁" (before: "Start is before the first term")
  - "Table End must be > Start"
- Graph&Table has no "Invalid Setting" anywhere in CG100+. Its table error is "Invalid Graph Type" (an X= row, or a
  domain or family). With Error Reasons on, that now names the row: "Table: turn row 1 off".
  - Keys: `SIM_APP=gt UP OK 1 4 DOWN 2 EXE PREVTAB`.

### 6. Statistics > Hypothesis Test: CG100+'s test without scrolling past ANOVA (stat.c)
- **Chosen: the Tools menu.** The Hypothesis Test form's TOOLS is now Input Descriptions / Which Test? / **Binomial Test**,
  and the third row switches the form to the Binomial Test with H1 lit.
- Why the Tools menu and not a first row "A-level tests >":
  - Casio's numbered list (1 Z Test ... 5 ANOVA) keeps the numbers the manual and teachers use.
  - CG100+'s "Which Test?" is already in that menu.
  - The main route is now Distribution > Binomial > TOOLS > Hypothesis Test, where x, n and p are already typed.
  - Row 6 of the list is still there too.
- Binomial Test is the only CG100+ test outside the χ² group (χ² GOF: Expected Model is inside it), so it is the only one added.

## Tests
- **New suite ux6test** (848 checks, baseline line added: ux6test 848 848). On the main build it passes 205 of 848: every new check fails there.
  - 792 hint checks (396 rows, two checks each). Every HELP command (from the Catalog) and every OSHELP function the search puts first, each
    argument and one past the last. The two rows (SIM_TEXTLOG=1) are compared with ux6test_hints.txt, which I read through.
    Each row is also checked for no [ ], no argument named f/letter/term/x0/y0/p0, and nothing cut.
  - The degree and radian trig hints; the 6 new labels; the 4 keywords.
  - 17 frames in tests/ux6_frames/. I looked at each of them.
  - Text checks: P(X≥21), 0.09047191, CR X≥23, p>0.7; Y422's 6.45080815, 0.03973972, 9.0667, 1.8240, 1.824019608;
    Level on Two-Way, 2-Sample Z and GOF; the x note; Table Start 1; both Recursion reasons; the GT reason.
  - Vanilla checks (SIM_VANILLA=1): no Hypothesis Test row, no Binomial Test in Tools, no Edit Mat, no Level on χ²,
    no Expected table, no x note, and the bare Invalid Setting.
- Suites I updated on purpose, after looking at the new frames:
  - uxtest: 17 Argument ERROR texts in uxtest_expected.txt, and the hint, search and error frames.
  - toktest: 12 frames that show the hint bar.
  - ux2test: 5 Help-page frames.
  - catalogtest: catalog_frames/cg100-algebra-simult.png, CG100+'s own frame with the hint bar.
  - Counts are unchanged: uxtest 451/451, toktest 463/463, ux2test 134/134, catalogtest 655/657.
- `cgos/tests/run.sh`: **ALL AT BASELINE** (31 suites).
- CAS suites (venv python), the same on my build and on main's:
  - castest 3000/3000, inttest 84/84, trigtest 62/62, odetest 35/35, rformtest 8/8, tooltest 340/340
  - ineqtest 33/33, simulttest 12/12, pftest 12/12, sertest 12/12, bintest 9/9
  - fbtest 31/130 (main 31/130), cqsweep 269 right / 29 WRONG (main the same), formtest 312/486 (main 312/486)
- costtest: 517 keys, **0 slower** than the baseline.
- Calculator build: clean, with no " error". It has 11 warnings, the same 11 as main and none in a file I touched.
  No starred printf. The only new printf is "%d.%04d" on ints.

## CGOS.g3a
1,184,948 B (main 68b33d6, built the same way) → **1,190,144 B** (+5,196 B).

## Before / after (text)
| Where | Before | After |
|---|---|---|
| Binomial Test result | Prob =0.09047191 | P(X≥21)=0.09047191 |
| Binomial Test form | p :>p0 / p0 :0.7 | H1 :p>0.7 / p :0.7 |
| Distribution > Binomial > TOOLS | Input Descriptions, Conditions | + Hypothesis Test |
| χ² Observed list | Mat A … Mat Z | + Edit Mat A |
| χ² Results > TOOLS | Save Result in List, Assumptions | + Expected Frequencies, Contributions |
| χ² form | Observed, Expected, Color | + Level |
| trigsolve hint | trigsolve(equation[,letter,from,to]) / equation: an equation | trigsolve(equation, if you like: variable, from, to) / equation: like 2cos²x=sin x+1; from: 0 (in degrees now) (can leave out) |
| dsolve hint | dsolve(f[,x0,y0]) / y0: the curve passes (x0; y0) | dsolve(dy/dx, then, if you like: start x, start y) / start y: y(0)=1 gives 1 (can leave out) |
| Recursion 0.8x+70 | (nothing) | x is not uₙ here: uₙ is in CATALOG > Recursion |
| Recursion u₁, Table | Invalid Setting | the table from n=1 |

Screens: before, ~/dev/cg100/critique1/t03-*, t14-*, t09-*; after, cgos/tests/ux6_frames/*.png.

## NOT VERIFIED
- Nothing was run on the real calculator. The narrow-font hint rows and the matrix editor opened from Statistics have only been seen in the simulator.
- I did not check the real OS in the emulator. Nothing vanilla changed, and the vanilla suites are at their baselines.
- The cost of the hint bar's width tries (up to 3 signatures, each measured in 2 fonts) on the calculator: costtest's
  sequences do not open a hint, so this is not measured there.
- OSHELP functions that the search does not put first (MOD, MOD_Exp) have no golden hint row. Their texts are only seen through the Catalog.

## Left
- cas_cmd.c's own reasons still show [ ]: "dsolvec(a, b, c[, f][, L=0][, Y=1][, D=0])" and "dsolvesys(p, q, r, s[, x(0), y(0)])".
  These are Math ERROR reasons, not hint text, and are not in my files.
- The Argument ERROR wording "expand: expression is an expression, not a list in brackets" repeats itself. That is
  cas_cmd.c's "%s: %s is %s" with the new name.
- There is no Poisson hypothesis test, so Distribution > Poisson gets no Hypothesis Test row.
- The matrix editor opened from the χ² form keeps Calculate's Vector | Matrix tabs at the bottom.
- uxtest_expected.txt's rform lines expect the Radian form (run.sh exports SIM_RAD=1). Update that file only under SIM_RAD=1.
