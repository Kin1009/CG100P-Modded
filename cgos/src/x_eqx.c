/* CG100+ (TPL1): extra types in the Equation app's Type list (CG100+ extras
   only), below Casio's Simultaneous / Polynomial / Solver:

     Trig Solve               Eq:, From=, To= (in the angle unit)
     Simultaneous (Curves)    Eq1:, Eq2:, Eq3: (any equations, exact)
     Circle                   Through 3 Points (x1..y3) / From its Equation
     Numerical Methods        Sign Change, Newton-Raphson, Fixed-Point
                              Iteration, Trapezium Rule

   Each is a Setup screen of labelled fields in the Formula Solver's look
   (blue title, black lit row, Execute, Setup / Result tabs), then a Result
   tab of labelled rows. FORMAT turns the results exact or decimal; TOOLS has
   Input Descriptions (Setup, as Distribution's) and Show Working (Result).
   The maths is the Calculate commands' own (cas_line on trigsolve( etc.),
   so the answers, the roots rejected where the equation is undefined and the
   Working are the same as there; Calculate's Ans is not changed. */

#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "eval.h"
#include "cas.h"
#include "equation.h"
#include "eqapp.h"
#include "settings.h"
#include "x_eqx.h"
#include "vars.h"
#include "matrix.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

extern bopti_image_t img_eq_execute;
bool keypad_type(cursor_t *c, int k);
void working_view(expr_t const *q, expr_t *const *work, int nwork);     /* calc.c */
extern char working_title[48];

#define VALUE_Y 48
#define WINDOW 144                      /* six 24-row lines */
#define DEG "\x9c"
#define PI "\xe6\x4f"
#define THETA "\xe6\x47"
#define SQ "\xe5\xc2"
#define S1 "\xe5\xd1"
#define S2 "\xe5\xd2"
#define S3 "\xe5\xd3"
#define MAXF 16
#define MAXR 40
#define AL "\xe6\x40"                  /* alpha, beta, gamma, delta */
#define BE "\xe6\x41"
#define GA "\xe6\x42"
#define DE "\xe6\x43"

enum { F_EQ, F_EXPR, F_NUM, F_ANGLE, F_WHOLE,
       F_HEAD,                  /* HOMES2: a heading over the rows after it (a point, a vector): not a field */
       F_GIVEN };               /* HOMES2: what was typed elsewhere (the Polynomial editor's f(x)): shown, not edited */
enum { D_NONE, D_FROM, D_TO, D_STEPS, D_STRIPS };       /* its value while it is empty */

typedef struct {
    char const *name;           /* Casio codes, as shown */
    uint8_t kind, def, optional;
    char const *desc;           /* Input Descriptions: one or two lines ('\n'); NULL: none */
    char const *tag;            /* F_HEAD: the point's or vector's letter, for the Working's first row */
} field_t;

typedef struct {
    char const *menu, *title;
    uint8_t nf;
    field_t f[MAXF];
} form_t;

enum { X_TRIG, X_SIMULT, X_CIRCLE3, X_CIRCLE, X_SIGN, X_NEWTON, X_FIXED, X_TRAP,
       /* HOMES2: Calculate > Vector tab > TOOLS > Lines & Planes */
       X_VANGLE, X_VMEET, X_VPLANE, X_VDIST, X_VTRI,
       /* HOMES2: Equation > Polynomial > TOOLS (the editor's coefficients) */
       X_DIVA, X_DIVL, X_DIVQ, X_FACTOR, X_RPK, X_RPPLUS, X_RPINV, X_RPSQ,
       /* HOMES2: Calculate > Matrix > TOOLS > With Letters (the result only) */
       X_MDET, X_MINV, X_COUNT };

/* a point or vector: a heading, then x=, y=, z= (z empty: 2D) */
#define VEC(head, tag, d1) { head, F_HEAD, D_NONE, 0, d1, tag }, { "x=", F_NUM, D_NONE, 0, NULL, NULL }, \
    { "y=", F_NUM, D_NONE, 0, NULL, NULL }, { "z=", F_NUM, D_NONE, 1, NULL, NULL }
#define FX { "f(x)=", F_GIVEN, D_NONE, 0, "f(x): the polynomial typed in\nthe Polynomial editor", NULL }

