# REPORT v200aqamaths: how usable CG100+ is for AQA A-level Maths (7357), part of CG100+ 2.0.0

Branch v200aqamaths. No other repo was touched. Nothing was flashed, copied to a calculator, pushed or published. Everything here was
done in the PC simulator: **none of it was run on a real calculator**.

## 1. The short version

Five whole papers were sat from HOME, typing the question's own words. Three were sat before any code was changed and then fixed for.
Two more were sat once, unseen, after the fixes, and their scores were written down before anything they showed was fixed.

| Paper | Before | After | Keys a mark, before | after |
|---|---|---|---|---|
| **7357/2 June 2025, unseen: the honest score** | about 69 | **78** | 16.8 | **14.9** |
| **7357/3 June 2022, unseen: the honest score** | about 66 | **77** | 15.3 | **13.1** |
| 7357/3 June 2023 | 65 | about 83 | 15.5 | 11.8 |
| 7357/2 June 2024 | 54 | about 80 | 17.1 | 13.5 |
| 7357/1 June 2022 | 57 | about 72 | 13.4 | 10.8 |

How far to trust these:
- One marker, the same helper that made the fixes and knows the tools. A stranger will get less.
- "Before" for the two unseen papers is the same keys played on the build from before this job, not a separate sitting.
- "After" for the other three only says that the fixes work: those papers are no longer fresh.
- Seven single parts of the two unseen papers were already used by older suites (June 2022 Q16c, Q17, Q18b(ii), Q19; June 2025 Q14, Q17,
  Q18a).

**The five changes you'll notice most**

1. The question's own words find the right page more often: "mean has decreased" opens the hypothesis test, "displacement" opens
   Variable Acceleration, "gradient of the curve" opens Tangent and Normal.
2. Rows that a choice makes "not used" are passed over, so EXE and DOWN go straight to the next row that matters.
3. Tangent and Normal takes "where y=10" as well as "where x=2", and the curve you typed is kept when you go from one page to another.
4. The exact answer has its decimal beside it.
5. A graph of sin, cos or tan in degrees starts on a window where you can see it. It used to be a nearly flat line. (Only when
   every x is inside the sin, cos or tan: x²-3 or x cos x keeps the window it had.)

**What still has to be done by hand**, most marks first:
- the stationary point of a curve like x^k ln x, with a letter as the power (13 marks in June 2025, but in one paper only);
- proofs with several steps (June 2022 Q9), and "show that" where the page has the answer but not the line that ends it;
- a circle between two parallel lines; an integral by a substitution with cosec;
- moments where one reaction is a multiple of the other (R₂=2R₁), and when two velocities are parallel;
- what happens to a reaction or a tension as a load moves (sentences), and most one-mark "circle the answer" questions on facts.

## 2. What was wrong, what changed, how it was checked

![before and after](../shots/v200aqamaths/before-after.png)

Every line below has a check in `cgos/tests/v200aqamathstest.py` or in the suite named. The expected answers were worked out apart
from the program. The search rules were kept only if the words are in questions of at least three papers.

### Wrong answers and crashes

| Was | Now |
|---|---|
| Stationary Points of a curve in θ: "none" in degrees, and "dy/dx=0" | the points, with dy/dx by θ (or t) |
| Newton-Raphson from a turning point gave -1.5×10¹⁵ | "f'(x)=0 here: it fails (a turning point)" |
| Factor Theorem said no value works when every value does | "A factor for every b" |
| a model with log₁₀ from two facts closed the app | solved |
| 3^(x-1)=5^2000: Math ERROR (too big a number) | solved with logs |
| a force that points left: "153.4° above -i" (it is the angle with i) | "153.4° from i"; the triangle's own angle with -i is in the working |
| 4e^(ln(5/2)) left as it was | 10 |
| Trace's dy/dx of sin x at 0 on a window 1080 degrees wide: 0.9999 | 1 (the step no longer grows with the window) |

### Finding the page

About 40 rules from question words to a page. Over 1662 parts of past papers (their words are not in this repo), the marks whose page is
the first row went from 1058 to 1134 of 2579, and with a few words typed from 823 to 894 of 2024. The words of a third of the papers
were never looked at while the rules were written: there it went from 352 to 370 of 870, so the gain is real but small.

