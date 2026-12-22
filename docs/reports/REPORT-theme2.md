# THEME2: themes that recolour everything, nine more, a picker, and no sweep

Sayer, 8 Dec 16:53: "some themes need to be fixed, they break the appearance of a lot of things ... not
changing the colour of app icons so some themes make the entire thing look like camouflage, also need more
themes and a proper selector rather than the drop down". 8 Dec 23:14, Femboy: "screen tearing type thing".

Branch theme2, from main af01c2e. Inbox (~/dev/cg100/inbox-theme2.md): missing at every check (the start,
before each major step, before the finish), so no notes were acted on.

## How it was checked

- **tests/run.sh: ALL AT BASELINE** (CGOS.g3a built first, so puttest has its file). Scores that went up:
  themetest 375 → **618** (the nine new palettes add their rows of checks: 9 × 27), femboytest 152 → **179**
  (its "no extras in the other themes" check now covers 20 themes, not 11), and the new **theme2test 336 336**,
  in run.sh's list through baseline.txt. No suite's recorded frames were re-recorded.
- **Every suite in a theme** (`tests/themeall.sh <theme>`, which replays every suite with the theme on and
  checks each frame's contrast), with two new audit logs on: `SIM_PANELCHECK` (each frame the panel gets is
  compared with the whole frame mapped afresh) and `SIM_LITLOG` (a black lit bar nobody tagged). **All 21
  themes:** every suite at its baseline except boot2test (57/59) and keys1test (61/62), which fail the same
  way in a theme on main (they read shown colours while SIM_THEMECHECK hands them Casio's); **0 panel
  mismatches, 0 untagged lit bars** in every theme; THEMECHECK clean but for one Dark Calculate frame (red text
  on the bar, 3.55:1; a suite runs it in Dark whatever theme is set) that main has too. The runs found five
  picture shades merging (Distribution's lit pictures in Femboy and Lavender, a System screen's light blues in
  Sky, Slate and Mono): fixed by the palette changes in 3, then those themes' runs were repeated, clean.
- **Calculator build: 0 errors**, CGOS.g3a **1,511,508 bytes** (under 2 MiB). No warnings from theme.c or sysapp.c.
- **Real calculator:** nothing was flashed or copied. Six `theme2:` lines are in ~/dev/cg100/DEVICE-TODO.md
  (no sweep when switching screens, no stale rows from the frame buffer, the cursor blink, a fallback note if
  the buffer is wrong, the picker against the applied themes, icons on the real panel).
- **Contact sheets:** `docs/shots/theme2-audit/`: `NN-<theme>-main.png` (main, 13 themes) and `NN-<theme>-theme2.png`
  (this branch, 22 themes), 31 screens each.

## 1. The audit (THEME-AUDIT.md)

Every theme of main over 31 screens from HOME, as contact sheets, plus every suite in each theme. Twelve
findings, listed with the themes and screens they hit and what happened to each. The worst: the icons
(below), the glaring active tab, Casio lit rows nobody tagged, Femboy's hearts between a name and its value,
the small popup list, and the sweep.

## 2. Fixes (src/theme.c, src/sysapp.c)

**App icons (the "camouflage").** *Wrong:* the theme mapped only black, white and Casio's named colours;
everything else went to the panel as it was, so every theme showed Casio's blue/orange/yellow icons. *Changed:*
each palette has three icon colours (`ic1` blues/purples, `ic2` reds/oranges, `ic3` yellows/greens). An icon
pixel is split into white, black and colour parts (as in HWB); the white part takes the page, the black the
ink, the colour part the theme's icon colour of its hue family, keeping its hue offset (up to 30°) from that
family's Casio colour, so Casio's navy outlines and bright blue fills stay apart. Where the ink is near the
icon colour, the black part goes halfway to the page instead. On a lit row (the HOME tile) the icon colours
are pushed towards the row's text colour until they show (3:1). Light has Casio's own three colours: nothing
changes. *Checked:* theme2test 1 (each theme's icon colours 3:1 on its page, dE ≥ 20 apart) and 2 (on four
HOME states in 21 themes fewer than 5% of Casio's coloured pixels are left, and every frame passes the
simulator's readability check: an icon's shades stay dE ≥ 3 apart).

**The active tab.** *Wrong:* a tab bar's active tab is white inside the black bar; mapped as a bar colour it
stayed a near-white bar (#E8E8E8 on Dark's #101418). *Changed:* the active tab is found (the long white run of
the tab bar's top) and drawn in the page's colours in a light theme, the lit row's in a dark one.
*Checked:* theme2test 3, every theme. The simulator's contrast check knows the tab (sim.c class 5).

**Casio's lit rows that are not tagged.** *Wrong:* lit rows drawn by Casio's own code (Num Ineq's and
Polynomial's degree rows, the solver's Eq:, Binomial's Tail, the Statistics cell cursor, View Window's Draw
pill, Recursion's row and others in about 20 files) stayed ink bars: white bars in the dark themes.
*Changed:* `find_lit` finds a black box (≥ 48 wide, ≥ 12 tall, dark edges, at least half dark) on the rows
that changed and maps it as a lit row; the screens were not touched. *Checked:* theme2test 4 (11 screens × 4
themes, SIM_LITLOG empty) and SIM_LITLOG empty over every suite in Dark and Femboy.

**Femboy's hearts.** *Wrong:* "Angle ♥ Degree", "History (Pin) ♥ No Data", a heart in the Graph&Table entry
row before its … button: the heart read as part of the value. *Changed:* the heart goes only after a row's
last words (nothing after it but a chevron). *Checked:* femboytest: Settings, Catalog, Graph&Table and the
picker have no heart (4 checks replace 4 "heart" checks), Tools, Search, System, Display Settings keep theirs.

**"Casio Unlocked" on Display Settings.** *Wrong:* the value ran into "Theme". *Changed:* a value too wide
for the row is drawn in the menu font. *Checked:* theme2test 5.

**tests/themeall.sh** sets `SIM_LOWER=0` as run.sh does since EZ3: without it 17 suites failed in every
theme on main for no theme reason.

## 3. Nine new themes (palettes 13 to 21)

Femboy keeps number 12 (a saved Femboy stays Femboy) and stays the last card of the picker.

| Theme | page / text | bar | lit row | icons (blue, orange, yellow families) |
|---|---|---|---|---|
| Arctic | #2E3440 / #ECEFF4 | #3B4252 | #4C6A96, white | #88C8DC #E0956E #EBCB8B |
| Grape | #1E1530 / #F0E8FF | #2D2148 | #7A3FC8, white | #B48CFF #FF7AC0 #FFD870 |
| Coffee | #2A1F1A / #F3E8DC | #3A2A22 | #8A5A3A, white | #E0A868 #F07858 #F3D9A8 |
| Paper | #F7F1E3 / #2B2620 | #4A4036 | #5A4E42, white | #3A5A8A #A8502A #7A6A30 |
| Neon | #07060D / #F2F2FF | #14121F | #D0109E, white | #30E8FF #FF3AC8 #B8FF40 |
| Lavender | #F6F3FF / #241E40 | #4A3A8C | #6A4FC8, white | #6A48C8 #D2507E #288C8C |
| Amber | #140E04 / #FFC266 | #241A08 | #A86A10, black | #FFB040 #FF7A3A #FFE8A0 |
| Sky | #F2F8FF / #0E2A47 | #1E5FA8 | #1E6FD0, white | #2A7AD8 #C86E00 #3A9A6A |
| Slate | #EEF1F4 / #1C2430 | #2F3B4A | #3F5A7A, white | #3E6E9C #C86A3A #3A9488 |

Each passes themetest (text 4.5:1 everywhere, the graph colours 3:1 on the page and dE ≥ 20 apart, the grid)
and theme2test (icon colours). Accent: a blue in every theme, because it is also the Blue graph colour that
Plot/Line Color names (theme1's rule). The old themes got icon colours too; Mono's are muted slate, brown and
green (its greys made an icon's shades merge), Casio Unlocked's blue is a pale steel blue, Midnight's a
little deeper, Femboy's a deeper purple (#8A4FD0), and the light-blue fill of Sky (#C0DCFF), Slate
(#C6D4E4) and Mono (#C8CCD4) a shade deeper: each to keep a picture's shades told apart where the
readability check found them merging.

## 4. The picker (src/sysapp.c theme_page)

*Wrong:* System > Display Settings > Theme was Casio's small popup: five names at a time, nothing to see,
16 entries at most. *Changed:* the same place opens a full-screen picker: three cards a row, two rows on
screen, each card a small HOME in that theme's colours (status bar, the first tile lit, six icons in its icon
colours, labels), its name under it. The arrows move (UP/DOWN a row; DOWN on a short last row goes to the
last card), EXE or OK applies and saves, BACK leaves the theme as it was, HOME goes HOME. The focused card has
a thick frame and its name on a lit bar; the current theme's name has a tick; a scrollbar on the right. Cards
are drawn in their own colours (`theme_raw_rect`: the theme in use does not map them). CG100+'s Settings
has no Theme entry (checked), so this is the only place.
*Checked:* themetest 4 (order, scrolling, OK on Dark shows and saves it, restart, opens on Dark with its name
lit, back to Light is Casio's HOME, BACK); theme2test 6 (each of the 22 cards chosen with RIGHT×k OK and
saved; LEFT stops; DOWN/UP; EXE; HOME; the tick; Light's card white inside Dark, Dark's card dark inside
Light; readable in Dark, Femboy, Paper); femboytest (Femboy last).

## 5. EXTRA: the sweep, and the cost to the panel

*Wrong:* theme1 mapped the frame 8 rows at a time into strips while the DMA sent the previous strip, reading
VRAM uncached pixel by pixel: the panel showed each new screen growing downwards, worst in Femboy (its
gradient per pixel). And every row of every frame was mapped, even when one digit changed.
*Changed (theme.c, Rows and the calculator part):*
- The theme keeps a whole themed frame (`fbuf`, kmalloc'd from the "_ld1" arena, used through its uncached
  P2 alias, 32-byte aligned). Each frame: every VRAM row is hashed (FNV-1a over 32-bit words); a row is mapped
  again only if its pixels or its surroundings changed (bars, tabs, lit rows, picker cards, Femboy's sprites
  and cursor). Then the whole buffer goes to the panel in **one DMA, as Light sends VRAM** — nothing is mapped
  while the panel is being written, so there is nothing to sweep. Should the buffer not be there, the old
  strip path is the fallback.
- VRAM is read through the cache with each 32-byte line dropped first (`ocbi`), not uncached pixel by pixel.
- Equal pixel pairs are mapped as one 32-bit read and write; Femboy's gradient is computed once per bar width.

*Measured* (tests/themecost.py, new: the simulator counts this PC's instructions in the mapping for every
frame, `SIM_PANELCOST=1`; "before" is main's simulator with the same counter around theme1's mapping).
Light adds **nothing** on both (it sends VRAM as it is). Mean instructions per frame:

| Theme | switching screens, main | theme2 | typing, main | theme2 |
|---|---|---|---|---|
| Dark | 1,206,458 | 1,209,939 | 838,256 | 480,883 |
| Casio Unlocked | 1,204,950 | 1,204,350 | 838,111 | 479,534 |
| High Contrast | 1,202,154 | 1,209,880 | 837,862 | 480,873 |
| Midnight | 1,206,458 | 1,209,950 | 838,256 | 480,885 |
| Ocean | 1,206,458 | 1,209,940 | 838,256 | 480,883 |
| Forest | 1,206,458 | 1,209,889 | 838,256 | 480,871 |
| Sunset | 1,202,154 | 1,209,671 | 837,862 | 480,823 |
| Solarized Light | 1,202,154 | 1,209,939 | 837,862 | 480,883 |
| Solarized Dark | 1,206,458 | 1,209,939 | 838,256 | 480,883 |
| Mono | 1,204,416 | 1,201,048 | 838,070 | 478,965 |
| Mint | 1,202,154 | 1,209,912 | 837,862 | 480,877 |
| Femboy | 1,326,051 | 1,262,390 | 995,008 | 506,748 |
| Arctic | — | 1,209,939 | — | 480,883 |
| Grape | — | 1,209,884 | — | 480,874 |
| Coffee | — | 1,209,730 | — | 480,832 |
| Paper | — | 1,209,939 | — | 480,883 |
| Neon | — | 1,209,882 | — | 480,873 |
| Lavender | — | 1,209,886 | — | 480,874 |
| Amber | — | 1,209,710 | — | 480,822 |
| Sky | — | 1,209,947 | — | 480,885 |
| Slate | — | 1,209,946 | — | 480,884 |

Typing (OK 1+2×3−4÷5 EXE …): **−43% in every theme, −49% in Femboy**, 43 rows mapped a frame instead of
224. Switching screens (HOME, apps, System): about main's cost (±0.6%; Femboy −5%) while it now also hashes
every row and looks for untagged lit rows: 129 of 224 rows mapped a frame. The first frame of a run (nothing
mapped yet) is the dearest, about 2.0 M. In instructions a switch costs what theme1 did; what changes on the
calculator is *when* the panel gets the frame: whole and at once. Only the real panel can show that, so it is
a DEVICE-TODO line.
*Checked:* theme2test 7: every frame of a 32-key screen-switching run and an 18-key typing run, in all 21
themes, is the whole frame mapped afresh (SIM_PANELCHECK), typing maps ≤ 60 rows a frame and costs under
75% of theme1's, switching no more than theme1's, Light adds nothing.

## Files

src/theme.c (the palettes, icon recolouring, the active tab, lit-row finding, the frame buffer and changed
rows), src/theme.h, src/sysapp.c (the picker, the Display Settings row), sim/sim.c (SIM_PANELCOST,
SIM_PANELCHECK, SIM_LITLOG, the tab and the cards in the contrast check), tests/theme2test.py (new),
tests/themecost.py (new), tests/themetest.py and tests/femboytest.py (the picker), tests/themeall.sh,
tests/baseline.txt, THEME-AUDIT.md, docs/shots/theme2-audit/.
