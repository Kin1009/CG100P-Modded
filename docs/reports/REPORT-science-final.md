# Chemistry, Biology and Physics: what was built, how it was checked, what it can't do

AQA A-level Chemistry (7405), Biology (7402) and Physics (7408). The GCSE papers (8462, 8461, 8463) are covered only where the calculation is the same.
A summary of the reports and the checkers' files, at main 22fe3326 (PR 169); no science form's calculation changed after it that day. Nothing was changed for it.

The forms do **calculations only**. All marks below are marks for calculation parts, not for whole papers. Most of a Biology paper is written answers.

## The forms

| Subject | Topics | Forms | Also |
|---|---|---|---|
| Chemistry | 8 | 61 | 3 data tables (infrared, proton and carbon-13 NMR) |
| Biology | 10 | 73 | 2 of them are Chemistry's own (Rf, percentage uncertainty) |
| Physics | 17, five of them the options | 124 | |

Counted in the code. A form asks for what the question gives; what is left empty is worked out, with units and working.

## Real question parts

| Papers | Subject | Parts | Marks | Right | In full | Blind? |
|---|---|---|---|---|---|---|
| June 2019, 2020, 2022 | Chemistry | 67 | 236 | every answer | all | **no**: the forms were built with these papers open |
| | Biology | 51 | 87 | every answer | all | **no**, the same |
| | Physics | 126 | 274 | every number | 98 parts; 28 more need a last step by the student | **no**, the same |
| June 2021, 2023, 2024 | Chemistry | 86 | 254 | 199 | 59 | yes, but the menus were looked through first |
| | Biology | 54 | 102 | 66 | 30 | yes; 7 marks rest on plays repeated with the mark scheme open |
| | Physics | 205 | 450 | 235 | 90 | yes |
| June 2017, 2018 | Chemistry | 68 | 183 | 131 | 46 | yes |
| | Biology | 33 | 65 | 43 | 19 | yes |
| June 2018 | Physics | 90 | 191 | **121** | 48 | yes |
| June 2017 | Physics | 89 | 166 | **112** | 55 | yes |
| **Blind, together** | Chemistry | 154 | 437 | **330** | 105 | |
| | Biology | 87 | 167 | **109** | 49 | |
| | Physics | 384 | 807 | **468** | 193 | |

- That is 869 parts: 244 used while building, 625 blind.
- The parts used while building were chosen because they fit a form. "Every answer" there says nothing about a new paper.
- The blind checks were done by a checker who had not built the forms. The marks are our own, by the board's mark schemes. No teacher or examiner has looked.
- The marks are strict. If a plain step of the student's own counts (one subtraction, say), June 2018 Physics is 129 and June 2017 148; for June 2017 and 2018 Chemistry is
  136 and Biology 49.
- **Physics did not get better from one check to the next in a way these numbers can show**: 52 %, 63 % and 67 % come from different papers and different builds.

After the mends the same parts were marked again. These numbers are **not blind** and are no forecast:

| Papers | Chemistry | Biology | Physics |
|---|---|---|---|
| June 2021, 2023, 2024 | 249 of 254 | 102 of 102 | 413 of 450; 50 of the new marks rest on a graph or drawing reading that was not made from the figure |
| June 2017, 2018 | 151 of 183 | 51 of 65 | June 2018: 140 of 191. June 2017: never marked again |

## GCSE

**No GCSE science paper was ever played.** The reports list the calculations that GCSE shares with A-level (moles, titration, gas volumes, magnification, Ohm's law,
half-life and so on), and the forms do those. No file has a mark or a count of parts for 8462, 8461 or 8463.

## Wrong answers found and mended

"Wrong" means that the screen gave a wrong or misleading answer and no warning.

| Found by | What was wrong | Mended in |
|---|---|---|
| Chemistry, June 2021 to 2024 | 15 wrong or silly screens listed: a typed order that was ignored, equation numbers taken as 1 and 1, percentages that don't make 100, a wrong sign, wrong units | PR 146 |
| Biology, June 2021 to 2024 | 8 parts, 10 marks: growth per day read as per hour, 0.74 taken as 0.74 %, a genotype that doesn't live | PR 147 |
| Physics, June 2021 to 2024 | 9 parts, 13 marks: internal resistance left out, two wires taken as one, friction that speeds a wheel up | PR 156 |
| Chemistry and Biology, June 2017 and 2018 | 9 parts, 19 marks: the wrong box beside the right one, two titrations, one gene that hides another | PR 153 |
| Physics, June 2018 | 2 parts, 3 marks: an average force where a tangent was wanted, ions with two charges | PR 156 |
| Physics, June 2017 | 5 parts, 7 marks: a negative ion refused, "in equilibrium" from moments alone, an LED without the cell's resistance, days rounded, an op-amp with one supply | PR 158 |
| A hunt over all three, about 6,650 cases | 7 faults, among them the power that arrives through a line, the pull down a slope and the sign of a potential; and headlines rounded too far | PR 162 and 164 |
| Correcting a table | Deleting one value could lose the next, in every form with a table | PR 160 |

