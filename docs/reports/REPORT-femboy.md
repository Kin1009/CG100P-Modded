# FEMBOY: the Femboy theme, public, at the very bottom of the list (Sayer, 7 Dec 17:47)

"make it go public but put it at the very bottom of the themes cuz its funny" … "obv fem gets extra stuff".

Branch femboy, from main 08375c4 (theme1 was already merged on main: 2349437, so nothing to merge).
Inbox (~/dev/cg100/inbox-femboy.md): missing at every check (the start, before each major step, before the
finish), so no notes were acted on.

## How it was checked

- **tests/run.sh: ALL AT BASELINE.** Every suite scores its baseline. themetest goes 348 → **375** (the Femboy
  palette adds its rows of checks) and the new **femboytest 152 152** is in run.sh's list through baseline.txt.
- **Every suite once in Femboy** (`tests/themeall.sh femboy`): ALL AT BASELINE and `THEMECHECK: every frame
  readable` (thousands of frames, each checked for text contrast 4.5 and strokes told apart).
- **Calculator build: 0 errors**, CGOS.g3a 1,474,520 bytes (under 2 MiB; main was 1,469,420 + this job's code).
- **Speed (costtest, the simulator's instruction count per key, 579 keys):**
  - Light (the default) runs no theme code: its costs are main's (main's sim built from 08375c4 and run on the same
    table: the same 15 keys SLOWER than the old baseline on both; the rest are ±0.4% graph-solver noise either way).
  - Femboy against Dark (the theme it adds to): total 863.4 M against 860.4 M instructions (+0.3%), the worst key
    +3% (a popup move: the lit row is scanned for the heart's place). **No key** is over costtest's fail line
    (15% and 30,000) against Dark. A first version scanned every row of the lit bar and cost +18% on popup moves;
    it now scans only the heart's own rows, with an early stop.
- **Real calculator:** none on the rig (`rig status`: not connected). Five `femboy:` lines are in
  ~/dev/cg100/DEVICE-TODO.md (the list, the splash, the cursor's blink leaving no pink behind, readability on the
  real panel, pan speed).
- **Screenshot sheets:** docs/shots/femboy-sheets/
  - `femboy-extras.png`: the 21 screens femboytest replays from HOME (first HOME with the splash, HOME after a
    key, the cursor shown / blinked off / back, every lit-row kind, the Theme list with Femboy last).
  - `12-femboy.png`: themetest's 14 main screens in Femboy.
  - `all.png`: every theme side by side, Femboy in the last row.

## 1. The palette (src/theme.c, the last entry of palettes[])

**What was wrong.** There was no Femboy theme.

**What changed.** One more palette at the END of `palettes[]` (index 12: saved settings keep their meaning):

| part | colour | contrast |
|---|---|---|
| page / text | soft pink #FFF6FA / deep plum #3A1940 | 14.5 |
| status bar and tab bar | a gradient, rose #C03A7C at the left to lavender #8456C0 at the right, white text | 4.94 at its worst point (every column checked) |
| lit rows (selection bars) | hot pink #C8317A, white text | 4.85 |
| Casio's blue (titles, brackets, the Blue graph) | periwinkle blue #3D5CD6 | 5.4 |
| grey text | mauve #7A5E78 | 5.4 |
| Casio's light-blue fill | baby blue #D4E8FF (plum text 12.4) | |
| graph Red / Green / Magenta / Cyan / Yellow | hot pink-red #D81B67 / #2A8550 / lavender-purple #9A3CC8 / baby blue #1A80B0 / gold #9C7400 | 4.5 / 4.3 / 5.1 / 4.1 / 4.0 on the page (need 3); closest pair ΔE 34 (need 20) |

- **"Hot-pink accents where Light uses red/blue":** Light's red is hot pink everywhere (the Red graph, red marks).
  Casio's blue stays a blue (periwinkle), because it is also the **Blue** graph colour that Plot/Line Color names:
  a pink "Blue" would be a wrong label (theme1's rule: each graph colour keeps its name). Magenta becomes lavender,
  Cyan baby blue, so curves are pink / lavender / blue and stay told apart (ΔE ≥ 34).
- The page's light-blue fill (Casio's 0x967f) is baby blue; the popup dimming and the bezel are plum.

## 2. At the very bottom of the Theme list (src/sysapp.c theme_page)

**What changed.** System > Display Settings > Theme lists every palette without extras first, then those with
extras. So Femboy is the last row (badge C) now, **and stays last** if a theme is added later (it gets an index
after Femboy's, but is listed above it). The saved value is still the palette's index.

**Checked (femboytest, the novice's keys from HOME):** DOWN×4 RIGHT×2 OK, DOWN×4 OK, DOWN DOWN, OK, DOWN×12: the
list's last row is Femboy, the rows above are the other themes in order; OK shows Femboy at once and says so on the
row; CG100P.CFG holds 12; a restart starts in Femboy (with its splash); the list opens on Femboy, checked.

## 3. The extras (theme.c, FEMBOY; theme.h documents them)

**How they are drawn.** Like theme1's palette, on the way to the display (`theme_frame` / `theme_row`): VRAM,
every screen, every key and every position are exactly as in any other theme. They are behind the palette's own
flag (`palette_t.extras`, set only on Femboy). **Each one is drawn only where the frame is empty** (the bar's,
the lit row's or the page's own colour all round it), so it can never cover text, a picture or a line.

- **Gradient headers:** the status bar and the tab bar are rose → lavender across the frame (worked out again if
  Full Screen changes the frame's width). Bar text stays white on every column (≥ 4.94).
- **A heart in the status bar:** 9 × 8, pastel pink, 8 columns in from the right end, when that place is empty
  (it is on every screen the suites replay).
- **Heart cursor:** the normal cursor is hot pink with a heart on its top, 7 wide, whose point runs into the
  3-px bar (`.XX.XX. / XXXXXXX / XXXXXXX / .XXXXX. / ..XXX..`, the top middle notched). The heart's sides are
  drawn only over the page, never over a character next to it. It is the same cursor box and blinks with it:
  in Femboy the blink's screen update is 2 columns wider on each side, so the heart goes with the bar. The small
  (exponent) cursor is hot pink; INS's arrow is left as it is.
- **Hearts next to the selected row:** a lit list row (popups, System, Catalog, search, Graph functions …) gets a
  7 × 6 pastel-pink heart in the first clear stretch of 44 columns after the row's name, 8 columns into it. Pastel
  pink, not the row's white text colour, so it reads as decoration and never as part of the row (e.g. "y3:").
  The first version put it after the first word: "Backlight ♥ Level" in the big System font, and next to values;
  the 44-column rule fixed both.
- **Sparkles on the selected HOME app:** the lit HOME tile gets a white sparkle (7 × 7) in its empty top-left
  corner and a small one (5 × 5) bottom-right. A tall lit row (Equation's types, Distribution's list) gets them
  where its corners are empty.
- **Pastel-tinted icons:** pictures on the page (HOME icons, System icons) lean pastel: their light colours 3/8
  to pastel pink, middle ones 1/8, dark lines unchanged. Icon shades stay told apart (the readability check).
- **Splash line:** when CG100+ starts on HOME, its status bar says **"you've got this, cutie"** (small OS font,
  white) between the HOME title and the heart, until the first key. It is drawn once into VRAM before HOME draws
  (in the OS's own font from flash) and kept as a mask, so it is not a screen's text (not in SIM_TEXTLOG) and adds
  no time to the start. It does not show when CG100+ reopens an app after SHIFT AC.

**Readability first.** The extras add no text pairs except the bar gradient (checked on every column). The
simulator's frame check runs on the frame without the overlays (sim.c: the cursor's notch and heart sit on purpose
over page and bar pixels), and femboytest checks the overlays separately: every pixel they change is, in Casio's
colours, the page's white or the bar's / lit row's black.

**Checked (femboytest, 152 checks, from HOME with the novice's keys, 21 screens):** each extra is found as the
difference between the frame and the same frame with the overlays left out (SIM_FBPLAIN), and each must be there:
the status heart (46 px), the gradient (rose at x 0, lavender at the right, > 20 colours, bar text ≥ 4.5 on all),
the splash (right of the title, left of the heart, not in the text log, gone after one key), a lit row's heart (27
px, 7 × 6), the tile's sparkles (17 + 9 px), the cursor (hot pink, heart 7 wide; gone after PAUSE=500, back after
PAUSE=1000, as the blink); no hearts where nothing is lit and no sparkles on list rows. On every screen the extras
cover nothing, the frame in Casio's colours is Light's (nothing moves), and it passes the readability check. The
11 other themes have none of it (frames with and without SIM_FBPLAIN identical, no heart colour, a plain bar).

## Tests added / changed

- **tests/femboytest.py** (new, 152 checks, run.sh + baseline.txt): above. `--sheet FILE` writes the sheet.
- **themetest** 348 → 375: its palette and per-screen checks pick Femboy up by themselves.
- **sim.c:** `SIM_FBPLAIN=1` (the overlays left out); `--palettes` prints `ex=`; the splash is drawn at the OS
  start as main.c does (with the text log off); SIM_THEMECHECK checks the frame without the overlays.
- No suite count went down; no reference frame changed.

## Known limits

- Lit bars that theme1 did not register as lit rows (Trig Solve's Eq field, a list cell, the Statistics cell
  cursor) stay plum "ink" bars in Femboy, as in theme1's other themes, and get no heart.
- cg100-remote screenshots read VRAM, so they show Casio's colours and no extras; only the panel shows them.
- The device cost is not measured: over Dark, a Femboy frame adds the gradient pass on the bar rows (~17,700
  compares) and a few small bitmaps; DEVICE-TODO asks for pan speed against Dark.

## Rules: one note

Rule 5 vs themes is as theme1 said: Light is Casio's look exactly and is the default; Femboy only changes colours
and draws decoration in empty space, never a key, word or layout. The splash line is a one-off decoration in an
opt-in theme (rule 7 "less is better" is about help and hints), so I kept it short and gone at the first key.
