# REPORT v101merge: the 1.0.1 branches merged into one

Branch **v101merge** in ~/dev/cg100-addins-v101merge, from main `1de8755c` (which already has v101fix). Part of the
1.0.1 hotfix. Nothing was flashed, copied to a calculator, pushed, published or released; GitHub, Discord and the Pi
were not touched. The merged branches were only merged, never changed.

**Inbox:** ~/dev/cg100/inbox-v101merge.md did not exist at the start, before each merge, before the suite runs or at the
end, so no notes were acted on.

**Other repos: none changed, no v101merge branch anywhere else.** Read or run only: the toolchain
(~/dev/cg100/toolchain-v1hw), the giac core (~/dev/khicas-cg100-v1giac), cgemu and its flash (~/dev/cg100/v1giac,
~/dev/cg100/v101fix), the 1.0.0 loader (~/dev/cu-loader-v1release). Two detached worktrees of this repo (main and
v101work, in /tmp) were used to build their sims for frame comparisons and removed after.

## Result

- `cd cgos && tests/run.sh` (with go on PATH, after the calculator, giac, hwbig and codemap-test builds): **ALL AT
  BASELINE, 120 suites** (19 Dec 01:36). New: **v101mergetest 453 of 453**. Raised: **v101settest 88 -> 96**. Every
  merged suite is in baseline.txt: v101worktest 543, v101phototest 190, v101indextest 549, v101tlbtest 42 (and
  v1dbtest 269, v1giactest 52, as the branches raised them); no number was lowered.
- Calculator build `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos`: **0 errors**, CGOS.g3a
  1,947,196 B (under 2 MiB). (Since v101tlb, build.sh uses toolchain-v1hw by itself; the PATH prefix is harmless.)
- `tools/build-giac.sh`: **0 errors**, CGOS-giac.g3a 5,035,112 B. Static RAM with all four branches' additions
  together: .bss 489,328 + .data 6,880 + .gint.bss 560 = 496,768 B, **6,016 B below 0x7AC00**; it starts from flash in
  cgemu (v1giactest 52/52, v101settest/v101boottest giac cases).
- Also built for the suites: hwbig (v1hwtest 69/69) and `tools/build-codemap-test.sh` (CGOS-cmtest.g3a, v101tlbtest).

## The merges (in the brief's order)

| # | branch | conflicts | how resolved |
|---|---|---|---|
| 1 | v101work (b7a8c6b1) | baseline.txt; opt1_screens.txt; v1giac_ref/solve-x4-10x2p1.png | baseline: every suite line of both sides, the higher number; the two generated files regenerated (below) |
| 2 | v101photo (c30b4f91) | baseline.txt | both sides' lines. v1db_ref frames and cases.json merged by git without conflict (v101fix's strip moves were on other frames); v1dbtest 269/269 |
| 3 | v101index (463eff93) | settings.c (includes); baseline.txt; opt1_screens.txt | settings.c: both includes (oshook.h from v101fix, cas.h from v101index); baseline as above; opt1 regenerated |
| 4 | v101tlb (8b6f1972) | baseline.txt | both sides' lines (v101tlb had already merged main with v101fix) |

chain.log showed no other v101* branch as UNMERGED by the time v101tlb was merged (only v101work, v101photo,
v101index: scrub guard; v101tlb: check failed). The branches are untouched (their heads are as above).

**Why the chain refused v101tlb (19 Dec 01:02):** not the code. Its check ran v101tlbtest without
`cgos/CGOS-cmtest.g3a` (built by `tools/build-codemap-test.sh`), so the 16 emulator cases said "not ready" (30 of
46: the not-ready path counts differently); v1hwtest 65/69 there is the hwbig build missing (memory: puttest/v1hw
suites need their builds). With those built here, v101tlbtest is 42/42 and v1hwtest 69/69. The chain's check needs
`tools/build-codemap-test.sh` added to its build steps.

## Generated references: regenerated from the merged code, every change explained

Each was made with the suite's own update path on the merged tree, then compared with main and with the branch that
last recorded it.

