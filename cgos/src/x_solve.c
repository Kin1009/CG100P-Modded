/* CG100+ (V1SOLVE): Solve a Question (x_solve.h). Each question type is a list of parts; a part is
   one of CG100+'s own tools run on the givens (and on an earlier part's answer), its Working rows under a
   blue heading "(a) ...", its answer as a row of the Result's headline. Nothing here is new maths: the
   commands are cas_line's (so giac stands behind them in a giac build), the mechanics are the Formula
   Solver's engine (xf_solve_sym, its taught lines), the statistics are distmath's and the binomial
   test's. A part that can't be done stops the solution with the tool's own reason: a wrong answer is
   worse than none. */
#include "x_solve.h"
#include "x_formula.h"
#include "eval.h"
#include "distmath.h"
#include "binomtest.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MU "\xe6\x4b"
#define SIG "\xe6\x51"
#define XBAR "\xc2"
#define SQ "\xe5\xc2"
#define NE "\x11"
#define LE "\x10"
#define GE "\x12"
#define DIV "\xb9"
#define ROOT "\x86"

static xs_sink_t const *S;
static char const *e_title, *e_why;
static int e_field;
static char part;

static bool fail(char const *title, char const *why, int field)
{
    e_title = title;
    e_why = why;
    e_field = field;
    return false;
}

//--- Rows ----------------------------------------------------------------------------------

static expr_t *text_row(char const *t)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return NULL;
    cursor_t c = { e, 0 };
    m2_insert_string(&c, t);
    return e;
}
static void line(char const *t, bool blue)
{
    expr_t *e = text_row(t);
    if(e) S->line(e, blue);
}
/* a part's heading in the Working: "(b) Gradient at x=2"; the next part's letter after it */
static void head(char const *t)
{
    char b[80];
    snprintf(b, sizeof b, "(%c) %s", part, t);
    line(b, true);
}
static char const *lab(char const *t)               /* an answer's label: "(b) Area=" */
{
    static char b[64];
    snprintf(b, sizeof b, "(%c) %s", part, t);
    return b;
}
static void answer_text(char const *t) { S->shown(t, NULL); }

/* the CAS's logged lines (cas_work, cas_work_text) as Working rows */
static void take(void)
{
    bool low = cas_show_lower;
    cas_show_lower = true;                          /* y, not the letter Y (as the Formula Solver's) */
    cas_render_work();
    cas_show_lower = low;
    for(int i = 0; i < cas_work_nrows; i++) S->line(cas_work_rows[i], false);
    free(cas_work_rows);
    cas_work_rows = NULL;
    cas_work_nrows = 0;
    cas_work_reset();
}

static void row_text(expr_t const *e, char *out, int size) { m2_to_linear(e, out, size); }

/* a number as the Working writes it: sig significant figures, Casio's minus */
static void num(double v, int sig, char *out, int size)
{
    if(fabs(v) < 1e-12) v = 0;
    ev_num_text(v, sig, '\x87', out, size);
}

//--- Commands ------------------------------------------------------------------------------

static expr_t **cmd_rows;
static int cmd_n;
static expr_t *cmd_out;

static void cmd_free(void)
{
    for(int i = 0; i < cmd_n; i++) m2_free(cmd_rows[i]);
    free(cmd_rows);
    cmd_rows = NULL;
    cmd_n = 0;
    m2_free(cmd_out);
    cmd_out = NULL;
}

/* a typed command (cas_line) as the setup forms run theirs: its Working in cmd_rows, its answer in cmd_out
   (and cas_last until the next reset). false: the error is set (on field f) */
static bool cmd(char const *c, int f)
{
    cmd_free();
    cmd_out = m2_new(NULL, 0, false);
    if(!cmd_out) return fail("Memory ERROR", NULL, -1);
    int code = EV_SYNTAX;
    bool paren = cas_show_paren, low = cas_show_lower;
    cas_keep_ans = true;                            /* Ans stays as it was */
    cas_show_paren = true;                          /* (1, 2), not braces */
    cas_show_lower = true;
    bool ok = cas_line(c, cmd_out, &code);
    cas_show_paren = paren;
    cas_show_lower = low;
    cas_keep_ans = false;
    if(!ok || code != EV_OK) {
        char const *why = ok ? ev_reason : NULL;
        /* a reason that names the command's own arguments means nothing on a form */
        if(why && strncmp(why, "Can't solve: ", 13) && (strchr(why, '(') || strstr(why, "Check the brackets"))) why = "Check each field";
        m2_free(cmd_out);
        cmd_out = NULL;
        return fail(ev_message(ok ? code : EV_SYNTAX), why, f);
    }
    cmd_rows = cas_work_rows;
    cmd_n = cas_work_nrows;
    cas_work_rows = NULL;
    cas_work_nrows = 0;
    cas_work_reset();                               /* (its lines are in cmd_rows: a part's own next lines start clean) */
    return true;
}
/* vmag's lines name the points A and B (AB = OB - OA): set to "AC" or "BC" they name those */
static char const *vmag_names;
static void rename_points(expr_t *e)
{
    char p = vmag_names[0], q = vmag_names[1];
    for(int i = 0; i + 1 < e->n; i++) {
        if(e->it[i].kind != IT_CHAR || e->it[i + 1].kind != IT_CHAR) continue;
        uint16_t c0 = e->it[i].code, c1 = e->it[i + 1].code;
        if(c0 == 'A' && c1 == 'B') { e->it[i].code = p; e->it[i + 1].code = q; i++; }
        else if(c0 == 'O' && (c1 == 'A' || c1 == 'B')) { e->it[i + 1].code = c1 == 'A' ? p : q; i++; }
    }
}
/* the command's Working rows from..to-1 into the solution (taken) */
static void put_rows(int from, int to)
{
    for(int i = from; i < to && i < cmd_n; i++) {
        if(!cmd_rows[i]) continue;
        if(vmag_names) rename_points(cmd_rows[i]);
        S->line(cmd_rows[i], false);
        cmd_rows[i] = NULL;
    }
}
/* its answer as shown, under label l (taken); ascii: the answer as the next part reads it */
static void put_answer(char const *l, char *ascii, int size)
{
    if(ascii && cmd_out) m2_to_ascii(cmd_out, ascii, size);
    if(cmd_out) { S->shown(l, cmd_out); cmd_out = NULL; }
}
/* its answer as rows, one per item where it has two spaces ("max (-1, 10)  min (3, -22)"), the first under
   label l, each kept as drawn maths (fractions, e^): a long answer is read without scrolling */
static void put_split(char const *l)
{
    if(!cmd_out) return;
    expr_t *e = cmd_out;
    cmd_out = NULL;
    int from = 0, k = 0;
    for(int i = 0; i <= e->n; i++) {
        bool gap = i + 1 < e->n && e->it[i].kind == IT_CHAR && e->it[i].code == ' ' && e->it[i + 1].kind == IT_CHAR && e->it[i + 1].code == ' ';
        if(i < e->n && !gap) continue;
        int to = i;
        while(to > from && e->it[to - 1].kind == IT_CHAR && e->it[to - 1].code == ' ') to--;
        if(to > from) {
            expr_t *r = text_row(k++ ? "" : l), *p = m2_copy_range(e, from, to);
            if(r && p) { cursor_t c = { r, r->n }; m2_insert_expr(&c, p); S->shown(NULL, r); r = NULL; }   /* (NULL: a text row, no decimal) */
            { }
            m2_free(r);
            m2_free(p);
        }
        while(i < e->n && e->it[i].kind == IT_CHAR && e->it[i].code == ' ') i++;
        from = i;
        if(i < e->n) i--;
    }
    m2_free(e);
}
/* the part's answer in the Working too, under its method lines ("dy/dx=3x²-6x-9"), as written on paper */
static void work_answer(char const *l)
{
    if(!cmd_out || !*l) return;
    expr_t *e = text_row(l);
    if(!e) return;
    cursor_t c = { e, e->n };
    m2_insert_expr(&c, cmd_out);
    S->line(e, false);
}
/* the first Working row whose text has s in it (cmd_n: none) */
static int row_with(char const *s, int from)
{
    char t[200];
    for(int i = from; i < cmd_n; i++) { if(!cmd_rows[i]) continue; row_text(cmd_rows[i], t, sizeof t); if(strstr(t, s)) return i; }
    return cmd_n;
}
/* one part: heading h, then command c's Working and answer (label l) */
static bool part_cmd(char const *h, char const *c, char const *l, char *ascii, int size, int f)
{
    if(!cmd(c, f)) return false;
    head(h);
    put_rows(0, cmd_n);
    work_answer(l);
    put_answer(lab(l), ascii, size);
    cmd_free();
    part++;
    return true;
}

