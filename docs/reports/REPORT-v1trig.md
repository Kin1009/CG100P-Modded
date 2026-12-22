# v1trig: sec, cosec and cot in the CAS

Branch `v1trig` (worktree ~/dev/cg100-addins-v1trig), from main 31d3a65e. Source: the WhatUSay forum post of 8 Dec, AQA
Year 2 trig; the spec is ~/dev/cg100/TODO.md line 17. No other repo was touched, so there are **no branches in other repos**.
A throwaway detached worktree of main (/tmp/v1trig-main) was used to compare against main, then removed. Nothing was
flashed, copied to a calculator, pushed or published.

**Inbox:** ~/dev/cg100/inbox-v1trig.md did not exist at any check (at the start, before the Catalog work, before the
Working work, and before finishing), so no notes were acted on.

**Checks, throughout:** the sim with the suite env (SIM_VANILLA=1 SIM_RAD=1 SIM_LOWER=0), keys replayed from HOME as a
novice would type them; SymPy (cgos/tests/cqtest and the new test) for every value; `tests/run.sh` **ALL AT BASELINE**;
the calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, "Built target
cgos", CGOS.g3a 1,630,080 B. None of the 19 build warnings is in code this job added (one unused helper of mine,
neg_pow_of, was removed).

How the CAS holds them: sec, cosec and cot have no node of their own. sec u is cos(u)^-1, cosec u is sin(u)^-1, and
cot u is cos(u)·sin(u)^-1, as before. What is new is the way back: a display mode, `cas_show_recip`, that writes those
powers as sec, cosec, cot (and sin/cos as tan). It is on for a line that is diff(, integrate( or simplify(, or that
has sec(, cosec(, cot( or tan( typed in it. A line with none of those shows exactly what it showed before
(`diff(1/cos(x))` gives sec x tan x, because diff( is a calculus line; a line such as factor(sin(x)/cos(x)²) keeps sin and cos).

## 1. Entering sec(, cosec(, cot(

**What was wrong (main).** They could be typed only by searching for them in the Catalog (and evaluated: NOV0FIX1).
Catalog > Algebra and Catalog > All had no row for them, so a novice paging the Catalog could not find them.

**What changed** (tools/mkcatalog.py, regenerated src/catalog_data.h).
- Catalog > Algebra ends with three rows, after Proof: Odd, Even: "sec x = 1÷cos x", "cosec x = 1÷sin x" and
  "cot x = 1÷tan x". EXE types sec() with the cursor inside.
- Catalog > All (with + on): cosec() comes between cos⁻¹() and cosh(), cot() before CrossP(,), and sec() before Seq(,,,,).
  With + off, Catalog > All is the plain OS list, with none of them.
- The search ("sec", "cosec", "cot", "secant", "cosecant", "cotangent") keeps its own rows, so they are not listed twice.
- The rows are not in ALG_ORDER, the command list that uxtest, ux6test and toktest walk. They are appended after it.

**Checked:** v1trigtest section 1 (13 cases: search words, Algebra rows and EXE on them, the All lists, and + off).

## 2. Evaluating, in degrees and radians, with exact values

**What was wrong (main).** Nothing. NOV0FIX1 already gave sec(60)=2, sec(π/3)=2 in Radian, and so on.

**What changed:** nothing. These cases were added to the tests:
- Degree: sec(60)=2, cosec(30)=2, cot(45)=1, cot(90)=0, and cosec(0) is a Math ERROR.
- Radian: sec(π/3)=2, cosec(π/4)=√2, cot(π/6)=√3.
- Through --eval, 20 more exact values in both modes, including sec(2π/3)=−2, cot(3π/4)=−1, cosec(60)=2√3/3, and
  ERROR at sec(90) and cosec(180).

One case was deliberately left alone: sec(π/3) in **Degree** gives 1.000167…, with no note. This is the same as the OS's
own sin(π/3) in Degree (docs/shots/v1trig/secpi3-degree.png, sinpi3-degree-casio-same.png). It is Casio behaviour, not a CAS
answer.

**Checked:** v1trigtest section 2 (8 key cases) and its exact-value list (20 cases).

## 3. Differentiating and integrating into the textbook forms

**What was wrong (main).** The answers were right, but written in sin/cos:

| typed | main showed | now |
|---|---|---|
| diff(tan x) | 1/cos²x | sec²x |
| diff(sec x) | sin x/cos²x | sec x tan x |
| diff(cosec x) | −cos x/sin²x | −cosec x cot x |
| diff(cot x) | −1/sin²x | −cosec²x |
| ∫sec²x | tan x | tan x (now with the booklet row in the Working) |
| ∫sec x tan x | 1/cos x | sec x |
| ∫cosec²x | −cos x/sin x | −cot x |
| ∫cosec x cot x | −1/sin x | −cosec x |
| ∫tan x | −ln\|cos x\| | ln\|sec x\| |
| ∫cot x | ln\|sin x\| | ln\|sin x\| (by the booklet row, not by substitution) |
| ∫sec x | ln\|tan x + 1/cos x\| | ln\|sec x + tan x\| |
| ∫cosec x | −ln\|1/sin x + cos x/sin x\| | −ln\|cosec x + cot x\| |
| ∫cot²x | **Math ERROR** | −x − cot x |
| diff(tan x / x) | (x − cos²x tan x)/(x²cos²x) | (x sec²x − tan x)/x² |

∫cot²x giving Math ERROR was the only failure: a novice was left with no answer. The rest were right answers in a form
that is not the textbook's.

**What changed.**
- cas_show.c: sin^a cos^b tan^c of one angle is shown as tan/sec or cot/cosec when there is a negative power
  (recip_split). −ln|cos u| is shown as ln|sec u|. In a sum, sec/cosec comes before tan/cot (sec x + tan x), and sums
  in one function keep descending powers. recip_tidy brings a sum over a trig bottom back into sec/tan terms, keeping
  a non-trig bottom such as x² as a fraction.
- cas_int.c: new table entries ∫sin·cos⁻² = sec, ∫cos·sin⁻² = −cosec and ∫cot = ln|sin|. Also cot²u = cosec²u − 1
  in trig_rewrite, which fixes the ∫cot²x Math ERROR.

**Checked:** in v1trigtest:
- The 12 listed results:
  - the answer as drawn on screen (section 3);
  - the formula the test prints, checked equal to SymPy's at 7 points.
- 60 more commands (chain rule, powers, products, quotients, e^x sec x, ln sec x, ∫sec 2x, ∫cot(x/2), ∫cot²x and more):
  the drawn value, parsed from the screen, checked equal to the CAS value at several points.

## 4. Identities 1+tan²=sec² and 1+cot²=cosec²

**What was wrong (main).** simplify(1+tan²x) gave 1/cos²x. simplify(1+cot²x) gave 1/sin²x. Trig Solve rewrote
equations in sec/cosec/cot through sin and cos (cos²=1−sin²). That is right, but it is not the identity the question
expects. Nov5 Q12b also listed rejected roots (x = 0, 180, 360, "A denominator is 0 there"), which came from that
rewriting.

**What changed.**
- simplify now gives sec²x and cosec²x. It also gives sec²x−tan²x = 1, sin x sec x = tan x and tan x + cot x =
  sec x cosec x.
- cas_trig.c recip_rewrite: when sec, cosec or cot is typed, Trig Solve brings the equation into one function by the
  textbook identity, and the Working names it:
  - "Use sec²=1+tan², cosec²=1+cot², cot=1/tan" (2sec²x = 3tan x + 3 gives a quadratic in tan);
  - "tan²=sec²−1, sec=1/cos" (tan²x − 3sec x + 3 = 0);
  - "cot²=cosec²−1, cosec=1/sin" (Nov5 Q12b: 3sin²x+4sin x−4=0, giving 41.81 and 138.19, with no rejected roots).
- The result is then multiplied through by the lowest negative power, so no bottoms remain. Without this, the rewrite
  produced extra roots that then had to be rejected.

**Checked:** v1trigtest's simplify cases and its 6 Trig Solve form cases (Q12b and 5 more), roots and Working rows.
Before and after for Q12b: docs/shots/v1trig/main-nov5-q12b-trigsolve.png and v1trig-nov5-q12b-trigsolve.png.

## 5. Show Working uses them

**What was wrong (main).** The derivative Working for diff(sec x) and the others ended in sin/cos fractions (NOV3FIX2
already had the last row in sec form). Integrals said only "Standard integral". The chain rule on sec 2x worked
through 1/cos.

**What changed** (cas_cmd.c, cas_int.c).
- On a diff(, integrate( or simplify( line, every Working row is shown with sec/cosec/cot. On other lines, only the
  first and last rows are; the "tan = sin/cos" steps of Show That stay as they were.
- "Standard integral" is followed by the formula-booklet row for the bare letter, for example ∫sec²(x)dx=tan(x),
  ∫tan(x)dx=ln|sec(x)|, ∫cot(x)dx=ln|sin(x)| and ∫sec(x)dx=ln|sec(x)+tan(x)|.
- Chain rule on tan, sec, cosec or cot of an inner function: "Chain rule: u=2x / du/dx=2 / y=sec(u),
  dy/du=sec(u)tan(u) / dy/dx = dy/du × du/dx = 2sec(2x)tan(2x)".
- Powers such as sec²x end on 2sec²x tan x.
- x sec x uses the product rule with v=sec x.
- sim.c: SIM_WORKROWS prints the Working rows in --cas mode (a test aid only).

**Checked:** v1trigtest checks the Working rows, in order, for every listed result and the extra cases (the WORK log
lines), and that no "(1)÷(cos(" row is left.

## Re-recorded expectations (same number of cases, each change intended)

- tests/cqtest_expected.txt, 19 lines, still 398/398 and SymPy-checked: the forms in the table above, the
  "Standard integral" booklet rows, the identity rows of 3 trig solves ("Use sec²=1+tan²", "Use cosec=1/sin",
  "Use cot=1/tan"), the ∫tan and ∫sec² definite integrals' booklet rows, and diff(tan x/x) and ∫x cosec²x
  (−x cot x + ln|sin x|).
- tests/opt1_screens.txt, 4 frames, 388/388: nov2/q15aii#0 (−cosec θ cot θ), nov3/q10a#0 and nov4/recheck-nov3#4
  (sec²x), and nov5/q12b#1 (the identity row, no rejected roots, as above). Every other frame is unchanged.
- tests/nov2fix2test.py Q15: it expects −cosec(θ)cot(θ) where it expected the sin/cos fraction (35/35).
- tests/nov3fix2test.py Q10a: it expects sec(x)² and never "(1)÷(cos(" (35/35).

## New test

tests/v1trigtest.py, **142 cases**, added to tests/baseline.txt as `v1trigtest 142 142`. It covers entering, evaluating,
the 12 listed results (on screen, in the Working, and as formulae checked at 7 points), the identities, Trig Solve, and
60 drawn-value checks.

## Previews (docs/shots/v1trig/)

No daily-seen screen (power-off, startup, HOME) changed, and boot/pwr/theme suites are all at baseline. These are the
screens the job did change:
- catalog-algebra-sec-cosec-cot.png, catalog-all-c-cosec.png, search-sec.png
- sec60-degree.png, secpi3-radian.png, secpi3-degree.png, sinpi3-degree-casio-same.png
- diff-tan.png, diff-sec.png, diff-cosec.png, diff-cot.png, diff-sec-working.png, diff-sec2x-chain-working.png
- integrate-sec2.png, integrate-sec2-working.png, integrate-tan.png, integrate-cot.png, simplify-1-plus-tan2.png
- main-nov5-q12b-trigsolve.png (before) and v1trig-nov5-q12b-trigsolve.png (after)

## Left as it is (pre-existing, not this job)

- Sum order: ∫tan²x shows −x+tan(x) and diff(x sec x) shows x sec x tan x + sec x. The values are right; the order is
  the CAS's general sum order. Changing it for every sum would move many frames for looks only.
- sec(π/3) in Degree (see 2): this is Casio behaviour.
- The booklet row in the Working is shown only when the angle is the bare letter. ∫sec²(3x) says "Standard integral"
  and gives tan(3x)/3.

## Rules

Nothing in the North Star rules made this job worse. One trade-off is worth stating: "less is better" pulls against
showing the booklet row under "Standard integral". I kept the row, because "method lines missing" ranks above looks,
and the row is what an AQA mark scheme wants written.

## Device checks

Lines added to ~/dev/cg100/DEVICE-TODO.md (prefixed v1trig:).
