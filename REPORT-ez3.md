# REPORT: ez3 (8 Dec 2026)

Brief: Sayer's list typed on his calculator (8 Dec 15:47), Critor's Exam Mode note and WhatUSay's long-answer
report (Discord, 8 Dec 17:14). Branch `ez3` (from main d1aac83), worktree ~/dev/cg100-addins-ez3. Nothing was
flashed, copied to a calculator, pushed or released.

Result: `cd cgos && tests/run.sh`: **ALL AT BASELINE**, 84 suites (examtest 36 -> 37, new ez3test 25 of 25;
puttest 20 of 20 now that CGOS.g3a is built). Calculator builds `./build.sh cgos|hello|demo|badapple`: 0 errors,
0 warnings; **CGOS.g3a 1,496,008 bytes** (under 2 MiB). `tests/examcalc.py` (calculator ELFs): 16 of 16.

## 1. The "tilt tips" toggle on the help page: not found, nothing removed

What was asked: remove a tips/hints on/off setting on or near CG100+'s help page.

What I found: there is no such toggle in CG100+. Searched:
- every source file in cgos/src and lib for tips, hint, tooltip, toggle and every POP_TOGGLE row (the only
  toggles are Casio's own Settings rows, Full Screen, Free Body's g=9.8 / Two Bodies, Graph&Table's Select,
  Distribution's Label);
- every branch of this repository, exam-private and exam1 included (`git log --all -S Tips`, `git grep` per branch);
- cu-loader, mpm-0220 and the installer; the OS 02.20 manual text; the scraped OS frames;
- the screens themselves in the simulator: the Help page (SHIFT TOOLS, and TOOLS > CG100+ Help), Calculate's
  TOOLS and Settings lists, and HOME's TOOLS and SETTINGS.

The Help page has no setting on it, and nothing anywhere turns tips or hints on and off. Rather than remove
something on a guess, I left it. **Question for Sayer:** where does it appear (the keys from HOME, or a photo)?
If it is the Catalog's hint bar (the grey "what to type next" bar inside a command's brackets) or the grey
"TOOLS: Working" row, say so and it is a short job. The real calculator was not on the rig, so I could not look at
the build installed on it.

Tests: none (nothing changed).

## 2. Lowercase algebra (Settings > Lowercase Letters, on by default)

What was wrong: algebra typed with ALPHA showed as capitals (A, B, Y) while students write a, b, y.

What changed:
- New row **Lowercase Letters** in Calculate's SETTINGS, first of CG100+'s own rows (above Unlimited Integers),
  **On** for a fresh CG100+, hidden and inactive with CG100+'s extras off (plain Casio).
- Only the drawing changes. A letter is still stored as the capital (`math2d.c` m2_shown_code; `glyph()` is
  given the small letter). So every variable is the same one as before: stored values, `solve(`, the CAS, the
  Catalog's commands, Graph&Table, Equation, Show Working, history and every saved file all see A, B, C. A file
  saved with it on reads the same with it off, and the other way round.