/* the CAS ready for a part worked here */
static bool cas_ready(void)
{
    if(!cas_init(0, 0, 0)) return fail("Memory ERROR", NULL, -1);
    cas_reset();
    cas_work_reset();
    cas_angle_unit = ev_angle == ANGLE_DEG ? 1 : ev_angle == ANGLE_GRA ? 2 : 0;
    return true;
}
static cx parse(char const *s, int f, bool *ok)
{
    if(!*ok) return 0;
    cx e = cas_parse(s);
    if(!e || cas_error) { *ok = fail("Syntax ERROR", "Check each field", f); return 0; }
    return e;
}
static bool value_of(char const *s, double *v, int f, char const *what)
{
    if(!ev_value(s, v) || !isfinite(*v)) return fail("Syntax ERROR", what, f);
    return true;
}

//--- Pure ----------------------------------------------------------------------------------

#define A char const (*a)[200]

static bool put_expansion(char const *l);

/* Stationary points and their nature: dy/dx; dy/dx = 0; d2y/dx2 (statpts) */
static bool t_stat(A)
{
    char c[300];
    snprintf(c, sizeof c, "diff(%s)", a[0]);
    if(!part_cmd("Differentiate", c, "dy/dx=", NULL, 0, 0)) return false;
    snprintf(c, sizeof c, "statpts(%s)", a[0]);
    if(!cmd(c, 0)) return false;
    /* (b) the points (dy/dx = 0 and their y), (c) their nature (d2y/dx2): its rows cut there; its own
       first "dy/dx =" row is (a)'s answer again */
    int d2 = row_with("d" SQ "y/dx" SQ, 0), from = 0;
    char t[200];
    if(cmd_n && cmd_rows[0]) { row_text(cmd_rows[0], t, sizeof t); if(!strncmp(t, "dy/dx =", 7) && !strstr(t, "= 0")) { m2_free(cmd_rows[0]); cmd_rows[0] = NULL; from = 1; } }
    head("Stationary points: dy/dx=0");
    put_rows(from, d2);
    part++;
    if(d2 < cmd_n) {
        head("Nature: d" SQ "y/dx" SQ);
        put_rows(d2, cmd_n);
        part--;
        put_split("(b) ");
        part++;
    }
    else { part--; put_answer(lab(""), NULL, 0); part++; }
    cmd_free();
    return true;
}

/* y = kx + c as ax + by = c, a, b, c whole numbers (a > 0); 0 if k or c is not a fraction */
static cx whole_form(cx l)
{
    if(!l || c_type(l) != C_REL || c_n(l) != 2) return 0;
    cx r = c_arg(l, 1), X = c_sym(S_X), Y = c_sym(24);
    cx k = cas_simplify(cas_diff(r, S_X)), c0 = cas_simplify(cas_subst(r, S_X, c_int(0)));
    int64_t kp, kq, cp, cq;
    if(cas_error || !c_rational(k, &kp, &kq) || !c_rational(c0, &cp, &cq)) return 0;
    int64_t g = kq, h = cq;                         /* lcm of the bottoms */
    while(h) { int64_t t = g % h; g = h; h = t; }
    int64_t L = kq / g * cq;
    int64_t A0 = kp * (L / kq), B0 = -L, C0 = -cp * (L / cq);
    if(A0 < 0 || (A0 == 0 && B0 < 0)) { A0 = -A0; B0 = -B0; C0 = -C0; }
    if(A0 == 0) return 0;
    cx lhs = c_raw(C_ADD, (cx[]){ c_mul(c_int(A0), X), c_mul(c_int(B0), Y) }, 2);
    return cas_error ? 0 : c_rel(R_EQ, lhs, c_int(C0));
}

/* Tangent and normal at x = a: dy/dx; its value and y there; y - y1 = m(x - x1); the normal's -1/m */
static bool t_tangent(A)
{
    char c[300], d[300];
    snprintf(c, sizeof c, "diff(%s)", a[0]);
    if(!cmd(c, 0)) return false;
    head("Differentiate");
    put_rows(0, cmd_n);
    work_answer("dy/dx=");
    put_answer(lab("dy/dx="), d, sizeof d);
    cmd_free();
    part++;
    if(!cas_ready()) return false;
    bool ok = true;
    cx F = parse(a[0], 0, &ok), D = parse(d, 0, &ok), X0 = parse(a[1], 1, &ok);
    if(!ok) return false;
    cx m = cas_simplify(cas_subst(D, S_X, X0)), y = cas_simplify(cas_subst(F, S_X, X0));
    double mv = cas_eval(m, NULL), yv = cas_eval(y, NULL);
    if(cas_error || !isfinite(yv)) return fail("Math ERROR", "The curve has no point at this x", 1);
    if(!isfinite(mv)) return fail("Math ERROR", "dy/dx is undefined at this x", 1);
    head("Gradient and point");
    cas_work_text("When x =", "\x06" "0: dy/dx = \x06" "1 = \x06" "2", (cx[]){ X0, cas_subst_raw(D, S_X, X0), m }, 3);
    cas_work_text("", "y = \x06" "0 = \x06" "1", (cx[]){ cas_subst_raw(F, S_X, X0), y }, 2);
    take();
    S->value(lab("Gradient="), m);
    S->value("Point ", c_list((cx[]){ X0, y }, 2));
    part++;
    cx ln[4];
    int n = cas_tangent_lines(m, X0, y, ln);
    if(n < 2 || cas_error) return fail("Math ERROR", NULL, -1);
    head("Tangent: y-y" "\xe5\xd1" "=m(x-x" "\xe5\xd1" ")");
    if(c_is(m, 0)) { cas_work("Gradient 0: the tangent is flat", 0); cas_work("", ln[0]); }
    else { cas_work("", ln[0]); cas_work("", ln[1]); }
    cx tw = c_is(m, 0) ? 0 : whole_form(ln[1]);
    if(tw) cas_work("", tw);
    take();
    S->value(lab("Tangent: "), c_is(m, 0) ? ln[0] : ln[1]);
    part++;
    head("Normal: gradient -1" DIV "m");
    if(c_is(m, 0)) {
        cas_work("Gradient 0: the normal is upright", 0);
        cas_work("", ln[1]);
        take();
        S->value(lab("Normal: "), ln[1]);
        return true;
    }
    cx k = cas_simplify(c_neg(c_div(c_int(1), m)));
    cas_work_text("Gradient", "-\x01" "1\x02\x06" "0\x03 = \x06" "1", (cx[]){ m, k }, 2);
    cas_work("", ln[2]);
    cas_work("", ln[3]);
    cx nw = whole_form(ln[3]);
    if(nw) cas_work("", nw);
    take();
    S->value(lab("Normal: "), ln[3]);
    if(nw) S->value("", nw);
    return true;
}

/* the real roots in a solve's answer list, in order (at most max); how many */
static int real_roots(cx r, double *x, cx *v, int max)
{
    int n = 0;
    int m = r && c_type(r) == C_LIST ? c_n(r) : r ? 1 : 0;
    for(int i = 0; i < m && n < max; i++) {
        cx e = c_type(r) == C_LIST ? c_arg(r, i) : r;
        if(c_type(e) == C_REL) e = c_arg(e, 1);
        double d = cas_eval(e, NULL);
        if(!isfinite(d) || !c_free_of(e, S_I)) continue;
        int j = n;
        while(j > 0 && x[j - 1] > d) { x[j] = x[j - 1]; v[j] = v[j - 1]; j--; }
        x[j] = d; v[j] = e; n++;
    }
    return n;
}

/* Area between a curve and the x-axis or a line: where they meet (when no ends are given), then the
   area's integral (Equation > Area's engine, cas_area_region, and its Working) */
static bool t_area(A, uint8_t const *ch)
{
    bool line_y = ch[1] == 1;
    if(line_y && !a[2][0]) return fail("Missing Value", "Fill in Line y=", 2);
    if(!a[3][0] != !a[4][0]) return fail("Missing Value", "Fill in both From and To, or neither", a[3][0] ? 4 : 3);
    char lo[200], hi[200];
    snprintf(lo, sizeof lo, "%s", a[3]);
    snprintf(hi, sizeof hi, "%s", a[4]);
    if(!a[3][0]) {
        char c[500];
        snprintf(c, sizeof c, "solve(%s=%s)", a[0], line_y ? a[2] : "0");
        if(!cmd(c, 0)) return false;
        double x[8];
        cx v[8];
        int n = real_roots(cas_last, x, v, 8);
        if(n < 2) { cmd_free(); return fail("Math ERROR", n ? "They meet once: fill in From and To" : "They never meet: fill in From and To", 3); }
        head(line_y ? "Where they meet: curve = line" : "Where it meets the x-axis: y=0");
        put_rows(0, cmd_n);
        bool low = cas_show_lower;
        cas_show_lower = true;
        cas_show_paren = true;
        expr_t *e0 = m2_new(NULL, 0, false), *e1 = m2_new(NULL, 0, false);
        if(e0 && e1) { cas_show(v[0], e0); cas_show(v[n - 1], e1);     /* (more than twice: the region is from the first to the last, in pieces) */ m2_to_ascii(e0, lo, sizeof lo); m2_to_ascii(e1, hi, sizeof hi); }
        m2_free(e0); m2_free(e1);
        cas_show_paren = false;
        cas_show_lower = low;
        S->value(lab("x="), c_list(v, n));
        cmd_free();
        part++;
    }
    if(!cas_ready()) return false;
    bool ok = true;
    cx f = parse(a[0], 0, &ok), g = line_y ? parse(a[2], 2, &ok) : 0, L = parse(lo, 3, &ok), H = parse(hi, 4, &ok);
    if(!ok) return false;
    cas_area_wanted = true;
    cx r = cas_area_region(f, S_X, L, H, line_y ? 1 : 0, g);
    cas_area_wanted = false;
    if(!r || cas_error) return fail("Math ERROR", cas_area_why ? cas_area_why : "No exact integral found", -1);
    head("Area: integrate");
    take();
    S->value(lab("Area="), r);
    return true;
}

