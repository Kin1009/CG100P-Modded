/* CG100+: the forms of x_eqx.c (Equation's extra types, Lines & Planes, Solve a Question...): their
   fields, words and Input Descriptions. V110G3D: a file of its own, so that the calculator's build can
   keep the two tables deflated (tables.h); the simulator and the tests use them as they are written. */
#ifndef X_EQX_TAB_H
#define X_EQX_TAB_H
#include <stddef.h>
#include <stdint.h>
#include "x_solve.h"

#define VALUE_Y 48
#define WINDOW 144                      /* six 24-row lines */
#define DEG "\x9c"
#define PI "\xe6\x4f"
#define THETA "\xe6\x47"
#define SQ "\xe5\xc2"
#define S0 "\xe7" "0"         /* PFIX3 */
#define S1 "\xe5\xd1"
#define S2 "\xe5\xd2"
#define S3 "\xe5\xd3"
#define MAXF 16
#define MAXR 64                       /* NOV2FIX3: 64 (Lines and Points: answers and their lines) */
#define AL "\xe6\x40"                  /* alpha, beta, gamma, delta */
#define BE "\xe6\x41"
#define GA "\xe6\x42"
#define DE "\xe6\x43"

enum { F_EQ, F_EXPR, F_NUM, F_ANGLE, F_WHOLE,
       F_HEAD,                  /* HOMES2: a heading over the rows after it (a point, a vector): not a field */
       F_GIVEN,                 /* HOMES2: what was typed elsewhere (the Polynomial editor's f(x)): shown, not edited */
       F_CHOICE };              /* HOMES3: one of the options in tag ('|' between them), picked from a list */
enum { D_NONE, D_FROM, D_TO, D_STEPS, D_STRIPS, D_TERMS, D_POWER, D_ONE, D_ALLX, D_ORDS, D_G98 /* V1SOLVE: g */ };       /* its value while it is empty */

typedef struct {
    char const *name;           /* Casio codes, as shown */
    uint8_t kind, def, optional;
    char const *desc;           /* Input Descriptions: one or two lines ('\n'); NULL: none */
    char const *tag;            /* F_HEAD: the point's or vector's letter, for the Working's first row */
} field_t;

typedef struct {
    char const *menu, *title;
    uint8_t nf;
    field_t const *f;           /* V110SLIDER: its own size (a field_t f[MAXF] in every form was 25 KB, mostly empty) */
} form_t;

enum { X_TRIG, X_SIMULT, X_CIRCLE3, X_CIRCLE, X_SIGN, X_NEWTON, X_FIXED, X_TRAP,
       /* HOMES2: Calculate > Vector tab > TOOLS > Lines & Planes */
       X_VANGLE, X_VMEET, X_VPLANE, X_VDIST, X_VTRI,
       X_VMAG, X_VAB, X_VDIV, X_VPAR, X_VPGRAM,          /* WK1: the AS vector questions, with their Working */
       /* HOMES2: Equation > Polynomial > TOOLS (the editor's coefficients) */
       X_DIVA, X_DIVL, X_DIVQ, X_FACTOR, X_RPK, X_RPPLUS, X_RPINV, X_RPSQ,
       /* HOMES2: Calculate > Matrix > TOOLS > With Letters (the result only) */
       X_MDET, X_MINV,
       /* HOMES3: Equation > Differential Equation, and TOOLS > Form a DE */
       X_DE1, X_DE2, X_DESYS, X_DE1F, X_FPROP, X_FTANK, X_FFORCE, X_FRATES,
       /* HOMES3: Distribution's extra types, and Binomial / Geometric > TOOLS */
       X_DTABLE, X_CPDF, X_LEASTN, X_RTH,
       /* HOMES4: Calculate > TOOLS: Integration Methods, Expansions, R Form, Show That */
       X_ISUB, X_IPARTS, X_IFORM, X_IMEAN, X_IRMS, X_BINOM, X_BTERM, X_MACL, X_SMALL, X_KNOWN, X_RFORM, X_SHOW, X_VERIFY,
       /* HOMES4: Calculate (a+bi) > TOOLS > Complex Series; Recursion, Statistics and Graph&Table TOOLS */
       X_CIS, X_CISBIN, X_SUMS, X_INDUCT, X_LINMOD, X_TRANSF, X_RANGE, X_PCART, X_PAREA, X_PDIFF,
       /* PFIX2: Graph&Table > Function tab > TOOLS: Inverse, Composite */
       X_INVERSE, X_COMPOSE,
       /* NOV2FIX3: Equation > Lines and Points */
       X_LINES,
       /* NOV3FIX3: Equation > Area */
       X_AREA,
       /* V1SOLVE: Solve a Question (its form is sforms[solve_t]) */
       X_SOLVE,
       X_COUNT };

/* a point or vector: a heading, then x=, y=, z= (z empty: 2D) */
#define VEC(head, tag, d1) { head, F_HEAD, D_NONE, 0, d1, tag }, { "x=", F_NUM, D_NONE, 0, NULL, NULL }, \
    { "y=", F_NUM, D_NONE, 0, NULL, NULL }, { "z=", F_NUM, D_NONE, 1, NULL, NULL }
/* HOMES4: limits for an integral, both or neither */
#define LIMITS { "Limits (empty: none)", F_HEAD, D_NONE, 0, NULL, NULL }, \
    { "From=", F_NUM, D_NONE, 1, "From, To: the limits, in x\n(both empty: no limits, +c)", NULL }, \
    { "To=", F_NUM, D_NONE, 1, NULL, NULL }
#define PXY { "x=", F_EXPR, D_NONE, 0, "x, y: in T, as on the\nFunction tab", NULL }, \
    { "y=", F_EXPR, D_NONE, 0, NULL, NULL }
#define FX { "f(x)=", F_GIVEN, D_NONE, 0, "f(x): the polynomial typed in\nthe Polynomial editor", NULL }

