# REPORT v200glide: the selector glides while an arrow is held (CG100+ 2.0.0)

## In short

- **Hold an arrow and the selector now slides on, row after row, at an even speed.** Before, only the first press slid and then it
  jumped. When a list scrolls, its rows move under the selector the same way.
- **It is not slower.** In 3 seconds a held key gets as many rows with animations On as with Off. Let go and it stops at once, slowing
  down on its way to the row it was going to, never a row more. It slows down at the end of a list too.
- **Tables scroll now as well** (Statistics' lists, for one), with a single press too: their rows used to jump.
- In a dark theme, and when the repeats are at their quickest, there is less time: the rows then move in halves, or jump as before.
- **None of it was run on a real calculator**, only in the simulator and in the emulator (Casio's OS 02.20, both builds). Nothing was
  flashed, copied to a calculator, pushed or published.

![what the panel shows while an arrow is held](../shots/v200glide/held.png)

Four times slower than it is (a GIF can't be quicker):

| | before | now |
|---|---|---|
| the Question list, held DOWN | ![](../shots/v200glide/held-question-before.gif) | ![](../shots/v200glide/held-question-now.gif) |
| HOME, held RIGHT | ![](../shots/v200glide/held-home-before.gif) | ![](../shots/v200glide/held-home-now.gif) |

## 1. The glide goes on while the key repeats

*Was:* `anim_frame()` left out every step while a key repeats.

*Now:* `lib/keys.c` says how many ms are left until the next repeat (`key_repeat_left()`). A row's steps are as far apart as the
repeat gap allows, so they follow evenly from one row to the next, and the last one is on the panel before the repeat is due. How many
there are depends on what a step cost the last time. No time for two: the row jumps, as without animations.

When the key is let go on the way, the selector slows down from the speed it has, and is on its row within about a tenth of a second. On
the way to the last row of a list (`list_step` knows it) it does the same; that can take a little longer than one repeat, which would have
moved nothing there. Lists that step without `list_step` arrive at an even speed.

## 2. Lists that scroll

The rows move evenly under the selector, in the same steps.

- **Tables** are new: no screen names a table's lit cell, so the place the selector went to last is remembered, and when that cell is still lit
  and the rows have moved by one, all columns scroll under it.
- **Spreadsheet**, whose selector is a frame round the cell, glides from cell to cell but does not scroll smoothly, as before.
- **HOME**: at the end of a row of icons the tile jumps to the next row, as it is not next to it.

Steps a row in the emulator, a repeat every 50 ms, then every 30 ms (after 2.5 s):

| | Light, 50 ms | Light, 30 ms | OLED, 50 ms | OLED, 30 ms |
|---|---|---|---|---|
| the Question list | 5 to 6 | 2 (half rows) | 4, scrolling 2 | none |
| Catalog &gt; All | 5 to 6 | ends before | 4, scrolling 2 to 3 | ends before |
| HOME | 5 | ends before | 3 | ends before |
| Statistics' lists | 4, scrolling 3 | 2 or none | 2, scrolling none | none |
| Database's list | 2 to 3 | ends before | none | ends before |

"None" is what is left out: those screens take most of the gap to draw, more so when a theme's colours are mapped on top. Half rows in a
dark theme are not quite even: they come one after the other, late in the gap.

## 3. The pace, measured

Emulator, Light, a key held 3 s: frames shown with animations On and Off, in both builds (giac's from flash).

| | On | Off | On, giac | Off, giac |
|---|---|---|---|---|
| a short list | 62 | 63 | 62 | 63 |
| Catalog &gt; All (to its end) | 26 | 26 | 26 | 26 |
| the Question list | 63 | 63 | 63 | 63 |
| HOME | 63 | 63 | 63 | 63 |
| a form | 62 | 63 | 62 | 63 |
| a table | 63 | 63 | 63 | 63 |

The one frame less is at the end of the list, where the selector slows down; the rows before it come at the same times. No frame came
after the key was let go. In OLED the counts are the same as well.

*Also fixed:* where a dark theme is slow to draw, animations On did cost pace before this: 34 ms a row in place of 30 in Database, 37
in place of 34 in a TOOLS menu, as each frame was copied for the next one's animation. That copy now waits until there is time for it.

## 4. The other styles, Off, and the page keys

- The selector slides in every style on a press, so it does in a hold too, Fade and the others included: a hold that jumps after a
  first press that slides looked broken.
- Off, Battery Saver and the + off: no step, as before.
- **Page keys: none.** A held page key turns a page every 150 ms so that it can be read; moving the page would take that time away.

## 5. Tests

- `v200animtest`: "held arrow: only the first press glides" and the check beside it are replaced by the `hold` part and by the
  pace in the emulator, 12 holds in both builds, On and Off. In the simulator: the repeats come when they do without animations; steps even in distance and in time;
  let go at 18 different moments; the last row; a slow screen; another key on the way; 160 random holds over every style,
  theme and Full Screen. After a hold's last step the panel is compared with the frame, every pixel.
- `v200holdtest`: `key_repeat_left()` with the calculator's own key code on a clock.
- `v200animtest` now runs with the other long emulator suites in `run.sh`, after the rest.
- The last full run of `tests/run.sh`, on this commit with main merged in (up to the branch speedup): every suite at its baseline,
  `v200animtest` 203 of 203 (was 167), `v200holdtest` 170 of 170 (was 169). No baseline went down and no reference frame was recorded again.
- Calculator build: 0 errors, no new warnings, CGOS.g3a 3,310,308 bytes. The giac build
  is 6,452,128 bytes.

## For the maintainer

- `lib/keys.c` and `lib/cg.h` gained `key_repeat_left()`. cg100-sdk has the same lib: it is needed there too, and was not added.
- No other repository was touched, and no inbox notes came in for this job. For Criftal: nothing.
- For a real calculator: how the glide looks on the panel at 50 and at 30 ms, whether it tears, and the pace against Off. They are on the list
  of device checks.
