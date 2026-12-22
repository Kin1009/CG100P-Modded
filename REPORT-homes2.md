# REPORT-homes2: Lines & Planes (Vector tab), With Letters (Matrix), Polynomial TOOLS

Branch homes2 (from main 725d30f), worktree ~/dev/cg100-addins-homes2. Worked alone. No calculator, USB or main touched.
Pattern: tpl1's form engine (src/x_eqx.c) reused, so every new screen has the Formula Solver look (blue title, black
lit row with the pencil, Execute, Setup / Result tabs), TOOLS > Input Descriptions on the Setup, labelled rows, FORMAT
exact/decimal and TOOLS > Show Working on the Result, and Calculate's Ans is not changed. All of it is CG100+ extras only:
with the + toggle off every menu is Casio's (checked in homes2test; the SIM_VANILLA suites are unchanged).

## What was built

**1. Calculate > Vector tab > TOOLS > Lines & Planes** (4th item of the Vector list's Tools; matrix_ui.c, x_eqx.c).
A popup of five, each a Setup of points/vectors. A point or vector is a blue heading ("Vector a", "Line 1: point a",
"Point P" ...) over three rows x=, y=, z=; the lit bar skips the headings. z left empty everywhere = 2D (a plane: z
empty = 0). **VARIABLE** on any row of a point lists the stored vectors (VctA ... with 2 or 3 entries) and fills its x, y,
z; none stored: "No Vector Stored / Store one in the Vector tab". A missing value says which: "Fill in y= (Vector a)".

| Entry | Headings | Result rows |
|---|---|---|
| Angle Between Vectors | Vector a, Vector b | Angle=83.94925398°, cos(Angle)=√10/30 (FORMAT 0.1054092553); "a.b=0: perpendicular" in blue |
| Lines Meet? | Line 1: point a, direction b; Line 2: point c, direction d | "Meet at (2, 1, 3)", or "Skew" / "Parallel" + "The lines do not meet" |
| Plane Through 3 Points (title "Plane: 3 Points") | Point P, Q, R | Plane: x+y+z=1, Normal n=(1, 1, 1) |
| Point to Line Distance (title "Distance to a Line") | Point P; Line: point A, direction d | Distance=√38/2 (FORMAT 3.082207001) |
| Triangle From Vectors | Point A, B, C | Area=6, the side lengths |AB|=, |AC|=, |BC|=, "AB.AC=0: right angle at A" / isosceles / equilateral |

The headings use the letters of the Working (a, b; P, Q, R; A, d) so the Working's names are on the screen; its first row
is "a=(1, 2, 2), b=(3, -1, 0)", and vectors in it are written (1, 2, 3), not in braces (new cas_show_paren).

**2. Calculate > Matrix tab > (a matrix) > TOOLS > With Letters** (5th item of the matrix editor's Tools). The editor
refuses letters (it evaluates each cell), so With Letters opens the same window (name, column numbers, brackets, lit
cell, the entry line, the Matrix tab bar) over its own cells, "With Letters" in blue at the bottom left. Cells start as the
matrix's numbers; a cell typed here keeps what was typed (letters with ALPHA, x with the x key, 2D fractions) while CG100+
runs; the others follow the matrix. EXE/OK edits a cell, a key starts a new one, DEL/AC makes it 0, BACK goes back to the
matrix. Square 2x2 to 4x4 only ("Dimension ERROR / A square matrix, 2x2 to 4x4"). Its **TOOLS: Determinant, Inverse,
Edit**. Result tab (Setup / Result bar):
- Determinant: "det A=4x-6", then "No inverse (singular) when" x=3/2 (exact; FORMAT decimal). Working: the matrix in 2D,
  det=, the singular values.
- Inverse (2x2, 3x3): "A⁻¹ = 1/(4x-6) × [4 -2; -3 x]" in 2D (1 over det times the adjugate, as written). FORMAT: the
  entries as decimals; when a 10-figure grid is wider than the screen (3x3) it is 1/det to 3 figures times the adjugate
  ("A⁻¹=0.0769×[...]"). det 0: "Math ERROR / det=0: no inverse".

**3. Equation > Polynomial > (the editor) > TOOLS: Divide >, Factor Theorem, Root Patterns >** (after Casio's Edit,
Delete All; Simultaneous's Tools unchanged). Each Setup shows the editor's polynomial as a fixed first row
"f(x)=x³-2x²-5x+6" (not retyped; the lit bar skips it).
- Divide > By x-a (a=) / By px+q (p=, q=) / By px²+qx+r (p=, q=, r=): Quotient=x²-5, Remainder=-4; remainder 0 adds
  "Remainder 0: it is a factor" (exact fractions for 2x-1; FORMAT decimals).
- Factor Theorem (a=, fractions allowed): "f(3)=0" then "f(3)=0: (x-3) is a factor"; or "f(2)=-4", "Not 0: (x-2) is
  not a factor", Remainder=-4. For a=1/2 the factor is written (2x-1).
- Root Patterns > kα (k=) / α+k (k=) / 1/α / α²: "New roots: 2α, 2β, 2γ" then the new equation in w with integer
  coefficients, first one positive: w³-4w²-20w+48=0. Working by substitution, as taught: "Let w=2x", "so x=w/2", "Put it in
  f(x)=0: ...", "Multiply by 8", "So the new equation is ..."; for α²: even powers on one side, square both sides. This is a
  new CAS routine, cas_rootmap (cas_tools.c; typed as rootmap(p, 1-4, k), not in the Catalog). The Catalog's rootpat
  (roots in a pattern, unknown coefficients) stays typed: the Polynomial editor holds numbers only.

Code: x_eqx.c (new field kinds F_HEAD / F_GIVEN, 15 forms, result_screen() split out of run_form, run_cmd() split out of
execute(), xq_vectors / xq_poly / xq_matrix), x_eqx.h, matrix_ui.c (letters window, the two Tools entries), equation.c
(Polynomial Tools), cas_tools.c (cas_rootmap), cas_cmd.c (the rootmap command), cas_show.c (cas_show_paren), cas.h.

## How to reach each, key by key (simulator key names)

Calculate (AC first):
- **Lines & Planes**: `NEXTTAB TOOLS DOWN DOWN DOWN EXE`, then EXE (Angle), DOWN EXE (Lines Meet?), DOWN DOWN EXE (Plane),
  DOWN×3 EXE (Distance), DOWN×4 EXE (Triangle).
  Angle: `1 EXE 2 EXE 2 EXE 3 EXE MINUS 1 EXE 0 EXE NEXTTAB` → Angle=83.94925398°, cos(Angle)=√10/30. TOOLS EXE: Working.
  Lines Meet?: `0 EXE 1 EXE 1 EXE 1 EXE 0 EXE 1 EXE 2 EXE MINUS 1 EXE 3 EXE 0 EXE 1 EXE 0 EXE NEXTTAB` → Meet at (2, 1, 3).
  Plane: `1 EXE 0 EXE 0 EXE 0 EXE 1 EXE 0 EXE 0 EXE 0 EXE 1 EXE NEXTTAB` → Plane: x+y+z=1.
  Distance: `1 EXE 2 EXE 3 EXE 0 EXE 0 EXE 0 EXE 1 EXE 1 EXE 0 EXE NEXTTAB` → Distance=√38/2.
  Triangle in 2D (DOWN skips z): `0 EXE 0 EXE DOWN 3 EXE 0 EXE DOWN 0 EXE 4 EXE NEXTTAB` → Area=6, right angle at A.
  VARIABLE: store VctA first (`NEXTTAB OK 3 EXE 1 EXE OK 1 EXE 2 EXE 2 EXE BACK`), then in a Setup VARIABLE EXE.
- **With Letters**: `NEXTTAB NEXTTAB OK 2 EXE 2 EXE OK 1 EXE 2 EXE 3 EXE 4 EXE` (MatA 2x2), `TOOLS UP EXE` (With
  Letters), `XTT EXE` (x in the first cell), `TOOLS EXE` → det A=4x-6, no inverse when x=3/2; `TOOLS DOWN EXE` →
  A⁻¹=1/(4x-6)×[4 -2; -3 x]. On a Result: FORMAT, TOOLS EXE = Show Working, BACK = the letters window.

Equation: Polynomial, degree 3, x³-2x²-5x+6: `DOWN EXE DOWN EXE 1 EXE MINUS 2 EXE MINUS 5 EXE 6 EXE`, then TOOLS:
- **Divide**: `DOWN DOWN EXE`, EXE (x-a) `2 EXE NEXTTAB` → x²-5 r -4; DOWN EXE (px+q) `2 EXE MINUS 1 EXE NEXTTAB`;
  DOWN DOWN EXE (quadratic) `1 EXE 0 EXE MINUS 1 EXE NEXTTAB` → x-2 r -4x+4.
- **Factor Theorem**: `DOWN DOWN DOWN EXE 3 EXE NEXTTAB` → f(3)=0: (x-3) is a factor.
- **Root Patterns**: `UP EXE`, then EXE (kα) `2 EXE NEXTTAB` → w³-4w²-20w+48=0; DOWN EXE (α+k); DOWN DOWN EXE (1/α)
  NEXTTAB → 6w³-5w²-2w+1=0; UP EXE (α²) NEXTTAB → w³-14w²+49w-36=0.
- On any Setup: TOOLS EXE = Input Descriptions. On any Result: FORMAT, TOOLS EXE = Show Working, BACK.

## Tests
- New suite **tests/homes2test.py: 248 of 248** (in baseline.txt): 71 frames against homes2test_frames.txt (each looked at,
  as contact sheets; PNGs in tests/homes2_frames/), the text drawn on 41 of them, 7 Working answers (the WORK lines), "no
  [ ] { } or command name" on all 71, and 19 behaviours (FORMAT twice, FORMAT changes, BACK to the Setup / to the letters
  window / to the matrix / to the Polynomial editor, fields and letters kept, EXE on Execute = NEXTTAB, headings skipped,
  VARIABLE = typing the same numbers, a new polynomial is used without retyping; extras off: no Lines & Planes, no With
  Letters, no Divide, Polynomial Tools wraps as Casio's).
- tests/run.sh: **ALL AT BASELINE** (32 suites incl. homes2test; no number lowered).
- formtest 486/486 and fbtest 130/130 (both with SIM_RAD=1, as run.sh sets; without it they fail on the angle unit, as
  on main), tooltest 340/340, costtest 517 keys 0 slower.
- **No existing frame hash was re-saved**: no suite's frame changed (the new menu entries are only on screens that
  no other suite draws with extras on), so the "build with the entries forced off" proof was not needed.
- Calculator build `./build.sh cgos`: no errors, no new warnings (statmath.h's unused functions and popup.c's blit as
  on main). **CGOS.g3a 1,190,144 B (main 725d30f) → 1,208,124 B** (+17,980; zstd -19: 720,761 B).

## NOT VERIFIED
- Nothing on the real calculator or in the emulator (brief: no calculator). The screens are CG100+'s own; the look is
  the Formula Solver's (x_eqx.c) and the matrix window's own drawing.
- The Lines Meet? Working writes the parameters as l and m (cas_vmeet's own names) while Input Descriptions say
  r=a+λb, r=c+μd.
- Angle Between Vectors gives degrees in Radian mode too (cas_vangle).
- The 3x3 inverse's FORMAT falls back to 1/det to 3 significant figures × the adjugate when a 10-figure grid does not fit.
- Root Patterns' Working has "Put it in f(x)=0: ... =0" (the equation itself; ux4's rule 5 is about "=0" rearrangements).
- Divide's Working is the CAS's Quotient / Remainder lines, not a long-division layout.
- With Letters is on the matrix editor's Tools, not on the Matrix list's Tools; Inverse 2x2/3x3, Determinant up to 4x4.
- costtest has no sequence for the new menus (README: a new menu gets one); its baseline was not rewritten.
- rootmap( is typeable in Calculate (power route) but not in the Catalog or the token tests.
- Installer caps: raw 1,208,124 B; the installer's packed size / 10 MB tar.xz were not rebuilt (refresh-installer.sh
  runs after merge).
