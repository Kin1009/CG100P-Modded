# REPORT-s1: Statistics graphs and results flow (session cut short by the usage budget)

The session's usage budget ran out after about 30 minutes, so only the first items were done.

## Done and exact
- **"Results | Regression Graph" tab bar**: the "Regression Graph" label is now drawn at row at_bottom(195) instead of 196.
  This fixes all 13 frames `survey2/tab3/tools/0>/0..12` (the regression menu over that tab bar).
- **"Select List No." dialog** (new, `list_no()` / `draw_list_no()` in stat.c). Checked against the real OS (emu.sh):
  OK on a list field (1Var/2Var XList/YList, graph XList/YList, Pie Data, test List) opens a number dialog, not
  a list popup. Panel rows 53-184 (popup_frame), title "Select List No." at (48, 67) over a dotted rule at 108, label
  "List[1~26]:" at (48, 115), the number in the maths font from (288, 144), underline x 288-326 rows 168-169.
  The typed "3" and "27" screens match the emulator exactly. Anything outside 1-26 shows "Out of Domain" (popup_message) over the
  dimmed dialog. That screen matches except 15 pixels of the text cursor, which blinks on the real OS.
- **Frequency fields** (1Var/2Var Freq, graph Frequency, test Freq) now offer "1" / "List", and "List" opens the
  dialog above. This matches the real OS's items, but not its popup size (see below).

## Scores
- stattest 473/488 -> **486/488** (baseline.txt updated: `stattest 486 488`). All other suites are unchanged
  (simtest 261, disttest 226, gttest2 223, eqtest 239, evaltest 20057).
- CGOS.g3a: 528596 B -> 529308 B (+712 B).

## NOT VERIFIED / known wrong
- The Frequency "1 / List" popup: the real OS uses a small two-row popup (rows about 63-150, title "Frequency:").
  Ours uses pick()'s full-height list, so about 31000 pixels differ. Next step: draw it with popup_frame and popup_row at that
  height.
- Typing a digit straight onto a list field (does it open the dialog with that digit?): not probed.

## Still failing (2 frames)
- `wf3/calc/logistic/result`: c = 37.8714305, but the OS shows 37.8714304 (the true least-squares optimum is
  37.8714301). The SSE is flat to 16 digits along that valley, so the last digit is rounding noise from the OS's own
  iteration. Matching it would mean reproducing Casio's algorithm, and more datasets from the emulator would be needed to do that.
- `wf5/graph/type6/drawn`: pie letter positions are off by 1-7 px. Measured from the one frame: each letter sits on its
  slice's middle angle, with its anchor at ink top-left + (6, 5). The radius falls with the slice's angle: 20 deg
  -> 66.2, 30 -> 62.2, 40 -> 57.8, 50 -> 54.6, 60 -> 51.9, 70 -> 49.7, 80 -> 47.6 (R = 78). No closed form found yet.
  More pies are needed from emu.sh: the key sequence that sets Data now is `DOWN OK 3 EXE`, which goes through the number dialog.

## Shared-file lines
- cgos/tests/baseline.txt: `stattest 473 488` -> `stattest 486 488`.
- No other shared files were touched. No stat.c split was done.

## Emulator state
- Left as found, except for two things: List 3 now holds 3, 5, 7, 9 (it was empty), and Draw Statistic Graph's Graph1 is now Scatter (it was Pie).
  2Var XList was put back to List1.

## Left (from the package)
Everything else in S1: going from a graph to the calculation menu, Draw Regression Graph, Trace, Zoom, pan, View Window, Sketch, Draw Function
and y-Cal on stat graphs, the Pie % tools, the sort dialogs, SUB names, {…} batch entry and list formulas, Save Function and Residuals,
the Condition and Dimension errors, and a SIM_FULL=1 recheck.
