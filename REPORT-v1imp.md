# v1imp: Criftal's public work into main, for 1.0.0

Branch `v1imp` (worktree ~/dev/cg100-addins-v1imp), from main 899037a. Public main (PointOfPressure/cg100-plus,
clone ~/dev/cg100-plus-public, read only) imported up to **5cc0de4** (5cc0de4887e34b573850a865b0e81d039080e158,
written to ~/dev/cg100/v1imp-public-head.txt). Nothing was pushed, published, flashed or merged. GitHub, Discord,
the Pi and the calculator were not touched. No branch was made in another repo. Inbox: ~/dev/cg100/inbox-v1imp.md
did not exist at any check (start, before each step, before finishing), so no notes were acted on.

## Result
- `cd cgos && tests/run.sh`: **ALL AT BASELINE** (95 suites, on the final build). No count went down; up from main:
  boot1test 56->63, boot2test 59->72, calctest 1865->1867, clk1test 83->84, evaltest 20067->20068 (of 20077),
  searchtest 686->692; new: batlogtest 105, giac1test 131, nb1test 57, v1imptest 59.
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: 0 errors, CGOS.g3a
  **1,586,756 B** (main 1,565,020 B; +21.7 KB is combo9's battery diary, settings page and power-off, and nb1). giac is
  OFF in this build, as in public.

## 1. What public has that main lacked, and the other way round
Our last export is public's `sync: opt1 (cg100-addins f624787)` (9b3ce318), and f624787 is private main's merge of
opt1, so I diffed from there. Its tree equals f624787's cgos/ and lib/ apart from publish-chain.sh's two path
rewrites (sim.c, recurvalues.py). Public's history in b0977ba after it (`git log 9b3ce318..b0977ba`):

| public commit | what | author |
|---|---|---|
| c2f8f5f2 sync: combo9 (cg100-addins 8705c13) | batlog1 (battery diary, Battery Log), boot3 (no power-on screen; red CRT power-off, can be off), set2 (System > CG100+ page, Student/Advanced Level), combo9's merge of the three, pwr1os.py cache written whole | Criftal |
| 398bb2fa sync: giac1 (cg100-addins 6dfe069) | giac as the fallback behind CG100+'s CAS (only with CG_GIAC; OFF in the normal build), giac( in Advanced, 4 s limit, sim-giac, giac1test; wsl1 test fixes; flash1 build changes | Criftal |
| 2290fc67 sync: int1 (cg100-addins 15fb773) | nb1: the night runs' crashes and Calculate fixes (popup NULL, x_formula index -1, calc marker, varmenu, gt_table, gcd64) + nb1test; nb1-wrap (Calculate's cursor wraps at the line ends, as OS 02.20); Level row hidden while Advanced adds nothing; GIAC2 (giac builds only); calctest 1867, clk1test 84 | Criftal |
| 9aa3c30a (PR #133) | Conditional row line 2: "= A that are also B ÷ everyone in B" (Jun19 Q14(a)(iii), Jun23 Q13(b)), searchtest 686->692 | Criftal |

Merges 72b914ad, 0ae649c2 and b0977ba carry nothing of their own. 5cc0de4 (Sayer's squash, 14 Dec) = b0977ba minus the
Exam Mode code and tests (the same 13 files as Sayer's private 9dcd51a "Simplify startup and tests") plus one README line
and one docs/PLAN.md line. So private main already had that cleanup; nothing in 5cc0de4 was missing here beyond the four
commits above.

After the import, `git diff HEAD 5cc0de4 -- cgos lib` shows only the two path rewrites; my own changes since then are
listed below. The rest of the difference is:
- **Public only, not brought in:** the files only the public repo has: its README, AGENTS.md, CLAUDE.md, COPYING,
  LICENSE, NOTICE.md, docs/ (DEVELOPING, PLAN, img), .github/, tools/get-os-image.py, tools/get-toolchain.sh,
  and its own build.sh (looks for a toolchain). publish-chain.sh exports cgos/ and lib/ only, so these belong to
  the public repo. Main keeps its own build.sh (CG_TOOLCHAIN, the rig's build id) and .gitignore.
- **Main only, all kept (194 files):** every REPORT-*.md, APPS-AUDIT, KEYS-STATUS, PERF-*, THEME-AUDIT, badapple/,
  cucheck/, demo/, hello/, voxel/ host files, theme1-sheets/, theme2-audit/, femboy-sheets/, tools/mkassets.py,
  tools/mkicons.py, new-addin.sh. Sayer's 15 Dec cleanups (9dcd51a, 899037a) stay: no exam file, exam test or
  cg_exam code came back (checked: `lib/exam.*`, `cgos/tests/exam*` absent, no cg_exam/exam.h in cgos or lib).
- **Only on Criftal's machine:** his cg100-addins commits 8705c13, 6dfe069 and 15fb773 and their reports
  (giac1test's docstring names REPORT-giac1.md). Their code is in through the syncs; the reports aren't here.
- **combo9's reports:** private combo9 (a37b8bd, what the sync was made from) has REPORT-batlog1.md; REPORT-boot3.md,
  REPORT-set2.md and SETTINGS-AUDIT.md were untracked in the boot3/set2 worktrees. All four are now committed
  (305111d3). set2's previews stay in ~/dev/cg100/spec/set2/.

## 2. The import (Criftal credited)
`git cherry-pick -x` of the four commits, oldest first. Each keeps Criftal's authorship as in his public commits
(`Criftal <196443927+Criftal@users.noreply.github.com>`) and gets a "(cherry picked from ...)" line:
5b4d95ca combo9, 5a49e8d4 giac1, 0630aaad int1, 0f74a3c3 PR #133.

The code merged cleanly, including sim.c, settings.c, lib/sys.c and lib/cg.h, which Sayer's 9dcd51a had also changed.
His removal of the exam code stays and Criftal's additions sit next to it. The only conflicts were in baseline.txt,
twice. I kept both sides' numbers:
- combo9: Sayer's `ez3test 24` (his cleanup removed ez3test's exam case) with combo9's `boot2test 72`.
- int1: int1's `clk1test 84` with Sayer's `ez3test 24`.

Fixed after the import (a1e029cd), so no check of his or ours is lost:
- **batlogtest was gone from baseline.txt.** int1's baseline dropped it (b0977ba and 5cc0de4 don't run it). The cause
  was int1 hiding the Level row: batlogtest's Power Mode route (System > CG100+, 4 DOWN) then landed on "Start in
  CG100+", and "Power Mode set to Fast" failed. The route is 3 DOWN now. batlogtest 105/105 is back in run.sh's list.
- **pwr1test and bat2test (74/75, 144/145):** they load cu-loader's SH-4 interpreter, tests/sh4.py, from
  ~/dev/cu-loader. That checkout moved from exam-lock to main, and cu-loader's main never had the file (it came with
  its Exam Mode lock commit 9a10860 and lives on its boot1/flash1-3 branches). The tests now take the first cu-loader
  checkout that has it (~/dev/cu-loader, then ~/dev/cu-loader-*: boot1's and flash3's copies are identical).
  pwr1test 88, bat2test 155. I didn't copy sh4.py into CG100+, because the publish chain would then put cu-loader
  code on the public repo.

## 3. giac1test and gint1test here
- **giac1test needs sim-giac** (cgos/sim/build.sh with SIM_GIAC): the host's giac plus khicas-cg100's giaccore
  `giac_cg.h`. There was no giaccore build (~/dev/khicas-cg100's main has no giaccore; it is on branch khicas-cg100,
  remote `pub`, commit 2040ca82, checked out only in the detached ~/dev/khicas-flash) and no libgiac-dev.
  Done:
  - `sudo apt-get install libgiac-dev` on the TR (Ubuntu's 1.9.0.93). This is a system package change.
  - `cgos/sim/giac_cg.h`: a copy of giaccore's interface header (the 4 functions and flags), used when no giaccore
    build is found. It goes next to giac_host.cc (GPL-3, as giac). The header is already public on the khicas-cg100
    branch. run.sh builds sim-giac whenever the host has giac.
  - giac1test 129 -> **131**: sim/giac_cg.h declares every giac_cg_ call giac_fb.c makes, and it has the same
    declarations as a giaccore's header when one is found (SIM_GIAC, khicas-cg100's build, khicas-flash, or commit
    2040ca82 in this clone). A header with one changed type fails it.
- **gint1test** checks ~/dev/gint-cu, ~/dev/cg100/toolchain-gint1 and ~/dev/cu-loader, which are all on the TR. It
  is 122/122 before a calculator build (one case reads CGOS.g3a) and **123/123** after it, the baseline. No change was needed.
  The same goes for puttest (19/19 without CGOS.g3a, 20/20 with it, as memory notes).

## 4. System > CG100+: "Power-off Animation" ran into its toggle
- **What was wrong:** the menu font has 18 px cells from x 8. "Power-off Animation" is 19 letters, so it ends at
  x 350, but the toggle starts at x 344. Its "n" touched the toggle (shots/v1imp/cgpage-before-power-off-animation.png).
- **What changed:** the label is **"Power-off Effect"** (16 letters, ends at x 296, the toggle 48 px clear) on the page,
  in settings.c's item table and in the search entry. The search words keep animation, crt, power off and shutdown.
  I shortened the label rather than move the toggle, because every toggle on Casio's settings pages sits at the same
  right edge, and moving one row's would break the column. "Effect" says what it is (the off picture) and keeps "Power-off" for the
  novice's words. A shorter "Off Animation" could be read as "animation off". 18 letters is the most a toggle row
  fits (Unlimited Integers, to x 332). Comments in keywait.c, settings.h, os.h, sysapp.c follow the new name.
- **How it was checked:** the new suite v1imptest (59, in run.sh/baseline.txt):
  - Every row of the page in Student, Advanced with giac's rows (sim-giac), Dark, Solarized Light (the long theme
    name) and Power Mode Battery Saver, at the top and scrolled to the end: the label's cells end at least 4 px
    before its value or toggle, with blank columns between. The toggle's x and the cell width are measured from
    the Full Screen row.
  - From HOME, TAN UP OK and 2 DOWN light "Power-off Effect".
  - No "Power-off Animation" string is left in src.
  - Search from HOME lists it on the first page for POWER OFF EFFECT, POWER OFF, POWER OFF ANIMATION and
    ANIMATION, and EXE opens the same page as the route.
  - Rebuilt with the old label, the suite fails 7 cases (the 4 Student/Dark/Battery Saver/Solarized states of the
    row, the lit-row check, and both name checks).
  - boot2test and set2test check the new name (same counts; boot2test's "hidden with the extras off" checks
    both names).
- **Re-recorded:** opt1_screens.txt, the `theme` route's screens 3 and 6. Both are this page (before and after a
  theme is picked), recorded under run.sh's env. `--update` changed no other line.

