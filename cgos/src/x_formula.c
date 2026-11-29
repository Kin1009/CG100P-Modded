/* CG100+: the Formula Solver (see x_formula.h). A CG100+ extra: the real OS
   has no such screen; it is drawn in the Solver's style (solver.c).

   Solving: while there is an equation with just one unknown, every real root
   of it in that field's range is found numerically (samples, then bisection;
   a root where the curve only touches 0 is found from its turning point) and
   each root is carried on as a solution set of its own. Every equation with
   nothing unknown left must then hold, which throws out the pairs that do not
   belong together. */
#include "x_formula.h"
#include "cas.h"

#include <math.h>
#include <string.h>

//--- Forms ------------------------------------------------------------------------------

#define SQ "\xe5\xc2"                  /* superscript 2 */
#define DEG "\x9c"
#define SN "sin(T*pi/180)"
#define CS "sin((90-T)*pi/180)"         /* cos T, exactly 0 at 90 */

static xf_field_t const suvat_f[] = {
    { 'S', XF_ANY, "s", "m", NAN },
    { 'U', XF_ANY, "u", "m/s", NAN },
    { 'V', XF_ANY, "v", "m/s", NAN },
    { 'A', XF_ANY, "a", "m/s" SQ, NAN },
    { 'T', XF_GE0, "t", "s", NAN },
};
/* t's own equation first: its two roots come out earlier one first */
static char const *const suvat_e[] = {
    "V-U-A*T", "S-U*T-A*T^2/2", "S-V*T+A*T^2/2", "V^2-U^2-2*A*S", "S-U*T/2-V*T/2",
};

/* U, angle T, height A, g, time C, range R, greatest height H, landing speed V */
static xf_field_t const proj_f[] = {
    { 'U', XF_GE0, "U", "m/s", NAN },
    { 'T', XF_ANGLE, "\xe6\x47", DEG, NAN },
    { 'A', XF_ANY, "h", "m", 0 },
    { 'G', XF_GT0, "g", "m/s" SQ, 9.8 },
    { 'C', XF_GT0, "t", "s", NAN },
    { 'R', XF_GE0, "R", "m", NAN },
    { 'H', XF_ANY, "H", "m", NAN },
    { 'V', XF_GE0, "V", "m/s", NAN },
};
static char const *const proj_e[] = {
    "A+U*" SN "*C-G*C^2/2",                             /* vertical, at landing */
    "R-U*" CS "*C",                                     /* horizontal */
    "2*G*H-2*G*A-U^2*" SN "^2",                         /* greatest height */
    "V^2-U^2-2*G*A",                                    /* energy */
    /* with t, and with U, taken out: for when neither of the first two has
       just one unknown */
    "2*U^2*A*" CS "^2+2*U^2*R*" SN "*" CS "-G*R^2",
    "A*" CS "+R*" SN "-G*C^2*" CS "/2",
    /* U sin(angle) taken out of H and the vertical: R and H given. (Squared,
       so it has a false root too, which the vertical then throws out) */
    "G^2*C^4/4+G*A*C^2+A^2-2*G*H*C^2",
};

/* angle T, m, g, mu Q, push P, a, reaction R, friction F */
static xf_field_t const force_f[] = {
    { 'T', XF_ANGLE, "\xe6\x47", DEG, NAN },
    { 'M', XF_GT0, "m", "kg", NAN },
    { 'G', XF_GT0, "g", "m/s" SQ, 9.8 },
    { 'Q', XF_GE0, "\xe6\x4b", "", NAN },
    { 'P', XF_ANY, "P", "N", NAN },
    { 'A', XF_ANY, "a", "m/s" SQ, NAN },
    { 'R', XF_GE0, "R", "N", NAN },
    { 'F', XF_GE0, "F", "N", NAN },
};
/* P and a are up the slope; moving up, friction acts down it */
static char const *const force_up_e[] = {
    "R-M*G*" CS, "F-Q*R", "P-M*G*" SN "-F-M*A",
    "P-M*G*" SN "-Q*M*G*" CS "-M*A",
};
static char const *const force_down_e[] = {
    "R-M*G*" CS, "F-Q*R", "P-M*G*" SN "+F-M*A",
    "P-M*G*" SN "+Q*M*G*" CS "-M*A",
};

