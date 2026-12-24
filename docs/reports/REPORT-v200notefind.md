# REPORT v200notefind: words looked for inside your own files, part of CG100+ 2.0.0

Branch v200notefind. The installer's half is on a branch of the same name in its own repository, with its own report. Nothing was
flashed, copied to a calculator, pushed or published. Everything was run in the PC simulator or in the emulator of the calculator's
processor. **None of it was run on a real calculator.**

![before and now](../shots/v200notefind/before-after.png)

## 1. The short version

| | before | now |
|---|---|---|
| My files' search | titles only | titles first, then notes, formula sheets and tables with the words in them, each with the line they stand in |
| Finding out that there is one | TOOLS, or by accident | "Type a word to search" on the title's line |
| Several words | had to be in the title as typed | all of them, in any order. Capitals, accents and apostrophes don't matter |
| A file opened from there | at the top | at the word, which is marked. OK: the next one, "2 of 7" |
| Any open note, sheet or table | no search | TOOLS > Find, Find Next, Find Previous; "Not found" |
| HOME's search | titles of files | the same, and "Search my files for ..." as the very last row |
| The installer's Add files | a list to scroll | a search box, when there are more files than fit; also for the files already on the calculator |

PDFs and pictures are found by their title only. The list says so under what it found, and TOOLS in an open one does too.

![on the calculator](../shots/v200notefind/calculator.png)

## 2. How it looks things up, and why

| way | for | against |
|---|---|---|
| An index saved on the storage | quickest to ask | wrong as soon as a file is edited or dragged in from a computer; has to be written, which is slow and wears the storage |
| All texts read into memory when a search opens | quick after the first time | 250 files of up to 64 KB don't fit in the memory; the first key on HOME would stand still for seconds |
| **Files read one after another, only when a search is run (chosen)** | always right, one fixed buffer of about 20 KB, nothing written, no key on HOME waits for it | a search of very many files takes seconds: it shows what it has so far, and AC stops it |

HOME gets a row and not the results because results would mean reading files at every letter. The list, the open file and the titles
use the same code to compare words, so what the list finds the open file marks.

## 3. Each item

| item | what was wrong | what changed | checked by |
|---|---|---|---|
| Search inside files | "No title has this" for a word that is in a note | cudb_parse.c: words without capitals and accents, theta and x² as typed; cudb.c: the list with a second line | v200notefindtest; damaged files (section 4) |
| The search's own text field | typing C, H, A, I, N gave "HAINC": the cursor stood before the letter that opened it. A bug from before this job | the cursor is after it; [.] types a space, and the box says so | v200notefindtest, v1dbtest |
| Find in an open file | there was none | cudb.c: marks in notes, formulas and table cells; a long table cell shows the part with the word | v200notefindtest |
| Table's TOOLS | | Send to List stays the first row, so keys people know still work | v200notefindtest, v110filestest |
| HOME | | the row only with the + on, two characters or more, and a file that has text | v200notefindtest, v110searchtest |
| 250 files | in the emulator only 248 were listed: the OS counts "." and ".." as entries | room for 256 entries | emulator: the word in the 250th file is found |
| While it is still looking | (first version of this job) "No file has this." stood there during the search and behind AC's "Break" | nothing is said until all are looked through | v200notefindtest |

## 4. Tried on purpose

- **250 files of 4 KB** in the emulator: 4.4 s. AC stops it in under 0.1 s. A full storage (about 230 files of 60 KB) takes about half a minute by
  the same measure, worked out from the time per read, not waited for. The emulator doesn't know how fast the real storage is.
- **HOME's keys**: instructions per letter within 1.1% of the build before, most of them slightly fewer, with 14 files and with 250.
- **A file taken away** during the search or before OK: left out, or "File missing". Locked, empty, binary, 40,000 letters in one line, text in
  two-byte letters, broken quotes in a table: none stops a search.
- **Little memory**: every request for memory refused in turn, 553 runs. Nothing of the search crashes; it says "Not enough memory" and
  keeps the titles it found. Two older places do crash (section 6).
- **Damaged files**: 40,000, half of them notes and tables, 16,000 of them in the memory-checked simulator: no fault, and the list and
  the open file agree on every note and sheet.
- **Themes** (OLED, Amber, Femboy Dark), Full Screen, Large Text: looked at. + off: no new row.

![themes](../shots/v200notefind/themes.png)

## 5. Size

| | before | now |
|---|---|---|
| core, CGOS.g3a | 1,901,696 | 1,907,876 (189,276 left under 2 MiB) |
| the parts | | the same but for a few bytes of packing (CGMATHS 208 fewer, the others 40 more at most) |

## 6. What is missing or was seen

- **The new texts are English in every language** for now: "Type a word to search", "Search my files for ...", "Find" and a dozen more.
  They are in tools/langlist.txt for the job that translates.
- A file is searched as far as it is shown: 64 KB of a note.
- Older than this job, not touched: with no memory left at all, opening HOME's search crashes (its tables are not checked, catalog.c), and so
  does drawing a formula (m2_new in math2d.c doesn't look whether it got memory). Neither was reached with ordinary use.
- A formula between double dollar signs in the middle of a line shows the outer signs. Older too.

## 7. Tests

New: v200notefindtest (48 checks, a quick one). v1dbtest, v101filestest, v1insttest and v101insttest have new frames for the list's new
line, a found file's second line and Find in a table's TOOLS; each changed frame was looked at. How it works for people who write files:
docs/cudb.md, "Looking for words".

## 8. Other repositories, notes

- The installer: branch v200notefind on top of v200inst. Not pushed.
- No inbox notes came in.

## 9. For Criftal

Nothing was changed in Criftal's parts, and nothing was seen there.
