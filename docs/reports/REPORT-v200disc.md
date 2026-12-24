# REPORT v200disc: Further Maths, Discrete (AQA 7367/3D and 7366/2D), and the other boards' Decision (CG100+ 2.0.0)

## In short

CG100+ had nothing for Discrete. Now there are **24 tools in seven topics**: HOME, Solve a Question, the last row **Further: Discrete, Decision**, or the
question's own words in either search (KRUSKAL, EACH ROAD AT LEAST ONCE, PLAY SAFE, INITIAL SIMPLEX TABLEAU). Each gives the answer first and then
the lines a mark scheme gives marks for.

- **Networks:** minimum spanning tree (Kruskal and Prim), route inspection, travelling salesperson with both bounds, shortest paths (Dijkstra, Floyd)
- **Network Flows:** maximum and minimum flow with lower capacities, several sources and sinks, limits on nodes, a pipe shut; the value of a cut
- **Critical Path Analysis:** both passes, floats, activity network and Gantt chart drawn; workers: histogram, levelled for a number of workers
- **Linear Programming:** the feasible region drawn with its objective line; simplex with every tableau, pivot and row operation, also two-stage; reading a tableau
- **Game Theory:** play-safe, stable or not, dominance, mixed strategies, the game as a linear programme solved by simplex, expected pay-offs
- **Graphs:** Eulerian, Hamiltonian, simple, planar with the faces, isomorphic or not with the matching, Euler's formula, complete graphs and trees
- **Other Boards: Decision** (Edexcel Decision 1 and 2, OCR Y544, MEI Y433): bin packing, quick, shuttle and bubble sort, allocation, transportation, dynamic programming, decision trees

A network is typed once and every tool has it: a list of arcs or a table of distances. The same for activities, pipes and pay-offs. Letters need no ALPHA there.

| 7367/3D, 50 marks | sat once from HOME, before any fix | the lost questions typed again after the fixes |
|---|---|---|
| June 2023 | **30** (about 800 keys) | about 40 |
| June 2024 | **25** (about 830 keys) | about 37 |

**Believe the first column.** The second is what the fixed tools give for questions they were fixed on. Marked by the job that built the tools, in the
simulator, with the pictures' arcs typed in by hand. June 2025 is kept unopened for a later honest score.

**What is missing, by marks:**

1. **Groups: 11 marks of 50 on average, the largest topic of this paper.** Nothing here does them. Job v200fmopts has a tool for them on its own branch; it was not in main when this
   was finished. With both in, a student has every topic of the paper.
2. An objective line given as two points on a graph: nothing takes it (1 mark, June 2023).
3. Flow networks and activity-on-arc networks are worked out but not drawn.
4. The table editor has no undo.
5. Sentences to write ("comment on", "explain why"): some are in the results as notes, most are not.

## 1. The list

Marks per paper, counted from the question papers:

