# v200caret: a smooth typing cursor, and Start-up's "None" by its right name (CG100+ 2.0.0)

## For Sayer, in short

- The typing cursor now **glides** to its new place instead of jumping. What you type is there at once; only the cursor follows, over 60 ms.
  The next key never waits for it.
- It **fades** out and in instead of switching on and off, in the theme's own colours.
- There is a new page, **System > Display Settings > Cursor**: Smooth Cursor (Off, Slow, Medium, Fast), Blink (Casio, Fade, Pulse, Solid) and
  Shape (Casio, Thin, Block, Outline, Underline). A line under them types by itself, so you see what you choose.
- Off, with Blink and Shape on Casio, is exactly the cursor there was. So are the + switched off and Battery Saver (Solid and the shapes stay there).
- Start-up Animation's "None" is now **Your Screen**, and "Your Own" is **Your Own File**. Without a file the message says which file is
  missing, where it goes, and that Your Screen needs none.
- Found on the way, and not new: with **Casio's power-off message**, the calculator could **stay on** after SHIFT AC, the message on the screen
  until you pressed ON. It needed a setting changed just before. Fixed (C).
- **Not tried on a real calculator.** Everything below is from the simulator and from Casio's OS in an emulator. How smooth it looks on the real
  screen is for you to judge: the checks are in DEVICE-TODO.

![the cursor's steps, four times as big](../shots/v200caret/steps-4x.png)

![the Cursor page](../shots/v200caret/cursor-page.png)

![Start-up and Power-off](../shots/v200caret/start-up.png)

Other pictures: [the blinks, step by step](../shots/v200caret/blink.png), [the shapes in each place](../shots/v200caret/shapes.png).

## A. The cursor

**Where it is done.** The programs draw as before: the finished frame, with the cursor at its new place. On the way to the display the cursor
is put back where the display has it (`caret_frame`, src/caret.c), and the wait for the next key moves it, a step at each clock tick. No
app knows of it, a new app has it by itself, and nothing in the frame can be damaged. Two other ways were looked at. Gliding inside each app
would have needed every input line to draw itself several times. A loop that plays the steps after a key, as the menu animations have,
keeps the CPU busy and looks at the keys only between steps.

| | what was wrong or missing | what it does now | how it was checked |
|---|---|---|---|
| 1 Glide | the cursor jumped | 95, 60 or 35 ms, slowing down at the end; its height goes along into a fraction or a power | 12 kinds of input line, each step compared with the screen without a cursor: no other pixel differs |
| 2 Never in the way | | a key ends the glide without anything being drawn; the next one starts from where the cursor is | keys at full speed, held, and after step 1, 2 and 3: the same frames and lines |
| 2 Jumps | | no glide to another line or screen, round the line's ends, over more than half the line, after AC, EXE and OK, in a first frame | a check for each |
| 3 Blink | on and off | solid while typing and for 0.5 s, then Fade: four steps out, four in, Casio's 0.5 s rhythm | the times and levels in three themes |
| 4 Drawing | | only the cursor's old and new box are sent: about 65 to 145 pixels a step | in every theme, with a selection, INS's mark and coloured brackets |
| 5 Setting | none | the Cursor page; search: cursor, caret, smooth, typing | each value is saved and changes nothing else |
| 8 Shapes | none | four more | each in all 12 lines |

**Time.** In the emulator, the same keys at the same moments, without and with the glide: the same number of frames and the same picture at
the end. A key's frame leaves 0.4 ms later in Light and 1.0 to 1.1 ms later in Femboy Dark, the heaviest theme: at the limit asked for (not one
ms longer for a key), and a hair over it there. It is the work of putting the cursor back before the frame goes out. It does not add up: a held LEFT or
DEL repeats as often as before, and the last frame of a second of repeats is no later than that. With Smooth Cursor Off nothing is added.

**Power.** The CPU's time awake in a minute of waiting at a typed line (emulator, ten seconds times six):

