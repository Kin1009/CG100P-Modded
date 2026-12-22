# THEME-AUDIT: every theme on CG100+'s main screens (job theme2, 9 Dec 2026)

Sayer, 8 Dec 16:53: "some themes need to be fixed, they break the appearance of a lot of things ... not
changing the colour of app icons so some themes make the entire thing look like camouflage, also need more
themes and a proper selector rather than the drop down". 23:14: Femboy's "screen tearing type thing".

## How

main (af01c2e) was built into the simulator and each of its 13 themes run over 31 screens from HOME
(`SIM_APP=os SIM_VANILLA=1 SIM_RAD=1 SIM_LOWER=0`, as the suites run): HOME (3 states), Calculate (result,
Math ERROR, Tools, Settings, Catalog, Variable, Show Working, the ∫ result), Search, Equation (menu,
Polynomial, Solver), Distribution, Binomial, Statistics, Graph&Table (functions, graph, Tools, Graph Solve,
View Window, Plot/Line Color), Num Ineq, Recursion, Conic Graphs, System Manager, Display Settings, the
Theme list. Contact sheets, one per theme:

- `docs/shots/theme2-audit/NN-<theme>-main.png`: main, the 13 themes, as found.
- `docs/shots/theme2-audit/NN-<theme>-theme2.png`: the same 31 screens on branch theme2, all 22 themes.

The simulator's checks ran too: `tests/themeall.sh <theme>` (every suite in a theme, each frame checked
for contrast), and a new audit log (sim.c `SIM_LITLOG`: a black bar >= 40 x 12 that Casio draws as a
lit row but nobody tagged, so the theme left it ink-black or ink-coloured).

## What was wrong, and what happened to it

| # | Found on main | Themes | Where | Now (theme2) |
|---|---|---|---|---|
| 1 | **App icons keep Casio's blue, orange and yellow.** Only black and white were mapped; the icons' colours went to the panel as they were. On Forest's green, Ocean's teal, Sunset's warm page, Mono's grey, the icons are Casio's colours on a foreign page: the "camouflage" | all 12 | HOME (every page), Equation/Distribution menu pictures, Binomial's chart, Plot/Line Color swatches' frames | **Fixed.** Each theme has three icon colours (blues, oranges, yellows/greens); every icon pixel keeps its white, black and colour parts and takes the theme's colour of its hue family (src/theme.c `recolour`). Checked: <5% of Casio's coloured pixels left on 4 HOME states in 21 themes, every frame readable (theme2test 2) |
| 2 | **The active tab of a tab bar is a glaring near-white bar** in the dark themes (Dark: #E8E8E8 under "Function" on a #101418 screen) | Dark, Casio Unlocked, Midnight, Ocean, Forest, Solarized Dark (white in the light ones too, against a tinted page: Femboy, Mint, Solarized Light) | Calculate, Equation, Distribution, Statistics, Graph&Table, Num Ineq, Recursion, Solver, Binomial | **Fixed.** The active tab is found (the tab bar's white run) and drawn as the page in light themes, the lit colour in dark ones (theme2test 3, every theme) |
| 3 | **Casio's lit rows that no screen registers stay ink bars**: a white bar (Dark) or the ink colour, not the theme's lit colour | all dark themes; ink-coloured bars in the light ones | Num Ineq's degree row, Polynomial's degree row, Solver's Eq: row, Binomial's Tail row, Statistics' cell cursor, View Window's Draw pill, Recursion's row, and more (SIM_LITLOG found them in about 20 source files) | **Fixed** without touching those screens: theme.c `find_lit` finds a black box (>= 48 wide, >= 12 tall, dark edges, at least half dark) on the changed rows and maps it as a lit row. SIM_LITLOG is empty over every suite in Dark and Femboy (theme2test 4) |
| 4 | **Femboy's heart sits between a row's name and its value**: "Angle ♥ Degree", "Theme ♥ Femboy", "History (Pin) ♥ No Data", and in the Graph&Table entry row before its … button | Femboy | Calculate Settings, Catalog, Display Settings, Graph&Table | **Fixed.** The heart goes only after a row's last words (nothing but a chevron after it); rows with a value or a button have none (femboytest) |
| 5 | **"Casio Unlocked" runs into "Theme"** on Display Settings (the value in the big font is wider than the room) | Casio Unlocked | Display Settings | **Fixed.** A value too wide for the row is drawn in the menu font (theme2test 5) |
| 6 | **The Theme list is Casio's small popup**: 5 rows, names only, no idea what a theme looks like; it could hold 16 at most | all | System > Display Settings > Theme | **Replaced** by a full-screen picker: a card per theme (a small HOME in its own colours), arrows, EXE/OK to apply, BACK leaves it as it was, the current one ticked, Femboy last |
| 7 | **Femboy's top-to-bottom sweep**: the theme was mapped 8 rows at a time while those rows were sent, so the panel showed the new screen growing downwards (theme1 did the same in every theme, Femboy's per-pixel gradient made it visible) | all themes; worst in Femboy | every screen change | **Fixed**: the frame is mapped first into a whole-frame buffer (only rows that changed), then sent in one DMA, as Light sends VRAM. Measured below; a DEVICE-TODO line asks for the real panel |
| 8 | **The mapping was slow**: every row of every frame was mapped from uncached VRAM, even when one digit changed | all | typing, cursor blinks | **Fixed**: rows are hashed, only changed ones mapped; VRAM read through the cache with each line dropped first. Typing: 838,256 → 480,883 instructions a frame (Dark), rows mapped 224 → 43 |
| 9 | **tests/themeall.sh did not set SIM_LOWER=0** (run.sh does since EZ3), so 17 suites failed in every theme on main for a reason that has nothing to do with themes | the test script | | **Fixed** (one line) |
| 10 | Casio's blue (titles, the Blue graph) stays blue in the warm themes (Sunset, Coffee, Amber) | Sunset and the new warm ones | titles, Blue graph | **Kept, on purpose**: it is also the Blue graph colour that Plot/Line Color names; a non-blue "Blue" would be a wrong label (theme1's rule). It is a readable blue in each (4.5:1 or better) |
| 11 | SHIFT 0's clipboard selection (narrower than 48 pixels) stays ink-on-page inverse, not the theme's lit colour | dark themes | Calculate | **Kept**: it is the editor's own inverse text, readable (contrast of the theme's ink and page); boxes below 48 pixels are text, not rows, and tagging them would catch characters |
| 12 | Red text on the bar (one Calculate frame, 3.55:1 in Dark) | Dark | Calculate | Pre-existing on main, unchanged: the same frame and score on main |

## New themes

Nine, each with a page, text, bar, lit row, accent, the five graph colours and three icon colours, all
passing themetest's checks (text 4.5:1, graph colours 3:1 on the page and dE >= 20 apart) and theme2test's
(icon colours 3:1 on the page, dE >= 20 apart):

Arctic (polar night blue-grey), Grape (deep purple), Coffee (dark roast brown), Paper (warm off-white, ink
brown), Neon (black, magenta lit rows, cyan icons), Lavender (pale lavender, violet), Amber (amber-on-black
terminal), Sky (pale blue, blue bars), Slate (cool grey-blue). Femboy stays last in the picker.
