# REPORT nov4fix1: Area finds where the curve and the line meet (Q15), search keeps the whole phrase

Branch `nov4fix1` (from main e2546da). Brief: critiques/nov4.md item 1 (AQA 7357/1 June 2020, Q15, 10 marks) and its search note.
Inbox (~/dev/cg100/inbox-nov4fix1.md): checked before each major step and before finishing. There were no notes, so I acted on none.

## What changed

### 1. Equation > Area: an empty From or To with Line: y= is where the curve and the line meet
- **Setup:** once Line: is y=, an empty To= (or From=) row reads **"(empty: where they meet)"** in grey, in the same style as "(empty: all real x)". It no longer shows "?". With Line: x-axis or Through curve, the row still shows "?", and Execute still says "Missing Value / Fill in To=".
- **Execute with To empty:** the end is the meeting point next to From, so the first one with x > From. With From empty, it is the first one with x < To. Lines, in the mark scheme's order (Q15):
  - e^x = 6-e^(x/2)
  - u = e^(x/2): u²+u-6 = 0
  - (u-2)(u+3) = 0
  - u = -3 rejected (e^(x/2) > 0)
  - u = 2: x = 2ln(2) = ln(4)
  - Area = ∫₀^ln(4) (6-e^(x/2)-e^x) dx. This is drawn as Casio's 2D integral with its limits.
  - = [6x-2e^(x/2)-e^x] from 0 to ln(4)
  - = (6ln(4)-2e^(ln(2))-e^(ln(4))) - (0-2-1). This is the explicit evaluation line (R1).
  - = 6ln(4)-4-4+3
  - Area = 6ln(4)-5
  - = 12ln(2)-5 (the second form)
  - The answer is **Area=6ln(4)-5**, in the meeting point's own form.
- **How it finds the point:**
  - A sum of e^(qx) terms and numbers that is a quadratic in u = e^(kx) gets the u lines. A u ≤ 0 is rejected with its reason. x comes from each u > 0, and e^(x/2) = 2 gives 2ln 2 = ln 4.
  - Otherwise the exact solver (cas_solve_turn) runs. If there is more than one root, the lines are "Meet at x = -1, 2" and then "So To = 2" / "So From = -1".
  - With no exact root, the line is "Meet at x = 1.146193221 (no exact x: a decimal)", and the area is a decimal.
  - The search for a crossing goes out from the typed end for 200 units, finely for the first 10. It stops where the curve is undefined.
  - If they never meet: "Math ERROR / They never meet after From" (or "before To"), with the cursor on the empty row.
- **To = ln 4 typed (the knowledge path)** gives the same lines from "Area = ∫" on. A typed ln(N) end is now kept as typed. Before, it became 2ln(2), which gave 12ln(2)-5 with no e^(ln 2)=2 step.
- **Every sloped line or curve** (Line y= not flat, and not crossed between the ends) now gets these lines: Area = ∫ (top - bottom) dx, then the antiderivative term by term, each end put in, the values, the area. Before, it showed "∫ line dx = …" and "Area = I - R".
  - The top function is found by the sign of curve - line.
  - The antiderivative's own rows ("Standard integral", "Integrate term by term", "Take out 2:") are dropped there, because they are not a method to copy.
  - A flat line keeps nov3fix3's Rectangle lines (Q10b unchanged). Crossed lines keep their parts lines.
- Code:
  - `area_meet()`, `area_exp_quad()`, `area_between()` and their helpers in cgos/src/cas_int.c. `cas_area_region()` takes a null lo/hi as "where they meet".
  - x_eqx.c: the row text, the empty end let through, and the typed ln(N) kept.
  - cas_cmd.c: a Working text can hold a 2D ∫ with limits ("\x06I" … "\x02" lower "\x02" upper "\x03").

### 2. Search keeps the whole phrase
- The query takes **64 letters** (was 30). The box already scrolls with its end in view.
- If letters are typed past 64, the word the cap cut is not searched, so a part-word like "cu" can't match Cumulative. A word still being typed below the cap matches by prefix as before.
- "consecutive" is a Sequence Behaviour keyword (with "term", "terms"). It counts only beside "term(s)": "maximum number of consecutive days" (Q8b) keeps FMax first, as on main.
- Results:
  - "region enclosed between the curves": Area, Sign Change, vangle(), Tangent ×2. No Cumuls.
  - "consecutive terms of a sequence": Sequence Behaviour only, by nov3fix3's whole-query rule. No Binomial.

