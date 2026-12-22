# REPORT-ux5: the Formula Solver can be filled from the exam question alone (CRITIQUE-1 finding 4)

Branch `ux5` (from main 9465f06, tpl1 merged), worktree ~/dev/cg100-addins-ux5. Worked alone; no calculator, USB or main touched.
After-screens (simulator, 2x): `~/dev/cg100/ux5/a-*.png`. Before-screens are the critique's own: `~/dev/cg100/critique1/t05-*, t06-*, t07-*, t16-*`.
Owns: `cgos/src/x_formula.c` (+ `x_formula.h`); one helper added to `popup.c`/`os.h` (`popup_message3`, a 3-line error panel, extras only).

Key names are the simulator's (`cgos/sim/build/sim KEYS`, SIM_APP=equation). The Formula Solver is Equation > TOOLS
(`TOOLS 1 n` Mechanics, `TOOLS 2 n` Normal, `TOOLS 3 n` Pure, `TOOLS 4 n` Further). Everything here is behind os_extras:
with SIM_VANILLA=1 Equation's TOOLS still does nothing and Distribution's TOOLS has only Casio's item (formtest checks it).

## What changed, and how to see it

### 1. TOOLS > Input Descriptions on every form (all 24)
The Setup tab's TOOLS list is now **1 Input Descriptions, 2 Assumptions, 3 Diagram** (Diagram only on the forms that have one).
Input Descriptions is Distribution's own panel (five rows, UP/DOWN one row, PGUP/PGDOWN five, OK/EXE/1/BACK closes),
one plain line a field in the form's order, "name: what it is", with its direction and where it is measured from;
long lines wrap with an indent. Examples:
- Moments (`TOOLS 1 5 TOOLS 1`): "q: distance of support Y from end Q", "R₁: reaction at support X, upwards".
- Forces & Friction: "P: pulling force, up the slope (forwards on level ground)", "R: normal reaction from the surface",
  "F: friction, down the slope: it moves up the slope, or is about to", "α: angle of P above the slope; 0: along the slope",
  "Weight: weight mg, when it is given instead of m".
- Normal: Two Values: "P(X<x₁): probability that X is less than x₁ (for more than, 1 minus it)".
The Result tab's TOOLS is unchanged in order (1 Assumptions, 2 Show Working) with Diagram added last.
Screens: `a-tools-setup.png`, `a-desc-moments.png`, `a-desc-forces-end.png`.

### 2. TOOLS > Diagram: labelled pictures (lines + the OS menu font, field letters in blue, the same names as the fields)
Moments (beam P...Q, supports X and Y, L, d₁ from P, p from P, q from Q, W at the middle, W₁, R₁, R₂), Forces & Friction
and Friction (down) (slope θ, block, R, mg, P at α above the slope, F on the surface against the motion, a, "moving up/down"),
Energy on a Slope and Down a Slope (u and v at the two places, d along the slope, h upright, P at α, F), Projectile
(U at θ from a ledge h, H, R along the ground, V at landing, g), Circular Motion (r, v, "F, a" towards the centre, ω, T),
Collisions (Before/After, A and B, u₁ u₂ v₁ v₂, m₁ m₂, the positive direction). Any key goes back.
Keys: `TOOLS 1 5 TOOLS 3` (Moments), `TOOLS 1 3 TOOLS 3`, `TOOLS 1 4 TOOLS 3`, `TOOLS 4 3 TOOLS 3`, `TOOLS 4 4 TOOLS 3`,
`TOOLS 1 2 TOOLS 3`, `TOOLS 1 9 TOOLS 3`, `TOOLS 1 6 TOOLS 3`. Screens `a-diagram-*.png`.

**Moments now measures q the way questions do: support Y's distance from end Q** (p stays support X from end P; d₁, d₂ from P).
The equations and the Working lines were rewritten ("Moments about X: R₂(L - p - q) = W(½L - p) + W₁(d₁ - p)",
"Moments about Y: R₁(L - p - q) = W(½L - q) + W₁(L - q - d₁)").
CRITIQUE-1 task 7 (AQA 7357/2 Jun23 Q17), L=7, p=1.4, q=2 (=QY, as read naturally), W₁=0, d₁=0, W₂=0, d₂=0, R₁=4g:
`TOOLS 1 5 7 EXE DOWN 1 DOT 4 EXE 2 EXE 0 EXE 0 EXE 0 EXE 0 EXE 4 ALPHA COMMA EXE NEXTTAB`
- before: "No Solution" (`critique1/t07-j-q2.png`)
- after: W = 48g/5, R₂ = 28g/5; **FORMAT gives W = 9.6g, R₂ = 5.6g** (mass 9.6) (`a-t07-moments-result.png`, `a-t07-moments-format.png`).
  FORMAT now also toggles a result in letters to decimals when it has a fraction or root and no sin/cos (48g/5 ↔ 9.6g);
  results with sin/cos keep FORMAT = Working as before. The Working is always TOOLS 2.