/* a list of roots as an answer row: x = 30, 150 (degrees as the unit says) */
static void roots_row(char const *l, char const *x, cx r)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return;
    cursor_t c = { e, 0 };
    m2_insert_string(&c, l);                    /* (text rows: a list of roots has no decimal of its own) */
    m2_insert_string(&c, x);
    m2_insert_string(&c, "=");
    int m = c_type(r) == C_LIST ? c_n(r) : 1;
    bool low = cas_show_lower;
    cas_show_lower = true;
    for(int i = 0; i < m; i++) {
        expr_t *v = m2_new(NULL, 0, false);
        if(!v) break;
        cas_show(c_type(r) == C_LIST ? c_arg(r, i) : r, v);
        char t1[120], t2[60];
        m2_to_linear(e, t1, sizeof t1);
        m2_to_linear(v, t2, sizeof t2);
        if(i && strlen(t1) + strlen(t2) + 2 > 18) {   /* a new row when the next would not fit: every root in view */
            m2_insert_string(&c, ",");
            S->shown(NULL, e);
            e = m2_new(NULL, 0, false);
            if(!e) { m2_free(v); return; }
            c = (cursor_t){ e, 0 };
        }
        else if(i) m2_insert_string(&c, ", ");
        m2_insert_expr(&c, v);
        if(ev_angle == ANGLE_DEG && cas_angle_unit == 1) m2_insert_string(&c, "\x9c");
        m2_free(v);
    }
    cas_show_lower = low;
    if(!m) m2_insert_string(&c, " none in the range");
    S->shown(NULL, e);
}

/* A trig equation in a range: (a) "show that it can be written as" when asked, (b) every root */
static bool t_trig(A)
{
    char c[700];
    char const *x = strstr(a[0], "theta") ? "theta" : "x";
    if(a[3][0]) {
        snprintf(c, sizeof c, "showthat(%s,%s)", a[0], a[3]);
        if(!cmd(c, 3)) return false;
        head("Show that");
        put_rows(0, cmd_n);
        work_answer("");
        put_answer(lab(""), NULL, 0);
        cmd_free();
        part++;
    }
    snprintf(c, sizeof c, "trigsolve(%s,%s,%s,%s)", a[0], x, a[1], a[2]);
    if(!cmd(c, 0)) return false;
    head("Solve in the range");
    put_rows(0, cmd_n);
    if(cas_last) roots_row(lab(""), strcmp(x, "x") ? "\xe6\x47" : "x", cas_last);
    else put_answer(lab(""), NULL, 0);
    cmd_free();
    return true;
}

/* Partial fractions, then (b) integrate them or expand them */
static bool t_pfrac(A, uint8_t const *ch)
{
    char c[700], p[400];
    snprintf(c, sizeof c, "partfrac(%s)", a[0]);
    if(!cmd(c, 0)) return false;
    head("Partial fractions");
    put_rows(0, cmd_n);
    work_answer("");
    put_answer(lab(""), p, sizeof p);
    cmd_free();
    part++;
    if(ch[1] == 1) {
        if(!a[2][0] != !a[3][0]) return fail("Missing Value", "Fill in both limits, or neither", a[2][0] ? 3 : 2);
        if(a[2][0]) snprintf(c, sizeof c, "integrate(%s,%s,%s)", p, a[2], a[3]);
        else snprintf(c, sizeof c, "integrate(%s)", p);
        return part_cmd("Integrate", c, a[2][0] ? "Integral=" : "", NULL, 0, -1);
    }
    if(ch[1] == 2) {
        double n = 3;
        if(a[4][0] && !value_of(a[4], &n, 4, "Terms: a whole number")) return false;
        if(!(n >= 1 && n <= 8 && n == floor(n))) return fail("Range ERROR", "Terms: a whole number 1 to 8", 4);
        snprintf(c, sizeof c, "binomial(%s,x,%d)", p, (int)n);
        if(!cmd(c, -1)) return false;
        head("Binomial expansion");
        put_rows(0, cmd_n);
        if(!put_expansion(lab(""))) put_answer(lab(""), NULL, 0);
        cmd_free();
        return true;
    }
    return true;
}

/* binomial()'s answer "(terms, validity)" as shown (ascending, as asked) in two rows: the terms (label l),
   "Valid for |x|<1/3"; the terms in the Working too. False: it is not that answer */
static bool put_expansion(char const *l)
{
    expr_t *o = cmd_out;
    if(!o || o->n < 5 || o->it[0].kind != IT_CHAR || o->it[o->n - 1].kind != IT_CHAR) return false;
    int comma = -1, depth = 0;
    for(int i = 1; i < o->n - 1; i++) {
        if(o->it[i].kind != IT_CHAR) continue;
        int ch = o->it[i].code;
        if(ch == '(' || ch == '{' || ch == '[') depth++;
        else if(ch == ')' || ch == '}' || ch == ']') depth--;
        else if(ch == ',' && !depth) { if(comma >= 0) return false; comma = i; }
    }
    if(comma < 0) return false;
    int v0 = comma + 1;
    while(v0 < o->n - 1 && o->it[v0].kind == IT_CHAR && o->it[v0].code == ' ') v0++;
    expr_t *t = m2_copy_range(o, 1, comma), *v = m2_copy_range(o, v0, o->n - 1);
    if(!t || !v) { m2_free(t); m2_free(v); return false; }
    expr_t *w = text_row("= ");
    if(w) { cursor_t c = { w, w->n }; m2_insert_expr(&c, t); S->line(w, false); }
    expr_t *r = text_row(l);
    if(r) { cursor_t c = { r, r->n }; m2_insert_expr(&c, t); S->shown(NULL, r); }
    r = text_row("Valid for ");
    if(r) { cursor_t c = { r, r->n }; m2_insert_expr(&c, v); S->shown(NULL, r); }
    m2_free(t);
    m2_free(v);
    m2_free(cmd_out);
    cmd_out = NULL;
    return true;
}
/* (a+bx)^n's terms as the mark scheme writes them, the numbers put in before they are worked out:
   1+(-1)(3x)+((-1)(-2))/2!(3x)²; n and b/a from f's own derivatives at 0 (f'(0)/f(0) = nb/a,
   f''(0)/f(0) = n(n-1)(b/a)²); nothing when f is not one bracket to a power */
static void binom_line(cx f, int terms)
{
    cx X0 = c_int(0), x = c_sym(S_X);
    cx f0 = cas_simplify(cas_subst(f, S_X, X0));
    cx d1 = cas_simplify(cas_diff(f, S_X)), d2 = cas_simplify(cas_diff(d1, S_X));
    if(cas_error) return;
    cx c1 = cas_simplify(c_div(cas_subst(d1, S_X, X0), f0)), c2 = cas_simplify(c_div(cas_subst(d2, S_X, X0), f0));
    int64_t p, q;
    if(cas_error || c_is(c1, 0) || !c_rational(c1, &p, &q) || !c_rational(c2, &p, &q)) return;
    cx t = cas_simplify(c_add(c_int(1), c_neg(c_div(c2, c_mul(c1, c1)))));
    if(cas_error || c_is(t, 0)) return;
    cx n = cas_simplify(c_div(c_int(1), t)), k = cas_simplify(c_div(c1, n));
    if(cas_error || !c_rational(n, &p, &q)) return;
    double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
    for(int j = 1; j <= 3; j++) {               /* it is f0 (1+kx)^n (checked at three small x) */
        sv[S_X] = 0.01 * j;
        double fv = cas_eval(f, sv), gv = cas_eval(f0, sv) * pow(1 + cas_eval(k, sv) * sv[S_X], cas_eval(n, sv));
        if(!isfinite(fv) || !isfinite(gv) || fabs(fv - gv) > 1e-9 * (1 + fabs(fv))) return;
    }
    cx u = cas_simplify(c_mul(k, x));
    cx ref[5] = { n, u, cas_simplify(c_add(n, c_int(-1))), cas_simplify(c_add(n, c_int(-2))), cas_simplify(c_add(n, c_int(-3))) };
    static char const *const term[] = { "", "+\x06" "0(\x06" "1)",
        "+\x01\x06" "0\x06" "2\x02" "2!\x03(\x06" "1)\x04" "2\x03",
        "+\x01\x06" "0\x06" "2\x06" "3\x02" "3!\x03(\x06" "1)\x04" "3\x03",
        "+\x01\x06" "0\x06" "2\x06" "3\x06" "4\x02" "4!\x03(\x06" "1)\x04" "4\x03" };
    char txt[200] = "(1+\x06" "1)\x04\x06" "0\x03=1";
    if(c_is(n, 1) || terms < 2) return;
    for(int i = 1; i < terms && i < 5; i++) strncat(txt, term[i], sizeof txt - strlen(txt) - 1);
    if(terms < 100) strncat(txt, "+...", sizeof txt - strlen(txt) - 1);
    cas_work_text("", txt, ref, 5);
}

