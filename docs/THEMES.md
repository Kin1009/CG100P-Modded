# Your own themes for CG100+

CG100+ 2.0.0 can use up to 6 themes of your own. Make them on the calculator, or write them on a computer.

**On the calculator:** System > Display Settings > Theme > New Theme. It starts as the theme in use. Pick a row and press OK
to change its colour (arrow keys on the wheel, + and - for brightness, or type the number, A to F are the keys with those
letters). BACK asks whether to save. TOOLS on a theme in the list: Edit, Copy and Edit, Delete.

**In a file:** `CG100P.THM` in the calculator's storage (the top folder). It is plain text; themes made on the calculator are
written to it too, so sharing a theme is sharing its lines.

    # anything after a # at the start of a line is ignored
    name=Ocean
    background=#081828
    text=#e0f0ff
    primary=#103050
    secondary=#0a2038
    accent=64,192,240

| Line | What it colours |
| --- | --- |
| `name=` | the name in the Theme list, up to 15 plain letters; it starts a new theme |
| `background=` | the page behind everything |
| `text=` | letters, numbers and lines |
| `primary=` | the status bar at the top |
| `secondary=` | the tab bar at the bottom |
| `accent=` | what is selected |

- A colour is `#rrggbb`, `#rgb` or `r,g,b` (0 to 255). Capitals and spaces do not matter.
- A colour left out: white background, black or white text, and primary, secondary and accent each as the line above it.
- The first 6 themes are used, from a file of at most 16 KB. The file is read at the start and each time the Theme list opens.
- A line CG100+ does not understand is skipped, and the Theme list says which one. The calculator leaves the lines
  it does not understand, and your comments, as they are.
- Everything else (greys, icons, graph colours, edges) is worked out from the five. Text that could not be read on its
  background is shown lighter or darker than you asked, and the editor says so. The file keeps your colour.
