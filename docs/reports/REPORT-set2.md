# REPORT set2: settings you can find, and the Student / Advanced tube

Brief: Sayer, 9 Dec 13:27 (TWO TUBES in NORTH-STAR.md). Inbox: ~/dev/cg100/inbox-set2.md did not exist at the start
or at the end of the job: no notes to act on.

## What changed

1. **System > CG100+** (src/sysapp.c, cg_page). The System Manager has an eleventh row, **CG100+**, after Casio's
   ten (so Casio's rows keep their places and keys; UP from the top reaches it), with CG100+'s own icon. It opens
   one list of every CG100+ setting, grouped under blue headings as Casio heads "Organization" on User Name:

       Level                Student >      (the tube; first)
       Look:   Theme  Dark/Light... >,  Full Screen [toggle],  Boot Screen [toggle]
       Power:  Power Mode  Normal >,  Start in CG100+ [toggle]
       Input:  Lowercase Letters [toggle]
       Maths:  Unlimited Integers, Error Reasons, Exact ln and e [toggles]

   System Manager rows (24 px, seven in view, scrollbar); a heading is never lit (UP/DOWN step over it). Switches are
   Casio's toggles (OK flips them); choices show their value before the chevron and OK opens Casio's list popup
   (Level, Power Mode) or the Theme picker.
2. **Casio's pages are Casio's again**: Display Settings is Backlight Level only (Full Screen and Theme moved), Power
   Properties is Auto Power Off and Backlight (Start in CG100+ and Boot Screen moved; nothing is below the fold now),
   Battery Settings is the battery type (Power Mode moved), Calculate's SETTINGS is Casio's nine rows (Lowercase
   Letters, Unlimited Integers, Error Reasons, Exact ln and e moved). The same values (set_v, os_full_screen) and the
   same CG100P.CFG: old files keep every value. Reset > Settings resets the four Calculate rows as before.
3. **Every setting by its name in search** (catalog.c + settings.c settings_search_*): 51 settings (Casio's in the
   built apps' SETTINGS lists and in System, and CG100+'s). Typed by its name, a setting is listed **after every
   tool, command and hint** (no tool moves for it), as "Name  Where" ("Grid  Graph&Table Settings", "Theme  System >
   CG100+"; the name alone if that is too wide), and only when it has every word of the query. EXE goes straight to
   it: the app's Settings list with the row lit (the same list the app's SETTINGS key shows), or the System page with
   the row lit; BACK returns to where the search was, HOME goes HOME. "setting"/"option" lists them all. Settings of
   the apps CG100+ has not built (Geometry, Spreadsheet, Financial ...) are left out: they would change nothing.
4. **The tube setting: Level: Student / Advanced** (SI_LEVEL, appended to CG100P.CFG: older files load as
   Student). src/advanced.h/.c: `cg_advanced()` (extras on and Level Advanced) is the flag every part of CG100+ asks;
   `adv_entries[]` in advanced.c is where an Advanced entry registers its one-line name; `adv_summary()` gives the
   line "Advanced adds: ..." that the Level setting shows under itself, only once there is an entry (none today, so no
   line). Nothing calls `cg_advanced()` yet: picking Advanced changes no screen (set2test proves it on 225 runs).
   Wording: "Level" was the brief's own and is the plainest I found ("Mode" is taken by Exam/Complex/Power Mode);
   its one cost: search "level" lists Statistics' significance Level (Hypothesis Test) first, the setting second.
5. Help's settings page: "Settings: System > CG100+" over the four lines (they said "SETTINGS > ...", a place that
   no longer has them). Same line count, so no Help frame moved.

## Tests (ALL AT BASELINE)

`tests/run.sh`: **ALL AT BASELINE** on the branch before set2test was added (second full pass), then set2test
**347 of 347** added to baseline.txt. Main itself fails puttest (19/20: needs CGOS.g3a, known) and gint1test
(122/123) in this checkout; neither moved.