/* Binomial expansion: the terms and where it is valid, then (b) an estimate at a small x */
static bool t_binom(A)
{
    double n = 4;
    if(a[1][0] && !value_of(a[1], &n, 1, "Terms: a whole number")) return false;
    if(!(n >= 1 && n <= 12 && n == floor(n))) return fail("Range ERROR", "Terms: a whole number 1 to 12", 1);
    char c[400], ex[400];
    snprintf(c, sizeof c, "binomial(%s,x,%d)", a[0], (int)n);
    if(!cmd(c, 0)) return false;
    head("Expand");
    int vw = row_with("Valid", 0);
    put_rows(0, vw);
    cx r = cas_last;
    {
        bool ok = true;
        cx f = parse(a[0], 0, &ok);
        if(ok) { binom_line(f, (int)n); take(); }
        e_title = NULL;
    }
    put_rows(vw, cmd_n);
    ex[0] = 0;
    if(r && c_type(r) == C_LIST && c_n(r) == 2) {
        bool low = cas_show_lower;
        cas_show_lower = true;
        expr_t *e = m2_new(NULL, 0, false);
        if(e) { cas_show(c_arg(r, 0), e); m2_to_ascii(e, ex, sizeof ex); m2_free(e); }
        cas_show_lower = low;
        work_answer("");
        put_expansion(lab(""));
    }
    else put_answer(lab(""), ex, sizeof ex);
    cmd_free();
    part++;
    if(!a[2][0]) return true;
    if(!cas_ready()) return false;
    bool ok = true;
    cx E = parse(ex, 0, &ok), X0 = parse(a[2], 2, &ok), B = parse(a[0], 0, &ok);
    if(!ok) return false;
    double xv = cas_eval(X0, NULL);
    if(r && c_type(r) == C_LIST && c_n(r) == 2) {   /* the estimate only where the expansion is valid */
        double sv[S_COUNT] = { 0 };
        for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
        sv[S_X] = xv;
        cx vr = c_arg(r, 1);
        if(c_type(vr) == C_REL) {
            double l = cas_eval(c_arg(vr, 0), sv), h = cas_eval(c_arg(vr, 1), sv);
            bool in = c_kind(vr) == R_LT ? l < h : c_kind(vr) == R_LE ? l <= h : true;
            if(isfinite(l) && isfinite(h) && !in) return fail("Math ERROR", "Not valid at this x: no estimate", 2);
        }
    }
    cx v = cas_simplify(cas_subst(E, S_X, X0)), w = cas_simplify(cas_subst(B, S_X, X0));
    if(cas_error) return fail("Math ERROR", NULL, 2);
    head("Estimate: put x in");
    cas_work_text("x =", "\x06" "0: \x06" "1", (cx[]){ X0, cas_subst_raw(E, S_X, X0) }, 2);
    cas_work_text("", "= \x06" "0", (cx[]){ c_flt(cas_eval(v, NULL)) }, 1);
    cas_work_text("Exact:", "\x06" "0 = \x06" "1", (cx[]){ cas_subst_raw(B, S_X, X0), c_flt(cas_eval(w, NULL)) }, 2);
    take();
    S->value(lab("Estimate="), c_flt(cas_eval(v, NULL)));
    return true;
}

/* Integration by parts or by substitution (Calculate > TOOLS > Integration Methods' commands) */
static bool t_int(A, bool sub)
{
    if(!a[3][0] != !a[4][0]) return fail("Missing Value", "Fill in both limits, or neither", a[3][0] ? 4 : 3);
    if(sub && !a[1][0]) return fail("Missing Value", "Fill in u=", 1);
    char u[300] = "", c[800];
    if(a[1][0]) snprintf(u, sizeof u, strchr(a[1], '=') ? ",%s" : sub ? ",U=(%s)" : ",%s", a[1]);
    if(a[3][0]) snprintf(c, sizeof c, "%s(%s%s,%s,%s)", sub ? "intsub" : "intparts", a[0], u, a[3], a[4]);
    else snprintf(c, sizeof c, "%s(%s%s)", sub ? "intsub" : "intparts", a[0], u);
    return part_cmd(sub ? "Integrate by substitution" : "Integrate by parts", c, "", NULL, 0, 0);
}

/* A root: (a) a sign change shows it is there, (b) Newton-Raphson or x = g(x) from the start given */
static bool t_root(A, uint8_t const *ch)
{
    char c[600];
    if(!a[1][0] != !a[2][0]) return fail("Missing Value", "Fill in both From and To, or neither", a[1][0] ? 2 : 1);
    if(!a[1][0] && !a[6][0]) return fail("Missing Value", "Fill in From and To, or Start", 1);
    if(a[1][0]) {
        snprintf(c, sizeof c, "signchange(%s,%s,%s)", a[0], a[1], a[2]);
        if(!part_cmd("Show a root lies between", c, "", NULL, 0, 0)) return false;
    }
    if(!a[6][0]) return true;
    bool iter = ch[3] == 1;
    if(iter && !a[4][0]) return fail("Missing Value", "Fill in g(x)", 4);
    double n = 4;
    if(a[7][0] && !value_of(a[7], &n, 7, "Steps: a whole number")) return false;
    if(!(n >= 1 && n <= 20 && n == floor(n))) return fail("Range ERROR", "Steps: a whole number 1 to 20", 7);
    snprintf(c, sizeof c, "%s(%s,%s,%d)", iter ? "fixedpt" : "newton", iter ? a[4] : a[0], a[6], (int)n);
    cas_iter_first = ch[5];
    bool ok = cmd(c, iter ? 4 : 0);
    cas_iter_first = 1;
    if(!ok) return false;
    head(iter ? "Iterate x=g(x)" : "Newton-Raphson");
    put_rows(0, cmd_n);
    cx r = cas_last;
    if(r && c_type(r) == C_LIST && c_n(r) > 1) {
        char l[24];
        int k = c_n(r) - 1 + (ch[5] ? 1 : 0);       /* the last value's number: x0 or x1 first */
        snprintf(l, sizeof l, "x\xe7%d=", k);
        if(k > 9) snprintf(l, sizeof l, "x\xe7%d\xe7%d=", k / 10, k % 10);
        S->value(lab(l), c_arg(r, c_n(r) - 1));
    }
    else put_answer(lab(""), NULL, 0);
    cmd_free();
    return true;
}

