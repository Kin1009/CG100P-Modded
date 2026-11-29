# D1: Distribution app

Branch `d1`, from main 8a0ad11.

## Done, and compared pixel for pixel with real-OS screens (cgos/tests/distref, from emu.sh)
- **Data = List**: the Data popup; the List, L.List and U.List lines; their popup (Select List / List
  Editor); "Select List No." (1-26, else Out of Domain); no Color line with a list.
- **List results**: P(...) and parameter rows, the table (row numbers, x or Lower/Upper and p, end marks,
  scrolling), the big value under it (including x10^-35). RIGHT on the last column goes to the next row
  (LEFT does the reverse; only RIGHT was measured).
- **Tools** on list results (Tail, Save Probabilities in List) and the "Save Probabilities in List" dialog.
- **Errors**: Out of Domain (Numtrial 100000, p = 2, list 27), "Input value must be integer"
  (Numtrial 2.5), Dimension ERROR (unequal lists). These are now the OS's warning box, not an OK dialog.
- **Central Normal inverse** (range tail, typing the probability).
- **DisplayZ** now works as the OS does: mu = 0, sigma = 1, P(Z..), Z-scores for typed and listed values, no
  "x" on the axis. Its popup lists On, then Off. The old "z=" item is gone (the OS has none).
- **Input Descriptions**: the OS's own strings, read from its ROM (02.20, as catalog.c does), in its
  scrolling panel. Compared on Normal with a list only.
- **View Window** (read-only): all 11 rows. Compared for Binomial, Normal, Hypergeometric, t and chi-squared.
- **VARIABLE and CATALOG** do nothing in a setup field or in Enter Value, as on the real OS.
- Other behaviour corrected from the same captures: the Tail popup opens on its first row; moving the
  results highlight, or opening View Window, puts the tab bar away; Setup values are cut (not rounded) to
  10 characters; the Geometric window is exactly (first x with P(X<=x) >= 0.99) + sigma.
- **Full Screen** (SIM_FULL=1): list table, List Editor, both list dialogs, the small popups, descriptions,
  View Window and the Z graph looked at in the simulator. There is no real-OS reference for Full Screen.

## Scores and size
- disttest: 226/226 before; **547/547** now (the 226 unchanged, 52 new screens, 269 values).
- Every other suite at its baseline (full run.sh after the last code change).
- Values: SciPy is not installed, so the references are 40-digit mpmath (`distvalues.py`, run with
  ~/dev/cg100/venv/bin/python only to add cases; the table `distvalues.txt` is committed, and
  `distharness.c` checks distmath.h against it). Covers probabilities, inverses, central inverses, limits.
  `disttest.py values` runs them alone.
- CGOS.g3a: **613,728 -> 620,884 bytes (+7,156)**. The build succeeds with no new warnings from my files.

## List storage
`list_read()` and `list_write()` in dist.c use the shared store (vars.c, now on main). Re-point reading and
Save Probabilities there. The compact List Editor also *edits* through `vars_list_set`, `vars_list_data`,
`vars_list_resize` and `vars_list_sub`.

## NOT VERIFIED / known differences
- **The shared emulator stopped responding at about 14:14 GMT** and was still stuck at 14:18: HOME shows,
  but 3, RIGHT and OK do nothing. I did not restart it. The batch that first showed this never got into
  Distribution. Someone may need to restart it.
  Before that I had set Data back to Variable on the distributions I switched to List (Binomial, Normal,
  Poisson), and Normal back to X<= with DisplayZ off. Typed test values may remain in other fields.
- So these messages are guesses: Lower > Upper (Argument ERROR), a non-integer x for a discrete
  distribution typed as a Variable (integer message; measured only for a list), negative Numtrial
  (Out of Domain), an empty list (Dimension ERROR).
- Other limits come from the manual, not the screen: mu, sigma, lambda, geometric p, hypergeometric, df.
  Non-integer chi-squared or F df gives the integer message (the manual says "positive integer").
  chi-squared df above 1e10 gives Out of Domain (the manual allows up to 1e16; the maths loses its digits).
- **List Editor is a compact copy.** Opening it is pixel-exact; it moves, enters, deletes with DEL and
  takes VARIABLE. It has **no TOOLS menu** (the OS has Sort/Jump, Edit, Delete, Insert, View Window...),
  no SUB-name editing and no list colours. Better: have stat.c export its List Editor (stat.c is not mine),
  which would also save the duplicate code.
- Poisson View Window: the OS shows x -1.71875..15.46875 for lambda 3.5; ours is -1.718125.. (the existing
  pixel-matched window uses N = 13.745, the OS apparently 13.75; I did not find its rule).
- Geometric View Window: values match, 1 pixel behind the popup differs (row 213), so it is not in the suite.
- F View Window: not captured. Its y range assumes the same -0.2..1.4 x peak as the other curves.
- View Window: the OS accepts typed values and ignores them; ours ignores the typing. Pre-set Windows does
  nothing.
- "Fade I/O" (manual) is not in our Tools menu (the captured menu does not show it).
- Input Descriptions for the other seven distributions use the matching OS strings but were not compared.
- List results: UP/DOWN wrapping and PG UP/PG DOWN are my reading of the earlier run's screenshots, whose key
  sequences were not recorded. The Syntax/Memory ERROR boxes were not compared.
- Save Probabilities: the saving itself was not run against the OS (only its dialog).

## Shared files
No source hooks. One shared line: `cgos/tests/baseline.txt`, `disttest 226 226` -> `disttest 547 547`.
New files: `cgos/tests/distref/` (52 PNGs), `distharness.c`, `distvalues.py`, `distvalues.txt`.

## Left
The four guessed messages and the F View Window (need the emulator), List Editor TOOLS (or share
Statistics'), the Poisson window rule.
