# REPORT v110fin: Financial (HOME badge F) for CG100+ 2.0.0

Branch v110fin (worktree ~/dev/cg100-addins-v110fin), with main merged up to 055dc6fc (v101geom3). No other repo was touched, so there
are no v110fin branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published; the emulator (cgemu) was only run.
Inbox: one note (22 Dec, faster builds: commit and merge main). Done.

The whole app is built; no follow-up brief is queued. What is still not identical to the OS is under "Left".

## 1. The app

What was wrong: HOME F opened "Coming in a future update".

What changed (new: cgos/src/fin.c the screens, finmath.c the formulas, fin_work.c the working lines, fin_art.c the memorandum's picture):
- **All nine calculations**, each with every Solve for: Simple Interest, Compound Interest, Cash Flow, Amortization, Conversion,
  Cost/Sell/Margin, Days Calculation, Depreciation, Bond Calculation. One memory for each letter, shared by the nine, as on the OS.
- **Setup**: typing, editing, the Date dialog, the list number, and the OS's own error messages.
- **Graph** (and Depreciation's **Table**), Trace, Graph Color, Bond's memorandum and coupon days.
- **Settings**: Payment Point, Number of Days/Year, Interest Paid, Label, Display, with their marks in the status bar.
- **Kept** over an exit: the calculation, each one's Solve for, the values, dates, colour and list.
- **Popups** (measured in Calculate and Financial, so this applies in every app): the page keys, and RIGHT and LEFT on a row with no
  list, now do what the OS does.

With CG100+'s extras only (none of it with SIM_VANILLA=1):
- **Tools > Show Working**, once there is an answer: the lines a student writes for simple and compound interest (amount, start value,
  rate, years), payments, APR, cost and margin, and straight-line depreciation, with money also to 2 d.p.
- An IRR the OS gives up on ("Invalid Setting") is found.
- CATALOG, VARIABLE and the others work while a value is typed.

How it was checked:
- **v1fintest** (new, in run.sh): 2155 of 2168. The scrape's 87 frames are all at 0 px. The rest are frames recorded from OS 02.20 in cgemu:
  every Solve for, errors, typing, dates, tables, graphs, Trace, and 178 random questions. The text cursor and the blinking middle of
  Trace's pointer are masked.
- Compound interest also against the formula worked out to 50 digits; storage, search, all themes with the colour check, Full Screen.
- **The calculator build in cgemu**, key to finished frame:

| | CG100+ | OS |
|---|---|---|
| open the app | 100 ms | 360 ms |
| solve FV | 40 ms | 140 ms |
| solve I% | 60 ms | 160 ms |
| Amortization graph, 360 payments | 120 ms | 480 ms |
| Depreciation graph, 100 years | 120 ms | 620 ms |
| total interest over 9,999 payments | 2.1 s | not finished after 2.5 s |

## 2. Finding it

HOME's cell, and HOME search: COMPOUND INTEREST, SIMPLE INTEREST, SAVINGS, LOAN, MORTGAGE, DEPRECIATION, PROFIT, APR, AER, CALENDAR and more open
the calculation itself; BACK returns to the search. PAYMENT POINT, INTEREST PAID and FINANCIAL DAYS open the setting. They come after every
other row, so no A-level search result moves. No tour line: the cell is on HOME.

## 3. Fixed in the last pass

- **A result date** on the lit row lost its last letter ("(T" for "(TH").
- **The Date dialog**: the lit row's end is right, also behind the box a number is typed in.
- **Depreciation's graph**: some bars were a row out. The scale is now fitted to all 185 of the OS's frames.
- **Amortization's graph**: points placed by the whole number of payments. Points far off the top land at the foot on the OS; copied with the
  + off only, as they mislead.
- **The tests** were hiding some of these: the cursor's mask was too wide, and the theme check of "date" opened the wrong calculation.

## 4. The 2 MiB budget

What was wrong: the app did not fit in the 2 MiB.

What changed: the text of six files not needed for HOME's first frame (Formulas, Solve a Question, CATALOG ...) is kept deflated in the add-in and
unpacked after that frame (lib/coldlink.py, src/coldstr.c; 84 KB as 29 KB). **CGOS.g3a: 2,078,900 B** (18,252 B under 2 MiB).
The giac build does not use this.

**In the merge with v101geom3**: main now link-time-optimises cas*.c and x*.c, which hid five of the six files' text from this and put the merged build
22,616 B over 2 MiB, with no build error. Those files are left out of it (cgos/CMakeLists.txt); v1fintest checks the two lists agree.

How it was checked: v1fintest builds a simulator that reports every function of those files and starts it 15 ways: none runs too early.
In cgemu CATALOG, search and Show Working open normally. **Anyone adding to those files: nothing in them may run before HOME is drawn.**

## 5. Shots (docs/shots/v110fin/, made by cgos/tests/v110finsheets.py; all looked at)

home.png, main1.png, main2.png (every kind of screen), working.png, search.png, vs_os.png (OS beside CG100+), themes.png, fullscreen.png.

## Tests changed

- v101apptest: Financial is built now, not a stub (90 -> 91 checks).
- v110geomtest, v110conictest, v1dynatest: "their settings rows come last" now allows Financial's after them.
- baseline.txt: v1fintest 2155 2168 (new), v101apptest 91 91; none lowered.

## Suites and builds

`cd cgos && tests/run.sh`: **ALL AT BASELINE**, run on the merged code with all builds present.
Calculator builds, 0 errors: CGOS.g3a, CGOS-giac.g3a, the codemap test build.

**Shared folder**: v103powertest writes to one folder (~/dev/cg100/v103power/emu/t) whichever lane runs it. Another lane was running it during
this work, and it failed 2 checks here twice. With a folder of its own (CG_V103_WORK) it passed 42 of 42 three times. Worth giving each lane its own.

## Left (13 of v1fintest's frames)

- 2 (one question, IRR): the OS shows -9.9999999 where the answer is exactly -10. CG100+ shows -10.
- 1 (Bond, YLD): the tenth digit, 9.75537709 here and 9.75537707 on the OS. Worked out to 40 digits it is
  9.7553770934, so CG100+ is right.
- 9 (Bond's graph): in 2, one square is a pixel out; in 7, 1 to 11 pixels where squares overlap.
- 1 (typing 1÷0, then BACK and 4 after the error): the OS puts the 4 before the 0, CG100+ after it.
- The Catalog commands FEATURES.md lists for Calculate (Cmpd_FV( and the like) were not added: they are in the OS image, but Days_Prd( is not in
  Catalog > All > D in cgemu. The other letters were not looked at.
- Not tried on a real calculator: the lines are in ~/dev/cg100/DEVICE-TODO.md.
