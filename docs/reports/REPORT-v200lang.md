# v200lang: CG100+ in the calculator's six languages (CG100+ 2.0.0)

Branch `v200lang`, from main, main merged back in. System > Language now does what it does on the calculator: English,
Français, Español, Português, Italiano, Nederlands, in the words, letters, abbreviations and line breaks of Casio's OS 02.20.

Nothing was flashed, copied to a calculator, published or pushed. There was no inbox note (looked for before each big step).
**Nothing here has run on a real calculator**: the checks were made in the PC simulator, and with the calculator build in an
emulator running the real OS. The checks left for a calculator are at the end.

![HOME](../shots/v200lang/home.png)
![before and after](../shots/v200lang/before-after.png)

## 1. How it matches the real OS

The same keys were pressed in the real OS 02.20 and in CG100+, in English and in the five other languages, and the pictures
compared pixel by pixel. The screens were every app's pages, menus and settings, every element and constant of Database, the
Catalog with its 26 letter jumps, error messages, and about 2,760 screens reached by random keys.

| | screens | identical to the OS |
|---|---|---|
| English | 4422 | 3884 |
| French | 4422 | 3884 of those 3884 |
| Dutch | 4422 | 3884 of those 3884 |
| Spanish | 4422 | 3883 of those 3884 |
| Portuguese | 4422 | 3875 of those 3884 |
| Italian | 4422 | 3875 of those 3884 |

* The 1 and 9 left in Spanish, Portuguese and Italian are the typing cursor, caught on in one picture and off in the other.
* **538 screens differ from the OS in English too.** In 370 of them at most 66 pixels differ: most of the ones looked at
  were the cursor. The others are differences CG100+ already had (section 5). They differ in the other languages as well, so
  for these 538 "the same as the OS" is not shown; what was looked at had the right words.
* About 1,200 more random screens differ from the OS in English and were left out of the table: not compared in the other
  languages.
* The comparison leaves out the scroll bar's columns, which are CG100+'s own.

1,954 of these screens are kept in the five languages as private references (9,770 pictures) for the new suite. Casio's pictures and words are not in the repo.

## 2. Point by point

**1. The engine.** *Was:* System > Language could be opened but only English did anything. *Now:* text is translated where it is
drawn and measured (`os_text`, `os_text_width`, popups, buttons, tab bars). The English text is the key; no entry means
English. In English that is one test, and the pixels are the same. A job that adds a screen writes it in English and needs
nothing else; `src/lang.h` has the few exceptions. Two texts that are the same in English but not in another language
("Color" is CouleurGrph in Statistics and CouleurGph in the Spreadsheet) are told apart by the app on show, or by the OS's own
text number. Sentences with numbers are whole sentences with the numbers put in. File names, list names, notes, typed text,
Python source and the User Name are never translated: a file called Table stays Table.
*Checked:* `v200langtest`, and the suites in English unchanged.

**2. Casio's words.** They are read from the OS's own tables in the calculator's flash, at run time. There is no copy in the
repo or in the add-in. OS 02.20 and 02.00 are known. With any other version CG100+ stays in English and System > Language
says "English only: the texts of this OS version are not known".

**3. Every Casio screen.** Section 1. Besides the words this needed: titles too long for a popup get "···" as the OS does it
(from 276 pixels on), two-line questions, the Solver's lines set right against their "=", French's own Fin, Déb and Sem. marks
in Financial, headings that become columns, and the Catalog and the elements sorted by their translated names.

**4. Accents and search.** The accented letters are in every font, in every theme, in Full Screen and with Large Text. HOME's search and the
Settings search find words in the chosen language and in English, typed with or without accents.

**5. What else changes.** On the OS, nothing: the decimal sign, the separators in lists and the number formats stay the same in all six
languages (measured), so they do here.