static form_t const forms[X_COUNT] = {
    [X_TRIG] = { "Trig Solve", "Trig Solve", 3, {
        { "Eq:", F_EQ, D_NONE, 0, "Eq: the equation, in x or " THETA ",\ne.g. sin 2x=cos x" },
        { "From=", F_ANGLE, D_FROM, 0, "From: where the range starts" },
        { "To=", F_ANGLE, D_TO, 0, "To: where the range ends\n(" DEG " in Degree, rad in Radian)" } } },
    [X_SIMULT] = { "Simultaneous (Curves)", "Simultaneous Curves", 3, {
        { "Eq1:", F_EQ, D_NONE, 0, "Eq1: an equation in x and Y,\ne.g. Y=2x+1" },
        { "Eq2:", F_EQ, D_NONE, 0, "Eq2: the other one,\ne.g. x" SQ "+Y" SQ "=25" },
        { "Eq3:", F_EQ, D_NONE, 1, "Eq3: only for three letters;\nelse leave it empty" } } },
    [X_CIRCLE3] = { "Through 3 Points", "Circle: 3 Points", 6, {
        { "x" S1 "=", F_NUM, D_NONE, 0, "x" S1 ", y" S1 ": the first point" },
        { "y" S1 "=", F_NUM, D_NONE, 0, NULL },
        { "x" S2 "=", F_NUM, D_NONE, 0, "x" S2 ", y" S2 ": the second point" },
        { "y" S2 "=", F_NUM, D_NONE, 0, NULL },
        { "x" S3 "=", F_NUM, D_NONE, 0, "x" S3 ", y" S3 ": the third point" },
        { "y" S3 "=", F_NUM, D_NONE, 0, NULL } } },
    [X_CIRCLE] = { "From its Equation", "Circle: Equation", 1, {
        { "Eq:", F_EQ, D_NONE, 0, "Eq: the circle, in x and Y,\ne.g. x" SQ "+Y" SQ "-6x+4Y-12=0" } } },
    [X_SIGN] = { "Sign Change", "Sign Change", 3, {
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): a root is where f(x)=0,\ne.g. x" "\xe5\xc3" "-2x-5" },
        { "a=", F_NUM, D_NONE, 0, "a: one end of the interval" },
        { "b=", F_NUM, D_NONE, 0, "b: the other end" } } },
    [X_NEWTON] = { "Newton-Raphson", "Newton-Raphson", 3, {
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): solves f(x)=0,\ne.g. x" "\xe5\xc3" "-2x-5" },
        { "x" S1 "=", F_NUM, D_NONE, 0, "x" S1 ": the first value" },
        { "Steps=", F_WHOLE, D_STEPS, 0, "Steps: how many new values\n(x" S2 ", x" S3 ", ...), 1 to 20" } } },
    [X_FIXED] = { "Fixed-Point Iteration", "Fixed-Point", 3, {
        { "g(x)=", F_EXPR, D_NONE, 0, "g(x): the equation as x=g(x),\ne.g. the cube root of (2x+5)" },
        { "x" S1 "=", F_NUM, D_NONE, 0, "x" S1 ": the first value" },
        { "Steps=", F_WHOLE, D_STEPS, 0, "Steps: how many new values\n(x" S2 ", x" S3 ", ...), 1 to 20" } } },
    [X_TRAP] = { "Trapezium Rule", "Trapezium Rule", 4, {
        { "f(x)=", F_EXPR, D_NONE, 0, "f(x): the curve y=f(x)" },
        { "a=", F_NUM, D_NONE, 0, "a: the lower limit" },
        { "b=", F_NUM, D_NONE, 0, "b: the upper limit" },
        { "Strips=", F_WHOLE, D_STRIPS, 0, "Strips: how many strips (n),\n1 to 50" } } },
    [X_VANGLE] = { "Angle Between Vectors", "Angle Between Vectors", 8, {
        VEC("Vector a", "a", "a: the first vector, its x, y, z\n(z empty: a 2D vector)"),
        VEC("Vector b", "b", "b: the second vector\nVARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VMEET] = { "Lines Meet?", "Lines Meet?", 16, {
        VEC("Line 1: point a", "a", "Line 1 is r=a+" "\xe6\x4a" "b:\na: a point on it"),
        VEC("Line 1: direction b", "b", "b: its direction"),
        VEC("Line 2: point c", "c", "Line 2 is r=c+" "\xe6\x4b" "d:\nc: a point on it"),
        VEC("Line 2: direction d", "d", "d: its direction\nVARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VPLANE] = { "Plane Through 3 Points", "Plane: 3 Points", 12, {
        VEC("Point P", "P", "P, Q, R: three points on the\nplane, each x, y, z\n(z empty: 0)"),
        VEC("Point Q", "Q", NULL),
        VEC("Point R", "R", "VARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VDIST] = { "Point to Line Distance", "Distance to a Line", 12, {
        VEC("Point P", "P", "P: the point, its x, y, z\n(z empty: in 2D)"),
        VEC("Line: point A", "A", "The line is r=a+" "\xe6\x4a" "d:\nA: a point on it"),
        VEC("Line: direction d", "d", "d: its direction\nVARIABLE: a vector stored in\nthe Vector tab") } },
    [X_VTRI] = { "Triangle From Vectors", "Triangle From Vectors", 12, {
        VEC("Point A", "A", "A, B, C: the corners, each\nx, y, z (z empty: in 2D)"),
        VEC("Point B", "B", NULL),
        VEC("Point C", "C", "VARIABLE: a vector stored in\nthe Vector tab") } },
    [X_DIVA] = { "By x-a", "Divide by (x-a)", 2, { FX,
        { "a=", F_NUM, D_NONE, 0, "a: divides by (x-a), e.g. 2\nfor (x-2), -3 for (x+3)", NULL } } },
    [X_DIVL] = { "By px+q", "Divide by (px+q)", 3, { FX,
        { "p=", F_NUM, D_NONE, 0, "p, q: divides by (px+q),\ne.g. p=2, q=-1 for (2x-1)", NULL },
        { "q=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_DIVQ] = { "By px" SQ "+qx+r", "Divide by (px" SQ "+qx+r)", 4, { FX,
        { "p=", F_NUM, D_NONE, 0, "p, q, r: divides by px" SQ "+qx+r,\ne.g. p=1, q=0, r=-1 for x" SQ "-1", NULL },
        { "q=", F_NUM, D_NONE, 0, NULL, NULL },
        { "r=", F_NUM, D_NONE, 0, NULL, NULL } } },
    [X_FACTOR] = { "Factor Theorem", "Factor Theorem", 2, { FX,
        { "a=", F_NUM, D_NONE, 0, "a: is (x-a) a factor? e.g. 2\nfor (x-2), 1/2 for (2x-1)", NULL } } },
    [X_RPK] = { "k" AL, "New Roots k" AL, 2, { FX,
        { "k=", F_NUM, D_NONE, 0, "k: each new root is k times\nan old one: k" AL ", k" BE ", ...", NULL } } },
    [X_RPPLUS] = { AL "+k", "New Roots " AL "+k", 2, { FX,
        { "k=", F_NUM, D_NONE, 0, "k: each new root is an old\none plus k: " AL "+k, " BE "+k, ...", NULL } } },
    [X_RPINV] = { "1/" AL, "New Roots 1/" AL, 1, { FX } },
    [X_RPSQ] = { AL SQ, "New Roots " AL SQ, 1, { FX } },
    [X_MDET] = { "Determinant", "Determinant", 0, { { 0 } } },
    [X_MINV] = { "Inverse", "Inverse", 0, { { 0 } } },
};

static char const *const type_name[XQ_NTYPES] = { "Trig Solve", "Simultaneous (Curves)", "Circle", "Numerical Methods" };

char const *xq_type_name(int k) { return type_name[k]; }

/* Pictures in the style of Casio's (black, the constants blue), drawn as text */
void xq_type_icon(int k, int x, int y, bool lit)
{
    uint16_t fg = lit ? OS_WHITE : OS_BLACK, bl = lit ? 0x7bff : EQ_BLUE;
    if(k == 0) {
        int e = eq_put(x + 8, y + 15, OSF_MENU, fg, "sin x=");
        eq_put(e, y + 15, OSF_MENU, bl, "a");
    }
    else if(k == 1) {
        int e = eq_put(x + 10, y + 6, OSF_MENU, fg, "y=");
        e = eq_put(e, y + 6, OSF_MENU, bl, "a");
        eq_put(e, y + 6, OSF_MENU, fg, "x");
        e = eq_put(x + 10, y + 25, OSF_MENU, fg, "xy=");
        eq_put(e, y + 25, OSF_MENU, bl, "b");
    }
    else if(k == 2) {
        /* a circle of radius 15 and its centre */
        int cx = x + 42, cy = y + 24, r = 15;
        for(int i = -r; i <= r; i++) {
            int j = (int)lround(sqrt((double)(r * r - i * i)));
            eq_bar(cx + i, cy - j, cx + i, cy - j, fg);
            eq_bar(cx + i, cy + j, cx + i, cy + j, fg);
            eq_bar(cx - j, cy + i, cx - j, cy + i, fg);
            eq_bar(cx + j, cy + i, cx + j, cy + i, fg);
        }
        eq_bar(cx - 1, cy - 1, cx + 1, cy + 1, bl);
    }
    else {
        int e = eq_put(x + 4, y + 15, OSF_MENU, fg, "x=g(");
        e = eq_put(e, y + 15, OSF_MENU, fg, "x");
        eq_put(e, y + 15, OSF_MENU, fg, ")");
    }
}

//--- State ------------------------------------------------------------------------------

static expr_t *fx[X_COUNT][MAXF];       /* the typed fields (NULL: empty), kept while CG100+ runs */
static form_t const *form;
static expr_t **fv;                     /* its fields */
static int which, line, off;
static expr_t *given;                   /* HOMES2: F_GIVEN's f(x), as shown */
static char given_ascii[400];           /* ... and as the commands read it */
static char given_name[2];              /* HOMES2: the matrix's letter (With Letters) */
static expr_t *given_grid;              /* ... and its cells, for the Working's first row */
static char a[MAXF][200];               /* the fields as the commands read them */

typedef struct {
    char lab[64];               /* Casio codes */
    expr_t *x, *d;              /* exact, decimal (NULL: the same); both NULL: a line of text */
    bool blue;
    char const *unit;           /* after the value ("" none) */
} row_t;
static row_t rows[MAXR];
static int nrows, res_first, res_shown;
static bool res_more, res_dec, any_dec;
static char const *res_unit = "";
static expr_t **work_rows;
static int work_n;
static expr_t *work_q;

static void free_results(void)
{
    for(int i = 0; i < nrows; i++) { m2_free(rows[i].x); m2_free(rows[i].d); }
    nrows = 0;
    for(int i = 0; i < work_n; i++) m2_free(work_rows[i]);
    free(work_rows);
    work_rows = NULL;
    work_n = 0;
    m2_free(work_q);
    work_q = NULL;
}

/* an empty field's value, as shown and as given to the command */
static char const *default_shown(field_t const *f)
{
    if(f->def == D_FROM) return "0";
    if(f->def == D_TO) return ev_angle == ANGLE_DEG ? "360" : ev_angle == ANGLE_GRA ? "400" : "2" PI;
    if(f->def == D_STEPS) return "4";
    if(f->def == D_STRIPS) return "4";
    return NULL;
}
static char const *default_ascii(field_t const *f)
{
    if(f->def == D_TO) return ev_angle == ANGLE_DEG ? "360" : ev_angle == ANGLE_GRA ? "400" : "2pi";
    return default_shown(f);
}
static char const *unit_of(field_t const *f)
{
    if(f->kind != F_ANGLE) return "";
    return ev_angle == ANGLE_DEG ? DEG : ev_angle == ANGLE_GRA ? "gra" : "rad";
}

static int put_label(int x, int y, char const *s, uint16_t fg);

//--- Setup ------------------------------------------------------------------------------

static void put_unit(int y, uint16_t fg, char const *u)
{
    if(u[0]) eq_put(at_right(358) - os_text_width(OSF_MENU, u), y + 3, OSF_MENU, fg, u);
}

/* The line being typed, on a white patch (a fraction is taller than the row) */
static void draw_typed(expr_t const *e, cursor_t const *c, int x, int y)
{
    int w, up, down;
    m2_measure(e, &w, &up, &down);
    if(down < 24) down = 24;
    int ly = y;
    if(ly + down > at_bottom(192)) ly = at_bottom(192) - down;
    if(ly - up < VALUE_Y - 6) ly = VALUE_Y - 6 + up;
    if(up > 0 || down > 24 || ly != y) {
        int x1 = x + w + 4 < at_right(377) ? x + w + 4 : at_right(377);
        eq_bar(x, ly - up, x1, ly + down - 1, OS_WHITE);
    }
    m2_clip_x(x, at_right(377));
    m2_draw(e, x, ly, c);
    m2_clip_x(-1000, 1000);
}

static void pencil_at(int y)
{
    static uint16_t const pr[15] = { 0x0018, 0x003c, 0x001e, 0x00ce, 0x01e4, 0x03f0, 0x07f0,
        0x0fe0, 0x1fc0, 0x3f80, 0x7f00, 0xfe00, 0xfc00, 0xf800, 0xf000 };
    for(int j = 0; j < 15; j++)
        for(int i = 0; i < 15; i++)
            if((pr[j] >> (15 - i)) & 1) eq_bar(at_right(362 + i), y + 4 + j, at_right(362 + i), y + 4 + j, OS_WHITE);
}

static void scroll_bar(int first, int shown, int total)
{
    int track = at_bottom(192) - VALUE_Y;
    int y0 = VALUE_Y + track * first / total, y1 = VALUE_Y + track * (first + shown) / total - 1;
    eq_bar(at_right(381), y0, at_right(381), y1, OS_BLACK);
    eq_bar(at_right(380), y0 + 1, at_right(382), y1 - 1, OS_BLACK);
}

static void draw_setup_with(expr_t const *edit, cursor_t const *cur)
{
    eq_blank();
    eq_put(0, 24, OSF_MATH, EQ_BLUE, form->title);
    int nf = form->nf, edit_x = 0, edit_y = 0;
    if(line * 24 < off) off = line * 24;
    int next = (line < nf ? line + 2 : line + 1) * 24;
    if(next - off > WINDOW) off = next - WINDOW;
    for(int i = 0; i <= nf; i++) {
        int y = VALUE_Y + 24 * i - off;
        if(y < VALUE_Y || y + 24 > VALUE_Y + WINDOW) continue;
        bool lit = i == line && !edit;
        if(i == nf) {
            dsubimage(FR_X + at_right(289), FR_Y + y, &img_eq_execute, 0, lit ? 24 : 0, 90, 24, DIMAGE_NONE);
            continue;
        }
        field_t const *f = &form->f[i];
        if(f->kind == F_HEAD) { eq_put(6, y + 3, OSF_MENU, EQ_BLUE, f->name); continue; }
        if(f->kind == F_GIVEN) {
            int gx = put_label(18, y, f->name, OS_BLACK);
            if(given) {
                m2_clip_x(gx, at_right(377));
                m2_draw_color(given, gx, y, OS_BLACK);
                m2_clip_x(-1000, 1000);
            }
            continue;
        }
        uint16_t fg = lit ? OS_WHITE : OS_BLACK;
        if(lit) eq_bar(0, y, at_right(378), y + 23, OS_BLACK);
        int x = put_label(18, y, f->name, fg);
        if(f->kind == F_EQ || f->kind == F_EXPR) x += 6;
        if(edit && i == line) { edit_x = x; edit_y = y; continue; }
        if(fv[i]) {
            m2_clip_x(x, at_right(f->kind == F_ANGLE ? 340 : 358));
            m2_draw_color(fv[i], x, y, fg);
            m2_clip_x(-1000, 1000);
        }
        else if(default_shown(f)) eq_put(x, y, OSF_MATH, fg, default_shown(f));
        else if(!f->optional) eq_put(x, y, OSF_MATH, fg, "?");
        put_unit(y, fg, unit_of(f));
        if(lit) pencil_at(y);
    }
    if(edit && edit_y) draw_typed(edit, cur, edit_x, edit_y);
    if((nf + 1) * 24 > WINDOW) scroll_bar(off / 24, WINDOW / 24, nf + 1);
    eq_tab_bar(TB_SETUP);
}

static void draw_setup(void) { draw_setup_with(NULL, NULL); }

/* HOMES2: a row the lit bar can stop on (headings and f(x) are not fields) */
static bool selectable(int i) { return i >= form->nf || (form->f[i].kind != F_HEAD && form->f[i].kind != F_GIVEN); }
static void move_line(int d)
{
    int lines = form->nf + 1;
    do line = (line + lines + d) % lines; while(!selectable(line));
}
static bool is_vector_form(void) { return which >= X_VANGLE && which <= X_VTRI; }

/* HOMES2: VARIABLE on a point's rows: a vector stored in the Vector tab fills its x, y, z */
static void pick_vector(void)
{
    int head = line;
    while(head >= 0 && (head >= form->nf || form->f[head].kind != F_HEAD)) head--;
    if(head < 0) return;
    popitem_t it[26];
    char names[26][6];
    int slot[26], n = 0;
    vars_init();
    for(int i = 0; i < 26; i++) {
        int rw, cl;
        if(!mat_var_dim(MAT_SLOT(true, i), &rw, &cl) || rw * cl < 2 || rw * cl > 3 || (rw != 1 && cl != 1)) continue;
        snprintf(names[n], sizeof names[n], "Vct%c", 'A' + i);
        it[n] = (popitem_t){ names[n], NULL, 0 };
        slot[n++] = i;
    }
    if(!n) { eq_error("No Vector Stored", "Store one in the Vector tab", draw_setup); return; }
    int r = popup_list("Vector", it, n, 0, draw_setup);
    if(r < 0) return;
    int rw, cl;
    mat_var_dim(MAT_SLOT(true, slot[r]), &rw, &cl);
    for(int k = 0; k < 3; k++) {
        expr_t **f = &fv[head + 1 + k];
        m2_free(*f);
        *f = NULL;
        if(k >= rw * cl) continue;
        value_t v = mat_var_get(MAT_SLOT(true, slot[r]), rw == 1 ? 0 : k, rw == 1 ? k : 0);
        *f = m2_new(NULL, 0, false);
        if(*f) ev_show(v, v.exact ? 1 : 2, *f);
    }
}

/* Type on the lit line; first: the key pressed, or -1 to edit what is there.
   An empty line empties the field. True: HOME */
static bool enter(int first)
{
    expr_t *e = fv[line] && first < 0 ? m2_copy(fv[line], NULL, 0) : m2_new(NULL, 0, false);
    if(!e) return false;
    cursor_t c = { e, first < 0 ? e->n : 0 };
    if(first >= 0) keypad_type(&c, first);
    bool home = false;
    while(1) {
        draw_setup_with(e, &c);
        dupdate();
        int k = key_wait();
        if(k == K_EXE || k == K_OK) {
            m2_free(fv[line]);
            fv[line] = m2_empty(e) ? NULL : m2_copy(e, NULL, 0);
            if(line < form->nf) do line++; while(!selectable(line));
            break;
        }
        if(k == K_HOME) home = true;
        if(k == K_BACK || k == K_HOME) break;
        if(k == K_AC) { m2_clear(e); c.e = e; c.pos = 0; continue; }
        keypad_type(&c, k);
    }
    m2_free(e);
    return home;
}

//--- Input Descriptions -------------------------------------------------------------------

/* Distribution's panel: five lines over an OK row; UP and DOWN move a line */
static void descriptions(void)
{
    static char text[24][48];
    int n = 0, top = 0;
    for(int i = 0; i < form->nf && n < 20; i++) {
        char const *d = form->f[i].desc;
        if(!d) continue;
        if(n) text[n++][0] = 0;
        while(*d && n < 24) {
            char const *nl = strchr(d, '\n');
            size_t len = nl ? (size_t)(nl - d) : strlen(d);
            if(len > 47) len = 47;
            memcpy(text[n], d, len);
            text[n++][len] = 0;
            d += len + (nl ? 1 : 0);
            if(!nl) break;
        }
    }
    key_wait_release();
    while(1) {
        draw_setup();
        popup_dim();
        popup_frame(47, 144);
        for(int r = 0; r < 5 && top + r < n; r++)
            if(text[top + r][0]) eq_put(at_mid_x(43), at_mid_y(61 + 18 * r), OSF_MENU, OS_BLACK, text[top + r]);
        if(n > 5) {
            int y0 = 61 + 89 * top / n, y1 = 61 + 89 * (top + 5) / n - 1, x = at_mid_x(351);
            eq_bar(x, at_mid_y(y0), x, at_mid_y(y1), OS_BLACK);
            eq_bar(x - 1, at_mid_y(y0 + 1), x + 1, at_mid_y(y1 - 1), OS_BLACK);
        }
        popup_row(160, true, false, false);
        popup_badge(40, 158, 0, true);
        eq_put(at_mid_x(67), at_mid_y(160), OSF_MENU, OS_WHITE, "OK");
        dupdate();
        int k = key_wait();
        if(k == K_UP && top > 0) top--;
        if(k == K_DOWN && top + 5 < n) top++;
        if(k == K_OK || k == K_EXE || k == K_1 || k == K_BACK || k == K_AC || k == K_HOME) break;
    }
    key_wait_release();
}

//--- Execute -------------------------------------------------------------------------------

static expr_t *show(cx a)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return NULL;
    cas_show_lower = true;
    cas_show(a, e);
    cas_show_lower = false;
    return e;
}

/* a row "lab" with a (exact) and its decimal form when that differs */
static void add_row(char const *lab, cx a)
{
    if(nrows >= MAXR) return;
    row_t *r = &rows[nrows++];
    snprintf(r->lab, sizeof r->lab, "%s", lab);
    r->x = show(a);
    r->d = NULL;
    r->blue = false;
    r->unit = res_unit;
    cx d = cas_to_decimal(a);
    if(d && !cas_error && c_cmp(d, a)) { r->d = show(d); any_dec = true; }
}

static void add_text(char const *t, bool blue)
{
    if(nrows >= MAXR) return;
    row_t *r = &rows[nrows++];
    snprintf(r->lab, sizeof r->lab, "%s", t);
    r->x = r->d = NULL;
    r->blue = blue;
    r->unit = "";
}

/* one Working line as text: its label, then its line or expression */
static void work_line_text(int i, char *out, int size)
{
    char const *l = cas_work_label(i);
    char t[64] = "";
    if(cas_work_txt(i)[0]) cas_work_row_text(i, t, sizeof t);
    else if(cas_work_expr(i)) {
        expr_t *e = show(cas_work_expr(i));
        if(e) { m2_to_linear(e, t, sizeof t); m2_free(e); }
    }
    snprintf(out, size, "%s%s%s", l ? l : "", l && l[0] && t[0] ? " " : "", t);
}

/* "(a, b)" or "(a, b, c)" */
static cx point_row(char const *lab, cx p)
{
    if(nrows >= MAXR || c_type(p) != C_LIST || c_n(p) < 2 || c_n(p) > 3) return 0;
    row_t *r = &rows[nrows++];
    snprintf(r->lab, sizeof r->lab, "%s", lab);
    r->blue = false;
    r->unit = "";
    r->x = r->d = NULL;
    int n = c_n(p);
    for(int pass = 0; pass < 2; pass++) {
        cx v[3];
        bool same = true;
        for(int i = 0; i < n; i++) {
            v[i] = pass ? cas_to_decimal(c_arg(p, i)) : c_arg(p, i);
            if(c_cmp(v[i], c_arg(p, i))) same = false;
        }
        if(pass) { if(same) break; any_dec = true; }
        expr_t *e = m2_new(NULL, 0, false);
        if(!e) break;
        cursor_t c = { e, 0 };
        m2_insert_char(&c, '(');
        for(int i = 0; i < n; i++) {
            expr_t *ei = show(v[i]);
            if(!ei) continue;
            if(i) m2_insert_string(&c, ", ");
            m2_insert_expr(&c, ei);
            m2_free(ei);
        }
        m2_insert_char(&c, ')');
        if(pass) r->d = e; else r->x = e;
    }
    return p;
}

/* HOMES2: a matrix {{..},{..}} as the 2D template (dec: its numbers as decimals) */
static expr_t *grid_of(cx m, bool dec)
{
    int rws = c_n(m), cls = c_type(c_arg(m, 0)) == C_LIST ? c_n(c_arg(m, 0)) : 0;
    expr_t *e = m2_new(NULL, 0, false);
    if(!e || !rws || !cls) return e;
    cursor_t c = { e, 0 };
    m2_insert_grid(&c, rws, cls);
    for(int i = 0; i < e->n; i++) {
        if(e->it[i].kind != IT_GRID) continue;
        for(int k = 0; k < rws * cls; k++) {
            cx v = c_arg(c_arg(m, k / cls), k % cls);
            if(dec) v = cas_to_decimal(v);
            expr_t *ev = show(v), *cell = m2_grid_cell(&e->it[i], k);
            if(ev && cell) { cursor_t cc = { cell, 0 }; m2_insert_expr(&cc, ev); }
            m2_free(ev);
        }
        break;
    }
    return e;
}

/* HOMES2: the Working's expression on the first row whose label starts with lab, or 0 */
static cx work_find(char const *lab)
{
    for(int i = 0; i < cas_work_n(); i++) {
        char const *l = cas_work_label(i);
        if(l && !strncmp(l, lab, strlen(lab)) && cas_work_expr(i)) return cas_work_expr(i);
    }
    return 0;
}
static void work_notes(char const *const *words, int n)
{
    for(int i = 0; i < cas_work_n(); i++) {
        char const *l = cas_work_label(i);
        for(int j = 0; l && j < n; j++) if(strstr(l, words[j])) { add_text(l, true); break; }
    }
}

/* HOMES2: Casio text of a short expression */
static void linear(expr_t const *e, char *out, int size)
{
    out[0] = 0;
    if(e) m2_to_linear(e, out, size);
}

/* "x" with subscript n (the OS's subscript 1 is on another page) */
static void sub_name(char *out, int size, char const *letter, int n)
{
    char d[8];
    snprintf(d, sizeof d, "%d", n);
    int len = snprintf(out, size, "%s", letter);
    for(char const *p = d; *p && len < size - 3; p++)
        len += snprintf(out + len, size - len, *p == '1' ? S1 : "\xe7%c", *p);
    snprintf(out + len, size - len, "=");
}

/* (x-a)^2+(y-b)^2=r^2 from {centre, radius} */
static cx circle_eq(cx cr)
{
    if(c_type(cr) != C_LIST || c_n(cr) != 2) return 0;
    cx p = c_arg(cr, 0), r = c_arg(cr, 1);
    if(c_type(p) != C_LIST || c_n(p) != 2) return 0;
    cx X = c_sym(S_X), Y = c_sym('Y' - 'A');
    cx l = c_add(c_pow(c_sub(X, c_arg(p, 0)), c_int(2)), c_pow(c_sub(Y, c_arg(p, 1)), c_int(2)));
    return c_rel(R_EQ, l, cas_simplify(c_pow(r, c_int(2))));
}

/* x typed with the x key becomes X (the circle tools work in X and Y) */
static void x_to_X(char *s)
{
    for(char *p = s; *p; p++) {
        bool before = p > s && ((p[-1] >= 'a' && p[-1] <= 'z') || (p[-1] >= 'A' && p[-1] <= 'Z'));
        bool after = (p[1] >= 'a' && p[1] <= 'z') || (p[1] >= 'A' && p[1] <= 'Z');
        if(*p == 'x' && !before && !after) *p = 'X';
    }
}

static void (*err_behind)(void);        /* HOMES2: the screen under an error (NULL: the Setup) */
static void error(char const *l1, char const *l2) { eq_error(l1, l2, err_behind ? err_behind : draw_setup); }
static bool run_cmd(char const *cmd);

static bool execute(void)
{
    static char cmd[2600];
    free_results();
    res_first = 0;
    res_dec = any_dec = false;
    res_unit = "";
    char const *head = NULL;
    for(int i = 0; i < form->nf; i++) {
        field_t const *f = &form->f[i];
        if(f->kind == F_HEAD) head = f->name;
        if(f->kind == F_HEAD || f->kind == F_GIVEN) { a[i][0] = 0; continue; }
        if(fv[i]) m2_to_ascii(fv[i], a[i], sizeof a[i]);
        else if(default_ascii(f)) snprintf(a[i], sizeof a[i], "%s", default_ascii(f));
        else if(f->optional) a[i][0] = 0;
        else {
            char t[64];
            if(head) snprintf(t, sizeof t, "Fill in %s (%s)", f->name, head);
            else snprintf(t, sizeof t, "Fill in %s", f->name);
            line = i;
            error("Missing Value", t);
            return false;
        }
    }
    char const *letter = strstr(a[0], "theta") ? "theta" : "x";
    char const *P = given_ascii;
    switch(which) {
    case X_VANGLE: case X_VMEET: case X_VPLANE: case X_VDIST: case X_VTRI: {
        /* (x,y,z) for each heading; 2D when every z is empty (a plane: z empty is 0) */
        bool three = which == X_VPLANE;
        for(int i = 0; i < form->nf; i++) if(form->f[i].name[0] == 'z' && a[i][0]) three = true;
        static char const *const name[5] = { "vangle(", "vmeet(", "vplane(", "vdist(", "vtri(" };
        int len = snprintf(cmd, sizeof cmd, "%s", name[which - X_VANGLE]);
        for(int i = 0; i < form->nf; i++) {
            if(form->f[i].kind != F_HEAD) continue;
            len += snprintf(cmd + len, sizeof cmd - len, "%s(%s,%s", i ? "," : "", a[i + 1], a[i + 2]);
            if(three) len += snprintf(cmd + len, sizeof cmd - len, ",%s", a[i + 3][0] ? a[i + 3] : "0");
            len += snprintf(cmd + len, sizeof cmd - len, ")");
        }
        snprintf(cmd + len, sizeof cmd - len, ")");
        break; }
    case X_DIVA: snprintf(cmd, sizeof cmd, "polydiv(%s,x-(%s))", P, a[1]); break;
    case X_DIVL: snprintf(cmd, sizeof cmd, "polydiv(%s,(%s)x+(%s))", P, a[1], a[2]); break;
    case X_DIVQ: snprintf(cmd, sizeof cmd, "polydiv(%s,(%s)x^(2)+(%s)x+(%s))", P, a[1], a[2], a[3]); break;
    case X_FACTOR: snprintf(cmd, sizeof cmd, "factorthm(%s,%s)", P, a[1]); break;
    case X_RPK: case X_RPPLUS: snprintf(cmd, sizeof cmd, "rootmap(%s,%d,%s)", P, which == X_RPK ? 1 : 2, a[1]); break;
    case X_RPINV: case X_RPSQ: snprintf(cmd, sizeof cmd, "rootmap(%s,%d,0)", P, which == X_RPINV ? 3 : 4); break;
    case X_TRIG: snprintf(cmd, sizeof cmd, "trigsolve(%s,%s,%s,%s)", a[0], letter, a[1], a[2]); break;
    case X_SIMULT:
        if(a[2][0]) snprintf(cmd, sizeof cmd, "simult(%s,%s,%s)", a[0], a[1], a[2]);
        else snprintf(cmd, sizeof cmd, "simult(%s,%s)", a[0], a[1]);
        break;
    case X_CIRCLE3: snprintf(cmd, sizeof cmd, "circle3((%s,%s),(%s,%s),(%s,%s))", a[0], a[1], a[2], a[3], a[4], a[5]); break;
    case X_CIRCLE: x_to_X(a[0]); snprintf(cmd, sizeof cmd, "circle(%s)", a[0]); break;
    case X_SIGN: snprintf(cmd, sizeof cmd, "signchange(%s,%s,%s)", a[0], a[1], a[2]); break;
    case X_NEWTON: snprintf(cmd, sizeof cmd, "newton(%s,%s,%s)", a[0], a[1], a[2]); break;
    case X_FIXED: snprintf(cmd, sizeof cmd, "fixedpt(%s,%s,%s)", a[0], a[1], a[2]); break;
    case X_TRAP: snprintf(cmd, sizeof cmd, "trap(%s,%s,%s,%s)", a[0], a[1], a[2], a[3]); break;
    }
    if(which == X_NEWTON || which == X_FIXED || which == X_TRAP) {
        double n = atof(a[which == X_TRAP ? 3 : 2]);
        int max = which == X_TRAP ? 50 : 20;
        if(!(n >= 1 && n <= max && n == floor(n))) {
            error("Range ERROR", which == X_TRAP ? "Strips: a whole number 1 to 50" : "Steps: a whole number 1 to 20");
            return false;
        }
    }
    return run_cmd(cmd);
}

/* The command built from the fields (or the matrix's cells): the Result's rows */
static bool run_cmd(char const *cmd)
{
    free_results();
    res_first = 0;
    res_dec = any_dec = false;
    res_unit = "";
    char const *letter = strstr(a[0], "theta") ? "theta" : "x";
    expr_t *out = m2_new(NULL, 0, false);
    if(!out) return false;
    int code = EV_SYNTAX;
    cas_keep_ans = true;
    cas_show_paren = which >= X_VANGLE;     /* HOMES2: (1, 2, 3), not braces, in the Working */
    cas_show_lower = which >= X_DIVA;       /* ... and its letters as on the Result (w, k; the lines' L, M stay) */
    bool ok = cas_line(cmd, out, &code);
    cas_show_paren = cas_show_lower = false;
    cas_keep_ans = false;
    if(!ok || code != EV_OK) {
        m2_free(out);
        char const *why = ok ? ev_reason : NULL;
        /* a reason that names the typed command's arguments says nothing here */
        if(why && (strchr(why, '(') || strchr(why, ':') || strstr(why, "Check the brackets")))
            why = which >= X_MDET ? "Check each entry" : "Check each field";
        if(ok && code == EV_MATH && which == X_MINV) why = "det=0: no inverse";
        error(ev_message(ok ? code : EV_SYNTAX), why);
        return false;
    }
    work_rows = cas_work_rows;
    work_n = cas_work_nrows;
    cas_work_rows = NULL;
    cas_work_nrows = 0;
    cx v = cas_last;
    char lab[40];
    if(!v) {
        /* a word for an answer: No Solution, Sign Change ... */
        if(which == X_SIGN) {
            cx f = cas_parse(a[0]), lo = cas_parse(a[1]), hi = cas_parse(a[2]);
            double fa, fb;
            bool jump = false;
            int sym = f ? cas_main_symbol(f) : -1;
            int k = f && lo && hi && !cas_error ? cas_signchange(f, sym >= 0 ? sym : S_X, lo, hi, &fa, &fb, &jump) : -1;
            if(k >= 0) {
                char xa[24], xb[24], na[24], nb[24];
                ev_num_text(cas_eval(lo, NULL), 10, '-', xa, sizeof xa);
                ev_num_text(cas_eval(hi, NULL), 10, '-', xb, sizeof xb);
                ev_num_text(fa, 10, '\x87', na, sizeof na);
                ev_num_text(fb, 10, '\x87', nb, sizeof nb);
                snprintf(lab, sizeof lab, "f(%s)=%s", xa, na); add_text(lab, false);
                snprintf(lab, sizeof lab, "f(%s)=%s", xb, nb); add_text(lab, false);
                if(jump) { add_text("f is not continuous between", true); add_text("them: no conclusion", true); }
                else if(k) {
                    add_text("Sign change and f continuous:", true);
                    snprintf(lab, sizeof lab, "a root lies in %s<x<%s", xa, xb);
                    add_text(lab, true);
                }
                else { add_text("Same sign: no root shown", true); add_text("(there may be an even number)", true); }
            }
        }
        if(which == X_VMEET) {
            char t[40];
            linear(out, t, sizeof t);
            add_text(strncmp(t, "Parallel", 8) ? "Skew" : "Parallel", false);
            add_text("The lines do not meet", true);
        }
        if(which == X_FACTOR) {
            /* f(a), then the factor theorem's conclusion in words */
            cx p = cas_parse(given_ascii), at = cas_parse(a[1]);
            if(p && at && !cas_error) {
                cx fa = cas_simplify(cas_subst(p, S_X, at));
                int64_t P, Q;
                cx X1 = c_sym(S_X), fac = c_rational(at, &P, &Q) ? c_sub(c_mul(c_int(Q), X1), c_int(P)) : c_sub(X1, at);
                char av[24], ft[40], lab[64];
                linear(fv[1], av, sizeof av);
                expr_t *fe = show(cas_simplify(fac));
                linear(fe, ft, sizeof ft);
                m2_free(fe);
                snprintf(lab, sizeof lab, "f(%s)=", av);
                if(!cas_error) add_row(lab, fa);
                if(c_is(fa, 0)) snprintf(lab, sizeof lab, "f(%s)=0: (%s) is a factor", av, ft);
                else snprintf(lab, sizeof lab, "Not 0: (%s) is not a factor", ft);
                add_text(lab, true);
                if(!c_is(fa, 0)) add_row("Remainder=", fa);
            }
        }
        if(!nrows && nrows < MAXR) {
            row_t *r = &rows[nrows++];
            r->lab[0] = 0;
            r->x = out;
            out = NULL;
            r->d = NULL;
            r->blue = false;
            r->unit = "";
        }
        m2_free(out);
        goto done;
    }
    m2_free(out);
    switch(which) {
    case X_TRIG: {
        res_unit = ev_angle == ANGLE_DEG ? DEG : "";
        snprintf(lab, sizeof lab, "%s=", letter[0] == 't' ? THETA : "x");
        {   /* "Every root in 0<=x<=360:" first, in blue */
            char ends[2][24], head[64];
            for(int e = 0; e < 2; e++) {
                if(fv[e + 1]) m2_to_linear(fv[e + 1], ends[e], sizeof ends[e]);
                else snprintf(ends[e], sizeof ends[e], "%s", default_shown(&form->f[e + 1]));
            }
            snprintf(head, sizeof head, "Every root in %s\x10%s\x10%s%s:", ends[0], letter[0] == 't' ? THETA : "x", ends[1], res_unit);
            add_text(head, true);
        }
        if(c_type(v) == C_LIST) for(int i = 0; i < c_n(v); i++) add_row(lab, c_arg(v, i));
        else add_row(lab, v);
        /* the roots left out where the equation is undefined, with the reason (the Working's own rows, small, in blue) */
        for(int i = 0; i < cas_work_n(); i++) {
            char const *l = cas_work_label(i);
            if(!l || strncmp(l, "Rejected", 8)) continue;
            for(int j = i; j <= i + 1 && j < cas_work_n() && nrows < MAXR; j++) {
                char const *lj = cas_work_label(j);
                if(j > i && (!lj || !strstr(lj, "there"))) break;
                char t[64];
                work_line_text(j, t, sizeof t);
                add_text(t, true);
            }
        }
        break; }
    case X_SIMULT: {
        /* one set {x=.., Y=..}, or a list of them */
        bool many = c_type(v) == C_LIST && c_n(v) && c_type(c_arg(v, 0)) == C_LIST;
        int ns = many ? c_n(v) : 1;
        for(int s = 0; s < ns; s++) {
            cx set = many ? c_arg(v, s) : v;
            if(ns > 1) { snprintf(lab, sizeof lab, "Solution %d", s + 1); add_text(lab, true); }
            int n = c_type(set) == C_LIST ? c_n(set) : 1;
            cx el[8];
            for(int i = 0; i < n && i < 8; i++) el[i] = n == 1 && c_type(set) != C_LIST ? set : c_arg(set, i);
            if(n > 8) n = 8;
            /* x before y before z, as written */
            for(int i = 1; i < n; i++)
                for(int j = i; j > 0; j--) {
                    cx p = el[j - 1], q = el[j];
                    int sp = c_type(p) == C_REL && c_type(c_arg(p, 0)) == C_SYM ? c_kind(c_arg(p, 0)) : 99;
                    int sq = c_type(q) == C_REL && c_type(c_arg(q, 0)) == C_SYM ? c_kind(c_arg(q, 0)) : 99;
                    if(sp == S_X) sp = 'X' - 'A';           /* x with X */
                    if(sq == S_X) sq = 'X' - 'A';
                    if(sq < sp) { el[j - 1] = q; el[j] = p; }
                }
            for(int i = 0; i < n; i++) add_row("", el[i]);
        }
        break; }
    case X_CIRCLE3: case X_CIRCLE: {
        cx cr = which == X_CIRCLE ? v : cas_circle(v);
        if(cr && !cas_error && c_type(cr) == C_LIST && c_n(cr) == 2) {
            point_row("Centre=", c_arg(cr, 0));
            add_row("Radius=", c_arg(cr, 1));
            cx e = circle_eq(cr);
            if(e && !cas_error) add_row("", e);
        }
        if(which == X_CIRCLE3) add_row("", cas_subst(v, 'X' - 'A', c_sym(S_X)));      /* x as the x key types it */
        break; }
    case X_NEWTON: case X_FIXED: {
        int n = c_type(v) == C_LIST ? c_n(v) : 0;
        for(int i = 0; i < n; i++) { sub_name(lab, sizeof lab, "x", i + 1); add_row(lab, c_arg(v, i)); }
        break; }
    case X_TRAP:
        add_row("Estimate=", v);
        break;
    case X_VANGLE: {
        cx c = work_find("cos");
        res_unit = DEG;
        add_row("Angle=", v);
        res_unit = "";
        if(c) add_row("cos(Angle)=", c);
        static char const *const w[1] = { "perpendicular" };
        work_notes(w, 1);
        break; }
    case X_VMEET:
        point_row("Meet at ", v);
        break;
    case X_VPLANE: {
        cx n = work_find("n=");
        add_row("Plane: ", v);
        if(n) point_row("Normal n=", n);
        break; }
    case X_VDIST:
        add_row("Distance=", v);
        break;
    case X_VTRI: {
        add_row("Area=", v);
        static char const *const side[3] = { "|AB|=", "|AC|=", "|BC|=" };
        for(int i = 0; i < 3; i++) { cx s = work_find(side[i]); if(s) add_row(side[i], s); }
        static char const *const w[3] = { "right angle", "isosceles", "equilateral" };
        work_notes(w, 3);
        break; }
    case X_DIVA: case X_DIVL: case X_DIVQ:
        if(c_type(v) == C_LIST && c_n(v) == 2) {
            add_row("Quotient=", c_arg(v, 0));
            add_row("Remainder=", c_arg(v, 1));
            if(c_is(c_arg(v, 1), 0)) add_text("Remainder 0: it is a factor", true);
        }
        break;
    case X_RPK: case X_RPPLUS: case X_RPINV: case X_RPSQ: {
        /* "New roots: 2a, 2b, 2c" (alpha, beta ...), then the equation */
        static char const *const gr[4] = { AL, BE, GA, DE };
        char k[24] = "", t[64] = "New roots: ";
        linear(fv[1], k, sizeof k);
        int deg = 0;
        cx cf[9];
        cx p = cas_parse(given_ascii);
        if(p && !cas_error) deg = cas_poly(cas_expand(p), S_X, cf, 8);
        for(int i = 0; i < deg && i < 4; i++) {
            size_t l = strlen(t);
            char const *g = gr[i];
            if(which == X_RPK) snprintf(t + l, sizeof t - l, "%s%s%s", i ? ", " : "", k, g);
            else if(which == X_RPPLUS) snprintf(t + l, sizeof t - l, "%s%s%s%s", i ? ", " : "", g, k[0] == '-' || k[0] == '\x87' ? "" : "+", k);
            else if(which == X_RPINV) snprintf(t + l, sizeof t - l, "%s1/%s", i ? ", " : "", g);
            else snprintf(t + l, sizeof t - l, "%s%s" SQ, i ? ", " : "", g);
        }
        if(deg > 4) { size_t l = strlen(t); snprintf(t + l, sizeof t - l, ", ..."); }
        add_text(t, true);
        add_row("", v);
        break; }
    case X_MDET: {
        char lab[16];
        snprintf(lab, sizeof lab, "det %s=", given_name);
        add_row(lab, v);
        cx s = work_find("Singular");
        int u = -1;
        for(int q = 0; q < S_PI && u < 0; q++) if(!c_free_of(v, q)) u = q;
        if(s && u >= 0) {
            /* "No inverse when x=3/2" */
            char nm[16] = "", lab[24];
            expr_t *ne = show(c_sym(u));
            linear(ne, nm, sizeof nm);
            m2_free(ne);
            snprintf(lab, sizeof lab, "%s=", nm);
            add_text("No inverse (singular) when", true);
            if(c_type(s) == C_LIST) for(int i = 0; i < c_n(s); i++) add_row(lab, c_arg(s, i));
            else add_row(lab, s);
        }
        else {
            static char const *const w[2] = { "singular", "has an inverse" };
            work_notes(w, 2);
        }
        break; }
    case X_MINV: {
        /* A^-1 = 1/det x the adjugate, as written */
        cx det = work_find("det=");
        if(!det || c_is(det, 0) || nrows >= MAXR) break;
        int n = c_n(v);
        cx adj[3];
        for(int i = 0; i < n && i < 3; i++) {
            cx rw[3];
            for(int j = 0; j < n && j < 3; j++) rw[j] = cas_simplify(c_mul(c_arg(c_arg(v, i), j), det));
            adj[i] = c_list(rw, n);
        }
        cx am = c_list(adj, n);
        row_t *r = &rows[nrows++];
        r->lab[0] = 0;
        r->blue = false;
        r->unit = "";
        r->x = r->d = NULL;
        for(int pass = 0; pass < 2; pass++) {
            /* FORMAT: the inverse's own entries as decimals */
            if(pass) { cx dv = cas_to_decimal(v); if(!dv || cas_error || !c_cmp(dv, v)) break; any_dec = true; }
            expr_t *e = m2_new(NULL, 0, false), *de = show(det), *ge = grid_of(pass ? v : am, pass);
            if(e && de && ge) {
                cursor_t c = { e, 0 };
                m2_insert_string(&c, given_name);
                m2_insert_pow(&c, "\x87" "1");
                m2_insert_char(&c, '=');
                if(pass) {
                    m2_insert_expr(&c, ge);
                    int ww, up, down;
                    m2_measure(e, &ww, &up, &down);
                    if(ww > 340) {
                        /* too wide for 10-figure decimals */
                        m2_clear(e);
                        c = (cursor_t){ e, 0 };
                        /* (1/det to 3 figures) x the adjugate */
                        double f = 1 / cas_eval(det, NULL);
                        char t[24];
                        snprintf(t, sizeof t, "%.3g", f);
                        expr_t *ae = grid_of(am, false), *fe = isfinite(f) ? show(c_flt(atof(t))) : NULL;
                        m2_insert_string(&c, given_name);
                        m2_insert_pow(&c, "\x87" "1");
                        m2_insert_char(&c, '=');
                        if(fe) { m2_insert_expr(&c, fe); m2_insert_char(&c, 0xa9); }
                        if(ae) m2_insert_expr(&c, ae);
                        m2_free(ae);
                        m2_free(fe);
                    }
                    m2_free(de); m2_free(ge); r->d = e; continue;
                }
                m2_insert_frac(&c);
                m2_insert_char(&c, '1');
                m2_down(&c);
                m2_insert_expr(&c, de);
                m2_right(&c);
                m2_insert_expr(&c, ge);
            }
            m2_free(de);
            m2_free(ge);
            if(pass) r->d = e; else r->x = e;
        }
        break; }
    }
    /* what the Working concludes, under the numbers (trapezium: over- or underestimate; iteration: converges, staircase or cobweb) */
    for(int i = 0; i < cas_work_n() && (which == X_TRAP || which == X_FIXED || which == X_NEWTON); i++) {
        char const *l = cas_work_label(i);
        if(l && (strstr(l, "estimate") || strstr(l, "onverge") || strstr(l, "diagram"))) add_text(l, true);
    }
done:
    /* the Working's first row: what was given */
    work_q = m2_new(NULL, 0, false);
    if(work_q) {
        cursor_t c = { work_q, 0 };
        if(which >= X_MDET && given_grid) {
            m2_insert_string(&c, given_name);
            m2_insert_char(&c, '=');
            m2_insert_expr(&c, given_grid);
        }
        for(int i = 0; i < form->nf; i++) {
            field_t const *f = &form->f[i];
            if(f->kind == F_GIVEN && given) {
                m2_insert_string(&c, f->name);
                m2_insert_expr(&c, given);
                continue;
            }
            if(f->kind == F_HEAD) {
                /* a=(1, 2, 3) */
                if(c.pos) m2_insert_string(&c, ", ");
                m2_insert_string(&c, f->tag);
                m2_insert_string(&c, "=(");
                for(int k = 1; k <= 3; k++) {
                    if(k == 3 && !fv[i + 3]) break;
                    if(k > 1) m2_insert_string(&c, ", ");
                    if(fv[i + k]) m2_insert_expr(&c, fv[i + k]);
                }
                m2_insert_char(&c, ')');
                i += 3;
                continue;
            }
            if(!fv[i] && !default_shown(f)) continue;
            if(c.pos) m2_insert_string(&c, ", ");
            m2_insert_string(&c, f->name);
            if(fv[i]) m2_insert_expr(&c, fv[i]);
            else m2_insert_string(&c, default_shown(f));
            if(f->kind == F_ANGLE && ev_angle == ANGLE_DEG) m2_insert_string(&c, DEG);
        }
    }
    return true;
}

//--- Result -------------------------------------------------------------------------------

/* a label in the maths font; a subscript digit is 6 px narrower than its cell (as the Formula Solver's names) */
static int put_label(int x, int y, char const *s, uint16_t fg)
{
    char part[40];
    while(*s) {
        int n = 0, sub = 0;
        while(s[n]) {
            if((uint8_t)s[n] == 0xe5 && (uint8_t)s[n + 1] >= 0xd1 && (uint8_t)s[n + 1] <= 0xd3) { sub = 2; break; }
            if((uint8_t)s[n] == 0xe7 && s[n + 1] >= '0' && s[n + 1] <= '9') { sub = 2; break; }
            n++;
        }
        n += sub;
        if(n >= (int)sizeof part) n = sizeof part - 1;
        memcpy(part, s, n);
        part[n] = 0;
        x = eq_put(x, y, OSF_MATH, fg, part);
        if(sub) x -= 6;
        s += n;
    }
    return x;
}

static void draw_result(void)
{
    eq_blank();
    eq_put(0, 24, OSF_MATH, EQ_BLUE, form->title);
    int top = VALUE_Y;
    res_more = false;
    res_shown = 0;
    for(int i = res_first; i < nrows; i++) {
        row_t const *r = &rows[i];
        expr_t const *e = res_dec && r->d ? r->d : r->x;
        if(!e) {
            if(top + 24 > VALUE_Y + WINDOW) { res_more = true; break; }
            eq_put(18, top + 3, OSF_MENU, r->blue ? EQ_BLUE : OS_BLACK, r->lab);
            top += 24;
            res_shown++;
            continue;
        }
        int w, up, down;
        m2_measure(e, &w, &up, &down);
        if(up < 0) up = 0;
        int h = up + (down > 24 ? down : r->blue ? down + 4 : 24);
        if(res_shown && top + h > VALUE_Y + WINDOW) { res_more = true; break; }
        int x = put_label(18, top + up, r->lab, OS_BLACK);
        m2_clip_x(x, at_right(r->unit[0] ? 362 : 377));
        if(r->blue) m2_draw_color(e, x, top + up, EQ_BLUE);
        else m2_draw(e, x, top + up, NULL);
        m2_clip_x(-1000, 1000);
        if(r->unit[0] && !r->blue) eq_put(x + w, top + up, OSF_MATH, OS_BLACK, r->unit);      /* x=30 then the degree sign, as written */
        top += h;
        res_shown++;
    }
    if(res_first || res_more) scroll_bar(res_first, res_shown, nrows);
    eq_tab_bar(TB_SOLVED);
}

static void show_work(void)
{
    if(!work_n) { eq_error("No Working", NULL, draw_result); return; }
    snprintf(working_title, sizeof working_title, "Working: %s", form->title);
    working_view(work_q, work_rows, work_n);
}

//--- Keys ----------------------------------------------------------------------------------

/* The Result tab until BACK (false) or HOME (true) */
static bool result_screen(void)
{
    while(1) {
        draw_result();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&(cursor_t){ NULL, 0 }, k); continue; }
        if(k == K_BACK || k == K_PREVTAB) return false;
        else if(k == K_FORMAT) { if(any_dec) res_dec = !res_dec; }
        else if(k == K_TOOLS) {
            static popitem_t const it[1] = { { "Show Working", NULL, 0 } };
            if(popup_list("Tools", it, 1, 0, draw_result) == 0) show_work();
        }
        else if(k == K_UP && res_first) res_first--;
        else if(k == K_DOWN && res_more) res_first++;
    }
}

