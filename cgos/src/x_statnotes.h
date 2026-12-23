/* CG100+ (STW1): statistics sentences, the lines of a statistics answer that are
   words, offered on the screen that made the numbers (extras only, os_extras):
   Distribution > Tools > Conditions (PG08), a test or interval's Results > Tools >
   Assumptions (PG08), Statistics' calculation Results > Tools > Comment (PG17),
   the List Editor's Tools > Sampling (PG11) and the Hypothesis Test form's
   Tools > Which Test? (PG13). Each shows a numbered list in the Working viewer
   (working_view, calc.c); ___ is a blank the student fills with the context. */
#pragma once
#include <stdbool.h>
#include "coldstr.h"

/* a test or interval's numbers (stattests.c): kind is SK_* */
typedef struct {
    int kind;
    double p0, x1, n1, x2, n2, mu0, sigma, level, clevel;
    bool pooled;
} sn_test_t;

/* This file's code is in its pack with its text (LATE_CODE, coldstr.h): only called through this table, by the functions below */
typedef struct {
    void (*dist_conditions)(int d, double const *p, double lo, double hi, bool range);
    void (*test_assumptions)(sn_test_t const *t);
    void (*comment)(int ctype, int xl, int yl, int fl, void (*behind)(void));
    void (*sampling)(int col, void (*behind)(void));
    void (*which_test)(void (*behind)(void));
} sn_notes_t;
extern sn_notes_t const sn_notes;

/* d: D_* (distmath.h); p: the form's parameters; lo, hi: Lower and Upper when range */
static inline void sn_dist_conditions(int d, double const *p, double lo, double hi, bool range) { LATE(notes); sn_notes.dist_conditions(d, p, lo, hi, range); }
static inline void sn_test_assumptions(sn_test_t const *t) { LATE(notes); sn_notes.test_assumptions(t); }
/* ctype: stat.c's C_1VAR (0), C_2VAR (1) or 2 + REG_*; the calculation's lists */
static inline void sn_comment(int ctype, int xl, int yl, int fl, void (*behind)(void)) { LATE(notes); sn_notes.comment(ctype, xl, yl, fl, behind); }
/* col: the list under the cursor */
static inline void sn_sampling(int col, void (*behind)(void)) { LATE(notes); sn_notes.sampling(col, behind); }
static inline void sn_which_test(void (*behind)(void)) { LATE(notes); sn_notes.which_test(behind); }
