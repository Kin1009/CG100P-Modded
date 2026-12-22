# REPORT v103theme2: smoother colours, Femboy Dark, five new themes, a simpler Theme picker

Branch `v103theme2` (worktree `~/dev/cg100-addins-v103theme2`, from main cff9bf9c). No other repo or branch was
used, so there are no v103theme2 branches elsewhere to list. A throwaway detached worktree of main
(`/tmp/v3t2-main`) was used only to build main's simulator for before/after comparisons, and has been removed.
Nothing was flashed, copied to a calculator, pushed or published.

Inbox (`~/dev/cg100/inbox-v103theme2.md`): checked before each major step and before finishing. It never existed,
so there were no notes to act on.

Brief (Sayer, 20 Dec 20:18): "smoother theme colours everywhere (especially femboy), dark femboy theme, more themes
as well and a better theme selector that's more simplistic".

## How it was checked, in short

* **tests/v103theme2test.py** (new, in run.sh, baseline 431/431). It checks:
  * the palettes: the old 23 keep their places, the 6 new ones are at the end, each is distinct, and their
    text contrast is at least 4.5;
  * the gradient bars are smooth (averaged down the bar, no step between 4-px blocks over 4 of 255);
  * dimming behind 4 popups (Calculate Tools, Statistics' type list, Catalog, Periodic Table Tools) is one tint,
    in all 28 themes;
  * blue title bars are themed and stay identical to Light in Casio's colours, with and without a popup over
    them;
  * the picker: order, chips, opening on the current theme, preview on every row, wrap-around,
    PGDOWN/PGUP, OK/EXE/BACK/HOME with a restart after each, readability in all 28 themes, and rows mapped
    per move.

  **On main's simulator it fails 178 of its 337 checks.** Main has no new palettes; its bar steps by a whole 565 level (8 of 255)
  between neighbouring 4-px blocks; and its dimming is a checkerboard on every popup in every theme.
* **Light is byte-identical to main** on 223 screens × (vanilla, CG100+ on) = 446 runs, comparing main's sim
  with the branch's. The only differences are the three Theme picker screens (the picker itself is the change).
  The screens come from v103themetest's 84-screen set, themetest's screens, the contact-sheet screens, and every
  HOME app with TOOLS / SETTINGS / OK / DOWN OK / NEXTTAB.
* **Cost per frame** (tests/themecost.py, which counts x86 instructions in theme_present for each frame, main's
  sim against the branch's, averaged over the 22 themes both have):

  | sequence | main mean | branch mean | change | main worst | branch worst | Femboy mean |
  |---|---|---|---|---|---|---|
  | switch | 1269465 | 1226222 | -3.4% | 2315310 | 2076328 | 1326804 → 1301208 (-1.9%) |
  | typing | 372478 | 368533 | -1.1% | 2051033 | 2076328 | 396859 → 398434 (0.4%) |
  | table | 1303233 | 1246570 | -4.3% | 2871322 | 2764947 | 1362856 → 1324166 (-2.8%) |
  | popup | 1304959 | 1172031 | -10.2% | 2458213 | 2076328 | 1359672 → 1240951 (-8.7%) |
  | picker | 1038130 | 1249685 | 20.4% | 2788705 | 2076329 | 955522 → 1360832 (42.4%) |

  Every sequence except the picker is cheaper than main on average, and its worst frame is lower too. The one
  exception is Femboy while typing: +0.4% mean, and +1.2% on its worst frame, which is the first frame after
  a theme change, where the dithered gradient is filled once.

  The picker's moves cost more than main's because main's card picker did not preview. Each move now re-themes
  the whole frame, about 1.25M instructions, which is less than main's worst picker frame (2.79M). New
  palettes' means are within the old themes' range (Femboy Dark matches Femboy; the others match Dark).
* **The calculator build** (`./build.sh cgos`, gint toolchain) has 0 errors and no new warnings. Static RAM is
  .bss 319,728 + .data 5,904 + .gint.bss 560 = **326,192 bytes, 2,608 fewer than main's 328,800**. Removing
  the colour cache's used-flags freed 3.5 KB, and the dimming tables cost 128 bytes.

## 1. Smoother colours, Femboy first

What was wrong, what changed, and how it was checked:

* **Femboy's gradient bars were banded.**
  * Wrong: the status and tab bars' gradient was worked out in 565 colour, so it showed as flat bands up to
    43 px wide.
  * Changed: it is now worked out at 8 bits per channel and dithered (2×2 Bayer, two rows of precomputed
    pixels). Averaged down the bar as an eye sees it, it climbs by at most 2.3/255 between neighbouring
    4-px blocks, where main stepped a whole level (8/255) at each band's edge. Anything else on the
    bar (battery, icons, the dimmed dots of a popup) is shifted with the gradient as far as it is dark
    (`grad_shift`), so icons no longer sit on a patch of the bar's middle colour. The gradient is filled once
    per theme change, without divisions.
  * Checked: v103theme2test §2 (no step over 4/255; the ends apart); sheets
    `femboy-bar-before-zoom.png` / `femboy-bar-after-zoom.png`.
* **Popups dimmed the screen with a checkerboard.**
  * Wrong: Casio dims the screen behind a popup with black dots on alternate pixels. A theme drew them in its
    dim colour, which gave a busy plum-on-pink checkerboard in Femboy and a grid in every light theme.
  * Changed: each dot and the pixel it pairs with now both take that pixel's colour, half-way to the dim
    colour in linear light. That is what the checkerboard averages to, drawn as one calm tint. The edges next
    to a popup's panel follow the same rule, including dots above or below. The panel itself is never
    tinted. The blend is three per-channel tables (32 + 64 + 32 bytes) filled at the first dimmed row after a
    theme change, so there is no colour cache to miss. map_span records the gaps between dots, so a popup's
    panel is stepped over rather than scanned.
  * Checked: v103theme2test §3 (≥ 97% of dots equal to their pair and dimmed, 4 popups × 28 themes);
    themetest's contrast check skips dimmed pixels (sim.c `th_dimmed`), as it skipped the dots; sheets
    `dim-before-zoom.png` / `dim-after-zoom.png`.
* **Femboy's sparkles were noisy.**
  * Wrong: the sparkles appeared on any tall lit row (Equation's and Prob Sim's type lists), where they read
    as stray marks, and they were drawn in full white.
  * Changed: they now appear only on HOME tiles, as pastel arms (the palette's heart colour) round a small
    white core.
  * Checked: femboytest (Equation, Distribution: no sparkle; HOME tile: arms and core).
* **Blue title bars glared in dark themes.**
  * Wrong: when the title row of Statistics or Spreadsheet > Statistics was selected, Casio's blue bar with
    white text was mapped to the theme's accent. In dark themes the accent is light, so the bar glared with
    dark text on it.
  * Changed: the bar is now the theme's lit row with its lit text, as a black lit row is
    (`theme_blue_sel`). Under a popup it goes back to Casio's blue first, so it dims like everything else
    (`theme_blue_untag`).
  * Checked: v103theme2test §4 (the bar is the lit colour in all 28 themes and Casio's blue in Light; the
    frame in Casio's colours is Light's on 5 screens, including 2 popups over the bar, with nothing
    unreadable); sheets `blue-title-before.png` / `blue-title-after.png`.
* **Anti-aliased edges were left alone.** A scan of the assets for blends between theme-mapped colours found
  very few, so no blend remapping was added.
* **Element tiles and graphs were left alone.** The Periodic Table keeps v103theme's tiles in every theme. Graph
  colours are per palette, as before.

## 2. Femboy Dark

* Palette 23: Femboy's extras (gradient bars, hearts, heart cursor, sparkles, splash line) on a near-black plum
  page (0x170D1A). The bars are a deep plum → violet gradient (0x501640 → 0x34205C) and the hearts (0xFFB0D8)
  and cursor (0xFF6FAE) are brighter pinks. The extras' colours are now per palette (`fbx[]`), not fixed.
  The first gradient tried (0x9C2A6C → 0x5C3C9C) left the Periodic Table's grey zoom buttons on the bar at
  3.2:1 (v103themetest §5). It was darkened until a mid grey on it keeps 4.5, and the bar colour to match
  (0x44184C).
* Contrast: ink/page 16.4, bar text/bar 14.1, lit text/lit row 5.2, accent/page 7.8, muted/page 8.1. All are at
  least 4.5, and SIM_THEMECHECK finds nothing unreadable on any themetest or v103themetest screen.
* Checked: themetest and theme2test (every screen); femboytest (extras present in both Femboys, and only in
  them); v103theme2test §1–2; sheets `femboy-dark.png` and `daily-femboy.png`.

## 3. New themes

All are appended after OLED (indices 24–28), so saved settings keep their themes. The distance is measured to
the nearest other palette over page, ink, bar, lit row and accent (RMS RGB). v103theme2test requires ≥ 40.

| theme | look | nearest | text contrast (ink, bar, lit, accent) |
|---|---|---|---|
| Femboy Dark (§2) | near-black plum page, Femboy's extras | Neon 42 (and its extras) | 16.4, 14.1, 5.2, 7.8 |
| Ember | cool charcoal page, ember-red bar, orange lit row, amber accent | Coffee 90 | 15.3, 12.7, 5.2, 10.0 |
| Blueprint | blueprint-blue page, pale-blue lit row with navy text | Grape 94 | 10.5, 13.1, 11.1, 6.7 |
| Lemon | soft yellow page, ochre lit row, olive bar | Sunset 46 | 13.3, 8.0, 5.2, 7.0 |
| Retro | green LCD-style page and bars, dark green ink | Paper 47 | 8.6, 6.8, 6.5, 5.9 |
| High Contrast Dark | black page and bars (a thin rule between), pure white text, yellow lit row | Casio Unlocked 95 | 20.3, 20.3, 16.1, 11.7 |

Ember was first a charcoal page with a blue accent, only 32 from Coffee. It was changed to the cooler page,
ember bar and amber accent above so that it is clearly its own theme. High Contrast Dark first had white bars
with black text, the inverse of High Contrast. Casio's mid-grey on a bar (the Periodic Table's zoom buttons)
can't keep 4.5 against white (4.3), so its bars are black like OLED's, with the same thin rule to the page.

Each was looked at on HOME, Calculate, a popup (Calculate Tools), Settings, the Periodic Table and a graph (sheet
`new-themes.png`), and in the daily screens (`daily-new-themes.png`). themetest and theme2test run them over
every screen (the contrast log is clean), and themetest's "content as Light" holds.

## 4. A simpler Theme picker

* **Before:** a grid of 3 cards × 2 rows, each a miniature HOME, with the name under it. The theme changed only
  on OK. It was a lot to take in, and only 6 themes showed at once.
* **Now:** one list, 7 rows at a time, with a scrollbar.
  * Each row has a chip showing that theme's real look: its page, a strip of its bar (the gradient for the
    Femboys), ink and accent stubs, and a lit stripe with its lit text. The name is beside the chip.
  * Order: light themes, then dark ones, then the two Femboys. This is plain order with no headings, because
    headings would take rows and add nothing the chips don't already show.
  * The theme in use has a tick, and the list opens on it, lit.
  * Every move previews: the whole screen changes to that theme at once.
  * OK/EXE keep the theme and save it. BACK returns to the CG100+ page and HOME goes to HOME; both put the
    previous theme back and save nothing.
  * UP/DOWN wrap round; PGUP/PGDOWN move 7.
  * RIGHT jumps to the next group's first theme and LEFT to this group's first, or the previous group's
    (round from either end). From Light, RIGHT is Dark, as it was in the card grid. Three suites
    (perfbench/opt1, onbtest, v101settest) pick Dark with `OK RIGHT OK`, and the shortcut saves a long scroll.
  * Onboarding's theme step uses the same picker.
* **Speed:** a move re-themes one frame (224 rows, about 1.25M sim instructions), less than main's worst picker
  frame.
* **Checked:**
  * v103theme2test §5 (all of the above, including the group jumps and a restart after each way out);
  * themetest §4 (saved, opens on Dark, back to Light);
  * theme2test §5–6 (a row chosen by DOWN×k for every theme, wrap, HOME restores, the tick in the previewed
    accent, chips, readability in 6 themes);
  * sheets `picker-before.png` / `picker-after.png`.

## Daily screens

`daily-before.png` (main, Femboy), `daily-femboy.png` (Femboy, Femboy Dark), `daily-new-themes.png` (the five
new themes). Each row shows:
* HOME as the power-off effect starts (frame 0);
* the effect's frames 30, 45 and 60, and the black it ends on;
* the first frame after ON, and HOME again.

The power-off effect and the start are drawn raw, so they are the same in every theme. HOME is the theme's own,
with the smooth bars in the Femboys.

## Shots (all in docs/shots/v103theme2/)

* Femboy: femboy-before.png, femboy-after.png (every screen); femboy-bar-before(-zoom).png,
  femboy-bar-after(-zoom).png.
* Femboy Dark: femboy-dark.png.
* New themes: new-themes.png.
* The picker: picker-before.png, picker-after.png.
* Dimming: dim-before(-zoom).png, dim-after(-zoom).png.
* Blue title bars: blue-title-before.png, blue-title-after.png.
* Daily screens: daily-before.png, daily-femboy.png, daily-new-themes.png.

The `-before` sheets come from main's simulator. They were made with `tests/v103theme2sheets.py` (new:
`OUT.png THEME... [--sim] [--screens] [--zoom] [--daily]`).

