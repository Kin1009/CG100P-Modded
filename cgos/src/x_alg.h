/* CG100+ (EDXALG): the algebra questions Edexcel's Paper 1 and 2 ask that no tool did (x_alg.c): Solve a
   Question's types for them. Each works its own lines (cas_work) and hands them over part by part. */
#ifndef X_ALG_H
#define X_ALG_H

#include "cas.h"
#include <stdbool.h>
#include <stdint.h>

/* where the parts go (x_solve.c) */
typedef struct {
    void (*head)(char const *t);            /* the lines so far are done; a part starts: its blue heading */
    void (*ans)(char const *lab, cx v);     /* an answer row of the part */
    void (*say)(char const *t);             /* an answer in words */
} xa_out_t;

enum { XA_IMAGE, XA_FUNC, XA_FIT, XA_CROSS, XA_TERMS, XA_RECUR, XA_LOGS, XA_PROOF, XA_N };

/* form t from its fields (a[i]: field i as typed, "" when empty; ch[i]: a choice's option). false: *why and *field */
bool xa_solve(int t, char const (*a)[200], uint8_t const *ch, xa_out_t const *o, char const **why, int *field);
/* field i's name where it depends on a choice, or NULL */
char const *xa_field_name(int t, int i, uint8_t const *ch);
#endif
