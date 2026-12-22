# REPORT v110search: one search from HOME for everything

Branch `v110search` (worktree `~/dev/cg100-addins-v110search`, from main cff9bf9c). No other repo or branch was
used. A throwaway copy of the merge-base (`git archive cff9bf9c` in `/tmp/v110base`, sim and calculator build)
was used only for before/after comparisons (frames, costs, sizes). Nothing was flashed, copied to a calculator,
pushed or published.

Inbox (`~/dev/cg100/inbox-v110search.md`): read before each major step and before finishing; it never existed,
so no notes were acted on.

## How it was checked, in short

* **tests/v110searchtest.py** (new, in run.sh, baseline 368/368): 75 queries typed from HOME as a student would
  (CHAIN RULE, BINOMIAL TEST, NORMAL, DARK THEME, IRON, IORN, 26, Fe, x²+y² by ALPHA's keys, MY NOTES, SPEED OF
  LIGHT, SUVAT, STATISTICS, SYSTEM, R FORM, CHIAN RULE, HYPOTHISIS TEST, ...) plus two My files titles: for each,
  the first row, EXE opens that exact screen (its title/row/field checked in the text log), BACK shows the
  list again as it was, BACK BACK is HOME's own frame. No Match for STOPWATCH and STRONG (no typo to STRING);
  HOME from an opened screen is HOME's frame with that app lit; Dark, Femboy, OLED and Full Screen for six
  queries (list and opened screen drawn, no Light leak); + off (vanilla) has no hint and no search; cost.
* **Light, untouched screens are pixel-identical** to the merge-base: the only differences in every suite's
  frames are the HOME hint box (x 82–153, y 6–17) on frames that show HOME's status bar (re-recorded, below).
* **Calculate's own search is unchanged in order** (searchtest 692/692, opt1test's SEARCHLOG lists identical to
  main's) and is now **faster**: max/mean host instructions per letter, branch vs merge-base sim (-O1):
  "area of the shaded region" 8.57M/5.02M vs 9.44M/5.47M; "hypothisis test" 6.52M/3.74M vs 7.10M/4.09M;
  "normal distribution" 6.52M/4.87M vs 7.10M/5.28M. HOME's search, which also scores apps, elements, constants
  and files: 10.75M/6.40M, 7.99M/4.81M, 8.21M/6.13M (the test holds it under 1.4× Calculate's and 14M).
* **tests/run.sh: ALL AT BASELINE** (127 suites), calculator build 0 errors. CGOS.g3a 2,096,924 B (under 2 MiB by
  228 B; merge-base 2,084,560 B), CGOS-giac.g3a 5,184,816 B, static RAM +2,672 B (the HOME list and its scores).
* Contact sheets in `docs/shots/v110search/` (below) were looked at.

## 1. CATALOG on HOME: one search, said on HOME

**Wrong:** HOME's CATALOG search (G3) listed only Calculate's Catalog items, topic notes and settings; picking
anything typed it in Calculate's line. Apps, Distribution/Statistics/Equation screens, the Periodic Table,
constants and My files could not be found from HOME, and nothing on HOME said the key existed.

**Changed:** `home.c` draws a magnifier and "CATALOG" (small font, white like the title) in the status bar between
the UK badge and HOME, + on only (vanilla: none, CATALOG does nothing as on the OS). It is not at the bar's right
end so Femboy's heart and splash line are untouched and no theme moves it. CATALOG opens Calculate's own search
popup (same look, keys, SHIFT/ALPHA indicator pictures of the OS) with `catalog_home` set.

## 2. The index and the order

**Changed:** `homesearch.c` (new) is the data and the doors: every HOME app with AQA words; Database's three
doors; Equation's types (Casio's three, Simultaneous (Curves), Circle, Differential Equation); Statistics'
Binomial Test, 1-Sample Z Test, Regression; the Formula Solver menu, Free Body and the two Normal forms; R Form
and Identity Check (Calculate TOOLS); Help. Generated rows: the OS's 118 elements (name, symbol alone, number),
the 39 physical constants (names and symbols), My files titles (read once per search), HOME's add-ins.
Calculate's index is reused as it is: Catalog items and favourites, topic screens and notes, Solve a Question's
types, every Settings row (settings_search_*).

Order (catalog.c search_fill, rule: nothing Calculate lists moves): Calculate's list for the same words, in its
order; HOME's rows found by their **name** go into each score slot after Calculate's rows of that score (an exact
whole app name, e.g. SYSTEM or DISTRIBUTION, first); rows found only by a **key word** (KEY4), Solve types and
key-matched constants after everything Calculate lists, settings included; inside-word matches last.
homesearchtest checks "every row Calculate lists, in its order" for its queries.

## 3. OK opens the screen, ready; BACK the results; HOME goes HOME