/* beam L, W; supports at P, Q; loads M at D, N at E; reactions R, S */
static xf_field_t const moment_f[] = {
    { 'L', XF_GT0, "L", "m", NAN },
    { 'W', XF_GE0, "W", "N", NAN },
    { 'P', XF_GE0, "p", "m", NAN },
    { 'Q', XF_GE0, "q", "m", NAN },
    { 'M', XF_GE0, "W\xe5\xd1", "N", NAN },
    { 'D', XF_GE0, "d\xe5\xd1", "m", NAN },
    { 'N', XF_GE0, "W\xe5\xd2", "N", 0 },
    { 'E', XF_GE0, "d\xe5\xd2", "m", 0 },
    { 'R', XF_ANY, "R\xe5\xd1", "N", NAN },
    { 'S', XF_ANY, "R\xe5\xd2", "N", NAN },
};
static char const *const moment_e[] = {
    "R+S-W-M-N",
    "S*Q-S*P-W*L/2+W*P-M*D+M*P-N*E+N*P",               /* moments about p */
    "R*Q-R*P-W*Q+W*L/2-M*Q+M*D-N*Q+N*E",               /* about q: R1 alone */
    /* about a load, which drops out: for two unknown weights */
    "R*P-R*D+S*Q-S*D-W*L/2+W*D-N*E+N*D",
    "R*P-R*E+S*Q-S*E-W*L/2+W*E-M*D+M*E",
};

#define FORM(m, t, fs, es) { m, t, sizeof fs / sizeof *fs, sizeof es / sizeof *es, fs, es }
xf_form_t const xf_forms[XF_NFORMS] = {
    FORM("Constant Acceleration", "Const. Acceleration", suvat_f, suvat_e),
    FORM("Projectile", "Projectile", proj_f, proj_e),
    FORM("Forces & Friction", "Forces & Friction", force_f, force_up_e),
    FORM("Forces & Friction (down)", "Friction (down)", force_f, force_down_e),
    FORM("Moments", "Moments", moment_f, moment_e),
};

//--- Engine -----------------------------------------------------------------------------

#define MAXROOTS 4

static struct {
    xf_form_t const *form;
    cx eq[XF_MAXE];
    uint32_t uses[XF_MAXE];         /* bit i: field i is in the equation */
    double sv[26];                  /* by CAS symbol */
    double v[XF_MAXF];              /* NAN: unknown */
    double (*sol)[XF_MAXF];
    int n;
    bool stalled;
} S;

/* The equation in hand: its one unknown */
static cx cur;
static int cur_sym;

/* The sum at x; *mag: the size of its terms, which says what counts as 0 */
static double value_at(double x, double *mag)
{
    S.sv[cur_sym] = x;
    int n = c_type(cur) == C_ADD ? c_n(cur) : 1;
    double f = 0, m = 0;
    for(int i = 0; i < n; i++) {
        double t = cas_eval(n > 1 ? c_arg(cur, i) : cur, S.sv);
        f += t;
        m += fabs(t);
    }
    *mag = m;
    return f;
}

typedef struct { double lo, hi; bool open; int n; double r[MAXROOTS]; } roots_t;

static void add_root(roots_t *rs, double x)
{
    if(fabs(x) < 1e-9) x = 0;           /* nothing here is that small */
    if(rs->open ? x <= rs->lo : x < rs->lo - 1e-7) return;
    if(x > rs->hi + 1e-7) return;
    if(x < rs->lo) x = rs->lo;
    if(x > rs->hi) x = rs->hi;
    int at = 0;
    for(int i = 0; i < rs->n; i++) {
        if(fabs(x - rs->r[i]) <= 1e-7 * (1 + fabs(x))) return;
        if(rs->r[i] < x) at = i + 1;
    }
    if(rs->n == MAXROOTS) return;
    for(int i = rs->n++; i > at; i--) rs->r[i] = rs->r[i - 1];
    rs->r[at] = x;
}

/* A change of sign between a and b: halve it down. A jump across a pole is
   not a root: the terms must really cancel there */
static void bisect(roots_t *rs, double a, double fa, double b)
{
    double m = a, fm = fa, mag;
    for(int i = 0; i < 90; i++) {
        m = (a + b) / 2;
        fm = value_at(m, &mag);
        if(fm == 0 || m == a || m == b) break;
        if((fm < 0) == (fa < 0)) { a = m; fa = fm; }
        else b = m;
        if(fabs(b - a) <= 4e-16 * fabs(m) + 1e-13) break;
    }
    fm = value_at(m, &mag);
    if(fabs(fm) <= 1e-7 * mag + 1e-10) add_root(rs, m);
}