## Suites

`cd cgos && tests/run.sh` (go on PATH; after building CGOS.g3a, CGOS-giac.g3a, CGOS-cmtest.g3a and
HwBig): **ALL AT BASELINE**.

Baselines raised:

| suite | before | now |
|---|---|---|
| themetest | 647 | 809 |
| theme2test | 349 | 430 |
| femboytest | 182 | 197 |
| v103theme2test (new) | — | 431 |

Suites changed for the new picker and palettes. Each still tests what it tested; the reasons are below.

* **themetest §4** (picker): it now walks the list (rows in order, scroll, DOWN to Dark, OK, saved, opens on
  Dark lit, UP back to Light, BACK leaves). Its "every theme over the main screens" section covers the six new
  palettes automatically.
* **theme2test §5–6** (picker): row chosen with DOWN×k for every theme, wrap, HOME restores, the tick in the
  previewed accent, chips, readability in dark, Femboy, Paper, Femboy Dark, Blueprint and High Contrast Dark.
* **femboytest**: the route to the Femboys at the list's end, the extras in both Femboys only, and sparkles
  on HOME tiles only.
* **v103themetest**:
  * §6 checks OLED keeps index 22 (it was "the last palette") and walks the list down to OLED, since the
    first rows no longer show it.
  * §4's light-strip check now ignores the lit colour itself: Blueprint's and High Contrast Dark's lit rows
    are light.
