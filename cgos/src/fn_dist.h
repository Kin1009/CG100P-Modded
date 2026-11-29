/* What the Distribution commands (fn_dist.c) leave for the rest of the OS */
#ifndef FN_DIST_H
#define FN_DIST_H

#include <stdbool.h>

/* The result variables (Catalog > Variable Data > Distribution) */
enum { DV_P, DV_XINV, DV_X1INVN, DV_X2INVN, DV_ZLOW, DV_ZUP, DV_TLOW, DV_TUP,
       DV_XINV2,        /* *xInv */
       DV_COUNT };
extern double dist_vars[DV_COUNT];

/* A discrete inverse whose answer changes when p is one unit of its last
   digit smaller. Clear before a line, show after it if pending. */
typedef struct { bool pending; double area, unit, x, x2; } dist_warn_t;
extern dist_warn_t dist_warn;

/* The OS's own name for a command's error ("Out of Domain") given
   ev_reason, or NULL: ev_message() applies then */
char const *dist_error_name(char const *reason);

#endif
