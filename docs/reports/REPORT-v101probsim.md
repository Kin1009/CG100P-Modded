# REPORT v101probsim: Prob Sim (1.0.3)

Branch `v101probsim` (worktree ~/dev/cg100-addins-v101probsim), from main 6310184f. Main did not move during the job, so nothing was merged in.

HOME's Prob Sim (badge H, SIN) opened the "Not built yet" page. It is now CG100+'s own app, matched to OS 02.20 screen by screen. All six activities work: Coin Toss, Dice Roll, Spinner, Marble Grab, Card Draw and Random Numbers. So do Setup, the result table and bar chart, the Table and Graph views, Trace, Bias, Store in List Memory, Settings and saving. Every count is the one the OS gives, because CG100+ now runs Casio's own random generator.

Not built yet: the animations, and the table redrawing while a run is going (Refresh Freq). They are in ~/dev/cg100/brief-v101probsim2.md, and "v101probsim2 high" is now the first line of ~/dev/cg100/chain-queue.txt. With Settings > Animation On (the OS default), the result appears at once, as it does with Animation Off. Nothing half-drawn can be reached from HOME.

## What was built

| Item | What changed | How it was checked |
|---|---|---|
| Casio's random generator | It was unknown. It was found in the OS with cgemu traces (casio-cg50 branch v101probsim, `emu_go/probsim_probe_test.go`) and is now in new `cgos/src/probsim_rng.c`. The state is a decimal u kept to 15 significant digits. Each step does x = floor(r15(u x 4294967295)), then xorshift32 (13, 17, 5), then u = r15(x / 4294967295). Ran# is u cut to 10 decimals. A seed s sets u = s x 10^-5 and takes two steps. Prob Sim seeds only when Random Seed is entered, so the sequence carries on across Execute, Again and the activities. An integer draw is Int(Ran# x n). A biased draw is the first running total above Ran# x the total. | The OS's own Dice Roll from a reset (seed 1, 20 rolls: 1 3 1 5 3 6 3 1 4 1 5 5 5 3 1 2 5 4 5 1). Every result frame in the suite is at 0 px, values included, with other seeds and Bias too. |
| The Probability tab and Setup | New `cgos/src/probsim.c`. It has the list with the OS's pictures (`assets/ps_icons.png`), the status bar and tabs (`ps_status.png`, `ps_tabs.png`) and each activity's Setup lines. Number panels show their range ("[1~999]:"). Choices of up to 3 use the compact panel; 4 or more use Casio's left-titled list. For the list, popup.c gained `popup_fit`: a frame fitted to its rows, with no dotted rule under the last one. | 45 scrape frames and the emulator's frames for the l, s, n, c and u groups. |
| Setup's checks (measured) | Out of range gives "Out of Domain" and keeps the panel. Range Start above End gives "Out of Domain"; Start = End is allowed. With Repeat Off, a range smaller than # of RanNums gives "Out of Domain" when Start or End is typed and over the # of RanNums list. Choosing Repeat Off then gives "Invalid Setting" and Repeat stays On. | Emulator frames rv_end4, rv_end4_exe, rv_start50, rv_end1, rv_repoff, rv_repoff_exe, rv_nums6, rv_nums6_exe. |
| Result | "[OK]: Toss Again" (and Roll, Spin, Grab, Draw, Try). The table of the last five trials uses the OS's 12 px cells: 1 coin counts its ○s cumulatively; 2 or 3 coins count each toss; dice show the Sum; the card shows its rank and suit; Random Numbers has six columns. The chart has up to 6 bars, pink arrows when there are more, and the replacement mark. OK means Again; UP and DOWN move through the table, LEFT and RIGHT through the chart. BACK asks "Simulation data is cleared. Continue?". | Emulator frames r*, t_*, rt_*, u_*. Seeded count sums (below). |
| Cards (measured) | A 52-card pack runs hearts, clubs, spades, diamonds, each A to K. A 32-card pack holds A and 7 to K in each suit. The letters A to E, J and K sit one column left of the digits' rule; Q does not. | ro_card, ro_card40, ro_card40_exe (cgemu), sums "cards off". |
| Replacement Off (measured) | Draws leave the bag or the deck. When it is empty, the run stops with "No More Marbles" or "No More Cards". Behind the message is the result and this run's count in a 39 x 23 box at (270,27)-(308,49). Again then shows only the message. Before this change the bag silently refilled, and that gave different results from the OS. | ro_marb, ro_marb_exe, ro_marb_ok, ro_card40, ro_card40_exe; sums. |
| 9999 trials (measured) | A run is at most 999, but Again keeps adding up to 9999 in all. Past that comes "Too Many Trials / Max: 9999". Before this change CG100+ stopped at 999 in all. | cgemu: 999 x 11 Agains; sum "9999" (all 9999 rolls equal the model's and the message appears). |
| Table and Graph views, Trace, Maximum Scale | TOOLS > Results Display switches between Graph + Table, Table (a column per coin or die) and Graph (up to 13 bars). Graph's Trace shows "Freq: n" and "Prob: p" with the pink marker on the bar. Settings > Maximum Scale puts the tallest bar's count by the axis top (not while tracing). | tv_*, gv_*, ms_* frames (cgemu). |
| Bias | Coin, dice and spinner have weights and probabilities; marbles have counts. Values are typed with the OS's cursor and LEFT/RIGHT/UP/DOWN wrap. Editing a probability shares out the rest as the OS does (6 cases measured). Weights run 0-999; all zero gives "Out of Domain". TOOLS has Edit and Initialize. | b_* frames (40), b_*_r results. |
| Store in List Memory | One List line per column ("Rolls:List1", ...) and Execute. The card version has its two info lines. OK opens "Select List No." (List[1~26]). The lists get the OS's SUB names (Rolls, Die 1, Sum, Cumul/Total Heads, Section, Marble A-E, Value, Suit, Result n). A list holds 999 values, so past that the last 999 trials are stored, as the OS does: after 1998 trials List 1 runs 1000-1998. | st_* frames; ls_* frames show the lists in Statistics' List Editor; st_1998 (cgemu). |
| Saving | CG100P.VAR app record 15 (`VA_APP_PROBSIM`, vars.h) holds the setups, Bias, the generator's state, the results, the deck and bag, and where you were. A damaged record is dropped whole. | Sum "saved": 20 rolls of 2 dice with seed 42, HOME, the simulator off (SIM_STORE), restart. Prob Sim opens on the same Result (the same screen) and Again carries on with the model's next 20. |
| Extras (non-vanilla) | None added. Prob Sim's own "Prob:" is already the relative frequency, and an exact-probability line would crowd the OS's screen for little gain (NORTH-STAR: less is better). brief-v101probsim2 leaves it as an option. | - |

Other changes outside the new files:
- `apps.c`: the probsim_run stub is gone.
- `popup.c`, `os.h`: `popup_fit`. It is 0 by default, so other apps are unchanged (every suite at baseline).
- `vars.h`: VA_APP_PROBSIM = 15.
- `sim/sim.c`: `sim_ps_log()`, which prints a "PS act v ..." line for each trial under SIM_TEXTLOG.
- `tools/mkpacked.py`, `assets/fxconv-metadata.txt`, `src/packed_assets.c`: the three ps_*.png images are packed. Their fingerprints were added to `tests/opt1_packed.txt`, which took opt1test from 393 to 396 checks; the other lines are unchanged.
- `tests/v101apptest.py`: Prob Sim is no longer checked as a stub. Its page checks look for the app itself, and BACK stays on its list, as measured on the OS. It still has 87 checks.

## Tests

- New suite **v101probsimtest**, in baseline.txt at 289 of 294. Where it can, it compares every pixel in RGB565, with the lists' right strip masked (V101FIX) and Casio's blinking text cursor masked in the 18 typing frames. It covers:
  - 45 scrape frames ("Prob Sim/"). The scraped calculator had made one 1-coin toss before wf1/result2, ok2 and dice/result2, so the test makes it first too.
  - 229 emulator frames in `cgos/tests/v101probsim_ref/` (cgemu --os, OS 02.20; emulator keys in keys.json, the sim's where they differ in sim_keys.json).
  - 20 sums. Seeded counts are checked against the generator modelled in Python, for every activity: seeds 1, 4242, 99999, 77, 12, 5, 31 and 8; Bias; Replacement Off; Repeat Off; Start = End; Again; the next activity after a clear; 9999 in all; and saving across an off.
- The 5 not at 0 px are the scrape's mid-animation frames (survey/tab2, wf1/result, wf1/ok, wf1/dice/setup, wf1/dice/result). The scraped calculator had Animation On; they are for v101probsim2.
- `tests/run.sh` is ALL AT BASELINE on the final code (20 Dec, 09:11). The first full run left six suites below baseline only because CGOS-giac.g3a, CGOS-cmtest.g3a and HwBig were missing from this worktree. They were built (`tools/build-giac.sh`, `tools/build-codemap-test.sh`, `CG_ROM_MIB=8 CG_TOOLCHAIN=~/dev/cg100/toolchain-v1hw ./build.sh hwbig`) and rebuilt from the final code before the last run.
- Calculator builds: `./build.sh cgos` finishes with 0 errors and no warnings in probsim*.c; CGOS.g3a is 2,023,044 B. `tools/build-giac.sh` also finishes with 0 errors; CGOS-giac.g3a is 5,110,944 B.

## Shots (docs/shots/v101probsim/)

01-list, 02-setup-dice, 03-result-dice, 04-result-coin, 05-result-card, 06-result-random, 07-result-tools, 08-table-view, 09-graph-view, 10-graph-trace, 11-bias, 12-bias-result, 13-store, 14-clear, 15-settings, 16-no-more-marbles, 17-maximum-scale (CG100+'s own mode, from the simulator). Power-off, startup and HOME are unchanged by this job.

## Real calculator (~/dev/cg100/DEVICE-TODO.md, 5 lines "v101probsim: ...")

- Seed 1 dice on the calculator against Casio's own Prob Sim.
- The speed of 999 trials of 3 dice.
- No More Marbles, and the Result kept after an off.
- Store lists in Statistics.
- 9999 trials: Too Many Trials, Store's last 999, and saving 30 KB.

## Notes

- Inbox (~/dev/cg100/inbox-v101probsim.md): there were no notes at any check (06:44, 06:57, 07:25, 07:57 and before finishing).
- Other repos:
  - casio-emu fork (casio-cg100), branch **v101probsim**, worktree ~/dev/cg100/casio-emu/casio-cg50-v101probsim: `emu_go/probsim_probe_test.go`, the probe that found the generator (investigation only), committed there.
  - Nothing was pushed.
- `chain-queue.txt` still has "v101probsim high" (this job) on line 4; I left it for the chain's own bookkeeping.
- Calculate's Ran# (fn_prob.c) still has its own generator. On the OS, Ran# and Prob Sim share one. brief-v101probsim2 item 5 asks for this only if every suite stays at baseline.
