/* CG100+: the search's screens (catalog.c): their labels, words and where they lead. V110G3D: a file of its own, so
   that the calculator's build can keep it deflated (tables.h); the simulator has it as it is written. New rows go
   here; CAT_SCREENS is their number. */
#ifndef CATALOG_TAB_H
#define CATALOG_TAB_H
#include <stddef.h>
#include "x_formula.h"
#include "x_eqx.h"
#include "x_solve.h"
#include "tables.h"

/* PFIX4: setup screens and hints found by topic words: what the kinds are is at screen_score() in catalog.c */
enum { SC_FORM, SC_CALC, SC_TYPE, SC_SAY, SC_EQN, SC_APP, SC_LINES, SC_TRIG, SC_AREA, SC_TOPIC, SC_SOLVE, SC_TOUR, SC_LEARN };   /* V110LEARN: SC_LEARN Database > Formulae (a: its row) */   /* V1ONB: SC_TOUR the welcome tour */     /* V1SOLVE: SC_SOLVE Solve a Question */     /* NOV3FIX3: SC_AREA Area */     /* NOV3FIX1: SC_TRIG Trig Solve */     /* NOV0FIX2: SC_EQN Numerical Methods' screen a, SC_APP Recursion; NOV2FIX3: SC_LINES Lines and Points */
typedef struct { char const *label, *keys; int kind, a, b; char const *l2, *l3; } cat_screen_t;
#define CAT_SCREENS 61
#ifndef TABLES_PACKED
static cat_screen_t const screens[] = {
    /* NOV2FIX3: coordinate geometry (Equation > Lines and Points), first for the question's words */
    { "Lines and Points  Equation", "midpoint mid point points coordinates closest nearest y x axis axes intercept intercepts "
      "intersect intersects intersection meet meets perpendicular bisector distance line lines parallel gradient straight",
      SC_LINES, 0, 0, 0, 0 },
    /* NOV3FIX3: the region between a curve and a line or the x-axis (AQA 7357/1 Jun21 Q10b "area of the shaded region") */
    { "Area  Equation", "area areas shaded region enclosed bounded under", SC_AREA, 0, 0, 0, 0 },
    /* NOV3FIX3: a term by its number ("ninth term"): both series have an nth term */
    { "Arithmetic Series  Formula Solver", "arith arithmetic series sequence progression ap nth term terms sum common difference "
      "second third fourth fifth sixth seventh eighth ninth tenth", SC_FORM, XF_PURE, 0, 0, 0 },
    { "Geometric Series  Formula Solver", "geom geometric series sequence progression gp ratio sum to infinity nth term terms "
      "second third fourth fifth sixth seventh eighth ninth tenth", SC_FORM, XF_PURE + 1, 0, 0, 0 },
    { "Binomial  Expansions", "binomial expansion expand coefficient term binterm ascending powers independent", SC_CALC, 1, 0, 0, 0 },     /* NOV1FIX2: binterm's job; crif1: "term independent of x" (PR #28 kept binterm() under it) */
    { "Small Angles  Expansions", "small angle angles approx approximation approximate smallangle", SC_CALC, 1, 3, 0, 0 },
    /* NOV3FIX1: the Trig Solve screen, not trigsolve() (AQA 7357/1 Jun21 Q8b: "solve ... in the interval") */
    { "Trig Solve  Equation", "solve trig trigonometric trigonometry interval sin cos tan theta trigsolve",
      SC_TRIG, 0, 0, 0, 0 },
    { "Sign Change  Equation", "sign change root interval lies between locate signchange", SC_EQN, 0, 0, 0, 0 },
    { "Fixed-Point Iteration  Equation", "fixed point iteration iterative cobweb staircase converge root fixedpt", SC_EQN, 2, 0, 0, 0 },
    { "Newton-Raphson  Equation", "newton raphson iteration iterative root", SC_EQN, 1, 0, 0, 0 },
    { "Trapezium Rule  Equation", "trapezium trapezoidal rule estimate ordinates strips trap", SC_EQN, 3, 0, 0, 0 },
    { "By Parts  Integration", "parts integration by integrate", SC_CALC, 0, 1, 0, 0 },
    { "By Substitution  Integration", "substitution integration integrate", SC_CALC, 0, 0, 0, 0 },
    { "Show That  (Start, Target)", "show that prove hence showthat", SC_CALC, 2, 0, 0, 0 },
    /* NOV2FIX3: named for what they take (two entries were both "Tangent, Normal") */
    { "Tangent to y=f(x)", "tangent normal gradient line equation curve", SC_SAY, 0, 0,
      "Graph&Table, Graph tab: TOOLS >", "Sketch > Tangent Line" },
    { "Tangent: parametric curve", "tangent normal parametric gradient", SC_SAY, 0, 0,
      "Graph&Table, a Param row: TOOLS >", "dy/dx, At T=: Tangent, Normal" },
    { "Composite gf(x)  Function tab", "composite composition gf fg function of", SC_SAY, 0, 0,
      "Graph&Table, Function tab: TOOLS >", "Composite (here: compose()" },
    { "Range  Graph Solve", "range set of values", SC_SAY, 0, 0,
      "Graph&Table, Graph tab: TOOLS >", "Graph Solve > Range" },
    /* v110trace: the labelled sketch (Trace's stops need no finding) */
    { "Key Points  Graph Solve", "key points sketch label turning asymptote asymptotes", SC_SAY, 0, 0,
      "Graph&Table, Graph tab: TOOLS >", "Graph Solve > Key Points" },
    /* V110DAILY: the everyday keys, found by name (no screen shows them) */
    { "Undo, Redo", "undo redo", SC_SAY, 0, 0, "In any editor: SHIFT BACK Undo,", "SHIFT OK Redo" },
    { "Recent Apps", "recent last", SC_SAY, 0, 0, "On HOME: HOME again,", "the apps used last" },
    { "Copy an Answer", "copy clipboard paste", SC_SAY, 0, 0, "On an answer or line: SHIFT 0,", "Copy, then SHIFT . pastes it" },
    { "Sequence Behaviour  Recursion", "convergent divergent periodic increasing decreasing oscillating behaviour sequence recurrence consecutive term terms", SC_APP, 0, 0, 0, 0 },
    /* NOV0FIX1: they type the function (fields and Calculate read cosec, sec, cot), no longer 1÷sin( */
    { "cot()  1\xb9tan x", "cot cotangent", SC_TYPE, 0, 0, "cot(", 0 },
    { "sec()  1\xb9" "cos x", "sec secant", SC_TYPE, 0, 0, "sec(", 0 },
    { "cosec()  1\xb9sin x", "cosec csc cosecant", SC_TYPE, 0, 0, "cosec(", 0 },
    /* G3a: AQA Paper 3's words (no moment, product, coefficient, independent: Paper 1/2 and mechanics use them).
       Jun19 Q16(c) "with reference to the 10% significance level": what the level means (x_statnotes' T_LEVEL) is on
       this form's TOOLS > Which Test? pages, with no data (a question with no numbers), as well as on a result's
       Assumptions. "level: TOOLS > Which Test?" is too wide. No error, chance, type keys */
    { "Hypothesis Test", "significance level evidence investigate", SC_TOPIC, 0, 0,
      "Statistics, Setup tab: top row >", "Hypothesis Test; level: Which Test?" },
    /* Jun25 Q17(b) "find the variance" of a data list: its Comment line gives sigma^2 and s^2. "variances" finds
       VARIANCE too, above dtable() and cpdf() (help keys); VAR..VARIA already list the row by its label.
       Jun25 Q18(a): quartiles a, b of a Normal model and no data, so the Comment is out of reach: the line says
       what the IQR is (b - a = 1.62). "Results" moves up a line to make room */
    { "Mean, SD, quartiles  1-Variable", "standard deviation variances median interquartile iqr outliers", SC_TOPIC, 0, 0,
      "Statistics: data in List 1, Results:", "TOOLS > Comment;  IQR = Q3 - Q1" },
    /* Jun22 Q11: N(14, 0.35) gives the variance second, so the SD is root 0.35, not 0.35. No room left for
       "Distribution > Normal": the label names the app. Above the sums row: STANDARD, DEVIATION (the question's
       only words) list both, and equal scores keep this order, so DOWN EXE opens this row, not the sums */
    { "Normal  Distribution", "normally distributed distribution standard deviation", SC_TOPIC, 0, 0,
      "N(\xe6\x4b, \xe6\x51\xe5\xc2): \xe6\x4b = mean, \xe6\x51\xe5\xc2 = variance,", "\xe6\x51 = standard deviation = \x86(2nd)" },
    /* Nov21 Q18(a)(i) "equal to 372", Jun23 Q14(a) "not equal to", Jun19 Q17(b)(i) "P(X not= 35)": 0 and 1 were only
       on Normal's TOOLS > Conditions, and Jun19 Q17(a), Nov21 Q18(b) need its Find items: all found by browsing. The
       row above has no room, so a second row, which NORMAL lists second. The label has no letter first (N keeps
       integrate() on page 1), no single letter (X: cexample()), mu, sigma (E6 4B, E6 51 read as K, Q) or "and", so
       the facts go on the lines. NOTEQUAL (No Match before) finds it alone; EQUAL only inside the key word, so it
       lists the row last and keeps dsolve() on page 1.
       Nov20 Q17(a)(i) "is normally distributed ... P(X not= 8)": NORMALLY, the stem's word, listed only the row above.
       Glued to "notequal", so it is found inside the key word and listed last (second under NORMALLY); as a word of its
       own, NORM, NORMA, NORMAL (its first letters) would move this row up above Casio's Norm() rows */
    { "=, \x11: Normal TOOLS", "notequalnormally", SC_TOPIC, 0, 0,
      "Conditions: P(X=a) = 0, P(X\x11" "a) = 1", "Find \xe6\x4b and \xe6\x51; Find x, P, \xe6\x4b or \xe6\x51" },
    /* Jun22 Q18(c): sums given, no data for 1-Variable. Two lines only (popup_message3), so both Sxx forms share one.
       Jun24 Q14(b): sigma, divide by n, as both mark schemes do (400 only; Jun22's 0.265 is root(2.81/40), /39 allowed).
       No "unbiased" key: that is Sxx/(n-1), and no room is left to say so */
    { "Mean, SD from sums", "estimates summarised summary sums sxx standard deviation", SC_TOPIC, 0, 0,
      "\xc2 = \xe5\x51x \xb9 n,  \xe6\x51 = \x86(Sxx \xb9 n)", "Sxx = \xe5\x51(x-\xc2)\xe5\xc2 or \xe5\x51x\xe5\xc2 - (\xe5\x51x)\xe5\xc2 \xb9 n" },
    /* Jun19 Q17(c): "no more than 3 in a batch of 13" never names the binomial. Its count words find the row, and
       line 1 says when it applies (x and n as the form and Conditions name them). The words are only inside a key
       word, glued to "binomial" (its prefixes already find the label): as words of their own they would push Paper
       1/2 commands off N, NO, AT, BA. No atleast (#46's row), independent, number, probability, sample. No room for
       "no more than a: X<=a" or a "How many of n" line beside the location and the Conditions route.
       Nov21 Q11, Jun24 Q15(a)(b), Jun19 Q13(a): "X ~ B(n, p)" and its mean and variance, no other word. MEAN lists the
       row after 1-Variable and the sums row (equal scores keep this order; rmsval() leaves MEAN's page), B fourth.
       No "variance": a key word is found by its first 4 letters, so VARI, VARIA listed this row too, and on the real
       OS (Casio's Variance(), Population Variance) VARIA's frequencies row left the page. Conditions has both, and
       the way back to p. "Mean, variance, assumptions: TOOLS > Conditions" is too wide for one line, so the label
       names the app, as the Normal row's does.
       Nov20 Q18(a): "boxes of 30", "exactly 5", "fewer than 15", "at least 20", the binomial not named: glued to "binomial"
       too, so EXACTLY, FEWERTHAN, BOXES (No Match before) list it, and last: ATLEAST keeps #46's row first, FEWER solve(),
       BOX the Box plot row */
    { "Binomial  Distribution", "assumption binomialnomorethanatmost binomialbatches binomialexactlyfewerthanatleast binomialboxes "
      "distribution mean", SC_TOPIC, 0, 0,
      "x out of n. Its TOOLS > Conditions:", "mean, variance, assumptions" },
    /* Nov21 Q16 "The discrete random variable X has the probability function", Jun23 Q15(b) "the probability
       distribution": the screen for both is Distribution's 9th row, found only by browsing; DISCRETE listed only the
       typed dtable(). DISCRETE now lists this row first, DISTRIBUTI third (after Normal, Binomial). No "Table" in the
       label: TABLE would list it second, and on the real OS (Casio's Table Results) push the "1 = P(A) + P(A')" row off
       TABLE's page, so line 1 names the row. "random", "variable" only inside the key word (RANDOMVARI, No Match before,
       finds it; RANDOM, VARIABLE only add it last). No probability, function: PROBABILIT keeps its page (Casio's
       Probability rows on the real OS), FUNCTION its Paper 1 rows. Two letters: #100's equations, then Simultaneous */
    { "Discrete  Distribution", "discreterandomvariable", SC_TOPIC, 0, 0,
      "Its 9th row, Discrete (Table):", "x and P(X=x) (letters: k, or c and k)" },
    { "Sampling methods", "sample quota stratified systematic opportunity cluster", SC_TOPIC, 0, 0,
      "Statistics, List Editor: TOOLS >", "Sampling (the last row)" },
    /* facts with no screen that shows them without data (Jun23 Q10, Q11). Jun25 Q13: which scatter diagram has
       r = 0.47 needs the sign (rising) and the size (not near 1: scattered), so both ends of the spread are named.
       "scatter" only inside a word: SCATTER finds the row, SC and SCA keep vangle() first. No diagram, product,
       moment, coefficient, positive, negative: they lead to Paper 1/2 routes. Jun19 Q10 picks moderate or strong for
       crosses in a line: "strong" beside the picture it names (the 2-Variable Comment's word for |r| >= 0.7). "Near"
       stays: without it only r = 1 or -1 would read as strong. No room for moderate's 0.4 */
    { "Correlation r (pmcc)", "pmccscatter", SC_TOPIC, 0, 0,
      "r is -1 to 1 only; r>0: rise, r<0: fall", "Near 1, -1: strong (line); 0: scattered" },
    /* Jun19 Q14(b): 14 with back trouble and 38 with stress among 50 teachers can't be exclusive. That turns on what
       0 means: nobody in both (the counts row's "number in both"), so 14 + 38 = 52 people, more than the 50 */
    { "Mutually exclusive", "", SC_TOPIC, 0, 0,
      "P(A and B) = 0: none in both", "P(A or B) = P(A) + P(B)" },
    /* Jun19 Q14(a)(iii): the Low column adds to 65 (a teacher can have several issues or none), the stem says 50
       teachers: "everyone", as the counts row's total (120, not 114). Jun23 Q13(b): both bronze given at least one;
       every both-bronze pick is also an at-least-one pick, so the top is P(both), not BOTH's product (0.04, not
       0.04 x 0.36). Line 2 is line 1 again in those words */
    { "Conditional: P(A given B)", "", SC_TOPIC, 0, 0,
      "P(A given B) = P(A and B)\xb9P(B)", "= A that are also B \xb9 everyone in B" },
    /* Jun22 Q16(c), Q18(b)(iii). "Independent" in the label, not the keys: INDEPENDE lists this row first and
       binterm() (Paper 1's "term independent of x") next. No "Both:" on the rule: BOTH also finds this row for
       "A or B or both", where multiplying is wrong.
       Jun19 Q13(c)(i): "at least 5 times on each of the 5 days" is the day's 0.745 multiplied five times (0.229), so
       the rule goes on past two events and EACH finds it. "each" only inside a key word, after "both" (B..BOTH find
       the row as before): as a word of its own, EA would list the row first and push linmodel() off page 1. No
       "every" (Jun22 Q15's every 100th: sampling), "consecutive" (Paper 1/2's integers, terms) or "day" */
    { "Independent events", "botheach", SC_TOPIC, 0, 0,
      "P(A and B) = P(A) \xa9 P(B), and so on", "If not equal: not independent" },
    /* Jun22 Q18(d): x_statnotes' Compare words (C_AVG, C_VAR) without the two data lists they need. "Bigger"
       says which group goes where; no "range" on the line: the mark scheme refuses a comparison that has it.
       Nov20 Q12(a): a box plot has no mean or SD, and that mark scheme takes the median and IQR (or range) only: Med is
       the Box plot row's word, and Q3-Q1 gives the IQR from the plot. "spread" is that question's word (Jun22, Jun24
       and Jun25 take it too); "or median" is too wide. "central tendency" only inside a key word: TENDENCY (No Match
       before) finds the row, CENTRAL lists it after circle() and circle3() */
    { "Compare two groups", "comparison comparecentraltendency varied variation spread consistent average", SC_TOPIC, 0, 0,
      "Bigger mean/Med: higher on average", "Bigger SD/IQR (Q3-Q1): more spread" },
    /* Jun22 Q12: a box plot's shape, x_statnotes' skew rule (C_SKP, C_SKN, C_SKS) without the data. The label
       names all five lines: told only Q1, Med, Q3, a novice can take them as the first three numbers */
    { "Box plot: min, Q1, Med, Q3, max", "skewed skewness symmetrical whisker shape boxplot", SC_TOPIC, 0, 0,
      "Q3-Med > Med-Q1: positive skew", "<: negative skew, =: symmetrical" },
    /* Jun22 Q15(a): "identify the population". It names the list the sample is taken from, so the answer has the
       question's list in it: the mark scheme needs "adults on the electoral register", not "adults in the town" */
    { "Population (census: all of it)", "frame", SC_TOPIC, 0, 0,
      "Whole group the sample is from:", "all ___ on the list (sampling frame)" },
    /* Jun22 Q16(b)(i), (c): a table of counts gives no P(C) until it is divided by the total; with the Independent
       events row this makes 153/240 x 45/240 against 21/240. "both" names the table's "C and T" column.
       Jun25 Q19(b): on a Venn diagram P(X) is every number inside circle X (0.27 + 0.11 = 0.38): "all of A". Not
       "whole circle": Jun22's "cat only" is one region (101, not 153); not "added up": on Jun22's table C is 153.
       Jun19 Q14: a teacher can have several issues or none, so the table adds to 114, not the 120 teachers (Jun22's to
       386, not 240): the total counts everyone once. "number in" goes to make room (line 2 has none); "total" stays,
       so a table or Venn of probabilities still takes 1 from the "1 = P(A) + P(A')" row */
    { "Probability from counts (table)", "chosen random total", SC_TOPIC, 0, 0,
      "P(A) = all of A \xb9 total (everyone)", "P(A and B) = number in both \xb9 total" },
    /* Jun23 Q13: two coins, put back. "At least one" is 1 - none, "same type" is the two "both" cases added, and the
       coin put back is why both A is P(A) x P(A) (the mark scheme's 0.2 x 0.2): 0.04 + 0.64 = 0.68, 1 - 0.64 = 0.36.
       Three facts, two lines: the at-least rule goes in the label, which still starts "At least 1" (A, AT, LEAST keep
       it where it was); "Put back" stays on the product, which is wrong for picks not put back. Keys: the phrases
       typed without spaces (search takes letters only). "1", and no "one", "no" or "both" as words: ONE stays the
       "one-to-one" route to inverse() (Paper 1/2), NO and BOTH keep their pages. REPLACE was the critique's word;
       BACK (the question's) finds it only inside "putback", so PLACES keeps Casio's decimal places row */
    { "At least 1 = 1 - P(none); same type", "atleast sametype replace replacement putback", SC_TOPIC, 0, 0,
      "Same type: P(both A) + P(both B)", "Put back: P(both A) = P(A) \xa9 P(A)" },
    /* Nov20 Q13(c): "three different teachers", 109 of 200 secondary: picks kept out, so 109/200 x 108/199 x 107/198
       (the mark scheme refuses (109/200)^3, the put-back line's). After the row above, so equal scores keep it and the
       counts row first (CHOSEN: counts, then this). The label starts with a digit and has no "not", "back", "different"
       or "ones": they would push integrate() (N), implicit() (DIFFEREN) and paramdiff() (DIFFERENT) off page 1, and
       list it above fnrange() (NOT), the put-back row (BACK) and leastn() (ONE). "different" goes on line 1, with what
       a and n are; three factors, so the third pick is not left to the dots. No "notputback" key: PUT BACK would lose
       the put-back row */
    { "2+ picks without replacement", "chosen withoutreplacement", SC_TOPIC, 0, 0,
      "Different ones, a of n are A: P(all A)", "= a\xb9n \xa9 (a-1)\xb9(n-1) \xa9 (a-2)\xb9(n-2)..." },
    /* Jun24 Q13, Q18(a): (A u C) n B, P[(G n H)'], P(H | G') give no word to search. Casio's own cap and cup (E6 C4,
       E6 C3), as the paper prints them; in words they lead to the counts and Conditional rows (0.79, 7/61). No
       intersection, not, set, notation (vmeet(), fnrange(): Paper 1/2) or region (binomtest()) in the keys, and no
       shaded, diagram (Paper 1/2's area questions). "events" only inside a word: EVENT finds it after Independent
       events, and EVEN (Paper 1's odd/even proofs) keeps nproof() above it */
    { "\xe6\xc4 \xe6\xc3 ' |  Venn symbols", "union complement probabilityevents", SC_TOPIC, 0, 0,
      "A\xe6\xc4" "B: A and B (both);  A\xe6\xc3" "B: A or B", "A': not A;  P(A|B): P(A given B)" },
    /* Nov21 Q14: P(A n B) = 0.1, P(A' n B') = 0.2, P(B) = 2P(A), find P(A). Mutually exclusive's "P(A or B) = P(A) + P(B)"
       is only the P(A and B) = 0 case; nothing said "neither". Line 2 is written to put the given in: 1 - 0.2 = 0.8 =
       P(A) + 2P(A) - 0.1. The cup first: a letter first (P, A, N, E) would list it above Paper 1 commands. "events" only
       inside a key word, as the Venn row: EVENTS lists it third, EVEN keeps nproof() second. No "and" or "not" in the
       label (AND, NOT: Paper 1/2 pages); its "or" lists it first for OR, whose rows only have "or" inside their names */
    { "\xe6\xc3: P(A or B), neither", "neither union addition twoevents", SC_TOPIC, 0, 0,
      "P(A or B) = P(A) + P(B) - P(A and B)", "P(A or B) = 1 - P(A' and B'): neither" },
    /* Jun24 Q12: a frequency table typed as data gives IQR 4 (a printed wrong choice), not 3. Casio's Setup row and
       choice by name; the 1-Variable row above it says "data in List 1". The label starts with a digit: "Frequency"
       first would top F (factor(), fnrange(): Paper 1). "interquartile" only inside a word: INTERQUART, QUARTILE list
       it after 1-Variable, and IN..INTER (integrate(), binterm(), fnrange() on the way) keep their page */
    { "1-Variable: frequencies in List 2", "frequency iqrinterquartile iqr", SC_TOPIC, 0, 0,
      "Setup tab: 1Var Freq > List > 2,", "then Results tab: TOOLS > Comment" },
    /* Jun24 Q18: a table of probabilities read with the counts row needs its total, 1, and (a)(ii)'s 1 - 0.21 needs
       P(A') = 1 - P(A). No room on the counts or Venn rows. The label starts with a digit and "table" is only inside
       a word: PROBABILIT, TABLE list it third, and P, PR, PRO, TA (partfrac(), Show That, statpts(): Paper 1) keep
       their page. Jun25 Q19: a Venn diagram of probabilities adds to 1 too (a Venn of counts adds to the total, so
       "Probabilities" leads the line) */
    { "1 = P(A) + P(A')", "probabilitytable", SC_TOPIC, 0, 0,
      "Probabilities (table, Venn) add to 1,", "so P(A') = P(not A) = 1 - P(A)" },
    /* Jun25 Q16: a histogram with no scale (340 people; how many from 3 to 5 km, 340 x 19 / 34 = 190; why only an
       estimate; the skew; why density). SC_SAY, not SC_TOPIC: listed after the commands, so H (showthat(), factorthm()),
       DEN, FR, G, N, TO, W keep their page; nothing else matches HISTOGRAM, WIDTH, GROUPED, so the rows still come first.
       No area, estimate, interval, range (Paper 1/2 routes, the sums row), and no "class": CLA would list it above
       Maclaurin Expansions. With no scale, "area" gives the novice nothing to measure: the grid squares inside the bars
       are the mark scheme's own unit (34 in all, 19 from 3 to 5 km); "squares" alone could mean the whole grid column */
    { "Histogram: frequency density", "widths skewed skewness", SC_SAY, 0, 0,
      "Used as the class widths differ", "Long tail on the left: negative skew" },
    { "Histogram: number from a to b", "grouped", SC_SAY, 0, 0,
      "= total \xa9 bar squares a to b \xb9 all", "An estimate: exact values unknown" },
    /* V1SOLVE: Solve a Question, by the words a question has about itself (its type's words are its own search's:
       catalog_solve_pick); last, so no row before it moves */
    { "Solve a Question", "question questions exam", SC_SOLVE, 0, 0, 0, 0 },
    /* V1ONB: the welcome tour again (onboard.c), by its own words only (as Solve a Question: no other
       row's words find it); last, so no row before it moves. Not "help" or "new" (opt1test's corpus types
       them, "new" on the way to NEWTON: every list there stays main's), nor "started" (its stem is
       STARTING's: "starting value"); "getting started" finds it by GETTING */
    { "Welcome Tour", "welcome tour getting introduction intro onboarding tutorial guide", SC_TOUR, 0, 0, 0, 0 },
    /* V110SLIDER: Casio's Modify, with a slider for each letter and the transformation in words; last, so no row
       before it moves. Not "transformation", "translation" or "stretch": those find Transformation (Function tab),
       the tool for a question's two graphs */
    { "Sliders  Modify", "slider sliders modify animate", SC_SAY, 0, 0,
      "Graph&Table, Graph tab: TOOLS >", "Modify (a, b, c in y=)" },
    /* V110IMPLICIT: a circle, any relation in x and y, an inequality's region: typed whole in a Function tab row;
       last, so no row before it moves. Not "region" or "shaded" (Area's: "area of the shaded region") */
    { "Circle, Inequality  Function tab", "circle circles ellipse implicit relation inequality inequalities", SC_SAY, 0, 0,
      "Graph&Table, Function tab: type", "x\xe5\xc2+y\xe5\xc2=9, = SHIFT (, < CATALOG" },
    /* V110LEARN: Database > Formulae: AQA's formulae, what must be known, the unit circle, the exact values;
       last, so no row before it moves. Keys only, every word of the query one of them and one a lead word (before
       the |): "values", "circle", "iterative formula" keep the rows they had first (opt1test's novice keys) */
    { "Formulae  Database", "formula formulae formulas booklet|sheet", SC_LEARN, 0, 0, 0, 0 },
    { "Must Know  Formulae", "must learn memorise memorize remember|know heart formula formulae formulas", SC_LEARN, 2, 0, 0, 0 },
    { "GCSE Formulae  Database", "gcse|formula formulae formulas sheet", SC_LEARN, 3, 0, 0, 0 },
    { "Unit Circle  Database", "unit cast|circle diagram quadrant quadrants", SC_LEARN, 4, 0, 0, 0 },
    { "Exact Values  Database", "values value|exact table special angle angles", SC_LEARN, 5, 0, 0, 0 },
    /* V110FILES: tables both ways: saved as CSV into My files (the computer's installer copies them over), opened again.
       Last: every entry before keeps its id (opt1test's lists are main's with these two taken out) */
    { "Save as CSV  My files", "csv save export file files computer laptop pc excel copy transfer usb", SC_SAY, 0, 0,
      "Lists, matrices, sheets, tables:", "TOOLS > CSV > Save As > My files" },
    { "Open a CSV  My files", "csv open load import file files computer", SC_SAY, 0, 0,
      "Database > My files opens it;", "TOOLS > CSV > Load reads it in" },
};
_Static_assert(sizeof screens / sizeof *screens == CAT_SCREENS, "CAT_SCREENS: the number of rows");
#else
#define screens ((cat_screen_t const *)*(void const *const *)tables_get(TAB_CATALOG))
#endif
#endif
