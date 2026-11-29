# CG100+ tests

    cgos/tests/run.sh            build the simulator from this working copy, run every suite, compare with baseline.txt
    cgos/tests/run.sh stattest   one suite
    python3 cgos/tests/stattest.py -v word    one suite, with side-by-side sheets in tests/conform/

- The simulator is `cgos/sim` (sim.c + build.sh): it compiles every `cgos/src/*.c` except main.c, home.c and
  packed_assets.c for the PC and replays key names. `SIM_APP=<name>` picks the app (names in `src/apps.c`),
  `SIM_FULL=1` Full Screen, `SIM_PANEL=1` whole panel, `SIM_STORE=<dir>` real file storage, `SIM_X`.
- Reference: the real OS frames, `~/dev/cg100/emu/ref/scrape` (index.json + frames/), linked as tests/ref.
- A new app: add `src/<app>.c` defining its run function (see `src/apps.h`; the weak stub goes away by itself),
  copy disttest.py to <app>test.py, add a line to baseline.txt (`score.py --update <app>test`).
- baseline.txt only ever goes up. A suite below its baseline = do not merge.
- vartest.py: the shared variable store (src/vars.c): the VARIABLE menu's filled rows against screens from the real OS
  (tests/varref/), save and reload through SIM_STORE, and damaged files. Also the apps on the store: Statistics,
  Graph&Table, Equation and Calculate's screens against real-OS frames, "stored in one app, read in another" and
  "close and reopen keeps it".
- Maths harnesses: eqroots_test.py (and later evaltest, castest ...): values, not pixels.
- The suites run with SIM_VANILLA=1 (set by run.sh): CG100+'s own menu items (os_extras in os.h) are hidden so vanilla
  screens match the real frames exactly. Anything CG100+ adds to a Casio menu must be skipped when !os_extras, and gets
  its own test without SIM_VANILLA.
- trigtest.py: trig equations in an interval vs reviewed answers (trigtest_expected.txt; --update after checking by hand).
- simulttest.py: simultaneous equations vs reviewed answers (simulttest_expected.txt).
- ineqtest.py: inequalities vs reviewed answers (ineqtest_expected.txt; --update after checking by hand).
- inttest.py (SymPy): every integral in inttest_cases.txt must integrate and differentiate back.
- castest.py (needs SymPy: ~/dev/cg100/venv/bin/python tests/castest.py): the symbolic core against SymPy.
