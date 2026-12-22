# EZ1: four small fixes from Sayer's calculator notes (7 Dec, 17:40)

Branch ez1, from main 0686f46. Inbox (~/dev/cg100/inbox-ez1.md): no notes at any check (start, before each item,
before the finish), so none acted on.

## How it was checked

- The real OS: the emulator (CDP 9335, US region, started and stopped inside each batch with
  /tmp/cg100-emu.lock held). 5 batches, about 120 frames. The ones the tests use are in cgos/tests/ez1_ref/
  (36 PNGs, 192 KB). Only screens inside an app are compared, because the US HOME and Catalog root differ from the UK.
- The simulator: SIM_APP=os, from HOME, + off (SIM_VANILLA) and Radian for every comparison with the OS; + on
  for CG100+'s extra Settings rows and Catalog sections.
- New suite **tests/ez1test.py, 53 checks**, in run.sh and baseline.txt (ez1test 53 53). Against main's
  simulator (EZ1_SIM=<main's sim>) it fails 33 of them: 5 of the Settings checks, every ×10 and cursor
  check, and the Catalog checks drawn over a Graph&Table line with a nested power. The Catalog checks over Calculate
  and Recursion pass on main too, because nothing changed there (item 4).
- tests/run.sh: ALL AT BASELINE. Every other suite has the same score as on main, and no reference frame was re-recorded.
- Calculator build: 0 errors, CGOS.g3a 1,484,496 bytes (main 1,483,416).

## 1. Calculate > Settings: the menu moved when a setting was switched

**What was wrong.** settings.c reopens the Settings list after every toggle and after every sub-list (Angle,
×10 Key, ...). popup_list always started scrolled to the top, then moved down only far enough to show the lit
row. On the real OS the list stays where it was. Example: DOWN ×8, UP ×3, OK on √π Result. The OS still shows rows 5–9 with
row 6 lit. CG100+ jumped to rows 2–6, with row 6 at the bottom, so the whole list slid down. The same
happened after BACK from any sub-list, and on every row of CG100+'s 12-row list (Unlimited Integers, Error
Reasons, Exact ln and e are at its end, so the jump was largest there).

**What changed.** popup.c: a new popup_list_top(), with the scroll passed in and handed back. popup_list() is that
function, started from the top. settings.c keeps the main list's scroll for as long as the Settings popup is
open. Sub-lists still open on their first row, as measured. A row picked by its number while it is off the screen
scrolls just far enough to show it. This was measured: from the top, 7 then 1 shows rows 3–7 with ×10 Key at the bottom.

**Not changed.** With Show Option Numbers off, the OS itself moves the labels left (the number badges are gone);
tests/settingsref/optoff.png is the OS frame. CG100+ does the same, so this sideways move stays. If that is the move
Sayer means, it is Casio's.

**How it was checked.** 6 frames against the OS, all 0 px off (cursor included): scrolled, √π off, √π on, the
×10 sub-list, BACK from it, and 7 1 from the top. Two + on checks: Unlimited Integers and √π Result switched on
the 12-row list, with the label columns the same before and after. settingstest 293/293 is unchanged.

## 2. The ×10 Key setting did nothing

**What was wrong.** The key always typed the factory option (3), the ×10 with an exponent box, whatever the
setting said.

**What the OS does (measured, each option typed and evaluated):**
- (1) ×10^□ (Power): a plain × 1 0 and a power box, in the normal font. 2×10³ = 2000. 1÷2×10³ = **500**
  (plain left to right). At the start of a line it is an operator, so Ans goes in front: Ans×10² = 50000.
- (2) ×10 (Sci Notation): the small ×10 mark, with the digits after it on the line (not raised). It binds its
  number: 1÷2×₁₀3 = 5×10⁻⁰⁴. At the start of a line, ×₁₀2 = 100.
- (3) ×10□ (Sci Notation, factory): as before. The history shows (2×10³) in brackets. At the start of a line it is a Syntax ERROR.

**What changed.**
- calc.c do_action: the key types what the setting picks. Option 1 counts as an operator for Ans at the start
  of a line. Option 2 types the ᴇ character (0x0F, one character, so one DEL removes it).
- math2d.c: ᴇ is drawn as the OS's small ×10 (font cells E6FB + B5, matched pixel for pixel with the OS; before,
  it drew as "ᴇ").
