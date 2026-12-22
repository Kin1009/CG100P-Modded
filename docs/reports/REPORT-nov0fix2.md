# REPORT nov0fix2: the question's words lead to the right tool (6 Dec 2026)

Brief: critiques/nov0.md problem 2 (11 marks: Q6, Q14a, Q14c(i), Q16, Q10a, Q12a) and Sayer's "too many commands / cut-off entries".
North-star order 2, rule 2 (one way per task; the search lists a setup screen, not its typed command). Branch nov0fix2 from main 62ddbc2.
Inbox: ~/dev/cg100/inbox-nov0fix2.md did not exist at any check (start, before tests, before finishing): no notes acted on.

## What changed, key by key

All paths start at HOME with + on, Degree (`SIM_APP=os`), `1` opens Calculate, `SHIFT CATALOG` is the search.

### 1. dy/dx (Q6)
- diff()'s description is now **"dy/dx: Differentiate"** (was "Derivative f'(x)"). It shows in full next to "diff()". The brief's longer "dy/dx: differentiate (chain, product, quotient rule)" does not fit a search row, so the words went into its keywords instead.
- diff() is listed **first** for dy, dx, chain, rule, product, quotient, derivative, differentiate, differentiation, and for word pairs like "chain rule" (a small "leads" table in catalog.c).
- derates() lost its "chain rule" keywords.
- Keys `1 SHIFT CATALOG POW MINUS EXE LPAR XTT POW 3 RIGHT PLUS 5 XTT RPAR POW 7 RIGHT EXE` give 7(3x²+5)(x³+5x)⁶. TOOLS 5 then shows "Chain rule: u=x³+5x, du/dx=3x²+5, dy/dx = dy/du × du/dx".
- `1 SHIFT CATALOG SQRT SIN XTT COS 8` ("chain") lists diff() only.
- Not done: the optional implicit() hand-over (see Left).

### 2. Numerical methods (Q14a, Q14c(i), Q16)
- The search now lists Equation > Numerical Methods' own screens. EXE opens the form, the same one as Equation > Numerical Methods:
  - "Sign Change  Equation"
  - "Fixed-Point Iteration  Equation"
  - "Newton-Raphson  Equation"
  - "Trapezium Rule  Equation"
- signchange(), fixedpt(), newton() and trap() are out of the search. They stay in Catalog > Calculus and can still be typed. Typing their names (e.g. "fixedpt", "trap") finds the screen.
- Words match by stem:
  - "iterative" and "iteration" both give Fixed-Point Iteration first.
  - "sign" and "change of sign" give Sign Change.
  - "differentiate" finds "differentiation".
- Novice keys:
  - `1 SHIFT CATALOG MUL COS COMMA 8 EXE` opens Sign Change. With f(x)=x³−e^(6−2x), 0, 4 it gives f(0)=−403.4287935, f(4)=63.86466472, "a root lies in 0<x<4".
  - `1 SHIFT CATALOG COS DIV SQUARE 6 XTT DIV COS 2 SQUARE EXE` opens Fixed-Point Iteration. With g(x)=3−3/2 ln(x), x1=4 and Steps 3 it gives x2=0.9205584583, x3=3.12416216, x4=1.291250792.

### 3. Trapezium Rule from a table (Q16)
- The Trapezium Rule form has a second input, **y values=**, under f(x). Both are optional: one of them is filled in.
- a=/b= are now **From=/To=** (rule 3). Strips is used only with f(x); with y values it is one fewer than the number of values.
- The result lists:
  - **h=0.4**
  - the rule with the numbers, **0.4/2(-3+0+2(-2.943-2.752-2.353-1.572))** (wrapped over two lines)
  - **Estimate=−4.448**
  - when the estimate is negative, "Below the x-axis: Area=|Estimate|" and **Area=4.448**
- The f(x) route also gets the substituted line, with 4 s.f. values, e.g. 0.25/2(0+1+2(0.5+0.7071+0.866)).
- Typed: `trap({y0,…,yn},from,to,n)`. The 4th argument must be one fewer than the count, so trap() still has one argument form for its hint and check.
- Keys: `1 SHIFT CATALOG DIV 6 XTT 4 SQUARE 0 COS 1 7 EXE DOWN`, then `-3,-2.943,-2.752,-2.353,-1.572,0 EXE 0 EXE 2 EXE EXE EXE`. The values are typed with MINUS, DOT and COMMA; no braces are needed.