/* No change of sign from a to b, but the curve comes towards 0 and goes away
   again (sign: its sign at the ends). Halve down on the turning point: past 0
   there are two roots, on 0 one that touches */
static void dip(roots_t *rs, double a, double b, double sign)
{
    double lo = a, hi = b, m = a, mag;
    for(int i = 0; i < 60; i++) {
        m = (lo + hi) / 2;
        double f = value_at(m, &mag);
        if(f * sign < -1e-12 * mag) {
            double fa = value_at(a, &mag);
            bisect(rs, a, fa, m);
            bisect(rs, m, f, b);
            return;
        }
        double h = 1e-4 * (fabs(m) > 1 ? fabs(m) : 1), m2;
        if((value_at(m + h, &m2) - value_at(m - h, &m2)) * sign > 0) hi = m;
        else lo = m;
    }
    double f = value_at(m, &mag);
    if(fabs(f) <= 1e-9 * mag) add_root(rs, m);
}

/* The samples: an angle every degree; anything else 0 and, either side of
   it, 8 to a power of ten from 1e-6 to 1e10 */
#define DECADE8 1.333521432163324       /* 10^(1/8) */
#define HALF 129

/* Every root of cur in the range. False: it is 0 everywhere (it does not fix
   the unknown) */
static bool find_roots(int range, roots_t *rs)
{
    rs->n = 0;
    rs->lo = range == XF_ANY ? -1e12 : 0;
    rs->hi = range == XF_ANGLE ? 90 : 1e12;
    rs->open = range == XF_GT0;
    int count = range == XF_ANGLE ? 91 : 2 * HALF + 1;
    int first = range == XF_ANY || range == XF_ANGLE ? 0 : HALF;
    double x0 = 0, f0 = 0, x1 = 0, f1 = 0, scale = 1e-6;
    for(int i = 0; i < HALF - 1; i++) scale *= DECADE8;     /* 1e10 */
    int seen = 0, zeros = 0;
    for(int i = first; i < count; i++) {
        double x;
        if(range == XF_ANGLE) x = i;
        else if(i < HALF) {
            x = -scale;
            if(i < HALF - 1) scale /= DECADE8;
        }
        else if(i == HALF) { x = 0; scale = 1e-6; }
        else { x = scale; scale *= DECADE8; }
        double mag, f = value_at(x, &mag);
        if(!isfinite(f)) { seen = 0; continue; }
        if(fabs(f) <= 1e-13 * mag) {
            if(++zeros > 24) return false;
            add_root(rs, x);
            f = 0;
        }
        if(seen && f1 * f < 0) bisect(rs, x1, f1, x);
        if(f1 * f > 0 && seen) {
            /* the first or last pair may hide a turning point too */
            if(seen == 1 && fabs(f1) <= fabs(f)) dip(rs, x1, x, f1 < 0 ? -1 : 1);
            if(i == count - 1 && fabs(f) < fabs(f1)) dip(rs, x1, x, f < 0 ? -1 : 1);
        }
        if(seen >= 2 && f0 * f1 > 0 && f1 * f > 0 && fabs(f1) < fabs(f0) && fabs(f1) <= fabs(f))
            dip(rs, x0, x, f1 < 0 ? -1 : 1);
        x0 = x1; f0 = f1; x1 = x; f1 = f;
        seen++;
    }
    return true;
}

static void load_values(void)
{
    for(int i = 0; i < S.form->nf; i++) S.sv[S.form->f[i].sym - 'A'] = S.v[i];
}

/* The equations with nothing unknown left all hold */
static bool consistent(void)
{
    load_values();
    for(int e = 0; e < S.form->ne; e++) {
        bool all = true;
        for(int i = 0; i < S.form->nf; i++)
            if((S.uses[e] >> i & 1) && isnan(S.v[i])) all = false;
        if(!all) continue;
        cur = S.eq[e];
        cur_sym = 25;                       /* Z: in no form */
        double mag, f = value_at(0, &mag);
        if(!(fabs(f) <= 1e-7 * mag + 1e-9)) return false;
    }
    return true;
}