- math2d.c, the line read for evaluation: a number with its ×10 mark is one value. 2ᴇ3 reads as (2×10^(3)), and
  ᴇ2 alone as (1×10^(2)). The same now holds for the ×10□ form in **every** app. Calculate already bracketed it on EXE,
  but Graph&Table, Equation and the others did not. **That was a wrong answer with the factory setting:** Graph&Table's
  table of y1 = 1÷2×10³·x showed 500 at x = 1. It now shows 0.0005, which ez1test checks. A number already in
  brackets (Calculate's history line) is not bracketed twice: the evaluator shows ((2×10^3)) as an exact 1/2000,
  where the OS shows a decimal.
- Option (1) end to end (Sayer: "the one people use most"): from HOME, Calculate, SETTINGS 7 1 BACK, then
  2 ×10 3 EXE 1 ÷ 2 ×10 3 EXE ×10 2 EXE shows 2×10³ = 2000, 1÷2×10³ = 500, Ans×10² = 50000. That is the OS's
  frame within 27 px, all of them in the history's top row (see below). The setting is kept after a restart
  (SIM_STORE check).

**How it was checked.** 18 frames against the OS (key, typed, EXE, 1÷2×10³ EXE for each option, plus option 2's ×₁₀2
alone and option 3's Syntax ERROR), with the cursor left out, each within 30 px. The results are read from the
screen (500, 50000, 500 for 1÷2ᴇ-3) and checked after a restart. **Still different:** in option 1's
three-line frame the top history line is cut one row lower than the OS cuts it, and the scrollbar is 3 rows longer (27 px).
That is history scrolling, the same for any tall history; I did not change it.

## 3. Graph&Table: no cursor in an exponent

**What was wrong.** gt_func.c drew the row being typed with the cursor only when the cursor's expression was
the row itself. In a power's exponent (or any template) the cursor is in a sub-expression, so the row was drawn
with no cursor at all. Since there was no cursor, there was nothing to blink either.

**What changed.**
- gt_func.c: the row gets the cursor when the cursor's top expression is that row (e and e2). Blinking then works
  through INP2's m2_blink as on any line. The BLINK key's off frame differs from the on frame only in the bar.
- math2d.c, measured against the OS while doing this. Each change applies only where it was measured, so no other
  suite's frames moved:
  - A cursor next to a character of the small font (in an exponent) is one column further left and 2 rows
    shorter. 7 Calculate frames from the scrape (2^10, 2^-1, 8^(2/3), 4×10⁵ ...) and Graph&Table x² are now 0 px off,
    cursor included. They were 27–36 px off on main, in Calculate too: the screen suites mask the cursor, so it never showed.
  - A power inside an exponent (x^2^3) rises 5 rows, not 6, and starts a column nearer. Graph&Table x^2^3 is now
    0 px off; it was about 1,800 px off, and the whole row was a row taller. This is limited to a power whose
    expression is an exponent. A first try that applied it to every small-font expression moved the powers on
    CG100+'s small-font working screens and failed 12 suites, so it was narrowed.

**How it was checked.** Against the OS in Graph&Table: x², x^2^3, LEFT LEFT (off phase), +1 inside the exponent
(on and off), and 7 Calculate scrape frames. With + on: the blink in x² and in x^2^3 after LEFT LEFT.
**Still different, not fixed (one OS frame each, too little to go on):** between 2 and a nested ³ the OS cursor is
3 px wide and reaches the nested power's top (27 px). A "+1" inside an exponent has its 1 two columns
further right on the OS (26 px), which is small-font spacing after +.

## 4. Catalog: BACK from a category list

**What the brief says:** CG100+ goes back to the previous menu, the real OS to the typing area.

**What the OS (emulator) does, measured on every level:** BACK goes up **one** level, and from the Catalog's root it
closes. Measured cases:
- Calculate, from the typing line, empty and with d/dx typed: Function Analysis, reached by DOWN OK and by 2,
  goes BACK to the Catalog root, then BACK to the line. LEFT does the same as BACK.
- Variable Data > Statistics → Variable Data → root → line.
- All > A → All → root.
- History → root.
- Graph&Table while typing x^2^3+1: Function Analysis → root → the line.
- Recursion: BACK from the root closes it.

CG100+'s Catalog does all of this already, + off and + on (Algebra and Calculus included). CG100+'s own search
(SHIFT CATALOG) is one level, and BACK closes it. **So nothing was changed:** following the brief would make
CG100+ unlike the reference screens. ez1test now pins the measured behaviour (9 frames against the OS and 3 + on checks), so a
change on a real calculator can be made deliberately. The emulator may not match Sayer's calculator here, and
only the calculator can settle it: there is a line in DEVICE-TODO.md (Casio's own OS, Calculate, 2 CATALOG 2 BACK, and
what LEFT does). The calculator was not connected (rig status).

## Real-calculator checks (DEVICE-TODO.md, 4 lines)
- Catalog BACK on Casio's own OS (above).
- Settings + on: switching Unlimited Integers or closing a sub-list, nothing moves.
- ×10 Key (1), (2), (3) typed and evaluated, and still set after a restart.
- Graph&Table x²: the cursor shows and blinks in the exponent, nested, after LEFT LEFT.

## Other things seen (not changed)
- The SHIFT CATALOG search's "Hypothesis Test" hint runs off the panel ("Hypothesis Test; level: Assumption…").
  Rule 2 says search descriptions are never cut off.
- Calculate: LEFT from a ×10 exponent jumps over the ×10 on the OS (4×10⁵ LEFT LEFT puts the cursor after 4);
  CG100+ stops at each part. These frames are already counted in calctest's misses.

## North Star rules (trial)
Nothing in this job made a rule worse for the novice. Rule 5 (Casio screens keep Casio's keys and look) is
what decided item 4: the measured OS behaviour was kept rather than the brief's description, pending the
real-calculator check.
