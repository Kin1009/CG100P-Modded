# REPORT v110polish: everything CG100+ added looks as if Casio drew it (CG100+ 2.0.0)

Branch v110polish (worktree ~/dev/cg100-addins-v110polish), main merged up to c713a68d (Fast builds). No other repo was touched, so there are
no v110polish branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published; cgemu was only run.
Inbox (~/dev/cg100/inbox-v110polish.md): five notes on looks, A to E, all acted on (section 4), and "Faster builds" (merged).

Every picture named here is in docs/shots/v110polish/ and was looked at. "Before" is main's build of 21 December.

## 1. Icons of the added rows

**What was wrong.** Distribution's Discrete (Table) was the text "x 1 2 3 / P ..."; Continuous pdf a thin bare outline; Equation's seven
added types were plain text or 1 px outlines in another blue than Casio's.

**What changed.** The nine are now pictures (assets/xq_icons.png, tools/mkxqicons.py), drawn with what was measured in Casio's icons
beside them: 84 x 48 cells, 2 px axes, Casio's blue 006ce8 for lines and 98d0f8 for fills, bold letters cut from Casio's own formula pictures
with the unknown letters blue, and Casio's swap of colours on the selected row.

| Row | Before | Now |
| --- | --- | --- |
| Distribution: Discrete (Table) | the text "x 1 2 3 / P . . ." | bars on an axis, Casio's blue |
| Distribution: Continuous pdf | thin outline, no fill | filled curve cut off at its end, on axes |
| Equation: Trig Solve | "sin x=a" in the text font | sin X=a in Casio's bold letters, a blue |
| Equation: Simultaneous (Curves) | "y=ax / xy=b" as text | brace, y=aX+b over X²+y²=c, as Casio's own Simultaneous |
| Equation: Circle | 1 px circle, a dot | filled circle with its radius |
| Equation: Numerical Methods | "x=g(x)" as text | X=g(X), g blue |
| Equation: Lines and Points | thin line, two dots, no axes | line with two points on axes |
| Equation: Area | small, violet | filled area under a curve, 2 px outline |
| Equation: Differential Equation | dy/dx as text | dy/dx=f as a fraction in Casio's letters |
| Database: My files | thin folder outline | folder in Casio's 2 px strokes, blue front |
| Database: Formulae | a lone thin π | πr², r² blue |
| My files: six file types | strong 0000ff blue, 1 px detail | the same pages in Casio's blue, x² on a maths page |
| HOME: Question's badge | brown pixels round the 0 | grey edge as every other badge |
| E-CON5, Python, Financial, 3D Graph, Exam Mode pages | name in the status bar, no battery | Casio's app page: status bar, battery, blue title; same words |

rows-before-after.png, myfiles-before-after.png, question-badge.png.

**Looked at and left** (Light and dark): HOME's other cells and named cells, the Question list and its Topic pages, Calculate's Tools, Catalog and its added
entries, Settings and its added rows, chevrons and toggles, System's list, Display Settings, Power Properties, Battery Settings, CG100+ page,
Geometry, Prob Sim, Conic, Dyna Graph, Statistics, Graph&Table, Recursion, Spreadsheet, Base-N, Num Ineq, Memory, help and the tour. They already
use Casio's own rows, fonts and panels. Power-off Effect still has no chevron: its value would not fit beside the label (V1PWR's choice).

## 2. The busy icon

**What was wrong.** Two different things drew it.
- CG100+'s own (My files, Prob Sim, Dyna Graph): each app had its own copy, in the wrong place in Full Screen.
- **The black square was the OS's**: every write to storage makes the OS draw its hourglass straight on the panel, a black 30 x 22 box past
  the theme, left there until the next frame.

**What changed.** One drawing for all (cgos/src/busy.c): Casio's ring of dots in the bar's text colour on the bar's own colour, at the bar's
end in Full Screen too. In a theme or in Full Screen the OS is told not to draw its own, and ours shows for the length of the write. In
Light, normal size, the OS's stays exactly as it was. A save nobody asked for (a pause, the power-off) shows nothing.

| Where | Shown by |
| --- | --- |
| Any save (captures, settings, files, vars) | busy.c in a theme / Full Screen, the OS in Light |
| Opening a picture or PDF in My files | busy.c |
| Prob Sim's runs, Dyna Graph's moving graph | busy.c |
| giac, CAS, graph drawing | no icon, as on the OS (they show "One Moment Please" or nothing) |

**Not done:** the icon does not turn during a short save. One capture is one storage job of about 0.6 s inside the OS, where CG100+ cannot draw,
so the ring stands still for it; it turns from one job to the next (every 200 ms) and in the long ones (pictures, Prob Sim, Dyna Graph).
Turning there too would mean splitting each write into several trips to the OS, which I did not want to risk with people's files.