/* One form until it is left. True: HOME */
static bool run_form(int w)
{
    which = w;
    form = &forms[w];
    fv = fx[w];
    line = off = 0;
    err_behind = NULL;
    while(!selectable(line)) line++;
    bool result = false;
    key_wait_release();
    while(1) {
        if(result) { if(result_screen()) return true; result = false; }
        draw_setup();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&(cursor_t){ NULL, 0 }, k); continue; }
        if(k == K_BACK || k == K_PREVTAB) return false;
        if(k == K_SETTINGS) { settings_menu(draw_setup); continue; }
        if(k == K_TOOLS) {
            static popitem_t const it[1] = { { "Input Descriptions", NULL, 0 } };
            if(popup_list("Tools", it, 1, 0, draw_setup) == 0) descriptions();
            continue;
        }
        if(k == K_UP) move_line(-1);
        else if(k == K_DOWN) move_line(1);
        else if(k == K_VARIABLE && is_vector_form()) pick_vector();
        else if(k == K_NEXTTAB) result = execute();
        else if(line == form->nf) { if(k == K_EXE || k == K_OK) result = execute(); }
        else if(k == K_DEL || k == K_AC) { m2_free(fv[line]); fv[line] = NULL; }
        else if(k == K_EXE || k == K_OK || k == K_RIGHT) { if(enter(-1)) return true; }
        else if(eq_types_something(k)) { if(enter(k)) return true; }
    }
}

