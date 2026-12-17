# v1merge: v1small and v1pwr merged on main (after v1imp), for 1.0.0

Branch `v1merge` (worktree ~/dev/cg100-addins-v1merge), from main 52fb370c (the v1imp merge). Nothing was flashed,
copied to a calculator, pushed, published or released. I didn't touch GitHub, Discord or the Pi. Nothing from
exam-private or any Exam Mode exit was built, merged or used. No branch was made in another repo: cu-loader's
`v1pwr` branch (~/dev/cu-loader-v1pwr, 536304e) is as v1pwr left it. v1pwrtest only reads it.

## Inbox (~/dev/cg100/inbox-v1merge.md)
Missing at the start. It appeared while the first suite run was going. I acted on both of its notes:
1. "v1small's Exam Mode refusal restore is no longer wanted: take it back out ... Match main's baseline for the
   removed suites."
2. "DONE FOR YOU. Commit 91ada669 on branch v1merge already took the Exam Mode refusal restore back out ... Do NOT
   put any of it back ... rerun the suites fresh."

What I did: I kept 91ada669 (made on this branch by the main session, not by me) and put nothing back. It left
`ez3test 25` in baseline.txt although ez3test now has 24 cases (main's number), so run.sh failed it. I set it to 24
(commit 06993b16), as note 1 asks ("Match main's baseline for the removed suites"). I threw away the first suite run (it overlapped the
commit: ez3test 24 of 25) and ran everything again.

**For Sayer, so it is said plainly:** with 91ada669, the v1merge build (like main) has no Exam Mode refusal. CG100+ starts
normally inside CASIO's Exam Mode. Until tonight, HANDOFF-CRIFTAL.md section 7 said "Don't remove CG100+'s Exam Mode
refusal". v1small restored the refusal because of that rule and asked who removed it on 15 Dec. The rule is gone from the
rescrubbed handoff now, and the note says it is your decision, so I followed it. DEVICE-TODO's v1small Exam Mode line is
marked as not applying to this build. v1pwr's power-off hook still leaves the OS's own off untouched in Exam Mode
(it checks IsExamMode itself). That is cu-loader code and doesn't depend on the refusal.

## Result
- `cd cgos && tests/run.sh`: **ALL AT BASELINE** on the final tree (96 suites, with v1mergetest).
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, CGOS.g3a
  **1,610,152 B** (v1pwr 1,609,012 B; main 1,586,756 B).
- New suite **v1mergetest 110 of 110** (in baseline.txt, so run.sh runs it).

## The merges (git merge --no-ff, every commit of both branches kept)
| commit | what |
|---|---|
| da9d58de | Merge branch 'v1small' (7ea04b95, 0813118c) |
| a581f061 | Merge branch 'v1pwr' (19de7084 merge of v1imp, 53835e59, 03685bf4, d583ad25) |
| 91ada669 | (main session, per the inbox) the Exam Mode refusal restore taken back out |
| 06993b16 | ez3test 24 in baseline.txt (main's) |
| this branch | v1mergetest + shots/v1merge; this report |

v1small was built on main 899037aa, before v1imp. v1pwr already had v1imp merged in (its merge base with main is v1imp's
tip b7b5ed29), so it only met v1small's work.

## Conflicts: what each side did, and how both were kept

### 1. cgos/src/boot.c (v1small merge)
- **main (v1imp, through combo9's boot3):** boot3 rewrote the power-off: `boot_frame`, with its per-row glow-width loop
  (`glow_hw`), was replaced by `boot_still` + the red CRT close (`off_begin` / `off_frame`).
- **v1small:** one line in the old `boot_frame` glow loop, `MARK_CX - hw >= 0 &&`, so that in Full Screen it stopped
  reading `gx[-36]` (night run, AddressSanitizer). Git saw v1small's whole old `boot_frame` against boot3's empty hunk.
- **Kept:** main's file. The loop v1small guarded doesn't exist any more. boot3's loops over `gx[]` all stay in
  `[0, W)` (`boot_still`'s x loop, `glow_x1` counting down from W). v1small's *behaviour* (no read outside `gx[]`
  when powering off in Full Screen) is still checked: v1smalltest's `crash-poweroff-fullscreen` builds the sim with
  -fsanitize=address,undefined and runs SHIFT AC in Full Screen on this tree. It passes, now on boot3's renderer with
  v1pwr's row hooks.
- v1pwr's boot.c changes (BOOT_ROW / BOOT_ROW_DONE / BOOT_ROWS, `off_*` split per row) then merged cleanly on top.

### 2. cgos/src/popup.c (v1small merge)
- **main (Criftal's nb1, in int1):** `popup_message`: `if(behind) behind();` (gt_func's Linear Equation passed NULL).
- **v1small:** the same line in `popup_message`, plus the same guard in `popup_message3`.
- **Kept:** one guarded call in each function (a second `behind()` would draw the screen twice). The comment names both
  NB1 and V1SMALL. `popup_message3`'s guard (v1small only) merged without conflict.

### 3. cgos/src/x_formula.c (v1small merge)
- **main (nb1):** `name_w` answers for the "First terms=" row (`i < 0`); `draw_form_with` skips `cs[-1]`/`cv[-1]`.
- **v1small:** the same two fixes, word for word, with different comments.
- **Kept:** one copy of each, the comments naming both.

### 4. cgos/src/calc.c (v1small merge, merged without a conflict, checked by hand)
- **main (nb1):** `marker()` writes a blue pixel only inside the screen (`FR_Y + yy` and `px` bounds).
- **v1small:** `marker()` clamps its row range at 0 (`if(lo < 0) lo = 0;`), which also keeps the white halo inside the frame.
- **Kept:** both guards (v1mergetest `src-marker`). Each passes its own side's test: nb1test 57, v1smalltest
  `crash-eq-tall-nest` under ASan.

### 5. cgos/tests/baseline.txt (both merges)
- **v1small merge:** main had `clk1test 84, ez3test 24, boot2test 72` and the new `batlogtest, giac1test, nb1test,
  v1imptest`; v1small had `clk1test 83, ez3test 25, boot2test 59`, `examtest 37` and `v1smalltest 48`.
  Kept the higher number of each and every suite either side added: `clk1test 84, ez3test 25, boot2test 72`, examtest,
  batlogtest, giac1test, nb1test, v1imptest, v1smalltest.
- **v1pwr merge:** `v1smalltest 48` against `v1pwrtest 46`: both kept.
- **After the inbox note (91ada669 + my fix):** examtest gone, `ez3test 24` (main's), `v1smalltest 47` (48 less its
  exam-says-why case). These are the only numbers below what one side had, and the note asked for exactly these.
  Every other suite is at the highest of main / v1small / v1pwr (v1mergetest's `base-*` checks, one per suite).

### Merged cleanly, both sides' behaviour present
sim.c (v1small's SIM_TEXTW + v1pwr's SIM_OSHOOK; SIM_EXAM went with 91ada669), settings.c, lib/cg.h, lib/sys.c (as
main after 91ada669), bat2test.py / pwr1test.py (v1small and v1imp had written the same sh4.py lookup text), equation.c
(v1small's repeated-root line), x_basen.c (v1small's wrap), keywait.c / sysapp.c / oshook.c / main.c / hook/ (v1pwr).

## How it was checked
- **Full suite**, final tree: ALL AT BASELINE. Among them: v1smalltest 47 (poly, AC, lowercase, the four crashes
  under ASan, Base-N wrap), v1pwrtest 46 (hook, payload, setting, file, PowerOff), v1imptest 59, nb1test 57,
  boot1test 63, boot2test 72, opt1test 382, giac1test 131 (sim-giac), batlogtest 105, gint1test 123 / puttest 20 (after
  the calculator build).
- **v1mergetest (new, 110):**
  - `base-*` (97): every suite in main's, v1small's and v1pwr's baseline.txt is here at the highest of their numbers,
    except the three the inbox note names. `base-v1mergetest`: it is in baseline.txt itself.
  - `tree-*` (4): main 52fb370c, v1small 0813118c and v1pwr d583ad25 are in this branch's history; no conflict marker in
    any tracked file.
  - `src-*` (6): one guarded `behind()` in popup_message and popup_message3; the First terms guard once in name_w and once in
    draw_form_with; marker()'s two guards; boot.c is boot3's renderer with v1pwr's row hooks.
  - `both-*` (3): one build, from HOME: Equation > Polynomial 1, -4, 4 shows "x=2 (repeated, x2)" (v1small), and not
    with the extras off; System > CG100+ shows Power-off Effect = CG100+ and OK lists CG100+ / Casio / Off (v1pwr).
  - Mutation check, in a throwaway detached worktree: a doubled `behind()`, v1small's `boot2test 59`, a dropped
    `v1pwrtest` line and calc.c without v1small's clamp each fail their check (5 FAIL lines).
- **Daily screens against main, frame by frame** (sim built from main 52fb370c in a temporary worktree, now removed;
  SIM_FRAMEDIR, every frame + the last screen hashed): **identical** for HOME (Light, Dark, extras off), the start at
  power-on (2 frames), and SHIFT AC then ON from HOME, from HOME in Dark, from Calculate after 1+2, from an app in Full Screen
  (66 frames each), and with the extras off (Casio's off, 4 frames). So the merge changed no daily screen. What v1pwr adds
  (the same picture outside CG100+) is v1pwrtest's, unchanged.

## Previews (shots/v1merge/, `python3 cgos/tests/v1mergetest.py both --previews`)
- home.png: HOME (byte-identical to main's).
- startup-poweron.png: start at power-on (Start in CG100+): black, then HOME.
- poweroff-sequence.png: SHIFT AC from HOME: the still, the CRT squash, the line, the dot, black, HOME after ON.
- poweroff-sequence-fullscreen.png: the same in Full Screen, from an app (v1small's crash case, now on boot3's renderer).
- poly-repeated-root.png: Equation > Polynomial x²-4x+4: "x=2 (repeated, x2)" under the table (v1small).
- power-off-effect-row.png, power-off-effect-list.png: System > CG100+ > Power-off Effect and its list (v1pwr).

## DEVICE-TODO (~/dev/cg100/DEVICE-TODO.md, 2 lines "v1merge:")
- Run the v1imp, v1small (AC, Polynomial, Linear Equation) and v1pwr lines on the v1merge build itself, the 1.0.0
  candidate, not on the separate branch builds.
- v1small's "Exam Mode refusal is back" line does not apply to this build (inbox note, 91ada669).

## Notes
- The first suite run (00:42-01:35, before the inbox note) is not the result: 91ada669 landed in the middle of it, and only
  ez3test (24 of 25) failed.
- The other repos' v1pwr branch (cu-loader) needed no change for the merge.
- North-star rules: the merge changes no behaviour of its own, so it makes no rule better or worse. v1small's open questions
  for Sayer still stand: where the "tilt tips" toggle is, and whether to guard Casio's AC "Delete All?" trap (rule 5).
