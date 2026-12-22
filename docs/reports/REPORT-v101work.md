# REPORT v101work: real working instead of "Found by a sign change search"

Branch `v101work` (from main `029cf5ae`), 18 Dec 2026. Part of the 1.0.1 hotfix.

Sayer, 18 Dec 16:38: Show Working for 2log₅(3x−2) − log₅ x = 2 said only "Found by a sign change search, then checked exactly".
It now shows the mark scheme's working, line by line:

    Power law: log₅((3x−2)²) − log₅(x) = 2
    Subtraction law: log₅((3x−2)²/x) = 2
    Undo the log: (3x−2)²/x = 5²
    Clear the fraction: (3x−2)² = 25x
    9x² − 37x + 4 = 0
    (9x − 1)(x − 4) = 0
    x = 1/9 or x = 4
    Reject x = 1/9: 3x−2 > 0 is needed for log₅(3x−2)
    Exactly one solution: x = 4

**Inbox:** `~/dev/cg100/inbox-v101work.md` did not exist at any check (at the start, before the survey, before each fix, before the suite
runs and before finishing), so no notes were acted on.

**Other repos:** none were touched; no branches outside this one. A temporary detached worktree of this repo's main
(`/tmp/v101-main`) was used only to build main's sim for the "before" shots and comparisons. Nothing was flashed, copied, pushed or published.

## 1. The survey (before any fix)

Every equation from the AQA A-level papers on disk (7356/1-2, 7357/1-3 QPs, signs checked against the mark schemes, since
pdftotext drops minus signs), GCSE-style kinds (no 8300 papers are on disk, so the kinds were written from the spec: indices,
algebraic fractions), and every `solve(` line in the other suites and homework lists (as2, cq, cqsweep, giac1, nov*, worktest
and so on). Each was run through `cas_line("solve(...)")`, which is the path both Solve Exact (Catalog `solve(`) and Solve a
Question's equation type take, in **both** builds (sim and sim-giac). The survey harness is `cgos/tests/v101harness.c`
(`v101harness.sh` builds it). The normal and giac builds gave the same class for every paper equation.

### Counts by kind, AQA papers + GCSE kinds (75 equations)

| kind | equations | sign change search before | no Working before | sign change after | no Working after | "No exact method" after |
|---|---|---|---|---|---|---|
| log | 16 | 4 | 0 | 0 | 0 | 0 |
| exp | 16 | 2 | 0 | 0 | 0 | 0 |
| poly | 1 | 1 | 0 | 0 | 0 | 0 |
| trig | 23 | 0 | 0 | 0 | 0 | 0 |
| numeric | 4 | 1 | 1 | 1 | 0 | 3 |
| disg | 6 | 1 | 2 | 0 | 0 | 0 |
| mod | 6 | 3 | 3 | 0 | 0 | 0 |
| frac | 3 | 0 | 3 | 0 | 0 | 0 |

Also found and counted separately:
- **WRONG ANSWER**: 7357/2 Jun24 Q4, `solve(5^(x-2)=7^(1570))`, said "No Solution". 7^1570 overflowed a double to inf in `c_pow`, and ln(inf) lost the root.
- **UNTIDY**: 7357/1 Jun22 Q12b, `solve(1/(1-cos(x))=2+sqrt(2))`, answered acos(1/(2+√2)+√2/(2+√2)) instead of π/4, 7π/4.
- The 23 trig equations (Trig Solve and `solve` in a range, degrees and radians) all had their method already.

### The paper equations that were not "method" before

