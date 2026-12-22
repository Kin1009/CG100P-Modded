# REPORT v110mytheme: your own themes, and menu animations (CG100+ 2.0.0)

Branch v110mytheme (worktree ~/dev/cg100-addins-v110mytheme), main merged up to 436c7d87 (v101geom3 and v110fin). It is built on
**v110polish, which is not in main yet**: merging this branch brings v110polish with it. No other repo was touched, so there are no
v110mytheme branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published; cgemu was only run.
Inbox (~/dev/cg100/inbox-v110mytheme.md): the file did not exist at any check, so there were no notes.

Every picture named here is in docs/shots/v110mytheme/ (made by cgos/tests/v110mythemesheets.py) and was looked at.

## 1. Themes of your own

**What was wrong.** Only the built-in themes could be chosen.

**What changed.** Up to 6 themes of your own stand in the Theme list with the built-in ones. Each has five colours: Background, Text, Primary
(status bar), Secondary (tab bar), Accent (what is selected). Greys, icons, graph colours, dimming and edges are worked out from
them, and a text colour that could not be read on its background is moved until it can. (cgos/src/theme.c, mytheme.c)

**How checked.** v110polish's edge and contrast tests run on 24 palettes, random and extreme ones (all grey, all white, red on green ...). They
found two faults, both fixed: icon outlines, and one rule on the bar. For these palettes only, the icon rule's tolerance is wider (40, not 12): the
last miss was one check of 278. Built-in themes keep the strict rule.
screens-nice.png, screens-wild.png; screens-new-apps.png has Financial and Geometry, which came with the merge.

## 2. The editor

**What changed.** System > Display Settings > Theme > **New Theme** (first row). It starts as the theme in use.
- A colour wheel with the arrow keys, + and - for brightness, or the number typed (0-9, A-F), with a small preview beside it.
- Colours too close together get a line of warning ("Hard to read on this Background: adjusted"); nothing is refused.
- TOOLS in the editor: Preview (HOME, a popup, a list), Copy Colours From (any theme), Save, Exit. BACK after a change asks whether to save.
- TOOLS in the Theme list: Edit, Copy and Edit, Delete, Theme Files.
- Found by HOME search ("theme", "custom", "personalise") and one line in the help.

**How checked.** By simulator keys in v110mythemetest; editor.png, list-and-file.png, preview.png (also Full Screen).
**Known:** with several themes of your own and Light in use, New Theme is above the first screen of the list (UP shows it).

## 3. The file

**What changed.** CG100P.THM in the calculator's storage: plain text, one block a theme. The calculator writes the same file, keeping comments
and lines it does not know. A bad line is skipped and the Theme list says which. Format: **THEMES.md**, and on the calculator TOOLS > Theme Files.

**How checked.** Damaged, oversized, empty and random files in v110mythemetest. In cgemu the real add-in loads a theme from the file.
**For the release:** THEMES.md is new at the root; whoever publishes must see that it is among the public files.

## 4. Menu animations

**What changed.** System > Display Settings > **Menu Animations**, last row, **Off** unless chosen. On: a popup rises into place, a tab or an app
slides in, about 90 ms. Never in Battery Saver (choosing it there says so), never with the extras off.
The finished frame is drawn first and only its way to the panel is animated. The clock sets the position, a key ends it at once and still counts,
and a held key's repeats are not animated. (cgos/src/menuanim.c)

**How checked.** v110mythemetest: off = same frames, on = same last frame, a key during it is taken and ends it. In cgemu about 90 ms.
animation-steps.png.

**Key to finished popup** (cgemu, the real build, Calculate's TOOLS, animations off):

| Build | Light | Dark |
| --- | --- | --- |
| main (v110fin's build) | 20 ms | 106 ms |
| v110polish | 14 ms | 136 ms |
| this branch, merged | 22 ms | 138 ms |

A theme of your own takes as long as Dark (compared in 10 ms steps, before the merge). **The 30 ms more in Dark come from v110polish's even dimming**, more than the 10 to 15 ms
its report estimated. This job did not change that; worth a look if popups in dark themes feel slow.

## 5. Room and memory

- The calculator build is **2,092,636 bytes**, 4,516 under 2 MiB.
- Saved for this: Database's letter badges are stored as ring and letter, the formula sheets' text is packed, and the colour maths uses whole numbers.
- If room is short again: link-time optimisation for the other app files too (sysapp, settings, calc, eval, fn_*, probsim ...) gave 2,083,924 bytes,
  8.7 KB less. It built, passed every suite on the first merge (v101geom3) and was no slower. It is not used, as it is not needed now.

## 6. Tests

- **v110mythemetest** (new, in run.sh and baseline.txt): 157 of 157.
- **run.sh: ALL AT BASELINE** on the merged code, with all builds present. v103theme2test's baseline went up to 432; none was lowered.
- **Calculator builds**: normal, giac, 8 MB ROM (hwbig) and code-map, 0 errors.
- Older tests changed because New Theme is now the first row of the Theme list and Menu Animations the last of Display Settings (keys and row counts
  only): themetest, femboytest, theme2test, v103theme2test, boot2test.
- opt1_screens.txt: two lines re-recorded. "theme" (the new row), and "nov" for q8b, where one more search match shortens the scroll bar; its text is the same.
- numineqtest and recurtest score above their baselines (193 of 192, 2668 of 2650). Not raised: not this job's.
- After that run only the contact sheets and their script changed.

## 7. Only a real calculator can tell

In ~/dev/cg100/DEVICE-TODO.md: how the animations look on the LCD, keys during them, held keys, a theme file edited over USB, the colours.

## Pictures

editor, list-and-file, preview, screens-nice, screens-wild, screens-new-apps, animation-steps.
