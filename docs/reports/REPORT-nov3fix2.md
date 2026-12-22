# REPORT nov3fix2: gradients "at P", the quotient rule derivations, Fixed-Point's interval

Brief: critiques/nov3.md problems 3, 4 and 6 (AQA 7357/1 June 2021 Q12a, Q14a, Q10a, Q7d: 10 marks, plus a WRONG diff of an equation).
North-star order 1 (the wrong answer) first, then rule 4 (method lines). No new screen: one optional argument on two commands,
result lines, one search rule. Inbox (~/dev/cg100/inbox-nov3fix2.md): missing at every step, so no notes acted on.

## What changed, key by key (from HOME, + on, Degree; SIM_APP=os)

### 1. WRONG ANSWER: diff() of an equation (Q12a wrong turn 2)
- `1 SHIFT CATALOG {dy} EXE LPAR XTT PLUS ALPHA MINUS RPAR SQUARE SHIFT LPAR 4 ALPHA MINUS PLUS 2 XTT PLUS 8 EXE`
  - Before: diff((x+Y)²=4Y+2x+8) = 0, Working "Standard result".
  - Now: Math ERROR "An equation in x and y: / implicit() differentiates it". It never prints 0.
- gradpt() with an equation (wrong turn 1), `{gradient of the curve}` then gradpt(equation, −3/2): before, "gradpt(f, k): the points
  where dy/dx = k"; now the same message as diff.
- Search "gradient of the curve" lists implicit() **first** (Tangent to y=f(x), Tangent: parametric, Lines and Points, gradpt()
  follow). It is a rule that needs both words, "gradient" and "curve" (catalog.c topic_all), so "gradient of C" (Q14a) still
  lists paramdiff() first, and "area under the curve" is unchanged. "dy" keeps implicit() 3rd, so the brief's DOWN DOWN keys stand.

### 2. implicit() and paramdiff() "at" a point (Q12a, Q14a)
- Both take an optional last argument "at": a point (4,0), x=…, T=… (paramdiff), or y=0 / x=0 (on an axis).
  The hint line reads "at: like y=0 (meets the x-axis) (can leave out)"; it ends at x=320 of 384.
- Q12a: `1 SHIFT CATALOG {dy} DOWN DOWN EXE LPAR XTT PLUS ALPHA MINUS RPAR SQUARE SHIFT LPAR 4 ALPHA MINUS PLUS 2 XTT PLUS 8 COMMA ALPHA MINUS SHIFT LPAR 0 EXE`
  - Answer: −3/2 (the grey "TOOLS: Working" row under it).
  - TOOLS EXE (Working), after today's differentiation lines: "y = 0: x² = 2x+8", "x = 4 or x = −2", "Positive x-axis: P = (4, 0)",
    "dy/dx at (4, 0) = (2−8)/(8−4) = −3/2", then "(−2, 0), negative x-axis: dy/dx = −3/4".
    The last line is there in case a question means the other crossing, so the novice is never shown only the positive one.
  - On an axis with exactly one positive crossing, that one is the answer. With several points and no axis (x=4: y=0 or y=−4),
    every point gets its own gradient line and the answer is the list {−3/2, −1/2}.
  - A point not on the curve says "That point is not on the curve". 0 on the bottom says the tangent is upright.
- Q14a: `1 SHIFT CATALOG {gradient of c} EXE ALPHA DIV SQUARE PLUS ALPHA DIV COMMA 4 ALPHA DIV SQUARE MINUS ALPHA DIV POW 3 RIGHT COMMA ALPHA MINUS SHIFT LPAR 0 EXE`
  - Answer: −16/9.
  - Working: "dx/dt=2T+1", "dy/dt=−3T²+8T", "y = 0: −T³+4T² = 0", "T = 0 or T = 4", "T = 0: x = 0", "T = 4: x = 20 (positive)",
    "dy/dt = 8(4) − 3(4)² = −16", "dx/dt = 2(4) + 1 = 9", "dy/dx = −16/9".
  - T=2 gives 8(2)−3(2)²=4, 2(2)+1=5, 4/5. A point (6,8) gives "T = 2 gives (6, 8)" and the same lines.
- Without the extra argument both give today's answers and lines. The one change: implicit()'s Working no longer has the
  "Stationary points: dy/dx = 0 …" line, which was never asked for (brief: Remove). statpts() keeps it.

### 3. The quotient rule derivations (Q10a)
- `1 SHIFT CATALOG {quotient rule} EXE TAN XTT COMMA XTT EXE TOOLS EXE`: the answer is still 1/cos(x)². The Working is now
  "tan(x)=sin(x)/cos(x)", "Quotient rule: u=sin(x), v=cos(x)", "du/dx=cos(x), dv/dx=−sin(x)", "dy/dx=(v du/dx − u dv/dx)/v²",
  "=(cos(x)×cos(x)−sin(x)×(−sin(x)))/cos²(x)", "=(sin²(x)+cos²(x))/cos²(x)=1/cos²(x)", "=sec²(x)".
  Before, it was "Standard result" and "Calculus: x in radians".
- sec, cosec, cot, typed by name: the same pattern with 1/cos x, 1/sin x and cos x/sin x, ending "=sec(x)tan(x)",
  "=−cosec(x)cot(x)" and "=−cosec²(x)". (cot had the bare u, v, du/dx, dv/dx lines and no result before.)
