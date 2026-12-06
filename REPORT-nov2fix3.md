# REPORT nov2fix3: Lines and Points, and search phrases

Branch nov2fix3, from main at cfb103c. Main already had nov1fix1, nov1fix2, nov1fix3 and nov2fix2
(`git merge-base --is-ancestor nov1fix3 main` passed), so I did not merge anything first.
Inbox: ~/dev/cg100/inbox-nov2fix3.md was missing at every check (start, mid-way, before commit). No notes to act on.

## What changed

### 1. Equation > Lines and Points (new form, Trig Solve's style)
- Fields, in the question's words, all optional: `Point A=`, `Point B=`, `Line 1=`, `Line 2=`.
  - Type a point as `(x,y)`, e.g. (−6,15).
  - Type a line as printed: 5x+3y=15, y=2x−1, x=3. y is ALPHA MINUS. An X typed for x also works.
- How to open it:
  - Equation > Type list > "Lines and Points". It sits after Numerical Methods, with Differential Equation still last.
  - The search (SHIFT CATALOG), for the 2D geometry words (section 2).
- Execute gives answers from whatever is filled. They are exact (fractions, surds) and never cut off: a label too wide goes on its own row. The method lines a student writes follow under the answers on the Result. TOOLS > Show Working shows the same lines.
  - **A and B:**
    - Midpoint=(3, 17), Gradient AB=2/9, Length AB=2√85, Line AB: 2x−9y=−147, Perpendicular bisector: 9x+2y=61.
    - Method lines:
      - "((−6+12)/2, (15+19)/2) = (3, 17)"
      - "m = (19−15)/(12−(−6)) = 2/9"
      - "AB = √(18²+4²) = √340 = 2√85"
      - "y − 15 = 2/9(x + 6)", "2x−9y=−147", "y = 2/9x + 49/3"
      - "m = −1 ÷ 2/9 = −9/2", "y − 17 = −9/2(x − 3)", "9x+2y=61"
    - A vertical or horizontal AB says so, and gives x = … or y = … in place of a gradient.
  - **One line:**
    - Gradient=−5/3; Meets the y-axis at (0, 5); Meets the x-axis at (3, 0).
    - Method lines: "y = −5/3x + 5", "x = 0: 3y = 15, y = 5: (0, 5)", "y = 0: 5x = 15, x = 3: (3, 0)".
    - A vertical line says "no gradient". A line that never meets an axis says so, and so does a line that is an axis.
  - **Two lines** (listed first):
    - If they meet: "The lines meet at (18/11, 25/11)", with "Solve Line 1 and Line 2 together" and the x, y line.
    - If parallel: "The lines are parallel" and "Distance between them=2√34". The method takes P = Line 1's point on the y-axis, then finds the closest point on Line 2, exactly as Q8 does.
    - If both are the same line, it says so.
  - **A point and a line:**
    - Closest point=(10, 11), Distance=2√34.
    - Method lines:
      - "y = −5/3x + 83/3, m = −5/3"
      - "m = −1 ÷ (−5/3) = 3/5"
      - "y − 5 = 3/5x"
      - "3x−5y=−25"
      - "Solve with Line 1: 5x+3y=83", "x = 10, y = 11"
      - "d = √((10−0)²+(11−5)²) = √136 = 2√34"
    - A point already on the line says "A is on Line 1".
    - A vertical or horizontal line uses the horizontal or vertical perpendicular.
- Errors, shown on the field they are about:
  - Nothing filled: "Missing Value / Fill in a point or a line".
  - One point and nothing else: "Missing Value / Fill in a second point or a line".
  - Not a straight line: "Math ERROR / A straight line in x and y, e.g. 5x+3y=15".
  - A point not typed as (x,y): "Syntax ERROR / Type the point as (x,y)".
- Code:
  - `cgos/src/cas_lines.c` (new) holds the maths and the Working lines.
  - `x_eqx.c` has the form, the Result rows (`lines_line`, `add_taught`) and `xq_lines_form()` for search.
  - The form runs no typed command, so no new Catalog item was added.
  - MAXR went from 40 to 64 Result rows, to fit the answers plus their lines.

### 2. Search (catalog.c)
- **Lines and Points comes first** for: midpoint, mid point, coordinates, closest, nearest, y axis, x axis, axis, intercept, intersects, meets, perpendicular, bisector, perpendicular bisector, distance, line, lines, parallel, point on. It is the first screen entry, with those words as its keys.
- **Several words:**
  - A word that misses no longer empties the list.
  - Items are ranked first by how many of the query's words they match, then by the old order within each group.
  - Entries that only say where a screen is (SAY) still come after the commands, inside each group.
  - A one-word search gives the same order as before.
- **Filler words are ignored** unless the query is all filler: of, the, to, a, an, in, on, is, by, that, which, value(s), exact(ly), find, show, fully, justify, smallest, positive, only, first, three, given, your, answer, hence, and the old and, for, with.
- **Words added to keys:**
  - Arithmetic Series: "common difference".
  - Binomial Expansions: "ascending powers".
  - Sign Change: "lies".
  - Tangent to y=f(x): "equation curve".
