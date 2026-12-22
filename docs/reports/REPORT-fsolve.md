# FS: Formula Solver (A-level mechanics), report

Branch `fsolve`, 29 Nov 2026. Built and tested on the simulator and with a calculator build.
No calculator or USB touched, nothing pushed.

## What is done
Equation, type screen, **TOOLS** (CG100+ only) opens the list "Formula Solver":

| Form | Fields (defaults) | Textbook cases |
|---|---|---|
| Constant Acceleration (FS01) | s u v a t | 26 |
| Projectile (FS03) | U θ h(0) g(9.8) t R H V | 29 |
| Forces & Friction (FS05) | θ m g(9.8) µ P a R F | 26 |
| Forces & Friction (down) | the same, friction up the slope (title "Friction (down)") | 26 |
| (both friction forms) | extra cases | 5 |
| Moments (FS07) | L W p q W1 d1 W2(0) d2(0) R1 R2 | 16 |

- Looks like the Solver: blue title, maths-font rows, black lit row with the pencil, Execute button,
  scroll bar, Setup/Result tabs. An unknown shows as `?`.
- Keys: UP/DOWN move. A number (or OK/EXE/RIGHT) edits the row; expressions are allowed.
  DEL/AC empties it. An empty line + EXE also empties it. EXE/OK on Execute, or NEXTTAB, solves.
  BACK/PREVTAB goes result -> form -> type screen. HOME leaves. SETTINGS does nothing in a form.
  Values are kept while CG100+ runs.
- Results: only the fields that were unknown, 10 digits in Norm1, "Solution 1 / 2" with LEFT/RIGHT.
  A result has at most 4 unknowns, so it never needs scrolling.
- Errors: "Not enough values", "No Solution", "Range ERROR" (+ field name), "Nothing to solve"
  (all fields given and they agree), "Syntax ERROR" and the evaluator's other messages.
- One engine for all forms: while an equation has one unknown, find all its roots in range
  (samples + bisection, plus touching and close double roots), branch, and check every complete
  equation. Up to 4 solution sets.
- Some redundant equations were added so common questions that need two equations at once still
  solve: projectile with (U, R), (θ, R), (θ, t), (R, t) or (R, H) given besides h and g; beam with two
  unknown weights.
- θ is the screen name of the projectile/slope angle (so it is not confused with t).

### Things to know when using it
- **Friction forms: a and P are both measured up the slope.** In the "down" form, speeding up
  downhill gives a negative a.
- Constant acceleration keeps t = 0 as a solution when it is one (for example s = 0).
- Projectile: t must be above 0. With h < 0 (landing higher than the launch) both times are shown;
  the usual "lands on the roof" answer is the later one, Solution 2.
- Moments: positions only have to be >= 0. A d beyond L is shown, not rejected. A negative reaction
  is shown too (the beam would tip).

## Tests
- `cgos/tests/formtest.py` (run it on its own, without SIM_VANILLA): **171 of 171**.
  - 128 textbook cases against closed-form answers.
  - 5 random-state checks (12,000 states, no wrong answer). The states reported "not enough values"
    were not each proved unsolvable. I listed the stalling hidden-field combinations separately
    (not a committed test) and added equations for the common ones.
  - 37 screens against saved hashes (reviewed by eye), plus: with CG100+ extras off, TOOLS changes
    nothing.
- It is not in `baseline.txt`/`run.sh` (shared files).
- One-off UI fuzz with ASan/UBSan, not committed: 3,175 random-key runs and 3,190 filled-form runs,
  no crash, sanitizer report or timeout. It ran before the last two source changes (smaller field
  table with its t = 0 range fix, and the tall-expression position); formtest ran after both.

Screen suites, before -> after (all at baseline):

| suite | before | after |
|---|---|---|
| simtest | 263/273 | 263/273 |
| disttest | 226/226 | 226/226 |
| gttest2 | 348/453 | 348/453 |
| eqtest | 239/239 | 239/239 |
| stattest | 486/488 | 486/488 |
| evaltest | 20057/20066 | 20057/20066 |
| calctest | 1351/1907 | 1351/1907 |
| vartest | 37/37 | 37/37 |

## Size
`CGOS.g3a`: 581,288 -> **590,336 bytes (+9,048)**. No warnings in this branch's build. No new
images or big arrays; about 800 bytes of static RAM.

## Shared-file lines added
One line, in `cgos/src/equation.c`, first line of `key_type()` (no include added; the function is
declared inside the line):

    if(k == K_TOOLS && os_extras) { bool x_formula_menu(void (*)(void)); go_home = x_formula_menu(draw_type); }

On the real OS, TOOLS on this screen does nothing (scrape frame
`Equation/survey/tab0/tools-no-popup` is the plain type screen), so no Casio feature is replaced.

New files: `src/x_formula.c`, `src/x_formula.h`, `tests/formtest.c`, `tests/formtest.py`,
`tests/formtest_screens.txt`.

## Merging
`main` has moved on (0523694: Catalog, shared variables). A trial merge has no conflicts. On the
merged tree formtest is 171/171 and the calculator build succeeds (612,424 bytes; its 5 warnings are
in other files). I did **not** run the other screen suites on the merged tree.

## NOT VERIFIED
- Every Formula Solver screen and its popup: CG100+ extras with no real-OS frame. They follow the
  Solver's style but are not pixel-matched to anything. Casio's live emulator was not used.
- Nothing was run on a calculator, so **speed there is unmeasured**. A solve averaged 310-520
  equation evaluations in a random sample (worst about 2,200). The slowest filled-form simulator
  run took 0.13 s on the PC, which says little about the calculator.
- Full Screen mode: not screenshotted.

## Left to do / limits
- Questions that need a true simultaneous solve still say "Not enough values", for example θ and m
  both unknown on a slope, or h unknown together with certain pairs on a projectile.
- A typed line does not scroll sideways: past about 17 characters the end is off screen.
- A tall expression (fraction) covers parts of the neighbouring rows while being typed. On the top
  row it also sits a few pixels below its "s=".
- VARIABLE and CATALOG are not wired up in the forms.
- Values are not saved to storage.
- `FEATURES.md` (outside the worktree) was not edited.

Commits carry "Co-Authored-By: Claude Opus 5.5" as the brief asked; this session reports its model
as Claude Sonnet 5.5.
