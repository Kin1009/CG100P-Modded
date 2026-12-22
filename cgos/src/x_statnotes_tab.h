/* CG100+: the statistics sentences (x_statnotes.c). V110G3D: a file of its own, so that the calculator's build can keep
   them deflated (tables.h); the simulator has them as they are written. */
#ifndef X_STATNOTES_TAB_H
#define X_STATNOTES_TAB_H
#include "tables.h"

#define MU "\xe6\x4b"
#define SG "\xe6\x51"
#define XB "\xc2"
#define SQ "\xe5\xc2"
#define LE "\x10"
#define GE "\x12"
#define NE "\x11"
#define H0 "H\xe5\xd0"
#define H1 "H\xe5\xd1"
#define RHO "\xe6\x50"
#define TM "\xa9"
#define DV "\xb9"
#define RT "\x86"

//--- The sentences ------------------------------------------------------------------

#define NOTES(X) \
    X(HD_GIVEN,  "#In the question:") \
    X(HD_ASSUME, "#Assume (say it in context):") \
    X(HD_FAIL,   "#Why it may not hold:") \
    X(HD_NUM,    "#Numbers:") \
    X(HD_DATA,   "#Statistics' last data:") \
    X(HD_CHECK,  "#Check:") \
    X(HD_LEVEL,  "#Significance level:") \
    X(HD_CLEVEL, "#Confidence level:") \
    /* PG08 Binomial */ \
    X(B_FIXED,   "A fixed number of trials, n=%1") \
    X(B_TWO,     "Each trial: ___ or not ___") \
    X(B_INDEP,   "One ___ is independent of another") \
    X(B_CONST,   "P(___) stays %1 from trial to trial") \
    X(B_FAIL1,   "One ___ may affect the next") \
    X(B_FAIL2,   "P(___) may change, e.g. over time") \
    X(B_MEAN,    "Mean np=%1" TM "%2=%3") \
    X(B_VAR,     "Variance np(1-p)=%1" TM "%2" TM "%3=%4") \
    X(B_BACK,    "+So 1-p=variance" DV "mean, p=1-variance" DV "mean") \
    X(B_SD,      "Standard deviation " RT "(np(1-p))=" RT "%1=%2") \
    X(B_POIS,    "n large, p small, so Po(%1) approximates it") \
    X(B_NORM,    "np>5 and n(1-p)>5, so N(%1, %2) approximates it (continuity correction)") \
    X(B_DM,      "np=%1, " XB "=%2: %3") \
    X(B_DV,      "np(1-p)=%1, s" SQ "=%2: %3") \
    X(B_DFITY,   "Both close, so B(%1, %2) may be suitable") \
    X(B_DFITN,   "Not both close, so B(%1, %2) may not be suitable") \
    /* PG08 Poisson */ \
    X(P_RIA,     "___ occur randomly, independently and at a uniform average rate") \
    X(P_RATE,    "Rate %1 per ___; in t ___: Po(%1t)") \
    X(P_FAIL1,   "___ may come in clusters (not independent)") \
    X(P_FAIL2,   "The rate may vary, e.g. with the time of day") \
    X(P_MV,      "Mean = variance = %1") \
    X(P_DMV,     XB "=%1, s" SQ "=%2: %3") \
    X(P_FITY,    "Mean close to variance, so Poisson may be suitable") \
    X(P_FITN,    "Mean not close to variance, so Poisson may not be suitable") \
    /* PG08 Normal */ \
    X(N_CONT,    "___ is continuous") \
    X(N_SYM,     "Symmetrical about " MU "=%1: mean = median") \
    X(N_INFL,    "Points of inflection: %1 and %2, at " MU "-" SG " and " MU "+" SG " (the steepest points)") \
    X(N_2S,      "About 95% within 2" SG " of " MU ": %1 to %2") \
    X(N_3S,      "Nearly all within 3" SG " of " MU ": %1 to %2") \
    X(N_NEG,     MU "-3" SG "<0: P(X<0)=%1; not suitable if ___ cannot be negative") \
    X(N_EQ,      "P(X=a)=0 and P(X" NE "a)=1, so P(X<a)=P(X" LE "a)") \
    X(N_LO,      "Lower %1 is %2" SG " below " MU) \
    X(N_HI,      "Upper %1 is %2" SG " above " MU) \
    X(N_RANGE,   "P(%1<X<%2)=%3") \
    X(N_R95,     "About 2" SG " each side, about 95% inside, so Normal may be suitable") \
    X(N_R3,      "Beyond 3" SG ", so Normal may not be suitable") \
    X(N_DS,      "+" XB "=%1, s=%2, min=%3, max=%4") \
    X(N_DZ,      "min is %1s below " XB ", max is %2s above") \
    X(N_D2,      XB "-2s to " XB "+2s: %1 to %2") \
    X(N_D3,      XB "-3s to " XB "+3s: %1 to %2") \
    X(N_DNEG,    XB "-%1s<0 but no value is negative: a Normal model gives impossible negative values") \
    X(N_DFITY,   "min and max within " XB "-3s to " XB "+3s, so Normal may be suitable") \
    X(N_DFITN,   "%1 is outside " XB "-3s to " XB "+3s, so Normal may not be suitable") \
    X(N_DMED,    "Mean %1, median %2: %3") \
    /* PG08 Geometric */ \
    X(G_UNTIL,   "Trials repeated until the first ___") \
    X(G_INDEP,   "One trial is independent of another") \
    X(G_CONST,   "P(___) stays %1 every trial") \
    X(G_FAIL,    "___ may learn from a failure, so p changes") \
    X(G_MEAN,    "Mean 1/p=%1") \
    X(G_MODE,    "P(X=1)=p is the largest: the mode is 1") \
    /* PG08 tests and intervals */ \
    X(T_RAND,    "A random sample of ___") \
    X(T_RAND2,   "Two independent random samples of ___") \
    X(T_PAIRS,   "A random sample of pairs") \
    X(T_SIGK,    SG " known: " SG "=%1") \
    X(T_POPN,    "The population of ___ is Normal") \
    X(T_POPN2,   "Both populations are Normal") \
    X(T_CLT,     "Or n large, so " XB " is approximately Normal (Central Limit Theorem)") \
    X(T_TSMALL,  SG " unknown and n small: s is used, so t, not z") \
    X(T_WILC,    "Not Normal? Use a Wilcoxon test (median)") \
    X(T_EQV,     "Pooled: the two population variances are equal") \
    X(T_ADD,     "Independent, so the variances add") \
    X(T_PIND,    "Each ___ independent, with the same P(___)") \
    X(T_NP,      "np=%1, n(1-p)=%2") \
    X(T_NPY,     "Both >5: the Normal approximation is fine") \
    X(T_NPN,     "Not both >5: use a binomial test instead") \
    X(T_BIV,     "Population bivariate Normal: scatter roughly elliptical") \
    X(T_SPEAR,   "Not elliptical: use Spearman's rank (association)") \
    X(T_CAUSE,   "Correlation does not show causation") \
    X(T_EXP5,    "Every expected frequency " GE "5; pool cells if not") \
    X(T_DFG,     "df = cells - 1 - parameters estimated") \
    X(T_DFT,     "df = (rows - 1)(columns - 1)") \
    X(T_OBSI,    "Observations independent") \
    X(T_ANOVA,   "Each population Normal, with equal variances") \
    X(T_POP,     "Write 'population', not 'data'") \
    X(T_LEVEL,   "%1%: a %1% chance of rejecting " H0 " when it is true (in error)") \
    X(T_INTV,    "%1% of intervals made this way contain the true value") \
    X(HD_OTHER,  "#If a different sample were used:") \
    X(T_OTHER,   "Its " XB " (sample mean) would likely be different, so the result could be different: a claim of the same result is not valid") \
    /* PG17 comments */ \
    X(HD_CENT,   "#Centre, spread and shape:") \
    X(C_CENT,    "Mean %1, median %2") \
    X(C_SPREAD,  "s=%1, IQR=Q3-Q1=%3-%4=%2") \
    /* "find the variance": sigma^2 first, AQA divides by n (Jun24 Q14(b) MS); both are Results' sigmax and sx squared */ \
    X(C_VARI,    "Variance: " SG SQ "=%1 (" DV "n), s" SQ "=%2 (" DV "(n-1))") \
    X(C_SKP,     "Q3-Med=%1 > Med-Q1=%2: positive skew") \
    X(C_SKN,     "Q3-Med=%1 < Med-Q1=%2: negative skew") \
    X(C_SKS,     "Q3-Med=%1, Med-Q1=%2: roughly symmetrical") \
    X(C_ROBUST,  "With outliers or skew, use the median and IQR") \
    X(HD_OUT1,   "#Outliers, 1.5" TM "IQR from the quartiles:") \
    X(C_F1,      "Q1-1.5" TM "IQR=%1, Q3+1.5" TM "IQR=%2") \
    X(HD_OUT2,   "#Outliers, 2 standard deviations:") \
    X(C_F2,      XB "-2s=%1, " XB "+2s=%2") \
    X(C_OUT,     "%1 is an outlier (%2)") \
    /* "192 is the only outlier", with both limits on the line before (Nov21 Q13(a)(ii) R1F) */ \
    X(C_OUT1,    "%1 is the only outlier (%2)") \
    X(C_NOOUT,   "No outliers") \
    X(C_ACT,     "Check an outlier: remove it if an error, keep it if a real value") \
    X(C_WITHOUT, "Without %1: " XB " %2 to %3, s %4 to %5") \
    X(C_BEFORE,  "+Before: n=%1, " XB "=%2, s=%3") \
    X(C_AFTER,   "+After: n=%1, " XB "=%2, s=%3") \
    X(C_MEDCH,   "+Median %1 to %2, IQR %3 to %4") \
    X(C_MEANCH,  "The mean %1: %2 was %3 the mean") \
    X(C_SDCH,    "s %1: %2 was %3 from the mean than s") \
    X(C_AVG,     "On average ___ (%1) are higher than ___ (%2): mean %3 > %4") \
    X(C_SAME,    "About the same on average: mean %1 and %2") \
    X(C_VAR,     "___ (%1) are more varied: s %2 > %3") \
    X(C_CONS,    "___ (%1) are more consistent") \
    X(C_SSAME,   "About the same spread: s %1 and %2") \
    X(C_NOTR,    "Compare s, not the range") \
    X(C_STR,     "%1 correlation") \
    X(C_TREND,   "As x increases, y tends to %1") \
    X(C_CAUSE,   "Correlation does not show causation: it may be due to another factor") \
    X(C_SMALL,   "Only a small sample of %1: hard to reach a conclusion") \
    X(C_RLIM,    "r is between -1 and 1; |r|>1 is impossible") \
    X(C_INTERP,  "Predict only for x from %1 to %2; outside is extrapolation, unreliable") \
    X(C_YONX,    "y on x line: predict y from x, not x from y") \
    /* PG11 sampling and design */ \
    X(HD_METHOD, "#Method:") \
    X(HD_RLIST,  "#Random, no repeats (RanInt#):") \
    X(HD_DEF,    "#Definitions:") \
    X(HD_DESIGN, "#Design:") \
    X(HD_FLAW,   "#Flaws to look for:") \
    X(S_NUM,     "Number the ___ from 1 to %1") \
    X(S_RAN,     "Generate random integers from 1 to %1 on a calculator") \
    X(S_REP,     "Ignore repeats; go on until %1 different numbers") \
    X(S_SEL,     "Select the ___ with those numbers") \
    X(S_ADV,     "Advantage: %1") \
    X(S_DIS,     "Disadvantage: %1") \
    X(S_K,       "k = %1/%2 = %3") \
    X(S_KR,      "k = %1/%2 = %3, so use %4") \
    X(S_START,   "Random start from 1 to %1: %2") \
    X(S_EVERY,   "Then every %1th ___: %2") \
    X(S_STRATA,  "+Strata (List): %1 (N=%2)") \
    X(S_SIZE,    "+%1" TM "%2/%3=%4, take %5") \
    X(S_ADD,     "Rounded so they add to %1") \
    X(S_EACH,    "A simple random sample of that size from each stratum") \
    X(S_DSRS,    "Simple random: every sample of size n is equally likely") \
    X(S_DSYS,    "Systematic: every kth from a list, random start") \
    X(S_DSTR,    "Stratified: each group sampled in proportion to its size") \
    X(S_DQUO,    "Quota: an interviewer picks ___ until each group's quota is filled") \
    X(S_DOPP,    "Opportunity: the ___ available at the time") \
    X(S_DCLU,    "Cluster: some groups chosen at random, the ___ in them used") \
    X(S_CENS1,   "Not a census: testing destroys the ___, none left to sell") \
    X(S_CENS2,   "Not a census: it would take too long and cost too much") \
    X(S_WHYR,    "Random: avoids unsuspected sources of bias, allows valid inference about the population") \
    X(S_NOTRB,   "Say why: 'reduces bias' alone is not enough") \
    X(S_GOOD,    "The sample should be random, unbiased and representative of the population") \
    X(S_FIRST,   "The first n on a list: not random, may not be representative") \
    X(S_SMALL,   "Too small: results vary a lot; a larger sample gives better estimates") \
    X(S_PAIR,    "Paired: each ___ measured twice, so differences between ___ cancel out") \
    X(S_FL1,     "No indication the sample is random") \
    X(S_FL2,     "___ from one place may not represent all ___") \
    X(S_FL3,     "Results may not be independent (e.g. the same teaching)") \
    X(S_FL4,     "The sample size is too small") \
    X(S_OUTL,    "Outlier: check it; remove it if an error, keep it if real") \
    /* PG13 which test: AQA 7357's three (O1-O3) */ \
    X(W_BIN,     "On this form: Tools > Binomial Test") \
    X(W_Z,       "On this form: 2nd row > Z Test > 1-Sample Z Test") \
    X(W_ZVAR,    "Data: Variable; " SG " = standard deviation = " RT "variance") \
    X(W_R,       "Compare the r given with the critical value given: nothing to calculate") \
    /* the comparison as the mark scheme writes it (-0.45 < -0.2787), the sign per H1; no plus-minus glyph is drawn \
       anywhere, so "either"; a comma between the comparisons, where the viewer wraps first */ \
    X(W_RDEC,    "r < -(critical value) for " H1 ": " RHO "<0, r > critical value for " RHO ">0, either for " RHO NE "0, or p < level: reject " H0 ": " RHO "=0") \
    /* the tail beside each H1, the words of AQA's table rows (a 5% under 1-tailed and under 2-tailed, Jun19 Q15); \
       each after a comma, as the viewer wraps before a "-" sooner than at a space ("(2" / "-tailed)") */ \
    X(W_RH1,     H1 ": " RHO "<0 if it says negative (1-tailed), " RHO ">0 positive (1-tailed), " RHO NE "0 any correlation (2-tailed)") \
    /* binomtest.c test_conclusion(TC_CORR)'s words and stattests.c's Reject lines, so both routes \
       say the same: keep them in step (copied, so this file needs nothing of binomtest.c) */ \
    X(W_RYES,    "Reject " H0 ": Sufficient evidence at the __%% level to suggest a negative (positive) correlation between ___ and ___") \
    X(W_RNO,     "Do not reject " H0 ": Insufficient evidence at the __%% level to suggest a negative (positive) correlation between ___ and ___")

#define X_ID(id, s) id,
enum { NOTES(X_ID) N_NOTES };
#define X_STR(id, s) s,
#ifndef TABLES_PACKED
static char const *const tpl[N_NOTES] = { NOTES(X_STR) };
#else
#define tpl ((char const *const *)*(void const *const *)tables_get(TAB_NOTES))
#endif
#endif
