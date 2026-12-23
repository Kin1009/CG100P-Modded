# REPORT v110maths2: AQA A-level Maths Paper 2 (7357/2, pure and mechanics) for CG100+ 2.0.0

Branch v110maths2. No other repo was touched, so there are no v110maths2 branches elsewhere. Nothing was flashed, copied to a
calculator, pushed or published. All sittings and tests are in the PC simulator: **none of this was run on a real calculator**.

## 1. Scores

Played as a student with no maths: start at HOME, type the question's words into its Question cell, pick only what shares a word with
the question or the screen, type the values as printed. A step that needs maths knowledge scores nothing. Marked from the mark scheme.

| Paper | Before | After |
|---|---|---|
| **Specimen Paper 2: the honest score**, sat unseen after the fixes for the other two | **57/100** | 93/100 |
| June 2022 Paper 2, sat unseen after the June 2023 fixes | 46/100 | 91/100 |
| June 2023 Paper 2, sat before any source was read | 25/100 | 96/100 |

- The 57 is what a new Paper 2 gave at the end. The three "after" scores are on papers that were fixed for. The specimen's own gaps are
  mostly fixed too, and no fourth paper was sat, so how far those last fixes carry over is not known.
- One marker, and the same person made the fixes.
- Every part before and after (grey: nothing on the screen to show): [June 2023](../shots/v110maths2/june2023-before-after.png),
  [June 2022](../shots/v110maths2/june2022-before-after.png), [specimen](../shots/v110maths2/specimen-before-after.png).

## 2. What changed

New screens: [new-forms.png](../shots/v110maths2/new-forms.png). In Dark and Full Screen:
[themes-fullscreen.png](../shots/v110maths2/themes-fullscreen.png).

### Wrong answers, now right

| What was wrong | What changed |
|---|---|
| Area Between with sin, cos or tan and the setting in degrees mixed degrees with radians: sin x gave Area=15+cos(360) | Integrals of sin, cos and tan are in radians, and the Result says so |
| Stationary Points for 2x cos 3x+(3x²-4)sin 3x turned x into degrees, so the points were wrong | Radians when x is also outside the sin and cos |
| Moments with a load of M kg on a rod that balances said R₁=21m and never found M | M is found when it can be: 21 kg |
| Constant Acceleration in letters showed "1s=..." | "s=..." |

### New types in Solve a Question

| Type | For |
|---|---|
| Velocity-Time Graph | accelerations, areas above and below the axis, distance and displacement, back at the start |
| Function f(x) | composite, domain, range, inverse |
| Discriminant | a letter from how many roots there are |
| Proof | even, odd, a multiple of; every last digit; a counter example; contradiction; the standard proofs; the difference of two squares |
| Given Integrals | an integral from two others |
| Factor Theorem | letters in p(x), and why there is only one real root |
| Motion with i and j | position, speed, bearing, the angle between two paths |
| Two Strings | a weight hanging from two strings: angles from lengths, both tensions |
| Log Equation | logs of one base; roots that must be rejected; one letter in terms of another |
| Points and Shapes | parallel, in one line, parallelogram, rhombus, trapezium; the fourth corner of a parallelogram |
| Transformations | y=af(bx+c)+d in the right order, where a point goes, a power curve's stretch either way |
| Assumptions, Comments | sentences for "state an assumption", "explain why not realistic", "what is wrong" |

### Fuller answers in tools that were there

| Tool | Now also |
|---|---|
| Connected Particles, Forces F=ma, Moments | letters, a pull at an angle, a string that breaks, g left in the answer, symmetry |
| Constant Acceleration | letters: u to 3u under g gives t=2u/g, s=4u²/g; a=(v-u)/t |
| Projectile | landing above or below the start; from where and when it lands; the speed at a height; someone running to catch it |
| Variable Acceleration | a letter from a known v; \|v\| and \|a\| in terms of t; when the i or j part of s is a number, and where it is then |
| Sequence | three terms with a letter, arithmetic or geometric; "no value of q" as a contradiction |
| Exponential Model | half-life, time to double, a start and a % change |
| Largest or Smallest | answers in terms of R or P; a cylinder in a hemisphere or a sphere |
| Stationary Points | why dy/dx is never 0; letters found from conditions; dy/dx collected, (9x²-10)cos 3x; cot 3x at an inflection |
| Tangent and Normal | from a gradient, or parallel to a line |
| Circle | a line that touches, misses or cuts it; the length of a tangent |
| Triangle | the angle from two sides and the area, acute and obtuse |
| Differential Equation | partial fractions, t in terms of x, x or y at a value |
| By Parts, Binomial | sums of powers term by term; two brackets, one taken from the other |
| R Form | the greatest and least of an expression with its square in it; θ as typed (it was an error) |
| First Principles | sin x and cos x at a point |
| Locate a Root | why Newton-Raphson fails is the answer, not the start value |

### Finding the tool

The questions' own words lead to these: "two strings tension", "parallel paths", "last digit", "increasing percent each day", "newton raphson
fails", "cartesian equation", "consecutive terms", 28 of them tested. "Differentiate" opened Differential Equation; it now opens
Stationary Points. Further Maths rows stay below the A-level ones.

## 3. How it was checked

