# REPORT-stw1: statistics sentences (PG08, PG11, PG13, PG17)

Branch `stw1`, worktree ~/dev/cg100-addins-stw1. Worked alone, about 30 minutes (06:54 to 07:25, 2 Dec).
Commits: 7bb12d2 (the package and its test), 70a616b (Normal data ranges, negative flag, interval heading, 3 more cases), and this report.

## Done
Everything is an extra: it shows only when os_extras is on. With SIM_VANILLA=1 none of the new Tools rows exists (notestest checks this).
- **One new file, `cgos/src/x_statnotes.c` (+ .h).** It holds one table of sentence templates (X-macro `NOTES`, slots %1 to %6).
  - Each screen's function puts its own numbers in the slots.
  - The list is shown in the shared Working viewer (`working_view`, calc.c), with the title in `working_title` and the model or test on the top row.
  - Rows are numbered "1. ...", and headings have no number. ___ marks a blank for the context noun.
  - Long rows wrap with a hanging indent. UP / DOWN / PGUP / PGDOWN scroll, and any other key leaves.
  - There is no new build-list line: CMake and sim/build.sh both take `src/*.c`.
- **PG08 Conditions**, Distribution (Binomial, Normal, Poisson, Geometric):
  - The lists separate what the question gives from what you must assume, and say why each may fail.
  - Binomial: np and np(1-p). "n large, p small, so Po(np)" when n ≥ 50 and p ≤ 0.1. N(np, np(1-p)) with a continuity correction when np > 5 and n(1-p) > 5.
  - Poisson: "mean = variance".
  - Normal: the μ±2σ and μ±3σ ranges, and the μ−3σ<0 flag with P(X<0). P(X=a)=0.
    - With a range tail it also gives Lower and Upper in σ from μ and P(Lower<X<Upper), then the "about 2σ each side, about 95% inside" verdict (a3 Jun22 Q18a).
  - Geometric: mean 1/p and mode 1.
  - Statistics' last data (fn_stat's variables) is checked against the model when there is any:
    - Binomial: np against x̄, np(1-p) against s².
    - Poisson: x̄ against s².
    - Normal: x̄±2s and x̄±3s against min and max, min and max in s from x̄, mean against median, and "x̄−2s<0 but no value is negative: a Normal model gives impossible negative values".