- X, E, I and R stay capital. Their small letters are already other things on Casio: x (the XTT key's x), the
  constant e, i, and polar r. A small "e" for the variable E would look exactly like the constant e, and the
  same for r. That would be a hidden wrong answer, so these four keep their capitals. Students type x with
  the XTT key as before.
- A word's capitals stay as they are ("Mat A", "Vct B", "Root found", "Not Found").
- Graph&Table's graph labels (y1=ax²+b on the Graph tab, the Copy list) and the Equation Solver's letter names
  ("Solve for: a", "a=0") follow the setting, so they match the equation.
- Settings file: the new value is the last of CG100P.CFG's values. A file from before it (fewer values) loads
  as before and gets On.
- Help page: "SETTINGS > Lowercase Letters: ALPHA letters show as a, b, c. They are the same memories A, B, C."
- **Bug found and fixed on the way (it was on main):** with CG100+ on, storing a value failed: `3→A` EXE gave
  "Math ERROR Can't solve exactly". Since WA1 the store arrow is "`>" inside, and Calculate's "is this an equation
  to solve?" check only skipped "->", so 3→A was read as the inequality 3>A (`calc.c` solvable_line).
  It now stores 3, and 2A gives 6.
- The suites were recorded with capitals, so `tests/run.sh` sets `SIM_LOWER=0`, the same way it sets SIM_RAD:
  only the default changes, and a saved setting still wins. ez3test runs without it, so it tests the real default.

How it was checked (tests/ez3test.py, from HOME, keys as a novice presses them):
- lower-type: ALPHA A B M N U Y is drawn `abmnuy` and the items are still `ABMNUY`. The sim now logs
  "SHOWN x y text" (as drawn) beside "MATH x y text" whenever they differ.
- lower-keep-xeir: ALPHA X E I R, SHIFT 1 (r), XTT: no letter changes.
- store / lower-store: 3→a EXE gives 3, then 2a EXE gives 6, with no error.
- lower-solve: a²-4=0 EXE gives {-2,2}. lower-expand: expand((a+2b)²) gives a²+4ab+4b² (the CAS works on A and B).
- lower-graph: Graph&Table y1=ax²+b. Viewed by eye too: the Equation Solver shows "Eq: a²=4", "Solve for: a", "a=0".
- lower-setting / lower-setting-vanilla / lower-off: the row is there with CG100+ on, hidden with it off;
  switching it off brings the capitals back.
- lower-vanilla-calc/graph/equation: with SIM_VANILLA=1, the frames are byte-identical with the setting on or
  off (Casio's own screens unchanged).
- lower-oldfile: a CG100P.CFG cut to the old count keeps its saved Radian (sin 90 = 0.8939966636), and the
  letters are small. lower-savedoff: a file saved with it Off gives capitals. lower-help: the Help line.
- Before / after: the same ez3test run on a simulator built from main fails 14 of its 25 checks (every
  lowercase check, store, exam-say, long-tall, long-tall-down, long-wide-start/arrow/scroll).

## 3. Exam Mode: say why before returning

What was wrong (Critor): in Exam Mode, `cg_init` returned at once, so the user saw the busy flag flash and
was back on the Add-ins screen with no reason.

What changed (`lib/sys.c` cg_exam_say, `lib/exam.c` cg_exam_text):
- The decision is unchanged and is still made first: `cg_exam_allowed()` on the flash log, before anything else.
- When it refuses, cg_init calls one function, `cg_exam_say()`, and then returns false. That function draws
  two lines centred on a white screen with gint's font: **"CG100+ doesn't run in Exam Mode"** and **"Press any key"**.
  The add-in's name comes from a weak `cg_app_name` that CG100+ defines; the other add-ins built on lib say
  "This add-in". On an OS without the proved check, it says "... needs OS 02.20 or 02.00" instead, because the
  log there cannot be trusted to say Exam Mode.
- It waits for the key that started the add-in to come up, then for any key, then for that key to come up.
  Otherwise the key could restart the add-in from the Add-ins menu straight away. After 30 s with no key it
  returns anyway, so the OS can still power off. The 30 s are counted on the RTC's 64 Hz counter, which is
  read only.
- It uses only gint's display (VRAM, then the panel driver `r61524_display` directly) and two read-only
  registers: the key matrix and the RTC counter. No OS call, heap, UTLB, timer, file or USB. It does not call
  `dupdate`, because CG100+ wraps dupdate (theme.c, which can use a kmalloc buffer), so none of CG100+'s own
  code runs in Exam Mode.
- Fail-closed (REPORT-examlock.md): the rule is still met in substance. Nothing starts, nothing is written,
  and the add-in still returns false on every path. The one thing given up is the old "nothing drawn": the
  screen is drawn. The brief allowed exactly this, but it is the reason to read this item twice.

How it was checked:
- `tests/examcalc.py`, rewritten for the new rule, on the four calculator ELFs (cgos, hello, basetest,
  badapple): 16 of 16. In each ELF, cg_init's first call is still cg_exam_allowed(0x80020020, 0xA0B20000). On 0,
  the path up to the return makes exactly one call, to `_cg_exam_say`, has no jumps away, and returns the
  check's 0. `_cg_exam_say` calls only `_cg_exam_text`, `_dclear`, `_dtext_opt` and `_r61524_display`, with
  no branch out of itself. `_cg_exam_text` calls nothing.
  This check caught a real problem while I worked: the first version called `___wrap_dupdate` (CG100+'s theme
  code) and was changed.
- `tests/examtest.py` 37 of 37 (was 36). The sim cases now check that the refusal logs exactly the two lines
  (`EXAMSAY ...`, from exam.c's own text), draws nothing else, writes no file and exits 1. Added: a case that
  SIM_EXAM=off gives no line, and one that an OS without the proved check gets the OS line, not "Exam Mode".
- ez3test exam-say: SIM_EXAM=on.
- Only a real calculator can show that the drawing and the key wait behave there: DEVICE-TODO lines 1–2. The
  layers in cu-loader (exam-lock) still need their own jailbreak test, as REPORT-examlock.md says.

## 4. Long results cut off

What was wrong (reproduced):
- **Calculate, a tall answer:** expand((1+2x)^20) wraps onto 12 rows, more than the screen holds. UP selected
  it showing its last rows, and the next UP jumped to the typed line. The rows from 189190144x^10 to
  508035072x^15 were never on screen (main fails ez3test long-tall with exactly these 7 coefficients missing).
- **Calculate, a wide answer with nowhere to break** (one long fraction, e.g. simplify(1/(x+1)+...+1/(x+7)) =
  (7x^6+168x^5+...)/(x^7+28x^6+...)): it was drawn right-aligned, so its start was off the left edge, and
  LEFT/RIGHT did nothing (main: drawn at x -465, and it stays there).
- The Binomial Expansions form's Result tab was already fine. Every term of (1+2x)^12 (12 terms),
  (1+2x)^(1/2) and (2-3x)^-3 (with fractions) wraps and can be read with DOWN, and the Working lines fit
  (widest 368 px). Show Working for a long partfrac wraps and fits.

What changed (`calc.c`):
- A selected line taller than the history view is read a row at a time. UP and DOWN scroll through it 30 px at
  a time and move on to the next line only at its ends (tall_step; keep_visible leaves the view inside the
  line). Coming from below you see its last rows, from above its first. CG100+ on only.
- An answer wider than the screen that term_rows cannot break is shown the way Calculate already shows a wide
  list (LST1), which is the OS's way for a long answer: from its start, with the blue ▶ at the right edge.
  Selected with UP, LEFT/RIGHT scroll it 24 px a press, and the ◀/▶ arrows turn yellow (wide_row ->
  list_row). CG100+ on only.

How it was checked (ez3test, from HOME):
- long-tall: UP pressed 1 to 15 times on expand((1+2x)^20). Every one of the 20 coefficients is fully on
  screen at some point. long-tall-top: then the typed line. long-tall-down: DOWN scrolls back the same way.
- long-wide-start: the long fraction starts at the left edge (x -6 in the log = the frame's edge).
  long-wide-arrow: blue arrow pixels at the right edge of its rows. long-wide-scroll: UP, RIGHT ×6 scrolls
  144 px. long-wide-end: RIGHT on to its end.
- long-form: the Binomial Expansions Result tab, (1+2x)^12 with 12 terms: every coefficient read with DOWN.
- Not changed: straight after EXE, a tall answer still shows its last rows with the new input line under it,
  as Casio keeps the input line in view. The scrollbar shows there is more above, and UP reaches the start.
  If Sayer wants the first rows shown after EXE instead, that is a one-line change.
- Not changed: a wrapped answer with one single row still wider than the screen. I found no example.
- Noticed, not changed: the Binomial form's Terms field stops at 12, so the 13th term of (a+bx)^12 is "+...".
  AQA never asks for that many.

## Reference frames re-recorded

- `tests/ux2_frames/help-graph.png`, `help-commands.png`: the Help page has one more line (the Lowercase
  Letters setting), so its scrollbar thumb moved. The text in both frames is unchanged (compared by eye, old
  and new).

## Tests changed (counts the same or higher)

- `ez1test.py`: "pi/root Result switched, the rows stay" now presses UP 8 times, not 7, because Calculate's
  Settings has one more row. The check is the same; 53 of 53.
- `examtest.py`: the sim cases check the reason line instead of "nothing drawn"; 36 -> 37 cases.
- `examcalc.py` (not in run.sh): the refusing path may call only cg_exam_say; new checks on cg_exam_say and
  cg_exam_text; 8 -> 16 cases.
- New `ez3test.py` (25), added to run.sh's baseline. `run.sh` sets `SIM_LOWER=0` (see 2).

## DEVICE-TODO.md (5 lines, "ez3: ...")

1. Exam Mode, a loader that still reaches the add-in: the two lines are drawn, any key goes back, and the key
   does not restart CG100+. Do this by hand, never from the rig.
2. The same, no key: it goes back after about 30 s.
3. An existing CG100P.CFG: Lowercase Letters is On, letters draw small, 3→A stores, the other settings are kept.
4. expand((1+2x)^20), UP repeatedly: smooth scrolling through the answer on the real hardware (no lag).
5. The long fraction: starts at the left, the arrows show, RIGHT scrolls.

## Inbox and the trial rules

- ~/dev/cg100/inbox-ez3.md did not exist at any check (start, before each item, before finishing). No notes
  acted on.
- Rule 5 ("Casio screens keep Casio's look ... with the + toggle off, it is the plain Casio OS"): Lowercase
  Letters changes how ALPHA letters look on Casio's own screens (Calculate, Graph&Table, the Solver) while +
  is on. Sayer asked for exactly that, with a switch, and with + off nothing changes. So I read the rule as "+
  off is plain Casio", which still holds. Worth saying in the review: a + feature that changes a Casio
  screen's look is allowed when it is a setting.
- The bar: lower case matches the paper (y = ax² + b). Keeping X, E, I and R capital keeps a novice from
  typing a variable that looks like the constant e or Casio's x.
