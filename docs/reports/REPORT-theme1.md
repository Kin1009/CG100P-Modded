# THEME1: themes (Sayer, 7 Dec 17:46)

"if we are just building colour palette tables then we add in loads of themes".

Branch theme1, from main 1ad19ee. Inbox (~/dev/cg100/inbox-theme1.md): missing at every check (the start, before
each major step, and before the finish), so no notes were acted on.

## How it was checked

- **tests/run.sh: ALL AT BASELINE.** Every suite has the same score as before, plus the new **themetest 348 348**
  (in run.sh's list through baseline.txt).
- **Every screen suite was also run in every theme, not just Dark** (new tests/themeall.sh, below). The result for each of the 11 themes:
  ALL AT BASELINE and `THEMECHECK: every frame readable`. This covers the thousands of frames the suites replay.
- **Calculator build: 0 errors.** CGOS.g3a is 1,469,420 bytes, under 2 MiB. ez2's report gave 1,463,508 for main.
- **Real calculator:** none was on the rig (`rig status`: not connected). Five lines are in ~/dev/cg100/DEVICE-TODO.md
  (theme1:). The most important is the first: the Dark frame goes to the display by DMA from new buffers, which only
  the device can show working.
- **Screenshot sheets:** docs/shots/theme1-sheets/. There is one sheet per theme with 14 main screens (00-light.png …
  11-mint.png), and all.png shows every theme side by side. `tests/themetest.py --sheets DIR` makes them again.

## 1. The palette layer

**What was wrong.** There was no theme. CG100+ draws Casio's screens pixel for pixel, mostly from pictures cut from the
real OS: status bars, tabs, popup panels, icons and badges. Colours are written as Casio's own values in about 60
source files.

**What changed: a palette applied on the way to the display (src/theme.c, theme.h).**

### How a frame is drawn
- Every screen still draws Casio's colours into VRAM. So VRAM, every screen test and the **Light theme are exactly as
  before**. With Light nothing is mapped: gint's own `dupdate` runs, at no cost.
- In any other theme, `dupdate()` and `cg_update_rect()` (the cursor blink) are wrapped (`-Wl,--wrap` in
  cgos/CMakeLists.txt). The wrapper sends each row through `theme_row()`, which gives every Casio colour the
  palette's colour:
  - white → **bg**, black → **ink** (text, the maths font, OS font glyphs, axes, the cursor);
  - Casio's blue 0x001f → **accent** (titles, input brackets, checks; it is also the Blue graph colour);
  - the graph colours red, green, magenta, cyan and yellow → their palette entries;
  - Casio's greys 0x8410 and 0x7412 → **muted**;
  - its light-blue fill 0x967f → **hi**.
- **Status bar and tab bar:** a frame whose rows 0-22 (or its last 23 rows) are at least half black has a bar there.
  Those rows use **bar / bar_ink**. Every one of the 3,639 scraped OS frames has the status bar. A screen without a
  bar keeps its page colours.
- **Lit rows:** the selection bar of a list, a lit HOME tile, a lit cell, a selected history line.
  - The code that draws one also calls `theme_sel_rect()`. When the frame is shown, the black and white in that box
    become **sel / sel_ink**, and so does whatever was drawn on the bar after it (text, badges, checks).
  - This is done for every popup list (popup.c), System's three lists, Calculate (history, variable list),
    Graph&Table's function list and templates, Recursion, Equation (type, degree, cells, results), Distribution's
    list, the list cells, Matrix cells and the HOME tile (its rounded corners are measured).
  - Any other lit bar still reads well as an ink bar under page-coloured text.
- **Popups:** the checkerboard that dims the screen behind a popup → **dim**. The black round the 384 × 216 frame
  → **bezel**.
- **The graph grid** (Casio's cyan lines and dots) gets its own colour in a theme: 3/8 of the palette's cyan and 5/8
  of its page. The grid stays quiet and a Cyan graph still stands out. On a dark page, Casio's bright cyan grid
  drowned the curves.
- **Every other colour** (icons, pictures, shadows, an icon's shades) is put on the palette's scale from ink to bg.
  - A dark palette turns its lightness over first (HSL L → 1 − L, same hue), so a dark blue icon line becomes a light
    blue line on the dark page.
  - Colours on a lit row use the lit row's scale instead.
  - Mono turns pictures to greys.
- **Tags:** a few RGB565 values that no Casio screen or picture uses mark dim dots, lit rows, the grid and "black
  that stays ink" (the Black swatch on a lit row). themetest checks against all 3,705 scraped frames and asset
  pictures that none of these values occur. Tags are written only when a theme is on; in Light the calls do nothing.

### On the calculator
- `__wrap_dupdate` maps the frame 8 rows at a time into two strips, and the DMA sends one strip while the next is
  mapped.
- The DMA reads physical RAM. A static buffer sits in the add-in's TLB-mapped RAM (it was at 0x0811e200), which gint's
  `dma_translate` passes on unchanged: the panel would show garbage. So the strips are `kmalloc`'d from the arena
  gint takes its own VRAM from (`_ostk`) and used through the uncached P2 alias, as gint does.
- If there is no room there, the pixels go to the display by CPU writes, one row at a time.
- The inner loop is a load, a compare with the previous pixel and a store. A colour is worked out once and then
  cached (256 entries each for the page, bar and lit-row scales).

**How it was checked.**
- **Light runs no theme code.** Light frames are byte for byte the frames with no theme: themetest checks 14 screens,
  vanilla and with CG100+'s additions.
- **A theme changes only colours.** Under SIM_THEMECHECK the simulator writes Casio's colours (tags undone) and every
  suite scores its baseline in every theme. So a theme changes no screen's content, keys, timing or route.
- **Readability, frame by frame** (sim.c `theme_check`, every frame of every suite in every theme, and themetest's
  pass):
  - Text on its surface must keep a WCAG contrast of 4.5, or Casio's own if that is lower. Text on a surface means
    ink, blue, grey or a graph colour on the page or the light-blue fill, or white on a bar or lit row.
  - Two colours with a meaning that touch (strokes, a curve crossing another) must stay apart: CIE76 ΔE ≥ 10.
  - An icon's two shades must stay ΔE ≥ 3. The just-noticeable difference is about 2.3; Mono's greys bring an orange
    and a brown of the same lightness in two HOME icons to 3.2.
  - Edges between two surfaces (bar and page, lit row and page) and dimmed dots are not text and are not checked.
  - This check found three real problems, all fixed: the bright cyan grid in dark themes, Casio Unlocked's icons
    vanishing on its red lit rows, and High Contrast's grey.
- **Device:** linking puts 86 call sites through `__wrap_dupdate`; the build's literal pools were checked. That the
  DMA strips show correctly is the first DEVICE-TODO line.

## 2. The Theme setting

**What changed.**
- **System > Display Settings** (CG100+'s own page, under Full Screen) has a third row, **Theme**, with the current
  theme's name and a chevron.
- OK, EXE or RIGHT opens Casio's list popup, the one Settings > Angle uses. The current theme is checked and the bar
  starts on it; it scrolls past 5 rows with its scrollbar; the number keys pick (1-9, 0, then the letter badges).
- OK shows the new theme at once and saves it. BACK leaves things as they were.
- With SIM_VANILLA (no CG100+ additions) the row is not there, so the vanilla page is pixel for pixel as before.
- **Saving:** the theme is a new value at the end of CG100P.CFG's record (SI_THEME, after SI_ENG). The record's count
  field already makes older files load:
  - a CG13 file from before themes loads with all its values and starts in Light;
  - a CG12 file still loads;
  - a theme number past the list is refused, as any bad value is (factory settings).

**How it was checked (themetest, from HOME, as a novice's keys).**
- The route: DOWN×4 RIGHT×2 OK (System), DOWN×4 OK (Display Settings), DOWN DOWN (Theme).
- The list shows the first five themes in order. After 6 DOWNs it has scrolled (Forest in view, Light out).
- OK on Dark gives a Dark page at once and the row says Dark. CG100P.CFG holds 1 at SI_THEME.
- A restart (same storage) starts in Dark, and the list then opens on Dark, checked and lit.
- Back to Light gives Casio's HOME again, byte for byte.
- The three old-file cases above: an old CG13 file with Full Screen on loads (Full Screen shows) in Light; a CG12
  file loads; a bad theme number is refused.

## 3. The themes

There are 12, all kept, none dropped: **Light** (Casio's own, the default), **Dark**, **Casio Unlocked**, **High
Contrast**, **Midnight**, **Ocean**, **Forest**, **Sunset**, **Solarized Light**, **Solarized Dark**, **Mono** and
**Mint**.

WCAG contrast of each palette's text pairs (themetest -v; RGB565 as the panel shows it). The need is 4.5, and 7 for High
Contrast; graph colours need 3 on the page; dE is the closest pair of the seven graph colours (need ≥ 20):

| theme | ink/bg | bar text | lit row | blue/bg | grey/bg | ink/fill | red | green | magenta | cyan | yellow | dE |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Dark | 15.7 | 12.6 | 5.9 | 8.5 | 7.2 | 10.2 | 6.6 | 10.7 | 7.8 | 10.8 | 13.6 | 37 |
| Casio Unlocked | 21.0 | 17.8 | 5.4 | 8.8 | 8.3 | 15.6 | 5.4 | 11.9 | 7.4 | 13.9 | 16.3 | 46 |
| High Contrast | 21.0 | 21.0 | 21.0 | 11.1 | 10.2 | 15.6 | 6.2 | 7.0 | 6.8 | 5.8 | 5.1 | 51 |
| Midnight | 15.7 | 13.1 | 6.3 | 9.4 | 7.7 | 9.2 | 7.3 | 11.3 | 8.7 | 11.4 | 13.8 | 34 |
| Ocean | 14.0 | 10.8 | 4.9 | 8.4 | 7.4 | 8.5 | 6.2 | 9.6 | 7.3 | 10.5 | 11.8 | 30 |
| Forest | 14.8 | 11.2 | 5.1 | 8.7 | 8.0 | 8.0 | 7.0 | 11.4 | 8.0 | 10.3 | 11.9 | 33 |
| Sunset | 14.7 | 7.4 | 5.0 | 6.3 | 5.9 | 12.0 | 4.9 | 5.2 | 5.7 | 4.6 | 4.0 | 52 |
| Solarized Light | 12.6 | 12.6 | 5.1 | 5.1 | 5.1 | 11.2 | 4.3 | 4.1 | 4.2 | 3.8 | 3.7 | 32 |
| Solarized Dark | 13.0 | 11.2 | 7.0 | 6.8 | 5.9 | 8.3 | 5.1 | 7.9 | 5.6 | 8.1 | 8.0 | 34 |
| Mono | 16.1 | 16.1 | 10.6 | 7.8 | 6.0 | 12.3 | 5.2 | 4.6 | 5.4 | 4.5 | 4.0 | 31 |
| Mint | 12.8 | 7.9 | 4.8 | 5.8 | 5.4 | 10.9 | 4.6 | 4.2 | 5.4 | 4.3 | 3.8 | 38 |

Light is exempt from this table: it is Casio's own colours, whose grey text (3.8) and red (4.0) on white are below
4.5 on the real OS too.

Notes on the choices:
- **The graph colours keep their names in every theme.** Plot/Line Color lists them by name: Black, Blue, Red,
  Magenta, Green, Cyan, Yellow. Casio's blue is both the title colour and the Blue graph, so the accent is a blue in
  every theme, Casio Unlocked's too.
- **Casio Unlocked:** black page, white text, and the brand red #ff1a08 on its lit rows (with black text: 5.4; white
  on that red is 3.9, below 4.5) and as its Red graph.
- **Black in a dark theme is the ink.** A "Black" graph, like the axes, is light on a dark page, and the Black swatch
  shows it that way.
- **High Contrast** is pure black on white for a bright room. Casio's blue, grey and graph colours are darkened to at
  least 5:1 (blue 11:1, grey 10:1); a screen that is only black and white is unchanged.
- **Mono** is greys, e-ink style: the page, bars and icons are grey. Its graph colours stay muted hues, so "Red" is
  still red.
- In dark themes the active tab is the light one, as Casio's active tab is the white one.

## 4. Adding a theme (the "Femboy" palette, next job)

It is one line at the **end** of `palettes[]` in cgos/src/theme.c:

    PAL("Femboy", bg, ink, bar, bar_ink, sel, sel_ink, accent, muted, hi, dim, bezel, red, green, magenta, cyan, yellow, grey),

- Colours are 0xRRGGBB; `grey` is 0 (1 makes pictures grey).
- The saved setting is the index, so **never reorder** the list.
- The Theme list, the saving and every test pick the new theme up by themselves (themetest reads the palettes from
  `sim --palettes`). Run `tests/themetest.py -v` for its contrast line and `tests/themeall.sh femboy` for every suite
  in it.
- The rules it must pass:
  - text 4.5 (ink/bg, bar_ink/bar, sel_ink/sel, accent/bg, muted/bg, ink/hi);
  - graph colours 3 on bg and ΔE ≥ 20 apart;
  - accent stays a blue and each graph colour stays its name;
  - "extras" beyond colours (pictures, patterns) would need new code: the layer only maps colours.

## 5. Tests added

- **tests/themetest.py (348 checks, in run.sh and baseline.txt)**:
  1. palette contrast and graph colours (above);
  2. the tags are no Casio colour;
  3. Light = no theme, byte for byte (14 screens × vanilla/extras);
  4. the route from HOME, the list, saving and restarting;
  5. old CG13/CG12 files;
  6. every theme × 14 main screens: runs, the theme is shown, the content is Light's, and every frame passes the
     readability check.

  Against main's simulator it cannot run at all: main has no `--palettes` and no themes.
- **tests/themeall.sh THEME**: every suite in baseline.txt in that theme with SIM_THEMECHECK. Scores go to
  out-THEME/ (git-ignored; score.py takes SCORE_OUT), and unreadable frames to out-THEME/themecheck.log. It was run
  for all 11 themes: all at baseline, every frame readable.
- **sim.c:**
  - SIM_THEME=<number or name>;
  - SIM_THEMECHECK / SIM_THEMELOG (the frame check);
  - `sim --palettes`;
  - the simulator's `dupdate` tags lit rows as the calculator's does;
  - its dump shows the themed frame.

## Rules: one note

Rule 5 (Casio screens keep Casio's look) and a theme pull against each other. Themes are a CG100+ setting, Light is
the default and is Casio's look exactly, and every other theme only changes colours, never a key, word or layout (the
suites prove it in all 11). I think this is the right reading. If Sayer wants exam-room calculators to always look like
Casio's, Theme could be hidden like Exam Mode is.

## Known limits

- cg100-remote screenshots (`shot`) read VRAM, so they show Casio's colours in any theme. Only the panel shows the
  theme.
- The cost on the device is not measured. Each Dark frame maps 88,704 pixels: at a few cycles a pixel it is about 2-4
  ms, mostly overlapped with the DMA. DEVICE-TODO asks for held-key and panning timing in Dark against Light.
- An icon on Casio Unlocked's red lit row keeps Casio's own lit colours. Num Ineq's orange "a<x<b" on the red tile is
  legible but weak.
