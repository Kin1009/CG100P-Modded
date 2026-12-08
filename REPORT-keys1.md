# REPORT: keys1 (8 Dec 2026)

Brief: button parity with the real fx-CG100, from the User's Guide and the key legends. Sayer, 8 Dec 17:22: "going
through the cg guide to fix more button parity issues, one big one ... is the shift 0, shift . and shift x10 all
have their own buttons that do something". Extra, 21:05: "what happened to hold delete? i liked that". Branch
`keys1` (from main 1debb69), worktree ~/dev/cg100-addins-keys1. Nothing was flashed, copied to a calculator, pushed
or released.

Result: `cd cgos && tests/run.sh`: **ALL AT BASELINE**, 85 suites. simtest 267 -> 268 and calctest 1864 -> 1865:
the scraped real-OS frame "Calculate/keys/SHIFT+EXP10/00" (the capture box) failed on main by 673 px and now
matches. ez2test 26 -> 29. New **keys1test 62 of 62**. Calculator build `./build.sh cgos`: exit 0, 0 errors;
**CGOS.g3a 1,503,280 bytes** (under 2 MiB).

Inbox: ~/dev/cg100/inbox-keys1.md did not exist at the start, before the full run, or before finishing. No notes
were acted on.

All "measured" below means Casio's own OS 02.20 on the emulator (CDP 9335, a US unit), compared with the
simulator in RGB565, pixel for pixel. The reference frames are in cgos/tests/keys1_ref.

## 1. SHIFT 0, SHIFT . and SHIFT x10: what they are

