# v110keys: Casio's keys and screens, rule by rule (CG100+ 2.0.0)

Branch `v110keys`, from main. The 218 rules about keys and screens that no earlier job had checked are now checked
against OS 02.20, with + off. Everything found wrong in them is fixed, and one suite keeps it so.

**Nothing here has run on a real calculator.** The OS ran in an emulator (cgemu); CG100+ ran in the PC simulator, and its
screens were compared pixel by pixel. Nothing was flashed, copied to a calculator, pushed or published.

| | |
|---|---:|
| Rules checked | **218** |
| of these, wrong | **89** |
| fixed | **89** |
| rules left open | **0** |
| Screens compared with the OS (many key sequences per rule) | 3,405 |
| the same, pixel for pixel, before | 1,593 |
| ... now | **3,383** |
| still different (listed under "Left") | 22 |

Status of all 627 rules: [KEYS-STATUS.md](KEYS-STATUS.md). In the pictures: before, after, OS 02.20.

![before, after and the OS](../shots/v110keys/before-after-1.png)
![before, after and the OS, 2](../shots/v110keys/before-after-2.png)
![number fields: before, after and the OS](../shots/v110keys/before-after-3.png)

## What was wrong, and is now as on the OS

**1. SHIFT and ALPHA.** *Was:* SHIFT and a key with nothing printed above it typed the plain key, or left SHIFT waiting; this
differed from app to app. *Now:* one rule everywhere: SHIFT with such a key does nothing, ALPHA with a key without a letter is the
plain key, ALPHA FORMAT types Ans. Digits after SHIFT or ALPHA no longer pick a row on HOME, in popups or in number boxes. In
Graph&Table, SHIFT with an unused key hides the graph's tab bar.

**2. Number fields** (Distribution, Statistics' lists, Spreadsheet, Matrix, Equation, Num Ineq, Conic, Financial).
- *Was:* a long number ran off the edge or showed arrows. *Now:* it scrolls by whole characters, with the cursor in sight. This
  one is for + on too.
- *Was:* Matrix and Num Ineq drew roots, powers and fractions in two dimensions. *Now, + off:* one line: √(, 2^3, 1⌟2. With + on,
  Matrix keeps its drawn root.
- ×10 is one character, for typing and deleting. ×10 with no number before it is a Syntax ERROR.
- Number boxes refuse the keys the OS refuses (comma, =, brackets, → and others). → is typed in Calculate only.
- A small or large value shows as 3.333333333×10⁻⁰³, and opens for editing with its 15 digits. 1÷3 shows as 0.3333333333; only the
  fraction key gives 1⌟3.
- EXE and AC on an emptied line do what each app's OS version does (stay, go on, or empty the row).

**3. Recursion.** SHIFT, ALPHA, INS, the cursor's wrap and long lines follow the OS. A first term is kept as a value, and its
errors show.

**4. Statistics and Distribution.** UP and DOWN stay in a line being typed. TOOLS on Statistics' Setup does nothing. Statistics'
graphs use Graph&Table's plane, and the settings are shared by every app.

**5. Graph&Table.** Ans starts a row; CATALOG on the header does nothing. The label of a kept point goes where the OS puts it in
78 of 88 cases tried.

**6. Calculate.** CATALOG and VARIABLE do nothing with a history line lit. Vector and Matrix have their own SETTINGS list, and
ALPHA with a letter jumps in it. The minus first in a ×10 power is the wide one.

**7. System, Equation, messages.** System's slider, the keys that close a message, and an empty line that shows only the cursor.

**8. Speed.** Typing at the end of a long line no longer measures the whole line: about 10% fewer instructions a key in the simulator.

## The two suspected gaps

- **Matrix TOOLS > CSV**, and the Website page: already built by an earlier job (v1apps). Checked, not changed.
- **The lost first key after AC** is no bug. AC on an empty line opens "Delete All?", on the OS too, and the next key goes to that
  question. With something on the line, AC and a digit at once lose nothing.

## Themes and Full Screen

![the changed screens in themes and Full Screen](../shots/v110keys/themes.png)

## The suite

`cgos/tests/v110keystest.py` reads one table, `v110keys_ref/`: 1,169 key sequences with the OS's own screens, and 9 checks of
text: 1,178. Every sequence that was wrong is in it, and at least one for every other rule. Baselines raised as well:
calctest, stattest2, v101conictest, apps1test.

@@RESULTS@@

## Left

22 screens still differ. None changes what a key does or what an answer is, except where said.

- Graph&Table: axis numbers in 4 views (18 to 48 pixels), UP UP on the graph (13), the Zoom Box (54), the y-Cal and x-Cal box
  (39), where a Trace label goes in some places, and a panned graph.
- Statistics: MINUS (zoom out) on a scatter graph, two sizes of it; the normal probability plot's digits; F's second value.
- Equation: "Infinitely Many Solutions", the lit row (186 pixels). The CSV Condition ERROR's background.
- System: the Update page and one other page. Memory: the sizes listed.
- Icons' tint in a lit row; the cursor in the Fill form; the Catalog bar's length in one list; powers of powers holding a fraction.
- A key pressed and released in under 80 ms, all of it inside the save after a pause, could be lost when this was measured.
  v200snap has since shortened that save to pieces of 15 ms. Not measured again.
- A key pressed while "screen saved" is up: the two emulators disagree, so it stays as it was until seen on a real calculator.

## Other

- **Inbox:** one note (23 Dec, 01:00). @@INBOX@@
- **For Criftal:** nothing found in those parts.
- **Other repos:** none touched.
- **Real calculator:** six checks, in the device list.