| kind | source | command | before (both builds) | after (both builds) |
|---|---|---|---|---|
| log | Sayer 18 Dec (AQA style) | `solve(2logb(5,3x-2)-logb(5,x)=2)` | sign change search | method |
| exp | 7356/2 Nov20 Q8b | `solve(16^(x)-2^(2x+3)-9=0)` | sign change search | method |
| poly | 7357/3 Nov20 Q7b | `` solve(2(N`C4)=51(N`C2),N) `` | sign change search | method |
| numeric | 7357/1 Jun24 Q14 | `solve(x^(3)=e^(6-2x))` | sign change search | sign change search |
| numeric | 7357/1 Jun25 Q15 | `solve(2x^(3)-4x-3=0)` | no Working | "No exact method" (numeric) |
| log | kind: quotient law | `solve(logb(2,x+1)-logb(2,x)=3)` | sign change search | method |
| log | kind: quotient = number | `solve(log(x+2)-log(x)=1)` | sign change search | method |
| log | kind: rejected root | `solve(logb(2,x)=3-logb(2,x-2))` | sign change search | method |
| exp | kind: hidden quadratic 2^(x+1) | `solve(4^(x)-2^(x+1)-8=0)` | sign change search | method |
| disg | kind: 1/x | `solve(1/x^(2)-3/x+2=0)` | no Working | method |
| disg | kind: x^(1/3) | `solve(x^(2/3)-5x^(1/3)+4=0)` | sign change search | method |
| disg | kind: x^3 | `solve(x^(6)-7x^(3)-8=0)` | no Working | method |
| mod | kind: abs(ax+b) = c | `solve(abs(2x-1)=5)` | no Working | method |
| mod | kind: abs(A) = linear | `solve(abs(x-2)=2x+1)` | sign change search | method |
| mod | kind: abs(A) = abs(B) | `solve(abs(x)=abs(x-2))` | sign change search | method |
| mod | kind: abs(A) = abs(B) | `solve(abs(3x+1)=abs(x-5))` | sign change search | method |
| mod | kind: abs(quadratic) | `solve(abs(x^(2)-4)=3)` | no Working | method |
| mod | kind: k abs(x)+c | `solve(2abs(x)+1=7)` | no Working | method |
| frac | GCSE: fraction | `solve((x+1)/(x-2)=3)` | no Working | method |
| frac | GCSE: fractions to quadratic | `solve(3/(x+2)+1/(x-1)=1)` | no Working | method |
| frac | GCSE: fractions to quadratic | `solve(x/(x+1)+3/(x-2)=1)` | no Working | method |
| exp | 7357/2 Jun24 Q4 | `solve(5^(x-2)=7^(1570))` | method, but **No Solution** (wrong) | method: x = 2 + 1570 ln 7 / ln 5 |
| trig | 7357/1 Jun22 Q12b | `solve(1/(1-cos(x))=2+sqrt(2))` | method, untidy acos | method: π/4, 7π/4 |
| numeric | 7357/1 Jun23 Q13 | `solve(x-cos(x)=0)` | "Every root in" only | "No exact method: found numerically" |
| numeric | 7357/1 Jun19 Q7 | `solve(1/x=sec(2x))` | "Every root in" only | "No exact method: found numerically" |

The full list of the 75 with their sources is `cgos/tests/v101worktest_cases.txt` (kind | source | mode | command).

### The other suites' equations (137)

Before: 90 method, 34 no Working, 7 sign change search, 6 not reached by the harness's run (normal build; giac build
90 / 37 / 7 / 3). After: 110 method, 12 "No exact method" (numeric), 6 sign change search (all genuinely without an
exact method), 2 no Working, 7 errors (giac build: 117 / 11 / 6 / 1 / 2). The 7 errors are equations with letter
parameters (`solve(x^(4)-A=0,x)` and so on) and `4-|2x-6|>2` typed with bars. They give the same Math ERROR on main and
are untouched here. The 2 left without Working are `x^4+x+1=0` with and without "=0". These say "No Solution" on
main too (the giac build says No Real Roots).