#ifndef TABLES_PACKED
#pragma GCC diagnostic push   /* V110SLIDER: rows leave tag out (NULL), as they did in f[MAXF] */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
static form_t const forms[X_COUNT] = {
    /* NOV2FIX3: coordinate geometry, fields as the question names them; any may be empty */
    [X_LINES] = { "Lines and Points", "Lines and Points", 4, (field_t const[]){
        { "Point A=", F_EXPR, D_NONE, 1, "Point A: typed (x,y),\ne.g. (-6,15)" },
        { "Point B=", F_EXPR, D_NONE, 1, "Point B: a second point\n(empty: none)" },
        { "Line 1=", F_EQ, D_NONE, 1, "Line 1: typed as printed,\ne.g. 5x+3y=15 (y: ALPHA -)" },
        { "Line 2=", F_EQ, D_NONE, 1, "Line 2: a second line\n(empty: none)" } } },
    /* NOV3FIX3: the region between a curve and a line (AQA 7357/1 Jun21 Q10b, Jun22 Q14b), rows in the
       question's words; Line y= is a row only when Line: is y= (aform) */
    [X_AREA] = { "Area", "Area", 5, (field_t const[]){
        { "Curve y=", F_EXPR, D_NONE, 0, "Curve: as printed, e.g. tan" SQ "x\n(TAN x" SQ ")" },
        { "From=", F_NUM, D_NONE, 0, "From, To: the x values at the\nends of the region" },
        { "To=", F_NUM, D_NONE, 0, NULL },
        { "Line:", F_CHOICE, D_NONE, 0, "Line: the region's other edge;\nThrough curve: the horizontal\nline meeting it at From and To", "x-axis|y=|Through curve at From and To" },
        { "Line y=", F_EXPR, D_NONE, 1, "Line y=: the line typed,\ne.g. 2x+1" } } },
    [X_TRIG] = { "Trig Solve", "Trig Solve", 3, (field_t const[]){
        { "Eq:", F_EQ, D_NONE, 0, "Eq: the equation, in x or " THETA ",\ne.g. sin 2x=cos x" },
        { "From=", F_ANGLE, D_FROM, 0, "From: where the range starts" },
        { "To=", F_ANGLE, D_TO, 0, "To: where the range ends\n(" DEG " in Degree, rad in Radian)" } } },
    [X_SIMULT] = { "Simultaneous (Curves)", "Simultaneous Curves", 3, (field_t const[]){
        { "Eq1:", F_EQ, D_NONE, 0, "Eq1: an equation in x and Y,\ne.g. Y=2x+1" },
        { "Eq2:", F_EQ, D_NONE, 0, "Eq2: the other one,\ne.g. x" SQ "+Y" SQ "=25" },
        { "Eq3:", F_EQ, D_NONE, 1, "Eq3: only for three letters;\nelse leave it empty" } } },
    [X_CIRCLE3] = { "Through 3 Points", "Circle: 3 Points", 6, (field_t const[]){
        { "x" S1 "=", F_NUM, D_NONE, 0, "x" S1 ", y" S1 ": the first point" },
        { "y" S1 "=", F_NUM, D_NONE, 0, NULL },
        { "x" S2 "=", F_NUM, D_NONE, 0, "x" S2 ", y" S2 ": the second point" },
        { "y" S2 "=", F_NUM, D_NONE, 0, NULL },
        { "x" S3 "=", F_NUM, D_NONE, 0, "x" S3 ", y" S3 ": the third point" },
        { "y" S3 "=", F_NUM, D_NONE, 0, NULL } } },
    [X_CIRCLE] = { "From its Equation", "Circle: Equation", 1, (field_t const[]){
        { "Eq:", F_EQ, D_NONE, 0, "Eq: the circle, in x and Y,\ne.g. x" SQ "+Y" SQ "-6x+4Y-12=0" } } },
    [X_SIGN] = { "Sign Change", "Sign Change", 3, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): a root is where f(x)=0,\ne.g. x" "\xe5\xc3" "-2x-5" },
        { "a=", F_NUM, D_NONE, 0, "a: one end of the interval" },
        { "b=", F_NUM, D_NONE, 0, "b: the other end" } } },
    /* PFIX3: Start as x0 or x1, as the question names the first value (AQA 7357/1 Jun25 Q15c starts at x0:
       its x3 is the third new value); the start's row and the Result rows are named from it.
       NOV1FIX2: Start as comes right after f(x), and EXE opens its list, so the start's row is named before the
       value is typed (AQA 7357/1 Jun23 Q13c: x0=0, find x3; the row "x1=" gave x3=0.7504, a wrong answer) */
    [X_NEWTON] = { "Newton-Raphson", "Newton-Raphson", 4, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): solves f(x)=0,\ne.g. x" "\xe5\xc3" "-2x-5" },
        { "Start as:", F_CHOICE, D_NONE, 0, "Start as: what the question\ncalls the first value, x" S0 " or x" S1, "x" S0 "|x" S1 },
        { "x" S0 "=", F_NUM, D_NONE, 0, "The first value (named as\nStart as says)" },
        { "Steps=", F_WHOLE, D_STEPS, 0, "Steps: how many new values\nafter the first, 1 to 20" } } },
    [X_FIXED] = { "Fixed-Point Iteration", "Fixed-Point", 4, (field_t const[]){
        { "g(x)=", F_EXPR, D_NONE, 0, "g(x): the equation as x=g(x),\ne.g. the cube root of (2x+5)" },
        { "Start as:", F_CHOICE, D_NONE, 0, "Start as: what the question\ncalls the first value, x" S0 " or x" S1, "x" S0 "|x" S1 },
        { "x" S0 "=", F_NUM, D_NONE, 0, "The first value (named as\nStart as says)" },
        { "Steps=", F_WHOLE, D_STEPS, 0, "Steps: how many new values\nafter the first, 1 to 20" } } },
    /* NOV0FIX2: or the table's y values in place of f(x) (AQA 7357/1 Jun24 Q16); From, To as the question says */
    /* NOV2FIX1: Ordinates (AQA's word: "with 5 ordinates") and Strips, each kept one more / one fewer than the other */
    [X_TRAP] = { "Trapezium Rule", "Trapezium Rule", 6, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 1, "f(x): the curve y=f(x)\n(empty: the y values below)" },
        { "y values=", F_EXPR, D_NONE, 1, "y values: a table's y row,\ne.g. -3,-2.943,-2.752,0" },
        { "From=", F_NUM, D_NONE, 0, "From: the first x (lower limit)" },
        { "To=", F_NUM, D_NONE, 0, "To: the last x (upper limit)" },
        { "Ordinates=", F_WHOLE, D_ORDS, 0, "Ordinates: how many x values\n(y values), 2 to 51" },
        { "Strips=", F_WHOLE, D_STRIPS, 0, "Strips: how many strips (n),\none fewer than the ordinates" } } },
    [X_VANGLE] = { "Angle Between Vectors", "Angle Between Vectors", 8, (field_t const[]){
        VEC("Vector a", "a", "a: the first vector, its x, y, z\n(z empty: a 2D vector)"),
        VEC("Vector b", "b", "b: the second vector\nVARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VMEET] = { "Lines Meet?", "Lines Meet?", 16, (field_t const[]){
        VEC("Line 1: point a", "a", "Line 1 is r=a+" "\xe6\x4a" "b:\na: a point on it"),
        VEC("Line 1: direction b", "b", "b: its direction"),
        VEC("Line 2: point c", "c", "Line 2 is r=c+" "\xe6\x4b" "d:\nc: a point on it"),
        VEC("Line 2: direction d", "d", "d: its direction\nVARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VPLANE] = { "Plane Through 3 Points", "Plane: 3 Points", 12, (field_t const[]){
        VEC("Point P", "P", "P, Q, R: three points on the\nplane, each x, y, z\n(z empty: 0)"),
        VEC("Point Q", "Q", NULL),
        VEC("Point R", "R", "VARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VDIST] = { "Point to Line Distance", "Distance to a Line", 12, (field_t const[]){
        VEC("Point P", "P", "P: the point, its x, y, z\n(z empty: in 2D)"),
        VEC("Line: point A", "A", "The line is r=a+" "\xe6\x4a" "d:\nA: a point on it"),
        VEC("Line: direction d", "d", "d: its direction\nVARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VTRI] = { "Triangle From Vectors", "Triangle From Vectors", 12, (field_t const[]){
        VEC("Point A", "A", "A, B, C: the corners, each\nx, y, z (z empty: in 2D)"),
        VEC("Point B", "B", NULL),
        VEC("Point C", "C", "VARIABLE: a vector stored in\nthe Vector tab") } },
    /* WK1 */
    [X_VMAG] = { "Magnitude, Unit Vector", "Magnitude, Unit Vector", 5, (field_t const[]){
        VEC("Vector a", "a", "a: the vector, its x, y, z\n(z empty: a 2D vector)"),
        { "Length=", F_NUM, D_NONE, 1, "Length: empty for |a| and the\nunit vector; a number for the\nvector that long along a", NULL } } },
    [X_VAB] = { "Distance AB", "Distance AB", 8, (field_t const[]){
        VEC("Point A", "A", "A, B: the two points, each\nx, y, z (z empty: in 2D)"),
        VEC("Point B", "B", "VARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VDIV] = { "Divide AB in m:n", "Divide AB in m:n", 10, (field_t const[]){
        VEC("Point A", "A", "A, B: the ends of the line,\neach x, y, z (z empty: in 2D)"),
        VEC("Point B", "B", NULL),
        { "m=", F_NUM, D_NONE, 0, "m, n: P divides AB with\nAP:PB = m:n", NULL },
        { "n=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_VPAR] = { "Parallel Vectors: Find k", "Parallel: Find k", 8, (field_t const[]){
        VEC("Vector u (with a letter)", "u", "u: its parts with a letter,\ne.g. x=2, y=K (ALPHA K)"),
        VEC("Vector v", "v", "v: the vector u is parallel to") } },
    [X_VPGRAM] = { "Parallelogram: 4th Corner", "Parallelogram ABCD", 12, (field_t const[]){
        VEC("Point A", "A", "A, B, C: three corners of\nABCD, in order (z empty: 2D)"),
        VEC("Point B", "B", NULL),
        VEC("Point C", "C", "D is found") } },
    [X_DIVA] = { "By x-a", "Divide by (x-a)", 2, (field_t const[]){ FX,
        { "a=", F_NUM, D_NONE, 0, "a: divides by (x-a), e.g. 2\nfor (x-2), -3 for (x+3)", NULL } } },
    [X_DIVL] = { "By px+q", "Divide by (px+q)", 3, (field_t const[]){ FX,
        { "p=", F_NUM, D_NONE, 0, "p, q: divides by (px+q),\ne.g. p=2, q=-1 for (2x-1)", NULL },
        { "q=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_DIVQ] = { "By px" SQ "+qx+r", "Divide by (px" SQ "+qx+r)", 4, (field_t const[]){ FX,
        { "p=", F_NUM, D_NONE, 0, "p, q, r: divides by px" SQ "+qx+r,\ne.g. p=1, q=0, r=-1 for x" SQ "-1", NULL },
        { "q=", F_NUM, D_NONE, 0, NULL, NULL },
        { "r=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_FACTOR] = { "Factor Theorem", "Factor Theorem", 2, (field_t const[]){ FX,
        { "a=", F_NUM, D_NONE, 0, "a: is (x-a) a factor? e.g. 2\nfor (x-2), 1/2 for (2x-1)", NULL } } },
    [X_RPK] = { "k" AL, "New Roots k" AL, 2, (field_t const[]){ FX,
        { "k=", F_NUM, D_NONE, 0, "k: each new root is k times\nan old one: k" AL ", k" BE ", ...", NULL } } },
    [X_RPPLUS] = { AL "+k", "New Roots " AL "+k", 2, (field_t const[]){ FX,
        { "k=", F_NUM, D_NONE, 0, "k: each new root is an old\none plus k: " AL "+k, " BE "+k, ...", NULL } } },
    [X_RPINV] = { "1/" AL, "New Roots 1/" AL, 1, (field_t const[]){ FX } },
    [X_RPSQ] = { AL SQ, "New Roots " AL SQ, 1, (field_t const[]){ FX } },
    [X_MDET] = { "Determinant", "Determinant", 0, (field_t const[]){ { 0 } } },
    [X_MINV] = { "Inverse", "Inverse", 0, (field_t const[]){ { 0 } } },
    [X_DE1] = { "First Order", "First Order DE", 4, (field_t const[]){
        { "dy/dx=", F_EXPR, D_NONE, 0, "dy/dx: what it equals, in x\nand Y, e.g. xY or x+Y", NULL },
        { "Starts at (empty: general)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "x=", F_NUM, D_NONE, 1, "x, y: a point the curve goes\nthrough, e.g. x=0, y=2", NULL },
        { "y=", F_NUM, D_NONE, 1, "Both empty: the general\nsolution, with a constant", NULL } } },
    [X_DE2] = { "Second Order", "Second Order DE", 8, (field_t const[]){
        { "ay''+by'+cy=f(x)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "a=", F_NUM, D_NONE, 0, "a: the number in front of y''", NULL },
        { "b=", F_NUM, D_NONE, 0, "b: the number in front of y'", NULL },
        { "c=", F_NUM, D_NONE, 0, "c: the number in front of y", NULL },
        { "f(x)=", F_EXPR, D_NONE, 1, "f(x): the right-hand side,\ne.g. x or sin x; empty: 0", NULL },
        { "When x=0 (empty: general)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "y=", F_NUM, D_NONE, 1, "y, y': their values at x=0,\nboth or neither", NULL },
        { "y'=", F_NUM, D_NONE, 1, "Both empty: the general\nsolution, with A and B", NULL } } },
    [X_DESYS] = { "Two Equations", "Two Equations", 5, (field_t const[]){
        { "dx/dT=", F_EXPR, D_NONE, 0, "dx/dT: in x and Y, e.g. x+2Y\n(T is the time)", NULL },
        { "dy/dT=", F_EXPR, D_NONE, 0, "dy/dT: in x and Y, e.g. 3x+2Y", NULL },
        { "When T=0 (empty: general)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "x=", F_NUM, D_NONE, 1, "x, y: their values at T=0,\nboth or neither", NULL },
        { "y=", F_NUM, D_NONE, 1, "Both empty: the general\nsolution, with A and B", NULL } } },
    [X_FPROP] = { "Proportional", "DE: Proportional", 7, (field_t const[]){
        { "Amount:", F_EXPR, D_NONE, 0, "Amount: the letter for what\nchanges with time T, e.g. N", NULL },
        { "Rate:", F_CHOICE, D_NONE, 0, "Rate: proportional or\ninversely proportional to ...", "Proportional|Inversely proportional" },
        { "To:", F_EXPR, D_NONE, 0, "To: what the rate is\nproportional to, e.g. N", NULL },
        { "Amount is", F_CHOICE, D_NONE, 0, "Amount is: increasing or\ndecreasing with time", "Increasing|Decreasing" },
        { "To find K (empty: leave K)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "Amount=", F_NUM, D_NONE, 1, "Amount, Rate: an amount and\nhow fast it changes then", NULL },
        { "Rate=", F_NUM, D_NONE, 1, "(both empty: K stays a letter)", NULL } } },
    [X_FTANK] = { "Tank", "DE: Tank", 4, (field_t const[]){
        { "Volume at start=", F_EXPR, D_NONE, 0, "Volume at start: the liquid\nin the tank when T=0", NULL },
        { "Flow in=", F_EXPR, D_NONE, 0, "Flow in, Flow out: liquid in\nand out per unit of time T", NULL },
        { "Flow out=", F_EXPR, D_NONE, 0, NULL, NULL },
        { "Salt in=", F_EXPR, D_NONE, 0, "Salt in: salt in per unit of\ntime (x: the salt in the tank)", NULL } } },
    [X_FFORCE] = { "Forces F=ma", "DE: Forces F=ma", 3, (field_t const[]){
        { "Mass=", F_EXPR, D_NONE, 0, "Mass: in kg, e.g. 2", NULL },
        { "Forces:", F_EXPR, D_NONE, 0, "Forces: along the motion, added\n(against it: minus), e.g. 10-2V\nV: the velocity, x: the distance", NULL },
        { "Write as", F_CHOICE, D_NONE, 0, "Write as: the acceleration as", "dV/dT|V dV/dx|d" SQ "x/dT" SQ "|d(V" SQ ")/dx" } } },
    [X_FRATES] = { "Linked Rates", "DE: Linked Rates", 4, (field_t const[]){
        { "Formula:", F_EQ, D_NONE, 0, "Formula: one quantity from\nanother, e.g. V=" PI "H" SQ " (letters)", NULL },
        { "Rate known for:", F_EXPR, D_NONE, 0, "Rate known for: the letter\nwhose rate is given, e.g. V", NULL },
        { "Its rate=", F_EXPR, D_NONE, 0, "Its rate: how fast it changes\nwith time T, e.g. 5", NULL },
        { "When:", F_EQ, D_NONE, 1, "When: a value, e.g. H=3\n(empty: in general)", NULL } } },
    [X_DTABLE] = { "Discrete (Table)", "Discrete (Table)", 5, (field_t const[]){
        { "x", F_HEAD, D_NONE, 0, "x: each value X can take", NULL },
        { "P", F_HEAD, D_NONE, 0, "P(X=x): its probability (one\nletter such as K is found)\nTOOLS: fill from two Lists", NULL },
        /* G7: under the table: a probability in the question's own shape, P(1<=N<5) */
        { "Find:", F_CHOICE, D_NONE, 0, "Find: the probability, with <\nwhere the question has <", "P(From\x10X\x10To)|P(From\x10X<To)|P(From<X\x10To)|P(From<X<To)" },
        { "From=", F_NUM, D_NONE, 1, "From, To: its ends (empty: no\nend; both empty: none found)", NULL },
        { "To=", F_NUM, D_NONE, 1, NULL, NULL } } },
    [X_CPDF] = { "Continuous pdf", "Continuous pdf", 3, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): the pdf, e.g. Kx" SQ "\n(a letter such as K is found)", NULL },
        { "From=", F_NUM, D_NONE, 0, "From, To: the interval where\nf(x) is not 0", NULL },
        { "To=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_LEASTN] = { "Least n", "Least n", 2, (field_t const[]){
        { "p=", F_NUM, D_NONE, 0, "p: the chance of a success\nin one trial", NULL },
        { "Target=", F_NUM, D_NONE, 0, "Target: P(at least one success)\nmust be more than this, e.g. 0.95", NULL } } },
    [X_RTH] = { "r-th Success", "r-th Success", 3, (field_t const[]){
        { "r=", F_WHOLE, D_NONE, 0, "r: which success, e.g. 3 for\nthe 3rd", NULL },
        { "n=", F_WHOLE, D_NONE, 0, "n: the trial it happens on", NULL },
        { "p=", F_NUM, D_NONE, 0, "p: the chance of a success\nin one trial", NULL } } },
    /* HOMES4: Calculate > TOOLS */
    [X_ISUB] = { "By Substitution", "By Substitution", 5, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): what to integrate,\ne.g. 2x(x" SQ "+1)" "\xe5\xc3", NULL },
        { "u=", F_EXPR, D_NONE, 0, "u: the substitution, in x,\ne.g. x" SQ "+1", NULL },
        LIMITS } },
    [X_IPARTS] = { "By Parts", "By Parts", 5, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): what to integrate,\ne.g. x sin x or x ln x", NULL },
        { "u=", F_EXPR, D_NONE, 1, "u: the part to differentiate\n(empty: chosen for you)", NULL },
        LIMITS } },
    [X_IFORM] = { "Match a Form", "Match a Form", 4, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): what to integrate", NULL },
        { "From=", F_NUM, D_NONE, 0, "From, To: the limits", NULL },
        { "To=", F_NUM, D_NONE, 0, NULL, NULL },
        { "Form:", F_EXPR, D_NONE, 1, "Form: the answer's shape, with\nletters, e.g. K ln A or A+B" "\x86" "2\n(empty: the exact value)", NULL } } },
    [X_IMEAN] = { "Mean Value", "Mean Value", 4, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): the function", NULL },
        { "From=", F_NUM, D_NONE, 0, "From, To: the interval", NULL },
        { "To=", F_NUM, D_NONE, 0, NULL, NULL },
        { "Show it is=", F_NUM, D_NONE, 1, "Show it is: the answer the\nquestion gives (empty: none)", NULL } } },
    [X_IRMS] = { "RMS Value", "RMS Value", 4, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): the function", NULL },
        { "From=", F_NUM, D_NONE, 0, "From, To: the interval", NULL },
        { "To=", F_NUM, D_NONE, 0, NULL, NULL },
        { "Show it is=", F_NUM, D_NONE, 1, "Show it is: the answer the\nquestion gives (empty: none)", NULL } } },
    /* NOV1FIX2: the bracket as printed, any order and letters ((2x-3)^7, (2x+3/x)^6: AQA 7357/1 Jun23 Q1 made the
       novice turn (2x-3)^7 into a+bx), and one term with its coefficient (binterm's job, merged) */
    [X_BINOM] = { "Binomial", "Binomial Expansion", 4, (field_t const[]){
        { "Bracket=", F_EXPR, D_NONE, 0, "Bracket: as printed, with its\npower, e.g. (2x-3)" "\xe5\xc7", NULL },
        { "Terms=", F_WHOLE, D_TERMS, 0, "Terms: how many terms, 1 to 12", NULL },
        { "One term (empty: none)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "Power of x=", F_NUM, D_NONE, 1, "Power of x: one term and its\ncoefficient, e.g. 7 for the x" "\xe5\xc7" "\nterm (empty: the expansion)", NULL } } },
    [X_BTERM] = { "One Term", "One Term", 2, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): a bracket to a power,\ne.g. (2x+1/x)" "\xe5\xc3", NULL },
        { "Power of x=", F_NUM, D_NONE, 0, "Power of x: the term wanted,\ne.g. 2 for the x" SQ " term", NULL } } },
    [X_MACL] = { "Maclaurin", "Maclaurin Series", 2, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): the function,\ne.g. sin 3x or ln(1+x)", NULL },
        { "Up to power=", F_WHOLE, D_POWER, 0, "Up to power: the last power\nof x kept, 1 to 12", NULL } } },
    [X_KNOWN] = { "From Known Results", "From Known Results", 3, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): built from known series,\ne.g. ln(1+2x) or 1/(1-2x)", NULL },
        { "Up to power=", F_WHOLE, D_POWER, 0, "Up to power: the last power\nof x kept, 1 to 8", NULL },
        { "Estimate at x=", F_NUM, D_NONE, 1, "Estimate at x: a small x to put\nin, e.g. 0.02 (empty: none)", NULL } } },
    [X_SMALL] = { "Small Angles", "Small Angles", 1, (field_t const[]){          /* PFIX1 */
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): with sin, cos, tan of kx,\ne.g. (4+sin 5x-3cos 2x)/(1+2tan x)\n(x small, in radians)", NULL } } },
    [X_RFORM] = { "R Form", "R Form", 4, (field_t const[]){
        { "a sin x+b cos x", F_HEAD, D_NONE, 0, NULL, NULL },
        { "a=", F_NUM, D_NONE, 0, "a, b: the numbers in\na sin x+b cos x", NULL },
        { "b=", F_NUM, D_NONE, 0, NULL, NULL },
        { "Form:", F_CHOICE, D_NONE, 0, "Form: the one the question\nasks for (Best fit: " AL " acute)", "Best fit|R sin(x+" AL ")|R sin(x-" AL ")|R cos(x+" AL ")|R cos(x-" AL ")" } } },
    [X_SHOW] = { "Show That", "Show That", 2, (field_t const[]){
        { "Start:", F_EXPR, D_NONE, 0, "Start: what to begin with,\ne.g. sin 2x/(1+cos 2x)", NULL },
        { "Target:", F_EXPR, D_NONE, 0, "Target: what to show it\nequals, e.g. tan x", NULL } } },
    [X_VERIFY] = { "Identity Check", "Identity Check", 2, (field_t const[]){
        { "Left side:", F_EXPR, D_NONE, 0, "Left side, Right side: is one\nequal to the other for every x?", NULL },
        { "Right side:", F_EXPR, D_NONE, 0, "e.g. sin" SQ "x+cos" SQ "x and 1", NULL } } },
    [X_CIS] = { "Geometric", "Complex Series", 3, (field_t const[]){
        { "Term=", F_EXPR, D_NONE, 0, "Term: the k-th term of C or S,\nin K and x: a number to the\npower K times cos Kx or sin Kx", NULL },
        { "From k=", F_NUM, D_FROM, 0, "From k: the first k (empty: 0)", NULL },
        { "To k=", F_NUM, D_NONE, 1, "To k: the last k, e.g. N\n(empty: it goes on for ever)", NULL } } },
    [X_CISBIN] = { "With nCr", "Complex Series: nCr", 2, (field_t const[]){
        { "Term=", F_EXPR, D_NONE, 0, "Term: what each nCk multiplies,\nin K and x, e.g. cos Kx", NULL },
        { "n=", F_NUM, D_NONE, 0, "n: k goes from 0 to n,\ne.g. 5 or N", NULL } } },
    [X_SUMS] = { "Series Sum", "Series Sum", 3, (field_t const[]){
        { "Term=", F_EXPR, D_NONE, 0, "Term: the r-th term, in R,\ne.g. R" SQ " or 2R-1", NULL },
        { "From r=", F_NUM, D_ONE, 0, "From r: the first r (empty: 1)", NULL },
        { "To r=", F_NUM, D_NONE, 0, "To r: the last r, e.g. 20 or N", NULL } } },
    [X_INDUCT] = { "Induction", "Proof by Induction", 2, (field_t const[]){
        { "Term=", F_EXPR, D_NONE, 0, "Term: the r-th term, in R,\ne.g. R" SQ, NULL },
        { "Sum to n=", F_EXPR, D_NONE, 0, "Sum to n: the formula to prove,\nin N, e.g. N(N+1)(2N+1)/6", NULL } } },
    [X_LINMOD] = { "Linearise a Model", "Linearise a Model", 5, (field_t const[]){
        { "Model:", F_CHOICE, D_NONE, 0, "Model: power, y=a times x to\nthe n, or exponential, y=a times\nb to the x", "Power, log y on log x|Exponential, log y on x" },
        { "x" S1 "=", F_NUM, D_NONE, 0, "x" S1 ", y" S1 ": one point of the data", NULL },
        { "y" S1 "=", F_NUM, D_NONE, 0, NULL, NULL },
        { "x" S2 "=", F_NUM, D_NONE, 0, "x" S2 ", y" S2 ": another point", NULL },
        { "y" S2 "=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_TRANSF] = { "Transformation", "Transformation", 2, (field_t const[]){
        { "From:", F_CHOICE, D_NONE, 0, "From: the first graph, y=f(x)", NULL },
        { "To:", F_CHOICE, D_NONE, 0, "To: the graph it becomes,\ny=g(x)", NULL } } },
    [X_RANGE] = { "Range", "Range", 3, (field_t const[]){
        { "Graph:", F_CHOICE, D_NONE, 0, "Graph: which function", NULL },
        { "From=", F_NUM, D_ALLX, 1, "From, To: the values of x\n(empty: all real x that way)", NULL },
        { "To=", F_NUM, D_ALLX, 1, NULL, NULL } } },
    [X_PCART] = { "Cartesian", "Parametric: Cartesian", 4, (field_t const[]){ PXY,         /* PFIX4: the T range decides a root's sign */
        { "For T from=", F_NUM, D_NONE, 1, "For T from, to: the range of T\nthe question gives (empty: none)", NULL },
        { "to=", F_NUM, D_NONE, 1, NULL, NULL } } },
    [X_PAREA] = { "Area", "Parametric: Area", 4, (field_t const[]){ PXY,
        { "From T=", F_NUM, D_NONE, 0, "From T, To T: the values of T\nat the ends", NULL },
        { "To T=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_PDIFF] = { "dy/dx", "Parametric: dy/dx", 3, (field_t const[]){ PXY,
        { "At T=", F_NUM, D_NONE, 1, "At T: a value of T for the\ngradient and the point (empty: none)", NULL } } },
    [X_INVERSE] = { "Inverse", "Inverse Function", 1, (field_t const[]){           /* PFIX2 */
        { "Graph:", F_CHOICE, D_NONE, 0, "Graph: the function f whose\ninverse is wanted", NULL } } },
    [X_COMPOSE] = { "Composite", "Composite Function", 2, (field_t const[]){       /* PFIX2 */
        { "Outer (g):", F_CHOICE, D_NONE, 0, "Outer, g: the one done second.\ngf(x) means g(f(x))", NULL },
        { "Inner (f):", F_CHOICE, D_NONE, 0, "Inner, f: the one done first,\nput in place of x in g", NULL } } },
};
#pragma GCC diagnostic pop

#endif

/* V1SOLVE: Solve a Question's forms, one per question type (x_solve.h's XS_ order), fields in the
   question's words. tag: a number's unit, or (when it starts with '(') what an empty field means */
#define VECO(head, tag, d1) { head, F_HEAD, D_NONE, 0, d1, tag }, { "x=", F_NUM, D_NONE, 1, NULL, NULL }, \
    { "y=", F_NUM, D_NONE, 1, NULL, NULL }, { "z=", F_NUM, D_NONE, 1, NULL, NULL }
#define MS2 "m/s" SQ
/* V1SOLVE2: answers to the accuracy asked; letters for the new forms */
#define ACCROW { "Accuracy:", F_CHOICE, D_NONE, 0, "Accuracy: as the question asks,\ne.g. 3 s.f. or 5 d.p.", "All digits|3 s.f.|4 s.f.|5 s.f.|1 d.p.|2 d.p.|3 d.p.|4 d.p.|5 d.p." }
#define RHO "\xe6\x50"
#define LE "\x10"
#define GE "\x12"
#define MU "\xe6\x4b"
#define DIV "\xb9"
#define S3 "\xe5\xd3"
#define CUBE "\xe5\xc3"
#ifndef TABLES_PACKED
static form_t const sforms[XS_N] = {
    [XS_STAT] = { "Stationary Points", "Stationary Points", 1, (field_t const[]){
        { "Curve y=", F_EXPR, D_NONE, 0, "Curve: its equation as printed,\ne.g. x" "\xe5\xc3" "-3x" SQ "-9x+5", NULL } } },
    [XS_TANGENT] = { "Tangent and Normal", "Tangent and Normal", 2, (field_t const[]){
        { "Curve y=", F_EXPR, D_NONE, 0, "Curve: its equation as printed,\ne.g. x" SQ "+3x", NULL },
        { "At x=", F_NUM, D_NONE, 0, "At x: the point's x, e.g. 2\n(its y is found)", NULL } } },
    [XS_AREA] = { "Area Between", "Area Between", 5, (field_t const[]){
        { "Curve y=", F_EXPR, D_NONE, 0, "Curve: its equation as printed", NULL },
        { "Line:", F_CHOICE, D_NONE, 0, "Line: the region's other edge", "x-axis|y=" },
        { "Line y=", F_EXPR, D_NONE, 1, "Line y=: the line, e.g. 2x+1\n(for Line: y= only)", "(for Line: y=)" },
        { "From=", F_NUM, D_NONE, 1, "From, To: the x values at the\nends (empty: where they meet)", "(empty: where they meet)" },
        { "To=", F_NUM, D_NONE, 1, NULL, "(empty: where they meet)" } } },
    [XS_TRIG] = { "Trig Equation", "Trig Equation", 4, (field_t const[]){
        { "Eq:", F_EQ, D_NONE, 0, "Eq: the equation, in x or " THETA ",\ne.g. 2sin" SQ "x-sin x-1=0", NULL },
        { "From=", F_ANGLE, D_FROM, 0, "From, To: the range the\nquestion gives", NULL },
        { "To=", F_ANGLE, D_TO, 0, NULL, NULL },
        { "Show it is:", F_EQ, D_NONE, 1, "Show it is: the equation part\n(a) says it can be written as\n(empty: none)", "(empty: none)" } } },
    [XS_PFRAC] = { "Partial Fractions", "Partial Fractions", 5, (field_t const[]){
        { "Fraction=", F_EXPR, D_NONE, 0, "Fraction: as printed,\ne.g. (5x+1)/((x-1)(x+2))", NULL },
        { "Then:", F_CHOICE, D_NONE, 0, "Then: what part (b) asks", "Nothing more|Integrate|Binomial expansion" },
        { "From=", F_NUM, D_NONE, 1, "From, To: the limits for\nIntegrate (empty: +c)", "(empty: +c)" },
        { "To=", F_NUM, D_NONE, 1, NULL, "(empty: +c)" },
        { "Terms=", F_WHOLE, D_NONE, 1, "Terms: how many terms for\nBinomial expansion (empty: 3)", "(empty: 3)" } } },
    [XS_BINOM] = { "Binomial Expansion", "Binomial Expansion", 3, (field_t const[]){
        { "Bracket=", F_EXPR, D_NONE, 0, "Bracket: as printed, with its\npower, e.g. (1+3x)" "\xe5\xc3", NULL },
        { "Terms=", F_WHOLE, D_TERMS, 0, "Terms: how many terms, 1 to 12", NULL },
        { "Estimate at x=", F_NUM, D_NONE, 1, "Estimate at x: the small x that\nmakes the question's number\n(empty: none)", "(empty: none)" } } },
    [XS_PARTS] = { "Integration by Parts", "By Parts", 5, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): what to integrate,\ne.g. x sin x or x" SQ "ln x", NULL },
        { "u=", F_EXPR, D_NONE, 1, "u: the part to differentiate\n(empty: chosen for you)", "(empty: chosen for you)" },
        LIMITS } },
    [XS_SUBST] = { "Integration by Substitution", "By Substitution", 5, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): what to integrate,\ne.g. 2x(x" SQ "+1)" "\xe5\xc3", NULL },
        { "u=", F_EXPR, D_NONE, 0, "u: the substitution given,\ne.g. x" SQ "+1", NULL },
        LIMITS } },
    [XS_ROOT] = { "Root: Sign Change, Iteration", "Locate a Root", 9, (field_t const[]){
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): the root is where f(x)=0,\ne.g. x" "\xe5\xc3" "-2x-5", NULL },
        { "From=", F_NUM, D_NONE, 1, "From, To: where the root lies\n(empty: no sign change)", "(empty: none)" },
        { "To=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        { "Method:", F_CHOICE, D_NONE, 0, "Method: the one the question\nnames", "Newton-Raphson|Iteration x=g(x)" },
        { "g(x)=", F_EXPR, D_NONE, 1, "g(x): the iteration's formula,\nx=g(x) (Iteration only)", "(Iteration only)" },
        { "Start as:", F_CHOICE, D_NONE, 0, "Start as: what the question\ncalls the first value", "x" S0 "|x" S1 },
        { "Start=", F_NUM, D_NONE, 1, "Start: the first value\n(empty: no iterations)", "(empty: none)" },
        { "Steps=", F_WHOLE, D_STEPS, 0, "Steps: how many new values,\n1 to 20", NULL },
        ACCROW } },
    [XS_VECT] = { "Vectors: Points A, B, C", "Vectors A, B, C", 12, (field_t const[]){
        VEC("Point A", "A", "A, B: points, each x, y, z\n(z empty: in 2D)"),
        VEC("Point B", "B", NULL),
        VECO("Point C (empty: none)", "C", "C: a third point, for the angle\nat A and the area (empty: none)") } },
    [XS_BTEST] = { "Binomial Hypothesis Test", "Binomial Test", 5, (field_t const[]){
        { "n=", F_WHOLE, D_NONE, 0, "n: how many in the sample", NULL },
        { "p=", F_NUM, D_NONE, 0, "p: the proportion before\n(H0: p=...)", NULL },
        { "H1: p", F_CHOICE, D_NONE, 0, "H1: < decreased, > increased,\n\x11 changed (the question's word)", "<|>|\x11" },
        { "Level %=", F_NUM, D_NONE, 0, "Level: the significance level,\ne.g. 5 for 5%", NULL },
        { "x=", F_WHOLE, D_NONE, 0, "x: how many in the sample\nhave it", NULL } } },
    [XS_NTEST] = { "Normal Hypothesis Test", "Normal Test: Mean", 6, (field_t const[]){
        { "\xe6\x4b=", F_NUM, D_NONE, 0, "\xe6\x4b: the mean before (H0)", NULL },
        { "\xe6\x51=", F_NUM, D_NONE, 0, "\xe6\x51: the standard deviation", NULL },
        { "H1: \xe6\x4b", F_CHOICE, D_NONE, 0, "H1: < decreased, > increased,\n\x11 changed (the question's word)", "<|>|\x11" },
        { "Level %=", F_NUM, D_NONE, 0, "Level: the significance level,\ne.g. 5 for 5%", NULL },
        { "n=", F_WHOLE, D_NONE, 0, "n: the sample size", NULL },
        { "Sample mean=", F_NUM, D_NONE, 0, "Sample mean: the mean found\nin the sample", NULL } } },
    [XS_COND] = { "Conditional Probability", "Two Events A, B", 7, (field_t const[]){
        { "P(A)=", F_NUM, D_NONE, 1, "Fill in the probabilities the\nquestion gives; the rest are\nfound", "(empty: found)" },
        { "P(B)=", F_NUM, D_NONE, 1, NULL, "(empty: found)" },
        { "P(A" "\xe6\xc4" "B)=", F_NUM, D_NONE, 1, NULL, "(empty: found)" },
        { "P(A" "\xe6\xc3" "B)=", F_NUM, D_NONE, 1, NULL, "(empty: found)" },
        { "P(A given B)=", F_NUM, D_NONE, 1, "A given B: P(A|B)", "(empty: found)" },
        { "P(B given A)=", F_NUM, D_NONE, 1, NULL, "(empty: found)" },
        { "Independent:", F_CHOICE, D_NONE, 0, "Independent: Yes when the\nquestion says A and B are", "Not given|Yes" } } },
    [XS_NORMAL] = { "Normal Distribution", "Normal Distribution", 10, (field_t const[]){
        { "Mean \xe6\x4b=", F_NUM, D_NONE, 1, "X~N(\xe6\x4b, \xe6\x51" SQ "): \xe6\x51" SQ " is the variance,\nSD \xe6\x51=\x86(variance) (one empty:\nfound from Known x)", "(empty: found)" },
        { "SD \xe6\x51=", F_NUM, D_NONE, 1, NULL, "(empty: found)" },
        { "From=", F_NUM, D_NONE, 1, "From, To: P(From<X<To)\n(one empty: no end that way)", "(empty: no end)" },
        { "To=", F_NUM, D_NONE, 1, NULL, "(empty: no end)" },
        { "Find x with:", F_CHOICE, D_NONE, 0, "Find x with: the probability is\nbelow x or above x", "P(X<x)|P(X>x)" },
        { "Probability=", F_NUM, D_NONE, 1, "Probability: of that\n(empty: no x to find)", "(empty: none)" },
        { "Known x=", F_NUM, D_NONE, 1, "Known x, its probability: to\nfind an empty mean or SD", "(empty: none)" },
        { "Known:", F_CHOICE, D_NONE, 0, NULL, "P(X<x)|P(X>x)" },
        { "Its probability=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        ACCROW } },
    [XS_SUVAT] = { "Constant Acceleration", "Constant Acceleration", 6, (field_t const[]){
        { "s=", F_NUM, D_NONE, 1, "Fill in the three given;\nthe others are found", "m" },
        { "u=", F_NUM, D_NONE, 1, NULL, "m/s" },
        { "v=", F_NUM, D_NONE, 1, NULL, "m/s" },
        { "a=", F_NUM, D_NONE, 1, NULL, MS2 },
        { "t=", F_NUM, D_NONE, 1, NULL, "s" },
        ACCROW } },
    [XS_SLOPE] = { "Forces on a Slope", "Forces on a Slope", 11, (field_t const[]){
        { THETA "=", F_NUM, D_NONE, 1, "Fill in what is given; the\nrest are found. " THETA ": the slope", DEG },
        { "m=", F_NUM, D_NONE, 1, NULL, "kg" },
        { "g=", F_NUM, D_G98, 1, NULL, MS2 },
        { "\xe6\x4b=", F_NUM, D_NONE, 1, "\xe6\x4b: the coefficient of friction", "" },
        { "P=", F_NUM, D_NONE, 1, "P: a pull along the slope\n(0: none)", "N" },
        { "a=", F_NUM, D_NONE, 1, "a: up the slope (0: at rest)", MS2 },
        { "R=", F_NUM, D_NONE, 1, "R: the normal reaction", "N" },
        { "F=", F_NUM, D_NONE, 1, "F: the friction", "N" },
        { AL "=", F_NUM, D_NONE, 1, AL ": P's angle above the slope\n(empty: 0)", DEG },
        { "Moving:", F_CHOICE, D_NONE, 0, "Moving: friction acts against it", "Up the slope|Down the slope" },
        ACCROW } },
    [XS_MOMENTS] = { "Moments", "Moments", 11, (field_t const[]){
        { "Length L=", F_NUM, D_NONE, 1, "Fill in what is given; the\nrest are found", "m" },
        { "Weight W=", F_NUM, D_NONE, 1, "W: the beam's weight, at its\nmiddle (uniform)", "N" },
        { "p=", F_NUM, D_NONE, 1, "p: support 1 from the left end", "m" },
        { "q=", F_NUM, D_NONE, 1, "q: support 2 from the right end", "m" },
        { "W" S1 "=", F_NUM, D_NONE, 1, "W" S1 ", W" S2 ": loads (empty: none),\nd" S1 ", d" S2 " from the left end", "N" },
        { "d" S1 "=", F_NUM, D_NONE, 1, NULL, "m" },
        { "W" S2 "=", F_NUM, D_NONE, 1, NULL, "N" },
        { "d" S2 "=", F_NUM, D_NONE, 1, NULL, "m" },
        { "R" S1 "=", F_NUM, D_NONE, 1, "R" S1 ", R" S2 ": the reactions at\nsupport 1 and 2", "N" },
        { "R" S2 "=", F_NUM, D_NONE, 1, NULL, "N" },
        ACCROW } },
    [XS_PROJ] = { "Projectiles", "Projectile", 11, (field_t const[]){
        { "U=", F_NUM, D_NONE, 1, "Fill in what is given; the\nrest are found. U: the speed", "m/s" },
        { THETA "=", F_NUM, D_NONE, 1, THETA ": the angle above the\nhorizontal", DEG },
        { "Across=", F_NUM, D_NONE, 1, "Or the velocity as a column:\nAcross: its top number", "m/s" },
        { "Up=", F_NUM, D_NONE, 1, "Up: the column's bottom number", "m/s" },
        { "h=", F_NUM, D_NONE, 1, "h: the start's height above\nwhere it lands (empty: 0)", "m" },
        { "g=", F_NUM, D_G98, 1, NULL, MS2 },
        { "t=", F_NUM, D_NONE, 1, "t: the time in the air", "s" },
        { "R=", F_NUM, D_NONE, 1, "R: the range (horizontal)", "m" },
        { "H=", F_NUM, D_NONE, 1, "H: the greatest height", "m" },
        { "V=", F_NUM, D_NONE, 1, "V: the landing speed", "m/s" },
        ACCROW } },

    /* V1SOLVE2: the new types */
    [XS_IMPLICIT] = { "Implicit Curve", "Implicit Curve", 4, (field_t const[]){
        { "Curve:", F_EQ, D_NONE, 0, "Curve: its equation in x and y,\ne.g. x" SQ "+xy+y" SQ "=7 (y: ALPHA Y)", NULL },
        { "At x=", F_NUM, D_NONE, 1, "At x, y: a point, for its\ntangent and normal (empty: none)", "(empty: none)" },
        { "At y=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        { "Stationary:", F_CHOICE, D_NONE, 0, "Stationary: the points where\ndy/dx=0", "Find them|Not asked" } } },
    [XS_PARAM] = { "Parametric Curve", "Parametric Curve", 4, (field_t const[]){
        { "x=", F_EXPR, D_NONE, 0, "x, y: in terms of t (ALPHA T),\ne.g. x=t" SQ ", y=2t", NULL },
        { "y=", F_EXPR, D_NONE, 0, NULL, NULL },
        { "At t=", F_NUM, D_NONE, 1, "At t: the point's t, for its\ntangent and normal (empty: none)", "(empty: none)" },
        { "Stationary:", F_CHOICE, D_NONE, 0, "Stationary: the points where\ndy/dt=0", "Find them|Not asked" } } },
    [XS_RFORM] = { "R sin(x+" AL "), Max and Min", "R Form, Max, Min", 4, (field_t const[]){
        { "Expression=", F_EXPR, D_NONE, 0, "Expression: a sin x+b cos x,\ne.g. 2sin x+5cos x", NULL },
        { "Form:", F_CHOICE, D_NONE, 0, "Form: the one the question asks", "R sin(x+" AL ")|R sin(x-" AL ")|R cos(x+" AL ")|R cos(x-" AL ")" },
        { "Max, min of=", F_EXPR, D_NONE, 1, "Max, min of: made from it,\ne.g. 14.2-(2sin x+5cos x)\n(empty: the expression)", "(empty: the expression)" },
        ACCROW } },
    [XS_TRIANGLE] = { "Triangle: Sine, Cosine Rule", "Triangle", 8, (field_t const[]){
        { "a=", F_NUM, D_NONE, 1, "Fill in the three given; the\nrest are found. a: the side\nopposite angle A", "" },
        { "b=", F_NUM, D_NONE, 1, NULL, "" },
        { "c=", F_NUM, D_NONE, 1, NULL, "" },
        { "A=", F_NUM, D_NONE, 1, NULL, DEG },
        { "B=", F_NUM, D_NONE, 1, NULL, DEG },
        { "C=", F_NUM, D_NONE, 1, NULL, DEG },
        { "Area=", F_NUM, D_NONE, 1, NULL, "" },
        ACCROW } },
    [XS_SECTOR] = { "Arc and Sector", "Arc and Sector", 8, (field_t const[]){
        { "r=", F_NUM, D_NONE, 1, "Fill in what is given; the\nrest are found. " THETA ": radians", "" },
        { THETA "=", F_NUM, D_NONE, 1, NULL, "rad" },
        { "Arc=", F_NUM, D_NONE, 1, NULL, "" },
        { "Sector=", F_NUM, D_NONE, 1, "Sector: its area", "" },
        { "Segment=", F_NUM, D_NONE, 1, "Segment: its area", "" },
        { "Chord=", F_NUM, D_NONE, 1, NULL, "" },
        { "Perimeter=", F_NUM, D_NONE, 1, "Perimeter: the sector's", "" },
        ACCROW } },
    [XS_DE] = { "Differential Equation", "Differential Equation", 4, (field_t const[]){
        { "Rate:", F_CHOICE, D_NONE, 0, "Rate: the question's d?/d?", XS_DE_RATES },
        { "dy/dx=", F_EXPR, D_NONE, 0, "Its other side, in the same\nletters (ALPHA for each)", NULL },
        { "When x=", F_NUM, D_NONE, 1, "The start values given\n(empty: the answer has +c)", "(empty: +c)" },
        { "y=", F_NUM, D_NONE, 1, NULL, "(empty: +c)" } } },
    [XS_RATES] = { "Connected Rates of Change", "Connected Rates", 4, (field_t const[]){
        { "y=", F_EXPR, D_NONE, 0, "y in terms of x: V=4" DIV "3" PI "r" CUBE "\nis y=4" DIV "3" PI "x" CUBE " (y is V, x is r)", NULL },
        { "Given:", F_CHOICE, D_NONE, 0, "Given: the rate the question\ngives", "dy/dt|dx/dt" },
        { "Rate=", F_EXPR, D_NONE, 0, "Rate: its value, e.g. 5", NULL },
        { "At x=", F_NUM, D_NONE, 1, "At x: the moment asked\n(empty: in terms of x)", "(empty: in terms of x)" } } },
    [XS_MODEL] = { "Exponential Model", "Exponential Model", 12, (field_t const[]){
        { "Model:", F_CHOICE, D_NONE, 0, "Model: as the question writes\nit (P=Ae^(kt): y is P, x is t)", "y=Ae^(kx)|y=ab^x|y=ax^n" },
        { "From:", F_CHOICE, D_NONE, 0, "From: what the question gives", "Two points|Line: gradient, intercept" },
        { "Logs:", F_CHOICE, D_NONE, 0, "Logs: ln, or log (base 10)", "ln|log" },
        { "x" S1 "=", F_NUM, D_NONE, 1, "Two points (x, y) on the model", "(Two points)" },
        { "y" S1 "=", F_NUM, D_NONE, 1, NULL, "(Two points)" },
        { "x" S2 "=", F_NUM, D_NONE, 1, NULL, "(Two points)" },
        { "y" S2 "=", F_NUM, D_NONE, 1, NULL, "(Two points)" },
        { "Gradient=", F_NUM, D_NONE, 1, "Gradient, intercept: of the\nstraight line of the logs", "(Line)" },
        { "Intercept=", F_NUM, D_NONE, 1, NULL, "(Line)" },
        { "Find y at x=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        { "Find x for y=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        ACCROW } },
    [XS_BDIST] = { "Binomial Distribution", "Binomial Distribution", 12, (field_t const[]){
        { "n=", F_WHOLE, D_NONE, 0, "X~B(n, p): n trials, p the\nprobability of each", NULL },
        { "p=", F_NUM, D_NONE, 0, NULL, NULL },
        { "Find P(X...) for (empty: none)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "X=", F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        { "X" LE, F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        { "X<", F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        { "X" GE, F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        { "X>", F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        { "P(a" LE "X" LE "b) (empty: none)", F_HEAD, D_NONE, 0, NULL, NULL },
        { "a=", F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        { "b=", F_WHOLE, D_NONE, 1, NULL, "(empty: none)" },
        ACCROW } },
    [XS_CORR] = { "Correlation Hypothesis Test", "Correlation Test", 5, (field_t const[]){
        { "r=", F_NUM, D_NONE, 0, "r: the sample's correlation\ncoefficient (PMCC)", NULL },
        { "n=", F_WHOLE, D_NONE, 1, "n: the sample size (empty: the\ncritical value is given)", "(empty: none)" },
        { "H1: " RHO, F_CHOICE, D_NONE, 0, "H1: <0 negative, >0 positive,\n\x11" "0 any correlation", "<0|>0|\x11" "0" },
        { "Level %=", F_NUM, D_NONE, 0, "Level: the significance level,\ne.g. 5 for 5%", NULL },
        { "Critical value=", F_NUM, D_NONE, 1, "Critical value: as the question\ngives it (empty: from n)", "(empty: from n)" } } },
    [XS_VARACC] = { "Variable Acceleration", "Variable Acceleration", 10, (field_t const[]){
        { "Given:", F_CHOICE, D_NONE, 0, "Given: what the question gives\nin terms of t", "s (displacement)|v (velocity)|a (acceleration)" },
        { "s=", F_EXPR, D_NONE, 0, "In terms of t (ALPHA T); with\ni, j vectors, the i part", NULL },
        { "j part=", F_EXPR, D_NONE, 1, "j part: with i, j vectors\n(empty: in a straight line)", "(empty: in a line)" },
        { "Start t=", F_NUM, D_NONE, 1, "Start: the values given at a\ntime (empty: t=0)", "(empty: 0)" },
        { "Start v=", F_NUM, D_NONE, 1, NULL, "(empty: +c)" },
        { "Start v, j=", F_NUM, D_NONE, 1, NULL, "(empty: +c)" },
        { "Start s=", F_NUM, D_NONE, 1, NULL, "(empty: +c)" },
        { "Start s, j=", F_NUM, D_NONE, 1, NULL, "(empty: +c)" },
        { "At t=", F_NUM, D_NONE, 1, "At t: the time asked\n(empty: none)", "(empty: none)" },
        ACCROW } },
    [XS_FMA] = { "Forces as Vectors: F=ma", "Forces: F=ma", 15, (field_t const[]){
        { "F" S1 " (N)", F_HEAD, D_NONE, 0, "F1, F2, F3: each force's i and\nj parts (empty: none)", "F" },
        { "i=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "j=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "F" S2 " (N, empty: none)", F_HEAD, D_NONE, 0, NULL, "F" },
        { "i=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "j=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "F" S3 " (N, empty: none)", F_HEAD, D_NONE, 0, NULL, "F" },
        { "i=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "j=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "m=", F_NUM, D_NONE, 1, "m: the mass, for a=F" DIV "m\n(empty: none)", "kg" },
        { "Start velocity u (empty: 0)", F_HEAD, D_NONE, 0, NULL, "u" },
        { "i=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "j=", F_NUM, D_NONE, 1, NULL, "(empty: 0)" },
        { "t=", F_NUM, D_NONE, 1, "t: for v=u+at (empty: none)", "(empty: none)" },
        ACCROW } },
    [XS_CONNECT] = { "Connected Particles: Pulley", "Connected Particles", 11, (field_t const[]){
        { "Set-up:", F_CHOICE, D_NONE, 0, "Set-up: as in the diagram", "Pulley: both hang|Pulley: one on a table|Tow bar: in a line" },
        { "m" S1 "=", F_EXPR, D_NONE, 0, "m1: falls, is on the table, or\npulls; a letter if not given", NULL },
        { "m" S2 "=", F_EXPR, D_NONE, 0, NULL, NULL },
        { "a=", F_NUM, D_NONE, 1, "a, T: empty to find them", "(empty: found)" },
        { "T=", F_NUM, D_NONE, 1, NULL, "(empty: found)" },
        { MU "=", F_NUM, D_NONE, 1, MU ": friction on the table", "(empty: smooth)" },
        { "Driving force=", F_NUM, D_NONE, 1, "Tow bar: the driving force,\nthe resistance on each", "(tow bar only)" },
        { "Resistance m" S1 "=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        { "Resistance m" S2 "=", F_NUM, D_NONE, 1, NULL, "(empty: none)" },
        { "g:", F_CHOICE, D_NONE, 0, "g: as the question says", "9.8|9.81|In terms of g" },
        ACCROW } },
};
#endif

/* what x_eqx.c reads in the deflated copy */
typedef struct { form_t const *forms, *sforms; } eqx_tab_t;

#endif