## Keys (from HOME, + on, Degree)
- **Q15 (the novice):** `1 SHIFT CATALOG {area of the shaded region} EXE` opens Area.
  - Curve: `EXP XTT RIGHT EXE`. From: `0 EXE`. To is left empty: `DOWN`.
  - Line: `EXE 2` (y=). Line y=: `6 MINUS EXP FRAC XTT DOWN 2 RIGHT RIGHT EXE`. Execute: `EXE`.
  - Result: **Area=6ln(4)-5**, with the meeting lines under it. `TOOLS EXE` opens the whole Working (all the lines above).
- **Knowledge path:** the same, with To: `SHIFT EXP 4 RPAR EXE`. Same answer and same integral lines.
- **From empty:** on From, `DOWN`. Type To, then Line: y= as above.

## Removed
- "Missing Value / Fill in To=" (and From=) when Line: is y=. The meeting point replaces it. It stays for x-axis and Through curve.
- The 30-letter search cap.

## Old suites changed (same case counts)
- **nov3fix3test**, "Line y=2x (sloped) [W]": it expected "Area = 4 - 8/3 = 4/3". It now expects "Area = ∫(2x-x²) dx 0..2", "= (4-8/3) - 0", "Area = 4/3" (the new sloped-line lines). 92 of 92.
- **nov3fix3test and nov4fix1test, `rows()`**: the parser skips the search box line.
  - A long query's box is now wide enough to start at x=44, the row text's x. "show that a root lies in the interval" was cut to 30 letters before.
  - The list itself was right ("Sign Change" only). Only the parser read the box as a row.
- No reference frame changed.

## Test figures
- **nov4fix1test 47 of 47** (added to tests/baseline.txt). It covers:
  - Q15 from HOME with the brief's keys: the To row's words, Area=6ln(4)-5 on the Result, all 11 lines in order in the Working, and the scrolled Working frame's drawn text for the last lines;
  - the To-typed path (same lines from "Area =" on, no u lines);
  - From empty (x², To 2, y=x+2: From=-1, 9/2), To empty (10/3);
  - the decimal meeting (e^x = x+2) and never meeting (e^x = -1);
  - the new sloped-line lines;
  - nov3 Q10b (π-2 and its lines), nov2 Q14b (32ln(2)-33/2, below the x-axis), x-axis with To empty (Missing Value);
  - 5 searches, the 64-letter box, and every frame's width (≤ 384 px).
- tests/run.sh: **ALL AT BASELINE**. puttest was 19/20 before the calculator build and 20/20 after it, as expected.
- Calculator build: `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`, **0 errors**. CGOS.g3a is 1,458,032 bytes.

## Brief deviations
- The factor line reads **(u-2)(u+3) = 0**, in cas_factor's order, not (u+3)(u-2). It is the same factorisation, and any order scores.
- The substitution letter is **u** (lower case), as the brief writes it. The CAS's substitution symbol draws as u.
- The integral line puts the limits on Casio's ∫ template. Its "dx" is drawn in the template's own (large) font, as Casio draws it in Calculate.
- A "So To = …" line appears only when more than one meeting point was found (not for Q15).

## NOT VERIFIED
- On the real calculator (not touched): speed. The meeting search evaluates curve - line up to about 5,800 times when they never meet, or when the meeting point is far away. Q15 stops at about 280.
- The emulator: Area is CG+ only, so no Casio frame exists.
- Trig curves with an empty end: the search and the exact solver work in radians (as the Area integral does). In Degree they were not checked against a degree reading.

## Left
- Area's input description for From/To ("the x values at the ends of the region") doesn't mention the empty end. The row's own words say it.
- The Working's inputs line lists only the filled fields ("Curve y=e^x, From=0, Line: y=, Line y=…"). It doesn't say "To: where they meet".
- A meeting quadratic in e^(kx) with a constant in the exponent (e^(x+1)) uses the general solver and its "Meet at x =" line, not the u lines.
- Like terms are not combined in the own-form answer, e.g. 6ln 4 - 2ln 4 written out. The second form "= …" then gives the simplified one.
- nov4 items 2-8 (FMin/solve in t with π, Arithmetic Σ, implicit with a constant, f⁻¹ search, single trapezium, decimal places) are not part of this brief.