### 4. Arithmetic / Geometric Series fields (Q10a)
- Arithmetic rows are now **First term a, Difference d, Terms n, Last term, Sum**.
- Geometric rows are **First term a, Ratio r, Terms n, Last term, Sum, Sum to infinity**.
- The Working and messages keep the letters (Arithmetic: a, d, n, l, S; Geometric unchanged), so the method lines stay short.
- When the last term is given, the Arithmetic form now uses S=n/2(a+l) first (a new "=" guard on its equation: used only when that field was given).
- The result tab shows the line **S=n/2(a+l)=300/2(-7+32)=3750** in blue under the results. The Working page has the same steps.
- Keys (critiques/nov0/q10a.keys; the brief's copy had "aritmethic", a typo): `1 SHIFT CATALOG XTT 6 COS DIV SIN 7 SQUARE DIV COS SQRT EXE MINUS 7 EXE DOWN 3 0 0 EXE 3 2 EXE DOWN EXE` give Difference d=0.1304347826, Sum=3750 and the line. The field order did not change.

### 5. Periodic sequence (Q12a)
- "Behaviour of a sequence" (the red-triangle popup that only gave directions) is replaced by **"Sequence Behaviour  Recursion"**. EXE opens the Recursion app itself. Leaving it goes HOME, as the other screens opened from the search do.

### Removed from the search (still in Catalog > their category)
- Two-way ANOVA results: pa, Fa, Adf, SSa, MSa, pb, Fb, Bdf, SSb, MSb, pab, Fab, ABdf, SSab, MSab, Edf, SSe, MSe.
- a…e (Regression); Ply Coef/Result, Sim Coef/Result.
- Every unit conversion ([dyne], [kgf], …) and "Degs Mins Secs".
- The duplicates of setup screens: showthat(), binomial(), smallangle(), signchange(), fixedpt(), trap(), newton().
- series() and the "Maclaurin Expansions" entry (Further Maths).
- How it is done: a generated bitmap `cat_nosearch` (tools/mkcatalog.py), so the Catalog's lists are untouched.

### Off-topic matches gone
- Keywords now match only:
  - a whole word,
  - the same stem,
  - or the start of a word when the query has 5+ letters,
  - never the inside of a word.
- So:
  - "sign" no longer finds binomtest (significance).
  - "sec" no longer finds dsolve2/dsolvec (second) or vmeet (intersect).
  - "arith" no longer finds the log commands (logarithm).
  - "tangent" no longer finds the cot hint (cotangent).
- leastn lost "smallest"; derates lost "chain rule".
- Binomial Expansions is listed before Small Angles for "expansion", and "coefficient" lists Binomial Expansions and binterm().

### Nothing cut off
- A row too wide for "label  name" shows the row's name alone (Casio's own name, e.g. "Inverse Binomial Cumulative Dist").
- CG100+ names shortened to fit with their label: trigexact "Exact sin, cos, tan", quadtp "Quadratic: Vertex", vpgram "Parallelogram Corner", cexample "Counter-Example", nproof "Proof: Odd, Even", seriesx "Series: Known Results", dsolve2 "2nd-Order DE", dsolvec "2nd-Order DE (Any)", dsolvesys "Coupled DEs".
- Screen labels: "By Parts/By Substitution  Integration"; the 4 numerical screens end in "Equation".
- Query box:
  - takes 30 letters (was 10);
  - DOT types a space (as ALPHA DOT does in Calculate);
  - a long query scrolls, keeping its end in view behind "…".

### Results for the question words (first screen)
| word | first row |
|---|---|
| chain, dy, dx, rule, derivative, differentiate, chain rule | diff()  dy/dx: Differentiate |
| show | Show That  (Start, Target) |
| expansion | Binomial  Expansions, then Small Angles |
| small | Small Angles  Expansions (only) |
| factor | factor(), factorthm(), ! Factorial, GCD (no ANOVA) |
| sign, change of sign | Sign Change  Equation (only) |
| iterative | Fixed-Point Iteration  Equation, then Newton-Raphson |
| trapezium | Trapezium Rule  Equation |
| sec | sec x = 1÷cos x, cosec x = 1÷sin x |
| coefficient | Binomial  Expansions, r, r², binterm() |
| periodic | Sequence Behaviour  Recursion |

## Tests
- **New suite tests/nov0fix2test.py: 136 of 136**, added to tests/baseline.txt.
  - 14 novice paths from HOME, answers and method lines (SIM_TEXTLOG + SIM_MATHLOG).
  - 18 question words: query shown in full, the right tool first, more rows on the first screen, none of the removed entries.
  - The whole list (empty query, 150 PGDOWN): no row cut off and no removed entry.
  - 18 more words: no row cut off.
  - The long query scrolls.
  - + off: SHIFT CATALOG does nothing, and 10 Casio Catalog frames have the same hash as main's build (hashes recorded with NOV0_SIM=main's sim).
