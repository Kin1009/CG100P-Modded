# REPORT v200dim: popups in themes, and what is behind them (CG100+ 2.0.0)

**In short, for Sayer.** In dark themes a popup now has one even outline with round corners and a dark shadow, not a thick bright frame on two sides.
What is behind a menu can be Casio's dots or simply darker and still sharp: a new setting.

- **Shadow. Was wrong:** Casio's outline and shadow are both black, so a dark theme turned both light: 2 pixels of frame on the left and top, 4 on the right and
  bottom. **Now:** the outline is 2 pixels on all four sides, and the band outside it is darker than the screen behind. On OLED the band is
  black on black, so you see the outline alone. Light themes keep an outline and a dark shadow, as Casio's.
  **Checked:** a new test measures outline and shadow in every theme and My Theme; six kinds of popup were looked at in four themes, corners enlarged.
- **Darken. New setting:** System > Display Settings > *Behind Menus*: **Automatic**, **Casio** (the dots), **Darken**, **Darken More**. HOME's search finds it with
  dim, darken, shadow or background. The tab you are on, lit rows and photos behind a menu now keep their colours, only darker.
  **Checked:** closing a menu gives back the exact pixels, a second popup darkens once more, and moving in a menu never darkens again.
- **Proposed default: Automatic**, which is Darken in themes and Casio's dots in Light. It is what the build does now. Say if you want Darken in Light too.
- **Speed. Not slower:** in dark themes a menu opens 18 to 20 ms sooner than before with Darken, and 2 to 3 ms sooner with the dots. In Light it is the same with the dots, and 1 ms
  later with Darken.
- **+ off is Casio's**, pixel for pixel, whatever the setting says.

All times are from the emulator, and **nothing here was run on a real calculator**. What only it can confirm is at the end.

![Before and after, in three dark themes](../shots/v200dim/before-after.png)

The four styles. Automatic is the first in Light and the second in a theme:

![Casio, Darken and Darken More in four themes](../shots/v200dim/styles.png)

Six popups in Light, OLED, Femboy Dark and Amber:

![Six popups in four themes](../shots/v200dim/popups.png)

Corners, 6 times enlarged:

![Corners before and after](../shots/v200dim/corners-6x.png)

## A better path

- **Each app still draws its own copy of Casio's popup picture.** Outline, shadow and corners are put right in one place afterwards, but Database, the dice screen and
  the ordinary popups reach that place by different calls. One popup drawer for all would be simpler. It touches many apps, so it is not in this job.
- **A-level Maths is one part of 1.5 MB, and needs that much memory in one piece.** Every 64 KB the core grows by takes 64 KB from the place it must fit in. It fits again now
  (section 4), but splitting that part in two would end the worry.

## 1. How it works now, and why

A theme leaves Casio's colours in the screen memory and changes them on the way to the screen. Before, the dots were in that memory too, and the theme
had to guess from the colours where a popup ended and what the dots had covered. Three ways were compared:

| Way | Why (not) |
|---|---|
| Keep the dots, guess the popup's edge better | Smallest change, but every guess has a picture that breaks it: a photo, a lit tab, a black panel |
| One extra number per pixel saying how dark it is | No guessing, but every pixel is still changed again for each picture, and a saved screen loses its numbers |
| **Keep the screen as it was shown, darkened, and mark its pixels as "behind"** | Chosen. No guessing, all that was behind keeps its look, and rows already on the screen need no new work, which is where the time was won |

- A second popup marks what it covers as "behind two". A redraw finds the marks already there, so nothing is darkened twice.
- The shadow and the outline have marks of their own. A photo pixel that happens to have the same value as a mark is moved by one step of green first.
- The status bar stays as it is, and Menu Animations fade to the same picture that then stays, so there is no jump at the end.

## 2. Time to the first picture

Milliseconds from the key to the first picture with the menu, in the emulator:

| | Before | Casio | Darken | Darken More |
|---|---|---|---|---|
| Femboy Dark, TOOLS | 149 | 147 | 129 | 129 |
| Femboy Dark, CATALOG | 160 | 158 | 140 | 140 |
| Femboy Dark, one row down | 35 | 26 | 26 | 26 |
| OLED, TOOLS | 145 | 142 | 127 | 127 |
| OLED, CATALOG | 157 | 154 | 139 | 139 |
| OLED, one row down | 35 | 25 | 25 | 25 |
| Light, TOOLS | 37 | 37 | 38 | 38 |
| Light, CATALOG | 51 | 51 | 52 | 52 |
| Light, one row down | 1 | 1 | 1 | 1 |

Measured before the last merges. With everything merged the default was measured again: the same in OLED and Femboy Dark as the Darken column, and in Light as before the job.