- **v110maths2test** (new, 108 checks): parts of all three papers, and other questions of the same types, replayed from HOME against the
  mark scheme's answers and lines; 28 searches; + off shows none of it. On main's build 10 of the first 107 pass.
- Answers come from the mark schemes. For questions that are not from a paper, SymPy: 22 answers compared, all equal (letters, roots and fractions exactly).
- The final frame of every part of the three papers was looked at, before and after. After main was merged in, all 117 were replayed: 116
  are the same pixel for pixel, the other is the new Newton-Raphson message.
- Two new types were looked at in all 24 themes, four in Full Screen.
- `tests/run.sh`: every suite at baseline, on the final build with main merged in. v1giactest hit its emulator's time limit while
  all the suites ran at once, and passed 52 of 52 through run.sh on its own.
- costtest: the same as main's build key for key: 579 keys, 0.1% more in all, no key more than 2.3% slower. (Its stored baseline is
  old: main itself is over it on 173 keys, this branch on 172.)
- `./build.sh cgos`: 0 errors, no new warnings from this branch's code. CGOS.g3a is 3,004,724 bytes (limit 3,145,728). It was 2,637,296 before this branch and the
  Further mechanics branch; before that one was merged in, this branch alone made it 2,821,588. The giac, codemap and hwbig builds pass too.

### Screens and tests changed in other suites

No test was dropped and every suite has as many checks as before or more.

| Suites | What changed | Why |
|---|---|---|
| v1solve, v1solve2, v101index, v110daily, v110edexcel, v110maths1 | keys that ran a form by pressing EXE through its fields now end with the Result tab | Stationary Points, Tangent, Moments, Projectile, F=ma, Variable Acceleration and Circle have more fields. The expected answers are the same, except the two rows below |
| v1solve, v1solve2 | the slope type's name; 0.75g and 0.875g for (3g)÷(4) and (7g)÷(8); "R₂=" without spaces | Forces on a Slope, or Flat also does flat ground; masses typed as decimals give decimals |
| v110maths1 | "contradiction", "discriminant", "domain" and "cartesian equation" expect the new types, and their questions are answered there | they opened a typed command, or Show That |
| v110fmpure, v110fmstats, v110fmmech, v110auditmaths | one or two more DOWN to a Further row; "tractor" expects Connected Particles, with Power next | the new A-level rows come before it, as they should |
| v200papers | "position vectors of a parallelogram" expects Points and Shapes | it says which shape, and finds the fourth corner; Vectors does not |
| cqtest, v101work | 18 Working texts have one or more lines cot(x) = cos(x)÷sin(x) = ... | June 2023 Q8c asks for cot. The answers and all other lines are the same |
| nov2fix2, opt1 | the Working of an arithmetic sequence has its nth term; two search lists have new rows; a trig Working scrolls one line more | June 2023 Q5a and Q8c, the new types. The four changed screens were compared with main's by eye |

### Found by the suites, and fixed

- "Identity check" opened Show That instead of Identity Check, "trapezium" opened Points and Shapes instead of the Trapezium Rule, and "single
  fraction" listed Transformations.
- A domain that ends at e was written "x<1e".
- **Start-up**: the new text made HOME 10 to 15 ms later in the emulator, and a 7 pressed 750 ms after ON was lost. Most of it is the
  file's length (main's own file with zeros added to the same length is 845 ms after ON, this one was 850, the limit is 840). Two commits
  from branch v110fmmech (now on main), which met the same problem, are picked onto this branch (HOME draws one lit cell, not all 22, before its first
  frame; the forms' and the search's text is no longer packed). Now: HOME is there 785 ms after ON and a 7 pressed at
  750 ms is typed (measured before the Further mechanics types were merged in; the suites pass after it too).

## 4. What still loses marks, ranked

| Marks | Question | Why |
|---|---|---|
| 3 | Jun22 Q7a | the area of a triangle under y=15-x² in terms of q: needs the picture |
| 3 | Specimen Q15c | the value of g from the j part of a at t=0: the number is on the screen, nothing says it is g |
| 2 | Jun22 Q6a | a counter example to a rule told in words (adding digits) |
| 2 | Specimen Q12b | v²=u²+2as from a graph: starts from that formula instead of deriving it |
| 1 each | Jun23 Q1, Jun22 Q3 | a set of values from roots; which picture is concave |
| 1 each | Jun22 Q11, Q13a, Q19b(i) | weight ÷ mass; 2.5 sin²θ as a number; one subtraction left to do |
| 1 each | Specimen Q14c, Q16b(i) | "mass×2 N" with 800 left to put in; a force diagram |
| 1 each | Jun23 Q5b(ii), Q8a, Q9c | one line of reasoning |

**Slower for the student in one place:** the "About" list in Assumptions has 19 rows. They are in the order they were added, so the last
ones need UP from the top.

## 5. For Criftal

Nothing found in the Edexcel, GCSE or science parts. No work was done there.

## 6. Notes

- Inbox: there was no inbox file for this job.
- Checks for a real calculator (five) are in the shared device list: speed of the search list and of the slowest new types, and a key
  pressed at once after ON.
- A stray file with an odd name, `cgos/src/\\|'=' `, is tracked on main since commit b26ef6cf8 (30 Nov 2026). It is not from this
  job and was left alone; it can be deleted.