### A letter left in, and working

- Stationary Points of a curve with a letter also gives where it meets the axes, for the sketch.
- Binomial Expansion takes "x²" for "up to the term in x²".
- Exponential Model takes two points read off the graph of the logs, and writes the line log y=0.5+1.5log x. The Edexcel board
  got the same choice in another job on the same day; after the merge both use one piece of code and one name, Points on the log graph.
- Variable Acceleration says when s > 0.

### Typing

- Idle rows are passed over (Exponential Model, Locate a Root, Area, Connected Particles). A row goes by its own label, so the
  Edexcel order of the rows works too.
- A digit typed while a facts note is open goes to the screen under it.
- The note under solve( now gives the short way to > < ≥ ≤: SHIFT CATALOG, then the list. It named a way of more than ten keys.

## 3. Thirty everyday tasks

`v200aqamathstest.py` plays 30 usual questions from HOME: a tangent, a trig equation, a hypothesis test, a pulley and so on, with its own
numbers. Together they take **944 keys**. Each has its count in the table: a later change that needs more keys for one of them fails the
suite. The build from before this job gets 5 of the 30 wrong with the same keys.

## 4. Older tests that expect something new

- v110maths1, 2 and 3, v110edexcel, v110fmstats: fewer or one more DOWN, because idle rows are passed over.
- ux7: the frame that traces a trig graph in degrees recorded again, on the new first window. Its words are checked as before.
- cleartest: sin x = cos x in degrees reaches x=45 by RIGHT on that window, not by zooming out first.
- opt1: eight screen lists recorded again (seven for the note under solve(, one for the trig window). The speed of Intersection is timed
  on the window main timed; a new check times it on the wider one, where six crossings are in view and it costs 16.1M steps. In
  Radian, with four in view, it costs 12.2M, and 12.8M on main.
- toktest: the frame of the note under solve(.
- lettertest: 38 screens recorded again. Compared with main's, they differ by the decimal beside an exact answer. It and imp2test have a
  new question each (a tangent "where y=10"). lettertest fills the rows by their place, so it asks the simulator not to pass over idle ones
  (`SIM_ALLROWS=1`, simulator only).
- v110search: "hypothesis test" lists Binomial Hypothesis Test first.
- v1solve, v1solve2: the words of the changed notes.
- v101index: two frames recorded again (the search for a test on a mean, and for a substitution).
- nov4fix2: the note under solve(.
- v200anim: "dark after" came to 801 ms, 1 over. Nothing in this job's code: both builds make the same file calls, and the time moves by 5 to 30 ms
  with what else is on the storage (one small file more: 773 ms here, 780 on main; five: 794 here, 804 on main). The limit stays at 800; a time
  over it is taken once more with one small file more on the storage.

With the + off nothing changes: the search, the pages and the graph's first window are only there with the + on.

## 5. Not changed, for v200ux to look at

- Result pages with many parts (Venn Diagram, Two Events) need a long scroll.
- In Two Events the row for "A and B" comes before the row for "A or B". The two signs look alike, and it is easy to fill in the wrong one.
- "find integral" lists By Parts before integrate(.
- Vectors A, B, C gives its angles in degrees also when the question asks for radians.

## 6. For Criftal

Nothing was seen in the Edexcel, GCSE or science parts that needs a fix. The files shared with them (catalog.c, x_solve.c, x_eqx.c) have
small additions only.

## 7. Notes and files

- Size: this job costs about 14 KB. With all of main in it (97b3c1c4c, Unlimited Integers) the code is 3,601,848 bytes, 2,632 under what the
  loader copies to RAM. That is with the setting from branch v200kinfix that calls the forms' small helpers instead of copying them, taken over
  here as the size note asks. **The rest of v200kinfix is not in here. In a trial build with it, before Unlimited Integers was on main, the two were
  5,012 bytes over, so whichever is merged second has to make room first.**
- Found while merging: a curve carried from the part before came back after AC had cleared it. It now follows the last thing typed.
- One inbox note came in, about the size, and was followed (above).
- Keys, screens in words and marks for every part: the maintainer's private folder, critiques/v200aqamaths (first, after, fresh), and
  SCORES.md. No exam text is in this repo.
- To check on a calculator: four lines in the maintainer's DEVICE-TODO list.