bool xq_run(int k, void (*behind)(void))
{
    static int last_c, last_n;
    if(k == 0) return run_form(X_TRIG);
    if(k == 1) return run_form(X_SIMULT);
    if(k == 2) {
        static popitem_t const it[2] = { { "Through 3 Points", NULL, 0 }, { "From its Equation", NULL, 0 } };
        int r = popup_list("Circle", it, 2, last_c, behind);
        if(r < 0) return false;
        last_c = r;
        return run_form(X_CIRCLE3 + r);
    }
    static popitem_t const it[4] = { { "Sign Change", NULL, 0 }, { "Newton-Raphson", NULL, 0 },
        { "Fixed-Point Iteration", NULL, 0 }, { "Trapezium Rule", NULL, 0 } };
    int r = popup_list("Numerical Methods", it, 4, last_n, behind);
    if(r < 0) return false;
    last_n = r;
    return run_form(X_SIGN + r);
}

//--- HOMES2: Calculate's Vector and Matrix tabs, Equation's Polynomial ---------------------------

bool xq_vectors(void (*behind)(void))
{
    static int last;
    static popitem_t const it[5] = { { "Angle Between Vectors", NULL, 0 }, { "Lines Meet?", NULL, 0 },
        { "Plane Through 3 Points", NULL, 0 }, { "Point to Line Distance", NULL, 0 }, { "Triangle From Vectors", NULL, 0 } };
    int r = popup_list("Lines & Planes", it, 5, last, behind);
    if(r < 0) return false;
    last = r;
    return run_form(X_VANGLE + r);
}