- **PG08 Assumptions** on a test or interval's Results:
  - 1- and 2-sample Z and t, 1- and 2-prop (np and n(1-p) with the >5 verdict), LinearReg t (bivariate Normal, Spearman's if not elliptical, causation), χ² GOF / two-way / model fit (expected ≥5, pool, df), F, ANOVA, Binomial test.
  - "Write 'population', not 'data'".
  - The Level line: "5%: a 5% chance of rejecting H₀ when it is true (in error)". On intervals it is "95% of intervals made this way contain the true value" under "Confidence level".
- **PG17 Comment** on the calculation Results:
  - 1-Variable:
    - Describe: mean / median, s / IQR, skew from the quartiles.
    - Outliers by 1.5×IQR and by 2 sd, with both fences and the values ("30 is an outlier (30>26.0649)").
    - "Check an outlier: remove it if an error, keep it if a real value", then x̄ and s with each outlier left out, then "use the median and IQR".
    - Remove a Value: a typed value gives before / after n, x̄, s, median and IQR, and which way the mean and s move and why.
  - 2-Variable:
    - Compare x and y: "On average ___ (List2) are higher than ___ (List1): mean …", "more varied / more consistent" with s, "Compare s, not the range".
    - Correlation: strength and sign, the trend, "Correlation does not show causation: it may be due to another factor", the small-sample line for n ≤ 30, |r|>1 impossible, interpolate only from min x to max x.
  - Regressions: the same Correlation list, plus "y on x line: predict y from x".
- **PG11 Sampling** in the List Editor's Tools:
  - Simple Random (N, n): the numbered method, and a no-repeat list made with the calculator's RanInt# (through ev_value), up to n = 80.
  - Systematic (N, n): k = N/n (rounded down when it is not whole), a random start, the first terms.
  - Stratified: the stratum sizes are the list under the cursor. n·Nᵢ/N is shown, then rounded by the largest remainders so the sizes add to n.
  - Other Methods: quota, opportunity and cluster, each with one advantage and one disadvantage. Simple random, systematic and stratified have theirs in their own lists.
  - Design: why not a census (destructive test; time and cost), why random (avoids unsuspected sources of bias and allows valid inference), "'reduces bias' alone is not enough", random / unbiased / representative, first n on a list, too small, paired, outlier action. Then the flaws to look for.
- **PG13 Which Test?** on the Hypothesis Test form's Tools:
  - Normal Probability Plot: pick roughly straight or not, then type the K-S p (BACK skips it). This gives the verdict chain and the t or Wilcoxon choice, what would change if p differed, "K-S: H₀ the Normal distribution fits the data", and the random-sample line.
  - Scatter Diagram: pick elliptical, curved, outlier, fan, or x chosen. This gives the pmcc test or Spearman's (association), and the random-sample-of-pairs line.

## How to reach each thing (simulator key names; the real keys are the same)
- **Conditions:** Distribution, then pick Binomial (OK), then type the values (DOWN DOWN DOWN 7 EXE 0 DOT 6 5 EXE), then TOOLS 2.
  - For Normal it is TOOLS 4, after Input Descriptions and the two Formula Solver rows.
  - On Results: NEXTTAB, then TOOLS, then the last row.
- **Assumptions:** Statistics, then NEXTTAB PGUP PGUP OK 3 (Hypothesis Test) or OK 4 (Confidence Interval).
  - Pick the test (PGUP PGUP DOWN OK 1 3 = 1-Prop Z) and fill it in.
  - Then NEXTTAB, TOOLS, and the last row ("Assumptions").
- **Which Test?:** on the Hypothesis Test form, TOOLS 2. Then:
  - 1 (NPP), then 1 or 2, then the K-S p and EXE.
  - Or 2 (Scatter), then 1 to 5.
- **Comment:** Statistics, then NEXTTAB PGUP PGUP OK 1 (Calculate Summary Stats). DOWN OK 2 picks 2-Variable, OK 3 LinearReg. Then NEXTTAB, then TOOLS.
  - 1-Variable and 2-Variable: TOOLS 1 opens "Tools > Comment", with Describe / Remove a Value, or Compare x and y / Correlation.
  - Regressions: TOOLS 3, after Save Function and Save Residuals.
- **Sampling:** in the List Editor, TOOLS 8. Then:
  - 1 Simple Random: N EXE, n EXE.
  - 2 Systematic.
  - 3 Stratified: type the stratum sizes in the list first.
  - 4 Other Methods.
  - 5 Design.

## Tests
- New `cgos/tests/notestest.py` + `notestest_expected.txt`: **52 of 52**. Baseline line `notestest 52 52`.
  - 38 lists read as text (SIM_TEXTLOG=1: the viewer's WORKQ / WORK rows and its title).
  - Four cases first run Statistics in the same SIM_STORE and then `IDLE`, which saves its data.
  - 7 Tools menus: the row is there with the extras on and absent with SIM_VANILLA=1 (14 checks).
  - Every golden line was checked by hand, against the mark scheme or by working the numbers. Examples:
    - B(7,0.65): 4.55 and 1.5925.
    - Jun22 Q18a: 1.32 to 2.24, 1.96σ, 1.91σ, 0.9469.
    - Φ(−2.5) = 0.00621.
    - 1..7,30: x̄ 7.25, s 9.40744, fences −3.5 / 12.5, x̄±2s −11.5649 / 26.0649. Without 30: 4 and 2.16025.
    - Removing 0 from 0,140..160: 125 → 150, s 61.6441 → 7.90569, IQR 15 → 15.
    - Poisson data: x̄ 2.5, s² 23/11.
    - The 47..56 data: x̄ 50, s 3.62531.
    - Systematic: 8000/100 = 80.
    - Stratified: 25×120/250 = 12 …
- `cgos/tests/run.sh`: **ALL AT BASELINE** (30 suites). The ones near this package: disttest 547/547, stattest 486/488, stattest2 125/150, titletest 40/40, statvartest 84/84.
- Golden suites, counts unchanged:
  - tooltest 340/340, castest 3000/3000, inttest 84/84, trigtest 62/62, ineqtest 33/33, simulttest 12/12, odetest 35/35, pftest 12/12, sertest 12/12, bintest 9/9, rformtest 8/8.
  - formtest 312/486 (run alone) and fbtest 31/130 are the base commit's counts (as in REPORT-st3).
- costtest:
  - New sequences `stat-notes` (List Editor Tools, Sampling > Design, scrolling) and `dist-notes` (Distribution Tools, Conditions, scrolling).
  - The last full run gave **0 slower**.
  - One earlier full run flagged gt-zoom key 11, a Graph&Table key this branch does not touch: 20.9M against 17.4M, with the same evals and pixels. Three single reruns and the next full run were within the limit, and the base commit's simulator gave 0 slower too. It is instruction-count noise.
- Screenshots: I looked at every list, top and bottom (contact sheets of all 35 at the time). No text is cut; every long row wraps inside the screen.

## CGOS.g3a
- Before (f68e055, built here): **1,159,372 B**.
- After: **1,184,948 B** (+25,576, mostly the sentence text). `./build.sh cgos`: no " error".

## Mark-scheme lines each list reproduces, and what it cannot
- **PG08**
  - a3 SQP Q12b [4]: assumption 1 (P(ill) remains constant: row 4, "P(___) stays 0.65 from trial to trial") and assumption 2 (independent from year to year: row 3).
    - Row 2 ("___ or not ___") is the scheme's assumption 3 (only two states).
    - Rows 5-6 give the reason validity may fail. The in-context validity verdict ("not fully valid, as age has an impact on the immune system") is the student's.
  - a3 Nov21 Q17a [2]: "independent of him winning another game" and "remains constant at 0.6 from game to game": rows 3 and 4, with 0.6 put in.
  - a3 Jun22 Q18a [3]: every number in the scheme (1.32 and 2.24; −1.96 and 1.91 shown as "1.96σ below / 1.91σ above"; 0.9469), "continuous", and "95% within 2σ so Normal may be suitable".
  - y422 jun19 Q2a [2] and y432 SAM Q4(i) [2]: "___ occur randomly, independently and at a uniform average rate". The context noun is the blank; the scheme takes off 1 mark for no context.
  - y432 Jun25 Q5a(ii): not read.
- **PG11**
  - a3 Nov21 Q12 [3]: all three: number 1 to 8000; 8000/100 = 80; random start from 1 to 80, then every 80th.
  - a3 Nov20 Q15b [3]: all three: number 1 to 4735; random integers on a calculator; ignore repeats until 25 different numbers, then select.
  - y432 SAM Q2(iii) [1]: "testing destroys the ___, none left to sell" and "would take too long".
  - y432 SAM Q2(iv): "avoids unsuspected sources of bias, allows valid inference".
  - y432 Jun23 Q2c [2]: "random, unbiased and representative of the population".
  - y422 jun19 Q8b [3]: "no indication the sample is random", "may not represent", "may not be independent (the same teaching)", "sample size too small".
    - The scheme's "paired test would be better" appears only as the general Paired row.
- **PG13**
  - y422 jun19 Q8a [3]: Wilcoxon; "a t test needs the population to be Normal"; NPP not roughly straight and p low; both suggest the data do not come from a Normal distribution.
  - y422 jun24 Q7b [3]: roughly straight; p not low; "Both suggest the data may be from a Normal distribution" (the scheme's own words).
    - 7(c)'s "H₀: the Normal distribution fits the data" is in every NPP list.
  - y422 sam Q7(i) [3]: K-S p not low, so may be Normal; "sample small, population variance unknown"; t test.
  - y422 sam Q6(i) [2]: not elliptical; no linear relationship; a pmcc test is not valid.
  - y432 Nov20 Q5a [2]: "does not appear to be elliptical, due to the outlier".
  - y432 Jun25 Q6a [1]: "not random on random" (x chosen).
  - Never offered: "the data are Normal / bivariate Normal". The student judges the picture.
- **PG17**
  - a3 Jun22 Q18d [2]: "on average … higher" and "more varied / more consistent" with s, and "Compare s, not the range" (the scheme refuses range).
    - The word "taller" is the student's.
  - a3 SQP Q10e [2]: "correlation does not show causation: it may be due to another factor", and "only a small sample of n: hard to reach a conclusion".
  - a3 Nov21 Q13a(ii) [2]: mean ± 2 sd with both bounds, and the value named as the outlier.
  - a3 Nov21 Q13b: "Check an outlier: remove it if an error…", with the before / after numbers. The reason in context ("every car has a mass") is the student's.
  - a3 Jun19 Q16c [2]: "a 10% chance of rejecting H₀ when it is true (in error)". This is in the test's Assumptions list (Level 0.1), not in Comment.
  - y422 nov21 Q10c and y422 sam Q11(ii), the simulation comments: **not done**. There is no Spreadsheet > Simulate to hang them on.

## NOT VERIFIED
- Nothing was run on the calculator or the emulator (the brief keeps me off the calculator). The build succeeds, but no screen of this package has been seen on real hardware.
- "Close" thresholds are my choice, not the schemes': means within 15%, variances within 25%. The schemes leave it to judgment.
- Distribution reads Statistics' last data from fn_stat's variables. After a restart it gets them by asking the evaluator for "n (Statistics)", which makes fn_stat.c read CG100P.VAR. This is checked in the simulator with SIM_STORE only.
- On the calculator RanInt# starts from another seed, so the list differs from the golden file. In the simulator the seed is fixed, so the list repeats.
- The headings are plain rows in the same small font as the sentences. They are not coloured.
- Comment is on the Results reached by Calculate Summary Stats. It is not on the Results reached from a graph (Graph > NEXTTAB > Select Type, the O_GRESULT path).

## Lines added to files outside the package
- `cgos/src/stat.c`:
  - `#include "x_statnotes.h"`.
  - List Editor Tools: `top[8]` / `t6[7]` gain "Sampling", counted only with os_extras (`7 + os_extras`, `6 + os_extras`). Then `else if(r == 6) r = 7;` and `if(r == 7) sn_sampling(lcol, draw_list);`.
  - `out_tools` O_CALC: an `if(os_extras)` block (Save Function, Save Residuals in List and Comment, or Comment alone), calling `sn_comment`.
  - Form Tools: `t[2]` with "Which Test?", shown when `os_extras && stype == ST_TEST`, calling `sn_which_test(draw_form)`.
- `cgos/src/stattests.c`:
  - `#include "x_statnotes.h"`.
  - `st_result_tools`: `it[4]` and `ia`. With extras an "Assumptions" row, then `sn_test_assumptions(&(sn_test_t){ run_kind, p0, ex[0], num[0], ex[1], num[1], mu0, sigma[0], tlevel, clevel, pooled })`.
- `cgos/src/dist.c`:
  - `#include "x_statnotes.h"`.
  - `results_tools`: the arrays lt[3] / vt[4] with "Conditions" last, plus `ce` and the call.
  - `key_setup` Tools: tl[4], with "Conditions" after the rows that were there. `ic` is checked before the old `r == 1` / `r == 2` lines, so for a non-Normal model row 1 cannot reach the Formula Solver.
- Tests:
  - `baseline.txt`: `notestest 52 52`.
  - `costtest.py`: 2 SEQ lines.
  - `costtest_baseline.txt`: 21 lines appended.
  - `tests/README.md`: a "STW1" section appended.

## Left
- PG17: the simulation comments (more trials, why a mean varies less, why near 0.5), "a new sample may differ", "shows a change, not its size", and why frequency density. These need a home: Spreadsheet > Simulate, or Normal > Sample Mean.
- PG13: Draw Graph (Scatter / NPP) > Tools > Interpret Plot, the brief's second home for these lines; and a K-S p computed from the list, not typed.
- PG11: Hypothesis Test > Tools > Design Notes (the same Design list, from the test form).
- PG08: Distribution > Model Check with the observed data typed in, not only Statistics' last data.
- Comment on the O_GRESULT Results; Remove a Value for 2-Variable lists.