/* Vectors from points A, B (and C): AB and |AB|; with C, AC, the angle at A and the triangle's area */
static bool vec_of(A, int h, char *out, int size, bool three)
{
    if(three) snprintf(out, size, "(%s,%s,%s)", a[h + 1], a[h + 2], a[h + 3][0] ? a[h + 3] : "0");
    else snprintf(out, size, "(%s,%s)", a[h + 1], a[h + 2]);
    return true;
}
static bool t_vect(A)
{
    for(int h = 0; h < 8; h += 4)
        for(int i = 1; i <= 2; i++) if(!a[h + i][0]) return fail("Missing Value", h ? "Fill in B's x and y" : "Fill in A's x and y", h + i);
    bool C = a[9][0] || a[10][0] || a[11][0];
    if(C && (!a[9][0] || !a[10][0])) return fail("Missing Value", "Fill in C's x and y, or none", a[9][0] ? 10 : 9);
    bool three = a[3][0] || a[7][0] || a[11][0];
    char P[3][200], c[700];
    for(int k = 0; k < 3; k++) vec_of(a, 4 * k, P[k], sizeof P[k], three);
    snprintf(c, sizeof c, "vmag(%s,%s)", P[0], P[1]);
    if(!part_cmd("AB and its length |AB|", c, "|AB|=", NULL, 0, 1)) return false;
    if(!C) return true;
    snprintf(c, sizeof c, "vmag(%s,%s)", P[0], P[2]);
    vmag_names = "AC";
    if(!part_cmd("AC and its length |AC|", c, "|AC|=", NULL, 0, 9)) { vmag_names = NULL; return false; }
    snprintf(c, sizeof c, "vmag(%s,%s)", P[1], P[2]);
    vmag_names = "BC";
    bool okb = part_cmd("BC and its length |BC|", c, "|BC|=", NULL, 0, 9);
    vmag_names = NULL;
    if(!okb) return false;
    double v[3][3] = { { 0 } };
    for(int k = 0; k < 3; k++)
        for(int i = 0; i < (three ? 3 : 2); i++)
            if(a[4 * k + 1 + i][0] && !value_of(a[4 * k + 1 + i], &v[k][i], 4 * k + 1 + i, "A number")) return false;
    /* the triangle by its sides (AQA 7357/2 Jun25 Q17b: "show that ABC is scalene"), from the squared lengths */
    {
        double s2[3] = { 0 };                       /* AB², AC², BC² */
        for(int i = 0; i < 3; i++) {
            s2[0] += (v[1][i] - v[0][i]) * (v[1][i] - v[0][i]);
            s2[1] += (v[2][i] - v[0][i]) * (v[2][i] - v[0][i]);
            s2[2] += (v[2][i] - v[1][i]) * (v[2][i] - v[1][i]);
        }
        if(s2[0] < 1e-12 || s2[1] < 1e-12 || s2[2] < 1e-12) return fail("Math ERROR", "Two of the points are the same", -1);
        int same = 0;
        for(int i = 0; i < 3; i++) same += fabs(s2[i] - s2[(i + 1) % 3]) < 1e-9 * (s2[i] + s2[(i + 1) % 3]);
        char const *kind = same == 3 ? "equilateral" : same ? "isosceles" : "scalene";
        char t[80];
        head("The triangle by its sides");
        line(same == 3 ? "All three sides the same length" : same ? "Two sides the same length" : "All three sides different lengths", false);
        snprintf(t, sizeof t, "So triangle ABC is %s", kind);
        line(t, false);
        snprintf(t, sizeof t, "(%c) ABC is %s", part, kind);
        answer_text(t);
        part++;
    }
    /* the angle at A between AB and AC */
    char u[3][32], w[3][32], ab[120], ac[120];
    for(int i = 0; i < 3; i++) { num(v[1][i] - v[0][i], 10, u[i], sizeof u[i]); num(v[2][i] - v[0][i], 10, w[i], sizeof w[i]); }
    for(int i = 0; i < 3; i++) { for(char *p = u[i]; *p; p++) if(*p == '\x87') *p = '-'; for(char *p = w[i]; *p; p++) if(*p == '\x87') *p = '-'; }
    if(three) { snprintf(ab, sizeof ab, "(%s,%s,%s)", u[0], u[1], u[2]); snprintf(ac, sizeof ac, "(%s,%s,%s)", w[0], w[1], w[2]); }
    else { snprintf(ab, sizeof ab, "(%s,%s)", u[0], u[1]); snprintf(ac, sizeof ac, "(%s,%s)", w[0], w[1]); }
    int ang = ev_angle;
    ev_angle = ANGLE_DEG;
    snprintf(c, sizeof c, "vangle(%s,%s)", ab, ac);
    bool ok = part_cmd("Angle BAC: cos" "\xe6\x47" "=AB.AC" DIV "(|AB||AC|)", c, "Angle BAC=", NULL, 0, -1);
    ev_angle = ang;
    if(!ok) return false;
    snprintf(c, sizeof c, "vtri(%s,%s,%s)", three ? P[0] : P[0], P[1], P[2]);
    if(!three) {                                    /* vtri works in 3D: z = 0 */
        char Q[3][200];
        for(int k = 0; k < 3; k++) vec_of(a, 4 * k, Q[k], sizeof Q[k], true);
        snprintf(c, sizeof c, "vtri(%s,%s,%s)", Q[0], Q[1], Q[2]);
    }
    return part_cmd("Area of triangle ABC", c, "Area=", NULL, 0, -1);
}

//--- Statistics ----------------------------------------------------------------------------

static bool level_of(char const *s, double *lv, int f)
{
    if(!value_of(s, lv, f, "Level: a percentage, e.g. 5")) return false;
    if(*lv >= 1) *lv /= 100;                        /* 5 is 5% (0.05 too) */
    if(!(*lv > 0 && *lv < 0.5)) return fail("Range ERROR", "Level: a percentage, e.g. 5", f);
    return true;
}

/* Binomial hypothesis test (binomtest: hypotheses, the probability or critical region, the conclusion) */
static bool t_btest(A, uint8_t const *ch)
{
    double lv;
    if(!level_of(a[3], &lv, 3)) return false;
    static int const h1[3] = { 2, 3, 1 };          /* H1 p<, p>, p not equal: binomtest's 2, 3, 1 */
    char c[400], l[32];
    snprintf(l, sizeof l, "%.10g", lv);
    snprintf(c, sizeof c, "binomtest(%s,%s,%s,%s,%d)", a[4], a[0], a[1], l, h1[ch[2] < 3 ? ch[2] : 0]);
    if(!cmd(c, -1)) return false;
    /* its rows in three parts: the hypotheses, the test, the conclusion */
    char t[200];
    int h0 = row_with("H0", 0), concl = cmd_n;
    for(int i = 0; i < cmd_n; i++) {
        if(!cmd_rows[i]) continue;
        row_text(cmd_rows[i], t, sizeof t);
        if(strstr(t, "reject H0") || strstr(t, "Reject H0") || strstr(t, "critical region:") || strstr(t, "critical region.")) { concl = i; break; }
    }
    head("Hypotheses");
    int nh = 0;
    for(int i = 0; i < concl; i++) {
        if(!cmd_rows[i]) continue;
        row_text(cmd_rows[i], t, sizeof t);
        if(!strncmp(t, "H0:", 3) || !strncmp(t, "H1:", 3)) {      /* each also an answer row: "(a) H0: p=0.42", "H1: p>0.42" */
            expr_t *r = text_row(nh++ ? "" : lab("")), *cp = m2_copy(cmd_rows[i], NULL, 0);
            if(r && cp) { cursor_t cu = { r, r->n }; m2_insert_expr(&cu, cp); S->shown(NULL, r); r = NULL; }
            m2_free(r);
            m2_free(cp);
            S->line(cmd_rows[i], false);
            cmd_rows[i] = NULL;
        }
    }
    (void)h0;
    part++;
    head("The test");
    /* (b)'s answer: the probability of x or further out, and the critical region, as the Working writes them */
    int pr = row_with("P(X", 0), cr = row_with("ritical region:", 0);
    char pv[40] = "";
    if(pr < concl) {
        row_text(cmd_rows[pr], t, sizeof t);
        char const *e = strrchr(t, '=');
        if(e) snprintf(pv, sizeof pv, "%s", e + 1);
    }
    for(int k = 0; k < 2; k++) {
        int i = k ? cr : pr;
        if(i >= cmd_n || !cmd_rows[i]) continue;
        expr_t const *s = cmd_rows[i];
        int from = 0;                               /* "Critical region: X≥19" as "CR: X≥19" (in view) */
        for(int j = 0; k && j + 1 < s->n; j++) if(s->it[j].kind == IT_CHAR && s->it[j].code == ':') { from = j + 1; break; }
        while(from < s->n && s->it[from].kind == IT_CHAR && s->it[from].code == ' ') from++;
        expr_t *r = text_row(k ? "CR: " : lab("")), *cp = m2_copy_range(s, from, s->n);
        if(r && cp) { cursor_t cu = { r, r->n }; m2_insert_expr(&cu, cp); S->shown(NULL, r); r = NULL; }
        m2_free(r);
        m2_free(cp);
    }
    put_rows(0, concl);
    if(pr >= concl) put_answer(lab(""), NULL, 0);
    m2_free(cmd_out);
    cmd_out = NULL;
    part++;
    head("Conclusion");
    bool reject = false;
    for(int i = concl; i < cmd_n; i++) {
        if(!cmd_rows[i]) continue;
        row_text(cmd_rows[i], t, sizeof t);
        if(strstr(t, "Reject H0") || (strstr(t, "reject H0") && !strstr(t, "not reject"))) reject = true;
    }
    if(*pv) {                                       /* the comparison the mark scheme looks for: 0.169 > 0.10 */
        char cmp[100], lvs[32];
        double p = atof(pv);
        num(ch[2] == 2 ? lv / 2 : lv, 10, lvs, sizeof lvs);
        snprintf(cmp, sizeof cmp, "%s %s %s%s", pv, reject ? "<" : ">", lvs, ch[2] == 2 ? " (half the level: H1 is " NE ")" : "");
        if(isfinite(p) && (p < (ch[2] == 2 ? lv / 2 : lv)) == reject) line(cmp, false);
    }
    put_rows(concl, cmd_n);
    char ct[40];
    snprintf(ct, sizeof ct, "(%c) %s", part, reject ? "Reject H0" : "Do not reject H0");
    answer_text(ct);
    cmd_free();
    return true;
}

