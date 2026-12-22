# REPORT nov3fix1 (6 Dec 2026)

Brief: no wrong answer from the two Equation forms the nov3 novice met (AQA 7357/1 June 2021 Q6a, Q6b, Q8b: 10 marks,
two WRONG answers), and search lists the Trig Solve screen. Inbox (~/dev/cg100/inbox-nov3fix1.md): no notes at any check.

## 0. Merge of nov2fix1 (it was unmerged) + its Sign Change regression
- `git merge nov2fix1`: 3 conflicts. `cgos/src/x_formula.c` resolved as pending-merge-notes.txt says (both
  declaration blocks; nov2fix1's `letter_res = false;`; main's terms block without its letters loop, then nov2fix1's
  Geometric block, kv[] and XF_IN letters loop). `tests/baseline.txt`: both sides (nov2fix1test 36 added; homes4test 368,
  nov2fix1's extra case). `tests/nov0fix2test.py` Q10a: nov2fix1's split line ("S=n/2(a+l)=300/2(-7+32)", "=3750") and
  main's `TOOLS EXE` (the merged TOOLS menu opens on Show Working, nov2fix2's choice).
- Sign Change regression fixed (`x_eqx.c`): an end typed with a decimal point stays a decimal. critiques/nov3/q7a.keys
  now end "Sign change and f continuous, so a root lies in 1.5<x<1.6" (merge said 3/2<x<8/5); π/5<θ<2π/5 unchanged
  (nov2fix1test 36/36).
- run.sh: run in full after the merge AND my changes together (not separately on the bare merge): ALL AT BASELINE.

## 1. Arithmetic Series: a fact for each n (Q6a, was WRONG a=6.333333333, d=-0.4166666667)
Rows now (same form, no new section): First terms=, First term a=, Difference d=, **nth term: n=**, **nth term=**,
**Sum Sₙ=**, **Sum Sₙ: n=**, **2nd series a=**, **2nd series d=**. The sum's value stays the 5th row (where "Sum" was)
so today's keys and nov2's Q9c keys put their sum in the right row; its own n follows it.
- Acceptance keys: `1 SHIFT CATALOG {arithmetic series} EXE DOWN DOWN DOWN 9 EXE 3 EXE 4 2 EXE 2 1 EXE EXE EXE EXE`
  (nth term: n=9, nth term=3, Sum Sₙ=42, Sum Sₙ: n=21, EXE past the 2nd series rows to Execute) →
  **First term a=7, Difference d=−1/2** (exact, 2D fraction), then u₉=a+8d=3, S₂₁=21/2(2a+20d)=42, a+10d=2, 2d=−1,
  d=−1/2, a=7 (result tab scrolls; TOOLS EXE = Show Working has the same lines).
- Today's keys `... DOWN DOWN DOWN 9 EXE 3 EXE 4 2 EXE EXE`: 42 lands in Sum Sₙ, the cursor waits on "Sum Sₙ: n";
  EXE on to Execute → "Missing Value / Sum Sₙ: n". 6.333333333 never appears (tested).
- Rules: a sum is never taken at the term's n unless its own n says so (Sum given, its n empty, nth term n given →
  Missing Value). Different n with both facts → the exact solve above (even sum n: 2a+9d=…, the doubled term line,
  then kd=…). Facts that can't be used together: "No Solution / The term and the sum don't fit together"; the same
  equation twice: "Not enough values / … give the same equation"; a or d typed as well and disagreeing: says which.
  a and d known with both n: uₙ and Sₙ at their own n. Sum Sₙ: n alone: the sum at that n, no nth term shown.
  Sum Sₙ: n not whole: Range ERROR. Both n empty: the Formula Solver as before (one n: Q10a, Q9c still work).

## 2. 2nd series and Tₙ = Sₙ (Q6b, was "Not enough values")
- Keys: the Q6a path, then `BACK UP UP MINUS 1 8 EXE 3 FRAC 4 EXE EXE` (BACK to Setup lands on Execute; UP UP =
  2nd series a) → **n=41** first, then the Q6a lines and Sₙ=n/2(14−0.5(n−1)), Tₙ=n/2(−36+0.75(n−1)),
  Sₙ=Tₙ: n=0 or n=41, n=0 rejected (no terms), n=41.
- a=7, d=−1/2 typed directly: `1 SHIFT CATALOG {arithmetic series} EXE DOWN 7 EXE MINUS 1 FRAC 2 EXE DOWN DOWN DOWN DOWN
  MINUS 1 8 EXE 3 FRAC 4 EXE EXE` → n=41 and the same lines.
- One 2nd-series row only: Missing Value (the other). Same d: "Sₙ=Tₙ only at n=0: no n>0 makes them equal". A non-whole
  or negative n is said plainly, never offered as the answer.

## 3. Trig Solve with a range in π (Q8b, was WRONG "No Solution")
- Keys as the novice typed them: `2 DOWN DOWN DOWN EXE 9 SIN SQUARE SHIFT 2 PLUS SIN 2 SHIFT 2 SHIFT LPAR 8 EXE 0 EXE 2 SHIFT 7 EXE EXE`.
  A From or To with π means radians for this solve: the From/To rows show "rad" (not °), an empty To is 2π.
  Result: θ=1.11 rad (63.43°), θ=1.82 rad (104.04°), θ=4.25 rad (243.43°), θ=4.96 rad (284.04°); the Working's last
  row θ=1.107148718, 1.81577499, 4.248741371, 4.957367644 (the exact forms (π−sin⁻¹(4/5))/2 … above it).