| file | update path | differs from main at | explained by |
|---|---|---|---|
| opt1_screens.txt | `opt1test.py --update` | **theme** keys 3 and 6 | **v101index**: System > CG100+ has one more row (Answer Form), so its scrollbar thumb is shorter. Frames from main's sim and the merged sim: 18 px at x 381-383, y 124-130 (the thumb only) |
| | | **nov:nov1/q6#0** key 46 (its last) | **v101work**: the Show That Working says "Power law: log(x²)=log(x+8)+log(4)", "Addition law:" instead of "Power and add laws:" (the same hash change v101work recorded). Against v101work's own sim: 122 px, x 380-383 (v101fix's list strip) |
| | | (every other sequence: the same hashes as main) | |
| v1giac_ref/solve-x4-10x2p1.png | `v1giactest.py --record` (cgemu, giac build) | y 116-156: "TOOLS: Working" under the roots | **v101work** (x⁴−10x²+1 answered by CG100+'s own Working, giac not asked). Against v101work's frame: 334 px at x 386-389 only, **v101fix**'s Calculate scrollbar outline (the same column v101tlb's report names) |
| v1giac_ref/solve-x4-4x3.png (new in v101work) | the same | (new) | **v101work**'s case; against v101work's frame: the same 334 px at x 386-389 (**v101fix**) |
| v101index_ref/ (16 frames: setting-row, setting-popup, setting-index, route-index/standard, search-open, the six sq-index-*, calc-tower-*, calc-sqrt-*) | `v101indextest.py --update` | n/a (new in v101index) | **v101fix**'s list width rule: `tests/v101stripcheck.py` over every re-recorded PNG: **19 frames moved, 19 only in the strips, 0 outside** (these 16 and the 3 below). The text file v101indextest_expected.txt did not change |
| v101set_ref/giac-digits, giac-row50, giac-digits-lit | `v101settest.py --record` (cgemu) | 6 / 12 / 6 px at x 381-383, y 115-119 | **v101index**: the giac build's System > CG100+ page has the Answer Form row, so the page's scrollbar thumb is shorter (behind the pop-up) |

No frame or hash changed that one of the merged reports does not name, so nothing was left as a regression.

## Interactions checked by hand (and now in v101mergetest)

1. **v101fix's list-width rule vs the others' screens.**
   - v101photo's details screen: its v1db_ref frames (photo and weight) come from Casio's OS in cgemu; v1dbtest 269/269
     and v101phototest 190/190 on the merged code, and v101listtest 45/45 over every list.
   - v101index's settings row and answers: the 16 v101index frames differ from their branch's only in the strips
     (stripcheck above); v101listtest's System > CG100+ cases pass with the extra row.
   - v101work's Show Working: the Working viewer's strip moved as v101fix's rule says (nov1/q6 frame above, 122 px in
     x 380-383); v101worktest 543/543 (the text of every row).
2. **Answer Form's row in the new Settings layout.** System > CG100+ scrolled to its end: Input, Lowercase Letters,
   Maths, **Answer Form** (value "Standard ›" at x 272, clear of the label), Unlimited Integers, Error Reasons, Exact
   ln and e (shot 09). **Found and fixed:** v101settest (v101fix) walks the page's rows by DOWN counts and did not
   know the new row, so its "Unlimited Integers" cases landed on Answer Form (OK opens the pop-up, nothing changes: 4
   sim failures). Answer Form ('OK 2': the pop-up, then Index) is now in its ROWS: each row's cases land on their own
   row again, and Answer Form gets the same checks as the others (its key writes no file, the pause writes
   CG100P.CFG once, kept after the pause / after leaving / after SHIFT AC; in cgemu, normal and giac builds: redrawn
   within 100 ms, no busy spinner, status bar clean after the pause save). 88 -> 96 checks, all pass, so v101fix's
   save-later rule covers v101index's row.
3. **HOME's Question cell (v101fix) in the others' frames.** No frame recorded by v101work, v101photo or v101index
   shows HOME (stripcheck found nothing outside the strips, and the cell is far from them); v101tlb merged main
   before recording. The sim's HOME is pixel-identical to main's (Light and Dark).
