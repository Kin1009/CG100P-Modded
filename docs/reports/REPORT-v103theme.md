# REPORT v103theme: themes on the Database, popups, lit edges, OLED

Branch `v103theme` (worktree `~/dev/cg100-addins-v103theme`, from main 234a15ab). No other repo or branch was
used. A throwaway detached worktree of main (`/tmp/v103-main`) was used only to run main's suites in a theme for
comparison, and has been removed. Nothing was flashed, copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v103theme.md`, Sayer 20 Dec 20:18): read before each step. The picker and Femboy are
not redesigned (the picker only gains its OLED card at the end, as every theme added does). OLED is kept. Notes
for v103theme2 are at the end of this report.

## How it was checked, in short

* **tests/v103themetest.py** (new, in run.sh, baseline 111/111). It renders 84 screens (Database, Periodic
  Table and its zoom/series/search/detail/Store/Initialise, Physical Constants, My files and its viewers,
  Spreadsheet, Prob Sim and its animations, Calculate, Solve a Question, the tour, the crash screen, System,
  version, licence, CG100+ page, Theme picker, HOME search, both HOME layouts, Full Screen on and off) in Light
  and in every dark theme (Dark, Casio Unlocked, Midnight, Ocean, Forest, Grape, Coffee, Amber, Arctic,
  Solarized Dark, Neon, OLED), measures each fault in the brief, and runs the THEMECHECK contrast log.
  **On the old code (main's sim) it fails 64 of its first 95 checks**, items 1, 2, 3, 4, 5 and 6. Counts of
  faults found on main: Periodic Table taken for a lit row 110 (the whole page lit: 11,349 px in each theme),
  page not dark 10, contrast lost 100 (e.g. Casio Unlocked 1.03:1 where Casio's is 5.97:1), popup panel not
  the page 55 (a 1,599 px selection-colour strip in every popup over the tab bar), lit colour behind a popup 55,
  stray light pixels on lit edges 132 (HOME tiles, crash screen, Spreadsheet Tools), light strip through a
  Full Screen lit row 13, THEMECHECK text failures 90. On the branch every count is 0.
* **Light is pixel-identical to main** on 168 screens × (vanilla, CG100+ on), main's sim against the branch's,
  byte for byte, except the three intended changes listed under item 4 below (Full Screen Database rows and
  Periodic Table, My files Tools popup).
* **Keys (item 5)**: every key path of the Database reference suite (v1db_ref, 227 paths) run in Dark,
  Casio Unlocked, OLED and Solarized Dark, both HOME layouts, Full Screen off and on, and compared with Light
  and the OS frames. v103themetest section 8 keeps this as a test (Light, Dark, OLED, Question off HOME).
* **Cost (tests/themecost.py, sim -O1, instructions in theme_present per frame, Dark)**: the branch costs
  **less** than main: switch screens mean 1,266,614 vs 1,358,708 (−7%), worst 2,285,778 vs 2,383,208 (−4%);
  typing mean 371,219 vs 477,071 (−22%), worst 1,882,424 vs 1,958,341 (−4%); a new sequence 'table' (Periodic
  Table, zoom, Tools, Search) mean 1,300,280 vs 3,066,068 (−58%), worst 2,727,095 vs 8,362,559 (−67%). OLED is
  the same within a few percent. Settings toggles redraw at once as before (theme2test, themetest).
* Contact sheets of all 84 screens were looked at for Dark, Casio Unlocked and OLED.
* tests/themeall.sh for Dark, Casio Unlocked and OLED: see "Suites" below.

## 1. Periodic Table

**Wrong:** Casio draws the table on a black page. The theme layer took the black page for a selected row, so the
whole table was painted the selection colour (blue in Dark, red in Casio Unlocked), tiles by kind lost their
difference (contrast down to 1.03:1), the cursor ring was lost in it, and the L* tile and the zoom's Hf–Re row
looked "lit" when they were not. That is what made the buttons look broken (see 5).

**Changed:** `theme_black_page()` (theme.c, called from dbtable.c's table, zoom and La/Ac views): the page's
black and white are tagged in VRAM as a black page, never a lit row. A dark theme shows it as its own dark page
(OLED pure black); a light theme as its ink colour. Every other colour on that page is put on the page's scale
from dark to light in linear light, so the element kinds stay apart, text stays readable and the cursor ring
stays clear. Full Screen: the table's extra columns and rows are the same page, with the bottom strip (+,
search, −) at the bottom and its "…" at the right (it used to stop at 384 × 216 with a white margin).

**Checked:** v103themetest 1 (pt_lit, pt_page, pt_contrast on 10 table/zoom/series screens in every dark theme),
sheet `docs/shots/v103theme/periodic-table-before-after.png`.

## 2. Popups over the tab bar and icon row

**Wrong:** a popup whose panel reaches down over the tab bar's rows (Tools in the Periodic Table, Spreadsheet,
Calculate, My files…) had those rows mapped as a bar: a strip of the selection colour and a white wedge inside
the panel; and the active tab (or a row lit before) still showed through the dots behind it.

**Changed:** `theme_popup_rect()` / `PANEL_BOX` in every popup drawer (popup.c list, message, input, error,
stretched panels; catalog.c; calc.c; matrix_ui.c; Database dialogs through `db_panel()` in database.c,
dbtable.c, dbconst.c): a popup's panel is the page's colours even over a bar's rows. `popup_dim` untags any
lit row already in VRAM (`theme_dim_untag`), and a dimmed tab bar's active tab is drawn as the page's colours
under the dots (`TH_ON_TABDIM`), so everything behind dims evenly.

**Checked:** v103themetest 2 (pop_body, pop_behind on every popup screen), sheet
`docs/shots/v103theme/popups-before-after.png`.

## 3. Light dots on lit corners and edges

**Wrong:** where a rounded lit box (HOME's lit tile, popup rows, chips, Execute, the crash screen's button,
Spreadsheet Tools) meets the page, Casio's anti-aliasing greys were mapped as if they were on a light page, so
a dark theme showed light grey dots round the corners (e.g. 112,116,120 at HOME 7,30 in Dark).

**Changed:** theme.c's map_span: a grey within three pixels of a lit box, on the page, is blended between the
theme's lit colour and its page (`TH_ON_EDGE`) instead of mapped to the page's grey scale. Only rows that
have a lit box pay for it (`lit_x0`), which is part of why the cost went down.

**Checked:** v103themetest 3 (no pixel touching both lit colour and page is lighter than both, on all 84
screens × every dark theme), sheet `docs/shots/v103theme/home-tile-corners-before-after.png`. The picker cards,
onboarding Start, tabs and scrollbars are in those 84 screens.

## 4. Database "white clipping edges"

**Wrong:** (a) In Full Screen, Database's lit row had a white column through it at the right (Casio's row
picture stops at x 377 and the frame is wider); (b) the Periodic Table stopped at 384 × 216 inside a white
margin; (c) the Store/Search/Not Found/Physical Constants dialogs had the bar strip of item 2; (d) My files'
Tools popup (Light too) had a piece of a tab bar at its foot, because Casio's list-popup picture was measured
over a tab bar.

**Changed:** (a) database.c draw_menu: the row picture is split at its chevron, which goes to the right edge,
and the gap is the row's own colour; (b) dbtable.c black_page (item 1); (c) `db_panel()`; (d) cudb.c's Tools
uses `popup_whole_frame`. (a), (b), (d) change Light on purpose (Full Screen only for (a) and (b)); the
v1dbtest and v101filestest frames for My files Tools were re-recorded for (d).

**Checked:** v103themetest 4 (clip: no light column on most of a lit row; My files Tools frame ends at x ≥ 340,
main: 302) and the Light A/B above; sheet `docs/shots/v103theme/database-full-screen-before-after.png`. Element
detail, the photo viewer and My files keep their photos' own colours (the theme layer leaves photo pixels as
they are).

## 5. "Some buttons are broken"

**No key behaved differently in any theme.** Every one of the 227 Database key paths (table, zoom, series,
search by name/symbol/number, Not Found, Store, Initialise, detail, detail Tools/Edit, Physical Constants, My
files) draws the same Casio frame in Dark, Casio Unlocked, OLED and Solarized Dark, with HOME's Question
layout on and off and Full Screen off and on, as in Light and as the OS. What was broken was only the look:
the whole table lit (item 1), so the L* tile, the zoom's Hf–Re row and the cursor looked selected or lost, and
the selection strip in popups (item 2). The only differences found are not theme faults: Database's own first
menu has CG100+'s My files row (intended, same on main), and in three photo frames (Fe, dw/dy, d2/n) a few
photo pixels happen to equal a theme mark's value; the screen shows them as they are.

While doing this, one regression of mine was found and fixed before commit 031fcdf0: a `PANEL_BOX` after a
brace-less `else` in popup.c took list popups' title rule away (Light too).

**Checked:** v103themetest 8 (Light, Dark, OLED, Question off HOME against v1db_ref), v1dbtest 269/269.

## 6. New places, every screen in every theme

The 84 screens of v103themetest cover Spreadsheet, Prob Sim (menus, results, the four animations, trace), My
files and its photo/text/CSV viewers, Solve a Question (empty and typed), the tour (pages 1, 3, 6), the crash
screen and the screen after it, System, version, licence, CG100+ page, Theme picker, HOME search. All are clean
in every dark theme (one check per screen in the test). giac screens: v101darktest 18/18 (CGOS-giac.g3a built).

## OLED

New palette at the end of `palettes[]` (index 22; nothing reordered, every saved theme number is kept): pure
black page, bars, dimming and bezel; soft white text (E6E6E6, 16:1 on black); one calm accent, a deep teal lit
row (0E4E66, F2F2F2 text) and light-blue highlights; thin grey rules where the status and tab bars meet the page
(otherwise they would vanish into black). Its hue is more than 60° from Casio Unlocked's red and Neon's pink.
It is in the Theme picker (last card) and Settings search finds Theme for "oled", "black", "night", "amoled".
Sheet `docs/shots/v103theme/oled-8-screens.png`.

## Daily screens

`docs/shots/v103theme/daily-light.png`, `daily-dark.png`, `daily-oled.png`: the start (black), HOME, and the
power-off effect's frames 0/30/45/60. The power-off effect is drawn raw (not through the theme), so it is the
same in every theme; on the calculator the screen ends black. (The sim's last dump shows its leftover VRAM
through the theme as a coloured block: a sim artefact, the same on main.)

## Shots (all in docs/shots/v103theme/)

periodic-table-before-after.png, popups-before-after.png, home-tile-corners-before-after.png,
database-full-screen-before-after.png, oled-8-screens.png, daily-light.png, daily-dark.png, daily-oled.png.

## Suites

`cd cgos && tests/run.sh` (after the last change): **ALL AT BASELINE**, every suite. Raised in baseline.txt:
themetest 618 → 647, theme2test 336 → 349, femboytest 179 → 182, onbtest 154 → 159; new v103themetest 111/111.
Suites below full at their own baseline, as on main: v1apps3test 139/141, v101sheettest 407/410,
v101probsimtest 360/365. Test changes: femboytest walks to the picker's last card (OLED now comes after
Femboy), theme2test allows themes after Slate, themecost has a 'table' sequence.

themeall.sh (Dark, Casio Unlocked, OLED; not part of run.sh): the same suites fail in all three on the branch
and on main in Dark with the same scores: boot1test 62/63, boot2test 70/72, keys1test 61/62, v1dbtest 266/269
(the photo pixels of item 5), v101phototest 134/190; onbtest 158/159 on the branch vs 152/157 on main. These
suites compare against Light frames. THEMECHECK in themeall: main flags about 96 Database frames in Dark; the
branch flags 2 in Dark and OLED and 4 in Casio Unlocked: a popup frame's light rim corner over the dimmed
table (the same rim as main), Calculate's status-bar red, and in Casio Unlocked a grey at My files' edge
(dE 2.8). Left as they are.

Builds: `./build.sh cgos` 0 errors (CGOS.g3a); also CGOS-giac.g3a, hwbig, CGOS-cmtest.g3a for the suites
that need them.

## Real-calculator checks

Lines added to ~/dev/cg100/DEVICE-TODO.md (v103theme): OLED on the real LCD, no lag in the Periodic Table and
with popups in a dark theme, Full Screen Periodic Table / Database rows, popups over the tab bar, My files Tools.

## Notes for v103theme2 (colours seen and not changed)

* Spreadsheet in Casio Unlocked: the header cells are a dark maroon; readable but heavy.
* Spreadsheet "Calculate Statistics" title: in dark themes a bright light-blue bar with black text, loud next
  to the rest.
* My files' CSV viewer: the selected cell is light grey with dark text in dark themes, unlike the theme's lit
  colour elsewhere.
* Popup frames in dark themes keep Casio's light rim; a softer rim colour would suit the smoother look.
* All of these are the palette's mapping of Casio's colours, not new drawing; none is unreadable.
