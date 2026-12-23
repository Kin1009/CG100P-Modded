# edx-mech: Edexcel mechanics and vectors

Edexcel's forms for eight types of Solve a Question, worked with the CAS so that a letter stays a letter
(`cgos/src/x_mech.c`; the forms are `eforms[]` in `x_eqx.c`). Only with Exam Board: Edexcel. AQA keeps its own
forms and answers: 32 screens and workings compared with letter-guard's simulator, all the same.

## What changed

| Type | Now |
|---|---|
| Forces on a Slope | angle as degrees, sin, cos or tan; m, mu, P, g as letters; pushes up, down, horizontal or at an angle; Motion must be chosen (nothing assumed); "does it slide?"; which way friction acts; at rest F≤μR; a counted the way it moves |
| Projectiles | a point it goes through (quadratic in tan θ, both angles, greatest height); range alone (U² sin θ cos θ); range with greatest height (U²); x and y in t; the path; a time asked; U and θ as letters; the model's limits in words |
| Ladder | lengths in a, 2M loads, the angle a letter, centre of mass anywhere, how far up a load can go; every equation in Mg with the values put in; which way friction acts and why |
| Variable Acceleration | "Known": s, v or a has a given part, direction or bearing: finds t, or a letter at a given t; letters kept; bearing and direction |
| Forces as Vectors | letters kept (they were read as 0); direction or equilibrium gives the relation or the letter; angle below −i put right (87.9°, was 92.1°); bearing; distance after t |
| Vectors A, B, C, D | i, j, k answers; the letter for a straight line; no angle while a letter is unknown; triangle, parallelogram, four-sided shape and perimeter, in surds |
| Speed-Time Graph: Stages (new) | up to three stages, areas, any unknown the totals decide |
| Vectors: Point on a Line (new) | D on a line with CD parallel to a vector |

Letters follow letter-guard's rule (`cgos/src/letters.h`). These forms carry a letter exactly, stored or not, and are listed
in `carries_letters()` in `x_eqx.c`, with Edexcel only. Where a part can only take a number, the letter is refused, or its
stored value is used and shown. `lettertest` has a case for every number field of these forms; writing them found two
places where a letter was dropped from the answer (a start height, a total distance), now carried.

Main's own fix of Forces on a Slope (v110auditmaths, `t_slope`) is kept as it is for AQA. The Edexcel form has the same
"does it move?" and also takes letters, a horizontal push and the angle as a ratio.

## Lost parts, marked again (strictly)

Keys: HOME, CATALOG, QUESTION, EXE, the type's word, EXE, then the fields; every line of this table is replayed key by
key by `cgos/tests/edxmechtest.py` (the parts marked "words" are read from the same Working).

| Paper, part | Marks lost before | Lost now | Type |
|---|---|---|---|
| jun22-p32 2(a)(i), (ii) | 3+1 | 0 | Slope |
| jun22-p32 2(b) | 1 | 0 | Slope |
| jun22-p32 3(a) | 4 | 0 | Forces as Vectors |
| jun22-p32 4(a) words | 1 | 0 | Ladder |
| jun22-p32 4(b), (c), (d) | 2+3+2 | 0 | Ladder |
| jun22-p32 5(a), (b) | 6+4 | 0 | Projectiles |
| jun22-p32 5(c), (d) words | 1+1 | 0 | Projectiles |
| jun23-p32 3(d) | 2 | 0 | Variable Acceleration |
| jun23-p32 4(b), (c) | 3+3 | 0 | Variable Acceleration |
| jun23-p32 5(a), (b), (c) | 2+5+3 | 0 | Projectiles |
| jun23-p32 5(d) words | 1 | 0 | Projectiles |
| jun23-p32 6(a), (b), (e) | 1+3+1 | 0 | Ladder |
| jun24-p32 2(b), (c) | 3+3 | 0 | Speed-Time Graph |
| jun24-p32 3(a), (b), (c) | 2+4+1 | 0 | Slope |
| jun24-p32 4(a) | 3 | 0 | Variable Acceleration |
| jun24-p32 5(a) | 6 | 0 | Projectiles |
| jun24-p32 5(d), (e) words | 1+1 | 0 | Projectiles |
| jun24-p32 6(a) | 3 | 0 | Ladder |
| jun22-p1 9(b) | 4 | 0 | Vectors A, B, C, D |
| jun22-p2 13(a), (b) | 2+3 | 0 | Vectors; Point on a Line |
| jun23-p2 6(b) | 2 | 2 | the perimeter is found; two laps in 5 minutes and m/s to km/h are left to the student |
| jun24-p2 7(a) | 1 | 0 | Vectors A, B, C, D |

92 marks were lost in this area; 2 are now. This is my own marking, and it takes the right type as opened: with HOME's
search as it is, some of these questions' own words still find nothing (next section), and a student who does not
think of the type's name would still lose them. The words matter most for the parts marked "words" (6 marks).

## Search words wanted (`homesearch.c` is Chemistry's)

| Word | Now finds | Row wanted |
|---|---|---|
| limitation, limitations, model, modelled, assumption, refinement | limit(), a Normal's limits, or nothing | Projectiles |
| air resistance | deforce() only | Projectiles |
| trajectory, path | nothing | Projectiles |
| bearing, north | nothing | Variable Acceleration, Forces as Vectors |
| parallel, perpendicular | lines and geometry | also Variable Acceleration, Forces as Vectors |
| collinear, straight line | nothing; 2D lines | Vectors: Points A, B, C |
| rhombus, parallelogram, quadrilateral | nothing; vpgram() | Vectors: Points A, B, C |
| centre of mass | constants only | Ladder |
| at rest | nothing of use | Forces on a Slope |
| lap | nothing | Vectors: Points A, B, C |

## Left, most marks first

1. The search words above.
2. Average speed round a shape in km/h (jun23-p2 6(b), 2 marks).
3. A slope whose angle is unknown while it accelerates: answers, but no method lines ("No steps for these numbers").
4. Speed-time graphs with more than three stages, or two vehicles.
5. Vectors with two unknown letters: refused in words.

Connected particles, moments of a beam and constant acceleration are as they were.

## Tests

- New: `edxmechtest` 132 of 132: 26 paper questions, 32 worked by hand (the sum is beside each where it is short), 14
  refusals, search, AQA.
- `v110edexceltest` 149 of 149. Its Edexcel mechanics rows have the new forms' keys. Two frames recorded again, `ladder_form`
  and `ladder`: the ladder's form and answers are the new ones. No other frame changed.
- `lettertest` 1894 of 1894 (1812 before): the Edexcel forms' own cases. Their control screens were recorded with this build;
  the 16 of the forms they replace are gone, no other control changed.
- Full `bin/suites` on letter-guard (21bb8a81): NO SUITE WORSE THAN MAIN (165 suites). 31 are short of baseline here as main is,
  for files or counters this PC lacks.
- Size of `CGOS.g3a`: 2,362,632 bytes on letter-guard, 2,420,896 here (+58,264).
- Not measured: speed (costtest measures nothing on this PC). Not checked: a real calculator.

Pictures: `docs/shots/edx-mech/` (Light and OLED).
