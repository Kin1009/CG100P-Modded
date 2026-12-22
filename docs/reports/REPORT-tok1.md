# TOK1: CG100+'s commands are single tokens, like sin(

Branch tok1, from main 7c43f30.

## How the OS's function names are stored and drawn

- A line is a list of items (`math2d.h`). A function name is ONE item of kind IT_CHAR whose code is a token: the keys' own
  (`TOK_SIN` ... `TOK_ANS`, 0xF000 up, texts in `math2d.c` `tokens[]`) or a Catalog item (`CAT_TOK_FN + item`, 0xF100 up, or the
  `CAT_TOK_VALUE` block; text from `cat_token_text`, which reads the item's label up to and including its `(`).
- Because it is one item, LEFT/RIGHT step over it, DEL removes it whole and nothing can get inside it. `glyph()` draws its
  text one maths-font cell after another at the normal advance (18 px), the `(` blue in the input line and stretched with
  the other brackets; `m2_to_ascii` hands the evaluator its plain text (`cat_token_ascii`).
- The Catalog already typed every one of the OS's functions this way (GCD(, Solve(, ...). Only CG100+'s own rows were
  different: their action `A_PLAIN` typed the label letter by letter (`put_chars`).

## Change

- `catalog.c` `insert_item`: `A_PLAIN` no longer types letters; the item goes down the same path as the OS's functions. So
  every CG100+ command is the token `CAT_TOK_FN + its Catalog item`: one table (the Catalog's own, `catalog_data.h`, made from
  `ALGEBRA` in `tools/mkcatalog.py`), nothing per command. A command added to that list is a token with no other work.
  All 61 rows of Catalog > Algebra and Catalog > Calculus, and the same items in All and History.
- A pick now types `expand()` with the cursor between the brackets, exactly as the OS's Catalog does for `sin()` and
  `GCD(,)` (before: `expand(` with no closing bracket). Type the argument and press EXE; a `)` of your own on top is one too
  many (Syntax ERROR for most commands, as `sin(30))` is on the OS).
- Drawing is unchanged pixel for pixel: the 12 old frames of CG100+'s Algebra lines in `catalogtest` match exactly with
  the token (same cells, same spacing as sin( ).
- The old letter form still evaluates: letters and the token give the evaluator the same text (`expand(`), and
  `cas_cmd.c` was not touched. There is no stored old form to convert: Calculate's history is not kept across restarts
  and variables hold values, not lines.
- Typing by hand: ALPHA types capitals (variables), so `EXPAND(` is a product of variables (answer 0 with empty
  variables), never the command, and nothing turns typed letters into a token. The Catalog is the way in.
- TOOLS: no TOOLS menu inserts a command (Calculate's has m x n, Delete Line/All, Prime Factorization, Show Working), so
  there was nothing to change there.
- Graph&Table (found while testing where else commands are typed): when CATALOG is the FIRST key on a function row,
  `gt_func.c` rebuilt the pick from its one-line text, so any function name, the OS's too (GCD(, sin( from the Catalog),
  landed as loose letters with the cursor at the end. A pick made of characters and tokens is now copied as it is, cursor
  where the Catalog left it (inside the bracket). Template picks (d/dx, integral ...) keep the old path. In the middle of
  a row it was already right. Recursion and Num Ineq use `catalog_run` directly and needed nothing.

## Tests

- New suite `cgos/tests/toktest.py`, in baseline.txt at 409 of 409 (runs with CG100+'s extras on):
  - all 61 commands, 6 checks each, as pairs of key runs that must give the same screen: DEL takes the whole name; LEFT
    crosses it in one step (and does move); RIGHT crosses it back; pick, RIGHT, DEL, DEL leaves an empty line; whole in the
    middle of a line (7 + name 5, LEFT, DEL = 7 + 5));
  - a sample of 12 (expand, factor, solve, simplify, showthat, transf, diff, integrate, dsolvec, statpts, limit, seriesx):
    the typed line and the answer after EXE against frames in `tests/tok_frames/` (27 frames, each looked at);
  - the letter form of the same 12 lines through `sim --cas` gives the answers in `toktest_expected.txt`; capitals typed with
    ALPHA are not the command (frame);
  - Graph&Table Function tab: pick as first key, pick inside a row (frames), DEL whole, LEFT in one step.
- Expected screens changed only because a command is now a token: none of the frames. What changed is the KEYS of 12 cases
  in `tests/catalog_frames/index.json` (cg100-algebra-simplify, -expand, -factorize, -solve, -derivative, -integral,
  -trigsolve, -simult, -partfrac, -binomial, -series, -r-form): each typed its own closing `)` before EXE; that key is
  removed because the pick now brings the bracket. Their frames are the old ones and match exactly.

## Checks

- `cgos/tests/run.sh`: ALL AT BASELINE, 19 suites (no baseline lowered; toktest added; catalogtest 655 of 657, gttest2 539 of 548
  as before).
- formtest 255 + 402, fbtest 130, costtest 0 slower (424 keys), costtest --check 452 of 452, tooltest 238, castest 3000, inttest 66,
  trig 40, simult 12, ineq 24, ser 12, pf 12, ode 26, rform 8, bin 9, eqroots, numineqvals 6744: all pass.
- NOT run: stat2math_test (needs scipy, which neither the venv nor the system python has here; statistics maths, not touched),
  slowcheck.sh, costtest --fuzz.
- `./build.sh cgos`: no error, CGOS.g3a 927,932 B. Not installed (calculator not touched).

## For Sayer to decide

- The closing bracket: a pick gives `expand()` with the cursor inside (the OS's Catalog behaviour). If you would rather have
  `expand(` alone, like the sin KEY, it is one line in `insert_item` (skip the `put_chars` after the token for `A_PLAIN`) plus
  the 12 key lists back.
- A command with no Catalog row (`together(`, an internal helper) has no token and can only come from old text.