static void keep_set(void)
{
    for(int k = 0; k < S.n; k++) {
        bool same = true;
        for(int i = 0; i < S.form->nf; i++)
            if(fabs(S.sol[k][i] - S.v[i]) > 1e-6 * (1 + fabs(S.v[i]))) same = false;
        if(same) return;
    }
    if(S.n < XF_SOLS) memcpy(S.sol[S.n++], S.v, S.form->nf * sizeof(double));
}

static void search(void)
{
    if(S.n == XF_SOLS || !consistent()) return;
    bool any = false;
    for(int i = 0; i < S.form->nf; i++) if(isnan(S.v[i])) any = true;
    if(!any) { keep_set(); return; }
    for(int e = 0; e < S.form->ne; e++) {
        int unknown = -1, count = 0;
        for(int i = 0; i < S.form->nf; i++)
            if((S.uses[e] >> i & 1) && isnan(S.v[i])) { unknown = i; count++; }
        if(count != 1) continue;
        load_values();
        cur = S.eq[e];
        cur_sym = S.form->f[unknown].sym - 'A';
        roots_t rs;
        if(!find_roots(S.form->f[unknown].range, &rs)) continue;
        for(int k = 0; k < rs.n; k++) {
            S.v[unknown] = rs.r[k];
            search();
        }
        S.v[unknown] = NAN;
        return;                             /* no root: this set has no solution */
    }
    S.stalled = true;
}

int xf_solve(int form, double const *known, double sol[XF_SOLS][XF_MAXF], int *n)
{
    xf_form_t const *F = &xf_forms[form];
    *n = 0;
    bool any = false;
    for(int i = 0; i < F->nf; i++) {
        double v = known[i];
        if(isnan(v)) { any = true; continue; }
        int r = F->f[i].range;
        if((r != XF_ANY && v < 0) || (r == XF_ANGLE && v > 90) || (r == XF_GT0 && v == 0 && F->f[i].sym != 'C')) {
            *n = i;
            return XF_RANGE;
        }
    }
    if(!cas_init(0, 0, 0)) return XF_MEMORY;
    cas_reset();
    S.form = F;
    S.sol = sol;
    S.n = 0;
    S.stalled = false;
    for(int e = 0; e < F->ne; e++) {
        S.eq[e] = cas_parse(F->eq[e]);
        if(!S.eq[e]) return XF_MEMORY;
        S.uses[e] = 0;
        for(int i = 0; i < F->nf; i++)
            if(!c_free_of(S.eq[e], F->f[i].sym - 'A')) S.uses[e] |= 1u << i;
    }
    memset(S.sv, 0, sizeof S.sv);
    memcpy(S.v, known, F->nf * sizeof(double));
    search();
    if(!any) return S.n ? XF_NOTHING : XF_NO_SOLUTION;
    if(S.n) { *n = S.n; return XF_OK; }
    return S.stalled ? XF_NOT_ENOUGH : XF_NO_SOLUTION;
}

//--- Screens ----------------------------------------------------------------------------
#ifndef XF_HOST

#include "equation.h"
#include "eqapp.h"
#include <stdio.h>

extern bopti_image_t img_eq_execute;
bool keypad_type(cursor_t *c, int k);

#define VALUE_Y 48
#define WINDOW 144                      /* six 24-row lines */

static double val[XF_NFORMS][XF_MAXF];  /* kept while CG100+ runs */
static uint8_t filled;                  /* bit k: val[k] has its defaults */

static xf_form_t const *form;
static double *cv;                      /* its values */
static int line, off;                   /* the form: line lit, scroll */

static double sols[XF_SOLS][XF_MAXF];
static double asked[XF_MAXF];           /* the values it was solved from */
static int nsols, sol_at, res_off;

static void scroll_bar(int y, int h, int o, int total)
{
    if(total <= h) return;
    int track = at_bottom(192) - y;
    int len = track * h / total, y0 = y + track * o / total, y1 = y0 + len - 1;
    eq_bar(at_right(381), y0, at_right(381), y1, OS_BLACK);
    eq_bar(at_right(380), y0 + 1, at_right(382), y1 - 1, OS_BLACK);
}

/* "s=" at x; returns where the value goes */
static int put_name(int x, int y, uint16_t fg, int i)
{
    x = eq_put(x, y, OSF_MATH, fg, form->f[i].name);
    return eq_put(x, y, OSF_MATH, fg, "=");
}

