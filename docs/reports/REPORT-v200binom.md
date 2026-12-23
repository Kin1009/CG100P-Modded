# v200binom: binomial expansions with every step (CG100+ 2.0.0)

Branch `v200binom`, from main. No other repository was changed. No inbox notes arrived for this job.

**In short, for Sayer.**
- A binomial expansion now shows the line you write in an exam: the formula with the numbers in it, then each part worked
  out, then the answer. Before, the Working of (2+3x)⁵ was one sentence.
- "The coefficient of x² in (3+kx)(1−5x)⁷ is 1477, find k" can be typed in, in Binomial Expansion or in Solve a Question. It
  gives k = 14/5 with every step.
- When Calculate solves an equation and takes another letter from memory, it says so under the answer: "with x = 6.59".
- In Distribution, TOOLS > Conditions with its blanks is gone. There are two plain rows: Mean and Variance, and When to Use It.
- With the + off nothing changed.

**Nothing here has run on a real calculator.** It ran in the simulator, and the calculator version builds with 0 errors. Nothing
was flashed, copied to a calculator, pushed or published. What to look at on the calculator is in DEVICE-TODO.md (4 lines).

## 1. The formula with the numbers in it

*Was:* a whole-number power had no steps at all; a negative one stopped after the factor.

| Before | Now |
|---|---|
| ![](../shots/v200binom/before-expand-whole-working.png) | ![](../shots/v200binom/expand-whole-working.png) |
| ![](../shots/v200binom/before-expand-negative-working.png) | ![](../shots/v200binom/expand-negative-working.png) |
| | ![](../shots/v200binom/expand-negative-working-2.png) |
| | ![](../shots/v200binom/expand-negative-working-3.png) |
| ![](../shots/v200binom/before-question-expand.png) | ![](../shots/v200binom/question-expand.png) |

*Now:* a whole n has the nCr line, the line with each value, then the terms. A negative or fraction n takes the factor out, gives its
value, puts the numbers into 1 + n(…) + n(n−1)/2! (…)² with their brackets, simplifies, multiplies by the factor, and says
for which x it is valid and why. A negative b keeps its bracket: (−5x)². The steps come from one place (`cas_series.c`), so
the Result tab, TOOLS > Show Working, `binomial(` typed in Calculate and Solve a Question all have them, in both builds.

Long lines break before a + or −, never inside a bracket if there is another place. This rule is the Working viewer's,
so a few other long lines break in a better place too.

*Checked:* `tests/v200binomtest.py` works out 244 expansions (240 random: 80 whole, 80 negative, 80 fraction n) with SymPy.
Every line is read back from the screen text and worked out, the one with the numbers put in included, and must equal the answer.

## 2. The coefficient is given

*Was:* no way to type it.

| Before | Now |
|---|---|
| ![](../shots/v200binom/before-coefficient-form.png) | ![](../shots/v200binom/coefficient-form.png) |
| | ![](../shots/v200binom/coefficient-working.png) |
| | ![](../shots/v200binom/coefficient-working-2.png) |

*Now:* Binomial Expansion has two more rows, Coefficient and In front (a bracket multiplying it, such as 3+kx or 1+2x+kx²).
The letter may be in the front bracket, in a, in b, or be the power n. The Working lists every way of making the power of x,
then the equation, then the answer. Two answers are both given; for n it finds the positive whole number up to 100 or says there is none.
Answers are exact.

Solve a Question has the type "Binomial: One Coefficient, Find k". "coefficient of x", "coefficient binomial" and "term independent" find it.

| Two answers | The power |
|---|---|
| ![](../shots/v200binom/coefficient-two-answers.png) | ![](../shots/v200binom/coefficient-find-n.png) |

*Checked:* 120 random questions against SymPy, with the letter in each of the places; the example above from HOME in both apps.

## 3. A letter taken from memory

| Before | Now |
|---|---|
| ![](../shots/v200binom/before-solve-with-x.png) | ![](../shots/v200binom/solve-with-x.png) |