The key legends (read from the emulator's keyboard): SHIFT 0 is **CLIP** (a dashed box with an arrow), SHIFT . is
**PASTE**, SHIFT x10 is **CAPTURE** (a camera). User's Guide: "Copy and paste" and "Using the Screen Capture
Function". In CG100+ all three did nothing.

### SHIFT 0: CLIP (select a run to copy or cut)

What the OS does (measured):
- The clip icon replaces SHIFT's at x 16-38 of the status bar.
- LEFT/RIGHT move by whole items (a fraction is one). The run is lit white-on-black from the line's top to two
  rows below its bottom. UP and DOWN are ignored. SHIFT 0 again starts again.
- The cursor is drawn and blinks as usual at the moving end, as tall as the lit run. Inside the run it is lit
  with it, so it shows white. My first reading, "no cursor, and a fraction lit from 3 px in", came from frames
  in the blink's off phase. Two shots 500 ms apart showed the blink.
- OK or EXE opens the "Clipboard" popup (1 Copy, 2 Cut): the small panel, title centred, no check column. The run
  stays lit under the dimmed popup, and the icon is gone.
- Copy keeps the cursor where it was. Cut removes the run, with the cursor at its start. DEL deletes the run.
  AC, BACK or a typing key only end CLIP.
- OK on a history result line puts it in the input line and also copies it.

What changed:
- `calc.c`: the clipboard (one expression, kept across apps). CLIP and PASTE are in the SHIFT table, so they
  work in every editor that types through keypad_type/field_type (Calculate, Graph&Table rows, Statistics
  cells, Recursion, Equation...).
- While CLIP is on, `keypad_clip_filter` (called from keywait's os_key_filter) tags each key with K_CLIPKEY, so
  that an app's own key handling (EXE, OK, DEL, AC) can't act on it. The editor hands it to clip_key. A tagged
  key that no editor takes ends CLIP, so no app can get stuck in it.
- `math2d.c`: the run's highlight (sel_invert). The blink's saved "under" picture is lit the same way, so the
  cursor blinks correctly inside the run. A bug found on the way: the blink's redraw lit the run a second time
  and cleared its bottom two rows. Fixed: the redraw is done unlit.
- `popup.c`: popup_plain, the OS's small titled list (popup_choose with the title centred).
- `assets/mod_clip.png` (the icon) and `capt_box.png`, cut from the emulator.

How it was checked (keys1test, calc-clip-*):
- 24 frames match the OS's at 0 px, each in its blink phase: runs of 1-3 items, a fraction, after a digit, x,
  ")" or an operator, the whole line, an empty run, UP ignored, both popups.
- Copy-paste gives 1+21+2; Cut leaves 1 and pastes back to 1+2; DEL, AC and a typing key behave as above.
- Pasting with nothing copied does nothing; OK on a result copies 42.

### SHIFT .: PASTE

The clipboard is pasted at the cursor; with nothing copied, nothing happens. On Graph&Table's **Graph tab** it
draws the copied function over the graph, with no row added (measured: (x+2)(x-2) over y1=1). Leaving the tab
drops it (`gt_graph.c` gt_paste_graph).

Checked:
- gt-graph-paste: 5 px off the OS's frame, at a curve's end where the line leaves the window; 8 px is allowed.
- gt-graph-paste-no-row: the Function tab is unchanged.
- gt-graph-paste-gone: the paste is dropped when the tab is left.
- In a row: gt-clip-row, gt-clip-popup and gt-clip-paste, all 0 px.

### SHIFT x10: CAPTURE

What the OS does (measured, timed with CDP):
- It works over any screen, dialogs too.
- A box with a camera and "CaptNN" appears about 0.18 s after the key and stays 1.94 s.
- A key pressed meanwhile is kept and acts afterwards.
- The number goes up with each capture: Capt01, Capt02...
- SHIFT's icon is not in the picture.

What changed:
- `capture.c` (new) saves the screen to `Capt\CaptNN.bmp` (first free of 01-20; "Not Capt" when it can't):
  384x216, 16-bit 565, through the theme if one is on.
- keywait.c: the capture is taken at the next key wait, so SHIFT's icon is already gone, as on the OS.
- `lib/files.c`: file_mkdir, and names may have one "FOLDER\" in front.
- The simulator writes the same file under SIM_STORE.

Checked:
- gen-capt-box: 0 px against the scraped real frame.
- gen-capt-after: the screen back after the box, 0 px.
- gen-capt-files: Capt01.bmp and Capt02.bmp are written.
- gen-capt-bmp: a valid 384x216 bitmap of the screen.
- The format Casio itself writes, and folder creation on the CG100: DEVICE-TODO.

## 2. SHIFT FORMAT

What was wrong: SHIFT FORMAT (the ⟳ legend) did nothing.

What the OS does (measured): it opens the Format menu (1 Standard<->Decimal, 2 mixed<->improper, 3 Sexagesimal,
4 ENG, 5 Reverse ENG), for a fraction and for an integer. User's Guide ("FORMAT Key"): with the setting FORMAT
Key = Format Menu, FORMAT opens the menu and SHIFT FORMAT toggles.

What changed: in calc.c, SHIFT FORMAT does what FORMAT does under the other setting.

Checked (calc-shift-format-*):
- Five frames match the OS's at 0 px: the menu, 2, DOWN DOWN, Sexagesimal 0°20'00", and an integer.
- Under Format Menu, SHIFT FORMAT toggles there and back with no menu, and FORMAT opens the menu.

## 3. The SHIFT, ALPHA and CLIP icon on every screen

What was wrong: CG100+ showed the SHIFT/ALPHA icon only in some editors. On the OS it shows on every screen
(measured: HOME, the Catalog, Settings, Tools, the View Window, Graph&Table's list and tabs) and goes with the
next key. The icon is 23 columns wide: the 24th column of the cut pictures is the status bar's own (black on
Graph&Table's, not on HOME's).

What changed:
- keywait.c tracks SHIFT and ALPHA for every key. When a key wait starts, it draws the icon over whatever the
  screen drew.
- If the screen is not drawn again, it puts back what was under the icon, so nothing is left behind.
- An editor's own icon (keypad_mod_icon) has priority, and SHIFT ALPHA shows the lock icon.
- Graph&Table's list and row editor now draw it too.

Checked:
- gen-icon-*: Catalog, Settings and Tools at 0 px; HOME's icon at 0 px (the region badge differs: US vs UK).
- gen-icon-gone: SHIFT SHIFT, SHIFT then a key and ALPHA ALPHA leave the screen exactly as without them.
- gen-icon-alock: SHIFT ALPHA shows the lock icon.
- Graph&Table: gt-shift-row-edit, gt-shift-list, gt-alpha-list and gt-shift-button, all 0 px.

## 4. Graph&Table: SHIFT or ALPHA on a selected row

What was wrong: SHIFT on a selected row opened the row for typing at once. The OS keeps the row selected and
shows the icon (measured). The next key then starts the row with the shifted function.

What changed:
- `gt_func.c`: SHIFT/ALPHA on a row only set the modifier. A key that types nothing (an arrow, OK, DEL...)
  drops it. This drop is not measured on the OS: it is in TODO "keys1 remaining".
- A bug found on the way: ALPHA then XTT (the A key) started the row with x instead of A, because the row's
  first-key path ignored ALPHA. The full run caught it: gt4test (9 checks), ez3test (1) and gttest2 (8) fell,
  and all are back at baseline.

Checked: gt-alpha-row (y1=A); gt-shift-list and gt-alpha-list at 0 px; gt4test, gttest2 and ez3test at
baseline.

## 5. Extra: held DEL repeats again with CG100+'s extras

What was wrong: since ez2, held DEL gave one press, as on the OS (OS 02.20 repeats only the arrows). Sayer liked
the repeat.

What changed:
- `lib/keys.c` gets `key_del_repeats`. keywait.c sets it from os_extras on every key, so the setting takes
  effect at once.
- With it on, DEL repeats exactly as the arrows: 500 ms, then every 50 ms, with the same no-burst stall rule.
- With the extras off (SIM_VANILLA, plain Casio), DEL gives one press, as before.

Checked:
- ez2test (26 -> 29): keys-del-plus (lib/keys.c on the host: DEL held 2 s gives the same key times as LEFT,
  31 keys) and keys-del-no-burst (at 80 ms a step, one key a step).
- ez2test hold-del-plus: in the simulator, DEL held 700 ms with extras on equals 6 presses, not 5.
- ez2test hold-del: with extras off, still one press.
- keys1test calc-del-held-os and calc-del-held-plus.

## 6. Every SHIFT and ALPHA legend (the key chart)

Read from the emulator's keyboard at 5x zoom, and listed in KEYS-STATUS.md. Each was typed in the simulator:
- SHIFT: →, mixed fraction, ⁿ√, log_a, log, ln, :, sin⁻¹/cos⁻¹/tan⁻¹, =, π ∠ i, INS, OFF, [ ], r θ, °'", (−), ≈,
  A-LOCK. All were right; CLIP, PASTE, CAPTURE and ⟳ were the missing ones (sections 1-2).
- ALPHA: A-Z, space, " and Ans. All right.

## 7. KEYS.md, rule by rule: KEYS-STATUS.md

| Status | Rules |
|---|---:|
| ok | 68 |
| fixed | 11 |
| missing | 6 |
| open | 218 |
| n/a | 324 |

- **n/a**: the 12 apps that are "Not built yet" in CG100+, and Exam Mode (private).
- **missing**: HOME > SETTINGS's "Website" QR page (4 rules), and the Matrix tab's CSV Load/Save (2).
  Both are in ~/dev/cg100/TODO.md "keys1 remaining", with every open rule by section.

I stopped at this clean point: the key legends and General and Calculate are done; the other built apps'
rules are listed there.

## Tests and frames

- No existing frame was re-recorded, and no test was removed or weakened.
- `tests/run.sh` and `baseline.txt`: new keys1test 62 62; simtest 268, calctest 1865 and ez2test 29 raised.
- KEYS1 emulator frames: `tests/keys1_ref`, 42 PNGs. Two of them come from the scrape: gen-capt-box is cc83818d
  and calc-empty is 1fa9e55e.

## For the real calculator (~/dev/cg100/DEVICE-TODO.md, "keys1:" lines)

- The capture's timing and buffered key.
- The Capt folder and files, compared with what Casio's own capture writes.
- BFile_Folder creation.
- Held DEL with the extras on and off.
- CLIP / PASTE on the device and across apps.
- The SHIFT/ALPHA icon on every screen.
- SHIFT FORMAT.
