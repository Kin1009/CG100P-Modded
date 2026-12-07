# crif1: Criftal's 46 open PRs replayed onto main 25fde1e

Branch `crif1` (worktree ~/dev/cg100-addins-crif1). Each of the 6 stacks was replayed in tip order (#2, #6, #18, #48, #86, #95) with `git cherry-pick -x`, oldest commit first, keeping Criftal as author. A commit that an earlier stack had already replayed was skipped. One reorder: in stack #95, cd696b3c (PR #93's second commit) went before PR #95's two commits, as it is on PR #93.
Fixes of my own are separate commits named `crif1: ...`. Nothing was merged or pushed, and GitHub was only read.
The per-PR map is ~/dev/cg100/crif1-map.txt, with 46 lines (one per open PR, none skipped).

## Final state

- `cgos/tests/run.sh`: **ALL AT BASELINE** at HEAD, and also after each stack.
- New suites in baseline.txt: normgttest 25, dtabletest 33, leveltest 46, tailtest 25, searchtest 444, homesearchtest 47.
- Suites that went up: ux6test 948 → 971, notestest 52 → 80, cqtest 397 → 398. No suite went down.
- CGOS.g3a: **1,483,416 bytes** (under the 2 MiB cap).
- 80 commits on top of 25fde1e; 53 files, +3786/−383.
- Not in run.sh: formtest is 311/486 on both main and crif1, with the same 3 failures.

## Stack #2 (PR #2)
- PR #2 picked cleanly. 6 ux6test failures were hidden by the baseline numbers. His Working route went through a menu position that has since moved: on our main it is TOOLS 5. I fixed ux6test and leveltest to use `TOOLS 5`. No check was weakened.

## Stack #6 (PR #6)
- Real conflict in cgos/x_formula.c, merged by hand. "Greater than" Normal forms are added beside our Arithmetic/Geometric rows:
  - put_name picks ap_l/gp_l/fname.
  - The G1 status bar and the K_OK pick_side checks are guarded with `line >= 0`.
  - execute() hands the solver a copy of our known values with the greater-than rows flipped to 1−p, while `asked` still comes from the typed values.
- Save state goes to version 4, which carries his gt bits. Versions 3 and 2 still load, and version 2 keeps the AP shift.
- In why_message, when the "Needs ..." list gets cut (it ends in ", ..."), the message falls back to "Check " + the list, so the novice never reads half a list.

## Stack #18 (PR #18)
- Conflict in x_eqx.c. pick_choice now returns bool (his), and keeps our area_rows() call (ours). His terms_row/dt_rows are kept beside our blocks.
- dtabletest scrolls one line differently on our screens: Var/SD needs DOWN DOWN, FORMAT has no DOWN.
- 8 homes3 Discrete frames were re-recorded; I looked at each one first.

## Stack #48 (PRs #4, #8, #32, #34, #42, #48)
- PRs #4, #8, #48 picked cleanly.
- The "Level above Color" frames in ux6 (chi-observed-last-row, chi-dimension, chi-form-again, dist-binom-result) and ux9 (4 chi frames) were re-recorded in f683439 and 2d9325f, each looked at.
- PR #32: leveltest's Working route changed to TOOLS 5.
- PR #42: leveltest/ux6test search binomtest by its own name.

## Stack #86 (PRs #10, #12, #20, #22, #50, #52, #56, #60, #66, #68, #72, #86)
- All picked cleanly except two test fixes:
  - PR #52's "+ off" check expected his List 1 header position; our header is at x 53.
  - PR #86: notestest scrolls one more DOWN to the PMCC Which Test? line.

## Stack #95 (PRs #14, #16, #24, #28, #30, #36, #38, #40, #44, #46, #54, #58, #62, #64, #70, #74, #76, #79, #81, #83, #87, #89, #91, #93, #95)
- This stack carries his search (G3a) work. Our main's search_fill was kept: its multi-word queries, MISS passes, hide[], leads and Casio's own items.
- His Paper 3 rows came in as a new kind, `SC_TOPIC`, listed with the non-SAY screens, with their own scorer `topic_score`. It follows the public tree's plain matcher:
  - A label that starts with q scores 0. A whole key word also scores 0.
  - A 1–2 letter q only matches the start of the label.
  - A q found inside a glued compound key ("binomialnomorethanatmost", "botheach", "pmccscatter") scores 5, i.e. last. This applies from 3 letters up. A key that only starts with q counts as 0 only from 4 letters.
  - These are the rules his "the old commands keep their page" checks depend on.
- catalog.c conflicts:
  - PR #14: his rows were placed after ours.
  - PR #87: key-string merge.
  - PR #93: kept our cot/sec/cosec and Sequence rows and took his comment and the new Hypothesis Test line 2.
  - catalog_data.h was always regenerated with tools/mkcatalog.py.
- Keys added so his checks hold next to our rows:
  - "distribution" on the Normal and Binomial Distribution rows.
  - "independent" on Binomial Expansions (PR #28: INDEPENDENT's Paper 1 route on our tree is that screen).
  - "iqr" on 1-Variable frequency.
- Test adaptations: our main lists many Casio items his tree had no search for (Variance(), Population Variance, Ran#, ChiPD, Q1, Median(), CellMean(), Norm(), Binomial Probability, ...).
  - His checks of the form "an old command stays first/on page 1" were moved to our main's own first-page rows for that query. Every one carries a `# crif1` note at the end of its line.
  - The tuple count of searchtest was checked equal to his after every pick (299 = 299 at the end). No case was removed.
  - PR #74: VARIANCE lists 1-Variable first, then Variance() and Population Variance, then dtable()/cpdf(). The Jun25 Q17(b) check now asks for 1-Variable first with dtable() and cpdf() on the page.
  - PR #76: vangle() has no "scalar" keys on our tree, so SC/SCA/PRODUCT never listed it. SCA now lists only Correlation.
  - PR #93: our Assumptions page goes on to item 7 after the level line. His own cd696b3c reads item 6 only, which fixes it.
  - homesearchtest: TANGENT finds our "Tangent to y=f(x)" row; COT is our "cot()  1÷tan x" row (typed as cot(); the Binomial paste uses our Expansions form keys.
- ux_frames/search-normal.png was re-recorded (looked at).

## What clashed, and what was dropped
- **PR #87, MORE**: our main's solve() has the key word "more" (inequalities: more than, greater, exceeds). It stays first for MORE, and the Binomial row is second.
  - His check "MORE lists Binomial first" became "listed".
  - His "MORE EXE draws the Binomial lines" check now runs on MORETHAN, which lists Binomial first. NOMORETHAN, ATMOST, BATCH(ES) list it first, as he intended.
  - I kept ours because both readings are real Paper 1/3 words, and our row was there first.
- His export's README/build lines with ~/os-2.20.bin were not taken; they never arrived through the picks. Our ~ paths are unchanged.
- Nothing else was dropped. No code of his fix was removed and no check was weakened.

## Looks / novice notes
- Which Test? correlation text wraps as "reject H₀: ρ" / "=0", splitting the hypothesis across lines. This was not fixed here.
- North star: on the MORE clash, a novice reading "no more than 3 in a batch" who types MORE gets solve() on top. Binomial is one DOWN away and its line now says "x out of n". The PR's own words (NOMORETHAN, ATMOST) go straight to it.

## Inbox
~/dev/cg100/inbox-crif1.md was checked before stacks #6, #18, #86, #95 and before finishing. It never existed, so there were no notes to act on.