- **Kept out of these searches** (a `hide` table: the words that set each rule off, and the words that keep the items):
  - vdist(), vmeet(), vpar(), vpgram() are out of the 2D words. They stay when a vector, plane, 3D, skew, direction or position word is there: "perpendicular vector" still finds vdist().
  - linmodel() is out of "intercept" (it stays for log, model, linear).
  - ∫(,,) is out of "area" (it stays for integral, integration).
  - Sum() and CellSum() are out of "sum" (they stay for list, cell, spreadsheet).
  - No stats or mechanics entry was hidden for its own words.
- **topic_first** (area → integrate()) now works on any word of the query, so "exact area" works too.
- **Removed:** the "Distance, closest point" entry ("Two points: no screen yet …").
- **Renamed:** the two "Tangent, Normal" entries are now "Tangent to y=f(x)" and "Tangent: parametric curve".

## Keys (from HOME, SIM_APP=os, + on, Degree)
- Q8a(i), step 1: `1 SHIFT CATALOG {y axis} EXE EXE EXE 5 XTT PLUS 3 ALPHA MINUS SHIFT LPAR 1 5 EXE EXE EXE`. The two EXEs skip Point A and Point B; after the line, EXE goes to Line 2, EXE to Execute, EXE runs. Result: "Gradient=−5/3, Meets the y-axis at (0, 5), Meets the x-axis at (3, 0)".
- Q8a(i), step 2 and Q8a(ii): `1 SHIFT CATALOG {closest} EXE LPAR 0 COMMA 5 RPAR EXE EXE 5 XTT PLUS 3 ALPHA MINUS SHIFT LPAR 8 3 EXE EXE EXE`. Result: Closest point=(10, 11), Distance=2√34, with the lines above (k=2).
  - Typed straight after step 1 in the same session (HOME, then the search), the new line replaces the old Line 1 and the result is the same.
- Q8 with both lines at once: `1 SHIFT CATALOG {parallel} EXE EXE EXE <L1> EXE <L2> EXE EXE`. Result: "The lines are parallel", "Distance between them=2√34", from P=(0, 5) to (10, 11).
- Jun23 Q9a: `1 SHIFT CATALOG {midpoint} EXE LPAR MINUS 6 COMMA 1 5 RPAR EXE LPAR 1 2 COMMA 1 9 RPAR EXE EXE EXE EXE`. Result: (3, 17) and 9x+2y=61.
- The Working: TOOLS EXE on any Result.

## Tests
- **New: tests/nov2fix3test.py, 81/81** (added to baseline.txt).
  - The Lines and Points paths above, plus meet, vertical, point on the line, surds, and the three errors. It checks the Result text, the lines after scrolling the Result, and the Working.
  - The first search result for every query in items 1 and 2.
  - What is gone, and what each removed item still has its own words for.
  - Every search row is shown in full, with no "…", over 38 searches.
  - The Tangent popup is shown in full.
  - With + off: the Equation types are Casio's three, UP wraps to Solver, and the Catalog is Casio's.
- **Rewritten:**
  - pfix4test: TANGENT expects the new names and not "Tangent, Normal". CLOSEST expects Lines and Points and not "Distance, closest point" or vdist. Same case count, 106/106.
  - tpl1test: "UP from Simultaneous wraps to the last extra" now needs 5 DOWNs (one more type). 141/141.
- **Re-recorded frames**, each because the Equation type list has one more row:
  - The list's scroll bar thumb is now 3/9 of its height, not 3/8.
  - Lines and Points appears above Differential Equation in the frames that scroll to the bottom.
  - The popups are drawn over that list, so they change too.
  - Frames:
    - tpl1test: type list Trig Solve lit, type list last row lit, circle popup, numerical popup.
    - homes3test: type list Differential Equation lit, DE popup.
    - ux9test: equation type list, equation type list down.
  - pfix4test: search TANGENT (new names), TANGENT EXE (the popup title is the new name), CLOSEST (the new entry).
  - I looked at the new type list and DE popup frames.
- **tests/run.sh:** every suite at or above baseline.
  - homes4test is 368/368 against a baseline of 367/367. That was already so on main; I left its baseline alone.
  - puttest was 19/19 until `./build.sh cgos` made CGOS.g3a, then 20/20, as the memory note says.
- **Calculator build:** `PATH=$HOME/dev/cgdoom-cg100/toolchain/bin:$PATH ./build.sh cgos` built CGOS.g3a with 0 errors and no warnings from the changed files.

## NOT VERIFIED
- Not run on the real calculator (no calc or USB, as the brief says). The form uses only screens and drawing already in use. MAXR 64 adds about 2 KB of static rows.
- The emulator has no CG100+, so there was no Casio comparison beyond the + off checks.
- Lines with letters in them (e.g. kx+3y=5) are refused ("A straight line in x and y"), not solved. AQA sometimes asks "find k" for a line through a point; that still goes through Solve.

## Left
- "fully justify" still gives No Match, because both words are filler and no entry has "justify". The brief listed it as failing but gave no tool to route it to.
- "line" still lists linmodel() after Lines and Points and Tangent; the brief removes linmodel() only from "intercept".
- Search results for long multi-word queries now include items that match only one word, lower down. This is by design, but the lists are longer.
- In the Result's small-font lines, a point after a colon shows as "(10,11)" without the space; the answers show "(10, 11)".
- Rule trial: rule 3 (fields named in the question's words) worked well here. "Point A=" / "Line 1=" match AQA's wording, and the Result labels use "meets the y-axis", "closest point" and "perpendicular bisector", as the papers do.
