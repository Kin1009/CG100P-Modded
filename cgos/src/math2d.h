/* CG100+: 2D maths input (Casio's Math I/O): an expression tree with a
   cursor, laid out and drawn like the real Calculate. */
#ifndef MATH2D_H
#define MATH2D_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { IT_CHAR, IT_FRAC, IT_SQRT, IT_POW } itemkind_t;

typedef struct expr expr_t;

typedef struct {
    uint8_t kind;
    uint16_t code;          /* IT_CHAR: Casio code (one byte, or lead << 8 | second) */
    expr_t *a, *b;          /* slots: FRAC a = numerator, b = denominator; SQRT/POW a */
} item_t;

struct expr {
    int n, cap;
    item_t *it;
    expr_t *parent;         /* NULL for a line */
    int parent_item;        /* index of the template in the parent */
    bool small;             /* drawn in the small font (exponents) */
};

typedef struct { expr_t *e; int pos; } cursor_t;

expr_t *m2_new(expr_t *parent, int parent_item, bool small);
void m2_free(expr_t *e);
void m2_clear(expr_t *e);
bool m2_empty(expr_t const *e);

/* Editing at the cursor */
void m2_insert_char(cursor_t *c, uint16_t code);
void m2_insert_string(cursor_t *c, char const *casio);   /* Casio-coded string */
void m2_insert_frac(cursor_t *c);
void m2_insert_sqrt(cursor_t *c);
void m2_insert_pow(cursor_t *c, char const *exp);         /* exp NULL: empty */
void m2_delete(cursor_t *c);
void m2_left(cursor_t *c);
void m2_right(cursor_t *c);
bool m2_up(cursor_t *c);      /* false if nothing to move to */
bool m2_down(cursor_t *c);

/* Layout: width, rows above and below the main line's top L */
void m2_measure(expr_t const *e, int *w, int *up, int *down);
/* Draw with the main line's top at L; if c is given, draw the cursor too */
void m2_draw(expr_t const *e, int x, int L, cursor_t const *c);

/* Plain-ASCII form for the evaluator: fractions -> ((a)/(b)), roots -> sqrt(a),
   powers -> ^(a), Casio codes -> ASCII names. */
void m2_to_ascii(expr_t const *e, char *out, int size);

#endif
