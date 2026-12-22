# REPORT v110daily: the everyday feel

Branch `v110daily` (worktree `~/dev/cg100-addins-v110daily`, from main febd8094). One commit with everything and
this report. No other repo or branch was used, so there are no v110daily branches elsewhere. Nothing was flashed,
copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v110daily.md`): looked for at the start, before each major step and before finishing. It
never existed, so there were no notes to act on.

Everything new is behind + (`os_extras`): with SIM_VANILLA=1 / + off every screen and key is Casio's OS, which the
suites check (vanilla runs and the `*-off` checks in v110dailytest).

## Size and RAM

* **CGOS.g3a 2,086,736 B: 10,416 B under 2 MiB, 9,940 B smaller than main (2,096,676 B).** HOME's lit-cells
  picture (`home_sel`, 129,536 B of palette indices) was 28,867 B of LZ blocks; it is now one zlib stream of 7,741 B,
  inflated at start by the existing `src/inflate.c` (mkpacked.py; opt1_packed.txt's home_sel line updated). That
  pays for all the code below (~11 KB) and gives 1.1.0 back ~10 KB. Cost: about 20 ms more at a cold start from
  Casio's HOME, never at power-on (which resumes in RAM); a device check is listed.
* Build: 0 errors; the warnings are the same 20 as main's (all in files this job did not touch, or old lines).
* Giac build (`tools/build-giac.sh`): built (before the last Solver change, which adds 16 B), static RAM ends at
  0x0817CC50 (505,936 B; +320 B on main), far under
  the 1019 KiB ram region. The label buffers of the new Clipboard lists are on the heap, only while a list is open.

## 1. Resume

* **What was wrong:** HOME was ignored inside popups, edit lines and Solve a Question's screens when opened from HOME
  (`os_cur_app` was -1 there), so "go HOME and come back" lost the student's place or did nothing; Spreadsheet
  reopened at A1. HOME had no way back to the last apps but scrolling.
* **What changed:**
  * HOME is honoured everywhere (forced HOME: keywait.c, main.c, popup.c's K_HOME cancel, `os_home_nest` around
    Solve a Question and the search from HOME). The app keeps its state and reopens where it was, as the others did.
  * Spreadsheet keeps its cell and scroll across HOME and power off/on (+ on).
  * Equation's Solver keeps a half-typed line: HOME while typing "x+1", then 2, and the line is still being typed
    with its cursor where it was (before, HOME there threw the line away and stayed in the Solver, so the next
    digit typed a new line). solver.c `held`, given back by `solver_resume()` as Equation opens.
  * With + off, HOME in a popup or an edit line now goes HOME too (on main it was swallowed in Distribution's TOOLS,
    Recursion's line, Equation's error box, Graph&Table's SETTINGS and the Solver line, but worked in Calculate's
    and Statistics' ones). I took the OS's HOME key to work everywhere, as it does in its own apps; this is not
    checked against Casio's emulator, so it is a DEVICE-TODO line.
  * **Recent:** on HOME, pressing HOME again opens a Casio popup "Recent" with the last 4 apps (most recent first);
    EXE/number opens one where it was left, BACK/HOME closes it. Nothing is drawn on HOME itself; it asks nothing.
    With no apps used yet, HOME again does nothing (as on Casio).
* **How it was checked:** v110dailytest `home-*` (HOME out of a popup, an edit line, Working view; + on and off),
  `resume-sheet`, `recent`, `recent-off`, `recent-pick` (opens Spreadsheet at A3 = typed route), `recent-back`,
  `recent-empty`, `resume-solver` (+ on and off: HOME 2 then 2 EXE gives the same screen as typing straight on).

## 2. Use any answer anywhere

One way everywhere, in Casio's words: **on a result, SHIFT 0 opens a "Clipboard" popup** (Casio's popup look).
With one value it has one row, "Copy"; with several (Statistics, Working, Solve a Question, Prob Sim) it lists each
labelled value ("x̄ 3.5", "Σx 14", "d²y/dx² = 6x-6") and EXE copies the lit one. **SHIFT . (Casio's PASTE) then
puts it into any app's input**, as Calculate's own copies always did. SHIFT followed by any other key does exactly
what it does on Casio: SHIFT is only held back until the next key on a screen that has something to copy (the
SHIFT indicator still shows), so SHIFT 1, SHIFT 7, SHIFT AC, SHIFT SHIFT and SHIFT RIGHT give frames identical to
vanilla (`shift-*` checks). Values are copied exact where the app has them exact (Recursion 1/3, Spreadsheet 1/4,
Equation -√2, Working 6x-6), as decimals otherwise.

| result | before | now |
|---|---|---|
| Distribution p / xInv / bounds (and List mode cells) | could not be copied | SHIFT 0 > Copy |
| Equation roots | could not be copied | SHIFT 0 > Copy (exact, e.g. -√2) |
| Equation coefficients (editor) | could not be copied | SHIFT 0 > Copy |
| Statistics results and regression coefficients | could not be copied | SHIFT 0 > the labelled list |
| Recursion table values | could not be copied | SHIFT 0 > Copy (exact fractions) |
| Solve a Question answers | only OK into Calculate, and only when opened from Calculate | SHIFT 0 > the labelled answers, from anywhere |
| Working results | could not be copied | SHIFT 0 > the labelled lines (the value after the last =) |
| Spreadsheet cells | Copy/Paste only inside the Spreadsheet | its own Copy now also fills the clipboard: one cell is its value, a row or column of up to 99 is {a,b,c} for a list |
| Prob Sim results | could not be copied | SHIFT 0 > the labelled counts (the trace value while tracing) |
| Calculate history | OK (unchanged) | unchanged |

The Spreadsheet keeps SHIFT 0 for its own range select (Casio's key there); its Copy is the way in.

* **How it was checked:** each screen's popup is a `copy-*` check and has a + off check with no popup; each paste is
  compared with the same value typed by hand (`paste-dist`, `paste-eq`, `paste-stat` = 14, `paste-recur` = 1/3,
  `paste-question` = dy/dx, `paste-working` = 6x-6, `paste-probsim`, `paste-sheet` = 1/4, `paste-sheet-list`).
  A crash found on the way (the popup's own keys freed the value being copied) is fixed and covered.

## 3. Undo / Redo

* **What was wrong:** no editor had undo; DEL or AC on a typed line, or a wrong value in a list, was lost.
* **Keys:** **SHIFT BACK = Undo, SHIFT OK = Redo** (K_UNDO/K_REDO). Casio does nothing with either, they are the
  same pair in every editor, and they read as "back" / "forward".
* **Where:** Calculate's input line (its own 8 steps, AC included), List Editor, Equation coefficients, Matrix,
  Spreadsheet, Graph&Table's function list and Recursion (a shared grid undo, `src/undo.c`: 8 levels, 64 KB cap,
  a step saved only when the data really changed). + off: the keys do what Casio does (nothing).
* **How it was checked:** v110dailytest `undo-calc`, `undo-calc-ac`, `undo-list`, `undo-list-two`, `undo-eq`,
  `undo-sheet`, `undo-gt`, `undo-recur`, `undo-matrix`, `undo-field` and their redos: each compares the frame
  after undo with the frame of the same route without the change.

## 4. Key repeat

* **What was wrong:** held keys repeated at a flat 50 ms (20 a second) forever in most screens, while Graph&Table's
  pan went 36 → 72 → 144 dots a step, doubling at 2 s; long lists took ages and the pan lurched.
* **What changed (+ on):** one rule, `key_repeat_gap()` in lib/cg.h (used by lib/keys.c and the sim): 500 ms delay,
  50 ms until held 1.5 s, then **linearly** down to 30 ms by 2.5 s, no steps. DEL never speeds up (it deletes).
  Graph&Table's pan now goes 36 → 72 → 108 → 144 dots (from 1.0 / 1.5 / 2.0 s). + off: Casio's flat 50 ms.
  No Settings row: the ramp only starts after 1.5 s of holding, so nobody who taps is affected.
* **How it was checked:** host harness `tests/v110dkeys.c` against lib/keys.c with the tickless idle of the
  calculator build (gaps: 500, 50×21, then 49, 49, 48 … 30, monotonic; DEL all 50; + off all 50; a slow setting
  stays slow) and a sim run of DOWN held 3 s. cleartest's fast-steps check re-recorded for the even pan
  (held 3 s = 187 presses' worth: 36 + 10×36 + 11×72 + 10×108 + 31×144; was 135: 36 + 10×36 + 20×72 + 21×144), with the reason in the test.

## Seamless

* Casio's popups ("Clipboard", "Recent"), keys and words; nothing new on any screen until asked for.
* **Findable:** HOME search: "undo"/"redo", "recent", "copy"/"clipboard"/"paste" each give a one-box answer
  (search-*.png); the help's new "Every app" part says the three lines. The tour's first page is full (6 rows), so
  the help and search carry it instead of crowding the tour.
* Light-theme screens not touched stay pixel-identical (all screen suites at baseline); the popups were looked at in
  Dark and Full Screen (sheets below).
* No lag: the clipboard offer is a pointer set before key_wait; the popup is only built when SHIFT 0 is pressed.

## Tests

* New: `tests/v110dailytest.py` (81 checks, in run.sh and baseline.txt), `tests/v110dkeys.c`, `tests/v110dinfl.c`.
* Changed with a reason:
  * cleartest fast-steps (above).
  * opt1_packed.txt: the home_sel line only (the image is now zlib; same pixels, checked by v110dailytest
    `zlib-png`).
  * opt1_screens.txt / opt1_search.txt re-recorded (`--update`) after an A/B: a sim built from this branch with
    the three new search entries taken out gave 394/396, the two left being nov0/q12a#0/#1, whose 14th key is HOME
    in Recursion's open line (main stayed in the line and typed the next key into it; now HOME goes HOME and 7
    opens Recursion, as the novice meant). So every other changed hash comes from the new search entries (each
    search list's ids shift).
  * ux2test help-commands: one more RIGHT to reach "The commands" past the new "Every app" part; its recorded
    frame is unchanged and passes.
  * boot1test's source check for the key that stops Auto Power Off's picture: the line now also lets a SHIFT
    held for the Clipboard wait on (`!= K_SWALLOWED`); the behaviour it checks is the same.
  * inp2test eq-solver-home-back passes again as recorded once the Solver keeps its line (above).
* `cd cgos && tests/run.sh`: **ALL AT BASELINE** (go on PATH for v1osapp; CGOS-giac.g3a and CGOS-cmtest.g3a built
  first). The first full run had ux2, inp2, boot1 and opt1 below baseline; each is explained above, and the second
  full run plus a rerun of those suites ends ALL AT BASELINE.

## Shots (`docs/shots/v110daily/`)

Contact sheets, all looked at: `sheet-copy.png` (every Clipboard popup and two pastes), `sheet-home-undo.png`
(Recent, undo before/after, search answers, help), `sheet-themes.png` (Dark), `sheet-fullscreen.png`,
`sheet-daily.png`.

* Clipboard: clip-dist, clip-dist-shift-held, clip-equation, clip-stat, clip-recursion, clip-question, clip-working,
  clip-probsim (+ clip-dist/-stat/-working -dark and -full); paste-dist-in-calc, paste-sheet-column.
* Recent: recent, recent-dark, recent-full.
* Undo: undo-calc-before/after, undo-list-before/after, undo-matrix-after.
* Found from: search-undo, search-recent, search-copy, help-every-app.
* Daily screens: daily-startup, daily-home (+ -dark, -full), daily-poweroff (black, as the calculator ends).

## Device-only checks

Seven `v110daily:` lines in `~/dev/cg100/DEVICE-TODO.md`: the zlib HOME cold start, the key-repeat ramp's feel,
forced HOME and resume (and HOME from popups and edit lines with + off, against the real OS), undo memory, held SHIFT on result screens, the Clipboard popup in every theme, Recent and
the giac build.