/* Norm1, with the OS's exponent (as the Solver writes its numbers) */
static void put_number(int x, int y, uint16_t fg, double v)
{
    char t[64];
    expr_t *e = m2_new(NULL, 0, false);
    ev_show(eq_number(v), 2, e);
    m2_to_linear(e, t, sizeof t);
    m2_free(e);
    eq_put(x, y, OSF_MATH, fg, t);
}

static void put_unit(int y, uint16_t fg, int i)
{
    char const *u = form->f[i].unit;
    eq_put(at_right(358) - os_text_width(OSF_MENU, u), y + 3, OSF_MENU, fg, u);
}

static void pencil_at(int y)
{
    static uint16_t const rows[15] = { 0x0018, 0x003c, 0x001e, 0x00ce, 0x01e4, 0x03f0, 0x07f0,
        0x0fe0, 0x1fc0, 0x3f80, 0x7f00, 0xfe00, 0xfc00, 0xf800, 0xf000 };
    for(int j = 0; j < 15; j++)
        for(int i = 0; i < 15; i++)
            if((rows[j] >> (15 - i)) & 1) eq_bar(at_right(362 + i), y + 4 + j, at_right(362 + i), y + 4 + j, OS_WHITE);
}

/* edit != NULL: the lit line is being typed */
static void draw_form_with(expr_t const *edit, cursor_t const *cur_)
{
    eq_blank();
    eq_put(0, 24, OSF_MATH, EQ_BLUE, form->title);
    int total = (form->nf + 1) * 24;
    /* the lit line and the one below it stay in view, as in the Solver */
    if(line * 24 < off) off = line * 24;
    int next = (line < form->nf ? line + 2 : line + 1) * 24;
    if(next - off > WINDOW) off = next - WINDOW;
    for(int i = 0; i <= form->nf; i++) {
        int y = VALUE_Y + 24 * i - off;
        if(y < VALUE_Y || y + 24 > VALUE_Y + WINDOW) continue;
        bool lit = i == line && !edit;
        if(i == form->nf) {
            dsubimage(FR_X + at_right(289), FR_Y + y, &img_eq_execute, 0, lit ? 24 : 0, 90, 24, DIMAGE_NONE);
            continue;
        }
        uint16_t fg = lit ? OS_WHITE : OS_BLACK;
        if(lit) eq_bar(0, y, at_right(378), y + 23, OS_BLACK);
        int x = put_name(18, y, fg, i);
        if(edit && i == line) {
            m2_clip_x(x, at_right(377));
            m2_draw(edit, x, y, cur_);
            m2_clip_x(-1000, 1000);
            continue;
        }
        if(isnan(cv[i])) eq_put(x, y, OSF_MATH, fg, "?");
        else put_number(x, y, fg, cv[i]);
        put_unit(y, fg, i);
        if(lit) pencil_at(y);
    }
    scroll_bar(VALUE_Y, WINDOW, off, total);
    eq_tab_bar(TB_SETUP);
}

static void draw_form(void) { draw_form_with(NULL, NULL); }

/* the unknowns asked for */
static int result_count(void)
{
    int n = 0;
    for(int i = 0; i < form->nf; i++) if(isnan(asked[i])) n++;
    return n;
}

static void draw_result(void)
{
    eq_blank();
    eq_put(0, 24, OSF_MATH, EQ_BLUE, form->title);
    int top = VALUE_Y;
    if(nsols > 1) {
        char s[24];
        snprintf(s, sizeof s, "Solution %d / %d", sol_at + 1, nsols);
        eq_put(0, top, OSF_MATH, EQ_BLUE, s);
        eq_put(at_right(340), top + 3, OSF_MENU, EQ_BLUE, "\xe6\x90");
        eq_put(at_right(362), top + 3, OSF_MENU, EQ_BLUE, "\xe6\x91");
        top += 24;
    }
    int rows = (VALUE_Y + WINDOW - top) / 24, row = 0;
    for(int i = 0; i < form->nf; i++) {
        if(!isnan(asked[i])) continue;
        int k = row++ - res_off;
        if(k < 0 || k >= rows) continue;
        int y = top + 24 * k;
        put_number(put_name(36, y, OS_BLACK, i), y, OS_BLACK, sols[sol_at][i]);
        put_unit(y, OS_BLACK, i);
    }
    scroll_bar(top, rows * 24, res_off * 24, row * 24);
    eq_tab_bar(TB_SOLVED);
}

