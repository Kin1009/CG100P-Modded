# BC1: rubbish in the first part of popup titles ("FÀFFGF!"$RÇtGf > Graph Solve")

Branch bc1, from main 13fc117.

## Cause

Not a stale pointer and not the P1 speed work. `popup.c` cut the first part of a title ("Tools" out of
"Tools > Graph Solve") with `snprintf(first, 32, "%.*s", n, title)`. The calculator's libc (fxlibc) has no `*` in
printf (`fxlibc/src/stdio/printf/print.c`, parse_fmt: only digits after the dot). It skips the star, so `%s` takes the
count (5 for "Tools") as the string's address and prints the memory at address 5 up to the first zero byte. The
second part was right because it is drawn straight from the title, without snprintf. The simulator uses glibc,
which has the star, so every suite showed the right title. The line dates from 28 Nov (30e4658, 759d25a): every
title with a " > " drawn by popup_list has been wrong on the calculator since then, in every app.

## Fix

Every starred format in src/ and lib/ is gone (there were six, all the same fault on the calculator):

- `popup.c`: the three title cuts (two-part and three-part titles) use a small `head()` (memcpy).
- `calc.c`: the first line of a two-line message popup.
- `x_freebody.c`: a wrapped line of the Working.
- `eval.c`: `"%0*lld"`, the digits after the point of an ENG / reverse ENG result (zeros in front were lost and the
  number read from the wrong argument).

So that it cannot come back unseen, the simulator's printf now behaves like the calculator's: `sim/fxprintf.h` is
included in every source file by `sim/build.sh`; a format with a star prints `F@FFGF!$R~tGf` and writes a `SIM:` line on
stderr. With the old source the simulator now shows the bug as the calculator did
(`F@FFGF!$R~tGf > Zoom` for `SIM_APP=gt ... NEXTTAB OK TOOLS 5`).

## Test

`cgos/tests/titletest.py` (in baseline.txt, 40 of 40): 39 popups in Graph&Table (Graph and Function tabs: Tools,
Graph Solve, its integral list, Zoom, Change Symbol, Line Style, Line Color, Built-In Function, Settings), Calculate
(Catalog, Settings, Display > Fix, Matrix Tools), Equation (Settings), Formula Solver (its four lists), Statistics,
Distribution and Recursion. The title is read from what is drawn: `SIM_TEXTLOG=1` (new) prints every os_text string
with its place; the test joins the strings on the title row after the last key. The 40th check: no printf format
with a star in src/ or lib/. With the old source and the new simulator: 7 of 42 then (every title with " > " failed).

## Checks

- `cgos/tests/run.sh`: ALL AT BASELINE (18 suites, no baseline lowered; titletest added).
- formtest 255 + 402, fbtest 130, costtest 0 slower, tooltest 238, castest 3000, inttest 66, trig/simult/ineq/ser/pf/ode/rform/bin pass.
- `./build.sh cgos`: no error, CGOS.g3a 927,932 B. Not installed (calculator not touched).

## Notes

- The harnesses that compile sim.c themselves (recurvalues, formtest ...) do not include fxprintf.h; only the main
  simulator build does. The source check in titletest covers them.
- Rule added to tests/README.md: never a star in a printf format; cut with memcpy.
