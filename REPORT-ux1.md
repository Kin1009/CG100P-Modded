# UX1: CG100+'s commands without knowing their syntax

Branch ux1, from main 8d516d8. Not installed; the calculator and main were not touched.

Sayer's line from the photo, `circle3((6,2)(-1,1)(0,-6))`, now answers X²-6X+4Y+Y²-12=0 as typed.

## 1. Argument help: a hint bar above the tabs

While the cursor is inside a command's brackets, two rows above the tab bar say what it takes:

    circle3(P,Q,R)                  the whole signature; the argument the cursor is in is blue
    Q: a point, typed (x,y)         that argument: its name, what it is, how to type it

- It moves with the cursor (commas, and groups side by side such as `(6,2)(-1,1)`, step to the next argument), shows optional
  arguments in [ ] (`integrate(f[,letter,from,to])`), stays when the line has scrolled the name off the screen, and goes when
  the cursor leaves the brackets or the line is run. Inside sin( or a fraction inside a command it still shows the command.
- One table, no per-command code: `HELP` (CG100+'s 73 commands) and `OSHELP` (43 of Casio's own functions with more than
  one value: GCD, NormCD, BinomialCD, RanInt#, FMin ...) in `cgos/tools/mkcatalog.py`. A row is
  `name:type[:note]` per argument plus search keywords. The same row feeds the bar, the argument check (2) and the search (3).
  A new command needs one line there.
- Only with CG100+ Mode on, and only in Calculate (the one place commands run).

Why a bar and not a fill-in template with labelled boxes:
- Casio's own Catalog types `GCD(,)` as plain text with the cursor inside; boxes would be a second kind of entry that
  exists nowhere on the OS, and each box layout would be per-command drawing.
- The bar also works when you come back to edit a line, or type the name's token again from History; a template only
  helps at the moment of insertion.
- It is drawn with the OS's menu font and the dotted rule its popups use, in the space the history already scrolls
  under, so nothing of Casio's screen moves when no command is being typed.

Cost: 42 rows of history are covered while a command is being typed.

## 2. Arguments the keypad can type

Before a command runs, its line is rewritten (`args_fix` in `cas_cmd.c`), so all of these are the same list:

| Typed | Read as |
|---|---|
| `(6,2)` | {6,2}: any plain-bracket group with a comma |
| `(6,2)(-1,1)(0,-6)` | three values: groups side by side need no comma |
| `[6,2]` (SHIFT 4, SHIFT 5) | the same |
| the m×n template (TOOLS 1) | a matrix, e.g. inside mdet( |
| `((1,2),(3,4))` or `((1,2)(3,4))` | a matrix |
| `Vct A`, `Mat A` | the stored vector / matrix (up to 16 numbers) |
| `{6,2}` | unchanged (old lines) |
| a missing last `)` | closed |

A bracket straight after a name or digit (`logb(2,8)`, the command's own) is left alone, and `(a,b)` is never valid
maths, so no existing line changes meaning (18 old lines are in the test to prove it).

The optional letter may be left out in front of other values: `integrate(x²,0,1)`, `series(sin(x),5)`,
`rform(f,4)` now work (they were Syntax ERROR).

Errors: the count and the shape of the arguments are checked against the table before the command runs.

| Typed | Popup |
|---|---|
| `circle3(1,2)` | Argument ERROR / circle3 needs 3 values: / circle3(P,Q,R) |
| `circle3((1,2),5,(3,4))` | Argument ERROR / circle3: Q must be / a point, typed (x,y) |
| `mdet((1,2))` | Argument ERROR / mdet: M must be / a matrix, typed ((a,b),(c,d)) |
| `expand((1,2))` | Argument ERROR / expand: f is an expression, / not a list in brackets |
| `expand(2+)` | Syntax ERROR / Check the brackets and commas: / expand(f) |

Two changes that go beyond the brief, both in Calculate's error popup:
- A CG100+ command's own reason is now shown whatever Settings > Error Reasons says (before, a wrong command gave a
  bare "Math ERROR" unless that setting was on).
- A reason too wide for one row is wrapped onto two rows beside the icon and the title moves up. This applies to every
  reason in Calculate, including the ones the setting shows; one-row reasons are drawn exactly as before.

The old usage texts that showed { } (circle3, vtri, linmodel, vangle, mdet, minv, dtable) now show ( ).

## 3. Search: SHIFT CATALOG

Opens a Catalog-style popup over every Catalog item (All's lists) and every CG100+ command. Letter keys type
straight away (no ALPHA, as in the Catalog's All list); the list filters on each key; UP/DOWN/PGUP/PGDOWN move; OK
or EXE inserts the item exactly as the Catalog would (and puts it in the Catalog's History); DEL takes a letter back;
BACK, AC or CATALOG close.

It matches, best first: the item's own text, the name its category row has ("Circle Through 3 Points",
"Normal Cumulative Dist"), then keywords from the table ("hcf" finds GCD, "turning" finds statpts). With nothing
typed it lists everything, CG100+'s commands first.

Why this key: on the OS, SHIFT then CATALOG does nothing in Calculate (calc.c already swallowed it), so nothing of
Casio's is lost. A first row inside the Catalog would have moved every badge (History = 1 ...) by one. With CG100+
Mode off the key still does nothing.

## 4. Tests

New suite `cgos/tests/uxtest.py`, in baseline.txt at **451 of 451** (runs with the extras on):
- hint bar: all 73 commands × each of their arguments (the right name on row 2, neither row cut), past the last
  argument, follows the cursor, gone outside the brackets / on a history line / after EXE / with CG100+ Mode off;
  7 frames.
- typing: 39 lines in the forms above give the answer of the old {x,y} form; Sayer's line, [ ], the m×n template
  and Vct A through real keys (4 frames + 1 comparison).
- errors: 32 wrong counts and shapes each give Argument ERROR with the text in `uxtest_expected.txt`; 3 frames.
- search: 6 frames, 13 behaviours (pick = the Catalog's pick, by keyword, by category name, DEL, close, vanilla),
  and every one of the 73 commands is in the first five rows when its letters are typed.
- The 20 frames in `tests/ux_frames/` were each looked at.

Checks run:
- `cgos/tests/run.sh`: ALL AT BASELINE, 20 suites, no baseline lowered.
- tooltest 340, formtest 255 + 402, fbtest 130, costtest 0 slower (424 keys), costtest --check 452 of 452: pass.
- uxtest under the sanitizer build: 443 of 443 at the time (before the last 8 cases were added); 1502 random argument
  lines (brackets, commas, Vct/Mat, Ans, 40-deep nesting) through the sanitizer build: no fault.
- `./build.sh cgos`: no error. CGOS.g3a 951,520 → **965,620 bytes** (+14,100).
- NOT run: castest / inttest and the other SymPy suites, stat2math_test, slowcheck.sh (none of their code changed:
  the harnesses do not compile cas_cmd.c, catalog.c or calc.c). Nothing was tried on the real calculator.

Frames re-saved:
- Only because of the hint bar (the cursor is inside the command when the frame is taken), 12 in `tests/tok_frames/`:
  expand, factor, solve, simplify, showthat, transf, diff, integrate, dsolvec, statpts, limit, seriesx `-typed.png`.
- `tests/catalog_frames/cg100-algebra-simult.png`: NOT only the bar. It is an error popup for simult(x=2,x=2); it now
  shows the command's reason on two rows ("Give 2 or 3 equations in as many unknowns") with the title moved up, and
  the bar is dimmed behind it.

## Left, and things to know

- Answers still show lists with { } (statpts, vmeet, minv ...). They can be reused with Ans but not retyped as shown.
- The bar and SHIFT CATALOG are in Calculate only. Graph&Table, Recursion and Num Ineq can pick a command from the
  Catalog but show no bar and have no search.
- Search cannot take digits (the digit keys are the letters M to Z): circle3 is found by "circ" or "circle".
- `List 1` variables, `Vct Ans` and `Mat Ans` are not read as lists; only Vct A-Z and Mat A-Z.
- Casio's functions that take an optional value in FRONT (BinomialCD(lower, upper, n, p), InvNormCD(tail, ...)) are
  described in their short form; with the long form the blue argument is one behind. Their note says so for the CDs.
- The argument names for the K2 commands (deprop, detank, deforce, derates) were taken from their usage lines, not from
  a mark scheme: worth a read by whoever owns them.
- Found, not fixed (outside this package, cq1's area): `rform(3sin(x)+4cos(x), x, 3)` answers 5cos(x+tan⁻¹(3/4)),
  which is not equal to the input (form 4 is right: 5cos(x-tan⁻¹(3/4))). It was like this before this branch.
- cq1 edits cas_cmd.c next: `cas_line` now rewrites the line and checks it before `cas_line_` runs, and
  `arg_symbol` no longer fails on a non-letter (it hands the value back).