| command | from | before | after |
|---|---|---|---|
| `solve(x^(3)-2=0)` | cqsweep_cases.txt | no Working | method |
| `solve(x^(3)+x+1=0)` | cqsweep_cases.txt | no Working | "No exact method" (numeric) |
| `solve(1/x+1/(x+1)=1)` | cqsweep_cases.txt | no Working | method |
| `solve(3/(x-1)-2/(x+1)=1)` | cqsweep_cases.txt | no Working | method |
| `solve(x/(x-1)=1/(x-1))` | cqsweep_cases.txt | no Working | method |
| `solve(log(x)+log(x+3)=1)` | cqsweep_cases.txt | sign change search | method |
| `solve(x^(2/3)=4)` | cqsweep_cases.txt | no Working | method |
| `solve(x^(5)-x-1=0)` | cqsweep_cases.txt | no Working | "No exact method" (numeric) |
| `solve(e^(x)=x+2)` | cqsweep_cases.txt | sign change search | sign change search |
| `solve(ln(x)=x-2)` | cqsweep_cases.txt | sign change search | sign change search |
| `solve(x^(3)=3x+1)` | cqsweep_cases.txt | no Working | "No exact method" (numeric) |
| `solve(x*e^(x)=1)` | cqsweep_cases.txt | sign change search | sign change search |
| `solve(e^(-x)=x)` | cqsweep_cases.txt | sign change search | sign change search |
| `solve(x^(2)=2^(x))` | cqsweep_cases.txt | sign change search | sign change search |
| `solve(cos(x)=x)` | cqsweep_cases.txt | method | "No exact method" (numeric) |
| `solve(e^(x)=-1)` | cqsweep_cases.txt | no Working | method |
| `solve(x^(6)-9x^(3)+8=0)` | cqsweep_cases.txt | no Working | method |
| `solve(sinh(x)=1)` | cqsweep_cases.txt | no Working | method |
| `solve(cosh(x)=2)` | cqsweep_cases.txt | no Working | method |
| `solve(2cosh(x)+sinh(x)=2)` | cqsweep_cases.txt | no Working | method |
| `solve(tanh(x)=1/2)` | cqsweep_cases.txt | no Working | method |
| `solve(3sin(x)+4cos(x)=2)` | cqsweep_cases.txt | method | "No exact method" (numeric) |
| `solve(abs(x)>abs(x-2))` | cqsweep_cases.txt | - | method |
| `solve(cos(x)>-2)` | cqtest_cases.txt | - | method |
| `solve(x^(4)=5)` | cqtest_cases.txt | no Working | method |
| `solve(x^(5)=-32)` | cqtest_cases.txt | no Working | method |
| `solve(x=cos(x))` | cqtest_cases.txt | method | "No exact method" (numeric) |
| `solve(tan(x)cos(x)=1)` | cqtest_cases.txt | - | method |
| `solve(x^(x)=4)` | cqtest_cases.txt | sign change search | sign change search |
| `solve(x^(4)=-16)` | cqtest_cases.txt | no Working | method |
| `solve(x^(6)=-64)` | cqtest_cases.txt | no Working | method |
| `solve(x^(5)=1)` | cqtest_cases.txt | no Working | method |
| `solve(x^(4)-10x^(2)+1=0)` | giac1test.py | no Working | method |
| `solve(x^(4)-4x^(3)+2x^(2)+4x-1=0)` | giac1test.py | no Working | "No exact method" (numeric) (giac: method) |
| `solve(x^(6)-5x^(4)+5x^(2)-1=0)` | giac1test.py | no Working | method |
| `solve(x^(4)+x+1=0)` | giac1test.py | no Working | no Working |
| `solve(x^(4)+x+1)` | giac1test.py | no Working | no Working (giac: method) |
| `solve(x^(3)-3x+1=0)` | giac1test.py | no Working | "No exact method" (numeric) |
| `solve(8x^(3)-6x-1=0)` | giac1test.py | - (giac: no Working) | "No exact method" (numeric) |
| `solve(x^(3)-3x^(2)+3=0)` | giac1test.py | - (giac: no Working) | "No exact method" (numeric) |
| `solve(x^(4)-5A*x^(2)+4A^(2)=0,x)` | giac1test.py | - (giac: no Working) | error (giac: method) |
| `solve(x^(3)-A*x^(2)-x+A=0,x)` | giac1test.py | no Working | error (giac: method) |
| `solve(x^(4)-A=0,x)` | giac1test.py | no Working | error (giac: method) |
| `solve(x^(3)-(A+B)x^(2)+A*B*x=0,x)` | giac1test.py | no Working | error (giac: method) |
| `solve(A*x^(3)+x=0,x)` | giac1test.py | no Working | error (giac: method) |
| `solve(x^(3)-4x+1=0)` | giac1test.py | no Working | "No exact method" (numeric) |
| `solve((x^(2)-2)^(2)*(x^(3)+x+1)=0)` | giac1test.py | no Working | "No exact method" (numeric) |
| `solve(x^(3)-3A^(2)*x+2A^(3)=0,x)` | giac1test.py | no Working | error |
| `solve(x^(4)-2=0)` | giac1test.py | no Working | method |
| `solve(4-|2x-6|>2)` | nov4fix2test.py | no Working | error |