* **opt1test**: its `theme` line in opt1_screens.txt was re-recorded for that sequence alone. Keys 4–5 (the
  picker opening, RIGHT) changed; keys 1–3 and 6–12 (the CG100+ page in Dark, HOME, Calculate) are main's
  hashes. Nothing else in the file changed under `--update`.
* **themecost.py**: new "popup" and "picker" sequences, and names up to 18 characters wide.
* **sim.c**:
  * THEMECHECK treats smoothly dimmed pixels as it treated the dots (not contrast-checked);
  * it puts a themed blue title bar back to Casio's blue before undoing tags, so the frame in Casio's
    colours is the OS's.

The first full run showed suites below baseline:
* v1giac, v1hw, v101tlb, and the giac parts of v101set, v101dark, v101boot, v101inst, v101crash and onb, all
  for want of the giac, codemap-test and HwBig builds. After those builds they are at baseline, and
  v1giactest's static-RAM check passes for the giac build.
* Four real faults, each fixed:
  * v103themetest: Femboy Dark's gradient and High Contrast Dark's white bars;
  * onbtest, v101settest and opt1: `OK RIGHT OK` picks Dark again;
  * themetest: Graph's popup over the blue title bar.

  That last one was a real fault: under a popup the themed blue bar was untagged to black. It is now
  `theme_blue_untag`, tested in v103theme2test §4.

## Real-calculator checks

These are added to `~/dev/cg100/DEVICE-TODO.md` (lines starting "v103theme2:"):
* the gradient dither on the real LCD;
* smooth dimming behind popups;
* the picker's preview speed while holding DOWN;
* the new themes and Femboy Dark on the LCD;
* the themed blue title bar.

## Left as they are (notes)

* In dark themes a popup's outline still reads as a thin light rim. This is Casio's 2 px black outline plus its
  dotted shadow, mapped to the theme's ink. Softening it would change v103theme's popup panel rules, so it is
  left for a later job.
* In every theme, the Femboys included, the Periodic Table keeps v103theme's tile colours (orange metals etc.).
* The picker's moves cost more than main's picker moves, because each one previews the whole frame (see the
  cost table).
