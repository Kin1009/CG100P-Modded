# Edexcel fixes 2: what 9MA0/01 October 2021 lost

Branch `edx-fix2` from c56d7613. The paper was sat blind before (69 of 100); **this replay is not blind**: the paper, its
scheme and the lost marks were open while the tools were mended. Marked strictly by the scheme's words.

| Part | Before | After | Keys (after HOME CATALOG) | Why |
|---|---|---|---|---|
| 3(a) | 1/3 | 3/3 | Sequence u(n+1), Equation: U1+2U2+U3=0 | each term, put in, multiplied by the bottom, 3k²-58k+240=0 |
| 3(c) | 0/1 | 1/1 | same screen | the letter is A whole number: k=6, then u₃=10 |
| 4(a) | 2/4 | 4/4 | as sat | the line (2x)(2x²-4x+5)+(4x-4)=0 |
| 5(b) | 2/3 | 3/3 | as sat | first whole x=16, Year 17 when the start is Year 1; no hours. Geometric Series: n=17 with its logs |
| 6(a) | 0/2 | 2/2 | Vectors A, B, C, D, Given: Vectors AB and BC | AC=-2i-3j-k |
| 6(b) | 2/3 | 3/3 | same screen | cos ABC=9/10 by the cosine rule |
| 8(c) | 0/3 | 3/3 | the form of 8(a), rows 2nd model A= and k= (1.4K) | x=12.5. The words of (c) find the form since the join with edx-fix3 |
| 9(a) | 1/4 | 4/4 | as sat | A=0, B=1, C=2 for the factors as typed |
| 10(a) | 2/4 | 4/4 | as sat | both brackets factorised, sin x+cos x cancelled |
| 10(b) | 0/4 | 3/4 | as sat | tan 2x=3sin 2x from part (a) first. The last A1 is not counted: the question's range is open and the form's is closed, so 0° and 180° are listed too; a student who leaves them out has it |
| 12(b) | 1/3 | 3/3 | the form of 12(a) | greatest 30 at x=90; 0 at 90+30√10=184.868 |
| 13 | 1/3 | 3/3 | as sat | (x-3)²+y²=4, shown for every t |
| 14 | 3/4 | 4/4 | as sat | cancelled to 1/(2√x) |
| 15(i) | 0/2 | 2/2 | Proof, Letter to: 4 | each case, both sides, true or false |
| 15(ii) | 1/4 | 4/4 | Proof, Is: odd, Do: Given it, letter even | assume m odd, even, contradiction |

69 before, **99 of 100 on this replay**. That is a replay of known faults by the one who mended them, not a
forecast: a student must still find the row, and 8(c) and 12(b) count only because the form is already open from the part
before. 12(b) also lists the negative root, which the student discards. The parts that had full marks were replayed with their old keys on the sat build and on this one: the same last frame,
but for 9(b) and 12(a), where the same answers sit further down the Working.

## The faults

- **Angle between two vectors.** vangle() says "If a=AB, b=BC: angle ABC=..." and shows cos and angle; the form Angle
  Between Vectors has the two rows too. Vectors A, B, C, D (Edexcel) asks first what is given: points, AB and BC, or AB and
  AC; its rows are named Point A or Vector AB, and it gives every angle of the triangle with its cosine exact.
- **Years.** Exponential Model from a start and a % change counts whole x: the values each side, the first whole x, the Year.
  Other models say "if x is in hours". Every tool that writes hours was looked at: the two others say "t in hours" as a condition.
- **Geometric Series.** Logs in the Working, the first whole n, and no nth term or sum for an n that is not whole.
- **Partial fractions.** The factors as typed, the identity, x = each root, coefficients for the rest; a constant that is 0 is
  named. Each constant is checked by the root or the coefficient; when one does not agree the old lines are used.
- **Proof.** A contradiction's own words. New for Edexcel: Given it, the letter even, odd or a multiple (up to 12 cases; a
  real counter example is given as False), and Letter from, to (up to 25 cases).
- **Recurrence.** Empty gives the terms, in the letter too. Equation: any condition in U1 to U5. A whole number. u₂ and u₃.
- **Stationary Points, Recurrence**: the line that multiplies out, when there is one bottom.
- **Show That, Trig Equation** (Edexcel): top and bottom brought to one degree in sin and cos, factorised, cancelled. In an
  equation it is not used when the cancelled bracket would let in a root (0/0): that case has a test.
- **Quotient rule** (Edexcel): a bracket in √x cancelled. **pcart** (Edexcel): a circle from fractions in t, checked as an
  identity; an ellipse is not called one. **Exponential Model** (Edexcel): two models equal. **Find the Constants**: a
  quadratic's greatest or least value and where it is 0.

## AQA's screens that change

1. vangle(): the note under the answer and four lines of Working.
2. Angle Between Vectors (Lines & Planes): three rows under the answer.
3. Exponential Model, start and % change: whole x and Year in place of hours; other models: "If hours: ..." in place of
   "In hours: ...".
4. Geometric Series, n found and not whole: "First past ...: n=", its Working, and no nth term or sum for that n.
5. Partial Fractions, only when a typed factor is the other way round (2-3x) or a constant is 0: the typed form and its lines.
6. The binomial Working writes "Take out -1: 2x-1 = -(1-2x)" where it said "Take out the factor" and wrote the same fraction.
7. Proof, Prove by contradiction: its words ("It depends on m" for "Not true").

Casio's own screens with + off: lettertest's vanilla controls are the same.

## Size, memory, tests

CGOS.g3a 3,270,008 bytes (c56d7613 built here: 3,245,476; limit 3,584,000). Fixed memory (.bss, .data, .gint_bss with the unpacked
parts): 1,005,248 bytes, 5,136 more than c56d7613 (limit 8 KB). Speed was not measured: costtest reads 0 on this PC.

`edxfix2test`: 165 checks, this paper's numbers and at least two other cases by hand for most fixes. On c56d7613 built here 31 of the 165 pass;
every case fails at least one check there but four, which are guards that nothing is claimed (an ellipse, a false identity,
a 0/0 root, a quotient that does not cancel).

74 suites near the changes: NO SUITE WORSE THAN MAIN. nov3fix1test and v101darktest are short of the baseline on this PC, as
main is. The full run was not done: it is the lead's.

Tests changed because the screens did: edxmechtest, wronganstest (one key more: Vectors' new first row), edxalgebratest
(Recurrence's new last row, Exponential Model's two), v110edexceltest (the same two), v101indextest (2-3x as typed). Frames recorded again: homes2test's three angle frames, uxtest's
typed-vct-variable, v101indextest's Jun24 Q9c, and lettertest's vangle, partial fractions with a binomial, Vectors, Recurrence and
model from a % change.

## Search words (added at the join with edx-fix3)

| Words | Row |
|---|---|
| the same number, number was the same, two populations, when are they equal | Exponential Model |
| first year when, first year above | Geometric Series beside Exponential Model |
| hits the ground, lands, greatest height, maximum height with a formula | Model: Find Its Constants |
| angle ABC, AB and BC, find AC | Vectors A, B, C, D (Edexcel) |
| by exhaustion, n up to, given that is odd, prove even | Proof, Counter Example |
| show that the curve is a circle, circle from t | pcart |

## Left

- 10(b): the Trig Equation form has no open range, so the ends are listed.
- A height typed as its formula, not found from points, still has no form that gives greatest and ground together.
- Given P show Q takes one letter, and odd, even or a multiple up to 12 cases.
- The multiply-out line needs one bottom; a sum of two different fractions goes straight to the polynomial.

Pictures, Light and OLED: docs/shots/edx-fix2/.
