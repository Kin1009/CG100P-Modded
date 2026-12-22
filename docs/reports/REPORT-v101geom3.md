# REPORT v101geom3: the rest of Geometry, for CG100+ 2.0.0

Branch v101geom3 (worktree ~/dev/cg100-addins-v101geom3), main merged at c713a68d. No other repo was touched, so there are
no v101geom3 branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published.

Done: all six items, except the small pixel leftovers listed under item 4. **v101geomtest 735 of 789** frames identical to
OS 02.20 (v101geom2: 287 of 438). No follow-up is briefed (inbox note, 21 Dec 22:42).

Inbox notes acted on: 21 Dec 22:42 (merge under the lock; no Geometry follow-up queued) and 22 Dec 00:56 (fast builds
merged). The computer restarted at about 09:01 on 22 Dec in the middle of this job; the last fixes and the full test run
below are from after it.

## 1. Option > Expression

- Was: "Coming in a future update.".
- Now: "@1EXPR=" at the pointer, typed in the measurement box, the result on the drawing. "@n" is a measurement's or an
  expression's own number, shown while an expression is typed: "@1" in an expression uses that value (@1X and @1Y for a
  pair), so the result follows the figure when a point moves.
- Found on 22 Dec and fixed: **wrong answers with x10**. 6÷3x10^4 gave 20000 (the OS: 0.0002, shown as 0), 3x10^2 squared
  gave 30000 (the OS: 90000), and 1.5x10^-3 was refused with Syntax ERROR. A number with an exponent is now one number, stands in
  brackets after EXE as on the OS, and is drawn with the OS's small "x10" (it was "E").
- Checked: the g3_ex_* frames; six new ones (g3_ex_e10_*), all exact.

## 2. Construct > Attached Angle

- Was: "Coming in a future update.".
- Now: "Select Display Position", the magenta preview, EXE/OK places it, and it stays attached when the segments move.
- Checked: the g3_aa_* frames (eight still differ, by 4 to 40 px).

## 3. File > Open, Save As, Delete

- Was: not built.
- Now: the OS's lists and dialogs, and Casio's own .g4m format. The Memory app lists the drawings under GEOM, saves one
  to storage and loads one.
- Checked in cgemu on 22 Dec with a segment and a circle: a file saved by CG100+ (sim) loads and opens in Casio's Geometry,
  and a file saved by Casio's Geometry loads and opens in CG100+, the same figure both ways (shots: files-both-ways.png).
  Only that figure was carried both ways, not every kind of object.
- v101geom3test: files kept over a restart, and 24 damaged files opened without a crash.

## 4. Remaining pixels

The Translation form, zoom box, circles, marks, green copies and the hover were redrawn from the OS's frames. 54 frames
still differ, 2,505 px in all. The larger ones:
- g3_f_x3 461: the replace question's panel shows behind Save As on the OS, not here.
- pk_line 216, g3_fe 219, g3_ff 113, func_x2 / func_x2b / g3_fa / g3_fb / g3_fd about 108 each: a line or curve one pixel over in places.
- g3_ex_xy 170: a selected measurement one pixel over. g3_gr5 123: the hover colour in Grasp.
- g3_k3_angB 130: with an angle locked and its corner dragged, the OS moves the third point to another place.
- g3_ce7 123: an intercept of exactly 0.4275 reads 0.428 here, 0.427 on the OS. Two more ties measured (slopes 0.3125
  and 0.6875) agree, so the rounding rule is right and this one is taken to be the OS's floating point; left alone.

## 5. Behaviour

- Locks for slopes, angles, vectors and coordinates as well as lengths and radii; a value typed against a lock says
  "Condition ERROR". Labels can be edited. Length Unit and Angle Unit show on the drawing and the status bar. Number
  Format applies to pasted measurements.
- Checked: v101geom3test's lock section and the g3_l_*, g3_lb_*, g3_un_* frames.

## 6. Exact lengths

With + on, the measurement box also shows a length, radius, circumference or circle's area exactly when there is room
(3√5/5, 12π/5, 36π/25). Plain Casio shows none of it (v101geom3test, both cases).

## Also fixed

- **Exit CG100+ could start CG100+ again.** A key pressed during one of CG100+'s saves stayed "held" for the OS, and the
  loader's list took it as OK. CG100+ now calls the OS keyboard driver's own "key is up" routine on the way out (OS 02.20
  only, after checking that routine's bytes). Clearing only the "pressed" word was tried first: it stopped the restart but
  lost the next key (HOME in the list). My files' USB dialog uses the same call. New case in v101boottest (15 of 15).
- In dark themes a selected measurement on the drawing was coloured half as a lit row. A drawing is now marked as one
  (theme_canvas).

## Size, memory, builds

- CGOS.g3a 2,093,056 B: 4,096 B under 2 MiB. Calculator build: 0 errors. The giac and codemap test builds built.
- Geometry's working arrays are on the heap; v1hwtest (the giac build's static RAM under 512 KiB) is at baseline.

## Suites

`tests/run.sh`, every suite, on this code: all at baseline except two.
- v101geomtest: its new frames were not in yet; with them, 735 of 789.
- v103powertest: 40 of 42, and other cases failed on a second run. It shares ~/dev/cg100/v103power/emu/t with other
  worktrees, and v110mytheme was running the same suite there. In a folder of its own (CG_V103_WORK): 42 of 42.

**Trap for the chain:** v101boottest (CG_V101_WORK) and v103powertest (CG_V103_WORK) can fail for no reason when two lanes
run them at once. Set both variables per worktree.

Baselines raised: v101geomtest 735 789, v101boottest 15 15. New suite: v101geom3test 25 25.

## Shots (docs/shots/v101geom3/)

- geometry-os-vs-sim.png: the new screens, OS 02.20 beside CG100+.
- expression-x10-os-vs-sim.png: the x10 fix, OS on the left.
- files-both-ways.png: CG100+'s figure, Casio's after opening it; Casio's figure, CG100+'s after opening it.
- geometry-dark.png, geometry-casio-unlocked.png, geometry-high-contrast-dark.png, geometry-sunset.png,
  geometry-full.png: themes and Full Screen.
- exact.png: the exact values, and HOME (this job did not change HOME, startup or the power-off screen).