**6. Where it is kept.** Someone updating CG100+ stays in English until they choose. A new install starts in the calculator's
language, from its first screen (the tour's own text is English until it is translated, see 7). Choosing a language in
CG100+ also sets the OS's, on the OS versions known. *Checked* with the calculator build in the emulator, on
OS 02.20: started on a French OS it is in French; Español and then English chosen in CG100+, and after leaving it Casio's own
HOME and System are in Spanish, and in English.

**7. The list for the translation job.** `cgos/tools/langlist.py` writes `cgos/tools/langlist.txt`: 4,390 texts of CG100+ that
the OS has no words for, with where each is, the pixels it has and its width in English. `--words` turns a translator's table
into the source file. The new suite fails when a job adds a text that is not in the list; running the tool lists it.
**Until that job is done CG100+'s own screens (the Working, Solve a Question, the tour, its settings) are in English.**

**8. Speed.** Instructions per key, 579 keys of `costtest.py`, against main:

| | total | middle key | worst key |
|---|---|---|---|
| English | -0.2% | +0.2% | +1.5% |
| French | +5.2% | +4.4% | +41% |
| Spanish | +5.7% | +4.8% | +32% |
| Italian | +5.8% | +4.9% | +41% |
| Portuguese | +5.9% | +4.6% | +30% |
| Dutch | +5.3% | +4.6% | +40% |

The worst percentages are on the cheapest keys (moving a graph: about 107,000 instructions more). The largest
increase on one key is 620,000 instructions (Portuguese). Choosing a language costs less than opening the list it is in.
These are the PC's instructions; how it feels is for a calculator to say.

`CGOS.g3a` is 2,344,924 bytes, under the 3 MiB limit.

## 3. Which source settled what

* The real OS 02.20 in the emulator settled every point above: words, widths, line breaks, sort order, decimal sign.
* The OS's language tables gave the words and which of several equal texts is meant.
* The OS 02.00 tables were compared for their place and layout only; no screens were compared on 02.00.
* No point needed a manual or a forum. The French fx-1AU GRAPH was not copied from.

## 4. Also fixed

* Financial > Bond with its dates the wrong way round said "Invalid Setting"; the OS says "Wrong argument size relationship."
* Python's empty Variable list: OK and EXE close it and LEFT does nothing, as on the OS.

## 5. Differences from the OS that were there before, in English too

Seen while comparing, not changed here:

* Statistics > Setup: the OS asks "Select Type" on the first visit; CG100+ opens on 1-Variable.
* Graph&Table with no function, next tab: the OS says "No item is selected"; CG100+ opens the View Window.
* Statistics' Tools has a Color row the OS does not have, so CSV is 7, not 6.
* Display Settings opens on a row; the OS opens on the slider itself.
* Memory shows the files of the machine it runs on, and "KBytes Free" where the OS counts bytes.

## 6. Tests

* New suite `cgos/tests/v200langtest.py`, 9797 of 9797. It needs the private references and skips that part without them.
* `tests/run.sh` after the last merge of main: **ALL AT BASELINE**. Main's baselines are unchanged.
* The calculator builds (normal, giac, code map test, hwbig) have no errors. One new compiler warning, a real mistake in how
  an accented letter was read, was fixed.
* Two suites were changed because they checked that only English did anything: `apps1test` and `v110edexceltest`.
* `v1giactest`: one frame is taken after a 30 s wait, and the cursor was in the other half of its blink. The test now looks again
  half a second later; that frame is identical to the reviewed one.

## 7. Other repos

* The emulator: branch `v200lang` of casio-cg50, one commit (`2a3cae7`): steps to dump memory, change it and change flash.
  Not merged.

## 8. For Criftal

Nothing found in the Chemistry, Biology, Physics or Edexcel maths tools. Database's own pages were given the OS's words
(`dbconst.c`, `dbtable.c`); its science is untouched.

## 9. To check on a calculator

1. System > Language > Français: HOME is in French at once, and Casio's own System is in French after leaving CG100+.
2. Back to English the same way; then RESTART: still English in both.
3. On OS 02.00: the same, and nothing odd in Casio's own apps afterwards.
4. A new install on a calculator set to Español: HOME is in Spanish after the tour.
5. Accents are readable on the screen (é, ç, ã, ü, Ú) in Statistics' menus, in Dark and with Large Text.
6. In French, HOME's search with "matrice" and moving a graph keep up with the keys.

More pictures: [Language page and search](../shots/v200lang/system-language.png), [Full Screen](../shots/v200lang/home-fullscreen.png),
[themes](../shots/v200lang/themes-large-text.png), [first start](../shots/v200lang/first-start.png). The startup and power-off
screens have no words and are unchanged.
