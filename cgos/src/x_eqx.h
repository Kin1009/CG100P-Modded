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

/* HOMES2 (CG100+ extras only). Calculate > Vector tab > TOOLS > Lines & Planes: the five setups */
bool xq_vectors(void (*behind)(void));
/* Equation > Polynomial > TOOLS: tool 0 Divide, 1 Factor Theorem, 2 Root Patterns, on the editor's
   coefficients c[0..deg] (highest power first) */
#include "eval.h"
bool xq_poly(int tool, value_t const *c, int deg, void (*behind)(void));
/* Calculate > Matrix > TOOLS > With Letters: the determinant or inverse of cells ("((a,b),(c,d))"),
   Mat name; grid: the cells as shown (the Working's first row). True: HOME */
bool xq_matrix(bool inverse, char name, char const *cells, expr_t const *grid, void (*behind)(void));

#endif
