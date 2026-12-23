# EDXFIX8: what lost marks in Edexcel 9MA0/02 and 9MA0/31, October 2020

Branch `edx-fix8`, on top of `edx-fix6` (926859ae). Both papers were sat blind: 61 of 100 and 30 of 50. Suite:
`cgos/tests/purehunttest.py`, 405 cases, keys from HOME; before the four commits after c6e8dc3e, 363 of the 403 it then had passed.
Size: +2,872 bytes over 926859ae.

## Faults

| Question | Fault | Now | Boards |
|---|---|---|---|
| (edx-fix6) | R Form's Working with a plain x had a garbled line; the first line had x where the question has 2x | right, with the question's own angle all through; "where x=" is back for a model in another angle | both |
| P2 13(a) | fnrange((3ln x-7)/(ln x-2),0,100): x=e^2 not said, a wrong limit at 0, "all reals" | undefined at 0 and e^2; 3 as x goes to 0; y<=f(100) or y>3 | both |
| | a limit with rt x at infinity came out as 0.5000026 | 1/2 | both |
| P2 7(b) | "It does not rearrange to this" for a form it does rearrange to | "Not shown: it fits the turning point, but no steps were found", or "check what is typed, it does not fit" | Edexcel |
| P2 11 | y=2\|x+4\|-5: "Inflection x=-659/11" | none; at a corner d2y/dx2 is "none (a corner)" | Edexcel |
| P2 16 | Proof, n^2 and 3: stopped at the first case that fails | every case, then "Always 3k or 3k+1" | both |
| P31 1(d) | Venn: no P(not B given C) | every choice of Given, Also given and Find with its complement | Edexcel |
| P31 4(a) | Discrete X went straight to 137k/600=1 | k/10+k/20+k/30+k/40+k/50=1 first | Edexcel |
| P31 5(d) | nothing said that a median means probability 0.5 | the Probability field's description says so (quartiles too); "median", "quartile" and "percentile" find Normal Distribution | Edexcel |
| P31 3(a), 3(g) | no note on what a range is, or why the standard deviation falls | a line each in Statistics in Words | Edexcel |

## Question parts of October 2020

Replayed with keys, the answer as in the scheme: P2 13(a); P31 1(d) (r=0.16, s=0.08), 4(a), 5(d).
The screen now has the cases for P2 16; the student still writes the conclusion the question wants.
P31 3(a) and 3(g): the sentence is on a page of notes, to be found and put in the question's words.
P2 7(b): the wrong message is gone, but its 3 marks are still lost here (see below).
Neither paper was sat again, so there is no new total.

## Left

- P2 7(b), the steps: branch `edx-fix8-steps`, one commit on top, +1,068 bytes. On 13 other curves it writes 9 right. Not shown: x=-tan x,
  x=arctan(1/x), x=ln(6x)/2, x=2ln(20/x). 14 false targets and 3 true only at the turning point all stay "not shown".
- P2 8 and 13(b): nothing links f'(x) in a question to Differentiate or Integrate. P2 3(a), 5: steps with logs and powers.
- P2 2, 14(a): letters in Vector and Circle. 10(a), 12(a)(i): identities not written out. 15(b): S10=4S5. 1(b), 1(c), 9(b).
- P31 4(c): angles that add to 360. 3(f): two added values that keep the mean and raise the median.
- fnrange refuses, and says so, where f turns at a place it cannot find: most with sin x in the bottom, x/(a rt x-b).
- From edx-fix6's list, not started: 2^x=3^(x-1) in Equation with Logs, Binomial (x^2+2/x)^6, By Parts e^x cos x, parametric with cos 2t.

## AQA screens that change

1. R Form: the Working's first line and "... is greatest when" (2x for x; the garbled line).
2. fnrange(: answers and Working where the bottom has ln, rt or e^x; "f is undefined at" lists places inside the interval; the
   message when a limit cannot be told.
3. Proof: the cases after the first that fails, and "Always 3k or 3k+1".

## Checked at random

fnrange( against dense sampling: 1,250 functions on seeds 2 to 5, some on both boards. Every case the checker flagged was read by hand:
the checker's own rounding, overflow or reach. main 0495f8ee on 500 of them: 230 flagged.
R Form: 128 questions with every line of the Working worked out in Python.