- Every root shows the other unit (smaller font, so a row never runs off the right edge): Degree θ=63.43° (1.11 rad);
  exact roots exactly: 30° (π/6 rad), π/6 rad (30°). A decimal root is shown to 2 dp in the result (it was 10 digits);
  the Working keeps every digit. FORMAT on an exact root's decimal drops the bracket (0.5235987756 rad fits).
- + off (SIM_VANILLA=1): Equation has no Trig Solve (Casio's menu, DOWN×3 wraps to Simultaneous); all of this is
  behind os_extras.

## 4. Search: the Trig Solve screen, not trigsolve()
- "Trig Solve  Equation" is a search screen (words: solve trig trigonometric trigonometry interval sin cos tan theta
  trigsolve); EXE opens Equation > Trig Solve on its Eq row. trigsolve() is out of search (tools/mkcatalog.py nosearch,
  regenerated catalog_data.h); it stays typable from the Catalog.
- Acceptance keys (same keys after the search as the brief's): `1 SHIFT CATALOG {solve in the interval} EXE 9 SIN SQUARE
  SHIFT 2 PLUS SIN 2 SHIFT 2 SHIFT LPAR 8 EXE 0 EXE 2 SHIFT 7 EXE EXE` → θ=1.11, 1.82, 4.25, 4.96 rad.
- "solve in the interval", "trig", "interval", "solve cos", "trigonometric", "trigsolve": Trig Solve first. A query with no
  trig word ("solve", "solve the equation") keeps SolveN()/solve() first and lists Trig Solve after them, so a
  polynomial is not sent to a 0..360 search. "TRIGE" (trigexact's letters) still lists trigexact() first.

## Removed
- trigsolve() from search results (the Trig Solve screen takes its place; uxtest's GONE list checks it, nov0fix1's Q5
  case now checks the screen route).
- The decimal a/d results for the two-fact case (exact −1/2 now). See Left for the one-fact Solver path.

## Tests
- New tests/nov3fix1test.py: **41/41** (Q6a today/acceptance/Working/consistency/even n/known a,d/range; Q6b both
  routes and edge cases; Q8b setup, result, Working digits, right edge, Degree and exact rows, + off; search 9 cases;
  rechecks: nov2 Q12b θ=135° (3π/4 rad), Q9a x=5, Q9c N=133, Sign Change 1.5<x<1.6). Added to baseline.txt.
- Rewritten for moved rows / the removal, same case counts: nov0fix2test 136/136 (Q10a keys EXE past the new rows, row
  names), nov2fix2test 35/35 (EXE counts 6→9, Q9c +3 EXE, labels; Geometric cases DOWN DOWN past nov2fix1's Σ rows —
  a merge fix), nov2fix1test 36/36 (Q9c +3 EXE, "nth term"), pfix4test 106/106 (row names), nov0fix1test 37/37 (Q5: the
  screen route), uxtest 513/513 (trigsolve in GONE).
- Reference frames re-recorded (SIM_VANILLA=1 SIM_RAD=1 --update), each looked at:
  tpl1 trig-result-{sin2x=cos-x, rejected-0-and-360, rejected-FORMAT, theta--180-to-180, Radian-exact,
  Radian-decimal}: every root now carries the other unit and decimals are 2 dp (item 3); pfix4
  search-ARITH-EXE-the-form-opens: the renamed rows (item 1).
- tests/run.sh, all 62 suites: **ALL AT BASELINE** (puttest 20/20 after the build). formtest (not in run.sh): engine
  278/278; its screen frames 311 of 486 overall, failing across forms this job never touched (wall, vcircle,
  collisions...), so stale before this job: not re-recorded.
- Build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, 0 warnings, CGOS.g3a 1,427,288 B.

## NOT VERIFIED
- Nothing on the real calculator (not touched, per the brief).
- formtest's screen frames, including ap_result (stale suite, see above).
- run.sh on the bare merge before my changes (only after them).

## Left
- The one-fact Formula Solver path still shows a non-terminating a or d as a decimal (Q10a: d=0.1304347826, exactly 3/23).
- Old key paths that ended "Sum … EXE EXE" now need three more EXE (or NEXTTAB) to reach Execute (nov2's Q9c keys);
  Casio's EXE flow kept rather than skipping rows.
- "nth term" names Q10a's "last term" less directly than "Last term" did.
- A 2nd series whose a, d come from the one-n Solver (e.g. first term and last term given) says Missing Value: type a, d.
- Subscripts like S₂₁ draw with a gap (the OS's subscript 1 is on another page; sub_num, as nov2fix2's N line).
- Trig results are 2 dp as the brief asks; a question wanting 3 s.f. or 1 dp reads it from the 2 dp value (rare double
  rounding, e.g. 63.449 → 63.45 → 63.5); the Working has every digit.

## Rule note
- Rule 2 + stem matching: a screen whose label word is a stem of a command's name ("Trig" vs "trigexact") jumps above
  that command when its letters are typed; I fixed this one case, a general rule in search would be better.