- PR 164 also has a sweep: each of 2,332 typed numbers in the test cases was changed, to see that the answer changes or that the value rightly doesn't count.
- June 2018 Physics P1 01.1 is mended only in part. The form now says that its answer is an average and sends the student to the tangent, which has to be drawn.

## What still can't be done

### What the last blind papers lost

June 2017 and 2018, all three subjects: 198 marks lost of 605. Each mark is counted once, at the time of the check.

| Cause | Chemistry | Biology | Physics | Marks | Now |
|---|---|---|---|---|---|
| No form for it, or the form stops short | 6 | 2 | 47 | **55** | Some have a form or a row now: moment of inertia, gain and bandwidth, coil turns, mole fractions from a ratio, one every so many seconds |
| A plain step of the student's own between or after forms: a subtraction, a sum, a unit | 0 | 9 | 36 | **45** | The same, by design: the form does not know the next step |
| Wrong answer | 13 | 6 | 10 | **29** | Mended, but for the tangent above |
| The equation or a formula is not printed, the student must know it | 24 | 0 | 0 | **24** | The same. The form asks for the numbers and no longer takes 1 to 1 without saying so |
| Misread, typed wrong or rounded | 7 | 4 | 6 | **17** | Seven are the checker's own slips or readings; more units now |
| The form was not found | 2 | 0 | 14 | **16** | The search was mended after June 2018 |
| Lines of working or a conclusion in words missing | 0 | 1 | 11 | **12** | The same for words |
| **Together** | **52** | **22** | **124** | **198** | |

There is no such list for today's main: nobody has marked these papers again by cause.

### What stays with the student, whatever is mended

The order is by the marks in the files; from 3 on there is no number.

1. **Reading a graph or a figure, and drawing.** In Physics June 2021 to 2024, 50 of the marks won after the mends, in 23 parts, rest on such a reading.
2. **The equation of a reaction that isn't printed**: 24 marks in Chemistry June 2017 and 2018, 3 of the 5 left in June 2021 to 2024.
3. "Explain", "deduce", "discuss", and answers about the question's own organisms. The forms give the number, a test and a general sentence.
4. Questions that join two topics: two forms, with the first answer typed again.
5. Questions in letters or ratios only, as in multiple choice: the student has to choose numbers.

### Known gaps, by subject

| Subject | Not done |
|---|---|
| Chemistry | Two joined gas vessels; a formula from a name; a compound with more than C, H and O by combustion; two states of one element in one formula (NH4NO3) |
| Biology | Linked genes and crossing over; one gene that hides another is only in some crosses; Spearman's rank above 15 pairs; a rate per area of many small cubes; more than 15 rows in a form |
| Physics | A third cell in a row of mixed cells; water heated by its own fall; a spring three times as stiff; the sign of a recoil; closed pipes; an elastic collision with both final speeds unknown; two refractions in a prism |

## What was never checked

- **Nothing has run on a real calculator**, and speed was not measured.
- Physics June 2017 has no score after its mends, and the rounding rule and the hunt's mends came after every blind check. No blind paper has been sat since.
- June 2017 to June 2024 are used up for a fair test, as far as they were on hand.
- That the working earns the method marks is our own reading.
- Other exam boards' papers were not tried.
- The hunt did not cover the pictures under Tools > Graph, and did not check the infrared and NMR tables against a data booklet.

## Where the files disagree

- The Chemistry report says 60 forms. The code and the hunt have 61.
- The Physics report has Physics at 126 parts for June 2019 to 2022 with 188 and 86 marks, 274 together, but says that not all of the 86 are won by the form and that
  nobody counted how many.
- The paper called June 2020 was sat in November 2020: the files use the name it was found under.
- The Chemistry report says that June 2018 was not on the PC. That was so in the second round; the third used it.
