# CUDB: your own files in CG100+'s Database app

Version 1 (17 Dec 2026). This is the format that the Casio Unlocked installer (or any other program) writes so
that CG100+ can show people's own files in **Database > My files**. The calculator only reads it. The PC does
all the converting, so each format here is simple to read and safe to check.

The reference writer is `tools/cudb.py` in this repository (Python 3, Pillow; PDFs need `pdftoppm`).
Its output is what CG100+'s tests read.

## Where the files go

Everything is in one folder of the calculator's storage, `\fls0\CUDB\`:

    \fls0\CUDB\INDEX.TXT      the index: what is there, in the order it is listed
    \fls0\CUDB\TRIG.MD        a file named by the index
    \fls0\CUDB\CIRCLE.CUI     ...

A file in the folder that the index does not name is not shown. A name in the index whose file is missing is
shown, and opening it says "File missing".

## The index: INDEX.TXT

Plain text (UTF-8, lines end with LF or CR LF). The first line is exactly

    CUDB 1

(the version). A higher version than the calculator knows shows "These files need a newer CG100+." and nothing else. Every
other line is either empty, a comment starting with `#`, or an entry of three fields separated by a TAB:

    TYPE<TAB>FILE<TAB>TITLE

| field | what | limits |
|---|---|---|
| TYPE | `note`, `sheet`, `table`, `image` or `pdf` | another word: listed, opening it says "Needs a newer CG100+" |
| FILE | the file's name in `\fls0\CUDB\` | 1-8 characters A-Z 0-9 _ then a dot and the extension of its type (below); upper case |
| TITLE | what the list shows and the search looks in | 1-40 characters; UTF-8 (see "Text" below) |

At most 200 entries are read; lines after that are ignored. The whole index is at most 32 KB. A line that does not
have three fields, or whose FILE breaks the rule above, is skipped (the others still show). The order of the lines is
the order of the list. Deleting an entry on the calculator rewrites INDEX.TXT without its line (comments and other
lines are kept as they were) and deletes its file.

| TYPE | extension | what it is | the viewer |
|---|---|---|---|
| `note` | `.TXT` or `.MD` | text, with a little Markdown | scrolls up and down |
| `sheet` | `.MD` | a formula sheet: Markdown with maths | as a note, maths drawn as Calculate draws it |
| `table` | `.CSV` | a table, first row the headings | headings stay at the top; scrolls both ways; a column can go to a List |
| `image` | `.CUI` | a picture, one page | fits the screen; + and - zoom, the arrows move |
| `pdf` | `.CUI` | a document, one picture per page | fits the width; scrolls; the next page follows the last line |

## Text (notes, sheets, tables, titles)

UTF-8. Characters the calculator's fonts have are drawn: ASCII 32-126, and these as themselves: ° × ÷ π θ
² ³ ≤ ≥ ≠. Latin letters with accents (U+00C0-U+00FF: é, à, ö, ç ...) are drawn as the plain letter. Anything
else is drawn as `?`. A TAB is four spaces.
A byte sequence that is not valid UTF-8 is drawn as `?` per byte. A UTF-8 byte-order mark at the start is skipped.

## note: text with a little Markdown

At most 64 KB (a bigger file shows its first 64 KB, then a line "(cut: over 64 KB)"). Per line:

| line starts with | drawn as |
|---|---|
| `# ` | a heading: bold, blue |
| `## `, `### ` | a smaller heading: bold |
| `- `, `* `, `+ ` | a list item: a bullet, the text indented |
| `1. ` (any number) | a numbered item, number kept |
| `> ` | a quote: indented, grey bar on the left |
| `---` (only that) | a line across |
| (empty) | a gap |
| anything else | text |

Inside a line, `**bold**` is bold. Long lines wrap at spaces (a word wider than the screen is cut where it
must). Nothing else is Markdown (no links, tables or images): it is drawn as typed.

## sheet: a formula sheet

A note (same rules, same limit) where maths is written between dollar signs:

    ## Circles
    Area: $A=pi*r^2$
    $$C=2*pi*r$$