- **tests/run.sh: all 48 suites at baseline.** The ones touched: uxtest 513/513, ux2test 134/134, worktest 87/87, tpl1test 141/141, ux6test 944/944, pfix1test 67/67, pfix2test 111/111, pfix3test 72/72, pfix4test 106/106, ux8test 114/114, as2test 43/43, catalogtest 655/657 (its baseline), puttest 20/20.
- Outside run.sh:
  - tooltest 340/340.
  - formtest 481/486. main is also 481/486: the same 5 screens (typing, typing_tall_top, typing_tall_bottom, loss_letters_form, slope_filled) fail on main, and their hashes were left as they were.
- Calculator build: `./build.sh cgos` 0 errors, CGOS.g3a 1359104 bytes.

### Tests rewritten (same number of cases)
- **uxtest "search finds X by its letters"**: for the 8 removed commands it now checks that their letters list the setup screen and never the command. series() has no screen, so it only checks that series() is gone.
- **pfix1test**: SMALL / ANGLE / APPROX expect "Small Angles  Expansions".
- **pfix4test**: ARITH EXE expects "First term a", "Last term", "Sum".
- **as2test**: Show That HW10 2a goes through the search's Show That form (Start EXE, Target EXE, EXE; TOOLS EXE for the Working).
- **tpl1test, ux8test**: the Trapezium keys and the EXE count take the new y values field into account.
- **ux6test**: expects the new dsolve2/dsolvec/dsolvesys names.
- **worktest**: Arithmetic Working uses l and S.

### Reference frames re-recorded, with the reason
- **uxtest search-normal**: Casio's long rows show their name alone instead of a cut label. The search-open entry passed without a change.
- **ux2test help-first, help-shift-tools, help-graph, help-commands, help-end**: the help's command list uses the renamed descriptions. Each page's text is identical to main's (checked by TEXTLOG); only the list's length, and so the scroll bar, changed.
- **tpl1test trapezium setup, descriptions, result**: the new y values field, From/To, and the h / substituted lines.
- **pfix1test SMALL/ANGLE/APPROX**: smallangle() replaced by its screen.
- **pfix2test GF**: [kgf] units are out. **INVERSE, ONE**: Casio rows shown by name, not cut. **RANGE**: nPr (inside "arrangements") is out and the "Range  Graph Solve" entry comes in.
- **pfix4test ARITH**: the log commands (inside "logarithm") are out. **ARITH EXE**: the field names. **GEOM**: rows shown by name, not cut. **TANGENT**: the cot hint (inside "cotangent") is out. **SEC**: Degs Mins Secs, dsolve2, dsolvec and vmeet are out.
- All of these were compared row by row with main's build (/tmp copy of main, git archive) before re-recording.
- **formtest ap_result, gp_letters, desc TOOLS 3 1**: the field names in the question's words.

## NOT VERIFIED
- On the real calculator: nothing was run on the device (not allowed here). Things to check there:
  - the search's new query box (30 letters, DOT space, scrolling);
  - the Recursion app opened from the search and left with BACK/HOME;
  - the Trapezium y values field.
- The width check uses the sim's OS font metrics, the same font as the device's flash, but the device was not looked at.
- Sign Change still rejects the equation as printed (x³=e^(6−2x)); the test types f(x)=x³−e^(6−2x). That input fix belongs to nov0fix1 (printed notation).

## Left
- implicit(Y=f(x)) with y alone on one side does not hand over to diff's form and lines (optional in the brief).
- The S=n/2(a+l) line is drawn on the result tab only for the Arithmetic sum from a, n, l. Other unknowns, and Geometric (a(1−rⁿ)/(1−r)), have their lines in TOOLS > Show Working only.
- Sign Change's fields are still a=, b= (Trapezium now says From=, To=). Renaming them would make Numerical Methods consistent.
- The hints "OK: put it in the Calculate line" and "Calculus: x in radians" (critique's Remove list) were not in this brief; they are untouched.
- Rule check (trial rules):
  - Rule 2 worked well here: listing the screens instead of the commands made every numerical-methods word give exactly one row.
  - One cost: a power user who types "signchange" in the search now gets the form, not the command (it is still typeable letter by letter and in Catalog > Calculus).