### 3. Unknowns: the status bar says "[DEL]: make unknown"
While a filled field is lit on the Setup, the status bar row reads **[DEL]: make unknown** (`a-hint-filled.png`); on a "?"
field, on Execute and while typing it shows the usual status. DEL/AC empties the field (as before), EXE on a "?" field starts typing (as before).
Keys: `TOOLS 1 5 7 EXE UP` (hint), `... UP DEL` (gone, L=?).

### 4. Weight or mass
A **Weight** field (N, default 0 = not given) on every form that has m and g: Forces & Friction (both), Energy & Work, Power,
Energy on a Slope (both), Vertical Circle (both). Given, it fixes m by Weight = mg (the equation is used only when the field is
not its starting 0); the Working writes "Weight: Weight = mg, 0.65 = m×9.8, m = 0.066327 kg" first.
AQA 7357/2 Jun23 Q15 (t05): θ=0, μ=0.4, a=0.91, Weight=0.65, m left as ?:
`TOOLS 1 3 0 EXE DOWN DOWN 0 DOT 4 EXE DOWN 0 DOT 9 1 EXE DOWN DOWN DOWN 0 DOT 6 5 EXE NEXTTAB` → m=0.06632653061,
**P=0.3203571429**, R=0.65, F=0.26 (`a-t05-weight-*.png`; before: the student typed 0.65÷9.8 into m, `critique1/t05-j-filled.png`).

### 5. A force at an angle
New field **α** (default 0) = the pull's angle above the slope (Forces & Friction, Friction (down), Energy on a Slope, Down a Slope)
or above the direction of motion (Energy & Work, which also gets a **P** field: work Pd cos α, beside the old W).
Equations: R + P sin α = mg cos θ; P cos α ∓ F - mg sin θ = ma; on a slope F = μ(mg cos θ - P sin α); work-energy Pd cos α.
Working lines drop the α parts while α is 0, so the old forms read as before.
OCR Y421 Jun22 Q6b (t06): 5 kg, 2 → 5 m/s over 10 m, 3 N resistance, P at 25° above a 15° slope:
- Energy & Work, h = 10 sin 15° = 2.588190451: `TOOLS 1 7 5 EXE DOWN 2 EXE 5 EXE 2 DOT 5 8 8 1 9 0 4 5 1 EXE DOWN 3 EXE 1 0 EXE DEL DOWN 2 5 EXE NEXTTAB`
  → **P = 23.09605358 N** (before: W = 209.32, P by hand). Working: "Work-energy: Pd cos α - Rd = ½mv² - ½mu² + mgh",
  "P×10 cos 25° - 3×10 = ...", "P = 23.096 N" (`a-t06-energy-pull-*.png`).
- Energy on a Slope (no h to work out): `TOOLS 4 3 5 EXE DOWN 2 EXE 5 EXE 1 5 EXE 1 0 EXE DOWN 3 EXE DEL DOWN DOWN DOWN 2 5 EXE NEXTTAB`
  → P = 23.09605358, h = 2.588190451, F = 0.