busy.png (every theme, normal and Full Screen); busy-emulator.png: the real add-in saving a capture in the emulator, Femboy Dark (before, during,
after) and OLED (during, after): dots on the bar, no box, the bar put back.

## 3. Found on the way, fixed

- **Photos were recoloured by themes** (yellow turned green or blue): a picture in My files now keeps its own colours, also dimmed behind a popup.
  PDF pages still take the theme, so that black text on white does not glare. photos-before-after.png
- **Popup panel**: ours lacked the lower right corner over a black tab bar and had white nicks in Exit's right side. The recorded OS frames have a
  solid frame; ours now has too. This is the only change to popups in Light (3 to 125 pixels each).
- **The giac build did not start** with this branch: 792 bytes of new static RAM left it 32 bytes under the loader's 512 KiB, too few for what gint puts
  after it. The old check ("under 512 KiB") passed. The row is on the stack now (816 bytes spare, main has 656) and v1hwtest asks for 512.
- The low battery message dimmed the screen in its own way; it uses the same as every popup.

## 4. Inbox notes

**A. White pixel on HOME's selection.** Themes looked for the lit shape in runs of black and missed its rounded corners. The shape is now taken as
a whole, with its soft edge mixed toward the theme's page. Test: every tile (with and without Question) in all 28 themes.

**B. White line at Exit CG100+'s OK.** The same cause in the popup's row (its last column was left out). popup-lit-row-before-after.png, popup-exit.png.

**C. Washed-out icons.** Themes mapped icon colours by brightness only. Each theme now has its own nine icon colours (tools/iconpal.py makes
src/icon_cols.h): fill, outline and selected, for blue, orange and yellow. Fills have at least 3:1 on the page, selected colours 3:1 on the row,
where the theme allows it. System's sun and battery are amber in every theme but the two Femboys (they were green, blue or red in thirteen);
Midnight's and Forest's orange, itself nearly amber, is a real orange now, so that the two stay apart.
icons-home-1..3.png and icons-lists-1..3.png: every icon, every theme, both states.

**D. Fuzzy backdrop and edges.** In themes the screen behind a popup is dimmed evenly, no dots, once when the popup opens. Text behind stays
readable; frames, corners and shadows are sharp. Light and SIM_VANILLA keep Casio's checker to the pixel. The light-coloured themes are dimmed evenly
too (dots over a coloured page looked just as fuzzy). popup-before-after.png, popup-exit.png, popup-tools.png.

**E. Draw Graph selected.** Only its left part was found as lit, so the right end stayed white. Whole pill in the highlight colour now; also Display Table
and Execute (Statistics, Distribution). buttons-before-after.png, buttons.png.

## 5. Tests

- **v110polishtest** (new, in run.sh and baseline.txt): 1,334 of 1,334. Tiles, popups, backdrop, buttons, icons' contrast, busy icon, photos, pictures and 43 frames,
  each in every theme. On main's build of 21 December 652 of the then 1,275 passed: it does catch what was reported.
- v1hwtest 69: its static RAM check asks for 512 bytes to spare (see section 3).
- opt1test 401 (was 400): the new picture's checksum.
- Rewritten, same or higher count: v103theme2test (dimming is compared with the screen without its popup), v103themetest (an icon's own colour at the
  edge of a lit box is no stray pixel), v110mergetest (the new picture is packed).
- **Frames re-recorded, after looking at each before and after**: 53 pictures (homes2, homes3, homes4, tpl1, onb, v101files, v101inst, v1db, v1inst) and 46 of
  opt1test's 400 key sequences. Reason in all of them: the new icons, the whole popup corner or the Question badge; nothing else differs.
- **run.sh**: all 147 suites ALL AT BASELINE on the final code (22 December, 02:24), with main c713a68d merged; no baseline lowered.
- **Speed** (instructions per frame, themes only; Light adds nothing): typing +1%, switching screens +11%, the frame that opens a popup 3.6 million
  instead of 2.1 million (about 10 to 15 ms more, once, by estimate). Moving in an open popup does not dim again.
- **Calculator build**: 0 errors, CGOS.g3a 2,094,476 bytes (limit 2,097,152: 2,676 left). The giac, big and code-map builds also build.
- **Emulator (cgemu, the real add-in on OS 02.20)**: HOME, Exit CG100+?, Distribution and a capture in Femboy Dark and OLED, looked at: emulator.png.

## 6. Only a real calculator can tell

In ~/dev/cg100/DEVICE-TODO.md: the busy icon during a real save, the icons on the LCD, the time a popup takes to open in a theme.

## Pictures

rows-before-after, myfiles-before-after, photos-before-after, question-badge, popup-before-after, popup-lit-row-before-after, buttons-before-after (before / after);
icons-home-1..3, icons-lists-1..3, buttons, popup-exit, popup-tools, busy (every theme); emulator, busy-emulator (the real add-in).
