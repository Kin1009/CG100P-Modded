# REPORT restore: both sides of main put together again

Branch restore-merge. Ours is 9522766b (Edexcel, the letter rule, the sciences), theirs 36690517 (V110MATHS3, Further
Maths, V110KEYS), base d116075c, the merge 1da942fe. No line of either side was lost in the merge; these were wrong in meaning:

| What | Now |
|---|---|
| Edexcel's searches gave AQA's new Venn, two-way table and Rod, Peg forms before Edexcel's own | Edexcel's own first; the others under them |
| "sine model" with Edexcel gave Exponential Model | Sine or Cosine Model |
| "Large Data Set: Cars" (AQA's) was listed with Edexcel, where it can only refuse | not listed or found there |
| Two Events, Edexcel: EXE on the last shared row went into the extra rows, not to Execute (that row is a number now, not a choice) | Execute, from any kind of row |
| Binomial Expansion, Edexcel: the estimate lost the last term of a series with no constant, 6x/(3+x)^2 | all the terms shown |
| Series C+iS, Sum of a Series and four more Further forms carry letters, but were not known to | `carries_letters()` has them |
| Model: a Formula Given, Uniform and pdf forms read a stored letter as its value in one place and a letter in another | one value, "K=2 (stored)" |
| Maclaurin at x=k said "f has no value there" | says it only of a number |

## Tests

- lettertest: every new type with a number field has a case, 2996 of 2996 (2190 before). Its AQA frames were recorded
  with 36690517's simulator too and are the same.
- edxstatstest: 90 of 90 (74 before). Its Two Events, Normal and Binomial keys changed, as those forms have
  V110MATHS3's rows. New: the searches, the cars, the estimate worked out by hand.
- The hunt's questions played on two simulators, Result and Working compared: AQA 847 plays against 36690517, 28
  differ; Edexcel 1014 against 9522766b, 163 differ. The only number that changed on Edexcel is Binomial Expansion's
  estimate (below). Every difference is in the lists below.
- 206 searches: AQA's Solve a Question list is the same as 36690517's.

## AQA, against 36690517

- A letter in a number field is refused, or its stored value is used and said (REPORT-letter-guard).
- factorthm( with a letter gives the letter; a circle's equation with letters; first principles of sin and cos;
  integrate( with a letter (REPORT-edx-algebra, -calculus).
- Vectors: no triangle or angle while a letter is unknown (REPORT-edx-mech).
- HOME's search lists the Chemistry and Biology forms after the maths rows.

## Edexcel, against 9522766b

- The new types, and more lines in the shared ones: Normal's "The curve", Binomial's SD and "suitable model?", "It may
  still be wrong" in the tests, "Not both" in Two Events, a circle's tangents from a point, where an implicit curve meets the axes.
- Two Events gives P(A|B') as (P(A)-P(A∩B))÷(1-P(B)), and P(A), P(B) as answers when they were found.
- Two Events, Normal and Binomial have V110MATHS3's rows.
- Binomial Expansion's estimate uses the terms asked for, not a whole power: (1+2x)^5 to 3 terms at 0.1 is 2.4, was 2.48832.
- Searches: 25 of 206 have another first row on HOME, mostly a form before a command ("stationary points"), or a new type.

## Not checked (then)

- The calculator build does not fit: 127,716 bytes over (126,988 before these repairs). No new compiler warnings.
- So nothing that needs CGOS.g3a or its ELF ran: v200snaptest's emulator half (26 of 52; the simulator half passes) and
  parts of 32 other suites. Every other suite of baseline.txt is at its baseline; those 32 score here what 36690517 scores
  with no add-in beside it (v101tlbtest 3 fewer: it reads the ELF, which is not linked).
- v110searchtest 366 of 368: its two cost checks read the processor's instruction counter, which gives 0 here today on
  all three simulators.

# Second merge: v110maths2 (9baf024d)

Branch restore-main2. Above is the state before it. CGOS.g3a now links: 3,231,108 bytes of 3,584,000. Fixed RAM is
993,040 of 1,043,456 bytes. No new compiler warnings.

## Same names, one tool for each job

- Edexcel's Function, Logs and Proof types are XS_EFUNC, XS_ELOGS and XS_EPROOF; the plain names are V110MATHS2's.
- Not in Edexcel's lists (`xs_kept`); the search leads to Edexcel's own:

| AQA's | Edexcel's | why |
|---|---|---|
| Function f(x) | Functions f and g | domains with <, fg of a value, the inverse's range |
| Discriminant | Range of k | two curves, a part of a curve, sets of values |
| Points and Shapes | Vectors A, B, C, D | every side, the perimeter, the angle |

- Taken out of Edexcel's Proof: √2 and the primes (the shared Proof has them). The rest is "Proof: Sums, No Solutions".
- Both stay, for different jobs: Speed-Time Graph: Stages (finds missing values) and Velocity-Time Graph (below the axis);
  Terms in k (powers, sin and cos) and Sequence; Image of a Point (also |f(x)|) and Transformations; Logs in a and b and Log Equation.
- Edexcel keeps its own Slope, Projectile, Variable Acceleration and F=ma forms: AQA's Slope could not do Jun22 P32 Q2a when
  played, nor find the steepest angle; the other three have no field for a direction (parallel to pi+qj) or a point on the path.
  Moments, Connected Particles, Constant Acceleration and Two Strings are the shared ones.

## AQA, against 9baf024d

- 994 of the hunt's questions, 16 differ, all as in "AQA, against 36690517" above. Every AQA question of lettertest has the same screens.
- A letter in Slope's R= or F=, or in F=ma's m= with no a, was passed over: refused now, or its stored value used.
- 314 searches: Solve a Question's list is the same; HOME adds science rows under the others.

## Edexcel, against restore-main (db72311a)

- 938 questions, 56 differ. Moments asks masses in kg first (weights in N: Given as), so the same keys give other numbers.
- Now answered, refused before: Constant Acceleration and Connected Particles with letters, a triangle from its area and
  two sides, the greatest and least of a square of the R form.
- Exponential Model says the percentage change; its From list also has half-life, doubling and % change.

## Seen in 9baf024d, not changed for AQA

- R sin(x+a), Max, min of 1/(2+3sin x+4cos x): "Max=1.3E14". It has none. Edexcel says so.
- Slope with a letter elsewhere takes no notice of a number in R= or F=.
- Points and Shapes: p for one line is shown even when the points are then not in one line.

## Tests

- Every suite of the brief is at baseline or above, but: v110searchtest 366 of 368 (the instruction counter gives 0 here).
- This machine has no calculator emulator (cgemu, its flash images) and no ref/v200lang. So the emulator cases of v200snaptest,
  v101crashtest, v101tlbtest and v1giactest did not run, and v200langtest compared no frames (27 of 27 of the rest).
  The add-in links and fits; it has not been started on an emulated calculator.