## 2. What was wrong, and what changed

**Root cause (as the brief found).** In `cas_cmd.c`, `log_side()` returned false for any log with a negative coefficient, so
"log a − log b" never reached the log laws. Everything else then fell through to the numeric search.

**The fix: `cgos/src/cas_eqw.c` (new).** `cas_eqwork()` is tried first in the solve route (after Complex Mode's own route,
before the old `log_eq`). It works an equation as the mark scheme does, writes CG100+'s own Working lines, and checks every
answer twice. Each kept root must make the equation true. Every root that a sign change search finds must be one of the
kept or rejected roots, or the module steps aside and the old route runs, so it can never lose a root. Its methods:

- **Logs** (any whole-number base, a letter base `log_A`, ln, log₁₀): change of base when bases differ (log₄ → log₂/2),
  logs on one side, divide by k, power law, addition / subtraction law ("Addition and subtraction laws" when both),
  "Same log both sides, so P = Q" or "Undo the log: P = bᴺ", clear the fraction, the quadratic (factorised or the formula
  with b²−4ac), and each root outside the domain rejected with its reason: "Reject x=−4: x>0 is needed for log(x)".
- **Exponentials**: a single power equal to a number ("Divide", "Same base: 2^x = 2^(−3)", or "Take ln of both sides");
  a^f = b^g (same base when both are powers of one number, otherwise ln of both sides and collect the x terms); hidden
  polynomials in a^x or e^x ("Let U = 4^x", 2^(2x+3) = 8U, 16^x = U², e^−x via "Multiply by U", a quadratic, cubic or
  quartic in U), each U ≤ 0 rejected: "4^x = −1 has no solution: 4^x > 0".
- **Disguised quadratics**: in x², x³, √x, x^(1/3), 1/x ("Let U = …", back-substitution with both signs, √x = −2
  rejected); a single power on its own (x⁴ = 5, x^(2/3) = 4, 8x³ + 1 = 0). Roots of the form √(a ± b√c) are denested when
  they can be (√(5−2√6) = √3 − √2), so x⁴−10x²+1 gives the same roots as giac did.
- **Modulus**: |A| = |B| (either A = B or A = −B); a|A| + c = Q (modulus on its own, both cases, each root checked against
  the other side: "Reject x=−3: 2x+1=−5<0", "Check x=1/3: 2x+1=5/3≥0"); |A| = negative number is no solution.
- **Fractions** (GCSE): multiply both sides by the denominators, the polynomial, "Reject x=1: it makes x−1=0".
- **nCr** (7357/3 Nov20 Q7b): write out the combinations, the quartic, "Reject N=−15, N=0, N=1: N must be a whole number, at least 4".
- **sinh, cosh, tanh**: written in eˣ, then the hidden-quadratic route.

Trig equations are left to Trig Solve's route (`cas_solve_trig`), which already had the method.

**giac.** The giac build may use giac to find roots, inside `poly_roots()`, only when CG100+'s own roots come out as
decimals. Every Working line is CG100+'s. When CG100+ has answered exactly with its own working, the old giac route
(which cleared the Working) is no longer run over it.

**Other changes:**
- `cas.c` `c_pow`: when a numeric power overflows to inf (or 0) it is kept exact, so ln(7^1570) = 1570 ln 7. This fixes
  the wrong "No Solution" for 7357/2 Jun24 Q4.
