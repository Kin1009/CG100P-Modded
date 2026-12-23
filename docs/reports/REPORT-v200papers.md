# REPORT v200papers: every AQA A-level Maths question, what a novice loses, and a search that finds more of it

Branch v200papers. No other repo was touched, so there are no v200papers branches elsewhere. Nothing was flashed, copied to a
calculator, pushed or published. Everything was run in the PC simulator: **none of this was run on a real calculator**.

## For Sayer: the plain version

**The ten question types that lose the most marks now** (estimate, marks a paper):

1. Connected particles: tow bar, pulley, tension: 2.0
2. Use an exponential model: 1.3
3. Circle: 1.3
4. Variable acceleration: 1.2
5. Stationary points, mostly with letters in the curve: 1.1
6. Implicit curves: 1.1
7. Largest or smallest area or volume: 1.1
8. Prove a statement about numbers: 1.1
9. Sketch a graph: 1.1
10. Comment on a model: 1.0

**How often search finds the right tool** (first three rows, the question's own words typed at HOME):

| | Before | After |
|---|---|---|
| All 1,662 question parts | 51% | **68%** |
| The third kept aside, not used to choose words | 52% | **67%** |

**What a novice would score**: on a sample of 188 parts, 30% of the marks before and 45% now. Opening the right tool every time would give
62%, so finding is still worth 17 points and the tools themselves the other 38.

**One thing before all of these: a letter left in a question is still read as 0** in some tools, with no warning (Criftal's report, issue
137). See part 4.

## 1. What was counted

- 45 papers: 7357/1, /2, /3 and AS 7356/1, /2, specimens and practice sets with a mark scheme. 1,662 parts, 4,100 marks, 108 types named in
  the questions' words. Each paper's parts add up to its 100 or 80 marks.
- Three papers are held out for an honest score at the end: no part of them is in the list, the measure, the sample or a fix. All of them had
  been read by earlier jobs in November, so "unseen" means unseen by this work, not never opened.
- The list, the papers' words and the full ranking stay outside the repo, because the papers are copyright.

## 2. Which numbers are measured and which are estimates

| Number | From |
|---|---|
| Parts, marks, papers for each type | every part |
| Found or not found | every part, by script: four naming words of the question, its whole sentence (64 letters), or four naming words of its opening. Found when any one of the three works. |
| Marks a tool gives when open | the sample only: 188 parts, 658 marks, drawn by marks, every type with a tool at least once |
| Marks lost for each type | the two together |

- The script's typed words are mechanical. A person may do better or worse with their own.
- On one search only (the four words of the question) it is 43% before and 57% after.
- Of the 188 parts, 157 were played here key by key, 10 are played by an earlier suite, and 21 (58 marks) were judged without playing, nearly
  all because no tool does them. One drawn part was dropped because its words could not be read.
- The sample's keys open the tool by its name; whether the question's words lead there is the measure above.
- One agent played and marked it, with nobody checking. Most types have one to three played parts, so a type's place can be off by several lines.
- Some sampled parts belong to two papers an earlier job had fixed part by part, which makes the sample look a little better than it is.

## 3. What changed: the search on HOME and in Solve a Question

Pictures: [trig equation, stationary points, a maximum area](../shots/v200papers/search-1.png),
[a population, an integral, a sector](../shots/v200papers/search-2.png).

| What was wrong | What changed | Checked by |
|---|---|---|
| A sentence with one unknown word matched rows on any single word: a car's velocity listed Carbon | Each tool has clue words. When no row has every word, the two tools with the most clues come first | v200paperstest part 1; the measure |
| CALCULUS and other question words were "corrected" to the nearest known word (calculate) | The clue words count as known words | v200paperstest part 2 |
| TRIG EQUATION opened a note saying where a tangent is drawn; STATIONARY POINTS put a command to type before the form | A note comes after the first row that opens something; a form comes before the command of the same name | v200paperstest part 3 |
| DX in a sentence meant dy/dx only; XY, SKETCH, EXACT VALUE OF SIN, PROBABILITY ... GIVEN THAT, POINT WITH GRADIENT led elsewhere | One rule each. DX alone is still dy/dx first | v200paperstest parts 1 and 4 |

- A clue word is in when questions of three papers or more use it for that tool, or when it is the syllabus's own word. No sentence of a paper is a
  special case.
- The third kept aside was not looked at for the first round of words. By the second round some of its parts had been read, because the sample was
  drawn from all papers. The words were still chosen from the other two thirds.
- Calculate's own search and the + off mode are as they were.
- UNIT CIRCLE, PERCENTAGE POINTS and other formula pages with every word typed still come first: the clue words stay out of their way.
- Further Statistics rows get in A-level search's way a little: before they were merged in, search found 5 more parts. COMMENT and
  PROBABILITY DISTRIBUTION list Further rows above the A-level ones. Not fixed here.
- tools/langlist.py counts the clue words as search words, which are never drawn, not as text to translate.
- One expected row in v110searchtest changed on purpose: STATIONARY POINTS now lists the question form first.

## 4. For the next jobs

**A letter read as 0** (not fixed here; it was not on main either). 274 parts, 810 marks, in 44 of the 45 papers have a letter other than the
variable, counted by a word pattern.

- Wrong answer with no warning: Normal Distribution, Binomial Distribution, Forces F=ma, Moments. Also Polynomial, Simultaneous and a plain line in
  Calculate, where the real OS does the same. 35 of the parts (101 marks) are of types that use these.
- A false statement: factorthm() says "Not a Factor", Circle "Not a circle", Largest or Smallest "No positive lengths fit the rule", Trig Equation
  "No Solution".
- Refused without naming the letter: Area, Trapezium Rule, Root, Slope, Projectiles, Pulley, Sector, Triangle, Exponential Model.

Other wrong or misleading results met while playing:

- Connected Particles: an unknown resistance typed as R is answered in kg.
- Triangle refuses two sides and the area.
- inverse() gives a formula for a function that is not one-to-one, with no word about it.
- Show That says "Cannot Reach Form" for a rearrangement that needs a division by x.
- Newton-Raphson started where the gradient is 0 shows a rounding error and "it diverges".
- 100!/(98!3!) is Math ERROR.

### For Criftal

Issue 137 above. The Edexcel 9MA0 and GCSE Higher lists were **not started**.

## 5. Checks

- New suite v200paperstest: 97 checks in its own words. The build before this job passes 39.
- Full run after merging main, 23 December: every suite in run.sh is at its baseline. v1hwtest needed a test add-in that was not built yet; it was built
  and that suite run again by itself (69 of 69).
- The calculator build has no errors and no new warnings; CGOS.g3a is 2,637,308 bytes.
- To check on a calculator: that the search still keeps up with typing a long sentence (one line in DEVICE-TODO).
- No inbox notes had arrived.
