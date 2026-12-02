/* CG100+ (TPL1): extra types in the Equation app's Type list, below Casio's
   Simultaneous / Polynomial / Solver (CG100+ extras only). */
#ifndef X_EQX_H
#define X_EQX_H

#include <stdbool.h>

#define XQ_NTYPES 4         /* Trig Solve, Simultaneous (Curves), Circle, Numerical Methods */

char const *xq_type_name(int k);
/* the type's picture at the right of its row (x, y: the row's corner) */
void xq_type_icon(int k, int x, int y, bool lit);
/* type k chosen on the Type list (behind: that list). True: HOME */
bool xq_run(int k, void (*behind)(void));

#endif
