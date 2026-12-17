/* CG100+ (V1SOLVE): Solve a Question. A question type picked by the question's own words (Calculate >
   TOOLS > Solve a Question, or the search), its givens typed in a setup form (x_eqx.c, sforms[]), and
   the whole worked solution: part by part, (a), (b), (c) in mark-scheme order, each part able to use
   the one before it. No new maths: each part is one of CG100+'s own tools (cas_line's commands, the
   Formula Solver's engine, distmath), and so giac behind them in a giac build. */
#ifndef X_SOLVE_H
#define X_SOLVE_H

#include "math2d.h"
#include "cas.h"
#include <stdbool.h>
#include <stdint.h>

/* the question types, in the order of the list (catalog.c's SC_SOLVE rows and x_eqx.c's sforms[]) */
enum { XS_STAT, XS_TANGENT, XS_AREA, XS_TRIG, XS_PFRAC, XS_BINOM, XS_PARTS, XS_SUBST, XS_ROOT, XS_VECT,
       XS_BTEST, XS_NTEST, XS_COND, XS_NORMAL,
       XS_SUVAT, XS_SLOPE, XS_MOMENTS, XS_PROJ, XS_N };

/* where a solution goes (x_eqx.c's Result tab) */
typedef struct {
    void (*value)(char const *lab, cx v);           /* an answer row: its label and value (exact, and its decimal) */
    void (*shown)(char const *lab, expr_t *e);     /* lab NULL: e is a text row (no decimal) */      /* an answer row as shown (e is taken; NULL: lab alone, a line of text) */
    void (*line)(expr_t *e, bool blue);             /* a Working row (taken); blue: a part's heading */
} xs_sink_t;

/* type t from its fields: a[i] field i as the commands read it ("" when empty), ch[i] a choice's option.
   true: the solution went to s. false: *why says why (a Casio error title in *title), *field the field
   to light (-1: none) */
bool xs_solve(int t, char const (*a)[200], uint8_t const *ch, xs_sink_t const *s,
              char const **title, char const **why, int *field);

#endif
