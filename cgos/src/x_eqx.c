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
#define MAXF 6
#define MAXR 40

enum { F_EQ, F_EXPR, F_NUM, F_ANGLE, F_WHOLE };          /* what a field holds */
enum { D_NONE, D_FROM, D_TO, D_STEPS, D_STRIPS };       /* its value while it is empty */

typedef struct {
    char const *name;           /* Casio codes, as shown */
    uint8_t kind, def, optional;
    char const *desc;           /* Input Descriptions: one or two lines ('\n'); NULL: none */
} field_t;

typedef struct {
    char const *menu, *title;
    uint8_t nf;
    field_t f[MAXF];
} form_t;

enum { X_TRIG, X_SIMULT, X_CIRCLE3, X_CIRCLE, X_SIGN, X_NEWTON, X_FIXED, X_TRAP, X_COUNT };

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

typedef struct {
    char lab[40];               /* Casio codes */
    expr_t *x, *d;              /* exact, decimal (NULL: the same); both NULL: a line of text */
    bool blue;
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
            if(line < form->nf) line++;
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

/* "(a, b)" */
static cx point_row(char const *lab, cx p)
{
    if(nrows >= MAXR || c_type(p) != C_LIST || c_n(p) != 2) return 0;
    row_t *r = &rows[nrows++];
    snprintf(r->lab, sizeof r->lab, "%s", lab);
    r->blue = false;
    r->d = NULL;
    for(int pass = 0; pass < 2; pass++) {
        cx a = c_arg(p, 0), b = c_arg(p, 1);
        if(pass) { a = cas_to_decimal(a); b = cas_to_decimal(b); if(!c_cmp(a, c_arg(p, 0)) && !c_cmp(b, c_arg(p, 1))) break; any_dec = true; }
        expr_t *e = m2_new(NULL, 0, false), *ea = show(a), *eb = show(b);
        if(!e || !ea || !eb) { m2_free(e); m2_free(ea); m2_free(eb); break; }
        cursor_t c = { e, 0 };
        m2_insert_char(&c, '(');
        m2_insert_expr(&c, ea);
        m2_insert_string(&c, ", ");
        m2_insert_expr(&c, eb);
        m2_insert_char(&c, ')');
        m2_free(ea); m2_free(eb);
        if(pass) r->d = e; else r->x = e;
    }
    return p;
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

static void error(char const *l1, char const *l2) { eq_error(l1, l2, draw_setup); }

static bool execute(void)
{
    static char a[MAXF][200];
    static char cmd[900];
    free_results();
    res_first = 0;
    res_dec = any_dec = false;
    res_unit = "";
    for(int i = 0; i < form->nf; i++) {
        field_t const *f = &form->f[i];
        if(fv[i]) m2_to_ascii(fv[i], a[i], sizeof a[i]);
        else if(default_ascii(f)) snprintf(a[i], sizeof a[i], "%s", default_ascii(f));
        else if(f->optional) a[i][0] = 0;
        else {
            char t[48];
            snprintf(t, sizeof t, "Fill in %s", f->name);
            line = i;
            error("Missing Value", t);
            return false;
        }
    }
    char const *letter = strstr(a[0], "theta") ? "theta" : "x";
    switch(which) {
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
    expr_t *out = m2_new(NULL, 0, false);
    if(!out) return false;
    int code = EV_SYNTAX;
    cas_keep_ans = true;
    bool ok = cas_line(cmd, out, &code);
    cas_keep_ans = false;
    if(!ok || code != EV_OK) {
        m2_free(out);
        char const *why = ok ? ev_reason : NULL;
        /* a reason that names the typed command's arguments says nothing here */
        if(why && (strchr(why, '(') || strchr(why, ':') || strstr(why, "Check the brackets"))) why = "Check each field";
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
        if(!nrows && nrows < MAXR) {
            row_t *r = &rows[nrows++];
            r->lab[0] = 0;
            r->x = out;
            out = NULL;
            r->d = NULL;
            r->blue = false;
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
        for(int i = 0; i < form->nf; i++) {
            field_t const *f = &form->f[i];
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
        m2_clip_x(x, at_right(res_unit[0] ? 362 : 377));
        if(r->blue) m2_draw_color(e, x, top + up, EQ_BLUE);
        else m2_draw(e, x, top + up, NULL);
        m2_clip_x(-1000, 1000);
        if(res_unit[0] && !r->blue) eq_put(x + w, top + up, OSF_MATH, OS_BLACK, res_unit);      /* x=30 then the degree sign, as written */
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

/* One form until it is left. True: HOME */
static bool run_form(int w)
{
    which = w;
    form = &forms[w];
    fv = fx[w];
    line = off = 0;
    bool result = false;
    key_wait_release();
    while(1) {
        if(result) draw_result();
        else draw_setup();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&(cursor_t){ NULL, 0 }, k); continue; }
        if(result) {
            if(k == K_BACK || k == K_PREVTAB) result = false;
            else if(k == K_FORMAT) { if(any_dec) res_dec = !res_dec; }
            else if(k == K_TOOLS) {
                static popitem_t const it[1] = { { "Show Working", NULL, 0 } };
                if(popup_list("Tools", it, 1, 0, draw_result) == 0) show_work();
            }
            else if(k == K_UP && res_first) res_first--;
            else if(k == K_DOWN && res_more) res_first++;
            continue;
        }
        if(k == K_BACK || k == K_PREVTAB) return false;
        if(k == K_SETTINGS) { settings_menu(draw_setup); continue; }
        if(k == K_TOOLS) {
            static popitem_t const it[1] = { { "Input Descriptions", NULL, 0 } };
            if(popup_list("Tools", it, 1, 0, draw_setup) == 0) descriptions();
            continue;
        }
        int lines = form->nf + 1;
        if(k == K_UP) line = (line + lines - 1) % lines;
        else if(k == K_DOWN) line = (line + 1) % lines;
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
