# REPORT v110python: Python (HOME badge D) for CG100+ 2.0.0

Branch v110python (worktree ~/dev/cg100-addins-v110python), with main merged up to f1c773d3 (3 MiB for CG100+). No other repo was touched, so there are
no v110python branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published; the emulator (cgemu) was only run.
Inbox: two notes. 12:45: CGOS.g3a may be 3 MiB now, so Python is in the normal build too; report and pictures are under docs/. 13:36, Criftal's
lanes: none of their work was touched (one line in homesearch.c, Python's search words). For Criftal: nothing seen.

The whole app is built, in **both** builds (normal and giac); no follow-up brief is queued.

## 1. The app

What was wrong: HOME D opened "Coming in a future update".

What changed (new: cgos/src/python.c the screens, py_run.c running scripts, py_text.c Casio's words, cgos/mpy/ the interpreter):
- **Editor**: colours, suggested words, Character Select, copy/cut/paste, Jump, Delete All, the OS's limits.
- **Shell**: the history, its lines used again, long lines, input() (HOME leaves it waiting, as on the OS), AC to stop a script.
- **Files**: New, Open, Save, Save As, Delete and every question about them.
- **Catalog** (all eight lists and All by letter), **Variable**, and the FORMAT and other keys that type a word.
- **Modules**: math, random, casioplot, turtle, matplotlib.pyplot.
- **The interpreter** is MicroPython 1.9.4, the OS's version (MIT, licence in cgos/mpy; what was changed in it is in cgos/mpy/CHANGES).
- **Casio's own turtle and pyplot, and the Catalog's words, are not in the repo**: the app reads them from the OS in the calculator.

With CG100+'s extras only (none of it with SIM_VANILLA=1):
- **Undo and Redo** in the Editor (SHIFT BACK, SHIFT OK), as in the other apps.
- **BACK after an error** opens the Editor at the line that failed.
- Functions can call themselves about 200 deep (98 on the OS).
- Long file names are shown in full; BACK closes "Save this file?" and stays in Python.

How it was checked:
- **v101pythontest** (new, in run.sh): 1719 of 1719.
  - 1,052 frames recorded from OS 02.20 in cgemu, all at 0 px. The blinking cursor and the busy circle are masked.
  - 25 of the scrape's 27 frames at 0 px. The other two, leave-save-*, depend on what was done before they were recorded, which the scrape
    does not say; the same question is checked with my own recordings.
  - 537 expressions typed into the OS's Shell: the same answers from the interpreter (one exception, under "Left").
  - what Save, Save As, New and Delete really write; 40 runs of 60 random keys, undone to the start and redone.
  - HOME search, all themes with the colour check, Full Screen.
- **The normal build in cgemu** (docs/shots/v110python/emulator.png): an error and BACK, "Save this file?", turtle, pyplot, Catalog, AC on a
  script that never ends, input() left by HOME and answered, recursion and memory to their limits (an error, no crash), Calculate afterwards.
  The giac build: the same, less pyplot, Catalog and AC. A loop of whole numbers took about 6.5 s here, over 8 s on the OS (an earlier giac build
  of this branch); sin() took the same time.

## 2. Finding it

HOME's cell, and HOME search: PYTHON, PROGRAM, PROGRAMMING, CODE, CODING, SCRIPT. No tour line and no Settings row: neither is needed.

## 3. Changed outside the app

- **popup.c**: what this app's lists and questions needed (three-line questions, letters as badges, an icon in the name box). Off elsewhere.
- **home.c**: opening another app, or leaving CG100+, with an unsaved script asks "Save this file?", as the OS does.
- **theme.c**: in dark themes the bar's right arrow was drawn as part of the last tab. v110auditui fixed the same fault; its fix is the one kept.
- **sim/build.sh, CMakeLists.txt, build-giac.sh, build-codemap-test.sh**: they compile the interpreter too.
- **README.md, NOTICE.md**: Python is no longer "being built"; MicroPython's licence is named.

## 4. Builds (0 errors)

| | size | |
|---|---|---|
| CGOS.g3a | 2,238,932 B | under 3 MiB; Python is about 146 KB of it |
| CGOS-giac.g3a | 5,390,040 B | static RAM 3,920 B under the loader's 512 KiB |

## 5. Shots (docs/shots/v110python/, made by cgos/tests/v110pythonsheets.py, emulator.png by hand; all looked at)

main1.png, main2.png (every kind of screen), vs_os.png (OS beside CG100+), theme1.png, theme3.png, theme6.png, fullscreen.png, emulator.png.

## Tests changed

- v101apptest: Python is built now, not a stub (91 -> 92 checks).
- v110conictest: it looks for HOME's loop under its new name (home_pick).
- v1fintest, v1smalltest, recurtest: their own test programs link the interpreter too.
- baseline.txt: v101pythontest 1719 1719 (new), v101apptest 92 92; numineqtest 193 193 and recurtest 2668 2669 (both better); none lowered.

## Suites

`cd cgos && tests/run.sh`: **ALL AT BASELINE**, one run on the merged code with all builds present (normal, giac, codemap test, hwbig).

## Left

- 1j**2: the OS's last digits of the imaginary part differ (its sin(pi) is 1.2251e-16).
- A file list or name box left with HOME is closed here; on the OS it is still open when Python comes back.
- An unsaved script is lost if the calculator is restarted or its batteries run out. A normal off and on should keep it (on the device list).
- Folders in the Open and Save lists were not compared with the OS: unknown.
- Not tried on a real calculator: the lines are in ~/dev/cg100/DEVICE-TODO.md.