bool xq_poly(int tool, value_t const *c, int deg, void (*behind)(void))
{
    static int last_d, last_r;
    if(deg < 1 || deg > 8) return false;
    if(c[0].d == 0) { eq_error("Math ERROR", "The first coefficient is 0", behind); return false; }
    /* f(x) from the editor's coefficients, highest power first */
    int len = 0;
    for(int i = 0; i <= deg; i++) {
        expr_t *e = m2_new(NULL, 0, false);
        char t[80] = "0";
        if(e) { ev_show(c[i], c[i].exact ? 1 : 2, e); m2_to_ascii(e, t, sizeof t); m2_free(e); }
        int p = deg - i;
        if(p > 1) len += snprintf(given_ascii + len, sizeof given_ascii - len, "%s(%s)x^(%d)", i ? "+" : "", t, p);
        else if(p == 1) len += snprintf(given_ascii + len, sizeof given_ascii - len, "+(%s)x", t);
        else len += snprintf(given_ascii + len, sizeof given_ascii - len, "+(%s)", t);
    }
    m2_free(given);
    given = NULL;
    cas_reset();
    cx p = cas_parse(given_ascii);
    if(p && !cas_error) given = show(cas_expand(p));
    cas_reset();
    int w;
    if(tool == 0) {
        static popitem_t const it[3] = { { "By x-a", NULL, 0 }, { "By px+q", NULL, 0 }, { "By px" SQ "+qx+r", NULL, 0 } };
        int r = popup_list("Divide", it, 3, last_d, behind);
        if(r < 0) return false;
        w = X_DIVA + (last_d = r);
    }
    else if(tool == 1) w = X_FACTOR;
    else {
        static popitem_t const it[4] = { { "k" AL, NULL, 0 }, { AL "+k", NULL, 0 }, { "1/" AL, NULL, 0 }, { AL SQ, NULL, 0 } };
        int r = popup_list("New Roots", it, 4, last_r, behind);
        if(r < 0) return false;
        w = X_RPK + (last_r = r);
    }
    return run_form(w);
}

bool xq_matrix(bool inverse, char name, char const *cells, expr_t const *grid, void (*behind)(void))
{
    err_behind = behind;
    static char cmd[1200];
    which = inverse ? X_MINV : X_MDET;
    form = &forms[which];
    fv = fx[which];
    given_name[0] = name;
    given_name[1] = 0;
    m2_free(given_grid);
    given_grid = grid ? m2_copy(grid, NULL, 0) : NULL;
    snprintf(cmd, sizeof cmd, "%s(%s)", inverse ? "minv" : "mdet", cells);
    a[0][0] = 0;
    key_wait_release();
    if(!run_cmd(cmd)) return false;
    return result_screen();
}
