# REPORT-lst1: lists in Calculate (branch lst1, 1 Dec 2026)

## Done
- **Values:** `{1,2,3}` (elements stay exact: fractions, roots, π), `List 1`-`List 26`, `List Ans`, `List "SUB"`,
  `List 1[2]`, `5→List 1[2]` (the element after the last one grows the list), `{1,2,3}→List 1`, `List 1→List 2`,
  `3→Dim(List 1)`. "List " is one token (TOK_LIST): DEL removes it whole, LEFT / RIGHT cross it in one step.
- **Arithmetic and scalar functions element by element:** + − × ÷ ^ x² x⁻¹ (−), implied × (`2{1,2}`), x!, √, sin … tanh⁻¹,
  ln, log, Abs, Int, Frac, Rnd, nPr, nCr, Rmdr, Int÷, %, and every registered function (a function given a list is
  worked out again for each element). List with list needs the same length, else Dimension ERROR.
- **Catalog > Statistics:** { }, List, Dim, Fill, Seq, Min, Max (one list, or two element by element), Mean, Median
  (both with an optional frequency list), Augment, Sum, Prod, Cuml, Percent, ΔList, StdDev, StdDev_σ, Variance,
  Variance_σ² (optional frequency list), List→Mat (2 to 16 lists as columns, a matrix answer), Mat→List.
  The manual's command list has no SortA / SortD (they are List Editor tools), so there are none here.
  x̂ and ŷ (regression estimates) are evx_stat's, not this package's: still a Syntax ERROR.
- **Answers:** a list of up to 20 elements is drawn in the history with braces that grow with a tall element; wider than
  the screen it stays on one row from the left edge with the blue arrow, and LEFT / RIGHT on the highlighted result
  scroll it 24 px (yellow arrows). 21 elements or more: "List Result" and the Ans window (a blue-bracketed column,
  UP / DOWN go round, BACK / OK / EXE leave; OK or EXE on the lit "List Result" opens it again). List Ans is filled;
  an operator typed first on the next line gets "List Ans" in front.
- **Errors, as the real OS names them:** Dimension ERROR, Invalid Type (`5→List 1`, `{1,2}→A`), "Input value must be a
  list" (`Sum(5)`), No Data (an empty list), Memory ERROR (more than 999 elements).
- **What waited for lists:** SolveN answers every solution (up to 10, smallest first; with no limits the ten nearest 0)
  after the OS's "More solutions may exist." warning, and "No Solution" is an answer, not a popup; FMin / FMax answer
  {x, value}; RanInt#, RanNorm#, RanBin# with a count and RanList# answer lists; RanSamp# works; BinomialPD(n,p) and
  BinomialCD(n,p) answer the list for x = 0..n; every distribution command given a list answers a list.