/* Normal hypothesis test for a mean: X-bar ~ N(mu, sigma^2/n), the probability of the sample mean or
   one further out, compared with the level (half each side for "not equal"), as AQA's mark schemes */
static bool t_ntest(A, uint8_t const *ch)
{
    double mu, sg, lv, n, xb;
    if(!value_of(a[0], &mu, 0, "Mean: a number") || !value_of(a[1], &sg, 1, "SD: a number") || !level_of(a[3], &lv, 3)
       || !value_of(a[4], &n, 4, "n: a whole number") || !value_of(a[5], &xb, 5, "Sample mean: a number")) return false;
    if(!(sg > 0)) return fail("Range ERROR", "SD: more than 0", 1);
    if(!(n >= 1 && n == floor(n))) return fail("Range ERROR", "n: a whole number", 4);
    int h = ch[2] < 3 ? ch[2] : 0;                 /* 0 <, 1 >, 2 not equal */
    char m[32], s[32], ns[32], x[32], t[160], pv[32], cv[32], z[32], lvs[32];
    num(mu, 10, m, sizeof m); num(sg, 10, s, sizeof s); num(n, 10, ns, sizeof ns); num(xb, 10, x, sizeof x);
    if(!cas_ready()) return false;
    head("Hypotheses");
    snprintf(t, sizeof t, "H0: " MU "=%s", m); line(t, false);
    char ta[180];
    snprintf(ta, sizeof ta, "(%c) %s", part, t); answer_text(ta);
    snprintf(t, sizeof t, "H1: " MU "%s%s", h == 0 ? "<" : h == 1 ? ">" : NE, m); line(t, false);
    answer_text(t);
    part++;
    head("The test");
    double se = sg / sqrt(n), zz = (xb - mu) / se, lo, hi;
    dm_norm_pq(zz, &lo, &hi);
    bool upper = h == 1 || (h == 2 && xb > mu);     /* the tail the sample mean is in */
    double p = upper ? hi : lo, cmp = h == 2 ? lv / 2 : lv;
    snprintf(t, sizeof t, "Under H0: " XBAR "~N(%s, %s" SQ DIV "%s)", m, s, ns); line(t, false);
    num(p, 4, pv, sizeof pv);
    snprintf(t, sizeof t, "P(" XBAR "%s%s)=%s", upper ? GE : LE, x, pv); line(t, false);
    num(zz, 4, z, sizeof z);
    snprintf(t, sizeof t, "(z=(%s-%s)" DIV "(%s" DIV ROOT "%s)=%s)", x, m, s, ns, z); line(t, false);
    num(cmp, 10, cv, sizeof cv);
    bool reject = p < cmp;
    if(h == 2) snprintf(t, sizeof t, "Two-tailed: compare with half the level, %s", cv);
    else snprintf(t, sizeof t, "Compare with the level, %s", cv);
    line(t, false);
    snprintf(t, sizeof t, "%s %s %s", pv, reject ? "<" : GE, cv); line(t, false);
    snprintf(t, sizeof t, "(%c) P(" XBAR "%s%s)=%s", part, upper ? GE : LE, x, pv);
    answer_text(t);
    part++;
    head("Conclusion");
    line(reject ? "Reject H0." : "Do not reject H0.", false);
    char cc[TC_MAX], L[4][TC_W];
    test_conclusion(cc, sizeof cc, reject, TC_MEAN, h == 0 ? '<' : h == 1 ? '>' : '=', lv);
    int nl = test_lines(cc, 40, L, 4);
    for(int i = 0; i < nl; i++) line(L[i], false);
    (void)lvs;
    snprintf(t, sizeof t, "(%c) %s", part, reject ? "Reject H0" : "Do not reject H0");
    answer_text(t);
    return true;
}

/* Two events A, B: from the probabilities given, P(A and B), P(A or B), P(A|B), P(B|A), independence */
static bool t_cond(A, uint8_t const *ch)
{
    bool given_ind = ch[6] == 1;                    /* "A" "\xe6\xc4" "B are independent" (AQA 7356/2 Jun25 Q14) */
    if(!cas_ready()) return false;
    cx P[6] = { 0 };                                /* A, B, A" "\xe6\xc4" "B, A" "\xe6\xc3" "B, A given B, B given A */
    bool ok = true;
    for(int i = 0; i < 6; i++) if(a[i][0]) {
        P[i] = parse(a[i], i, &ok);
        if(!ok) return false;
        double v = cas_eval(P[i], NULL);
        if(!(v >= 0 && v <= 1)) return fail("Range ERROR", "A probability: 0 to 1", i);
    }
    /* what the givens give, in the order a student finds them */
    cx ONE = c_int(1);
    for(int pass = 0; pass < 3; pass++) {
        if(!P[2] && given_ind && P[0] && P[1]) { P[2] = cas_simplify(c_mul(P[0], P[1]));
            cas_work_text("Independent:", "P(A" "\xe6\xc4" "B) = P(A)\xa9P(B) = \x06" "0\xa9\x06" "1 = \x06" "2", (cx[]){ P[0], P[1], P[2] }, 3); }
        if(!P[1] && given_ind && P[0] && P[2] && !c_is(P[0], 0)) { P[1] = cas_simplify(c_div(P[2], P[0]));
            cas_work_text("Independent:", "P(B) = P(A" "\xe6\xc4" "B)" DIV "P(A) = \x06" "0", (cx[]){ P[1] }, 1); }
        if(!P[0] && given_ind && P[1] && P[2] && !c_is(P[1], 0)) { P[0] = cas_simplify(c_div(P[2], P[1]));
            cas_work_text("Independent:", "P(A) = P(A" "\xe6\xc4" "B)" DIV "P(B) = \x06" "0", (cx[]){ P[0] }, 1); }
        if(!P[2] && P[0] && P[1] && P[3]) { P[2] = cas_simplify(c_sub(c_add(P[0], P[1]), P[3]));
            cas_work_text("P(A" "\xe6\xc4" "B)", "= P(A) + P(B) - P(A" "\xe6\xc3" "B) = \x06" "0 + \x06" "1 - \x06" "2 = \x06" "3", (cx[]){ P[0], P[1], P[3], P[2] }, 4); }
        if(!P[2] && P[4] && P[1]) { P[2] = cas_simplify(c_mul(P[4], P[1]));
            cas_work_text("P(A" "\xe6\xc4" "B)", "= P(A|B)\xa9P(B) = \x06" "0\xa9\x06" "1 = \x06" "2", (cx[]){ P[4], P[1], P[2] }, 3); }
        if(!P[2] && P[5] && P[0]) { P[2] = cas_simplify(c_mul(P[5], P[0]));
            cas_work_text("P(A" "\xe6\xc4" "B)", "= P(B|A)\xa9P(A) = \x06" "0\xa9\x06" "1 = \x06" "2", (cx[]){ P[5], P[0], P[2] }, 3); }
        if(!P[0] && P[2] && P[5] && !c_is(P[5], 0)) { P[0] = cas_simplify(c_div(P[2], P[5]));
            cas_work_text("P(A)", "= P(A" "\xe6\xc4" "B)" DIV "P(B|A) = \x06" "0", (cx[]){ P[0] }, 1); }
        if(!P[1] && P[2] && P[4] && !c_is(P[4], 0)) { P[1] = cas_simplify(c_div(P[2], P[4]));
            cas_work_text("P(B)", "= P(A" "\xe6\xc4" "B)" DIV "P(A|B) = \x06" "0", (cx[]){ P[1] }, 1); }
        if(!P[0] && P[1] && P[2] && P[3]) { P[0] = cas_simplify(c_add(c_sub(P[3], P[1]), P[2]));
            cas_work_text("P(A)", "= P(A" "\xe6\xc3" "B) - P(B) + P(A" "\xe6\xc4" "B) = \x06" "0", (cx[]){ P[0] }, 1); }
        if(!P[1] && P[0] && P[2] && P[3]) { P[1] = cas_simplify(c_add(c_sub(P[3], P[0]), P[2]));
            cas_work_text("P(B)", "= P(A" "\xe6\xc3" "B) - P(A) + P(A" "\xe6\xc4" "B) = \x06" "0", (cx[]){ P[1] }, 1); }
    }
    if(cas_error) return fail("Math ERROR", NULL, -1);
    if(!P[0] || !P[1] || !P[2]) {
        cas_work_reset();
        return fail("Missing Value", "Give P(A), P(B) and one more", !P[0] ? 0 : !P[1] ? 1 : 2);
    }
    double pa = cas_eval(P[0], NULL), pb = cas_eval(P[1], NULL), pab = cas_eval(P[2], NULL);
    double eps = 1e-9;
    if(!(pab >= -eps && pab <= pa + eps && pab <= pb + eps && pa + pb - pab <= 1 + eps)) {
        cas_work_reset();
        return fail("Math ERROR", "These probabilities don't fit together", -1);
    }
    head("P(A" "\xe6\xc4" "B)");
    if(!cas_work_n()) cas_work("P(A" "\xe6\xc4" "B) =", P[2]);
    take();
    S->value(lab("P(A" "\xe6\xc4" "B)="), P[2]);
    part++;
    head("P(A" "\xe6\xc3" "B)");
    cx por = cas_simplify(c_sub(c_add(P[0], P[1]), P[2]));
    cas_work_text("P(A" "\xe6\xc3" "B)", "= P(A) + P(B) - P(A" "\xe6\xc4" "B) = \x06" "0 + \x06" "1 - \x06" "2 = \x06" "3", (cx[]){ P[0], P[1], P[2], por }, 4);
    cx nei = cas_simplify(c_sub(ONE, por));
    cas_work_text("Neither:", "1 - P(A" "\xe6\xc3" "B) = \x06" "0", (cx[]){ nei }, 1);
    take();
    S->value(lab("P(A" "\xe6\xc3" "B)="), por);
    part++;
    head("Conditional: P(A|B)=P(A" "\xe6\xc4" "B)" DIV "P(B)");
    cx agb = !c_is(P[1], 0) ? cas_simplify(c_div(P[2], P[1])) : 0, bga = !c_is(P[0], 0) ? cas_simplify(c_div(P[2], P[0])) : 0;
    if(agb) cas_work_text("P(A|B)", "= \x01P(A" "\xe6\xc4" "B)\x02P(B)\x03 = \x01\x06" "0\x02\x06" "1\x03 = \x06" "2", (cx[]){ P[2], P[1], agb }, 3);
    if(bga) cas_work_text("P(B|A)", "= \x01P(A" "\xe6\xc4" "B)\x02P(A)\x03 = \x01\x06" "0\x02\x06" "1\x03 = \x06" "2", (cx[]){ P[2], P[0], bga }, 3);
    take();
    if(agb) S->value(lab("P(A|B)="), agb);
    if(bga) S->value("P(B|A)=", bga);
    part++;
    cx prod = cas_simplify(c_mul(P[0], P[1]));
    bool ind = fabs(cas_eval(prod, NULL) - pab) < 1e-9;
    if(given_ind && !ind) return fail("Math ERROR", "Not independent: P(A)\xa9P(B)\x11P(A" "\xe6\xc4" "B)", 6);
    if(given_ind) return true;                      /* (given: nothing to test) */
    head("Independent? P(A)" "\xa9" "P(B)=P(A" "\xe6\xc4" "B)?");
    cas_work_text("P(A)\xa9P(B)", "= \x06" "0\xa9\x06" "1 = \x06" "2", (cx[]){ P[0], P[1], prod }, 3);
    cas_work_text("", ind ? "= P(A" "\xe6\xc4" "B): independent" : "\x11 P(A" "\xe6\xc4" "B) = \x06" "0: not independent", (cx[]){ P[2] }, 1);
    if(pab < eps) cas_work("P(A" "\xe6\xc4" "B) = 0: mutually exclusive", 0);
    take();
    answer_text(ind ? "(d) Independent" : "(d) Not independent");
    return true;
}

