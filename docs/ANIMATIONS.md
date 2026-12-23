# Animations in CG100+

Everything here is in System > Display Settings. Search on HOME finds it too: "animation", "effect", "power-off".

## Menus

**Menu Animations** says how one screen turns into the next: Slide (as it starts), Fade, Zoom, Push, CRT or Off.
**Animation Speed** is Fast, Normal or Relaxed. An animation never holds you up: press the next key and it ends at once.
Off, Battery Saver and the + switched off show none at all.

## Switching off and on

**Power-off** has a **Style** (what is shown) and an **Effect** (how it goes to black). A small picture under the two shows
the choice, and it plays when you pick it.

- Styles: CG100+, Casio, Your Screen (the quickest: what you were doing goes to black), Theme, Minimal, Name (your User
  Name, when one is set), Your Own, Off.
- Effects: CRT, Fade, Shutter, Dissolve, Glitch, Rings.

**Start-up** is off until you choose one: CG100+, Fade, CRT or Your Own. Any key ends it.

## Your own

You need a computer with Python 3 and Pillow (`pip install pillow`), and `mkanim.py` from `cgos/tools/`.

    python3 mkanim.py my.gif POWEROFF.CGA            a GIF, at its own speed
    python3 mkanim.py pictures/ STARTUP.CGA --fps 25   a folder of pictures, in the order of their names
    python3 mkanim.py photo.png POWEROFF.CGA --fit   one picture, made to fill the screen

1. Make the file. For switching off it must be called `POWEROFF.CGA`, for switching on `STARTUP.CGA`.
2. Copy it into the `My files` folder on the calculator.
3. Choose Your Own: in Power-off > Style, or in Start-up.

The screen is 396 x 224 pixels. A smaller picture is shown in the middle, on black. An animation can be 2 seconds long and
its file 400 KB at most. When the file is too big, use fewer pictures (`--fps 15`), a smaller size or plainer colours.

A file that is damaged, cut short or too big is refused with a message when you choose it. If it goes wrong later, CG100+'s
own animation plays instead: switching off and on always works.

After its last picture, a power-off animation goes to black with the chosen Effect. When the calculator is switched off
outside CG100+ (it needs the Casio Unlocked OS image), only the last picture is shown, then the Effect.
