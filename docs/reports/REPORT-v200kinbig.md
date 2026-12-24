# REPORT v200kinbig: long whole numbers, and a picture for each question type (CG100+ 2.0.0)

Both ideas, and the first version of both, are **Kin1009's** (cg100-plus pull request #149). They were put on today's main by hand, in
our style, and everything the pull request says was checked again.

## In short

- **Unlimited Integers works with whole numbers up to 2700 digits** (it was about 1000), now also in GCD, LCM, nPr, nCr, Rmdr and MOD. Ans keeps every
  digit. "2568 digits" stands under a long answer, the page keys go through it, AC stops a long calculation, and what doesn't fit says so.
- **Every question type has a picture in Question's list**, 136 now, and a plain one waits for types still to come. Five rows stay on the
  screen and "type its words" stays on top.
- An ordinary calculation got a little quicker, not slower. Moving through Question's list still takes 2 to 3 ms (emulator).
- It costs **21 KB** of CGOS.g3a: 9 KB the numbers, 12 KB the pictures. Packing some text that was not packed gave 4.5 KB back.
- **None of it was run on a real calculator**, only in the simulator and in the emulator with Casio's OS 02.20. Nothing was flashed,
  copied to a calculator, pushed or published.

## To decide: small or large pictures

![five rows and three](../shots/v200kinbig/question-sizes.png)

Five rows with small pictures are in. Right: Kin1009's own screen, three rows with large ones. With 136 types (AQA lists 119 of them, Edexcel 135), five rows are 27 pages and
three are 45, and the large ones leave no room for the search line. Going to large pictures means drawing the Further types at that size too.

## 1. Whole numbers

![before and after](../shots/v200kinbig/numbers.png)

*Was:* about 1000 digits, and past them it wrote beyond the end of its memory (500! ends the simulator: "buffer overflow detected"); GCD, LCM,
nPr, nCr of long numbers were Math ERROR; Ans lost its digits; no way to stop a long one. On the way we found, with the setting off too: LCM past 2^63 came out negative,
Int(10^50) was -9.2x10^18, Frac(10^50) was 10^50, n! and nCr errors didn't use Casio's words, and the highlight on a long answer was
painted over the status bar.

*Now:* `src/bigint.c` does the whole line with exact fractions of whole numbers; what is not whole numbers goes to the usual evaluator. Added to
Kin1009's version: AC, no 64-bit divisions in the inner loops (this processor has none: 8000C4000 takes 1.3 s, not 3.0), work memory only
while it runs, an Ans past 10^100 says so in ln or sin, a line of more than 255 characters is read whole or refused, only the rows
on the screen are drawn.

*Checked:*

- against Python's whole numbers: over 60,000 random lines, none wrong; `tests/v200kinbigtest.py` does 6000 each time, and the limits, AC, the
  history after a start, every page of 1000! and the screens (7247 checks)
- against Casio's OS in the emulator, key by key: 37 lines of GCD, LCM, Int, Frac, n!, nPr, nCr at and past Casio's limits, the same answers
  and words
- `costtest.py`: none of 74 keys slower; EXE on an ordinary sum is 2,500 to 6,500 instructions cheaper
- emulator, setting on: 12+34 9 ms, 1000! 0.18 s, 2^8960 0.11 s, GCD(1000!, 3^5000) 2.6 s, AC in the middle of that one ends it

## 2. Question's pictures

![before and after](../shots/v200kinbig/question.png)

*Was:* words only.

*Now:* a picture of 34 x 22 in front of each name. Kin1009 drew 56 types at 84 x 48; their idea, colours and line style are kept, and
drawn again with fewer things in each so that they are clear at this size. The Further Maths types and the newest A-level ones are new.
[All of them](../shots/v200kinbig/pictures.png), on a row and on the lit row. Edexcel's types have theirs too. After a
merge that adds types, `tools/mkqpics.py` is run again; until then they have the plain one.

A name that no longer fits is not cut: a Further type's goes on without "Further: ", four others show the title of their form ("Largest or
Smallest"; a few more in the other languages). No two are the same, in any of the six languages. The search still finds them by all their words.

Speed: a row's picture is drawn only when the row is, and a list that scrolls moves the others. In themes the colours first cost too much
for v200holdtest's limit. The limit stayed: the pictures' colours are now chosen so that a theme can keep them all at hand, and the theme's
search for lit rows skips rows that can't be one, which helps every themed screen.

| emulator, ms | before | now |
|---|---|---|
| open the list | 34 | 53 |
| DOWN | 1 | 2 |
| DOWN, the list scrolls | 3 | 3 |
| a page down | 2 | 2 |

*Checked:* `tests/v200qpicstest.py`: each type has its own picture, every row lit and not, pixel for pixel, the names in six languages with both
exam boards, the search. [All 29 themes](../shots/v200kinbig/question-themes.png) were looked at.

Eight search tests now look for these rows' words 29 pixels further right; four of them read a shortened name back to its whole one, so they are as strict as before.

## What it costs

| | CGOS.g3a |
|---|---|
| whole numbers | 8.6 KB |
| pictures: the drawings | 11.4 KB |
| pictures: code | 0.7 KB |
| the statistics sentences, now packed like the add-in's other text | -4.5 KB |

The add-in is 964 bytes under what the loader copies to RAM. Without the last line of the table it was 3.6 KB over: 9 KB of the statistics
sentences had been left unpacked by chance, next to the start code that has to be.

While the list is open the pictures take 51 KB of memory, given back when it closes.

## Not taken from the pull request

The password, eActivity, Python 1.29, their System pages and HOME order, their lower test baselines, and whatever reads Casio's exam record.
Roots, mixed fractions and long values in the memories A to Z with long numbers: left out to stay small.

## Left

- The new texts (the digit count, three reasons and the setting's help) are in English in every language; they are in `tools/langlist.txt` for translation.
- For a real calculator: lines "v200kinbig" in the device list.
- For Criftal: with the Edexcel board the list leaves out AQA's Large Data Set, but opening it again on the type used last still counts that row
  (`catalog_solve_pick`, `sel = last`): from Further: Complex Numbers on it lights the row after, and for the last type none. Not changed here.
- No other repository was touched.
