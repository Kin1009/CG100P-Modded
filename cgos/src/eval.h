/* CG100+: Calculate's evaluator. Numbers are kept exact where Casio keeps
   them exact (sums of rational x square root x pi terms), with a double
   alongside; results are written as Casio shows them. */
#ifndef EVAL_H
#define EVAL_H

#include <stdbool.h>
#include <stdint.h>
#include "math2d.h"

#define EV_TERMS 4
typedef struct { int64_t p, q; int32_t s; int8_t pi; } ev_term_t;   /* p/q x sqrt(s) x pi^pi */
typedef struct {
    double d;
    double im;          /* imaginary part (never exact) */
    bool exact;
    int n;
    ev_term_t t[EV_TERMS];
} value_t;

enum { EV_OK, EV_SYNTAX, EV_MATH, EV_NONREAL };
enum { ANGLE_RAD, ANGLE_DEG, ANGLE_GRA };

extern int ev_angle;
extern value_t ev_vars[29];        /* A-Z, x, theta, r */
extern value_t ev_ans;
extern char const *ev_reason;   /* plain-English cause of the last error, or NULL */

/* Evaluate the ASCII form of a line (m2_to_ascii). On EV_OK the result is
   written into out (an empty expression) as Casio displays it, and Ans is
   set. */
int ev_line(char const *ascii, expr_t *out);
/* The error message of a code */
char const *ev_message(int code);
/* The plain value of a line (for graphs and tables); false on any error */
bool ev_value(char const *ascii, double *out);
/* v as text with sig significant digits (hand-made: no float printf here) */
void ev_num_text(double v, int sig, char neg, char *out, int size);
/* Write v as Calculate shows it: mode 0 as after EXE, 1 the standard
   (exact) form, 2 the decimal (the FORMAT key toggles 1 and 2), 3 a mixed
   fraction, 4 sexagesimal, 5 ENG, 6 reverse ENG (the Format menu) */
void ev_show(value_t v, int mode, expr_t *out);

#endif
