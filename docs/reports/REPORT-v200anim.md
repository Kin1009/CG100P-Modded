# v200anim: animations for the menus, switching off and switching on (CG100+ 2.0.0)

Branch `v200anim`, from main, main merged back in. No other repository was changed.

**Every power-off style, side by side (Amber, Femboy Dark, OLED):**

![every power-off style in three themes](../shots/v200anim/off-all-styles.png)

| CG100+ | Your Screen | Theme |
|---|---|---|
| ![CG100+](../shots/v200anim/off-cg100.gif) | ![Your Screen](../shots/v200anim/off-your-screen.gif) | ![Theme](../shots/v200anim/off-theme.gif) |
| **Minimal** | **Name** | **Your Own (an example)** |
| ![Minimal](../shots/v200anim/off-minimal.gif) | ![Name](../shots/v200anim/off-name.gif) | ![Your Own](../shots/v200anim/off-your-own.gif) |

(The seventh and eighth choices, Casio and Off, are the calculator's own screen and black at once.)

**Nothing here has run on a real calculator.** The pictures are the simulator's; the times are from Casio's OS 02.20 in an
emulator (cgemu) with this build in it. The emulator has no caches, so a real calculator's times differ. Nothing was flashed,
copied to a calculator, pushed or published. What only a real screen can tell is in DEVICE-TODO.

## What is new, in short

| where | before | now |
|---|---|---|
| Menu Animations | On, Off | Off, **Slide** (the old On, and what a new CG100+ has), Fade, Zoom, Push, CRT |
| Animation Speed | none | Fast, **Normal**, Relaxed (only shown while a style is on) |
| the lit row, icon, tab, cell | jumps | glides, everywhere, in every style |
| Power-off | one row: CG100+, Casio, Off | a page: **Style** (8) and **Effect** (6), with a live picture that plays what you pick |
| Start-up | none | **None**, CG100+, Fade, CRT, Your Own |
| your own animation | none | a GIF, a picture or a folder of pictures, made with `cgos/tools/mkanim.py` |

Everything is in System > Display Settings, and HOME's search finds it by "animation", "transition", "effect", "motion",
"power off" and "startup".

![the settings pages](../shots/v200anim/settings.png)

## 1. Menu styles

*Was:* one style. *Now:* five, for opening and closing apps, pages, tabs and menus. Closing runs the other way round; the next
tab comes from the right, the one before from the left. Zoom grows an app out of its icon and puts it back there. CRT opens the
new screen from a bright line, as the power-off closes one. A saved On is Slide, a saved Off stays Off, and a settings file from
before the setting existed gets Slide once.

![each style, step by step](../shots/v200anim/menu-frames.png)

| Slide | Fade | Zoom | Push | CRT |
|---|---|---|---|---|
| ![](../shots/v200anim/menu-slide.gif) | ![](../shots/v200anim/menu-fade.gif) | ![](../shots/v200anim/menu-zoom.gif) | ![](../shots/v200anim/menu-push.gif) | ![](../shots/v200anim/menu-crt.gif) |

What each costs in the emulator (a whole screen, Normal, 90 ms):

| | steps | longest time between two steps |
|---|---|---|
| Slide | 11 | 9 ms |
| Fade | 3 to 4 | 27 ms |
| Zoom | 9 | 14 ms |
| Push | 10 | 8 ms |
| CRT | 11 | 9 ms |
| the selector, in any style | 9 | 8 ms |

Fade is the heavy one: every pixel of the screen is mixed at each step. It stays above 30 steps a second, but has few of them.

**It never slows you down.** Steps follow the clock, so a slow moment gives fewer steps, not a longer animation. A key ends it at
once and then does its job. A held arrow glides once and then moves as fast as with Off. Typing in an editor never starts one.
Off, Battery Saver, the + switched off and the comparison with Casio's own screens have none at all. While it is on it keeps one
extra picture in memory (177 KB).

## 2. The selector

*Was:* the lit row jumped. *Now:* it slides from where it was to where it goes, over 70 ms, and changes size on the way: HOME's
icons (across and down), lists, settings, menus, Catalog and search results, tabs, buttons, form fields, table cells and themes.

![the selector, step by step](../shots/v200anim/selector.png)

![Femboy Dark](../shots/v200anim/selector.gif) ![OLED](../shots/v200anim/selector-oled.gif)

- One piece of code does all of it (`cgos/src/menuanim.c`): it compares the screen before with the new one, finds the lit box in
  both and moves it. No app has code of its own for this, so a new screen gets it too.
- Text under the box changes colour where the box covers it, never a mix.
- When a list scrolls, the rows move and the selector stays. From the last row to the first it is a short fade, not a trip across.
- An arrow pressed before it arrives carries on from where the box is. OK always acts on the row you chose, not on where the box is.
- The lit HOME icon lifts by two pixels when the selector lands.

## 3. Small places

![the small places](../shots/v200anim/places.png)

An answer in Calculate and its Working settle by a few pixels, an error shakes once, a switch slides, a changed value rolls, the
tick of a finished save or copy is drawn, and a new theme melts into the old one.

**Left out, because they got in the way:**

- Search results settling as they come in: they come with every letter typed, so the list kept moving while you read it.
- A second blend when HOME scrolls: the rows had already moved.
- A dot popping in at a ticked choice: a list closes as soon as you choose, so nobody would see it.
- Shutter for Minimal and Name: on a nearly black picture it is only stripes.

## 4. Power-off

*Was:* CG100+ with the CRT effect, or Casio, or Off. That one is the default and is unchanged, pixel for pixel. *Now:* the
styles above, each with CRT, Fade, Shutter, Dissolve, Glitch or Rings. Theme, Minimal, Name, Your Screen and Your Own have no
branding. Name is only offered when a User Name is set. Its letters are Inter (SIL Open Font License, `docs/licences`).

| CRT | Fade | Shutter |
|---|---|---|
| ![](../shots/v200anim/effect-crt.gif) | ![](../shots/v200anim/effect-fade.gif) | ![](../shots/v200anim/effect-shutter.gif) |
| **Dissolve** | **Glitch** | **Rings** |
| ![](../shots/v200anim/effect-dissolve.gif) | ![](../shots/v200anim/effect-glitch.gif) | ![](../shots/v200anim/effect-rings.gif) |

Step by step: [Amber](../shots/v200anim/off-frames.png), [other themes](../shots/v200anim/off-frames-themes.png).

| SHIFT AC, in the emulator | first change | dark |
|---|---|---|
| CG100+, CRT (as before) | 0 ms | 957 ms |
| Your Screen, Fade | 0 ms | 477 ms |
| Your Screen, Glitch | 0 ms | 539 ms |
| Theme, Shutter | 0 ms | 700 ms |
| Theme, Rings | 0 ms | 714 ms |
| Minimal, Dissolve | 0 ms | 780 ms |

These include about 140 ms of black before the light goes off. All end in black, and nothing is seen after it. ON during the
effect still brings the screen straight back.

**Outside CG100+** (from Casio's own apps, with the Casio Unlocked OS image) a small program in `CUHOOKS.BIN` does it:

| style | outside CG100+ |
|---|---|
| CG100+, Theme, Minimal, Name | the same picture. Every effect has the same frames, except that Dissolve crumbles in place instead of falling |
| Your Screen | the Casio screen showing. CRT and Shutter; the other effects close as CRT, as there is no memory for a copy of the screen |
| Your Own | its last picture, then the effect. If that picture is too detailed to fit, CG100+'s |
| Casio, Off | as before |

A setting changed there means a new `CUHOOKS.BIN`, written with the next save as before; it is not written again when nothing changed.

## 5. Start-up

*New, None as it starts.* ![CG100+](../shots/v200anim/start-cg100.gif) ![Fade](../shots/v200anim/start-fade.gif) ![CRT](../shots/v200anim/start-crt.gif) ![Your Own](../shots/v200anim/start-your-own.gif)

[Step by step.](../shots/v200anim/start-frames.png) It comes out of the black that ON already has, and ends on the screen you left.

| ON, in the emulator | first light | finished |
|---|---|---|
| CG100+ | 100 ms | 752 ms |
| Fade | 64 ms | 852 ms |
| CRT | 64 ms | 916 ms |

These count from ON going down; the animation itself is under 700 ms. Any key ends it and still counts: 7 types a 7. There is no
white and no Casio screen in between. After a long off with Start in CG100+ on, it plays from black into the last screen; what
comes before that is the OS's own start (v200boot).

## 6. Your own

[docs/ANIMATIONS.md](../ANIMATIONS.md) is the page for it. `mkanim.py` makes `POWEROFF.CGA` or `STARTUP.CGA` from a GIF, a
picture or a folder of pictures; they go into My files. The limits are 396 x 224, 2 seconds and 400 KB. A file that is missing,
damaged, cut short or too big is refused with a message when it is chosen. If it goes bad later, CG100+'s own plays, and
switching off and on always works.

## Checks

- New suite `v200animtest`: 161 of 161, in `baseline.txt`. Every style and place ends on the very frame it has with animations
  Off, in every theme, with Full Screen on and off; a key at any step ends it and does its job; pixels and time per step are under
  a limit; settings from before are kept; 300 broken animation files; the outside program run on the PC against CG100+'s frames;
  search; and the times above in the emulator.
- Older suites that walk through Display Settings or name the old Power-off Effect row were changed to the new page. In opt1test,
  43 of the recorded key sequences show other lists halfway through a word, because the new settings are found too; the last screen
  of every sequence is as it was. No baseline was lowered.
- `tests/run.sh` with main merged in (up to v110maths2): all 171 suites at baseline, `v200animtest` 161 of 161, `v200snaptest` 52 of 52.
- Calculator build: 0 errors, no new warnings, CGOS.g3a 3,114,108 bytes (limit 3,145,728). The giac build is made too.

### The first merge, and what stopped it

The first try at merging this branch was undone: `v200snaptest` had 51 of 52, everything else was at baseline.

- **It was not the animations, as far as can be shown.** The very commit that was merged, built again and tested alone, passes
  52 of 52. So does this branch with the newer main. Which check failed then is not known: that run's output was overwritten by later ones.
- Two causes outside this branch fit. All worktrees shared one scratch folder for the emulator suites, and another job was at work
  at the time. And the check "SHIFT AC in a sum" depends on the length of CGOS.g3a alone: that same build stops the sum in 1141 ms,
  and in 1722 ms with 4,096 zero bytes added at its end, over the 1300 ms allowed then.
- Both are settled: each worktree has its own scratch folder now, and main allows 1800 ms for that check (reason in REPORT-v110fmstats).
  It measures 1126 ms here.

Limits that are wider than before, and why (two commits taken over from another branch):

| check | was | now | why |
|---|---|---|---|
| start-up times in `v103powertest` and `v200snaptest` | fixed | the old limit, plus 1 ms for each 5,500 bytes of CGOS.g3a over 2,360,000 | the loader copies the whole file at a start; measured, 436 KB more takes 75 ms more |
| Casio's own cold start (`v103powertest`) | 2140 ms | 2140 ms plus a third of that; it replaces the fixed 2155 ms this branch had | no CG100+ code runs before it, but the storage it opens holds the file |
| time a suite may take | 1800 s | 5400 s | a busy PC; the emulator's long suites now run after the rest, four at a time |

## Good to know

- The settings file (CG100P.CFG) is now full: 80 of 80 values. The next setting needs a longer file or a freed place.
- The number keys in Power-off > Style move by one when a User Name is set, as Name comes in between.
- The pictures come from `cgos/tests/v200animsheets.py`, the letters from `cgos/tools/mknamefont.py`.
- **CGOS.g3a is nearly at its limit: 31,620 bytes are left of 3 MiB.** main alone has 3,068,052 bytes; this branch adds 46 KB. The next
  big job needs room made first.
- Inbox notes acted on (23 Dec): main merged again, `langlist.txt` written with its tool, the two test commits taken, the failed check
  looked into. The letters and Edexcel changes come in with another job, so they are not in here.

## For Criftal

Nothing. None of the maths or Edexcel files was changed.

## After the first run on a real calculator (23 December, branch fixglide)

Found by using it: HOME's sliding tile had notches between two icons, a strip of the next tile was lit before the tile got
there, and some lists (Recursion's Catalog from the sixth row on, Equation, Distribution, Financial, Base-N) moved a piece of a
row's picture sideways instead of scrolling.

- The two tiles' own rounded corners are no longer copied into the selector; a scrolling list's lit row keeps its corners too.
- HOME says where its tile is (`home_tiles`) instead of it being searched for in the picture. Femboy Dark, whose status bar changes
  with the tile, slides now as the others do.
- When the lit row is where it was, the list scrolled: that is tried first.
- The line under a list's title stays while the rows move under it.
- Between a row and a round button (Draw Graph) the selector's corners change shape on the way (`ca`, `cb`, `go`); the button's
  outline and corners were dashes inside it, and it became round only at the end.
- Tests: five more checks, all failing before this; "every theme" in the suite was five themes, now it is all 29.
- In forms (Binomial Expansion, Distribution, Solver, Recursion, Hypothesis Test, 3D Graph and others) the way to Execute and back had no
  animation: Casio's lit Execute stands one pixel left of the unlit one, and in some forms the rows scroll as it is reached. The
  only lit row or button of each frame is now looked for by itself (`lit_seen`, `lit_alone`). Test: 13 forms, Full Screen and not.