/* Normal distribution N(mu, sigma^2): a missing mean or SD from a known x and its probability first,
   then P(From < X < To) and the x with a given probability, each standardised as a student writes */
static bool t_normal(A, uint8_t const *ch)
{
    double mu = NAN, sg = NAN;
    if(a[0][0] && !value_of(a[0], &mu, 0, "Mean: a number")) return false;
    if(a[1][0] && !value_of(a[1], &sg, 1, "SD: a number")) return false;
    if(a[1][0] && !(sg > 0)) return fail("Range ERROR", "SD: more than 0", 1);
    char t[160], A1[32], B1[32], C1[32], D1[32];
    if(isnan(mu) || isnan(sg)) {
        if(isnan(mu) && isnan(sg)) return fail("Missing Value", "Fill in the mean or the SD", 0);
        double kx, kp;
        if(!a[6][0] || !a[8][0]) return fail("Missing Value", isnan(mu) ? "Mean empty: fill in a known x and its probability" : "SD empty: fill in a known x and its probability", a[6][0] ? 8 : 6);
        if(!value_of(a[6], &kx, 6, "x: a number") || !value_of(a[8], &kp, 8, "A probability: 0 to 1")) return false;
        if(!(kp > 0 && kp < 1)) return fail("Range ERROR", "A probability: between 0 and 1", 8);
        double pl = ch[7] ? 1 - kp : kp, z;
        dist_t N = { D_NORMAL, 0, 1, 0 };
        if(!dm_inverse(&N, TAIL_LE, pl, &z)) return fail("Math ERROR", NULL, 8);
        head(isnan(mu) ? "Find the mean" : "Find the SD");
        num(kx, 10, A1, sizeof A1); num(kp, 10, B1, sizeof B1); num(pl, 10, C1, sizeof C1); num(z, 5, D1, sizeof D1);
        if(ch[7]) { snprintf(t, sizeof t, "P(X>%s)=%s, so P(X<%s)=%s", A1, B1, A1, C1); line(t, false); }
        snprintf(t, sizeof t, "Inverse normal: P(Z<z)=%s, z=%s", C1, D1); line(t, false);
        if(isnan(mu)) {
            num(sg, 10, B1, sizeof B1);
            snprintf(t, sizeof t, "z=(x-" MU ")" DIV SIG ": %s=(%s-" MU ")" DIV "%s", D1, A1, B1); line(t, false);
            mu = kx - z * sg;
            num(mu, 5, C1, sizeof C1);
            snprintf(t, sizeof t, MU "=%s-%s" "\xa9" "%s=%s", A1, D1, B1, C1); line(t, false);
            S->value(lab(MU "="), c_flt(mu));
        }
        else {
            num(mu, 10, B1, sizeof B1);
            if(fabs(z) < 1e-12) return fail("Math ERROR", "P=0.5 is the mean: no SD from it", 8);
            snprintf(t, sizeof t, "z=(x-" MU ")" DIV SIG ": %s=(%s-%s)" DIV SIG, D1, A1, B1); line(t, false);
            sg = (kx - mu) / z;
            if(!(sg > 0)) return fail("Math ERROR", "That gives an SD of 0 or less", 8);
            num(sg, 5, C1, sizeof C1);
            snprintf(t, sizeof t, SIG "=(%s-%s)" DIV "%s=%s", A1, B1, D1, C1); line(t, false);
            S->value(lab(SIG "="), c_flt(sg));
        }
        part++;
    }
    bool any = false;
    num(mu, 10, A1, sizeof A1); num(sg, 10, B1, sizeof B1);
    if(a[2][0] || a[3][0]) {
        double lo = -INFINITY, hi = INFINITY;
        if(a[2][0] && !value_of(a[2], &lo, 2, "From: a number")) return false;
        if(a[3][0] && !value_of(a[3], &hi, 3, "To: a number")) return false;
        if(lo > hi) return fail("Range ERROR", "From must be below To", 2);
        double z1 = (lo - mu) / sg, z2 = (hi - mu) / sg, l1, h1, l2, h2;
        dm_norm_pq(z1, &l1, &h1);
        dm_norm_pq(z2, &l2, &h2);
        double p = a[2][0] && a[3][0] ? l2 - l1 : a[2][0] ? h1 : l2;
        head("Probability: standardise");
        snprintf(t, sizeof t, "X~N(%s, %s" SQ ")", A1, B1); line(t, false);
        char P1[48], Z1[48], Z2[48], pv[32], fs[32], ts[32];
        num(lo, 10, fs, sizeof fs); num(hi, 10, ts, sizeof ts); num(z1, 4, Z1, sizeof Z1); num(z2, 4, Z2, sizeof Z2); num(p, 4, pv, sizeof pv);
        if(a[2][0] && a[3][0]) snprintf(P1, sizeof P1, "P(%s<X<%s)", fs, ts);
        else if(a[2][0]) snprintf(P1, sizeof P1, "P(X>%s)", fs);
        else snprintf(P1, sizeof P1, "P(X<%s)", ts);
        if(a[2][0]) { snprintf(t, sizeof t, "z=(%s-%s)" DIV "%s=%s", fs, A1, B1, Z1); line(t, false); }
        if(a[3][0]) { snprintf(t, sizeof t, "z=(%s-%s)" DIV "%s=%s", ts, A1, B1, Z2); line(t, false); }
        if(a[2][0] && a[3][0]) snprintf(t, sizeof t, "%s=P(%s<Z<%s)=%s", P1, Z1, Z2, pv);
        else if(a[2][0]) snprintf(t, sizeof t, "%s=P(Z>%s)=%s", P1, Z1, pv);
        else snprintf(t, sizeof t, "%s=P(Z<%s)=%s", P1, Z2, pv);
        line(t, false);
        strncat(P1, "=", sizeof P1 - strlen(P1) - 1);
        S->value(lab(P1), c_flt(p));
        part++;
        any = true;
    }
    if(a[5][0]) {
        double p, z, x;
        if(!value_of(a[5], &p, 5, "A probability: 0 to 1")) return false;
        if(!(p > 0 && p < 1)) return fail("Range ERROR", "A probability: between 0 and 1", 5);
        double pl = ch[4] ? 1 - p : p;
        dist_t N = { D_NORMAL, 0, 1, 0 };
        if(!dm_inverse(&N, TAIL_LE, pl, &z)) return fail("Math ERROR", NULL, 5);
        x = mu + z * sg;
        char ps[32], pls[32], zs[32], xs[32];
        num(p, 10, ps, sizeof ps); num(pl, 10, pls, sizeof pls); num(z, 5, zs, sizeof zs); num(x, 5, xs, sizeof xs);
        head(ch[4] ? "x with P(X>x) given" : "x with P(X<x) given");
        if(ch[4]) { snprintf(t, sizeof t, "P(X>x)=%s, so P(X<x)=%s", ps, pls); line(t, false); }
        snprintf(t, sizeof t, "Inverse normal: P(Z<z)=%s, z=%s", pls, zs); line(t, false);
        snprintf(t, sizeof t, "x=" MU "+z" SIG "=%s+%s" "\xa9" "%s=%s", A1, zs, B1, xs); line(t, false);
        S->value(lab("x="), c_flt(x));
        any = true;
    }
    if(!any && part == 'a') return fail("Missing Value", "Fill in From or To, or a probability", 2);
    return true;
}