- **set2test (new, 347)**: every CG100+ setting from HOME by its new route (lit, and OK does it: saved, popup,
  picker; switches flip back); the moved rows gone from their old pages; **every one of the 51 settings found by
  its name and opened by EXE** (System pages: the same frame as the manual route; app lists: the same rows as the
  app's own list, the row lit); from Calculate and back; HOME from a page; settings always last in every list; a
  **CG100P.CFG written by main** (tests/set2_main.cfg: Dark, Full Screen, Fast, Start On, Boot Screen Off, Lowercase
  Off, the three Maths switches On, set through main's old routes) **loads unchanged** and a save keeps every old value;
  each moved switch shows as saved; **Level both ways** (saved, shown, files differ only in Level) and **Advanced =
  Student on every screen of opt1test's 225 runs**; the Advanced line only with an entry; source checks (cg_advanced
  is extras && Level; only settings/System/advanced.c know SI_LEVEL; nothing asks cg_advanced yet); Casio's pages
  with CG100+ on are the plain OS's frames; the System Manager differs only in its scrollbar column (x >= 376); no
  CG100+ row with extras off; CGOS.g3a under 2 MiB.
- **tests/set2prove.py** (the frame proof; needs MAIN_SIM, not in run.sh): opt1test's 225 runs key by key on main's
  sim and this one: **572 screens differ, every one explained**: the same text rows as main in the same places, plus
  only setting rows below them (or the CG100+ row), and changed pixels only in a scrollbar's columns or under the first
  added row. ("theme" not compared: perfbench's route moved, and main's own keys for it never reached the picker: they
  opened Backlight Level and switched Full Screen on. Fixed to System > CG100+ > Theme.)
- **Rewritten to the new routes (same or more cases)**: boot1test (56), boot2test (59; its "older file" case now drops
  Boot Screen itself, not the newest value), clk1test (83 -> 84: Battery Settings is one row with CG100+ on too),
  ez1test (53), ez3test (25), themetest (618; vanilla Display Settings is Casio's one row), theme2test (336),
  femboytest (179; the CG100+ page's lit row has a value, so no heart, as Settings), apps1test (108: a fourth UP to
  CSV Format), ux6test (971: Error Reasons from System > CG100+).
- **opt1test (382)**: its search check takes the setting rows out of each list and still matches main's md5s (the
  file is unchanged), and fails if a setting is not at the end; its per-key screens re-recorded after set2prove.
  "cost search word" stayed under its 4M bound after the setting scorer worked the "setting" word out once a word.
- **Re-recorded frames (proved by set2prove's rules)**: ux_frames/search-normal.png (NORMAL: the same five rows; the
  scrollbar shorter, Display is listed last for "norm"), pfix1_frames/search-SMALL.png and search-ANGLE.png (Lowercase
  Letters for "small", Angle for "angle", after Small Angles).

**Size**: CGOS.g3a 1,569,552 B (main 1,565,020 B; +4.5 KB), under 2 MiB (2,097,152).

## Previews

~/dev/cg100/spec/set2/ (32 PNGs, Light and Dark): System Manager top and with CG100+ lit, the CG100+ page top and
bottom, the Level popup, Level Advanced, the Power Mode popup, the Theme picker from it, Casio's Display Settings /
Power Properties / Battery Settings / Calculate Settings as they are now, search for THEME, LEVEL, DECIMAL PLACES, and
GRID opened from search. `python3 tests/set2test.py --previews` makes them again.

## Search positions (the row a setting is on when its name is typed)

Row 1-2: Display, ×10 Key, FORMAT Key, Simplify, Show V-Win Settings, Grid, Axes, Label, Graph Simultaneously, Draw Type,
Background, View Window, Σ Display, Backlight Level, Backlight, Battery Settings, Separator, Capture Format, Language,
Country, User Name, Reset, CG100+, Level, Theme, Full Screen, Boot Screen, Start in CG100+, Lowercase Letters, Error
Reasons. Rows 3-5: Exact ln and e, Auto Power Off, √π Result, Show Option Numbers, Ineq Region Type, Derivative, Plot/Line
Color, Sketch Line, Q1Q3 Type, Sub Name, Decimal Separator, Import Sub Name. Second page: Angle (6), Fraction Result (6),
**Power Mode (6)**, **Unlimited Integers (7)**, Table with Graph (7), Complex Mode (8), Coord (8), List File (10).
Third page: Show Equation (15). These are below tools whose names share the words (power, integers, angle, equation):
the price of "no tool moves for a setting". If Sayer wants a setting that has every word of the query listed before
tools that miss one, it is one line in search_fill (after the all-words pass), and set2prove would show what moves.

## Power-user items today, and which tube (recommendations only; nothing moved)

| Item | What | Recommendation |
|---|---|---|
| cis(, cisbin(, induct(, rootpat(, mdet(, zsolve( | Further Maths commands (complex polar, induction, matrices, z*) | **Advanced** (Further Maths is outside the Student tube's AQA 7357/8300 scope; search already hides them, but they are still typable and in CATALOG) |
| dsolve2(, dsolvesys(, dsolvec( | second-order / systems / complex ODEs | **Advanced** (AQA A-level has first-order separable only; dsolve( stays Student) |
| Unlimited Integers (setting) | exact integers of any length (2^200) | **Advanced** (no AQA question needs more than Casio's digits); harmless while off |
| Exact ln and e (setting) | ln 2, e^2 kept exact | **Student**, and worth a novice critique on making it the default: "give the exact value" is an AQA phrase |
| Error Reasons (setting) | a line saying why under Math ERROR | **Student**, and a candidate for on by default (rule 1: say plainly what a tool can't do) |
| Lowercase Letters | a, b, c drawn small | Student (input) |
| SHIFT SETTINGS (Deg/Rad swap) | a key | Student |
| Typed commands (simplify, expand, factor, diff, integrate ...) | rule 6 | both tubes, as now |

None was moved: the brief asks for a novice critique first.

## Rule notes

- Rule 5 got stronger here: with the + extras on, Casio's System pages and Calculate's Settings are now pixel for
  pixel the plain OS's (set2test checks it), because CG100+'s rows left them.
- Rule 2 ("one obvious way"): each setting has one place; search is a way to reach that place, not a second copy.
- Rule 7: the CG100+ page adds a page but removes eight rows from Casio's pages, and two of them were below a fold.

## Files

src/sysapp.c (CG100+ row and page, sys_open), src/settings.c/.h (SI_LEVEL, Calculate's list, settings_run_at,
settings_apply, the search table), src/advanced.c/.h (new), src/catalog.c (setting rows in search), src/help.c;
tests/set2test.py, tests/set2prove.py, tests/set2_main.cfg (new); the tests above; SETTINGS-AUDIT.md.
