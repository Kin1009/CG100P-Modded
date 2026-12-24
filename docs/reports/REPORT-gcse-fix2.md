# GCSE Maths: what the November 2022 papers lost, December 2026 (branch gcse-fix2)

Four papers were sat blind on gcse-main 37a15e46: AQA 2H 61/80, 3H 63/80, Edexcel 2H 62/80, 3H 57/80. This branch mends what gave a wrong or
misleading answer, and the gaps in number, algebra and statistics. The geometry gaps (compound shapes, vectors in a and b, a cube from a face,
polygon words) are on branch gcse-geo. The papers have not been sat again on this build.

## Wrong or misleading

| Form | Was | Now |
|---|---|---|
| Functions | fg(x) read as f times g | fg(x), gf(x) and (fg)^-1(x) are composites |
| Bounds | "suitable accuracy" with no unit; sin, cos, tan refused | a unit on each value and on the answer, with the conversion as a line; units that do not fit are refused; with none typed it says the units are those typed; sin, cos and tan of a rounded angle |
| Journey, Two Bearings | took both bearings one after the other | asks where the 2nd line starts: at B, or at A too |
| Similar Shapes | "B:C" for data typed as A and B | the letters of the columns filled in |
| Solids, circles, areas | 3a gave an answer for a=1 and "put in 1 and compare" | the answer in the letter; two different letters are refused |
| Averages and Range | past 10 values went into other fields | 26 rows, then "The table is full" |
| Box Plot | five numbers joined in one cell | EXE and DOWN go to the row below |
| How many years, growth | 1.13 read as 1.13 % in silence | a rate between 0.5 and 2 that is not whole: asks, a percentage or the multiplier |
| Drawn cards | y=x"u3p" and the like | drawn as maths; an overlap on a page mended |
| Percentage of Amount | not clear which is the part | "after of" and "is .. % of" on the rows |
| Relative Frequency | no ratio | happened : did not, simplified, also for the later trials only |
| Expand, Powers | 81x^20y^24 in the headline, y turned into Y in the working | raised powers, the letter as typed |
| Rounded to | "truncated" led to s.f. | "first digits" and "d.p. cut off"; asks which when it is not chosen |

## Gaps

Combine Two Ratios without a shared letter (one total a multiple of the other); how many packs are needed, rounded up; the Product Rule says to add
the cases; cube and square roots that round to a value; a gradient from "x changes, y changes"; an nth term from two added sequences; a
reflection in Move a Graph; Speed-Time Graph for GCSE without displacement or force; the sitters' search words, GCSE rows first.

## Size

CGOS.g3a: 3,651,244 bytes, 7,632 more than 37a15e46's 3,643,612 (at most 8,192 were allowed). Both are past the 3,584,000 bytes
allowed (docs/DEVELOPING.md), and this branch does not link with the ROM_K 3472 in CMakeLists.txt: the size was measured with ROM_K 3700, a change
that is not committed. The room has to come from elsewhere (branch size3). In sci_gcse.c isnan and fabs are now written out instead of called (3.4 KB less).

## Tests

- scitest 10257 of 10257: the new cases have the papers' numbers and others. gcsestattest 56 of 56 (keys in Box Plot, 26 values, the speed-time
  graph; 44 of 56 on 37a15e46), gcsealgtest 54, gcseboardtest 238, latetest 1073, solveidtest 132, all passed.
- New: gcsecardtest opens every GCSE card, its Notes and pages: no raw code, no ^, no texts over each other. 116 of 116; 108 on 37a15e46.
- 22 more suites that touch the search, the Solve forms or the texts: none worse than main. v110searchtest is 2 short, as main is on this PC.
- Boards 0 and 1 against 37a15e46: all 261 science forms (opening, menu row, a few keys), 1072 worked cases on one board or the other, 316 searches
  on both: the same picture and texts, byte for byte, in all 3270.
- The full list of suites was not run. Nothing was put on a calculator.

## Left

- "speed time" alone still finds Speed-Time Graph below five other rows ("speed time graph" has it third).
