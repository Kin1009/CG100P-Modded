# REPORT nov1fix3: "Show that" with an integral and an equation, printed notation in CG+ commands, rform with a constant

Branch nov1fix3, from main. **Start:** main did not contain nov1fix1 (`git merge-base --is-ancestor nov1fix1 main` failed),
and nov1fix1 had its commit (1e790aa), so I ran `git merge --no-edit nov1fix1` in this worktree first and built on that.
Inbox: ~/dev/cg100/inbox-nov1fix3.md did not exist at any step, so there were no notes to act on.

Critique: nov1 (AQA 7357/1 June 2023). The target marks are Q8 (6), Q6 (5) and the Q12b tool. North-star order 2 and 3.

## What changed, key by key (from HOME, + on, Degree)

### 1. Printed notation inside CG+ commands (Q8)
`1 SHIFT CATALOG {integral} EXE XTT SIN 4 XTT COMMA XTT COMMA 0 COMMA FRAC SHIFT 7 DOWN 2 RIGHT EXE`
- Before: Syntax ERROR "Check the brackets and commas" (sin( swallowed the commas).
- Now: the line is drawn as read, `integrate(xsin(4x),x,0,π/2)`, and the answer is **−π/8**.
- There is no "Area (crosses …)" line and no "Calculus: x in radians" line under it.
- Working (TOOLS EXE):
  - By parts: u=x, dv/dx=sin(4x), v=−cos(4x)/4
  - uv − ∫v(du/dx)dx
  - F(x)=−x cos(4x)/4+sin(4x)/16
  - **F(π/2)=sin(2π)/16 − πcos(2π)/8**
  - **F(0)=0+sin(0)/16**
  - F(b)−F(a)=−π/8

How it works:
- printed.c: a comma now closes a function's open bracket, as + − = and the next function already did.
- calc.c: `evaluate()` runs `pn_close` on the Calculate line only when + is on and the line is a CG+ command (`cas_is_command`).
- Plain Casio lines keep Casio's rules: `1 SIN 3 0 PLUS 1 EXE` is still sin(30+1)=0.5150380749, with + on and with + off.

Limits put in explicitly (cas_int.c `subst_shown`; mark scheme R1 "explicitly substituting correct limits"):
- sin, cos, tan and ln keep the limit inside them: cos(2π) is no longer worked out to 1.
- A product with a 0 factor is written 0.
- The numbers in front are made one number: −πcos(2π)/8.
- When a function is kept, each end goes on its own line (F(b)=…, F(a)=…), because one line was too wide for the screen.
- Polynomial and power cases keep NOV0FIX3's one line, F(4)−F(0)=(…)−(…).

Casio's own ∫ template, checked on the real OS:
- On the emulator (CDP 9335, started and stopped in one script) I opened CATALOG > Function Analysis > Integration (∫), typed `x sin(4x` in the box, then 0 and π/2, then EXE.
- **The real OS gives Syntax ERROR.** So CG+ leaves Casio's template as it is (rule 5).

### 2. Show That with an integral (Q8 in its own words)
`1 SHIFT CATALOG {show that} EXE SHIFT CATALOG {integral} EXE XTT SIN 4 XTT COMMA XTT COMMA 0 COMMA FRAC SHIFT 7 DOWN 2 RIGHT EXE MINUS FRAC SHIFT 7 DOWN 8 RIGHT EXE EXE`
- Before: Syntax ERROR "Check each field".
- Now: **Shown**, then item 1's lines (by parts, F(x), F(π/2)=…, F(0)=…, F(b)−F(a)=−π/8), then **= −π/8** and **As required**.
- The same works when Start is typed with Casio's ∫ template from the field's search (the 2nd "integral" entry there: `… {integral} DOWN EXE XTT SIN 4 XTT RIGHT 0 RIGHT FRAC SHIFT 7 DOWN 2 RIGHT EXE …`).
- A wrong Target gives "Not Equal" and the line "The integral is −π/8, not …".
- Code: cas_cmd.c `showthat_integral` runs integrate (or `integ(`, the template) and compares the result with Target.
- Show That now draws a Working line that has values in it (marked as-is) as maths, not cut-off text (x_eqx.c).

### 3. Show That with an equation (Q6, 5 marks)
`1 SHIFT CATALOG {show that} EXE 2 SHIFT CATALOG {log} DOWN EXE XTT EXE SHIFT CATALOG {log} DOWN EXE 4 PLUS SHIFT CATALOG {log} DOWN EXE LPAR XTT PLUS 8 RPAR EXE EXE`
- Before: "Not Equal, They differ at 0.37".
- Now the headline is **Not an Identity**, then:
  - True only for some x: solve Start = Target
  - Power and add laws: log(x²)=log(4(x+8))
  - Same log both sides, so x²=4x+32
  - x²−4x−32=0
  - (x+4)(x−8)=0
  - x=−4 or x=8
  - **log(−4) has no real value, so x=−4 is not a solution**
  - **Exactly one solution: x=8**
- The factors and roots come in the CAS's order, (x+4)(x−8) and x=−4 or x=8, rather than the brief's (x−8)(x+4).
- When the equation has no real solution, Show That says "Not Equal / They differ at …" as before.
  - Example: (x+1)² against x²+2x+2.
- Any other equation gets "Not an Identity", the line, the solve Working and "Solution: x=…".
  - Example: x²+2x against x(x+3) gives Solution: x=0.
- Calculate's solve gives the same lines in its Working, instead of "Found by a sign change search, then checked exactly". Keys: `1 2 SHIFT CATALOG {log} DOWN EXE XTT RIGHT SHIFT LPAR SHIFT CATALOG {log} DOWN EXE 4 RIGHT PLUS SHIFT CATALOG {log} DOWN EXE XTT PLUS 8 RIGHT EXE` then TOOLS EXE.
- Code: cas_cmd.c `log_eq` handles k·log terms of one base (log, log_b or ln) and constants that are logs. It is tried first in solve( when the line has log( typed, and in Show That's equation route (`showthat_equation`).
- The search's "log" entry, picked inside a CG+ field, now types log( alone, as the LOG key does. Fields read printed notation, so "log 4 + log(x+8)" is read as log(4)+log(x+8). Before, everything after it went inside the bracket.

### 4. rform takes a constant and any letter (Q12b's tool)
`1 SHIFT CATALOG {harmonic} EXE 8 MINUS 4 SIN ALPHA DIV RPAR MINUS LPAR 1 MINUS COS ALPHA DIV RPAR RPAR EXE`
- Before: Math ERROR "Give a sin(x) + b cos(x)".
- Now: **7+√17 cos(T+75.96375653)** in Degree, and 7+√17 cos(T+tan⁻¹(4)) in Radian.
- Working:
  - The constant stays: 7
  - The rest: cos(T)−4sin(T)
  - R cos(x+α)=R cosα cos x−R sinα sin x
  - R cosα=1
  - R sinα=4
  - **R=√(1²+4²)**
  - R=√17
  - tanα=4
  - α=75.96375653, or in Radian α=tan⁻¹(4) and α (decimal)=1.325817664
- The letter was already accepted. What was missing was a constant term (cas_trig.c `cas_rform`).
- The answer shows the constant first, as printed (cas_show.c `cas_show_kfirst`, top-level sum only).
- Every rform now has the R=√(a²+b²) line when a and b are numbers.

### Removed
- **"Area (crosses at …) = …"** is gone under a definite integral in Calculate, the ∫ template and the By Parts / By Substitution screens.
  - It stays when the student asked for an area: an integral picked from an "area" search (`catalog_area_pick` → `cas_area_wanted`).
  - `sim --cas` (the engine harness) keeps every line.
- **"Calculus: x in radians"** is gone under integrate(, intsub(, intparts(, intform( and smallangle(.
  - It stays under diff, dsolve and the others.
  - It also stays under Casio's ∫ template, whose note comes from another path (not in the brief).
- **intparts(), intsub() and intform() are out of the search** (tools/mkcatalog.py nosearch; catalog_data.h regenerated, only those 3 bits changed).
  - The "integral" search went from 8 results to 6: integrate(), By Parts, By Substitution, ∫(,,), parea(), meanval().
  - The commands can still be typed, and the screens stay.

## Tests
- **New suite tests/nov1fix3test.py: 30 of 30.** Added to baseline.txt. It covers:
  - items 1-4 from HOME, with every method line named above;
  - the area line after an "area" search;
  - the Show That template route and a wrong Target;
  - the Casio open bracket `1 SIN 3 0 PLUS 1 EXE` with + on and off;
  - an identity still Shown, and no real solution still Not Equal;
  - the "integral" search list.
- **tests/run.sh: ALL AT BASELINE.**
  - puttest is 20/20 after `./build.sh cgos`; before the build it was 19/19, as expected.
  - homes4test is now 365/365 (was 364): the rewritten "show that not equal" text check has 2 words.
  - baseline.txt was updated to match.
- Outside run.sh, run with the venv: castest 3000/3000, rformtest 8/8, inttest 84/84, tooltest 340/340, cqtest 397/397, wa1test 614/614.
  - castest gives "exit 1" under run.sh's system python3, which has no SymPy. It is not in baseline.
- **Calculator build:** `PATH=…/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, CGOS.g3a 1382960 bytes.

Tests rewritten (same count or more), with the reason:

| Suite | What changed | Why |
|---|---|---|
| uxtest | intsub, intparts, intform moved into GONE: their letters no longer list the command | Removal of the 3 duplicate pairs |
| ux7test | "integrate asin Deg" and "intparts Deg" now check that there is NO radian note | Note removed |
| pfix1test | smallangle Q8 checks that there is NO note | Note removed |
| pfix3test | The ∫ template and By Parts / By Substitution cases check that there is NO area line. The typed integrate case (it comes from the "area" search) keeps its area lines; its Working scroll went from 10 to 12 DOWNs for the extra limits line | Area only when asked |
| nov0fix3test | sin from 0 to π: `F(π)=-cos(π)`, `F(0)=-cos(0)`, not `F(π)-F(0)=1-(-1)` | Explicit limits (mark scheme R1) |
| homes4test | "show that not equal" (x²+2x against x(x+3)) now expects "True only for some x", "Solution: x=0" | Item 3: not an identity is solved as an equation |
| worktest_expected t11 | One more line, R=√(1²+4²) | Item 4 |
| cqtest_expected | 10 integrals: the limits line written out (cos(π), ln(e), tan(π/3) kept; F(b) and F(a) on separate lines). Updated with --update, which checks each line with SymPy | Explicit limits |

Reference frames re-recorded (each one viewed old against new):

| Frames | Change | Reason |
|---|---|---|
| pfix3 integrate-typed (3) | No "Calculus: x in radians" line. The Working has F(π)=…, F(0)=… lines | Note removed; explicit limits |
| pfix3 template / By Parts / By Substitution (8, renamed "…no area…"; old PNGs deleted) | The area line is gone | Area only when asked |
| ux7 int-deg, int-rad | "Area (crosses at π/4) = π/4" is gone. Everything else is the same; the old frame was scrolled one row | Area only when asked |
| homes4 r-form ×5, ux9 r-form-sqrt17 ×6 | Pixel-identical except the right-edge scrollbar | The result has one more Working row, R=√(a²+b²) |
| homes4 show-that-not-equal | "Not an Identity", the line, "Solution: x=0" | Item 3 |

## NOT VERIFIED
- Nothing was run on the real calculator. The brief said not to touch it.
- The real OS was checked on the emulator only for the ∫ template with an open bracket (Syntax ERROR).
- I did not check how the real OS treats `log(` typed with a comma, log(a,b). Inside a CG+ command a comma now closes log('s bracket too, so `integrate(log(x,…` is read as log(x).
- The long Show That lines wrap where the screen draws them. I checked them by eye (sim frames), not against a mark-scheme layout.

## Left
- The rform Working still says "Max R when T=…". With a constant the maximum is k+R, not R. The point is right, the label is not.
- Show That's equation route sends any non-identity that has a real solution to the solve Working. Only the log route has hand-written method lines. Others show what solve( gives, which can still be "Found by a sign change search".
- The log route takes up to 6 log terms a side and whole-number multipliers. It does not take log(a,b) typed with a comma, or a constant that is not a log (log x = 2 + log 3).
- "Calculus: x in radians" still shows under Casio's ∫ template typed in Degree (a different path; not in the brief's list).
- In Calculate (not a field), the search's log() still types log() with the cursor inside, Casio-style. The critique's Calculate try 3 with the bracket left open is still a Math ERROR. Only the field and the RIGHT-out route work.
- Rule check (north star): turning "Not Equal" into "Not an Identity, solved" also answers a typo'd Show That with a solution. The first line, "True only for some x", says what happened, so I kept it. Sayer may prefer "Not Equal" when the question did not say "equation".