- `cas_cmd.c`: the fallback says plainly "No exact method: found numerically by a sign change search", in both places it
  is used. An answer that comes out in decimals with no lines of method (a cubic with no whole root, x = cos x) now says
  "No exact method: found numerically" (not in Complex Mode, which already says "Roots found numerically"). giac's exact
  roots with no lines say "Found exactly by computer algebra, each root checked". When the new module finds no real
  roots of a polynomial in U, the answer stays "No Real Roots" (e^x + e^−x = 1, as before).
- `cas_trig.c`: a value such as cos x = 1/(2+√2)+√2/(2+√2) is simplified (√2/2), and the roots in the range are written
  from the principal value when that is shorter: 7357/1 Jun22 Q12b gives π/4, 7π/4.
- `cas_show.c`: a log with a letter base (log_A) shows as the log template, as whole-number bases already did.
- `math2d.c`: in a small row (the Working viewer), the log_a template drew "log" and its brackets in the big font, with
  the rest small and raised. On main the question row of Sayer's own equation looked like superscripts (shot
  before-2-working.png). They now use the row's size. The big font (Calculate's input and answers, SIM_VANILLA screens) is unchanged.

**Answers that changed (each checked by value with SymPy in cqtest, and by hand):**
- `x^(2/3)=4`: {8} became {−8, 8}. (−8)^(2/3) = ((−8)^(1/3))² = 4. CG100+ and Casio take odd roots of negatives as
  real, and mark schemes give ±8. `cqsweep.py` (cqtest's SymPy check) now takes x^(p/q) with odd q as real too, so it
  agrees.
- `x^4-10x^2+1=0`, `x^6-5x^4+5x^2-1=0`, `x^6-9x^3+8=0` and the hyperbolics: the normal build gave decimals or no
  Working; it now gives exact roots (the same forms giac gave) with Working.
- `x^3=8`, `x^3+8=0`: same answer; the Working is now "Power on its own, Take the root" instead of a factorisation.

## 3. Where no exact method exists (the sign change fallback stays)

Paper equations: 7357/1 Jun24 Q14 `x^3=e^(6-2x)`, 7357/1 Jun25 Q15 `2x^3-4x-3=0` (the paper asks for Newton-Raphson),
7357/1 Jun23 Q13 `x-cos x=0` and 7357/1 Jun19 Q7 `1/x=sec 2x` (sign change / iteration questions). These are named in
the suite's `NO_EXACT` list, and each must say "No exact method". Others from the suites: e^x = x+2, ln x = x−2,
x eˣ = 1, e^−x = x, x² = 2^x, x^x = 4 (no elementary closed form), the cubics with three irrational roots (x³−3x+1 and so
on: casus irreducibilis, no A-level method), x⁵−x−1, and 3 sin x + 4 cos x = 2 in Radian (R-form gives a non-standard
angle: decimals).

## 4. How it was checked

- **New suite `tests/v101worktest.py`: 543 checks, in `baseline.txt` at 543** (run.sh runs every suite in baseline.txt):
  1. every surveyed equation (212: the 75 paper/GCSE ones and the 137 from the suites) in both builds: the screen, the
     answer and every Working line against `v101worktest_expected.txt` (read against the mark schemes);
  2. the rule, for each of the 40 equations whose source is a 7356/7357 paper, in both builds: none reaches the sign change
     search or has no Working unless `NO_EXACT` names it (the four in section 3), and those must say "No exact method";
  3. 18 hand-written checks in both builds: Sayer's equation line by line, the log, exponential, nCr, modulus and
     fraction rejections and their reasons, the √x and U ≤ 0 rejections, No Real Roots;
  4. Sayer's equation typed from HOME in Calculate with the Catalog's log_a template: {4}, "TOOLS: Working", the nine
     Working rows, no sign change search.
- **`cd cgos && tests/run.sh`: ALL AT BASELINE** (final run in section 6). Suites whose pinned text changed, with the same counts:
  - `cqtest_expected.txt`: 47 lines re-recorded (`--update` under SymPy, in Radian as run.sh runs it). Each diff was read:
    20 had no Working and now have their method; 4 went from the sign change search to a method (log(x)+log(x+3)=1 and three
    modulus equations); 8 had older lines ("Combine the logs", "U = [2,3]") and now have the laws and the U values with
    their rejections; 6 numeric answers now say "No exact method: found numerically"; 6 fallbacks were reworded to
    "No exact method: found numerically by a sign change search"; `x^(2/3)=4` and `x^3=8` / `x^3+8=0` as above.
    cqtest 398/398.
  - `nov1fix3test.py`: 3 expectations ("Power and add laws:" → "Power law:", "Addition law:"; the rejected root's reason
    as a mark scheme words it). 30/30.
  - `as2test.py`: 2 expectations ("U = [1,4]" → "U=1 or U=4"). 43/43.
  - `opt1_screens.txt`: 1 hash, the last key of the nov1 Q6 sequence (its Working screen). 392/392.
  - `v1giactest.py`: x⁴−10x²+1 is now answered by CG100+'s own working, the same roots, so giac is not asked. That case
    now expects "not asked" and its frame was re-recorded (the only change is "TOOLS: Working" under the answer). A new
    case, x⁴−4x³+2x²+4x−1 = 0, keeps a check on giac's exact polynomial roots (1 ± √(2 ± √2)). 50 → 52 checks, baseline
    raised to 52.
- **Calculator builds:** `./build.sh cgos` with the cgdoom toolchain: 0 errors, no warnings in the changed files, CGOS.g3a
  1,931,588 B (under 2 MiB: batlogtest). `tools/build-giac.sh`: 0 errors, CGOS-giac.g3a 5,023,616 B; v1hwtest (static RAM,
  both loaders under cgemu) 69/69, v1giactest under cgemu 52/52.
- The sims pick up `cas_eqw.c` through sim/build.sh's `ls $SRC/*.c`; the calculator build compiled it (it is in the build log).

## 5. Shots (`docs/shots/v101work/`, the sim, 2×)

- `before-1-answer.png` / `after-1-answer.png`: Calculate, Sayer's equation typed with the log_a template: {4}.
- `before-2-working.png`: TOOLS > Working on main: "Found by a sign change search, then checked exactly", and the
  question row drawn as raised small text.
- `after-2-working.png`, `after-3-working-end.png`: the Working now, first page and last page.
- `before-4-log5x-working.png` / `after-4-log5x-working.png`: log₅ x = 2's Working, the log template at the row's size.

## 6. Final suite run

`cd cgos && PATH=$HOME/.local/go/bin:$PATH tests/run.sh` after both calculator builds and `./build.sh hwbig`, which v1hwtest needs:
**ALL AT BASELINE**, 112 suites. Among them: v101worktest 543/543, cqtest 398/398, nov1fix3test 30/30, as2test 43/43,
opt1test 392/392, giac1test 131/131, worktest 87/87, v1solvetest 127/127, v1solve2test 79/79, v1trigtest 142/142, v1giactest
52/52, v1hwtest 69/69, puttest 23/23. v1apps3test is 139 of 141, which is its baseline. Baselines raised: v101worktest
(new, 543) and v1giactest (50 → 52).

The first full run, before the calculator builds and without go on PATH, had puttest, gint1test, batlogtest, onbtest,
v1giactest, v1hwtest and v1osapptest below baseline. They need the .g3a files and the emulator. All were at baseline once
those were in place.

## 7. For the real calculator

Six `v101work:` lines in `~/dev/cg100/DEVICE-TODO.md`: Sayer's equation in Calculate and in Solve a Question, the log
template's size in Working, the time of the slowest methods (each root is checked against a sign change search), the giac
build from flash (the module adds about 64 B of static RAM), and Jun22 Q12b in Radian.

## 8. Left as it was

- `x^4+x+1=0` says "No Solution" in the normal build (the giac build: "No Real Roots"), as on main.
- Equations with a second letter that is not a log's base (`x^4-A=0`) give Math ERROR in the normal build, as on main.
- `EQW_OFF=1` and `EQW_DEBUG=1` (host builds only) turn the module off, or make it say why it stepped aside. They were
  kept for the next person.