- Show That (critiques/nov3/q10a.keys, try 2: Start diff(tan x, x), Target sec²x): "Shown". Its Working is the derivation above,
  ending "=sec²(x)", then "As required". It no longer ends "=1/cos(x)²".
- "Calculus: x in radians" is removed from diff's Working and from under every typed command's answer (paramdiff, implicit,
  dsolve, series, meanval…), and from the Equation forms that copied it.
  - Kept: the numeric templates (∫dx, d/dx in Degree, ex1test/ux7test "int deg", "ddx deg") and the graph readouts.
    There the VALUE differs from what Casio shows in Degree, so the note explains a number; removing it would read as a wrong answer.

### 4. Fixed-Point: the interval (Q7d)
- critiques/nov3/q7c.keys (last line): the result screen shows x₁..x₅, then **"x₃, x₄: root in 1.574≤x≤1.575"** on the last
  visible row (ends at x=292). "converges" and "cobweb" follow when you scroll down.
- How: the first two values next to each other that lie within one 0.001 step (or straddle one boundary). The step is chosen by
  x − g(x) changing sign at its ends, so a staircase iteration, where the root is not between the values, is never given a wrong interval.
  - Staircase test: g=(x+2)/3, 8 steps → "x₇, x₈: root in 1.000≤x≤1.001" (the root is 1).
  - tpl1's x³−2x−5 case → "x₄, x₅: root in 2.094≤x≤2.095" (the root is 2.09455).
- Wording: the brief's "x₃, x₄: the root lies in 1.574 ≤ x ≤ 1.575 (width 0.001)" wraps to a second row on this screen. That
  row is hidden under the soft keys when there are 5 values, so I shortened it to fit one row. The bounds show the width.

## Tests
- New: tests/nov3fix2test.py **35 of 35**, added to baseline.txt.
  - It replays every path above from HOME (SIM_APP=os) and checks the answers and the Working lines in order.
  - diff of an equation never shows "=0" or "Standard result". The hint lines, answers and the Fixed-Point row are checked for
    x + width ≤ 384.
  - Without "at", today's results are checked. Search "gradient of the curve" lists implicit() first, "gradient of c" lists
    paramdiff() first, and "dy" keeps implicit() 3rd.
- tests/run.sh: every suite is at baseline. Counts that went up: ux6test 944 → 948 (the new hints) and uxtest 513 → 515. I put
  both into baseline.txt; both pass in full.
- puttest was 19/20 in the first full run because CGOS.g3a was not yet built (a known quirk). After ./build.sh cgos it is 20/20.
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos` gives 0 errors, CGOS.g3a 1436568 bytes.

### Old suites rewritten (same case counts) and frames re-recorded, with reasons
- ux7test: "dsolve Deg: radian note" now checks the note is absent. "de first order deg" checks absence too; its frame was re-recorded
  (only the "Calculus: x in radians" row is gone).
- pfix4test: "Q11a implicit" checks there is no Stationary points line (statpts' cases still check it). The frame "Q11a implicit
  Working" was re-recorded: the same rows, a shorter scrollbar thumb.
- nov2fix2test: "Q15 [W]" now checks cosec θ by the quotient rule (u=1, v=sin θ … "=−cosec(θ)cot(θ)", the same last line as
  before) and no radians line. "Q15 Show That" checks "cosec(θ)=" instead of "Chain rule".
- tpl1test: the "fixed point result" text is now the interval row, which sits where "converges" was. Frame re-recorded (viewed).
- cqtest_expected.txt: diff(tan/sec/cot/cosec) golden Working replaced by the derivation lines; their answers are unchanged.
  Only those 4 lines changed.
- ux6test_hints.txt: implicit and paramdiff gain their "at" hints (+2 cases). ux2test help-commands: re-recorded. Only the
  scrollbar thumb moved (pixels 380-383 × 93-102), because the list is two hint lines longer.

## NOT VERIFIED
- Not run on the real calculator or the emulator (the brief said not to touch the calculator or USB). Sim only.
- sec and cosec, typed by name, now take the quotient-rule route, as the brief asks. Before, nov2fix2 gave them the chain rule
  (y=(sin θ)⁻¹ …) for AQA Jun22 Q15a(ii). The last line, "=−cosec(θ)cot(θ)", is the same. I did not re-check that paper's mark
  scheme to see whether it names a rule. 1/sin x typed as a fraction keeps the chain rule.
- paramdiff writes T, not the question's t, as everywhere else on that command ("y = 0: −T³+4T² = 0", in descending powers
  as the Working shows every polynomial). The brief wrote "4t² − t³ = 0".
- The Fixed-Point wording is shortened (see 4).

## Left
- "gradient of C" still lists cot(), cosec() and compsq() below paramdiff() (single-letter "c"; critique clutter, not in this brief).
- implicit() and paramdiff() remain typed commands. The novice reaches them by search, as the brief planned (no new screen).
- With several points not on an axis, the answer is a list of gradients. No "positive" choice is made for y=k with k ≠ 0.
- The rule-feedback question: no rule made things worse here. Rule 7 (less is better) and rule 1 pulled apart once:
  the extra "(−2, 0), negative x-axis" line is there so a question about the other crossing never gets the wrong one.