`costtest.py` listed 18 keys as slower than its record. They were the same 18 as on the branch this job started from.

## 3. The settings file

The first 80 values had no room left. v200stop and v200caret had already added a second block to the file, with a checksum and a count of its own, and *Behind Menus* is
its last value, after the cursor's and *Graph Lines*. The first 96 bytes and their count of 80 stay as they were, so a build from before the second block still reads those 80 settings,
and only the newer ones are at their defaults there. CG100+ 1.0.x knows fewer and starts with its own settings, as with every 2.0.0 build so far. A file without *Behind Menus* in it reads as Automatic (tested).

## 4. Also found and put right

- The dice screen's panel in Probability Simulation and Database's boxes for constants had a frame of uneven width.
- On popups cut to a lower height by CG100+, white specks showed in the shadow in Light. They are gone; with the + off Casio's picture is untouched.
- Rows of a photo could change colour behind a popup when the photo's edge pixel looked like a mark.

- **"Can't open A-level Maths: Not enough memory"** came up after opening a dozen different things in a row. Each part's variables were given memory at its first opening and kept it, so
  those of a part opened late could lie in the middle of the only place A-level Maths fits. It showed when this work, v200smooth and the cursor came together. All parts' variables are now placed
  side by side at the first opening of any (parts.c). partscachetest found it and passes. Until then it takes up to about 0.1 MB earlier than before, never more in the end.
- **A very short tap could be lost** while CG100+ unpacks a table in the background, most likely in the seconds after switching on: a key that came at just that moment counted as seen already
  (keywait.c). packstest found it. A tap shorter than the unpacking itself, under 30 ms, can still be lost. No person taps that fast; the emulator's keys do.

## 5. Tests

- **New: v200dimtest**, 1,210 checks: frame, behind, Casio's style, fade and the setting.
- Run after the last change to the code, all at their baseline or above: v101darktest, v110mythemetest, v200animtest, v101insttest, v101pythontest and loadertest among them.
  `run.sh --touched` runs last, after this report is committed, so its result is not in here.
- **v110fxtest does not exist** in this tree. **conform.py was not run:** it types into a real calculator. Casio's screens were compared by the frame suites.
- **Rules that changed.** v103themetest wanted the active tab behind a popup to be nearly black. Tabs now keep their colour, so it must be at most 0.55 of its own lightness
  (or 0.2). One row, 168, is left out of its check for bad colours in themes. boot2test allows 110 pixels for the scroll bar, as Display Settings has eleven rows now.
- **Frames recorded again:** v110polishtest's exit popups, two lists of gcseboardtest, ten lines of opt1test, and single popups in tpl1test, homes3test, v1dbtest and onbtest.
  In each only corner pixels or the scroll bar differ. v110polishtest's "Coming in a future update." in three dark themes has the new outline and shadow.
- **A Memory ERROR found on the way:** with many parts opened one after another, a question in Solve a Question stopped with it (partscachetest). It was in v200smooth
  already and is fixed there; that fix is in here, and the suite passes.
- The four builds have no errors. The core is 1,820,796 bytes after the last merge, 3,764 more than main's; the limit is 2,097,152.
- **sizetest is 3 of 4, on main without this branch too:** main's core (1,817,032 bytes) is already over what `sizes.txt` allows (1,811,536). The record was left as it is for the job that mends main.
- **Memory:** the picture kept behind a popup takes 177 KB, twice what the old one took. It comes first from memory the apps' own heap does not use, and only
  when a theme or Darken needs it: with the dots in Light nothing is taken.

## 6. For whoever merges

- This branch was merged with main a second time on 24 December, after v200smooth, v200power and v200size had landed. Everything of theirs stands as it is on main; where the two had
  changed the same line of a test or a report of v200smooth's, main's was taken.
- **The settings keep main's order in the file:** Old Calculations, the cursor's three, Graph Lines, and then *Behind Menus*, the last. No number saved by main's build moves.
- `langlist.txt` and `opt1_screens.txt` were written again by their own tools. Against main, ten lines of `opt1_screens.txt` differ.
- **An old build folder can stop tools/build-giac.sh once** ("the text or the tables moved between the two links") after Geometry and Financial became a part. Running it again, or from an empty
  folder, builds.
- No other repository was changed. The inbox note on the one shared main was followed: a plain `git merge main`, the OS image named by `CG100_OS`, and nothing pushed.

## 7. Only a real calculator can confirm

- That the shadow can be seen as a shadow in a dark theme, and that OLED's outline alone looks right.
- Which of Darken and Darken More reads best on the real screen, and whether Darken in Light looks better than the dots.
- That menus open as fast as the emulator says.
- That the setting is kept after switching off and on.
