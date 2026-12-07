# imp1: the public repo's contributor commits since our last export

Branch `imp1` (worktree ~/dev/cg100-addins-imp1), from main 528dd03. Public main (PointOfPressure/cg100-plus,
clone ~/dev/cg100-plus-public, read only) was imported from our last export 762b7ab up to its head **a05bcf2**
(a05bcf272114eb87ebe6c9897f34dca0e5a681c9, written to ~/dev/cg100/imp1-public-head.txt). Nothing was pushed or merged; GitHub was not touched.

## What came in
`git rev-list --reverse --no-merges 762b7ab..a05bcf2 -- cgos lib` lists **18** commits, not the 17 the brief
expected: 17 by Criftal (AQA 7357/3 stats: search rows, forms, Which Test?, Binomial Test boundary probabilities,
Discrete (Table) with two letters) and 1 by bash-zip (a05bcf2, the sim shim's file_read_part/file_write_part).
Each was cherry-picked with `-x`, oldest first, author kept. All 18 applied cleanly. catalog_data.h regenerated with
tools/mkcatalog.py: no change.

- e177afd Criftal: Search: the addition rule and "neither" (AQA 7357/3 Nov21 Q14)
- 5b0da29 Criftal: Discrete (Table) with two letters: 16c+k=1 and P(X>=3)=c+k, not Math ERROR
- b07f828 Criftal: Search: STANDARD lists Normal above the sums row (AQA 7357/3 Jun22 Q11)
- 113b7b3 Criftal: Search: MEAN, VARIANCE find the Binomial row; Conditions gives p = 1 - variance/mean (AQA 7357/3 Nov21 Q11)
- e8bb101 Criftal: Search: DISCRETE finds Distribution > Discrete (Table) (AQA 7357/3 Nov21 Q16, Jun23 Q15(b))
- ce8a62e Criftal: Search: the same-type row says a coin put back gives P(both A) = P(A) x P(A) (AQA 7357/3 Jun23 Q13)
- 0d9846f Criftal: Comment: one outlier by a rule says "the only outlier" (AQA 7357/3 Nov21 Q13(a)(ii))
- f4dd03f Criftal: Search: a second Normal row names its TOOLS items, P(X=a) = 0 and P(X≠a) = 1 (AQA 7357/3 Nov21 Q18(a)(i), Jun19 Q17(b)(i), Jun23 Q14(a))
- 10fd556 Criftal: Normal Find x, P, μ or σ: μ and σ unknown writes 346 - μ = 1.96σ in the Working (AQA 7357/3 Nov21 Q18(b)(i))
- b193952 Criftal: Which Test? says what the significance level means, with no data; LEVEL's row names it (AQA 7357/3 Jun19 Q16(c))
- 0852df6 Criftal: Search: EXACTLY, FEWERTHAN, BOXES find the Binomial row (AQA 7357/3 Nov20 Q18(a))
- 3444a83 Criftal: Search: the Compare row names the median and IQR (Q3-Q1); TENDENCY finds it (AQA 7357/3 Nov20 Q12(a))
- f36b6a8 Criftal: Search: picks not put back get their own row (P(all A) = a÷n × (a-1)÷(n-1) × ...); CHOSEN, WITHOUT find it (AQA 7357/3 Nov20 Q13(c))
- 01436a6 Criftal: Binomial Test: the critical region comes with its boundary probabilities, P(X≤11)=0.02947524 and P(X≤12)=0.05677068, in place of Sig (AQA 7357/3 Nov20 Q18(b)(i))
- 1244c1d Criftal: Normal Find forms: the "greater than" side also says "exceeds" (status bar, list, Input Descriptions) (AQA 7357/3 Nov20 Q17(b))
- d6c3eed Criftal: Search on the real OS: VARIA lists the frequencies row again; NORMAL, DISTRIBUTI, CEN cases in the real Catalog order
- c7541e5 Criftal: Search: NORMALLY lists the =, not= Normal TOOLS row second (Nov20 Q17(a)(i))
- 2172511 bash: sim: declare file_read_part and file_write_part in the shim (#131)

Then one fix commit of mine: `imp1: Criftal's Dec 7 checks on the real OS font; two frames re-recorded`.

## The four suites below baseline: one cause
Criftal wrote these on the public crif1 export (da45ee5 = our 0686f46 apart from two OS-image paths), and public main
merged them on top of the ez1/ez2 syncs. I replayed the 18 picks on our crif1 (0686f46), ez1 (8cecee9), ez2 (1ad19ee)
and theme1 (2349437) merges: **the same four suites fail by the same counts on every one**, including crif1, the tree
he wrote on. So none of it is his change meeting ours (crif1, ez1, ez2, theme1, examlock are all innocent).

The cause is the font. His commit messages measure widths "with the stand-in font" (9858d72: "267 px with the
stand-in font"): his environment has no real OS 02.20 image, so lines he sees on one row wrap on the real font, which
our sim reads from os-2.20.bin and the calculator draws. Wraps push lines down, and his frames could not be recorded
on the real font at all.

| Suite | Failure | Cause | Fix |
|---|---|---|---|
| notestest (89/91) | wt-level-jun19q16c-drawn, wt-level-blank-after-run (9858d72) | "__%: a __% chance of rejecting H₀ when it is" wraps after "H₀" on the real font (his: after "when it is"). The line is drawn whole on the page's first screen either way. | A tuple check also matches the screen's rows with a wrapped row (drawn at x 20, the popup's wrap indent) joined back onto the row above (`unwrapped()`). The wanted strings are his, unchanged. |
| searchtest (683/686) | Nov21 Q11 B1, Nov21 Q11 checked from HOME (3d508d7) | On Conditions, "   So 1-p=variance÷mean, " wraps before "p=1-variance÷mean", and line 8 with 625, 0.36 wraps before "=144". His parser read one row. | Conditions read with `unwrap()` (rows, wrapped rows joined) in place of `bw_flat`. Same strings, same parse. |
| searchtest | Nov21 Q16(b) M1 (ccefd9a) | The Working's last two lines each wrap on the real font, so "then Equation > Simultaneous (c as X, k as Y)" is below the first screen. | The Working is read to its end (one more run with PGDOWN), wrapped rows joined; every string his check wants is still required. |
| uxtest (514/515) | frame search-normal | Deliberate: NORMAL now lists his "=, ≠: Normal TOOLS" row third (bb15eec, 951561d, 881c70b); his tree couldn't re-record a real-font frame. | Re-recorded under SIM_VANILLA=1 SIM_RAD=1, compared side by side with the old frame: the only change is the new row (Inverse Normal and NormCD move down one; Random Number (Normal) goes to the next page). |
| ux6test (970/971) | frame dist-binom-result | Deliberate (48e8ba9): the Binomial Test results give "P(X≥23)=8.9605E-03" and "P(X≥22)=0.03324051" in place of "Sig=8.9605E-03". | Re-recorded and compared: only that change, and the rows below move down one ("Do not reject H0" is now one DOWN away, as his ux6test/leveltest DOWN changes expect). |

No check of his or ours was weakened or removed: the joins only put back together a line the screen split, and the
counts are unchanged (notestest 91, searchtest 686, uxtest 515, ux6test 971). The checks now hold on both fonts, so
his environment keeps passing too.

notestest's timeout: notestest alone takes 2.7 s, and it passed in both full runs here at load average 20, so I couldn't
reproduce the timeout. The likely cause is the per-sim 60 s subprocess limit under heavy load, not this import.

## Final state
- `cgos/tests/run.sh`: **ALL AT BASELINE** (two full runs at HEAD).
- baseline.txt (from his commits, only up): notestest 80 → 91, normgttest 25 → 45, dtabletest 33 → 43,
  leveltest 46 → 56, searchtest 444 → 686. None went down.
- `./build.sh cgos`: 0 errors, CGOS.g3a 1,471,820 bytes.
- Not in run.sh: formtest is 420/486 on both main (528dd03) and imp1.

## Novice notes (north star)
- The real font wraps several new lines mid-thought: "So 1-p=variance÷mean, / p=1-variance÷mean" loses its indent on
  the second row, and on Nov21 Q11's checked numbers that half is below the first screen. In the dtable Working, the
  step that says what to do next ("then Equation > Simultaneous (c as X, k as Y)") needs a DOWN to read. Both are
  readable and have a scrollbar, but writing them as two short lines in the source would keep each part whole on any
  font. I didn't change them, because this job was to import.
- Contributors without the real OS image can't see real wraps or record frames. It might help to tell them, in the
  public README or test notes, that wrapped rows are drawn at x 20, so their checks can join them as `unwrap()` does.

## Inbox
~/dev/cg100/inbox-imp1.md was checked at the start, before fixing, and before finishing. It never existed, so there were
no notes to act on.