4. **Index form on v101work's new Working lines.** `sim --index` (v101index's two-pass check) over all 212 equations
   of v101worktest_cases.txt in both builds: 0 rows differ, 0 rows taller in Index, 15 rows rewritten and proved
   equal by the sim, 9 rows the sim cannot read back because of their labels ("Then U+6U⁻¹−5=0",
   "x⁻¹=1, so x=1", "Same log both sides, so x(x−2)⁻¹=3"): v101mergetest splits them at the labels and SymPy finds
   every part equal (and rejects a deliberately wrong pair). Sayer's equation from HOME with Index: {4}, the same
   nine rows, "Subtraction law: log₅((3x−2)²x⁻¹)=2" and "Undo the log: (3x−2)²x⁻¹=5²" (shot 08).
   *Observation, not changed:* with Index on, the next row still says "Clear the fraction: (3x−2)²=25x" although the
   row above shows x⁻¹, not a fraction. The maths is right and Index is opt-in. Rewording it (e.g. "Multiply by x")
   is a v101work/v101index wording question for Sayer.

## New test: v101mergetest (453 checks, in baseline.txt, so run.sh runs it)

1. Index form on v101work's Working: each of the 212 equations (Radian and Degree as the cases file lists them), in
   the normal build and sim-giac (424 checks): every row the same, proved equal, or SymPy-equal part by part; none
   taller; an equation that errs must be one with a letter parameter or typed bars (Math ERROR on main, as
   v101worktest records).
2. Sayer's equation typed from HOME with Answer Form Index: {4} and TOOLS: Working; the nine rows in order; the two
   log-law rows with x⁻¹ and no fraction bar; no sign change search; Standard still has its fraction bar (5).
3. System > CG100+: Answer Form first under Maths, then the other three; its value clear of its label (2).
4. baseline.txt holds every merged suite at its branch's count or more, v1osapptest gone; each branch's code is in
   the tree (cas_eqw.c, inflate.c, SI_ANSFORM, lib/codemap without lib/tlb, list_end/HOOK_RESTART/settings_flush) (22).

## Daily screens (top polish bar): docs/shots/v101merge/

The merged calculator build in cgemu (Casio's OS 02.20, the 1.0.0 loader, 15 MB storage), CG100+'s own screens only:

| file | what | checked |
|---|---|---|
| 00-welcome-tour-cgemu.png | first start on empty storage: the tour's first page | v101fix's text ("Casio's calculator, plus tools for") |
| 01-startup-home-cgemu.png | HOME after the tour is skipped | **0 px** from docs/shots/v101tlb/01-startup-home.png (main + v101tlb) |
| 02-power-off-260ms-cgemu.png, 03-power-off-620ms-cgemu.png, 04-power-off-800ms-cgemu.png | SHIFT AC: the power-off effect | **0 px** from v101tlb's 03-power-off-1/2/3 at the same times |
| 05-on-again-home-cgemu.png | ON after the off: HOME | 0 px from v101tlb's 04-on-again-home.png |
| 06-home-sim.png, 07-home-dark-sim.png | HOME in the sim, Light and Dark | **0 px** from main's sim |
| 08-sayer-working-index-sim.png | Show Working of Sayer's equation with Answer Form Index | interaction 4 |
| 09-system-cg100plus-maths-sim.png | System > CG100+ scrolled to Maths: the Answer Form row | interaction 2 |

None of the merged branches changes the daily screens beyond what v101fix (main) and v101tlb already previewed.

## Device checks

Four "v101merge:" lines in ~/dev/cg100/DEVICE-TODO.md: the merged normal build's start / power-off / ON / Exit; the
merged giac build from flash with all branches' static RAM together (photo, Working); Answer Form's toggle with no
spinner and kept across an off; the Index Working rows' look on the real screen.

## Rules (trial) note

Nothing here argues against the rules. The one wording question (Clear the fraction under Index) is noted above.