`$...$` inside a line is drawn in 2D, in the line. A line that is only `$$...$$` is drawn on its own,
centred. `\$` is a dollar sign. Maths that is longer than 200 characters, or that the calculator cannot read,
is drawn as the text typed.

The maths is CG100+'s line form (what Calculate's `m2_to_ascii` writes):

| type | drawn as |
|---|---|
| `a/b`, `(a+1)/(b-2)` | a fraction; brackets round a whole top or bottom are dropped |
| `x^2`, `e^(2x)` | a power; brackets round a whole exponent are dropped |
| `sqrt(x)`, `root(3,x)` | √x, ³√x |
| `abs(x)` | \|x\| |
| `sin(x)` `cos` `tan` `asin` `acos` `atan` `ln` `log` | as Calculate |
| `log(2,x)` | log₂x |
| `int(f,a,b)` | ∫ from a to b of f dx |
| `sum(f,k,a,b)` | Σ for k = a to b of f |
| `*` | × between two numbers (`2*3`), else nothing (`2*pi*r` is 2πr) |  `<=` `>=` `<>` | ≤ ≥ ≠ |
| `pi` `theta` | π θ |

Letters, digits, `+ - = , . ( ) ! < >` are themselves.

## table: CSV

At most 256 KB, 26 columns and 999 rows after the headings (more: the first ones are shown and the title says
"(cut)"). The first row is the headings. Fields are separated by commas; if the first line has no comma but has
a semicolon, by semicolons. A field can be in double quotes (then it may hold commas, and `""` is one quote; a
quoted field cannot run over a line end in version 1). A row with fewer fields than the headings has empty cells;
extra fields are ignored. A cell shows at most 14 characters.

TOOLS > Send to List copies the column the cursor is in to a List of Statistics (List 1-26, current file):
cells that are numbers (`12`, `-3.5`, `1.2e-3`) go in, in order; an empty cell or one with text stops it
with "Not a number in row R" and nothing is changed.

## image and pdf: .CUI pictures

Every number is big-endian.

    offset  size  what
    0       4     "CUIM"
    4       1     version: 1
    5       1     0
    6       2     N: the number of pages, 1-999 (an image has 1)
    8       4N    the offset of each page from the start of the file

    a page, at its offset:
    0       2     width, 1-2048
    2       2     height, 1-4096
    4       4     L: the bytes of row data
    8       4H    the offset of each row in the row data (H = height), from the start of the row data
    8+4H    L     the row data

Each row is packets of pixels, colours as RGB565 (two bytes):

- a byte `h` below 128 is followed by `h + 1` pixels (1-128 different colours);
- a byte `h` of 128 or more is followed by one pixel that is repeated `h - 127` times (1-128).

A row ends when it has `width` pixels. A row that is short is filled with white; extra bytes are ignored. L is at
most 1 MB (the calculator reads one page into memory). The whole file is at most 16 MB. A file that breaks any
of this shows "File damaged" (with what is wrong, e.g. "page 3: row 120 outside the data").

What the PC should make (tools/cudb.py does this):
- **image**: the picture scaled to fit 384 x 216 (the screen) at 1x, or up to 3x that (1152 x 648) when it has fine
  detail; the calculator fits it to the screen and + zooms to 1:1 and further.
- **pdf**: each page rendered 384 pixels wide (A4: 384 x 543) or 768 wide for small print; the calculator fits the
  width. A page that does not fit 1 MB is rendered smaller.

## Limits, in one place

| | limit |
|---|---|
| entries in the index | 200 |
| INDEX.TXT | 32 KB |
| title | 40 characters |
| file name | 8 + 3 characters, A-Z 0-9 _ |
| note / sheet | 64 KB shown |
| one maths part of a sheet | 200 characters |
| table | 256 KB, 26 columns, 999 rows, 14 characters shown per cell |
| picture | 2048 x 4096 per page, 999 pages, 1 MB of row data per page, 16 MB a file |

## Versions

- 1 (17 Dec 2026, CG100+ 1.0.0): the first.

A later version may add types or fields; CG100+ 1.0.0 lists entries of types it does not know and says "Needs a
newer CG100+" when they are opened, so an index can mix them.