//--- Mechanics: the Formula Solver's engine ---------------------------------------------------

/* map[i]: the Formula Solver field that this form's field i is (-1: none) */
static bool t_mech(A, int form, signed char const *map, int nmap)
{
    xf_form_t const *F = &xf_forms[form];
    double kn[XF_MAXF];
    for(int i = 0; i < F->nf; i++) kn[i] = F->f[i].def == XF_ZERO ? 0 : F->f[i].def == XF_NINE8 ? 9.8 : NAN;
    int given = 0;
    for(int i = 0; i < nmap; i++) {
        int j = map[i];
        if(j < 0 || !a[i][0]) continue;
        double v;
        if(!value_of(a[i], &v, i, "A number")) return false;
        kn[j] = v;
        if(F->f[j].def == XF_EMPTY) given++;
    }
    int unknown = 0;
    for(int i = 0; i < F->nf; i++) if(isnan(kn[i])) unknown++;
    if(!unknown) return fail("Missing Value", "Leave empty what to find", -1);
    if(!cas_ready()) return false;
    uint16_t (*out)[XF_MAXF] = malloc(XF_SOLS * sizeof *out);
    if(!out) return fail("Memory ERROR", NULL, -1);
    int n = 0, rc = xf_solve_sym(form, kn, NULL, out, &n);
    if(rc != XF_OK) {
        free(out);
        cas_work_reset();
        double (*sol)[XF_MAXF] = malloc(XF_SOLS * sizeof *sol);
        if(!sol) return fail("Memory ERROR", NULL, -1);
        rc = xf_solve_any(form, kn, sol, &n);
        if(rc != XF_OK) {
            free(sol);
            return fail(rc == XF_NOT_ENOUGH ? "Missing Value" : "Math ERROR",
                        rc == XF_NOT_ENOUGH ? "Not enough given to find it" : rc == XF_NO_SOLUTION ? "No solution: check the values" : "No exact working found", -1);
        }
        /* numbers the exact engine can't write steps for (a speed typed as √(40²+25²), AQA 7357/2 Jun25 Q14):
           the Formula Solver's own numeric answers, and the Working says there are no steps */
        head("Find the unknowns");
        line("No steps for these numbers: the", false);
        line("values are the Formula Solver's", false);
        for(int k = 0; k < n; k++) {
            if(n > 1) { char s[24]; snprintf(s, sizeof s, "Solution %d:", k + 1); answer_text(s); }
            bool firstrow = true;
            for(int i = 0; i < F->nf; i++) {
                if(!isnan(kn[i]) || !isfinite(sol[k][i])) continue;
                char l[100], v[40];
                num(sol[k][i], 10, v, sizeof v);
                char const *u = F->f[i].unit ? F->f[i].unit : "";
                snprintf(l, sizeof l, "%s%s=%s%s%s", firstrow && k == 0 ? "(a) " : "", F->f[i].name, v, *u ? " " : "", u);
                answer_text(l);
                line(l + (firstrow && k == 0 ? 4 : 0), false);
                firstrow = false;
            }
        }
        free(sol);
        return true;
    }
    char h[80] = "Find ";
    bool first = true;
    for(int i = 0; i < F->nf; i++) if(isnan(kn[i]) && strlen(h) + strlen(F->f[i].name) + 3 < sizeof h) {
        if(!first) strcat(h, ", ");
        strcat(h, F->f[i].name);
        first = false;
    }
    head(h);
    take();
    for(int k = 0; k < n; k++) {
        if(n > 1) { char s[24]; snprintf(s, sizeof s, "Solution %d:", k + 1); answer_text(s); }
        bool firstrow = true;
        for(int i = 0; i < F->nf; i++) {
            if(!isnan(kn[i]) || !out[k][i]) continue;
            /* as the mark scheme writes a mechanics answer: a decimal with its unit (s=14.85 m, not 297/20;
               R=177.6385823 N, not 196cos(5π/36)) */
            char l[100], v[40];
            double d = cas_eval(out[k][i], NULL);
            if(isfinite(d)) num(d, 10, v, sizeof v);
            else { expr_t *e = m2_new(NULL, 0, false); v[0] = 0; if(e) { cas_show(out[k][i], e); m2_to_linear(e, v, sizeof v); m2_free(e); } }
            char const *u = F->f[i].unit ? F->f[i].unit : "";
            snprintf(l, sizeof l, "%s%s=%s%s%s", firstrow && k == 0 ? "(a) " : "", F->f[i].name, v, *u ? " " : "", u);
            answer_text(l);
            firstrow = false;
        }
    }
    free(out);
    (void)given;
    return true;
}

static signed char const map_suvat[] = { 0, 1, 2, 3, 4 };                 /* s u v a t */
static signed char const map_slope[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };     /* angle m g mu P a R F alpha (then Moving:) */
static signed char const map_moments[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
static signed char const map_proj[] = { 0, 1, 2, 3, 4, 5, 6, 7 };

//--- The types -------------------------------------------------------------------------------

bool xs_solve(int t, char const (*a)[200], uint8_t const *ch, xs_sink_t const *s,
              char const **title, char const **why, int *field)
{
    S = s;
    part = 'a';
    e_title = "Math ERROR";
    e_why = NULL;
    e_field = -1;
    bool ok = false;
    if(!cas_ready()) { *title = e_title; *why = e_why; *field = e_field; return false; }   /* (c_flt and the rest need the CAS's store) */
    switch(t) {
    case XS_STAT: ok = t_stat(a); break;
    case XS_TANGENT: ok = t_tangent(a); break;
    case XS_AREA: ok = t_area(a, ch); break;
    case XS_TRIG: ok = t_trig(a); break;
    case XS_PFRAC: ok = t_pfrac(a, ch); break;
    case XS_BINOM: ok = t_binom(a); break;
    case XS_PARTS: ok = t_int(a, false); break;
    case XS_SUBST: ok = t_int(a, true); break;
    case XS_ROOT: ok = t_root(a, ch); break;
    case XS_VECT: ok = t_vect(a); break;
    case XS_BTEST: ok = t_btest(a, ch); break;
    case XS_NTEST: ok = t_ntest(a, ch); break;
    case XS_COND: ok = t_cond(a, ch); break;
    case XS_NORMAL: ok = t_normal(a, ch); break;
    case XS_SUVAT: ok = t_mech(a, 0, map_suvat, 5); break;
    case XS_SLOPE: ok = t_mech(a, ch[9] ? 3 : 2, map_slope, 9); break;
    case XS_MOMENTS: ok = t_mech(a, 4, map_moments, 10); break;
    case XS_PROJ: ok = t_mech(a, 1, map_proj, 8); break;
    }
    cmd_free();
    cas_work_reset();
    *title = e_title;
    *why = e_why;
    *field = e_field;
    return ok;
}
