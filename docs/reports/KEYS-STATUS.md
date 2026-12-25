# KEYS-STATUS (keys1, v110keys)

Each rule of ~/dev/cg100/KEYS.md (627, from the fx-CG100 v2.20 User's Guide), with its status on CG100+ after v110keys (23 Dec 2026). "L" is the line in KEYS.md.

| Status | Rules | Meaning |
|---|---:|---|
| ok | 217 | holds: the same screens as OS 02.20 for its key sequences, or a named test covers it |
| fixed | 100 | was missing or wrong, changed in keys1 (11) or v110keys (89), with a test |
| suite | 256 | in an app built after keys1: its suite compares the app with the OS's frames; the rules were not counted one by one |
| open | 0 | |
| n/a | 54 | Exam Mode, E-CON5, and what is not in CG100+ |

The key sequences and the OS's frames are in cgos/tests/v110keys_ref, read by cgos/tests/v110keystest.py: every one that was
wrong, and one for every other rule. What is still different is in REPORT-v110keys.md, "Left".

Only a real calculator can confirm the capture file, BFile_Folder, held DEL's timing and the clipboard on the device: ~/dev/cg100/DEVICE-TODO.md.

## The key chart (every SHIFT and ALPHA legend, read from the emulator's keyboard)

| Key | SHIFT | in CG100+ | ALPHA | in CG100+ |
|---|---|---|---|---|
| x,θ,T | → (store) | ok | A | ok |
| a b/c | mixed fraction | ok | B | ok |
| √ | ⁿ√ | ok | C | ok |
| x^ | log_a | ok | D | ok |
| x² | log | ok | E | ok |
| EXP (e^) | ln | ok | F | ok |
| , | : | ok | G | ok |
| sin / cos / tan | sin⁻¹ / cos⁻¹ / tan⁻¹ | ok | H / I / J | ok |
| ( | = | ok | K | ok |
| ) | (none) | | L | ok |
| 7 / 8 / 9 | π / ∠ / i | ok | M / N / O | ok |
| DEL | INS | ok | | |
| AC | OFF | ok (INP1, PWR1) | | |
| 4 / 5 / 6 | [ / ] / (none) | ok | P / Q / R | ok |
| × / ÷ | (none) | | S / T | ok |
| 1 / 2 / 3 | r / θ / (none) | ok | U / V / W | ok |
| + | ° ' " | ok | X | ok |
| − | (−) | ok | Y | ok |
| 0 | CLIP | **fixed** (was nothing) | Z | ok |
| . | PASTE | **fixed** (was nothing) | space | ok |
| ×10^x | CAPTURE | **fixed** (was nothing) | " | ok |
| FORMAT | ⟳ (S⇔D / the Format menu) | **fixed** (was nothing) | Ans | ok |
| EXE | ≈ | ok | | |
| ALPHA | A-LOCK | ok | | |

## Totals

## General (all apps)

### Read This First / Key Operations
- [x] **fixed** L40: SHIFT + key — accesses the green function printed above-left of the key (fx-CG100) — (Read This First § Key Operations)  
  _SHIFT 0 (CLIP), SHIFT . (PASTE), SHIFT x10 (CAPTURE) were missing; SHIFT FORMAT did nothing; every other SHIFT legend checked in the sim (keys1test, KEYS-STATUS "key chart" below)_
- [x] **ok** L41: ALPHA + key — accesses the orange letter printed above-right of the key (fx-CG100) — (Read This First § Key Operations)  
  _every ALPHA legend checked in the sim: A-Z, space (.), " (x10), Ans (FORMAT)_
- [x] **ok** L42: OK / EXE — same operation where either is shown; OK selects or applies a setting, EXE executes a calculation — (Read This First § Key Operations)  
  _screen suites_
- [x] **ok** L43: UP / DOWN / LEFT / RIGHT — move the cursor or highlighting ("cursor keys") — (Read This First § Key Operations)  
  _screen suites_
- [x] **ok** L44: AC — interrupts an internal calculation while the rotating enzan icon is shown, without waiting for completion — (Read This First § General Precautions for All Applications)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _v200stop: AC stops the long work of every app with "Break" and the ring turns meanwhile; 17 frames of OS 02.20 (REPORT-v200stop.md)_

### HOME / Get Started screen
- [x] **ok** L47: SETTINGS (on HOME) — opens the "Get Started" screen — (Read This First § Calculator “Get Started” Screen)  
  _v110keys: 2 key sequences against OS 02.20, built in v1apps_
  _measured: SETTINGS on HOME opens a full-screen "Website" page (a QR code, "ID: 00000000" on the emulator); CG100+ does nothing. Needs the calculator's ID and a QR encoder (tests/keys1_ref/gen-get-started.png); in TODO.md "keys1 remaining"_
- [x] **ok** L48: LEFT / RIGHT (on Get Started) — adjust display brightness; shared with System app Display Settings — (Read This First § Calculator “Get Started” Screen)  
  _v110keys: 56 key sequences against OS 02.20, built in v1apps_
  _measured: SETTINGS on HOME opens a full-screen "Website" page (a QR code, "ID: 00000000" on the emulator); CG100+ does nothing. Needs the calculator's ID and a QR encoder (tests/keys1_ref/gen-get-started.png); in TODO.md "keys1 remaining"_
- [x] **ok** L49: BACK (on Get Started) — returns to HOME — (Read This First § Calculator “Get Started” Screen)  
  _v110keys: 2 key sequences against OS 02.20, built in v1apps_
  _measured: SETTINGS on HOME opens a full-screen "Website" page (a QR code, "ID: 00000000" on the emulator); CG100+ does nothing. Needs the calculator's ID and a QR encoder (tests/keys1_ref/gen-get-started.png); in TODO.md "keys1 remaining"_
- [x] **ok** L50: HOME — displays the HOME screen — (Basic App Operations § Starting Up an Application)  
  _screen suites_

### Basic App Operations / Starting an app
- [x] **ok** L53: UP / DOWN then OK (on HOME) — moves highlight to an app icon and starts it — (Basic App Operations § Starting Up an Application)  
  _screen suites_
- [x] **ok** L54: number key (on HOME) — starts the app whose icon shows that number in its upper-right corner — (Basic App Operations § Starting Up an Application)  
  _checked in the sim (HOME 4: Statistics; the A key: the app with A)_
- [x] **ok** L55: letter key (on HOME) — starts the app whose icon shows that letter in its upper-right corner; manual shows "press X A" for the A case — (Basic App Operations § Starting Up an Application) [ambiguous glyph, see Appendix]  
  _checked in the sim (HOME 4: Statistics; the A key: the app with A)_

### Basic App Operations / Tabs
- [x] **ok** L58: NEXTTAB — moves to the next tab to the right (sequential-type apps stop at the last tab; cyclic-type apps wrap) — (Basic App Operations § Using Tabs)  
  _screen suites_
- [x] **ok** L59: PREVTAB — moves to the tab on the left (sequential-type stops at the first tab) — (Basic App Operations § Using Tabs)  
  _screen suites_
- [x] **ok** L60: D (while a graph is shown) — hides the tabs to expand the display area — (Basic App Operations § Using Tabs)  
  _any key on the Graph tab hides the tabs (gt_graph_full, measured before; gt suites)_
- [x] **ok** L61: U (when tab-hidden icon shown in status bar) — shows hidden tabs — (Basic App Operations § Using Tabs)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _which key shows the hidden tabs again: not checked_

### Basic App Operations / Text input and editing
- [x] **ok** L64: SHIFT + DEL (INS) — toggles insert and overwrite input modes — (Basic App Operations § App Alpha Character and Numeric Input)  
  _checked in the sim (calc INS, ARR1 tests)_
- [x] **ok** L65: ALPHA + key — enters the single alpha character printed in orange (fx-CG100) — (Basic App Operations § App Alpha Character and Numeric Input)  
  _every ALPHA legend checked in the sim: A-Z, space (.), " (x10), Ans (FORMAT)_
- [x] **ok** L66: SHIFT + ALPHA (Q) — alpha-locks the keys (status bar shows lock icon) — (Basic App Operations § App Alpha Character and Numeric Input)  
  _checked in the sim; the icon now shows on every screen (fixed: popups, HOME, Graph&Table had none)_
- [x] **ok** L67: ALPHA (while alpha-locked) — unlocks alpha lock — (Basic App Operations § App Alpha Character and Numeric Input)  
  _checked in the sim; the icon now shows on every screen (fixed: popups, HOME, Graph&Table had none)_
- [x] **fixed** L68: SHIFT + $ (0 key) — starts copy/cut range selection (clipboard icon shows until OK in step 4) — (Basic App Operations § App Alpha Character and Numeric Input)  
  _new: CLIP, the Clipboard popup, PASTE (keys1test calc-clip-*, gt-clip-*)_
- [x] **fixed** L69: OK (during range selection) — opens menu with [Copy] / [Cut] — (Basic App Operations § App Alpha Character and Numeric Input)  
  _new: CLIP, the Clipboard popup, PASTE (keys1test calc-clip-*, gt-clip-*)_
- [x] **fixed** L70: SHIFT + . (%) — pastes clipboard data at the input cursor — (Basic App Operations § App Alpha Character and Numeric Input)  
  _new: CLIP, the Clipboard popup, PASTE (keys1test calc-clip-*, gt-clip-*)_
- [x] **ok** L71: CATALOG > [All] > [Symbol] — accesses symbols not in an A-Z group — (Basic App Operations § App Alpha Character and Numeric Input)  
  _the Catalog has the Symbol group (catalog.c)_

### Basic App Operations / Menus and dialogs
- [x] **ok** L74: SETTINGS — opens the Settings menu for the current app — (Basic App Operations § S Settings Menu (Changing App Settings))  
  _screen suites_
- [x] **ok** L75: OK (on a Settings switch row) — toggles the switch between Off and On — (Basic App Operations § S Settings Menu (Changing App Settings))  
  _screen suites_
- [x] **ok** L76: VARIABLE — opens the Variable menu (Alpha, Function, Vector, Matrix, List) for inserting a variable — (Basic App Operations § V Variable Menu (Inputting a Variable into a Calculation or Expression))  
  _screen suites_
- [x] **ok** L77: CATALOG — opens the Catalog menu (Python / Base-N: app-specific catalog) — (Basic App Operations § C Catalog Menu (Inputting Functions and Commands))  
  _screen suites_
- [x] **ok** L78: TOOLS — opens the Tools menu; items depend on the current app/tab — (Basic App Operations § T Tools Menu (Displaying Operation Options))  
  _screen suites_
- [x] **ok** L79: TOOLS (on highlighted menu row showing tools icon) — shows operation options for that line — (Basic App Operations § T Tools Menu (Displaying Operation Options))  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **fixed** L80: SHIFT + FORMAT — opens the Format menu (changes display format of results and cell details) — (Basic App Operations § F Format Menu (Changing the Display Format))  
  _SHIFT FORMAT opens the Format menu (measured, 0 px) / toggles under FORMAT Key: Format Menu (keys1test calc-shift-format-*)_
- [x] **ok** L81: UP / DOWN then OK — selects a menu or dialog item — (Basic App Operations § Menu and Dialog Operations (Using Option Numbers))  
  _screen suites_
- [x] **ok** L82: number key / letter key — selects the item with that number/letter to its left (Option Numbers) — (Basic App Operations § Menu and Dialog Operations (Using Option Numbers))  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L83: letter key A-L (without ALPHA) — selects options A through L; M-Z need ALPHA first — (Basic App Operations § Menu and Dialog Operations (Using Option Numbers)) [glyph ambiguity, see Appendix]  
  _v110keys: 19 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L84: SETTINGS > [Show Option Numbers] (On/Off) — when Off, number/letter keys do not select menu items — (Basic App Operations § Menu and Dialog Operations (Using Option Numbers))  
  _Settings has the row (settingstest)_
- [x] **ok** L85: number/letter keys on a numeric-entry setting row — open input dialog instead of Option Number operation (Option Numbers dimmed) — (Basic App Operations § Menu and Dialog Operations (Using Option Numbers))  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **fixed** L86: SHIFT + k (&) — captures the screen to "Capt01"–"Capt20"; shows "Not Capt" when capture is not possible — (Basic App Operations § Using the Screen Capture Function)  
  _new: the box, Capt\CaptNN.bmp (keys1test gen-capt-*); the file on a real calculator: DEVICE-TODO_
- [x] **ok** L87: HOME > System > RESTART — restarts after confirming OK; data in memory retained (unfinished edits may be lost) — (Basic App Operations § Before Assuming Malfunction)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **fixed** L88: HOME > System > [Initialize] (step 2/3) — deletes Main Memory data and resets settings; user must confirm with OK — (Basic App Operations § Before Assuming Malfunction)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked_

### Settings menu (general items)
- [x] **ok** L91: FORMAT (toggle mode) — each press toggles result between fraction/π form and decimal form — (Settings Menu Details § FORMAT Key (General))  
  _calctest (UX4)_
- [x] **fixed** L92: FORMAT (Format Menu mode) — opens the Format menu; SHIFT + FORMAT toggles fraction/π and decimal — (Settings Menu Details § FORMAT Key (General))  
  _SHIFT FORMAT opens the Format menu (measured, 0 px) / toggles under FORMAT Key: Format Menu (keys1test calc-shift-format-*)_
- [x] **ok** L93: k key (setting "x10 Square W (Power)") — k produces the same input as / 10 g — (Settings Menu Details)  
  _ez1test (x10 Key setting)_
- [x] **ok** L94: k key (setting "x10 (Sci)" or "x10Square(Sci)") — k inputs the Sci Notation x10 function (a x10 n) — (Settings Menu Details)  
  _ez1test (x10 Key setting)_
- [x] **ok** L95: OK (Dyna Graph Looping switch) — toggles Looping On (draw until AC) / Off (return to Setup after 10 iterations) — (Settings Menu Details § Looping (Dyna Graph))  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L96: AC (Dyna Graph, Looping On) — stops continuing drawing — (Settings Menu Details § Looping (Dyna Graph))  
  _v110keys: 1 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L97: NEXTTAB (on Graph&Table Function tab) — starts a graph draw; the View Window dialog does not appear — (Settings Menu Details § Locus (Dyna Graph))  
  _Show V-Win Settings (gt suites)_

### Catalog menu
- [x] **ok** L100: CATALOG — opens the Catalog menu (all functions, commands, app variables, symbols) — (Catalog Menu Details § Catalog Menu Details)  
  _screen suites_
- [x] **ok** L101: letter key (A-Z) in CATALOG > [All] — lists items beginning with that letter — (Catalog Menu Details § Category Grouped Item List)  
  _screen suites_
- [x] **ok** L102: CATALOG > [All] > [Symbol] — accesses symbols outside the A-Z groups — (Catalog Menu Details § Catalog Menu Details)  
  _the Catalog has the Symbol group (catalog.c)_
- [x] **ok** L103: CATALOG > History (Pin) — opens input history (up to 10 recent Catalog entries) — (Catalog Menu Details § Using Input History)  
  _the Catalog's History (Pin) (catalog.c)_
- [x] **ok** L104: TOOLS (on a history item) — pins the item (pin shown left of item, moved to top next time) — (Catalog Menu Details § Pinning Input History)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L105: TOOLS (on a pinned history item) — unpins the item — (Catalog Menu Details § Pinning Input History)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L106: CATALOG (in Python or Base-N app) — shows that app's own Catalog menu — (Catalog Menu Details § Catalog Menu Details)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **fixed** L109: implied: NEXTTAB/PREVTAB on the last/first tab of a sequential app does nothing (no wrap-around) — (implied)  
  _v110keys: 14 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L110: implied: pressing AC while a Settings numeric input dialog is open cancels the dialog without changing the value — (implied)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **ok** L111: implied: the Get Started brightness set with LEFT/RIGHT persists after BACK returns to HOME — (implied)  
  _v110keys: 1 key sequences against OS 02.20, built in v1apps_
  _measured: SETTINGS on HOME opens a full-screen "Website" page (a QR code, "ID: 00000000" on the emulator); CG100+ does nothing. Needs the calculator's ID and a QR encoder (tests/keys1_ref/gen-get-started.png); in TODO.md "keys1 remaining"_
- [x] **ok** L112: implied: a successful screen capture does not interrupt the current operation — (implied)  
  _measured: a key pressed during the box is kept and acts after it (capture.c os_capture_hold)_

## Calculate

### Calculation tab — entering and executing
- [x] **ok** L117: HOME > Calculate — opens the app; cursor sits at far left of the input box — (Calculate App § Starting a Calculation)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L118: EXE — executes the formula; result appears on next line, right-justified — (Calculate App § Starting a Calculation)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L119: AC — clears the calculation being entered — (Calculate App § Basic Calculation Operations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L120: AC (cursor at far left of an empty input line) — clears all Calculation tab contents — (Calculate App § Basic Calculation Operations)  
  _measured: AC on an empty line asks Delete All? (sim the same)_
- [x] **ok** L121: ALPHA + FORMAT (printed "(Ans)") — inserts the Ans variable — (Calculate App § Using the Latest Calculation Result (Ans)) [glyph ambiguity, see Appendix]  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L122: / * + - (first key of a new calculation) — inserts Ans then that operator — (Calculate App § Using the Latest Calculation Result (Ans))  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L123: g or i — automatically enters Ans — (Calculate App § Using the Latest Calculation Result (Ans)) [glyph names unknown]  
  _checked in the sim (keys1, MATHLOG)_
- [x] **fixed** L124: function taking an argument typed right after (e.g. nPr, n!) — automatically enters Ans before it — (Calculate App § Using the Latest Calculation Result (Ans))  
  _v110keys: 16 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **ok** L125: SHIFT + EXE (J) — in place of EXE, shows the result in decimal form — (Calculate App § Scientific Function Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L126: SHIFT + X (→) — store arrow (for "5 → A") — (Calculate App § Using Alpha Variables) [examples]  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L127: X — inputs lower-case x (alpha variable X) — (Calculate App § Using Alpha Variables)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L128: ALPHA + + (printed "X") — inputs upper-case X; same variable as x in Vct/Mat notation — (Calculate App § Vector Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L129: ALPHA + X (A) — inputs alpha variable A — (Calculate App § Using Alpha Variables)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L130: SHIFT + 4 "[" and SHIFT + 5 "]" — brackets used for list, vector and matrix entry — (Calculate App § List Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L131: SHIFT + 7 (π), SHIFT + 8 (∠), SHIFT + 9 (i) — enter π, angle sign and imaginary unit — (Calculate App § Complex Number Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L132: SHIFT + v (sin-1) — inverse sine — (Calculate App § Scientific Function Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L133: SHIFT + i (log) — logarithm (base 10) — (Calculate App § Scientific Function Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L134: SHIFT + N (ln) — natural logarithm — (Calculate App § Scientific Function Calculations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L135: SHIFT + (-) (M) — negative sign for a number such as -8 — (Calculate App § Basic Calculation Operations)  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L136: e — fraction template (a b/c); SHIFT + e (B) — mixed-number template (as used in the 1 1/2 example) — (Calculate App § Example Calculations) [mixed-number mapping inferred from example]  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L137: j — square root (as in 2/√2 example) — (Calculate App § Scientific Function Calculations) [inferred from example]  
  _checked in the sim (keys1, MATHLOG)_
- [x] **ok** L138: k — per SETTINGS > k key setting: Power = inputs "×10□"; Sci Notation x10 = inputs x10 function; x10Square(Sci) (initial default) = inputs x10 function with a and n args — (Calculate App § Calculations with Powers of 10 (Using the k Key))  
  _ez1test (x10 Key: the three settings)_
- [x] **ok** L139: k (x10Square(Sci) default) — inserts parentheses automatically around the operands — (Calculate App § Calculations with Powers of 10 (Using the k Key))  
  _ez1test (x10 Key: the three settings)_
- [x] **ok** L140: CATALOG — opens the Catalog menu of built-in functions — (Calculate App § Scientific Function Calculations)  
  _checked in the sim (keys1, MATHLOG)_

### Calculation tab — result display
- [x] **ok** L143: FORMAT (setting FORMAT Key = Decimal, initial default) — each press toggles result between standard (fraction/π) and decimal — (Calculate App § Toggling Calculation Results between Standard (Fraction, π, Form) and Decimal)  
  _calctest_
- [x] **fixed** L144: SHIFT + FORMAT — opens the Format menu (when FORMAT Key = Decimal) — (Calculate App § Changing the Display Format of Calculation Results (Format Menu))  
  _SHIFT FORMAT: the Format menu (measured, 0 px)_
- [x] **fixed** L145: SHIFT + FORMAT (setting FORMAT Key = Format Menu) — toggles standard/decimal; FORMAT alone opens Format menu — (Settings Menu Details § FORMAT Key (General))  
  _SHIFT FORMAT toggles under FORMAT Key: Format Menu_
- [x] **ok** L146: Format menu > Standard (π) / Decimal — switches standard vs decimal; conversion to standard needs SETTINGS > π Result > On — (Calculate App § Changing the Display Format of Calculation Results (Format Menu))  
  _calctest_
- [x] **ok** L147: Format menu > Fraction change — switches mixed fraction and improper fraction; converts decimal to fraction where possible — (Calculate App § Changing the Display Format of Calculation Results (Format Menu))  
  _measured through SHIFT FORMAT (keys1test calc-shift-format-2, -sexa)_
- [x] **ok** L148: Format menu > Sexagesimal — shows result as degrees/minutes/seconds — (Calculate App § Changing the Display Format of Calculation Results (Format Menu))  
  _measured through SHIFT FORMAT (keys1test calc-shift-format-2, -sexa)_
- [x] **fixed** L149: Format menu > ENG Notation / Reverse ENG Notation — shifts decimal point by 3 places (exponent down / up 3) — (Calculate App § Changing the Display Format of Calculation Results (Format Menu))  
  _v110keys: 18 key sequences against OS 02.20, wrong before, fixed_
  _not checked_

### Calculation tab — history
- [x] **ok** L152: UP / DOWN — highlight a calculation history line — (Calculate App § Using Calculation History)  
  _calctest_
- [x] **ok** L153: LEFT / RIGHT (on highlighted history line) — puts cursor in the line to edit — (Calculate App § Using Calculation History)  
  _calctest_
- [x] **ok** L154: EXE (after editing a history line) — recalculates that line and all subsequent lines — (Calculate App § Using Calculation History)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **fixed** L155: OK (on highlighted numeric result line of history) — copies the result line to clipboard — (Calculate App § Using Calculation History)  
  _OK on a result also copies it (keys1test calc-result-ok-copies)_
- [x] **ok** L156: OK (on vector/matrix/list result line) — displays the Ans window instead of copying — (Calculate App § Using Calculation History)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L157: TOOLS > [Delete Line] (on calc or result line of a set) — deletes that history set — (Calculate App § Using Calculation History)  
  _calctest_
- [x] **ok** L158: TOOLS > [Delete All] — clears calculation history — (Calculate App § Using Calculation History)  
  _calctest_
- [x] **ok** L159: TOOLS > [Prime Factorization] (on history result line) — prime-factorizes that number — (Calculate App § Prime Factorization)  
  _calctest_
- [x] **ok** L160: BACK or AC (in Prime Factorization dialog) — closes it — (Calculate App § Prime Factorization)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked_

### Calculate — tabs and Ans window
- [x] **ok** L163: NEXTTAB (Calculation tab) — moves to the Vector tab — (Calculate App § Vector Calculations)  
  _calctest_
- [x] **ok** L164: PREVTAB (Calculation tab) — moves to the Matrix tab (tabs cycle) — (Calculate App § Matrix Calculations)  
  _calctest_
- [x] **fixed** L165: BACK (in Ans window) — returns to the Calculation tab — (Calculate App § Using the Vector Tab)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L166: result of 256 bytes or more — shown in the Ans window instead of the result line — (Calculate App § Using the Vector Tab)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked_

### Vector tab
- [x] **fixed** L169: VARIABLE > [Vector] > [Vct A] — inserts vector variable — (Calculate App § Vector Calculations)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **ok** L170: TOOLS > [Dimension] (on highlighted vector variable) — opens dimension dialog — (Calculate App § Vector Calculations)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L171: EXE (in dimension dialog) — confirms each number entered (e.g. 1 EXE 2 EXE) — (Calculate App § Vector Calculations)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L172: OK (in dimension dialog) — confirms the dimension — (Calculate App § Vector Calculations)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L173: BACK or OK (after element entry) — returns to the Vector list — (Calculate App § Vector Calculations)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **fixed** L174: TOOLS > [m×n] (Calculation tab) — opens matrix/vector template dialog — (Calculate App § Vector Calculations)  
  _v110keys: 15 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L175: TOOLS > [Delete] (highlighted vector variable) — deletes its contents — (Calculate App § Vector Calculations)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L176: TOOLS > [Delete All] — deletes all vector variable contents — (Calculate App § Vector Calculations)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked_

### Matrix tab
- [x] **fixed** L179: VARIABLE > [Matrix] > [Mat A] — inserts matrix variable — (Calculate App § Matrix Calculations)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **ok** L180: TOOLS > [Dimension] (highlighted matrix variable) — opens dimension dialog — (Calculate App § Matrix Calculations)  
  _v110keys: 7 key sequences against OS 02.20, as the OS_
  _not checked_
- [x] **ok** L181: TOOLS > [CSV] > [Load] — loads a CSV file into highlighted matrix variable — (Calculate App § Matrix Calculations)  
  _v110keys: 11 key sequences against OS 02.20, built in v1apps_
  _CSV files are not read or written yet (matrix_ui.c); in TODO.md "keys1 remaining"_
- [x] **ok** L182: TOOLS > [CSV] > [Save As] — saves highlighted matrix to CSV — (Calculate App § Matrix Calculations)  
  _v110keys: 11 key sequences against OS 02.20, built in v1apps_
  _CSV files are not read or written yet (matrix_ui.c); in TODO.md "keys1 remaining"_
- [x] **fixed** L183: TOOLS > [Delete] / [Delete All] — clears matrix contents — (Calculate App § Matrix Calculations)  
  _v110keys: 10 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L184: TOOLS > [Row Operation] > [Swap] / [*Row] / [*Row+] / [Row+] — row operations — (Calculate App § Matrix Calculations)  
  _v110keys: 23 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L185: TOOLS > [Row] > [Delete] / [Insert] / [Add] — delete highlighted row; insert before; add after — (Calculate App § Matrix Calculations)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L186: TOOLS > [Column] > [Delete] / [Insert] / [Add] — delete highlighted column; insert before; add after — (Calculate App § Matrix Calculations)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked_
- [x] **fixed** L187: TOOLS > [Edit] (highlighted cell) — edits the cell — (Calculate App § Matrix Calculations)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked_

### List tab
- [x] **ok** L190: VARIABLE > [List] > [List 1] — inserts list variable — (Calculate App § List Calculations)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L191: CATALOG > [Statistics] > [{ }] — starts list entry; elements separated by the ` (comma) key — (Calculate App § List Calculations)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L192: CATALOG > [Unit Conversions] > category > unit — inserts the unit conversion; then EXE — (Calculate App § Unit Conversions)  
  _v110keys: 7 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **ok** L195: implied: AC on a history set in Ans window or dialog closes it without changing data — (implied)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L196: implied: OK on a list/vector/matrix history line does not copy anything to clipboard — (implied)  
  _v110keys: 1 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L197: SETTINGS > π Result (change) — clears calculation history — (Calculate App § Using Calculation History)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L198: implied: SHIFT + EXE result toggling is one-shot (does not change the FORMAT setting) — (implied)  
  _v110keys: 26 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L199: implied: pressing the operator key in the middle of a calculation does not insert Ans — (implied)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

## Graph&Table

### Function tab — entering and drawing
- [x] **ok** L204: HOME > Graph&Table — opens the app — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L205: X — inputs the variable x (for the function type chosen) — (Graph&Table App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L206: NEXTTAB (Function tab) — displays the View Window menu before drawing; OK on the Draw button then draws on the Graph tab — (Graph&Table App)  
  _measured: View Window the first time (keys1, emulator)_
- [x] **fixed** L207: OK (on highlighted Draw button) — draws the graph on the Graph tab — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L208: PREVTAB (Function tab) — goes to the Table tab; OK on the Display Table button does the same — (Graph&Table App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L209: NEXTTAB or BACK (Graph tab, Table tab) — returns to the Function tab — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L210: U (Function tab) — always highlights the first line; then OK opens the Setup menu — (Graph&Table App)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L211: OK (on highlighted Function line) — selects the line for input — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L212: TOOLS > [Change Symbol] — changes the sign (e.g. to <) of an inequality line — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L213: TOOLS > [Linear Equation (templates)] > [ax+by+c=0] — enters a linear template; EXE confirms each value; OK confirms — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L214: TOOLS > [Built-In Function] > [y=Ax^2+Bx+C] — inserts built-in function — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L215: LEFT / RIGHT / EXE (on a highlighted function line) — puts cursor in the entry for editing — (Graph&Table App)  
  _v110keys: 11 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L216: key of a number or letter (on highlighted function line) — re-inputs that entry — (Graph&Table App)  
  _ez3test, keys1test gt-alpha-row_
- [x] **ok** L217: BACK (while editing, before EXE) — cancels the edit without change — (Graph&Table App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L218: EXE (after editing) — finalizes the edit — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L219: DEL (on highlighted line) — deletes the function in that line — (Graph&Table App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L220: TOOLS > [Delete] > [Delete Formula] — deletes highlighted function — (Graph&Table App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L221: AC (on Function tab, highlighted line) — deletes all functions — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L222: TOOLS > [Delete] > [Delete All] — deletes all functions — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L223: TOOLS > [Line Style] — opens line style list — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L224: TOOLS > [Line Color] — opens line colour list — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L225: TOOLS (on an input function line) — shows menu with [Select] highlighted — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L226: BACK (Tools menu open) — closes the Tools menu — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Graph tab
- [x] **ok** L229: PREVTAB or BACK (Graph tab) — returns to Function tab — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L230: NEXTTAB or OK (on highlighted Graph button) — opens View Window menu (when Show V-Win Settings on) — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L231: SETTINGS > [Show V-Win Settings] — turn Off to stop View Window menu appearing on Graph tab — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L232: D (on Graph tab) — hides the tab bar to expand the graph window — (Graph&Table App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L233: U — shows the tab again — (Graph&Table App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L234: OK, AC, or almost any other key — hides the tab (manual: "You can hide the tab by pressing OK, AC, or almost any other key") — (Graph&Table App § Showing and Hiding Tabs)  
  _measured: almost any key hides the tabs_
- [x] **ok** L235: LEFT / RIGHT / UP / DOWN (Graph tab) — cursor keys move the graph view/pointer — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L236: + — zooms in — (Graph&Table App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L237: - — zooms out — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L238: TOOLS > [View Window] — opens the View Window menu — (Graph&Table App)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L239: TOOLS > [Zoom] — opens Zoom submenu — (Graph&Table App)  
  _v110keys: 10 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L240: TOOLS > [Zoom] > [Zoom Box] — then OK at one vertex and OK at the opposite vertex — (Graph&Table App)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L241: TOOLS > [Zoom] > [Zoom Integer] — then OK on the coordinate to centre — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L242: TOOLS > [Zoom] > [Zoom In/Out Factors] — sets ratio used by zoom in/out — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L243: TOOLS > [Pan] — then cursor keys to move; OK to grab and to release; BACK to finish — (Graph&Table App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L244: TOOLS > [Fade I/O] — LEFT / RIGHT adjust background image opacity; BACK finishes — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L245: TOOLS > [Graph Solve] > [Root] — UP / DOWN choose graph, OK selects; LEFT / RIGHT move between roots; BACK exits — (Graph&Table App)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L246: TOOLS > [Graph Solve] > [∫dx] > [Intersection] — OK sets lower limit; RIGHT moves to next intersection; OK sets upper limit; BACK exits — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L247: TOOLS > [Graph Solve] > [x-Cal] — enter value and OK; LEFT / RIGHT move between coordinates; BACK exits — (Graph&Table App)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L248: TOOLS > [Trace] — shows crosshair pointer; LEFT / RIGHT / UP / DOWN move pointer; number keys then OK enter x-coordinate; OK plots a dot; BACK exits — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L249: TOOLS > [Modify] — UP / DOWN select A/B/C; LEFT / RIGHT change value by step; number keys enter values; BACK exits — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L250: TOOLS > [Copy] — then UP / DOWN and OK to pick source; OK on destination line — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L251: TOOLS > [Sketch] > [Tangent Line] — LEFT / RIGHT move tangent point; OK shows coordinates / adds tangent; BACK exits — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L252: TOOLS > [Sketch] (other items) — cursor keys move pointer and draw; sketch exits after graph draws; DEL is ignored during sketch input — (Graph&Table App)  
  _v110keys: 15 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L253: SHIFT + . (%) — pastes a copied expression from the clipboard; NEXTTAB then graphs it — (Graph&Table App)  
  _SHIFT . on the Graph tab draws the clipboard's function over the graph, no row added (measured; keys1test gt-graph-paste*); in a row it pastes (gt-clip-paste)_

### Table tab
- [x] **ok** L256: TOOLS > [Set Table Domain] > [Range] — then OK on Display Table button — (Graph&Table App)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L257: TOOLS > [Set Table Domain] > [List] — highlight list variable, OK; BACK closes dialog — (Graph&Table App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L258: TOOLS > [Graph Points] — graph of coordinate dots only — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L259: TOOLS > [Graph Points (Joined)] — graph with dots linked by line segments — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L260: TOOLS > [View Window] (Table tab) — opens View Window — (Graph&Table App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L261: TOOLS > [Row] > [Add] — adds row below cursor row — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L262: TOOLS > [Row] > [Insert] — inserts row above cursor row — (Graph&Table App)  
  _v110keys: 1 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L263: TOOLS > [Delete] > [Row] — deletes row at cursor — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L264: TOOLS > [Delete] > [Table] — deletes table; returns to Function tab — (Graph&Table App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L265: TOOLS > [Edit] — edit highlighted x-column value — (Graph&Table App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L266: TOOLS > [Store List] — enter list variable number and OK — (Graph&Table App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L267: TOOLS > [Switch Active Window] — toggles active window between numeric table and graph — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L268: TOOLS > [Graph-Link] — crosshair on graph follows table cursor; BACK exits — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L269: SETTINGS > [Table with Graph] — On shows table and graph side by side — (Graph&Table App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **ok** L272: implied: NEXTTAB on the Table tab moves to the Function tab (cycle) — (implied)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L273: implied: TOOLS > [Graph Points] and [Graph Points (Joined)] draw only when the table has x-values — (implied)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L274: implied: BACK while a Graph Solve / Trace / Modify operation is active exits that operation but keeps the graph — (implied)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

## Statistics

### Setup tab
- [x] **ok** L279: HOME > Statistics — opens the app — (Statistics App § Selecting What You Want to Do with the Statistics App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L280: NEXTTAB (Setup tab) — moves to the next tab (Data/Graph/Results per setup) — (Statistics App § Selecting What You Want to Do with the Statistics App)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L281: OK (on highlighted Setup line) — opens that setting's menu or dialog — (Statistics App § Selecting What You Want to Do with the Statistics App)  
  _v110keys: 1 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L282: OK (on highlighted line 2 of a menu) — selects that line (e.g. Hypothesis Test, Confidence Interval menus) — (Statistics App § Performing a Hypothesis Test)  
  _v110keys: 13 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### List editor (Data entry)
- [x] **fixed** L285: EXE (in a cell, after value) — enters the value into the cell; a calculation typed in the cell is evaluated on EXE — (Statistics App § Inputting Data)  
  _v110keys: 7 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L286: CATALOG > [Statistics] > [{ }] then values and EXE — enters list data — (Statistics App § Inputting Data)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L287: UP / DOWN / LEFT / RIGHT — move highlighting between cells and lists — (Statistics App § Inputting Data)  
  _v110keys: 7 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L288: VARIABLE > [List] > [List 2] then + then number and EXE — assigns list reference — (Statistics App § Inputting Data)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L289: TOOLS > [Edit] (on highlighted cell) — edits the cell value — (Statistics App § Inputting Data)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L290: TOOLS > [Delete] > [One Value] — deletes highlighted cell value — (Statistics App § Inputting Data)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L291: TOOLS > [Delete] > [One List] — deletes the highlighted list — (Statistics App § Inputting Data)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L292: TOOLS > [Delete] > [All Lists] — deletes all lists — (Statistics App § Inputting Data)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L293: TOOLS > [Insert] — inserts a cell (list editor) — (Statistics App § Inputting Data)  
  _v110keys: 1 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L294: TOOLS > [Color] (on highlighted cell or list name) — chooses display colour; OK applies — (Statistics App § Inputting Data)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L295: TOOLS > [Sort/Jump] > [Sort Ascending] / [Sort Descending] — sorts; number of lists then OK, base list then OK — (Statistics App § Inputting Data)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L296: OK (on Sub name row, after typing) — sets sub-name (up to eight characters) — (Statistics App § Inputting Data) [SUB row shown only when SETTINGS > Sub Name On]  
  _v110keys: 7 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

### Results tab
- [x] **ok** L299: NEXTTAB (Setup tab, after data input) — displays summary statistics or regression results on the Results tab — (Statistics App § Displaying Summary Statistics or Regression Model Information)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L300: OK (on highlighted Execute button) — runs the calculation and shows Results tab — (Statistics App § Displaying Summary Statistics or Regression Model Information)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L301: UP / DOWN — scroll Results tab content — (Statistics App § Displaying Summary Statistics or Regression Model Information)  
  _v110keys: 7 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L302: TOOLS > [Save Function] — saves regression function to chosen function number (OK) — (Statistics App § Displaying Summary Statistics or Regression Model Information)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L303: TOOLS > [Save Residuals in List] — enter list number, OK — (Statistics App § Displaying Summary Statistics or Regression Model Information)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L304: TOOLS > [Save Result in List] — enter list number, OK (test results) — (Statistics App § Performing a Hypothesis Test)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L305: TOOLS > [Calculate P Value] / [Calculate Z Value] / [Calculate T Value] / [Calculate CHI Value] / [Calculate F Value] — calculates the named value of a test (LEFT / RIGHT move pointer between two values in a two-tailed test) — (Statistics App § Performing a Hypothesis Test)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L306: TOOLS > [%/Data] — shows percent data; TOOLS > [Save % in List] — enter list number, OK — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 17 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Graph tab
- [x] **ok** L309: NEXTTAB (Results tab / Setup) — draws the statistics graph; OK on the Execute button also draws — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L310: OK (on Graph1 / graph-type line) — selects graph; OK again confirms graph type — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 17 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L311: NEXTTAB (Graph tab) — shows summary statistics on the Results tab; not for Pie Chart — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L312: NEXTTAB (Graph tab) — goes to Regression Graph tab for regression drawing — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L313: TOOLS > [Draw Regression Graph] — choose model, OK — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 11 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L314: TOOLS > [Draw Function] — choose function, OK — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L315: TOOLS > [Graph Solve] > [y-Cal] — enter x value, OK; OK again re-displays dialog; BACK exits — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L316: TOOLS > [Trace] — crosshair; LEFT / RIGHT / UP / DOWN move pointer; BACK exits — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L317: TOOLS > [Zoom] — zoom menu items (per Graph&Table) — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L318: + / - — zoom in / zoom out — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L319: NEXTTAB (Graph tab) — displays graph setup menu (when moving Graph to Results tab) — choose graph setup, OK — (Statistics App § Drawing a Statistics Graph)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Hypothesis test and confidence interval
- [x] **ok** L322: OK (on Data / Variable / List / direction items) — selects test input method, then direction (≠, <, >) — (Statistics App § Performing a Hypothesis Test)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L323: OK (on μ0 row) — then number keys input hypothetical mean — (Statistics App § Performing a Hypothesis Test)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L324: NEXTTAB or OK (Execute button) — runs the test — (Statistics App § Performing a Hypothesis Test)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L325: number keys then OK (C-Level row) — input confidence level — (Statistics App § Find a Confidence Interval)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **fixed** L328: implied: BACK or AC during Trace / y-Cal exits the operation without changing data — (implied)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

## Distribution

### Setup tab
- [x] **fixed** L333: HOME > Distribution — opens the app — (Distribution App § Operation Flow)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L334: OK (on highlighted distribution) or NEXTTAB — chooses that distribution for calculation — (Distribution App § Operation Flow)  
  _v110keys: 15 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L335: OK (on Tail row) — selects tail option from menu — (Distribution App § Operation Flow)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L336: OK (on Data row) — opens data menu — (Distribution App § Operation Flow)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L337: OK (on Color row, only with Data > Variable) — sets graph colour — (Distribution App § Operation Flow)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L338: TOOLS > [Input Descriptions] — displays parameter explanations — (Distribution App § Operation Flow)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L339: NEXTTAB or OK (Execute button) — runs the calculation and shows the Results tab — (Distribution App § Operation Flow)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L340: OK (on List / L.List / U.List row) — opens list selection; [List Editor] then [Select List]; number keys choose list; BACK after data entry — (Distribution App § Operation Flow)  
  _v110keys: 7 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

### Results tab
- [x] **ok** L343: number keys or TOOLS > [Edit/View Value] (highlighted x / Lower / Upper / p-value) — changes value — (Distribution App § Using the Results Tab)  
  _v110keys: 10 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L344: TOOLS > [Tail] — choose tail option — (Distribution App § Using the Results Tab)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L345: TOOLS > [View Window] — opens View Window (check only; edits not reflected) — (Distribution App § Using the Results Tab)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L346: TOOLS > [Fade I/O] — background image opacity — (Distribution App § Using the Results Tab)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L347: TOOLS > [Save Probabilities in List] — stores results to list — (Distribution App § Using the Results Tab)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **fixed** L350: implied: BACK after list entry returns to the Setup tab with list data kept — (implied)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

## Equation

### Type / Unknowns / Degree tabs
- [x] **fixed** L355: HOME > Equation — opens the app — (Equation App)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L356: OK or NEXTTAB (Type tab, on [Simultaneous]) — moves to Unknowns tab — (Equation App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L357: OK or NEXTTAB (Unknowns tab) — selects number of unknowns and moves on — (Equation App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L358: OK or NEXTTAB (Type tab, on [Polynomial]) — moves to Degree tab — (Equation App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L359: OK or NEXTTAB (Degree tab) — selects degree and moves on — (Equation App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L360: OK or NEXTTAB (Type tab, on [Solver]) — opens the Solver editor — (Equation App)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L361: EXE — enters each coefficient value in the editor cells — (Equation App)  
  _v110keys: 12 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L362: SHIFT + - (M) — enters a negative sign — (Equation App)  
  _v110keys: 12 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Editor / Result tab
- [x] **fixed** L365: NEXTTAB or OK (Editor tab, Solve) — solves and shows solutions on Result tab — (Equation App)  
  _v110keys: 13 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L366: SETTINGS — key ignored on the Result tab; operate it from the Editor tab — (Equation App)  
  _v110keys: 6 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L367: TOOLS > [Recall] (Solver "Eq" line) — recalls a function registered with Graph&Table — (Equation App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L368: OK (Solver, on Solve for row) — opens the Solve for dialog — (Equation App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L369: OK (Solve for dialog, on variable row) — selects variable to solve — (Equation App)  
  _v110keys: 6 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L370: NEXTTAB or OK (Solver, Execute button) — runs the Solver — (Equation App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Implied (check on the real calculator)

## Conic Graphs

### Type / equation entry
- [x] **ok** L377: HOME > Conic Graphs — opens the app — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L378: OK or NEXTTAB (Type tab, Cartesian or Polar) — moves to equation-type list — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L379: OK or NEXTTAB (equation-type list) — selects equation type — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L380: PREVTAB or BACK (three times) — returns to the equation type menu — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L381: EXE — enters each coefficient value — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L382: NEXTTAB or OK (Setup / Draw) — draws the graph; OK on Draw button on View Window menu — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_

### Graph tab
- [x] **ok** L385: TOOLS > [View Window] — opens View Window — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L386: TOOLS > [Line Color] — colour list — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L387: TOOLS > [Graph Solve] — graph analysis menu — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L388: TOOLS > [Trace] / [Modify] / [Zoom] / [Sketch] / [Pan] / [Fade I/O] — graph tools as in Graph&Table — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L389: TOOLS > [Graph Solve] > [Vertex] / [Focus] — LEFT / RIGHT calculate second vertex/focus and back; RIGHT calculates next value, LEFT scrolls back — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L390: BACK (Graph Solve) — exits Graph Solve — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_
- [x] **ok** L391: TOOLS > [Modify] — UP / DOWN move pointer; LEFT / RIGHT change value; number keys enter value; BACK exits — (Conic Graphs App)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_

### Implied (check on the real calculator)
- [x] **ok** L394: implied: Graph Solve vertex calculation for a parabola has no second vertex to step to — (implied)  
  _V110CONIC: v101conictest (frames of OS 02.20), v110conictest_

## Dyna Graph

### Setup tab
- [x] **suite** L399: HOME > Dyna Graph — opens the app — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L400: TOOLS > [Built-In Function] > [y=Asin(Bx+C)] — inserts built-in function — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L401: NEXTTAB or OK (Confirm button) — confirms setup — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L402: OK (on [Variable] row) — opens variable menu; OK on [B] selects coefficient to vary — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L403: EXE (after number entry) — confirms value (e.g. DOWN 1 EXE 1 EXE) — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L404: NEXTTAB or OK (Execute button) — runs the drawing — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L405: OK (on Draw button) — draws the graph — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L406: AC — interrupts re-drawing and returns to Setup tab — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L407: TOOLS > [Range] — range dialog; BACK twice closes — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L408: TOOLS > [Speed] — OK selects speed; Stop&Go changes coefficient with each LEFT or RIGHT press — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L409: TOOLS > [View Window] — opens View Window — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L410: BACK (Graph tab, Stop&Go drawing) — returns from Graph tab to Setup tab — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L411: LEFT / RIGHT (Stop&Go drawing) — change coefficient value one step — (Dyna Graph App)  
  _v1dynatest_

### Function tab
- [x] **suite** L414: OK (on first line) — opens the function entry — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L415: X — inputs variable x (or θ, T per function type) — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L416: ALPHA + X (A) — inputs variable A — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L417: ALPHA + e (B) — inputs coefficient B — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L418: TOOLS > [Built-In Function] (on highlighted line, then OK) — inserts function — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L419: TOOLS > [Line Color] — colour list — (Dyna Graph App)  
  _v1dynatest_
- [x] **suite** L420: TOOLS (on input line) — shows Tools menu with [Select]; BACK closes — (Dyna Graph App)  
  _v1dynatest_

### Implied (check on the real calculator)

## 3D Graph

### Function tab / Enter Equation
- [x] **suite** L427: HOME > 3D Graph — opens the app — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L428: OK (on blank line) — opens Type menu; OK (or TOOLS > [Enter Equation]) — enters equation — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L429: EXE — enters each numeric value in template dialogs — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L430: NEXTTAB (Function tab) — draws the 3D graph; OK on Draw button on View Window menu — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L431: NEXTTAB or BACK (Graph tab) — returns to Function tab — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L432: NEXTTAB (Function tab, template stored) — draws graph from built-in template — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L433: UP / DOWN — move highlighting between Function-tab lines (e.g. "2:") — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L434: TOOLS > [Enter Equation] > [Z=] / [Parametric] / [x-Axis Rotate] — choose function type — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L435: TOOLS > [Enter Equation] > [Templates] — opens template list; OK confirms each value; EXE between values — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L436: ALPHA + - (Y) — inputs Y for a Z= function — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L437: ALPHA + / (S) — inputs S for parametric — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L438: TOOLS > [Line Color] / [Area Color] — colour list — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L439: TOOLS (on highlighted line with function) — shows Tools menu with [Select]; BACK closes — (3D Graph App)  
  _v1g3dtest_

### Graph tab
- [x] **suite** L442: U + OK (Function tab) — displays View Window menu — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L443: + / - — zoom in / zoom out — (3D Graph App § Adjusting the Graph Window)  
  _v1g3dtest_
- [x] **suite** L444: LEFT / RIGHT / UP / DOWN (Graph tab) — rotate 3D graph — (3D Graph App § Adjusting the Graph Window)  
  _v1g3dtest_
- [x] **suite** L445: TOOLS > [View Window] / [Zoom] — view menu — (3D Graph App § Adjusting the Graph Window)  
  _v1g3dtest_
- [x] **suite** L446: TOOLS > [View From pos x / y / z Direction] — sets view direction — (3D Graph App § Adjusting the Graph Window)  
  _v1g3dtest_
- [x] **suite** L447: TOOLS > [Zoom Original] — returns to original zoom and unrotated view — (3D Graph App § Adjusting the Graph Window)  
  _v1g3dtest_
- [x] **suite** L448: TOOLS > [Rotate] — starts auto rotation; AC stops it — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L449: TOOLS > [Graph Solve] > [Draw Cross Section] > [Cross X] / [Cross Y] / [Cross Z] — then U / D move cross section — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L450: U or D — move cross section on applicable axis; when three lines/planes, changes how they combine — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L451: TOOLS > [Graph Solve] > [Intersection] / [Relationship] — analysis of two or three planes/lines — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L452: TOOLS > [Trace] — crosshair; arrows move; number keys then OK enter coordinates; BACK exits — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L453: D or U (Trace) — switches active graph / hides tab (per manual wording) — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L454: TOOLS > [Sketch] — sketch input; DEL ignored during input; sketch exits after graph draws — (3D Graph App)  
  _v1g3dtest_
- [x] **suite** L455: SETTINGS > [3D Axes] / [Box] / [3D Label] — shows/hides axes, box, labels — (3D Graph App)  
  _v1g3dtest_

### Implied (check on the real calculator)
- [x] **suite** L458: implied: BACK during Trace exits Trace but keeps the graph — (implied)  
  _v1g3dtest_

## Recursion

### Sequence tab
- [x] **ok** L463: HOME > Recursion — opens the app — (Recursion App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L464: UP (Sequence tab) — highlights first line; OK opens Setup menu — (Recursion App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L465: DOWN — highlights line 2 — (Recursion App)  
  _v110keys: 12 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L466: CATALOG > [Recursion] — inputs un, un+1 (and vn, wn variants) — (Recursion App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L467: U / D — move cell highlighting on Table tab — (Recursion App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L468: EXE (Setup menu, Start / End) — confirms value entered — (Recursion App)  
  _v110keys: 13 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L469: BACK (Setup menu) — closes the Setup menu — (Recursion App)  
  _v110keys: 13 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L470: NEXTTAB or PREVTAB (Sequence tab) — goes to numeric table — (Recursion App)  
  _v110keys: 17 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L471: OK (Execute button) — creates numeric table — (Recursion App)  
  _v110keys: 8 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L472: BACK (numeric table) — returns to numeric table display from graph — (Recursion App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L473: PREVTAB (Table tab) — returns to Sequence tab — (Recursion App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L474: TOOLS > [Select] (recursion formula) — turns on formula for numeric table creation — (Recursion App)  
  _v110keys: 8 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L475: SETTINGS > [ΣDisplay] (On) — adds cumulative sum column — (Recursion App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Table tab / Graph
- [x] **fixed** L478: TOOLS > [Set Table Domain] — sets table range — (Recursion App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L479: TOOLS > [Graph Points] — graph coordinate dots only — (Recursion App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L480: TOOLS > [Graph Points (Joined)] — graph with lines joining dots — (Recursion App)  
  _v110keys: 2 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L481: TOOLS > [Web Graph] — then OK per step; each OK draws next web segment; BACK exits — (Recursion App)  
  _v110keys: 7 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L482: TOOLS > [Phase Graph] — then OK on Draw button draws phase graph — (Recursion App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L483: TOOLS > [View Window] / [Trace] / [Zoom] / [Sketch] / [Pan] / [Fade I/O] — graph tools as in Graph&Table — (Recursion App)  
  _v110keys: 9 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L484: TOOLS > [Store List] — stores table column to list — (Recursion App)  
  _v110keys: 3 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L485: TOOLS > [Delete] — deletes numeric table; returns to Sequence tab — (Recursion App)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L486: TOOLS > [Switch Active Window] — toggles active window (table / graph) when Table with Graph On — (Recursion App)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **fixed** L489: implied: OK repeatedly during Web Graph draws one segment per press — (implied) [manual says 20 OK presses = 20 steps]  
  _v110keys: 7 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_

## Financial

### Setup / modes
- [x] **suite** L494: HOME > Financial — opens the app — (Financial App)  
  _v1fintest_
- [x] **suite** L495: UP / DOWN — highlight calculation mode; OK or NEXTTAB selects it — (Financial App)  
  _v1fintest_
- [x] **suite** L496: LEFT / RIGHT (on first line) — switch displayed calculation mode — (Financial App)  
  _v1fintest_
- [x] **suite** L497: TOOLS > [Mode] — mode list; OK selects — (Financial App)  
  _v1fintest_
- [x] **suite** L498: DOWN then LEFT / RIGHT (Solvefor button) — choose the item to calculate — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L499: U (highlight Solvefor) then OK — executes the calculation and moves highlight to result line — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L500: TOOLS > [Solve for] — menu of items to solve; OK selects — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L501: TOOLS > [Graph Color] — colour list — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L502: NEXTTAB (Setup tab, after calculation) — displays graph — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L503: TOOLS > [Trace] — trace; RIGHT cycles PV → SI → FV values; BACK exits — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L504: BACK or PREVTAB (Graph tab) — returns to Setup tab — (Financial App § Simple Interest)  
  _v1fintest_
- [x] **suite** L505: NEXTTAB (Table tab, depreciation) — shows year-by-year table; NEXTTAB again on Table draws graph — (Financial App § Depreciation)  
  _v1fintest_
- [x] **suite** L506: TOOLS > [Solve for] > [Sum-of-the-Years' Digits] — alternative to solving — (Financial App § Depreciation)  
  _v1fintest_
- [x] **suite** L507: TOOLS > [Display Memorandum] — on Setup tab of Bond Calculation shows day values — (Financial App § Bond Calculation)  
  _v1fintest_
- [x] **suite** L508: TOOLS > [Show Coupon Payment Day] — from Memorandum screen shows payment date — (Financial App § Bond Calculation)  
  _v1fintest_
- [x] **suite** L509: TOOLS > [Solve for] > [Bond's Price] — alternative to solving — (Financial App § Bond Calculation)  
  _v1fintest_
- [x] **suite** L510: DOWN (on results) — scrolls results — (Financial App § Bond Calculation)  
  _v1fintest_

### Implied (check on the real calculator)
- [x] **suite** L513: implied: SETTINGS > Payment Point / Number of Days/Year / Interest Paid must be set before calculation — (implied) [manual says "Before performing a calculation, specify ..."]  
  _v1fintest_

## Base-N
- [x] **suite** L517: HOME > Base-N — opens the app; cursor at upper-left of the window — (Base-N App)  
  _basen1test_
- [x] **suite** L518: FORMAT — cycles number system: Decimal → Hexadecimal → Binary → Octal — (Base-N App)  
  _basen1test_
- [x] **suite** L519: FORMAT > [Binary] / [Hexadecimal] / [Decimal] — selects that base from Format menu — (Base-N App)  
  _basen1test_
- [x] **suite** L520: EXE — executes the Base-N calculation — (Base-N App)  
  _basen1test_
- [x] **suite** L521: X A / e B / j C / g D / i E / N F (ALPHA-less letter keys) — inputs hex digits A-F — (Base-N App) [glyph ambiguity, see Appendix]  
  _basen1test_
- [x] **suite** L522: CATALOG > [Hex Value] > [A]–[F] — inputs hex digits from Catalog — (Base-N App)  
  _basen1test_
- [x] **suite** L523: CATALOG > [Base Prefix] > [d] / [h] / [b] / [o] — sets base prefix for next value — (Base-N App)  
  _basen1test_
- [x] **suite** L524: CATALOG > [Logic Operation] > [Neg()] / [Not()] / [and] / [or] / [xor] / [xnor] — logic functions — (Base-N App)  
  _basen1test_
- [x] **suite** L525: FORMAT — pressing FORMAT clears the calculation and all results; Ans is retained — (Base-N App)  
  _basen1test_
- [x] **suite** L526: Base-N Ans — reset to 0 each time the app is exited — (Base-N App)  
  _basen1test_

## Memory
- [x] **suite** L530: HOME > Memory — opens the app; Main Memory tab appears first — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L531: PREVTAB / NEXTTAB — navigates between tabs (Main Memory / Storage Memory) — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L532: TOOLS > [Backup] > [Save Backup Data] — saves Main Memory to backup; OK on ROOT then folder — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L533: TOOLS > [Backup] > [Load Backup Data] — OK overwrites all Main Memory data; Cancel aborts — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L534: OK (Load Backup dialog) — overwrites all existing data in Main Memory — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L535: Cancel (dialog) — cancels operation — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L536: TOOLS > [Save As] (highlighted data or group) — then up to eight characters and OK — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L537: TOOLS > [Delete] (highlighted item) — OK deletes; Cancel aborts — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L538: TOOLS > [Load] (highlighted g4m file) — loads file into Main Memory — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L539: TOOLS > [Folder] > [Make Folder] — creates folder (up to eight characters, OK) — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L540: TOOLS > [Folder] > [Rename Folder] — renames highlighted folder — (Memory App)  
  _v101filestest, v110filestest_
- [x] **suite** L541: TOOLS > [Detail] — shows file details; RIGHT previews g4p/g3p image; UP / DOWN scroll the detail screen — (Memory App)  
  _v101filestest, v110filestest_

## Prob Sim
- [x] **suite** L545: HOME > Prob Sim — opens the app — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L546: NEXTTAB or OK (on highlighted simulation type) — chooses that simulation — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L547: OK (on # of Trials) — opens number dialog; input 1–999 then OK — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L548: TOOLS > [Initialize] — restores all Setup tab settings to defaults — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L549: NEXTTAB or OK (Execute button) — runs the simulation — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L550: UP / DOWN — scroll table; LEFT / RIGHT — scroll graph — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L551: number key or TOOLS > [Increase trials (n)] — opens dialog to input additional trials — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L552: TOOLS > [Results Display] — chooses results display type — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L553: TOOLS > [Store] — stores to list; OK on line to change list number — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L554: TOOLS > [Delete] — deletes current results and returns to Setup tab; OK confirms — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L555: TOOLS > [Trace] — pointer on bar chart; LEFT / RIGHT move; BACK clears pointer — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L556: PREVTAB or BACK — returns to Setup tab from results — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L557: TOOLS > [Bias] — opens editing screen; BACK closes; TOOLS > [Initialize] inside resets — (Prob Sim App)  
  _v101probsimtest_
- [x] **suite** L558: SETTINGS > [Maximum Scale] / [Animation] — graph scale and animation settings — (Prob Sim App)  
  _v101probsimtest_

## Num Ineq
- [x] **ok** L562: HOME > Num Ineq — opens the app — (Num Ineq App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L563: OK (on Degree tab, [a2X2+a1X+a0]) — selects degree form — (Num Ineq App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L564: OK (on inequality row) — selects inequality type (e.g. ≥ 0) — (Num Ineq App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L565: EXE — enters each coefficient in the Editor — (Num Ineq App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L566: NEXTTAB or EXE (Editor tab) — solves and shows Result tab — (Num Ineq App)  
  _v110keys: 9 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L567: SETTINGS key — ignored on the Result tab; operate on Editor tab — (Num Ineq App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

## System
- [x] **ok** L571: HOME > System — opens the System Manager menu first — (System App § System Manager Menu)  
  _v110keys: 1 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L572: OK (Reset/Initialize dialog) — performs the reset; Cancel aborts — (System App)  
  _v110keys: 2 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **fixed** L573: TOOLS (on Version information screen) — shows [OS Update] — (System App)  
  _v110keys: 4 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L574: OK (on highlighted row) — selects that option/setting — (System App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L575: LEFT / RIGHT (Display Settings) — adjusts display brightness — (System App)  
  _v110keys: 5 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L576: OK (on Auto Power Off row) — opens auto power off menu — (System App)  
  _v110keys: 4 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L577: OK (on Backlight row) — opens backlight menu — (System App)  
  _v110keys: 2 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L578: OK (on battery type) — registers battery type; Cancel aborts — (System App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L579: UP / DOWN then OK (Separator) — then [Comma] or [Semi-Colon] with OK — (System App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **fixed** L580: UP / DOWN then OK (Decimal Separator) — then [Period] or [Comma] with OK — (System App)  
  _v110keys: 2 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L581: UP / DOWN then OK (Import Sub Name) — then On or Off with OK — (System App)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L582: OK (User Name / Organization rows) — input up to 19 characters then OK — (System App)  
  _v110keys: 5 key sequences against OS 02.20, as the OS_
  _not checked in keys1_
- [x] **ok** L583: TOOLS > [Delete All] (User Information) — clears input on this screen — (System App)  
  _v110keys: 3 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

### Implied (check on the real calculator)
- [x] **fixed** L586: implied: BACK or Cancel leaves the Memory backup file unchanged — (implied)  
  _v110keys: 1 key sequences against OS 02.20, wrong before, fixed_
  _not checked in keys1_
- [x] **ok** L587: implied: Prob Sim and Num Ineq BACK from Result tab keeps the Editor tab contents — (implied)  
  _v110keys: 2 key sequences against OS 02.20, as the OS_
  _not checked in keys1_

## Database

### Periodic Table
- [x] **suite** L592: HOME > Database — opens the app — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L593: OK or RIGHT (on highlighted [Periodic Table]) — displays the periodic table with cursor at H — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L594: UP / DOWN / LEFT / RIGHT — move the element cursor around the table — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L595: TOOLS > [Search] > [Atomic No.] — number dialog; OK jumps to that element — (Database App § Searching for an Element)  
  _v1dbtest_
- [x] **suite** L596: TOOLS > [Search] > [Name] / [Symbol] — alphabetical list; OK selects element — (Database App § Searching for an Element)  
  _v1dbtest_
- [x] **suite** L597: TOOLS > [Search] > [Weight] — dialog for atomic weight (up to 12 digits), OK — (Database App § Searching for an Element)  
  _v1dbtest_
- [x] **suite** L598: A–Z key (in alphabetical list) — jumps to top of that letter — (Database App § Searching for an Element)  
  _v1dbtest_
- [x] **suite** L599: + or PREVTAB (periodic table) — zooms in on area near cursor — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L600: OK (periodic table) — shows detailed information for the element under cursor — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L601: BACK or OK (detail screen) — returns to periodic table — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L602: TOOLS > [Series] > [Transition] / [Alkali Metals] / [Alkaline Earth Metal] / [Halogens] / [Noble Gases] / [Rare Earth] — highlights the classification — (Database App)  
  _v1dbtest_
- [x] **suite** L603: TOOLS > [Clear] — unhighlights a classification — (Database App)  
  _v1dbtest_
- [x] **suite** L604: TOOLS > [Store] — dialog for a file name (up to eight characters), OK — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L605: TOOLS > [Initialize Weight] — OK on confirmation resets atomic weight — (Database App § Periodic Table)  
  _v1dbtest_
- [x] **suite** L606: TOOLS > [1 ↔ [1]] — toggles show/hide of square brackets on atomic weight — (Database App)  
  _v1dbtest_
- [x] **suite** L607: TOOLS > [Edit] or RIGHT (on atomic weight) — cursor to left of weight; LEFT / RIGHT move it; number key starts editing — (Database App)  
  _v1dbtest_
- [x] **suite** L608: OK (while editing atomic weight) — saves edit — (Database App)  
  _v1dbtest_
- [x] **suite** L609: BACK (while editing atomic weight) — cancels edit — (Database App)  
  _v1dbtest_
- [x] **suite** L610: TOOLS > [Initialize] (atomic weight) — restores atomic weight and bracket setting to defaults — (Database App)  
  _v1dbtest_

### Fundamental Physical Constants
- [x] **suite** L613: OK or RIGHT (on [Fundamental Physical Constants]) — opens the constants list — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L614: OK or RIGHT (on category) — shows values in that category — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L615: OK (on constant row) — displays information (name, symbol, units) for that constant; OK or BACK closes dialog — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L616: TOOLS > [Description] — shows description dialog for highlighted constant — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L617: TOOLS > [Edit] or RIGHT (on constant value) — cursor to left of value; LEFT / RIGHT move cursor; number key starts editing; OK saves; BACK cancels — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L618: TOOLS > [Initialize] > [Selected Constant] — resets highlighted constant — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L619: TOOLS > [Initialize] > [All] — OK resets all constants — (Database App § Fundamental Physical Constants)  
  _v1dbtest_
- [x] **suite** L620: TOOLS > [Store Const. as Variable] — then one letter A–Z and OK stores to alpha variable — (Database App)  
  _v1dbtest_
- [x] **suite** L621: TOOLS > [Store in My Drawer] — stores highlighted constant to My Drawer — (Database App)  
  _v1dbtest_
- [x] **suite** L622: TOOLS > [Delete] > [Selected Constant] / [All] — removes from My Drawer; OK confirms — (Database App)  
  _v1dbtest_

### Implied (check on the real calculator)
- [x] **suite** L625: implied: BACK on the category list returns to the Database menu, not the HOME screen — (implied)  
  _v1dbtest_

## Python

### Editor
- [x] **suite** L630: HOME > Python — opens the app (Editor) — (Python App)  
  _v101pythontest_
- [x] **suite** L631: NEXTTAB or PREVTAB or TOOLS > [Run] — executes the script — (Python App)  
  _v101pythontest_
- [x] **suite** L632: EXE (in Editor) — inserts a newline; after a colon adds two spaces indent (auto indent) — (Python App)  
  _v101pythontest_
- [x] **suite** L633: EXE (on indented line) — newline keeps same indent — (Python App)  
  _v101pythontest_
- [x] **suite** L634: BACK (after script output) — returns to Editor without executing — (Python App)  
  _v101pythontest_
- [x] **suite** L635: VARIABLE (Editor) — displays Variable menu; OK inserts highlighted variable or function — (Python App)  
  _v101pythontest_
- [x] **suite** L636: TOOLS > [File] > [New] / [Open] / [Save] / [Save As] / [Delete] — file operations; OK confirms — (Python App)  
  _v101pythontest_
- [x] **suite** L637: TOOLS > [Jump] — dialog for line number; OK moves cursor there — (Python App)  
  _v101pythontest_
- [x] **suite** L638: SHIFT + 0 ($) — starts copy/cut range (clipboard icon until OK) — (Python App)  
  _v101pythontest_
- [x] **suite** L639: OK (after range selected) — opens Copy / Cut menu — (Python App)  
  _v101pythontest_
- [x] **suite** L640: SHIFT + . (%) — pastes clipboard at cursor — (Python App)  
  _v101pythontest_
- [x] **suite** L641: AC or TOOLS > [Delete All] — clears the script in Editor — (Python App)  
  _v101pythontest_
- [x] **suite** L642: TOOLS > [Character Select] — shows character list along bottom of Editor; cursor keys select; OK inputs — (Python App)  
  _v101pythontest_
- [x] **suite** L643: CATALOG (Python) — shows Python catalog: [Built-in], [math], [random], [matplotlib.pyplot], [turtle], [casioplot], [Symbol], [All] > [a] to [z] — (Python App)  
  _v101pythontest_
- [x] **suite** L644: UP / DOWN (autocomplete list) — scroll candidates; RIGHT or OK accept; LEFT moves cursor back one character — (Python App)  
  _v101pythontest_
- [x] **suite** L645: ALPHA lock — Editor starts in lower-case alpha lock on entry — (Python App)  
  _v101pythontest_

### Shell
- [x] **suite** L648: TOOLS > [Shell] (from Editor) — opens Shell; initialises Shell; does not run script — (Python App)  
  _v101pythontest_
- [x] **suite** L649: EXE (Shell prompt >>>) — executes the typed command — (Python App)  
  _v101pythontest_
- [x] **suite** L650: AC or TOOLS > [Delete All] (Shell) — clears Shell; stops script execution — (Python App)  
  _v101pythontest_
- [x] **suite** L651: VARIABLE (Shell) — displays variables for Shell — (Python App)  
  _v101pythontest_

### Drawing and keys
- [x] **suite** L654: CATALOG > [matplotlib.pyplot] — inputs keyword (colour) and plot functions — (Python App)  
  _v101pythontest_
- [x] **suite** L655: BACK (drawing screen) — returns to Shell — (Python App)  
  _v101pythontest_
- [x] **suite** L656: AC (while script running) — stops script execution — (Python App)  
  _v101pythontest_
- [x] **suite** L657: BACK (casioplot drawing screen) — returns to Shell — (Python App)  
  _v101pythontest_
- [x] **suite** L658: casioplot get-key function — returns key code of key pressed — (Python App)  
  _v101pythontest_

### Implied (check on the real calculator)
- [x] **suite** L661: implied: TOOLS > [Shell] while a script is shown does not clear the script in Editor — (implied)  
  _v101pythontest_

## Exam Mode (fx-CG100)
- [ ] **n/a** L665: HOME > Exam Mode — opens the Exam Mode Manager menu — (Exam Mode App (for fx-CG100) § Exam Mode Manager)  
  _not built in CG100+ yet_
- [ ] **n/a** L666: OK (on highlighted Exam Mode) — displays its restrictions; OK confirms — (Exam Mode App (for fx-CG100) § Entering an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L667: OK (on [Enter Exam Mode]) — enters the Exam Mode after confirmation — (Exam Mode App (for fx-CG100) § Entering an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L668: OK (warning dialog for non-IB mode) — continues into that Exam Mode — (Exam Mode App (for fx-CG100) § Entering an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L669: RESTART (button) — required when entering from an earlier Exam Mode — (Exam Mode App (for fx-CG100) § Entering an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L670: OK (on [Re-Enter Exam Mode]) — re-enters the Exam Mode, discarding entered data — (Exam Mode App (for fx-CG100) § Entering an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L671: OK (on [USB Flash / Unlock Exam Mode]) — exits the Exam Mode (method 1 of 3) — (Exam Mode App (for fx-CG100) § Exiting an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L672: (entering an Exam Mode) — main memory is backed up and restored on exit — (Exam Mode App (for fx-CG100) § Entering an Exam Mode)  
  _not built in CG100+ yet_
- [ ] **n/a** L673: (in an Exam Mode) — backlight drops to darkest setting automatically if no operation is performed — (Exam Mode App (for fx-CG100) § Exam Mode Manager)  
  _not built in CG100+ yet_

### Implied (check on the real calculator)

## Geometry

### Pointer and drawing
- [x] **suite** L680: UP / DOWN / LEFT / RIGHT — move the pointer (held key moves faster) — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L681: number keys 1–9 — jump pointer to the matching screen location — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L682: TOOLS > [Draw] > [Point] / [Line Segment] / [Line] / [Ray] / [Vector] / [Circle] / [Arc] / [Semicircle, by Diameter] — selects the drawing tool; OK places points — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L683: OK (with Point tool) — plots a point; BACK deselects the Point tool — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L684: BACK (after Point/Polygon/Arc steps) — deselects the tool — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L685: TOOLS > [Draw Special] > [Triangle] / [Isosceles Triangle] / [Rectangle] / [Square] / [Polygon] / [Regular n-gon] / [Function f(x)] — special figure tools; OK places points — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L686: dialog (Regular n-gon) — enter integer 3 to 12, OK — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L687: OK (Polygon tool, closing on first vertex) — completes polygon; BACK without closing finalises as-is — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L688: TOOLS > [Option] > [Text] — input up to 31 characters, OK — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L689: VARIABLE — displays the measurement box; BACK twice hides it — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L690: BACK (twice) — closes measurement box — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L691: TOOLS > [Edit] > [Undo/Redo] or / (key) — undo / redo last operation — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L692: TOOLS > [Edit] > [Clear All] — deletes all objects (cannot be undone) — (Geometry App)  
  _v110geomtest, v101geomtest_

### Selecting, moving and deleting
- [x] **suite** L695: OK (pointer near object) — selects object (circle: near circumference) — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L696: ALPHA (on polygon) or TOOLS > [Edit] > [Select Figure] — selects entire figure — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L697: OK (on selected object) — deselects it — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L698: TOOLS > [Edit] > [Select All] — selects all objects — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L699: AC — deselects all objects; AC twice (nothing selected) deletes all objects — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L700: TOOLS > [Edit] > [Deselect All] — deselects all — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L701: X — enters move mode (Geo_Move icon); cursor keys move object; OK places it — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L702: / (key) — cancels a move that did not go as intended — (Geometry App) [glyph name: / key]  
  _v110geomtest, v101geomtest_
- [x] **suite** L703: DEL or TOOLS > [Edit] > [Delete] — deletes selected objects — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L704: TOOLS > [Edit] > [Clear All] then OK — deletes all objects — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L705: TOOLS > [Option] > [Hide] / [Show All] — hides / shows objects — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L706: TOOLS > [Properties] > [to the front] / [to the back] / [All Text] — layer order / bring text forward — (Geometry App)  
  _v110geomtest, v101geomtest_

### Colours, lines and view
- [x] **suite** L709: TOOLS > [Color Select] > [Char Color] / [Line Style] / [Line Color] / [Area Color] / [Paint Style] — colour and style menus; BACK applies — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L710: ALPHA (polygon selected) — selects all sides for colour/thickness at once — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L711: TOOLS > [Properties] > [Fade I/O] — LEFT / RIGHT adjust background opacity; OK closes — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L712: TOOLS > [File] > [New] / [Open] / [Save As] / [Delete] — file operations — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L713: TOOLS > [View] > [View Window] — opens View Window menu; OK on Confirm applies; BACK closes without applying — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L714: TOOLS > [View] > [Pan] — OK toggles pointer; cursor keys shift screen; BACK exits — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L715: . (key) or TOOLS > [View] > [Scroll] — enters scroll mode; cursor keys scroll; BACK exits — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L716: TOOLS > [View] > [Zoom Box] — then OK at two corners — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L717: + / TOOLS > [View] > [Zoom In] — doubles image size — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L718: - / TOOLS > [View] > [Zoom Out] — halves image size — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L719: FORMAT or TOOLS > [View] > [Zoom to Fit] — fits image to screen — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L720: 0 key or TOOLS > [Key Help] — displays Key Help window — (Geometry App)  
  _v110geomtest, v101geomtest_

### Construct / transform / measure
- [x] **suite** L723: TOOLS > [Construct] > [...] — construction tools (perpendicular, parallel, tangent, etc.); OK places — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L724: TOOLS > [Construct] > [Attached Angle] — cursor keys set display position; OK fixes it — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L725: TOOLS > [Transformations] > [Reflection] — select figure then mirror line; OK — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L726: TOOLS > [Transformations] > [Translation (Select Vector)] / [Translation (Enter Vector)] — OK on vector; Execute button — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L727: TOOLS > [Transformations] > [Rotation] — OK on centre; enter angle (counterclockwise, degrees), OK — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L728: TOOLS > [Transformations] > [Dilation] — OK on centre; enter scale 0.1 ≤ |x| ≤ 10, OK — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L729: TOOLS > [Transformations] > [Point Reflection] — OK on centre point — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L730: TOOLS > [Option] > [Area Calc] — then LEFT / RIGHT to select figure; OK — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L731: TOOLS > [Option] > [Number Format] > [Fix0: 0.] — sets number format — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L732: TOOLS > [Option] > [Expression] — enter expression, OK; BACK twice hides box — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L733: TOOLS > [Option] > [Clear Constraint] — unlocks all locked settings — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L734: LEFT (measurement box) — highlights up-arrow button; OK opens icon palette — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L735: RIGHT (icon palette) — highlights Geo_Unlock; OK locks / unlocks — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L736: number key then EXE (measurement box) — enters measured value (e.g. 90) — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L737: SHIFT + key (measurement box) — pastes measurement into screen; X then moves it — (Geometry App)  
  _v110geomtest, v101geomtest_

### Animate
- [x] **suite** L740: TOOLS > [Animate] > [Add Animation] — adds animation for selected point/object — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L741: TOOLS > [Animate] > [Go(once)] / [Go(repeat)] — runs animation; BACK or AC stops it — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L742: TOOLS > [Animate] > [Replace Animation] — replaces current animation — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L743: TOOLS > [Animate] > [Edit Animation] — edits (repeat count, trace points) — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L744: TOOLS > [Animate] > [Trace] — selects points that become trace points — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L745: TOOLS > [Animate] > [Add Table] / animation table — adds columns; LEFT / RIGHT choose column; TOOLS > [Store] > [List] / [Spreadsheet] — saves data — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L746: TOOLS > [Delete] > [Delete] / [Delete All] — deletes table columns — (Geometry App)  
  _v110geomtest, v101geomtest_

### Settings (Geometry)
- [x] **suite** L749: SETTINGS > [Axes] > [Scale] — sets axes scale — (Geometry App)  
  _v110geomtest, v101geomtest_
- [x] **suite** L750: SETTINGS > [Angle Unit] / [Length Unit] / [Grid Space] — set units and grid spacing — (Geometry App)  
  _v110geomtest, v101geomtest_

### Implied (check on the real calculator)
- [x] **suite** L753: implied: BACK during Animate Go stops the animation but keeps figures — (implied)  
  _v110geomtest, v101geomtest_

## Spreadsheet

### Cells and cursor
- [x] **suite** L758: HOME > Spreadsheet — opens with Spreadsheet tab first — (Spreadsheet App § Using the Spreadsheet Tab)  
  _v101sheettest_
- [x] **suite** L759: cursor keys — move the cursor between cells — (Spreadsheet App § Using the Spreadsheet Tab)  
  _v101sheettest_
- [x] **suite** L760: SHIFT + $ (0) (cell) — starts range selection (double frame); cursor keys extend; BACK cancels — (Spreadsheet App § Using the Spreadsheet Tab)  
  _v101sheettest_
- [x] **suite** L761: LEFT (on column A) / UP (on row 1) — selects entire column / row — (Spreadsheet App § Using the Spreadsheet Tab)  
  _v101sheettest_
- [x] **suite** L762: TOOLS > [Edit] > [Jump] > [Go] — jump to a cell by address, OK — (Spreadsheet App § Using the Spreadsheet Tab)  
  _v101sheettest_
- [x] **suite** L763: TOOLS > [Edit] > [Jump] > [Move to the Top Row] / [First Column] / [Bottom Row] / [Last Column] — jumps to edge — (Spreadsheet App § Using the Spreadsheet Tab)  
  _v101sheettest_
- [x] **suite** L764: EXE (after input in a cell) — enters value and moves cursor down (or right per SETTINGS > Cursor Moves) — (Spreadsheet App § Inputting Data)  
  _v101sheettest_
- [x] **suite** L765: ALPHA + k (") — inserts text prefix for text cells; letters A–Z and r, θ inputs are text unless in a formula — (Spreadsheet App § Inputting Data)  
  _v101sheettest_
- [x] **suite** L766: TOOLS > [Edit] > [Cell] — edit box shows cell contents; LEFT / RIGHT move cursor; OK finishes — (Spreadsheet App § Editing Cell Contents)  
  _v101sheettest_
- [x] **suite** L767: TOOLS > [Edit] > [Sort Ascending] / [Sort Descending] — sorts selected range — (Spreadsheet App § Editing Cell Contents)  
  _v101sheettest_
- [x] **suite** L768: TOOLS > [Fill] — fills range from formula/sequence; Execute button or OK — (Spreadsheet App § Inputting Data)  
  _v101sheettest_
- [x] **suite** L769: TOOLS > [Sequence] — creates number sequence; Execute button or OK — (Spreadsheet App § Inputting Data)  
  _v101sheettest_

### Copy, cut and paste
- [x] **suite** L772: TOOLS > [Copy & Paste] — then OK on destination; cursor moves down; BACK ends paste mode — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L773: TOOLS > [Copy & Paste] (range) — OK on upper-left of destination range — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L774: TOOLS > [Cut & Paste] — OK at destination — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L775: TOOLS > [Grab] (during formula entry) — OK to take a cell reference — (Spreadsheet App)  
  _v101sheettest_

### Insert / delete / clear
- [x] **suite** L778: TOOLS > [Delete] > [Row] / [Column] — deletes row/column at cursor — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L779: TOOLS > [Insert] > [Row] / [Column] — inserts row/column at cursor — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L780: AC or TOOLS > [Delete] > [All] — deletes all; OK on confirmation — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L781: TOOLS > [Clear] > [Content] / [Format] / [All] — clears contents, format, or both — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L782: TOOLS > [Delete] / [Insert] (on header) — deletes or inserts row/column — (Spreadsheet App)  
  _v101sheettest_

### File, colour, memory
- [x] **suite** L785: TOOLS > [File] > [New] / [Open] / [Save As] / [Delete] — file operations; OK confirms — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L786: TOOLS > [Color] — colour options; BACK applies — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L787: TOOLS > [Memory] > [Store] — stores selected range to memory; OK — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L788: TOOLS > [Memory] > [Recall] — recalls stored data; OK — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L789: TOOLS > [Recalculate] — recalculates all cells (needed in some cases even with Auto Recalculation on) — (Spreadsheet App)  
  _v101sheettest_

### Statistics / graph from Spreadsheet
- [x] **suite** L792: NEXTTAB (Setup tab) — displays results on Results tab — (Spreadsheet App § Statistical Calculations and Graph Drawing)  
  _v101sheettest_
- [x] **suite** L793: OK (on Graph1 / graph-type line) — selects graph type; OK again confirms — (Spreadsheet App § Statistical Calculations and Graph Drawing)  
  _v101sheettest_
- [x] **suite** L794: NEXTTAB (Graph tab) — draws graph; NEXTTAB again shows summary statistics on Results tab (not Pie Chart) — (Spreadsheet App § Statistical Calculations and Graph Drawing)  
  _v101sheettest_
- [x] **suite** L795: TOOLS > [Draw Regression Graph] — choose model, OK — (Spreadsheet App § Statistical Calculations and Graph Drawing)  
  _v101sheettest_

### Functions (CATALOG > Spreadsheet)
- [x] **suite** L798: CATALOG > [Spreadsheet] > [$] — inserts absolute reference marker — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L799: CATALOG > [Spreadsheet] > [CellSum()] / [CellMin()] / [CellMax()] / [CellMean()] / [CellMedian()] / [CellProd()] — range functions in formulas — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L800: CATALOG > [Spreadsheet] > [If()] (conditional) — returns one expression or the other by condition — (Spreadsheet App)  
  _v101sheettest_

### Settings (Spreadsheet)
- [x] **suite** L803: SETTINGS > [Auto Recalculation] — On/Off — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L804: SETTINGS > [Edit Box Shows] — what edit box shows for formula cells — (Spreadsheet App)  
  _v101sheettest_
- [x] **suite** L805: SETTINGS > [Cursor Moves] — Down or Right after EXE / paste — (Spreadsheet App)  
  _v101sheettest_

### Implied (check on the real calculator)

## E-CON5 (Data Logger Controller)

### Top screen and tabs
- [ ] **n/a** L812: HOME > E-CON5 — starts the app — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L813: PREVTAB / NEXTTAB — moves between Top screen and Analysis tab (except when menu/dialog is open) — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L814: UP / DOWN — highlight rows and buttons on the top screen — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L815: OK (on first row of top screen) — displays the Setup menu — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L816: OK (on Start Measurement) — starts measurement using current setup — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L817: OK (on graph button) — displays graph screen (Analysis tab) — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L818: TOOLS (on a row CH1/CH2/CH3/A-X/A-Y/A-Z) — displays that row's Tools menu — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L819: TOOLS > [Decimal Digits] — enter integer 0–7, OK — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L820: TOOLS > [Edit Value] > [New Value] — enter value, OK — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L821: TOOLS > [Edit Value] > [Reset to Zero] / [Reset Value] — sets offset — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L822: TOOLS > [Line Style] / [Line Color] — graph line style and colour for highlighted channel; BACK returns — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L823: TOOLS > [Information] — sensor/setup info dialog; OK closes — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L824: TOOLS > [Delete Memory] — OK deletes stored setup — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L825: TOOLS > [Open Memory] — recalls setup; OK confirms — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L826: TOOLS > [Save Format] > [List] / [CSV] — saves data; [Overwrite] option; file name up to eight characters — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L827: AC (during measurement) — stops measurement; dialog asks whether to keep data (Yes / No) — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L828: AC (graph screen) — returns graph to initial display (before scrolling / zoom) — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L829: AC (on a highlighted row while configuring Graph View) — resets axis Min/Max to defaults — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_

### Setup menu (measurement)
- [ ] **n/a** L832: OK (Measurement Method row) — opens method menu; EXE / OK enter value; BACK closes — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L833: OK (Frequency row) — input number (e.g. 10), OK — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L834: OK (Trigger row) — chooses trigger [OK] or CLAB button — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L835: OK (Input row) — selects number of entries (1/2/3 Entries or None) — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L836: OK (Type row) — selects measurement type (Time-based, Manual, etc.) — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L837: BACK (Setup menu) — returns to top screen — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_

### Sensors and Custom Sensor
- [ ] **n/a** L840: TOOLS > [Sensor Menu] > [Library] — choose library sensor; OK assigns to highlighted channel — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L841: TOOLS > [Sensor Menu] > [Custom Sensor] — opens custom sensor list — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L842: TOOLS > [Sensor Menu] > [Select Range] — choose measurement range and display unit; OK applies — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L843: TOOLS > [Use Custom Sensor] — assigns the selected custom sensor to the channel — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L844: TOOLS > [Edit Custom Sensor] / [Delete Custom Sensor] — edit or delete; OK confirms delete — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L845: OK (Calibration, Properties) — captures Point1 when voltage stabilises; OK again; Confirm button saves — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_

### Graph screen (Analysis tab)
- [ ] **n/a** L848: TOOLS > [Display Table] — shows table screen; BACK returns to graph — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L849: TOOLS > [Analyze Graph] > [Trace] — trace; LEFT / RIGHT move pointer; BACK exits — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L850: TOOLS > [Analyze Graph] > [Average] / [Change in values] / [Signed area sum] — OK sets start and end; OK toggles between points; BACK completes — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L851: TOOLS > [Analyze Graph] > [Slope] — LEFT / RIGHT move; BACK completes — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L852: TOOLS > [Analyze Graph] > [Fit] — choose fit function (TOOLS), OK selects; LEFT / RIGHT and OK set range; BACK completes — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L853: TOOLS > [Graph View] — sets Min/Max of axes and graph style; BACK closes — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L854: TOOLS > [Make Custom Graph] — creates custom graph; OK confirms — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L855: TOOLS > [Delete Custom Graph] — OK confirms — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L856: TOOLS > [Advanced Function] > [Ball Bounce] — ball-bounce analysis; OK on warning overwrites List 1–9 — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L857: UP / DOWN (graph screen) — scroll graph — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L858: + / - — zoom in / zoom out whole graph — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_
- [ ] **n/a** L859: / / * (key) — zoom in / out vertically — (E-CON5 App (Data Logger Controller) § Graph Screen) [glyph names: / and * keys]  
  _app not built in CG100+_
- [ ] **n/a** L860: ( / ) (key) — zoom in / out horizontally — (E-CON5 App (Data Logger Controller) § Graph Screen) [glyph names: ( and ) keys]  
  _app not built in CG100+_
- [ ] **n/a** L861: U / D (graph screen, A-X / A-Y / A-Z) — switches graph between A-X, A-Y, A-Z — (E-CON5 App (Data Logger Controller))  
  _app not built in CG100+_

### Implied (check on the real calculator)
- [ ] **n/a** L864: implied: pressing AC on the top screen while not measuring does not stop anything — (implied)  
  _app not built in CG100+_

## Appendix A — key glyph mapping (how the HTML renders keys)

## Appendix B — manual conflicts and wording to check

## Appendix C — pages not covered