**Changed:** apps open over HOME through `home_open_app` (as main.c's loop opens them, `os_from_search` set);
each app's BACK at its top screen leaves it while `os_from_search` (Distribution, Statistics, Equation, Num Ineq,
Recursion, Spreadsheet, Base-N, Graph&Table, Prob Sim, Calculate with an untouched line, Database). Presets open
the exact screen: Distribution's Setup of that distribution, Statistics' list editor or a test's form (Binomial
Test on its H1 row), Equation's type, the Periodic Table at the element's page, the constant lit in its category,
a My files file in its viewer, a Settings row lit (settings_search_open), a Calculate command typed in the line
(Calculate opens), Solve a Question's type alone (`xq_solve_only`: BACK to the results, not the types list).
BACK from any of them shows the list as it was (row and scroll kept, list read again so My files changes show);
HOME goes HOME with the app lit. System's exit and add-ins picked return to home_run as from HOME.

**Topic rows with facts** (Normal/Binomial/Discrete Distribution, Hypothesis Test, the 1-Variable rows): from HOME
they open their screen with the row's facts as a popup over its first frame (`hs_card_set` / `hs_key`); any key
closes it and the screen is ready; BACK/HOME act at once. (Calculate keeps showing the facts alone, as before.)

## 4. Typo tolerant, maths typed

**Changed:** a word of 4+ letters that starts no word of the index is read as the nearest index word with the
same first letter, one edit (two from 7 letters; a wrong letter counts only in a long word, so STRONG is not
STRING): CHIAN → CHAIN, IORN → IRON, HYPOTHISIS → HYPOTHESIS, STASTICS → STATISTICS. Short forms (SD, HCF, TP,
SOHCAHTOA, PMF) are AQA's words. ALPHA in HOME's search types the keys' own characters (digits, x, operators,
x²) as the OS's text fields do; x²+y² finds Circle, x³ Cubic, x² Quadratic; a number finds that element.

## 5. Size (CGOS.g3a under 2 MiB)

The first complete version was 2,336 B over 2 MiB (gint1test, batlogtest, v1giactest, v101tlbtest, v101crashtest
check it). Cut without losing anything: HOME's scores in one table (no per-kind loops or id table), one
`name_score` for names and key words, the screen opener shared by both searches (`screen_open`, rule 2: it was
written twice), the element/constant/file doors reusing db_table_run / db_const_run / cudb_run with a preset (not
copies of them), the constants' names and words as one string, My files titles in one block, a table for ALPHA's
key characters, a bitmap magnifier, key words that only repeated a row's own name or a plural removed (stems
match plurals). The giac build still starts (v1giactest, v1hwtest on the emulator).

## Tests changed or added

* **v110searchtest.py** new (368 checks), in run.sh and baseline.txt.
* **homesearchtest.py** rewritten for the new behaviour (48 checks, as before): OK opens instead of typing in
  Calculate; BACK from an opened form returns to the results; "every row Calculate lists, in its order".
* **searchtest.py**: the DISTRIBUTI check allows HOME's Distribution app row among the first rows (the three
  distribution rows still first among Calculate's, Discrete in the first four). 692/692.
* **v1solve2test.py**: "HOME search: BACK from it goes to the types" is now "goes back to the search" (the type
  opens alone from HOME). 79/79.
* **onbtest.py**: "BACK from the tour opened in search: HOME" became two checks: BACK shows the search again,
  BACK again is HOME. Baseline 159 → 160.
* **recur harness**: links src/ without home.c, so `os_from_search` lives in keywait.c and `home_open_app` is
  weak (recurtest unchanged).

## Frames re-recorded (every difference is the HOME hint box, x 82–153 y 6–17; compared with the merge-base)

* `tests/opt1_screens.txt`: start-up, home, open-apps, theme lines (HOME's status bar).
* `tests/onb_ref/search-welcome.png`: HOME's bar behind the search popup.
* `tests/v1giac_ref/exit-first-exe.png`, `off-on.png` (also used by v1hwtest): HOME on the emulator.

## Daily screens and contact sheets (docs/shots/v110search/, looked at)

* `daily-poweroff-startup.png`: start-up (HOME's first frame) and the power-off effect (logo, CRT line, black,
  last), merge-base vs branch: power-off is identical; start-up's HOME gains only the hint.
* `home-before-after.png`: HOME before and after in Light, + off (vanilla: no hint), Dark, Full Screen, Femboy
  (splash line and heart kept) and OLED.
* `search-lists.png`: the lists for 15 queries (CATALOG, IRON, NORMAL, DARK THEME, BINOMIAL TEST, SPEED OF
  LIGHT, x²+y², ALPHA and SHIFT indicators, IORN, CHIAN RULE, STOPWATCH, MY NOTES, a My files title, SYSTEM).
* `opened.png`: what EXE opens (Iron's page, Normal with its facts then ready, Theme row lit, Binomial Test's H1,
  c lit, diff( typed, SUVAT, a file), BACK to the list, BACK to HOME, HOME with the app lit.
* `themes.png`: Dark, Femboy, OLED, Full Screen.

## Real calculator only (lines in ~/dev/cg100/DEVICE-TODO.md, "v110search:")

The hint's look at arm's length in four themes; typing lag per letter; IRON EXE / BACK / HOME; a My files file
put by USB; NORMAL's facts popup; the giac build starting and searching.