New fields (α, Weight, and Energy & Work's P) are added **after** the old fields of each form, so the old field numbers and
every old test keep their meaning; α and Weight sit at the bottom of the form.

### 6. "No Solution" says why, errors list the fields
The number search records the first equation that cannot hold: either one with nothing unknown left (its two sides with the
numbers) or one whose only unknown has no value in its range (the value it would need). The message names the equation as the
Working does and lists the given fields in it:
- q read from P (q=5): "No Solution / Moments about Y: W=-15.68 / Needs W≥0: check L, p, q, R₁" (`a-t07-q-from-p-why.png`)
- reactions that do not add up: "No Solution / Resolve vertically: 140 ≠ 100 / Check W, R₁, R₂" (`a-why-resolving.png`)
- weight and mass both given and different: "Weight: ..." line.
- Not enough values: "Unknown: θ, m, μ, P, a, R, F" (`a-not-enough.png`)
- Range ERROR: "t must be 0 or more", "e must be 0 to 1", "θ must be 0 to 90°" ...
- Nothing to solve: "[DEL] on a field: make it unknown"
A solve with letters typed that fails still says "No values fit every equation" (the reason is only recorded by the number search).

### 7. Distribution > Normal > TOOLS > Find μ and σ: FORMAT
Already the same as from Equation on this base (ux4 made FORMAT open the Normal forms' Working): `SIM_APP=dist`
`DOWN EXE TOOLS 3 5 DOT 9 EXE 0 DOT 6 EXE DOWN 6 DOT 1 EXE 0 DOT 8 EXE NEXTTAB FORMAT` → "Working: Normal: Two Values",
z₁=0.25335, z₂=0.84162, σ=0.33998, μ=5.8139 (`a-t16-dist-format.png`). Two formtest screens now pin both routes; they
did **not** fail before this branch (the fix was ux4's).

## Tests
| suite | before (main 9465f06) | after |
|---|---|---|
| formtest (engine + screens + descriptions) | 402 / 402 | **486 / 486** |
| formtest engine (tests/formtest.c) | 167 | **278** (all pass) |
| run.sh (27 screen suites) | ALL AT BASELINE | **ALL AT BASELINE** (worktest 87/87, tpl1test 141/141, eqtest 239/239, disttest 547/547 ...) |
| castest / inttest / trigtest / odetest | 3000 / 84 / 62 / 35 | same, all pass |
| tooltest / ineqtest / pftest / rformtest / sertest / simulttest | 340 / 33 / 12 / 8 / 12 / 12 | same, all pass |
| fbtest (Free Body) | 130 | 130 |
| costtest | - | 470 keys, 0 slower (see below) |

New in formtest.c: the critique numbers (AQA Jun23 Q17 Moments in numbers and in g; AQA Jun23 Q15 weight; OCR Jun22 Q6b by
Energy & Work and by Energy on a Slope), pulls at an angle up and down a slope (P, a and the angle as the unknown), friction
less by P sin α, mass from the weight (forces, energy, slope, power), the weight line in the Working, "Pd cos α" in the
Working, and the why-records (`why_is`: Moments about Y gives W=-1.6g; resolving 140 vs 100; the weight line). Moments' old
cases were rewritten with q from Q (same beams). Random-state tests leave α and Weight at their 0 (they have their own cases).
New in formtest.py: 37 screens `ux5_*` (Tools lists, Input Descriptions frames, all 8 diagrams, the hint, DEL, EXE on "?",
the critique forms/results/Working, the reasons, FORMAT from Distribution and from Equation) and **24 Input Descriptions text
goldens** (`tests/formtest_desc.txt`, read with SIM_TEXTLOG=1 while DOWN walks each panel to its end; every form has one
entry per field). worktest: its two Moments cases now type q from Q (same beam, same answers); its golden text updated
("Moments about X: R₂(L - p - q) = ...").

**costtest baseline**: three lines raised, `formula-solver 5:DOWN, 6:DOWN, 7:UP` (85,076 → ~173,000). That sequence presses
DOWN DOWN UP inside the Formula Solver's TOOLS popup, which had **one** item (the keys did nothing) and now has two, so the bar
really moves; the cost is the same as other popup moves (Free Body's 144k-168k). No other key changed.

## Size
CGOS.g3a: **1,112,116 B (main 9465f06) → 1,134,552 B** (+22,436 B: 24 description tables, 8 diagrams, the new equations).
Calculator build clean (no " error"; no float printf, no star in a format).

## NOT VERIFIED
- Nothing was run on the calculator or the emulator: the diagrams, the status-bar text and the 3-line error panel are checked
  in the simulator only (it uses the OS's own fonts, so ≠ (0x11) and ≥ (0x12) are the OS glyphs).
- Full Screen mode (SIM_FULL) was not looked at for the diagrams (drawn at fixed OS coordinates).
- "[DEL]: make unknown" keeps the brief's wording, brackets included; the brief's rules also say "no [ ]" (meant for optional
  arguments). Change the string in draw_form_with() if Sayer prefers "DEL: make unknown".
- α and Weight typed **with letters** (the exact solve) only have the Moments-in-g case and the existing letter tests; no
  engine case types α as a letter.
- Weight on Power / Vertical Circle / outside the sphere: engine case for Power only.

## What is left
- Pictures for Energy & Work (no slope: it is the general form), Vertical Circle, Impact with a Wall, Oblique Impact, Power,
  Elastic Strings.
- Collisions and Circular Motion have m but no g, so no Weight field there.
- α and Weight are the last rows of each form (kept so every old test and field number holds); moving them next to P and m
  needs every positional test in formtest.c renumbered.
- A failed solve with letters typed has no reason yet (only the number search records one).