| Topic (AQA's letter) | Jun19 | Nov20 | Nov21 | Jun22 | Jun23 | Jun24 | mean | tool |
|---|---|---|---|---|---|---|---|---|
| Binary operations, groups (DG) | 12 | 9 | 11 | 14 | 9 | 13 | 11.3 | v200fmopts |
| Networks (DB) | 6 | 13 | 15 | 6 | 8 | 11 | 9.8 | Networks |
| Game theory (DF) | 1 | 12 | 14 | 11 | 1 | 10 | 8.2 | Game Theory |
| Network flows (DC) | 10 | 1 | 1 | 10 | 5 | 8 | 5.8 | Network Flows |
| Critical path (DE) | 10 | 0 | 1 | 7 | 8 | 7 | 5.5 | Critical Path Analysis |
| Graphs (DA) | 7 | 4 | 8 | 2 | 10 | 1 | 5.3 | Graphs |
| Linear programming (DD) | 4 | 11 | 0 | 0 | 9 | 0 | 4.0 | Linear Programming |

A game set as a linear programme counts as a game. June 2023 and June 2024 were the two sat; the others were read while building.

## 2. How it is built, and why so

Three ways were compared:

| | | |
|---|---|---|
| forms of Solve a Question | what the Further types use | a form there has a fixed list of single numbers. A network, a tableau or a pay-off matrix does not fit in one, and a second kind of form in that file would touch everybody's |
| an app of its own | free to look as it likes | screens, search, results and error messages built a second time |
| **Computer Science's screens** | forms, results with tables, search, already there | **taken.** It needed three things more: a table as a row of a form, a drawing in a result, exact fractions |

- **A part of its own: CGDISC.CGP, 108 KB** (docs/ARCHITECTURE.md). It costs the core 6 KB for names and search words. It needs CGCS.CGP, whose screens it is on:
  `cs_run_for` gets Discrete's topics for the length of a call and keeps no address of them. Without either file Discrete is in no list and no search.
- **One table editor** (dm_sheet.c) for all the tools: arcs, distances, pipes, activities, linear programmes, tableaux, pay-offs, costs. What is typed stays for the next tool.
- **Exact numbers:** simplex and games in fractions, lengths in whole thousandths. A number too long for that says so, instead of a wrong answer.
- **Dijkstra and bubble sort are in Computer Science too, on purpose:** 7517 marks a trace table, a line per step of the program; Decision marks order, final label and working
  values at each node, and passes with their comparisons. The screens and the tables under them are shared, the layouts are not the same.
- With the + off nothing of it shows.

## 3. What sitting the papers showed, and what changed

| what was wrong | now | checked by |
|---|---|---|
| Route inspection refused both papers' networks (17 and 16 nodes, at most 14 were allowed) after 30 arcs were typed | 20 nodes; up to 10 odd ones | v200disctest: 17 nodes, 20 nodes, 21 refused |
| Bounds given as numbers: nowhere to type them | Lower bounds, Upper bounds in Travelling Salesperson: the best of each and the inequality | v200disctest |
| A pipe shut off had to be worked out by hand | Pipe shut: the new flow and how much less | against every cut of 20 random networks |
| Histogram blocks without their letters when activities share a column | the pieces are labelled | seen on screen |
| Four columns were called X, Y, Z, A | W, X, Y, Z | v200disctest |
| A graph's arcs asked for a length nobody gives | two cells an arc | v200disctest, by keys |
| Start=, End= and the like needed ALPHA for each letter | letters come by themselves; the lock ends with the row and with the form | v200disctest, by keys |
| Not said: the limitation of a tree; "same degrees, but need not be isomorphic"; the minimum of Q = -P | said in the working | v200disctest, seen on screen |
| "How many places?": pressing 3 gave 4, because the list began at 2 | every such list begins at 1: the digit is the number | v200disctest, by keys |
| INITIAL SIMPLEX TABLEAU, EACH ROAD AT LEAST ONCE, STABLE SOLUTION and others found nothing or the wrong thing | the right tool is first | 26 phrases in both searches |
| TABLE, SIMPLE, TWO WAY TABLE, PROVE ODD listed Discrete's tools among A-level's | A-level's lists are as before: a Discrete tool shows for all the words typed, or a term of its own | edxsearchtest, v200disctest |

LOWER BOUND alone still lists A-level rows first and Travelling Salesperson on the second page (BEST LOWER BOUND finds it first).

## 4. How it was checked

- **v200disctest, 1,550 checks.** The answers come from separate, simple ways written in the test, on random cases: every spanning tree, every tour, every pairing, every cut, every corner of a
  region, every permutation; a game's value by what both players' mixes hold it to. (networkx is not on this PC, so nothing was checked against it.) The working is checked too: 135 simplex
  tableaux each follow from the one before by the pivot they name, chosen by the rule; the flow found is within every arc and nothing is lost on the way; a matching of two graphs keeps
  each edge. Run with 13 other sets of random cases as well: no wrong answer
- **Edges:** not connected, ties, no feasible region, no largest value, degenerate simplex (Beale's example does not cycle), more demand than supply, wrong input in each kind of cell
- **By keys from HOME:** the menu and 12 typical questions, 26 phrases in both searches, 18 everyday A-level words that must not list Discrete first
- **The part:** on the emulated calculator its file there, missing, of another build, damaged, cut off and empty (partstest); its long pages scrolled to their ends in four modes (v200edgestest); without it and without Computer Science's (noparttest); no address of it left outside (latetest)
- **Speed:** counted in the simulator, the slowest cases take about 12 million instructions (Euler's formula with a quadratic), a Hamiltonian cycle ruled out on 20 nodes 8 million. That should
  be well under a second; not timed on a real calculator
- Light and dark theme looked at for the network, Gantt chart, histogram, region and tables

**Nothing was run on a real calculator.** What only it can show is in DEVICE-TODO.

Limits: 20 nodes, 60 arcs, 10 odd nodes; an exact shortest tour up to 12 places; a Hamiltonian cycle on more than 14 nodes may end in "not settled".

## 5. Pictures

![Finding it, and the tables](../shots/v200disc/find.png)
![Networks, flows, critical path](../shots/v200disc/networks.png)
![Linear programming, games, graphs](../shots/v200disc/lp-games.png)

## 6. For the merge

- Conflicts with v200fmopts are likely where both add a type (x_solve.h, x_eqx.c, catalog.c) and in cs.h's neighbours in baseline.txt. **XS_DISCR should stay the last Further type:** v1solvetest and
  v110auditmathstest count from the end of the list
- No branch in any other repository. Inbox: no notes came
