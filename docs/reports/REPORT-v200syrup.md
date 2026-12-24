# V200SYRUP: a theme called Syrup, and a Supporters page

Both thank OverheatedSyrup, who gave the Casio Unlocked server its boosts and tested the storage unlock early. They are there for everyone: nothing in
CG100+ depends on boosting.

**In short:** there is a new theme, Syrup (number 31, the last), and System > Version > TOOLS has a third row, Supporters. With the + off nothing changed.
**Nothing here has run on a real calculator yet**; the checks for one are at the end.

Pictures: [beside Amber and Ember](../shots/v200syrup/beside_amber_ember.png), [the three palettes tried](../shots/v200syrup/palettes.png),
[Supporters, in Light and Syrup](../shots/v200syrup/supporters.png), [15 more screens](../shots/v200syrup/more_screens.png) (the graph there has the colour-blind-safe colours).

## The theme

A warm brown page (`381D0C`), cream text, a golden lit row (`E8A62C`) with dark text, and bars that go from dark maple to amber.

- **Not Amber, not Ember.** Amber is black with orange text, Ember grey with a burnt-orange lit row. Syrup's page is brown and clearly lighter than both; its text is cream and
  its lit row gold. It is also over the suites' least distance from every other theme, Coffee included, the nearest in idea.
- **The drip.** Syrup runs over the status bar's top right corner, 16 x 13 pixels, where Femboy has its heart. It is drawn on the bar only, and not where a screen or the busy ring
  has something there. It has none of Femboy's other extras: no hearts, sparkles, heart cursor or line at the start.
- **How it is built.** The gradient is Femboy's code with two other colours. A theme's extras without a heart colour now mean "bars and drip only".
- **Titles stay blue.** That colour is also the graphs' Blue, which has to look like its name.
- **Where it is in the list.** Last, after Gay Dark, because the picker puts themes with extras of their own at the end. Saved themes keep their number.
- **Colour-blind-safe graph colours** made for it: the closest two of the seven are 15 apart or more (CIEDE2000) in every kind of sight checked; its standard ones come down to 4.
- **Cost.** Changing screens takes 7 % more instructions a frame than Amber, a little less than Femboy.

**The palettes tried** (Syrup is the first):

| | page | lit row | why not |
|---|---|---|---|
| Syrup | `381D0C` | `E8A62C` | chosen: clearly brown, and the gold stands out most |
| B, darker | `26130A` | `C98A1C` | nearly as dark as Amber, and its lit row nearly the same colour |
| C, lighter | `4C2A10` | `F6BE4A` | the page and the bars run together; the calmest text, but the least depth |

(The picture was taken before Syrup's yellow graph colour was made stronger, to stand further from the cream.)

## Supporters

- The row is under Licence, with the + on. The page: the title, "Thank you for boosting Casio Unlocked", the names. BACK, LEFT, EXE and OK go back to Version.
- The names are one list, `supporters[]` in `cgos/src/sysapp.c`: the next one is one more line at its end. Five fit; with more, UP and DOWN scroll and there is a scroll bar.
- **Languages:** as CG100+'s other own pages, it is in English in every language until those texts are translated; its texts are in the translators' list (`cgos/tools/langlist.txt`).
  Names are never translated.
- `SIM_SUPPORTERS=9` shows nine names in the simulator, for the tests. It isn't in the calculator's build.

## Also changed

`tools/cbpalette.py --only NAME` works out one theme's colour-blind-safe colours in half a minute and leaves the others. For all 32 it ran over 10 minutes.

## Size

| bytes | main | this |
|---|---|---|
| core `CGOS.g3a` | 1,792,392 | **1,793,352** (+960; 303,800 left of 2 MiB) |
| the seven parts together | 2,569,988 | 2,569,988 |

## Checked

- New: `v200syruptest`, 86 checks: the colours, the contrast of text on every colour of the bars, the drip and that nothing else is drawn over a frame (six screens, Full Screen on and off),
  the theme chosen, saved and there after a restart; the Supporters row and page, every way out, scrolling with nine names, five other languages, Large Text; no row with the + off, and Version
  the same to the pixel with the + on and off.
- Theme suites, which look at every theme, Syrup now too: `themetest` 890, `theme2test` 469, `v103theme2test` 486, `v110polishtest` 1469, `v200carettest` 307, `v103themetest` 123, `femboytest` 424,
  `v1g3dtest` 465: all pass. Where they name the themes that have extras, Syrup was added.
- `v200edgestest` 764: Supporters with nine names is one of its scrolling pages. Its reference with the + off was recorded with main's simulator.
- `opt1test`: two frames of the theme list were recorded again. One more theme makes its scroll bar a little shorter; compared with main, nothing else differs.
- The four builds have no errors, and no warning in the lines added.
- The suites this change needs (`run.sh --touched`) run on the final commit, after this was written.

Branches in other repositories: none. No notes came in while it was made.

## On a calculator (also in the maintainer's list)

- Syrup on the real screen: the page looks brown, not black or red; the bars are smooth; the drip looks like a drip
- Syrup: the grey text and the dark text on the gold row can be read
- System > Version > TOOLS > Supporters opens, and BACK goes back to Version
