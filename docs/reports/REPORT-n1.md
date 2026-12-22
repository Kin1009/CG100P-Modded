# N1: Num Ineq app (branch n1)

## Done
New `cgos/src/numineq.c` / `.h`: the Degree, Type, Editor and Result tabs; Settings (the shared Num Ineq list); the Variable menu;
the Catalog; Tools (Edit, Delete All); "Delete All?" (also on AC); Math ERROR; exact ends (fractions, surds) with FORMAT;
the scrolling table; "No Solution" and "All Real Values of X". Roots come from `eq_poly`; **eqroots.c is unchanged**.

**The brief says degree 2-6, but the real OS offers only 2, 3 and 4.** The list has three rows and wraps, and the manual
says the same, so the app does what the OS does. The OS text is "All Real Values of X" (no "All Real Numbers" was seen).

Behaviour the manual and scrape don't show, captured on the real OS:
- **Solution text:** only the ends the text names are listed, renumbered from X1. Pieces are joined with ", ".
  Examples: "X≠X1", "X=X1", "X≠X1 and X≠X2", "X≠X1 and X<X2", "X1<X and X≠X2", "X1<X<X3 and X≠X2", "X≤X1, X=X2, X3≤X".
- **Type tab:** leaving it by BACK or a tab key takes the highlighted row as the type. A new degree clears the type and coefficients.
- **Editor:** LEFT/RIGHT wrap through all cells. UP/DOWN wrap by row, and a short column ends on the last cell.
  EXE, OK or NEXTTAB solves. While typing, NEXTTAB, PREVTAB and DOWN are ignored.
- **Result:** LEFT/RIGHT act as UP/DOWN, and AC or BACK returns to the first Editor cell. Only the rows that clear the
  bottom-right value are shown: 4 under a decimal, 3 under a surd, 2 under a fraction.
- **Fractions:** with both numerator terms negative, the signs stay on top: (-1-√22)/3.

## Scores
| | before | after |
|---|---|---|
| numineqtest (pixels) | new | **191 of 193**: all 121 scraped frames, plus 70 of 72 new real-OS captures |
| numineqvals_test.py (SymPy; seeds 1-3) | new | **6744 of 6744** per seed |
| other suites | at baseline | unchanged, ALL AT BASELINE |
| CGOS.g3a (bytes) | 743,156 | 752,396 (**+9,240**), no new images |

I also ran 3,000 random key sequences under AddressSanitizer/UBSan: no errors, no hangs. (The three references added
afterwards changed no code.) "Before" is the same tree built without numineq.c. Not run on a calculator.

The two captures that differ:
- `os/delall-cancel` (157 px): with Cancel lit, the OS draws a dotted rule above OK. The shared `popup_ask` (popup.c) doesn't.
- `os/catalog` (3 px on the popup's lower edge). The test also masks the History row's value, because the real unit had
  Catalog history and the simulator has none.

SymPy found one real problem during the work. With surd coefficients and a root repeated 3 or 4 times, eqroots' numeric
fallback was wrong in the 5th figure, and (x-√3)⁴ > 0 said "All Real". `real_roots` in numineq.c now handles degree 3
and 4 with irrational coefficients itself. The Equation app still uses the old fallback, so it is probably inaccurate there too (not tested).

## Shared-file lines
- `cgos/tests/baseline.txt`: added `numineqtest 191 193` (the step the tests README gives for a new app).
- `apps.c`: **no change needed**. The weak `numineq_run` stub gives way to the real one.

## For whoever owns the shared files
- `catalog.c` lists Num Ineq among apps with no Catalog, but the real OS opens it **on the Editor tab** (not on Degree or
  Type). numineq.c works round this by calling `catalog_run(c, 0)` (Calculate). The tidy fix is to add bit 5 to `with`.
- Shared maths input: FRAC after a digit doesn't move the digit into the numerator (Calculate in the simulator too).
  The real OS took "1 FRAC 3" as 1/3, judging by the result it gave. The test types FRAC 1 DOWN 3 instead.
- `cell_text` and a few small drawing helpers repeat static ones in equation.c; they could be merged.

## NOT VERIFIED (no frame or real-OS capture)
- Fix / Sci / Norm2 / Engineer display, mixed-fraction results, and FORMAT Key = Format Menu (not built: FORMAT only toggles).
- π or surd **coefficients**: results with surd coefficients can be decimals where Casio might show an exact form.
- Which large surds Casio shows as decimals (one case captured), and table cells with positive exponents.
- A non-real or non-number coefficient error, and the CG100+ Error Reasons second line.
- While typing: TOOLS, SETTINGS and FORMAT are ignored by assumption, as is UP outside a template.
- Inserting a pick from the Variable menu or Catalog (only the popups are compared), and HOME while typing.
- Degree/Gradian status bar and Full Screen (Full Screen looked right in the simulator).
- UP/DOWN in the quadratic's single row.

## Left
Only the items above. I didn't edit FEATURES.md (outside my files); all seven Num Ineq lines are now covered, with the limits above.

## Real emulator
It is currently a US unit, where Num Ineq is HOME **8**. I turned π√ Result off for captures and turned it back on
(checked by its status badge). I left test coefficients in Num Ineq and changed nothing in other apps. My first call
used HOME 6, which opened another app (apparently Dyna Graph); I pressed only arrows, the tab keys and BACK there.
