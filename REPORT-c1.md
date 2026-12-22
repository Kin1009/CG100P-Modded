# REPORT-c1: Calculate editing and history (branch c1)

I stopped early, after about 1 h 20 min of the 4 h: the session's usage budget hit 91% (critical). Everything below is committed. The work left is listed at the end.

## Scores (tests/run.sh, all suites)

| suite | before | after |
|---|---|---|
| calctest | 1073 / 1907 | **1236 / 1907** |
| simtest | 261 / 273 | **263 / 273** |
| disttest, gttest2, eqtest, stattest, evaltest | baseline | unchanged (226, 223, 239, 473, 20057) |

My groups in calctest:

| group | before | after |
|---|---|---|
| cursor | 414 / 530 | 439 / 530 |
| type | 289 / 331 | 310 / 331 |
| format-menu | 182 / 325 | 290 / 325 |
| keys | 144 / 147 | 144 / 147 |
| tab0/tools | 2 / 15 | 11 / 15 |

baseline.txt is updated for calctest and simtest.

## CGOS.g3a size

528,628 B before, 529,788 B after (+1,160 B).

## Done, and exact against the frames

- **Dotted rule above row 1 in Tools and Format.** Both popups have a dotted rule above their first row whenever another row is lit. This was the 157-pixel failure on 108 format-menu frames and on the Tools frames. It is drawn from calc.c through the existing `popup_art` hook (`rule_above` and `calc_popup`), so popup.c is untouched.
- **Delete Line? and Delete All?** Calculate now asks its own OK/Cancel question (`calc_ask`), built from the exported popup_frame, popup_row and popup_badge.
  - The title is at y 49.
  - The dotted rule above OK shows while Cancel is lit.
  - The 1 and 2 keys pick an answer; BACK and AC cancel.
  - Delete Line is now always asked, even with an empty history, as the real OS does. On OK it deletes the selected entry, or the last one if none is selected.
- **DEL on templates** (math2d.c, m2_delete). Every rule below was measured on the frames, and the dissolve cases on the real OS through emu.sh:
  - DEL just after a template goes into its last slot and deletes from its end: √25 → √2 → √□, and 12/34 → 12/3. If that last slot is empty it only enters it, as with d/dx(…)|x=□.
  - DEL at the start of a slot in a fraction, √ or n-th root dissolves the template and its contents stay in the line: 1/2 → 12, □/2 → 2, √2 → 2, ³√8 → 38, 5[1/□] → 51. This applies whether or not the slot is empty.
  - In log_a(b), ∫ and a mixed fraction, DEL deletes the last character of the slot before instead: log₂(□) → log□(□).
  - An emptied ×10 exponent takes its ×10 with it: 4×10□ DEL gives 4.
  - Other apps that use m2_delete through keypad_type are unchanged on their suites.
- **Scrolling a long input line** (calc.c draw_screen and marker; math2d.c `m2_whole_chars`).
  - Moving left, the line scrolls right 24 px at a time whenever the cursor would be left of x 318, so the cursor stays at x 318–336. I measured this on all 26 long-scroll frames.
  - Only whole characters are drawn: a character cut by the left edge or the right limit (x 377) is left out.
  - Text now reaches past x 359, up to the marker.
  - The blue markers clear a white halo: 2 px on the pointed side, 1 px on the flat side, plus one row above and below the flat edge.
  - The right marker shows only when something is actually hidden.
  - type/long-scroll went from 2 to 20 of 26 exact.

## NOT VERIFIED

- DEL at the start of the *first* slot when another slot is filled, for log, ∫, Σ, d/dx, |x| and the power templates. It keeps the old behaviour (the cursor moves out to the left).
- The mixed fraction case `7[1 2/3]` with the cursor at the start of the denominator. emu.sh showed 7 ¹⁄□ 3, a partial dissolve I could not explain. CG100+ deletes back into the numerator instead, which matches the scraped frame (where the denominator was empty).
- The 24-px scrolling when moving right, or when deleting at the end of a long line. Only LEFT was scraped; RIGHT keeps the old rule (cursor kept at or left of x 342).

## Shared-file lines added

None. popup.c, settings.c, varmenu.c, eval.c and the catalog tables are untouched. Everything uses existing exports (popup_art, popup_frame, popup_row, popup_badge, popup_dim).

## Left to do (for the next session)

1. **Tools > m×n.** The "Dimension m×n" dialog takes 4 frames.
   - Its layout is measured: panel y 35, h 162, title at (44, 45), rules at 112, 137 and 162, rows at y 116, 141 and 166.
   - The Confirm pill is at x 259–346, rows 163–185. Its corner profile is the same as gt's pills: 8, 6, 4, 3, 2, 2, 1, 1, then 0 …
   - Blocker: the value rows' badges are grey, and `badge_grey` is static in popup.c. It needs a one-line export from popup.c's owner, e.g. `popup_badge_grey`.
   - Inserting the m×n template also needs a matrix template in math2d, and evaluator support for it.
2. **Tools > Prime Factorization:** not started. Its frame is `tab0/tools/3:… Prime Factorization=`.
3. **cursor/deriv2-\*** (34 frames): the d²/dx² template doesn't exist yet. The catalog has it as `{ "2nd Derivative", NULL, 0 }`, and that table belongs to the Catalog helper. It needs an IT_DERIV2 in math2d, plus an action in the catalog.
4. **cursor/sum-\*** (41 frames): the Σ template's layout is off by about 200–280 px. Not looked at.
5. **cursor/exp-filled** (13 frames, 34 px each): in e^(2x) the small "x" after "2" sits 1 px further right in CG100+ than on the real OS. The small font may have per-glyph widths.
6. **type:**
   - The long-scroll frames left5, 9, 13, 17, 21 and 25 differ by 53–84 px. These are the frames where the cursor sits at x 324; probably a whole-character rule at the right limit.
   - Other type cases: exact-surd-frac, frac-nested2 and sci-neg/format1 look like result-form issues (eval.c); sum and abs-expr (16 px) were not looked at.
7. **format-menu:** 35 left, all `formatN` results (eval forms), plus decimal-long/format5.
8. **keys:** SETTINGS and ALPHA+SETTINGS are 1 px; SHIFT+EXP10 is 673 px.
9. **Not started from the manual:**
   - editing and re-running a history line, and copying a result into the line (OK);
   - auto-Ans before postfix functions;
   - moving the cursor to the error position after an error popup;
   - history kept across leaving Calculate, and saved to a file on exit (wrapped like calc_save_settings).