*Was:* 41.74… with no sign that the x left in the equation had been filled in as 6.59. *Now:* a small line under the answer names
each letter and its value. If the values don't fit, it names the letters only ("with a, b, c and x from memory"). No
popup, no key, and nothing with the + off. For SolveN( and Solve(.

*Checked:* one letter, several, two side by side (bx), an x never stored, no other letter (no line), small letters, + off.

## 4. Mean and Variance, When to Use It

| Before | Now |
|---|---|
| ![](../shots/v200binom/before-binomial-tools.png) | ![](../shots/v200binom/binomial-tools.png) |
| ![](../shots/v200binom/before-binomial-conditions.png) | ![](../shots/v200binom/binomial-mean.png) |
| | ![](../shots/v200binom/binomial-when.png) ![](../shots/v200binom/binomial-when-2.png) |
| ![](../shots/v200binom/before-normal-conditions.png) | ![](../shots/v200binom/normal-mean.png) ![](../shots/v200binom/normal-when.png) |
| ![](../shots/v200binom/before-poisson-conditions.png) | ![](../shots/v200binom/poisson-mean.png) ![](../shots/v200binom/poisson-when.png) |
| ![](../shots/v200binom/before-geometric-conditions.png) | ![](../shots/v200binom/geometric-mean.png) ![](../shots/v200binom/geometric-when.png) |

*Was:* one page, with ___ to fill in. *Now:* Mean and Variance has the formula, the form's own numbers in it and the values, with the
standard deviation. When to Use It has the assumptions as whole sentences, one example that says them about a question, and
why they might not hold. Binomial, Normal, Poisson and Geometric have both; no other distribution had the page.

Approximations is a row of its own, the last, and only there when one applies: n at least 50 with p at most 0.1 (Poisson), or np and
n(1−p) both over 5 (Normal, with the continuity correction).

| Normal | Poisson |
|---|---|
| ![](../shots/v200binom/approximation-normal.png) | ![](../shots/v200binom/approximation-poisson.png) |

In TOOLS, Hypothesis Test, Least n and r-th Success moved down one number.

*Checked:* the values against ones worked out in the test; no ___ on any page; with the + off TOOLS has Casio's rows only.

## 5. The same pages in other views

Each picture: normal, Large Text, Dark, Full Screen. I looked at each one, and the test checks that nothing runs past the edge.
Large Text changes the TOOLS menu; the Working pages keep their size, as before this job.

![](../shots/v200binom/expand-whole-working-views.png)
![](../shots/v200binom/expand-negative-working-views.png)
![](../shots/v200binom/expand-negative-working-2-views.png)
![](../shots/v200binom/expand-negative-working-3-views.png)
![](../shots/v200binom/question-expand-views.png)
![](../shots/v200binom/coefficient-form-views.png)
![](../shots/v200binom/coefficient-result-views.png)
![](../shots/v200binom/coefficient-working-views.png)
![](../shots/v200binom/coefficient-working-2-views.png)
![](../shots/v200binom/coefficient-question-views.png)
![](../shots/v200binom/solve-with-x-views.png)
![](../shots/v200binom/binomial-tools-views.png)
![](../shots/v200binom/binomial-mean-views.png)
![](../shots/v200binom/binomial-when-views.png)
![](../shots/v200binom/approximation-normal-views.png)
![](../shots/v200binom/normal-mean-views.png)
![](../shots/v200binom/normal-when-views.png)
![](../shots/v200binom/poisson-mean-views.png)
![](../shots/v200binom/poisson-when-views.png)
![](../shots/v200binom/geometric-mean-views.png)
![](../shots/v200binom/geometric-when-views.png)

## Tests

New: `tests/v200binomtest.py`, 735 checks, in `run.sh` and `baseline.txt`; `--maths` runs the SymPy part only.
Raised: homes3test 340 (was 335), ux6test 973 (971), uxtest 516 (515), notestest 97 (91), v101indextest 553 (549).

Older tests with changed keys or pictures: those that count rows in Binomial Expansion or in Distribution's TOOLS (v200animtest too), and those that show the old
steps or the Conditions page. Each changed picture was compared with main's. In `opt1_screens.txt` 8 of the lines changed, all of them
key lists that go through Binomial Expansion. A few of those lists press EXE for the old number of rows, so they now
end one row earlier.

Costs (`costtest.py`) are main's. New English texts are in `tools/langlist.txt`; they are not translated yet, so in the other five languages they show in English.

Size: CGOS.g3a is 3,327,260 B with main merged in (main: 3,310,308), under the limit of 3,563,520. The normal, giac and test builds have 0 errors.

## Not done

- FORMAT's decimals of a long expansion still run on to the right with ▷ (RIGHT scrolls), as on main.
- n unknown is tried up to 100.