/* True: solved, the result is to be shown */
static bool execute(void)
{
    int n, rc = xf_solve(form - xf_forms, cv, sols, &n);
    if(rc == XF_OK) {
        memcpy(asked, cv, sizeof asked[0] * form->nf);
        nsols = n;
        sol_at = res_off = 0;
        return true;
    }
    static char const *const msg[] = { "", "Not enough values", "No Solution", "Range ERROR",
        "Nothing to solve", "Memory ERROR" };
    eq_error(msg[rc], rc == XF_RANGE ? form->f[n].name : NULL, draw_form);
    return false;
}

/* Type on the lit line; first: the key pressed, or -1 to edit what is there.
   An empty line makes the field unknown. True: HOME */
static bool enter(int first)
{
    expr_t *e = m2_new(NULL, 0, false);
    cursor_t c = { e, 0 };
    char before[96] = "";
    if(first >= 0) keypad_type(&c, first);
    else if(!isnan(cv[line])) {
        char t[32];
        ev_num_text(cv[line], 10, '\x87', t, sizeof t);
        if(!strchr(t, 'E')) {
            m2_insert_string(&c, t);
            m2_to_ascii(e, before, sizeof before);
        }
    }
    bool home = false;
    while(1) {
        draw_form_with(e, &c);
        dupdate();
        int k = key_wait();
        if(k == K_EXE || k == K_OK) {
            if(m2_empty(e)) cv[line] = NAN;
            else {
                char ascii[160];
                m2_to_ascii(e, ascii, sizeof ascii);
                if(!before[0] || strcmp(ascii, before)) {   /* unchanged: kept exactly */
                    value_t keep = ev_ans;
                    double v;
                    expr_t *res = m2_new(NULL, 0, false);
                    int rc = ev_line(ascii, res);
                    m2_free(res);
                    if(rc == EV_OK && (ev_ans.im || ev_ans.kind)) rc = ev_ans.im ? EV_NONREAL : EV_SYNTAX;
                    v = ev_ans.d;
                    ev_ans = keep;
                    if(rc == EV_OK && !isfinite(v)) rc = EV_MATH;
                    if(rc != EV_OK) { eq_error(ev_message(rc), NULL, draw_form); continue; }
                    cv[line] = v;
                }
            }
            line++;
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

/* One form until it is left. True: HOME */
static bool run_form(int which)
{
    form = &xf_forms[which];
    cv = val[which];
    if(!(filled >> which & 1)) {
        filled |= 1 << which;
        for(int i = 0; i < form->nf; i++) cv[i] = form->f[i].def;
    }
    line = off = 0;
    bool result = false;
    key_wait_release();
    while(1) {
        if(result) draw_result();
        else draw_form();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&(cursor_t){ NULL, 0 }, k); continue; }
        if(result) {
            int rows = nsols > 1 ? 5 : 6;
            if(k == K_BACK || k == K_PREVTAB) result = false;
            if(k == K_LEFT) { sol_at = (sol_at + nsols - 1) % nsols; res_off = 0; }
            if(k == K_RIGHT) { sol_at = (sol_at + 1) % nsols; res_off = 0; }
            if(k == K_UP && res_off > 0) res_off--;
            if(k == K_DOWN && res_off + rows < result_count()) res_off++;
            continue;
        }
        if(k == K_BACK || k == K_PREVTAB) return false;
        int lines = form->nf + 1;
        if(k == K_UP) line = (line + lines - 1) % lines;
        else if(k == K_DOWN) line = (line + 1) % lines;
        else if(k == K_NEXTTAB) result = execute();
        else if(line == form->nf) {
            if(k == K_EXE || k == K_OK) result = execute();
        }
        else if(k == K_DEL || k == K_AC) cv[line] = NAN;
        else if(k == K_EXE || k == K_OK || k == K_RIGHT) { if(enter(-1)) return true; }
        else if(eq_types_something(k)) { if(enter(k)) return true; }
    }
}

bool x_formula_menu(void (*behind)(void))
{
    static int last;
    popitem_t it[XF_NFORMS];
    for(int i = 0; i < XF_NFORMS; i++) it[i] = (popitem_t){ xf_forms[i].menu, NULL, 0 };
    popup_whole_frame = true;
    int r = popup_list("Formula Solver", it, XF_NFORMS, last, behind);
    popup_whole_frame = false;
    if(r < 0) return false;
    last = r;
    return run_form(r);
}

#endif