| | Casio | Fade | Pulse | Solid |
|---|---|---|---|---|
| Light | 1.42 s | 1.50 s | 1.55 s | 1.39 s |
| Amber | 1.49 s | 1.55 s | 1.61 s | 1.43 s |
| Femboy Dark | 1.51 s | 1.59 s | 1.65 s | 1.43 s |

Fade adds 0.08 s, 0.13 % of the minute. So it stays the default. This is time awake, not a measured current: the emulator can't tell that.

**What to know**

- Block, Outline and Underline are Casio's bar before a fraction, a root or a power, where there is no single character to stand on.
- INS and a selection (CLIP) keep Casio's marks, and Python keeps its box while overwriting.
- Search's cursor stood still before. It glides and blinks now, unless the settings are Off and Casio.
- The two lines typed in Geometry (Edit Animations, the measurement box) now blink with the + off too: Edit Animations' cursor was measured
  blinking in the real OS, the measurement box follows it.
- In Battery Saver, choosing a glide or a fade says that it comes when Power Mode is another.

**The settings file** had 80 values and was full. The new ones are in a second part after the first, with a count and a checksum of their
own. An older build that knows 80 values reads the first part and keeps every setting. CG100+ 1.0.x starts with its own settings on a 2.0 file, as
it did before this. The second part has room for 23 more, v200dim's too.

**With v200stop** (merged here): it had a second part at the same place, for its Old Calculations setting, with one count for both parts. That
setting keeps its place and these three follow it. The count is now this branch's: 80 in the first part, the rest in byte 123. Files written
by a build with v200stop only are read too, and keep all their settings.

## B. Start-up

| | before | now |
|---|---|---|
| Start-up Animation's first choice | None | **Your Screen**, still first and still what a new CG100+ has; the saved number is the same |
| its last, and one of Power-off's styles | Your Own | **Your Own File** |
| Your Own File chosen without a file | "No file" and its name | which file, that it goes to My files, and that Your Screen needs none. The setting stays as it was |
| search | | "last screen", "none", "off" and "resume" find Start-up |

Checked: both lists, the message, choosing it with and without a file, the saved numbers, and files from before. docs/ANIMATIONS.md and the
translators' list follow.

## C. The off that stayed on

- **What was wrong.** With Power-off Style on Casio (and, by the code, with the + switched off, which takes the same way; that was not tried), SHIFT AC first saves what has changed. If AC
  went down during one of the save's file calls and came up between two of them, the OS had seen the key go down and never saw it let go. Its off then waits
  for AC to be let go: the message stays, the backlight on, until another key. It is older than this job: the build of main this branch was merged with
  stays on in 15 of 36 tries, AC held for 40 to 390 ms, in the emulator. It showed here because the save's moment moves with the length of CGOS.g3a.
- **What changed.** The OS's note of a held key is dropped just before its off (`cg_os_keys_drop`, which the USB screen and the way out
  already use), in `os_hw_off`, src/keywait.c. The SDK's lib has no such call: an add-in there that saves and then calls `cg_power_off` can have the same.
- **How it was checked.** The same 36 tries: none stays on. v103powertest has a new check with 12 of them; main's build fails it.

## Tests

- `v200carettest` (new, 287 checks), `v200caretemutest` (new, 14 checks, in the emulator).
- Older suites that made settings files of 80 values, or counted rows on Display Settings, know the new ones. No baseline was lowered. `packstest` compares search on
  the calculator build with the simulator: it now allows for the search's cursor being out at that moment.
- `opt1test`: its recorded screens were made again where only the scroll bar of a search list changed: the new settings are found too, so
  the list is longer. Compared key by key with the build before: the scroll bar in 48 frames; three frames of Display Settings that say Your Screen; seven
  in which "Smooth Cursor" is a row while a longer word is still being typed (after "SM"). Every search ends on the same list as before.
- `costtest`: the same 17 keys are over its old numbers with the build before this and with this one; no key costs over 0.5 % more than there.

## Branches

`v200caret` in this repository only. The coordinator's one note was acted on: main merged without a lock, the OS image named by CG100_OS, nothing
private in the new commits.