## Previews (shots/v1imp/, from `python3 cgos/tests/v1imptest.py --previews`, 2x)
- cgpage-before-power-off-animation.png: the page on main + the import, label into the toggle
- cg100plus-page-after.png, cg100plus-page-after-dark.png, cg100plus-page-after-advanced-giac.png: the page now
- search-power-off-after.png: HOME search POWER OFF
- The daily screens, as combo9 brings them into main (boot3, set2; the first time they reach main):
  - home.png: HOME
  - startup-poweron.png: start at power-on (Start in CG100+): black, then HOME, with no picture
  - poweroff-sequence.png: SHIFT AC: the mark, the red CRT squash, the line, the dot, black, then HOME after ON

## Device checks (~/dev/cg100/DEVICE-TODO.md, 5 lines starting "v1imp:")
The renamed row and its toggle; SHIFT AC / ON with this build; nb1's two crash fixes; nb1-wrap's cursor at the line
ends against Casio's own Calculate; Battery Log keeps the diary across the update. boot3's older lines say "Power-off
Animation": the first v1imp line says they mean this row.

## For Sayer
- **Publishing after this merges:** ~/dev/cg100/publish-last.txt is still 9b3ce318, which the squashed public clone
  no longer has (`git rev-list` from it will fail). publish-chain.sh resumes only from `imp*-public-head.txt`, and
  this job's file is v1imp-public-head.txt, which that glob doesn't match. After v1imp merges, put 5cc0de4 into
  publish-last.txt, or rename the file to match the glob. I didn't change publish-chain.sh or publish-last.txt.
- The next export would also carry cgos/sim/giac_cg.h (already public on the khicas-cg100 branch). It carries no
  ~ path: the new paths go through expanduser.
- cu-loader's main has no tests/sh4.py. When flash1-3 (or boot1) merge there, the first lookup path finds it again.
- Criftal's 16 Dec bundle (~/dev/cg100/handoff/from-criftal-1216/: gint-cu flash1-3, cgemu --file patch,
  KhiCAS-full-flash.g3a) was not part of this brief and is not applied.
- Rule check (north star): nothing here made a rule worse. One thing seen: HOME search POWER OFF lists Binomial
  Expansions and Rnd Round Off above the two power-off settings (shots/v1imp/search-power-off-after.png). That
  order isn't new here (searchtest pins it) and the settings are still on the first page. A novice looking for the
  off setting might be thrown by "Binomial Expansions" first.
