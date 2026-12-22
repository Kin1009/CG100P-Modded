# REPORT nov2fix1: wrong and inexact answers from nov2 (AQA 7357/1 June 2022)

Branch nov2fix1. **Start:** `nov1fix3` was not in main, so I merged `nov1fix2` and then `nov1fix3` first (commit 1edb2f8).
- There were 5 conflicts, resolved as pending-merge-notes.txt says.
  - cas_cmd.c: kept both lines.
  - mkcatalog.py: nov1fix2's nosearch list plus nov1fix3's intsub/intparts/intform line.
  - catalog_data.h: regenerated with tools/mkcatalog.py; the byte is 0x72.
  - uxtest.py: both GONE entries.
  - baseline.txt: both new suites, and homes4test 368 (364 on main, +3 from nov1fix2, +1 from nov1fix3).
- tests/run.sh on the merge: **ALL AT BASELINE** (39 suites).

Inbox: ~/dev/cg100/inbox-nov2fix1.md was missing every time I checked (at the start, before the tests, and before finishing). No notes acted on.

## What changed, key by key

### 1. Geometric Series: a letter inside r (Q12b, the WRONG answer)
- **New rows at the top: "Σ term=" and "n from=".** Σ is the symbol the question prints. The rows are typed as printed.
  - Each other row moves down two places. a is now the 3rd row.
  - The novice's keys: `1 SHIFT CATALOG {sum to infinity} EXE LPAR COS SHIFT 2 RPAR POW ALPHA 8 RIGHT EXE 0 EXE DOWN DOWN DOWN DOWN DOWN 2 MINUS SQRT 2 EXE EXE`.
  - On Execute, the Σ term fills a and r (they show on the Setup tab afterwards), with these lines:
    - "n=0: a=(cos(θ)⁰)=1": the term as typed, with n put in;
    - "r=term(n+1)/term(n)=cos(θ)".
- **Solved for the letter.** When a or r holds a letter and an equation has all its fields filled (S∞, Sum with n, or the nth term with n), the form solves for the letter. The lines:
  - "1/(1−cos(θ)) = 2−√2"
  - "cos(θ) = 1 − 1/(2−√2)"
  - "= −√2/2"
  - "Every θ in 0≤θ≤360°:", then "θ=135°" and "θ=225°"
  - "Smallest positive:" and "θ=135° (3π/4 rad)". In Radian mode the same line reads "θ=3π/4 (135°)".
- **The result tab shows the answer first** ("Smallest positive: θ=135° (3π/4 rad)", in blue), then the method. UP/DOWN scroll it.
  - TOOLS 2 (Show Working) and FORMAT open the same lines, in order.
- **Knowledge route:** `1 SHIFT CATALOG {sum to infinity} EXE DOWN DOWN 1 EXE COS SHIFT 2 EXE DOWN DOWN DOWN 2 MINUS SQRT 2 EXE EXE` gives the same answer, never "No Solution".
- **When no value fits, it says why**, as result lines:
  - |r| ≥ 1: "No θ fits: / a sum to infinity / needs −1<r<1";
  - a trig value out of range: "sin and cos are / between −1 and 1".
- **Values simplified:**
  - With r left empty, r=−√2/2 (it was √2/(−2+√2)−1/(−2+√2)).
  - Every exact Arithmetic and Geometric result is put in its shortest form. One of the forms tried is p+q√k, read back from the value and its conjugate.
- **Nothing cut off in Arithmetic and Geometric:**
  - A result too wide for its row goes on the row under its name ("Ratio r=" over −√2/2; "Last term=" over 1477.770120).
  - A setup value that would not fit after a long name gets the name in the small font ("Sum to infinity=2−√2" is shown whole).
  - Arithmetic's "S=n/2(a+l)=…" line wraps at its last "=".
- Input Descriptions has two new entries for the new rows.
- The Formula Solver's saved state version went from 1 to 2, so saved Formula Solver values reset once after this update: the rows moved.

### 2. Trapezium Rule: "5 ordinates" (Q14a)
- **New row "Ordinates=" right after To, with "Strips=" under it.**
  - Typing either one sets the other (ordinates = strips + 1). Emptying one empties both, back to 5 and 4.
  - EXE on Ordinates goes on to Execute, because Strips follows it. So nov1's Q5a keys (y values route) still run unchanged.
- **The result shows the answer first, in the big font:**
  - "Estimate=" then "−5.276344302". The label goes above a value too wide for one row, so nothing scrolls off.
  - Then "Below the x-axis: Area=|Estimate|" and "Area=5.276344302".
  - Then the method: "Ordinates: 5, Strips: 4", "h=3/4", "0.75/2(−0+0+2(−2.518−2.749" / "−1.768))".
- A rule line with no space now wraps before a + or −, never inside a number. nov1's Q5a showed "2.90 | 88"; it now shows "2.90988+0.09329 | +2(…".
- Keys: `1 SHIFT CATALOG {trapezium} EXE LPAR 2 XTT MINUS 8 RPAR SHIFT EXP XTT EXE EXE 1 EXE 4 EXE 5 EXE EXE` give h=3/4, Estimate=−5.276344302 and Area=5.276344302.
- nov1's Q5a still gives h=0.6 and 2.331513.

### 3. Tangent Line on Graph&Table (Q5)
- **Emulator check:** Casio's own OS 02.20 (emulator on CDP 9335, US) prints **no line equation at all** for y1=(x−2)⁴, TOOLS > Sketch > Tangent Line, X: 0.
  - It draws the line and shows only "Select run position", "Tangent", "X=0", "Y=16". EXE leaves it as it is.
  - So "Line: y=…" is CG+'s own line (PFIX4). Per the brief, Casio's screen with + off is kept as it is: no line text there, and the sim with + off matches.
