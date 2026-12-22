# REPORT-apps1: finishing the HOME apps (branch apps1, 9 Dec 2026)

Brief (Sayer, 8 Dec): "a lot of the apps are still not complete even though they're not required for alevel
they need to be done". Audit every HOME app, then finish them, smallest gap first, each as OS 02.20 has it
with a test, stopping at a clean point if the job grows too big.

**Result:** the audit is done, and System plus the small Statistics and Graph&Table gaps are finished. I stopped there.
The whole missing apps (Conic Graphs, 3D, Dyna, Spreadsheet, Financial, Geometry, Prob Sim, Memory) are each a job
of their own. They are listed with rough sizes in ~/dev/cg100/TODO.md under "apps1 remaining".

- `cd cgos && tests/run.sh`: ALL AT BASELINE. The new suite apps1test is 108/108 and was added to run.sh and baseline.txt.
- Calculator build (`./build.sh cgos`): 0 errors, CGOS.g3a 1,566,816 bytes (under 2 MiB).
- Nothing was flashed, copied to a calculator, pushed or released.

## How it was checked

The reference is the real OS 02.20 in Casio's emulator (brave on CDP 9335, 9 Dec 2026). For each fix:

1. I drove the OS through the same keys.
2. I captured the frames into `cgos/tests/apps1_ref/`.
3. I compared CG100+'s frame in the sim (SIM_VANILLA) with the OS's capture, whole screen, at 0 pixels apart (48 tolerance for 565 rounding).

Behaviour that a frame cannot show was checked from the sim's TEXTLOG / MATHLOG and from SIM_STORE (what is kept
for the next start). Each check is a case in `cgos/tests/apps1test.py`.

I put every emulator setting I changed back: Graph&Table empty, the Statistics lists empty, Setup back to
1-Variable and 1-Sample Z, the zoom factors back to 2/2. I never used Reset, Exam Mode, Language or Country there.

## The items

### 1. APPS-AUDIT.md
**Was:** there was no list of what each HOME app lacked.
**Now:** there is one line per HOME app (complete / partial / missing / private), with the suite scores, what is missing and the
reference frame counts. It is updated at the end of this job.

### 2. System (sysapp.c, settings.c, vars.c, popup.c, new art)
**Was:**
- The manager listed 9 rows; Capture Format was missing.
- Reset, Version, Language, Country, CSV Format and User Name opened nothing.
- The list forgot its place on leaving.

**Now:**
- There are 10 rows, as the OS has them, and the list keeps the lit row and its scroll across HOME and other apps.
- **Version:** OS 02.20.0202 and the copyright line. TOOLS > OS Update says to leave CG100+ and use the OS.
- **Language:** the six-language popup. Picking any language but English says "CG100+ is in English only" and leaves the page as it was.
- **Country:** United Kingdom with the globe. Picking any other country says CG100+ is set up for the UK only.
- **CSV Format:**
  - Separator (Comma / Semi-Colon), Decimal Separator (Period / Comma) and Import Sub Name (On / Off).
  - Comma between values refuses a Comma decimal, as the manual says.
  - Saved in CG100P.CFG.
- **Capture Format:** Memory / Bitmap, saved.
- **User Name:**
  - The name and organisation lines open with alpha lock on, take 19 characters at most, and support DEL, AC and TOOLS > Delete All.
  - Saved in CG100P.USR.
- **Reset:**
  - The five kinds, as the OS lists them.
  - Settings ("Reset OK?", then "Reset!") puts CG100+'s settings back and keeps Capture Format.
  - Main Memory clears the variables and the history.
  - Storage, Main&Storage and Initialize All are left to the OS. CG100+ says so and does nothing.

**Checked:** 24 frames at 0 px against the OS. There are also cases for every pick, for what is saved, and for Main Memory (A=7 is 0 after it, Cancel keeps it).

### 3. Statistics: Results > Tools > Save Function (stat.c, stattests.c)
**Was:** only ax+b, a+bx and Med-Med were written to Graph&Table. The other nine regressions and LinearReg t Test saved nothing.
**Now:** every regression is written as the OS writes it:
- 15 significant digits.
- "+" between the terms, with a negative keeping its sign ("+-0.36").
- The shapes: x² x³ x⁴, ln(x), e^(bx), a×(b^x), x^b, a sin(bx+c)+d, and the logistic c over 1+ae^(-bx), in Casio's own templates (powers and fractions, not flat text).
- LinearReg t Test saves bx+a.
- The row picker shows "y1: " plus the row's text, cut with "…".