- **Without a brace key (Sayer's note):** Catalog > Statistics > { } types `{}` with the cursor inside; Catalog > All >
  Symbol has `{` and `}` and they type too (tested); VARIABLE > List types "List n" / "List Ans"; Seq, Augment, Fill
  and →Dim build lists with no brace at all. ux1's (x,y) points are untouched.

## How to reach each thing (UK key order, as the simulator; on the calculator the same)
| what | keys |
|---|---|
| `{1,2,3}` | CATALOG, DOWN ×12 to Statistics, OK, 1, then 1 , 2 , 3 (RIGHT leaves the braces) |
| the same from Symbol | CATALOG, UP (All), OK, UP (Symbol), OK, 3 for `{`, 4 for `}` |
| List 1 | VARIABLE, UP (List), OK, OK — or Catalog > Statistics > 2 then 1 |
| List Ans | VARIABLE, UP, OK, UP, OK |
| `{1,2,3}→List 1` | the list, SHIFT x (→), List 1, EXE |
| `List 1[2]` | List 1, SHIFT 4, 2, SHIFT 5, EXE |
| a list function | Catalog > Statistics: 3 Dim, 4 Fill, 5 Seq, 6 Min, 7 Max, 8 Mean, 9 Median, 0 Augment, A Sum, B Prod, then DOWN for Cuml, Percent, ΔList, StdDev …, List→Mat, Mat→List |
| scroll a wide answer | UP to the result, then RIGHT / LEFT |
| the Ans window | any answer of 21+ elements (`Seq(x,x,1,40,1)`); OK or EXE on the lit "List Result" |
| SolveN / FMin / FMax | CATALOG, DOWN, OK (Function Analysis): 5 SolveN, 9 FMin, 0 FMax |

## Tests
| suite | before | after |
|---|---|---|
| listtest (new) | - | **632 of 632** |
| fntest | 1852 of 1852 | 1852 of 1852 (expected values changed, below) |
| fndisttest | 1815 of 1815 | 1815 of 1815 (one rule changed, below) |
| ux2test | 128 of 128 | 128 of 128 (3 frames written again, below) |
| every other line of baseline.txt | | unchanged, run.sh: ALL AT BASELINE |
| tooltest 340, fbtest 130, castest 3000, inttest 84, trigtest 48, ineqtest 33, simulttest 12, odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8 | | unchanged |
| formtest | 402 of 402 | 402 of 402 (one screen hash written again, below) |
| costtest | | 430 keys, 0 slower; --check 459 of 459 frames the same |

- **listtest.py**: 109 fixed value cases (every function of Catalog > Statistics, the manual's examples, the answers read off
  the real OS), 397 random cases against Python (300 list expressions, 97 stores and elements through the variables), 60 SolveN lists
  against numpy's roots, the random lists, 43 real-OS frames, the Catalog / VARIABLE routes, and the shared store
  (stored in Calculate → seen in the List Editor; typed or changed in the List Editor → read in Calculate).
- **Sanitizer runs** (address + undefined): listtest 632 of 632 on that build; 400 random key sequences in Calculate with
  the list keys; 1,500 random evaluator lines; another 6,000 lines on the plain build. No failures.
- **Expected values changed because they are lists now:** fntest: the SolveN cases, the FMin / FMax cases and the counted
  random functions are checked on the list's first element (`first()` / `value()` in fntest.py); `SolveN(x²+1)` and
  `SolveN(1/x)` expect "No Solution" instead of the error; `RanSamp#(1,2)` expects "Input value must be a list".
  fndisttest: the rule `BinomialPD(5,0.5)` = error became `BinomialPD(5,0.5)` then `List Ans[1]` = 0.03125.
- **Golden screens written again after looking at them** (tall braces round a CAS solution set, an extras screen in each
  case): ux2_frames/solve-surd.png, eq-solve-trig.png, eq-solve-circle.png; formtest_screens.txt: letters_working.

**CGOS.g3a:** 1,007,012 (REPORT-hist1's figure for this starting commit; I did not rebuild it) → **1,026,936 bytes**
(+19,924). The calculator build succeeds with no " error". Nothing was run on a real calculator.

## Checked against the real OS (emulator, 1 Dec 2026)
Pixel exact (0 pixels apart from the blinking cursor): the literal typed; its answer; "List Ans+"; list + number; store;
element read; No Data; the wide answer with its arrow, highlighted, scrolled once and twice, and left scrolled; 20
elements on the line; 21, 22 and 40 elements as "List Result"; the Ans window at the top, scrolled, and at the last
element; tall braces typed, answered and highlighted; Dimension ERROR and the cursor after it; "Input value must be a
list"; both Invalid Type popups; SolveN typed, its list with roots, "No Solution"; FMin = {1,−1}.
Values seen on the OS and matched: Mean({1,2,4}) = 2.333333333, Median({1,2,4}) = 2, Fill(9,List 1) = {9,9,9},
Dim(List 1) = 3, SolveN(x²−5x−6) = {−1,6}, {1,2,3}÷3 as decimals, {½,√2,π} kept exact.

## NOT VERIFIED / not exact
- **Not exact, in the test with an allowance:** (1) the two warning-popup frames differ by 8 pixels (the OS leaves the
  cursor drawn under the dimmed popup); (2) when the history has scrolled past a line with tall braces, the lines rest 1
  to 3 rows off the OS (frames b4a, b6 by shape; b4, h3, h4, k6 within 10 to 40 pixels at the cut top line); (3) back from
  the Ans window with the history scrolled, everything is 1 row lower than the OS (e7). The unscrolled screens are exact.
- **The inline limit** is taken as 20 elements (20 inline, 21 in the window, seen with whole numbers). The manual says
  "256 bytes": lists of long decimals or fractions may switch at another length.
- **Guessed:** the wide answer's last scroll stop and whether a scrolled answer with fractions cuts mid-glyph; FORMAT on a
  list answer (it toggles every element between exact and decimal here); x! typed first after a list answer (gets plain
  Ans); `List 27` and an unknown sub-name (Syntax ERROR); `Dim(5)` ("Input value must be a matrix or vector", matrix.c's);
  a list mixed with a matrix (Invalid Type); a complex element stored (Non-Real ERROR); Seq with a 0 or backwards step
  (Argument ERROR); storing past the element after the last (Dimension ERROR); Fill on a literal (Argument ERROR);
  Percent of a list that sums to 0, StdDev of one value (Math ERROR); Mean and Median with a frequency list of
  non-whole numbers; RanSamp#'s rules; Mat→List on a vector.
- **SolveN:** the warning is shown after every search without limits (seen for x²−5x−6, x²−2, x²+1) and, with limits,
  only when more than ten solutions were found (not seen on the OS). Which ten the OS keeps of an endless set
  (`SolveN(sin(x))`: here the ten nearest 0) is not checked. A SolveN inside a SolveN is refused (the outer one then
  answers "No Solution"): my guard against 2300 × 2300 samples.
- **FMin / FMax's second element** is the function at the rounded x, rounded the same way: matches the OS's {1,−1} and the
  manual's {0,0}, not checked further.
- **List "SUB"** is compared byte for byte with the stored sub-name; only read in the code, never run on a screen.
- **The Ans window:** LEFT / RIGHT (they move like UP / DOWN here), AC and HOME (they close it; HOME does not go home).
- **Speed on the calculator:** SolveN now always samples its whole range (it used to stop at the first solution), so it
  takes up to about twice as long as before. Not timed on a calculator.
- A list's exact elements (½, √2) are kept beside the stored doubles in RAM only, as C5 does for matrices: after a
  restart a stored ½ shows as 0.5.

## Lines added to files outside my own (fn_list.c, fn_list.h, tests/listtest.py, tests/list_ref/)
All are marked `LST1` in the code.
- **eval.h:** `EV_NEEDLIST` in the error enum; `int ev_error(void);`.
- **eval.c:** include fn_list.h; one list line each in v_add, v_neg, v_mul, v_div, v_pow; `ev_error()`; `inject` / `ninject`
  and the first line of `args()`; `ev_again()` and the list hook at the top of `primary()`; `fn_at` and the list line after
  a built-in function's values; `name_at` and the `lst_call` line for registered functions; `fact_of()`, `ev_busy`, and the
  list line in the x! loop; the list line for registered postfix operators; `'{'` in `starts_value`; the list lines in
  `infix_level` and in `term()`; the EV_NEEDLIST text in `ev_message`; `lst_store` tried before `mat_store` in `ev_line`;
  `ev_busy` around `expr()` in `ev_line` and `ev_value` (a nested ev_value, as SolveN and FMin make, no longer frees the line's lists and
  matrices. I met this as a wrong FMin list; by my reading of the code `Mat A+Solve(…)` could reach the same freed memory
  before, but I did not reproduce that).
- **evext.c:** evx_list's weak stub became a declaration.
- **matrix.c** (outside the brief's list, three small edits): include fn_list.h; `mat_finish` calls `lst_ans` (it stored a
  list's first two elements, reading past a one-element list); `mat_show` hands a list to `lst_show`.
- **math2d.h / math2d.c:** `TOK_LIST` and its two table rows; `BRACE_UP` / `BRACE_DOWN`; `brace_of`, `brace_span`,
  `tall_brace` before `m2_draw` and the brace block in its IT_CHAR case; `m2_ink_up`: a line with braces keeps its full
  height.
- **varmenu.c** (outside the brief's list): VARIABLE > List inserts TOK_LIST + the number (or TOK_ANS), 3 lines.
- **calc.c:** include fn_list.h; `int rscroll` at the end of `entry_t`; `list_line()`; one line in `term_rows`; `LIST_END`,
  `list_scroll_max`, `list_marker`, `list_row` before `draw_typing`; in `draw_screen` the "No Solution" offset line and the
  `list_row` block; in `auto_ans` the `lst_insert_ans` line (a function HIST1 changed: one `else if`, nothing else); in
  `evaluate` the `lst_big` line for the window; in `execute` `mat_ui_window` → `lst_window`; in the key loop the LEFT / RIGHT
  block for a lit list result and the `lst_big` line before the matrix window. hist_postfix_ans and the other HIST1
  functions are untouched.
- **fn_solve.c:** includes; `solve_n` → `solve_n_scan` collecting every root (the `ROOT` macro, a second bisect for two close
  roots), the warning, "No Solution", the list; the `solve_n` wrapper; `extreme()` answers {x, value}.
- **fn_prob.c:** include; `fn_uniform()`; `ran_list` answers a list; `counted()` and one line each in ran_int, ran_norm,
  ran_bin. (RanSamp# itself is in fn_list.c.)
- **fn_dist.h / fn_dist.c:** `text` in `dist_warn_t`; the Binomial list in `run()`; the message line, the loop condition and
  the reset in `dist_warning_show`; `text = NULL` where the discrete-inverse warning is set.
- **tests:** baseline.txt (+listtest 632 632); fntest.py (`import re`, `first()`, `value()`, one line in `check()`, three
  expected values); fndisttest.py (one rule); README.md (a section appended); the four golden files named above.

## Left
- The 1 to 3 row offsets of a scrolled history with tall-brace lines, and the 1 row after the Ans window (above).
- x̂ / ŷ and the statistics variables (evx_stat); list formulas and linked sort belong to st3.
- The exact "256 bytes" rule for lists that are not short whole numbers; FORMAT, x! and the last scroll stop on the OS.
- A costtest sequence for the scrolling result line (no new menu was added, so none was required).

## Emulator
Seven sessions, all in Calculate, started with HOME 1 BACK BACK DOWN TOOLS 3 1 (history deleted each time: mine and
whatever was there). The emulator is still in the US region. I stored to List 1 ({1,2,3}, then Fill made it {9,9,9}):
List 1 of the emulator's shared store now holds {9,9,9}. No settings were changed.