- **With + on:** where X is a short decimal, y=f(x) is differentiated exactly by the CAS. The line is "Line: y=−32x+16"; it was −32.00000013x+16.
- **TOOLS (+ on, exact line shown)** opens Tools with "Show Working" selected, so TOOLS EXE reads:
  - "dy/dx = 4(x−2)³", "At x=0: dy/dx = −32", "y = 16", "y − 16 = −32(x − 0)", "y = −32x+16".
  - A Normal Line also gets "Normal gradient = −1 ÷ m".
  - The viewer title is "Working: Tangent Line".
  - TOOLS did nothing on that screen before, and still does nothing with + off.
- Keys: `5 LPAR XTT MINUS 2 RPAR POW 4 RIGHT EXE DOWN EXE TOOLS 6 2 0 EXE`, then `TOOLS EXE` for the Working.

### 4. Sign Change conclusion (Q10b)
- The conclusion is now "Sign change and f continuous," / "so a root lies in π/5<θ<2π/5". The ends are as typed (exact, 2D), with f's own letter, on one row that fits.
- The decimal f(a) and f(b) lines stay.
- Keys: `1 SHIFT CATALOG {change of sign} EXE SHIFT 2 SHIFT LPAR SIN 2 SHIFT 2 EXE FRAC SHIFT 7 DOWN 5 RIGHT EXE FRAC 2 SHIFT 7 DOWN 5 RIGHT EXE EXE`.

## Tests
- **New suite tests/nov2fix1test.py: 36 of 36** (added to baseline.txt). It replays every path above from HOME (SIM_APP=os, + on, Degree) and checks:
  - the answers and lines in order, and the Working lines (WORK);
  - "No Solution" is never shown on the knowledge route;
  - |r|≥1 says why;
  - Ordinates and Strips follow each other;
  - nov1's Q5a still works;
  - with + off, the tangent screen is Casio's (no "Line:"), and TOOLS leaves that frame as it is;
  - no TEXT or maths on any result screen of these forms ends past x=384.
- **sim change:** with SIM_TEXTW=1, every logged expression also prints "MATHW x y right". This is added output only; existing log lines are unchanged.
- **tests/run.sh: ALL AT BASELINE**, 43 suites. tpl1test went from 141 to 144 checks.
- **Suites rewritten where a row moved** (case counts the same or more):
  - worktest: the GP keys go DOWN DOWN past the Σ rows.
  - ux8test: "EXE on Execute runs" now compares with NEXTTAB from the same lit Execute row. Trapezium's 6 rows scroll the list, so plain NEXTTAB shows it unscrolled.
  - nov0fix1test and nov0fix2test: the new Sign Change wording. nov0fix2test's Trapezium order is answer first, and its S=n/2 line is now wrapped.
  - nov1fix1test: the Trapezium order is answer first.
  - tpl1test: new texts, and one new case, "trapezium result, scrolled", which checks "an overestimate".
- **Reference frames re-recorded, each for a reason above:**
  - tpl1test: "sign change root" (the new conclusion), "trapezium setup" (the Ordinates row), "trapezium descriptions" (the Ordinates text), "trapezium result" (answer first), plus the new scrolled frame.
  - pfix3test: "Sign Change keeps its sentence" (the new conclusion).
  - No other frame changed.
- **formtest** (not in run.sh): fails the same 175 screens as the merge base; I diffed the FAIL lists and they are identical, so none is new.
  - Its engine part passes 278 of 278. The gp case was rewritten for the new rows, which the engine takes as known 0s (XF_IN).
  - formtest_desc.txt's Geometric block was updated for the 2 new descriptions.
- **Calculator build:** `./build.sh cgos` finished with 0 errors (CGOS.g3a, 1396252 bytes).

## NOT VERIFIED
- Nothing was run on the real calculator. The new screens were seen in the sim only.
- What TOOLS does on the real OS's "Select run position" screen. I didn't press it there; the sim's model ignores it.
- On the emulator I mis-keyed into the shared emulator's View Window: DOWN from y2 wraps to "Viewing Setup" on the real OS. It set x Max to 75606.3, and I put it back with Pre-set Windows > Initialize (−6.3 to 6.3, the values it showed before).
  - Graph&Table there is left with y1=(x−2)⁴. I stopped the headless browser.
  - The real OS also differs from the sim here: in the sim, DOWN from y2 reaches Draw Graph. I didn't chase this; see Left.
- Q9c's Arithmetic result ("Last term" wrapped) is checked for width only, not for the scheme's lines (that is nov2fix2).

## Left
- With a Σ term and no letter (e.g. Σ3(1/2)ⁿ, S∞ unknown), a and r are filled but the two Σ lines are not in the Working. They show only when a letter is solved.
- The Formula Solver's TOOLS opens on Assumptions (Show Working is item 2). Calculate and the new Tangent TOOLS open on Show Working. Making it the same on every screen would change many frames; it needs its own brief.
- The Σ term must use n, typed with ALPHA 8 (or K). Other letters say "No n in the Σ term".
- The sim/real difference for DOWN from the last y row in Graph&Table (see NOT VERIFIED).
- Arithmetic "First terms" and the S_N < 100000 < S_(N+1) line belong to nov2fix2, not done here.

## Rules
- Rule 3 (question's words) decided the Ordinates row and the Σ term row, and both read naturally.
- No rule made things worse here.