**Checked:** I saved each regression on the OS and on CG100+ (List 1 = 1..8, List 2 = 2 4 5 4 5 7 8 9) and read the rows back in Graph&Table. The shape of all 12 and the t Test row match, as do the sign and digit cases and the picker's row text.

### 4. Graph&Table: the deselected box, long rows, Tools > Select (gt_func.c, gt_setup.c)
**Was:**
- A function not selected still drew a filled box.
- A row too long for the screen ran off the edge.
- Tools > Select closed its popup.

**Now:**
- A function not selected shows the OS's empty box.
- A long row is cut at the edge with the OS's blue arrow.
- Select toggles the row and the popup stays open, as on the OS. Its background keeps the state as it was when the popup opened.

**Checked:** 6 frames at 0 px (y1 and y3 deselected, moved UP, long rows, the Select popup) and the box pixels.

### 5. Graph&Table: Dimension ERROR (gt_graph.c, gt_func.c)
**Was:** a graph of two lists of different lengths drew nothing and said nothing.
**Now:** "Dimension ERROR", as on the OS. BACK returns to the Function tab with the row kept and still selected.
**Checked:** 3 frames at 0 px (the row, the error, after BACK).

### 6. Statistics graph: Zoom Box, Zoom In / Out, Factors (stat.c, gt_graph.c)
**Was:**
- Zoom > Box and In/Out Factors did nothing.
- In and Out zoomed at once about the middle.

**Now:**
- **Box:** "Select range start point", then "Select range end point". The arrows move 3 px with the coordinates shown, the box is drawn, and the graph is redrawn on it.
- **In / Out:** "Select center position" first, then zoom about it by the factors.
- **Factors:** Graph&Table's popup (the factors are shared, as on the OS).
- The tick spacing is kept, so the grid does not crowd after a zoom.
- Zoom Previous goes back.

**Checked:** 13 frames at 0 px (each prompt, the moved cursor, the box, the result, the factors typed and cancelled), plus BACK out of a Box.

## Known differences (left as they are)
- **Capture Format:** the setting is saved, but SHIFT x10 still writes .bmp whatever it says (the capture code is keys1's).
- **User Name:** the ID line shows zeros (the OS's ID is the unit's own), and the name is not shown at power-off as the OS shows it.
- **Version:** the string is fixed (02.20.0202), not read from the OS.
- **Unverified layouts:** the Reset confirm dialog and the Country popup's four entries were not captured on the emulator (Reset and Country are forbidden there), so their layout follows the manual and the other pages.
- **Regression digits:** values differ from the OS's in the last digits (logistic about the 8th digit, sin about the 10th) because the fits iterate differently. The Save Function format itself is identical.

All of these are lines in ~/dev/cg100/DEVICE-TODO.md where only the real calculator can tell.

## Not done, and why
- **Python:** a full interpreter (a MicroPython port) is out of scope for apps1, as the brief says. It is not a small gap, so nothing was done.
- **Skipped as the brief says:** Base-N, Database (bäsh), Equation repeated roots, and Graph circles/tangents/normals (bäsh).
- **Still missing** (in TODO.md "apps1 remaining" with sizes):
  - G&T Table-with-Graph's half-window Trace/Zoom/Sketch.
  - CSV Load / Save As in the List editor and Matrix tab (needs a file browser).
  - The ANOVA Interaction Plot's Trace and View Window. The audit's "Trace on a test's distribution graph" turned out to be this.
  - The eight whole apps not built.
  - E-CON5 (needs Casio's sensor hardware).
- **Grid Space:** the audit listed it under Graph&Table, but it is a Geometry setting, so there is no gap there.

## Inbox
~/dev/cg100/inbox-apps1.md did not exist at any check (before each step and before finishing), so no notes were acted on.

## North-star trial
- **Followed:** the novice bar, the AQA focus and Casio's look.
- **Where CG100+ cannot do what the OS does:** it says so in one plain line rather than showing an unexplained page, because a novice who picks Español should not be left wondering. I believe this follows the rules rather than strains them.
- **One place the "Casio's look" rule is a poor fit:** Tools > Select keeps its popup open after a pick, as the OS does. It surprised me on the emulator (my next key typed into y1), and a novice may hit the same thing. I matched the OS because a calculator that behaves like the real one is the whole point, but it is a case where copying Casio exactly is not kindest to the novice.
- No rule clearly hurt the novice.

## Commits (branch apps1)
- ec9e3c5 APPS-AUDIT.md
- 5027e62 System
- fd3bce6 Save Function, t Test, G&T box / long rows / Select
- 95e5cef stat Zoom Box / In / Out / Factors, Dimension ERROR
- the report commit
