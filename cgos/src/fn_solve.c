/* CG100+: Catalog > Function Analysis: d²/dx², SolveN, Solve, FMin, FMax,
   Σ with a step and ∫ with a tolerance; and fn_prep() (fn_prep.h).

   These take their first value unevaluated. fn_prep puts that text aside and
   leaves its number in the line ("SolveN(x^(2)-4)" -> "(`sn(3,26))"); the
   function then runs the text through ev_value() at the x it wants. SolveN,
   FMin and FMax give lists on the real OS: until there are lists, the first
   value (SolveN: the smallest solution; FMin, FMax: x). */
#include "fn_prep.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//--- The texts put aside --------------------------------------------------------

#define NSLOT 16
static char *slot[NSLOT];
static int next_slot;

/* The number of this text; the same text keeps its number (graphs convert a
   line again for every point) */
static int keep(char const *s)
{
    for(int i = 0; i < NSLOT; i++)
        if(slot[i] && !strcmp(slot[i], s)) return i;
    int i = next_slot;
    next_slot = (next_slot + 1) % NSLOT;
    free(slot[i]);
    slot[i] = malloc(strlen(s) + 1);
    if(slot[i]) strcpy(slot[i], s);
    return i;
}

//--- fn_prep ---------------------------------------------------------------------

typedef struct { char *p; int n, cap; } out_t;

static void emit(out_t *o, char const *s)
{
    while(*s && o->n + 1 < o->cap) o->p[o->n++] = *s++;
    o->p[o->n] = 0;
}

static void emit_int(out_t *o, int v)
{
    char t[12];
    snprintf(t, sizeof t, "%d", v);
    emit(o, t);
}

static struct { char const *from, *to; } const ops[] = {
    { "nPr", "`P" }, { "nCr", "`C" }, { "Rmdr", "`R" }, { "Int/", "`Q" } };

enum { W_D2, W_SOLVEN, W_SOLVE, W_FMIN, W_FMAX, W_SIGMA, W_INTEG, W_RNDFIX };
static char const *const calls[] = {
    "deriv2(", "SolveN(", "Solve(", "FMin(", "FMax(", "sigma(", "integ(", "RndFix(" };

#define MAXARG 5
typedef struct { char const *s; int len; } arg_t;

/* The values of a call that starts at s (after its "("); *end: after its ")"
   (which may be missing at the end of a line) */
static int split(char const *s, char const *stop, arg_t *a, char const **end)
{
    int n = 0, depth = 0;
    char const *from = s;
    for(;; s++) {
        bool done = s >= stop || (!depth && *s == ')');
        if(done || (!depth && *s == ',')) {
            if(n < MAXARG) a[n].s = from, a[n].len = (int)(s - from);
            n++;
            from = s + 1;
            if(done) break;
        }
        else if(*s == '(' || *s == '{' || *s == '[') depth++;
        else if(*s == ')' || *s == '}' || *s == ']') depth--;
    }
    *end = s < stop ? s + 1 : stop;
    return n;
}

static int var_name(arg_t a)
{
    if(a.len == 1 && *a.s >= 'A' && *a.s <= 'Z') return *a.s - 'A';
    if(a.len == 1 && (*a.s == 'x' || *a.s == 'r')) return *a.s == 'x' ? 26 : 28;
    if(a.len == 5 && !strncmp(a.s, "theta", 5)) return 27;
    return -1;
}

static void prep(out_t *o, char const *s, char const *stop);

/* The number of a's rewritten text; "left=right" is kept as (left)-(right) */
static void put_text(out_t *o, arg_t a, bool equation)
{
    char buf[400];
    out_t t = { buf, 0, sizeof buf };
    buf[0] = 0;
    char const *eq = NULL;
    int depth = 0;
    for(int i = 0; equation && i < a.len; i++) {
        if(a.s[i] == '(') depth++;
        else if(a.s[i] == ')') depth--;
        else if(a.s[i] == '=' && !depth) { eq = a.s + i; break; }
    }
    if(eq) {
        emit(&t, "(");
        prep(&t, a.s, eq);
        emit(&t, ")-(");
        prep(&t, eq + 1, a.s + a.len);
        emit(&t, ")");
    }
    else prep(&t, a.s, a.s + a.len);
    emit_int(o, keep(buf));
}

static void put_arg(out_t *o, arg_t a)
{
    emit(o, ",");
    prep(o, a.s, a.s + a.len);
}

/* The call w at s (after its "("): false if its values do not fit, so that
   it stays as it was typed */
static bool call(out_t *o, int w, char const **s, char const *stop)
{
    arg_t a[MAXARG];
    char const *end;
    int n = split(*s, stop, a, &end), from = 1, vi = 26;
    switch(w) {
    case W_D2:
        if(n != 2) return false;
        emit(o, "(`d2(");
        put_text(o, a[0], false);
        break;
    case W_SOLVEN:
        if((n == 2 || n == 4) && var_name(a[1]) >= 0) vi = var_name(a[1]), from = 2;
        if(n - from != 0 && n - from != 2) return false;
        emit(o, "(`sn(");
        put_text(o, a[0], true);
        emit(o, ",");
        emit_int(o, vi);
        break;
    case W_SOLVE:
        if(n < 2 || n > 4) return false;
        emit(o, "(`so(");
        put_text(o, a[0], true);
        break;
    case W_FMIN: case W_FMAX:
        if(n < 3 || n > 4) return false;
        emit(o, w == W_FMIN ? "(`fmin(" : "(`fmax(");
        put_text(o, a[0], false);
        break;
    case W_SIGMA:
        if(n != 5 || (vi = var_name(a[1])) < 0) return false;
        emit(o, "(`sg(");
        put_text(o, a[0], false);
        emit(o, ",");
        emit_int(o, vi);
        from = 2;
        break;
    case W_INTEG:                      /* ∫(f,a,b,tol): the built-in ∫ is finer */
        if(n != 4) return false;
        emit(o, "(integ(");
        prep(o, a[0].s, a[0].s + a[0].len);
        put_arg(o, a[1]);
        emit(o, ",`tol(");
        prep(o, a[2].s, a[2].s + a[2].len);
        put_arg(o, a[3]);
        emit(o, ")))");
        *s = end;
        return true;
    default:                           /* RndFix(n) */
        if(n != 1) return false;
        emit(o, "(`rndd(");
        prep(o, a[0].s, a[0].s + a[0].len);
        from = n;
        break;
    }
    for(int i = from; i < n; i++) put_arg(o, a[i]);
    emit(o, "))");
    *s = end;
    return true;
}

static void prep(out_t *o, char const *s, char const *stop)
{
    while(s < stop) {
        unsigned i;
        for(i = 0; i < sizeof ops / sizeof *ops; i++)
            if(!strncmp(s, ops[i].from, strlen(ops[i].from))) break;
        if(i < sizeof ops / sizeof *ops) {
            emit(o, ops[i].to);
            s += strlen(ops[i].from);
            continue;
        }
        for(i = 0; i < sizeof calls / sizeof *calls; i++)
            if(!strncmp(s, calls[i], strlen(calls[i]))) break;
        if(i < sizeof calls / sizeof *calls) {
            char const *after = s + strlen(calls[i]);
            if(call(o, (int)i, &after, stop)) { s = after; continue; }
        }
        /* brackets round these, so that 2Ran# multiplies */
        if(!strncmp(s, "Ran#", 4)) {
            s += 4;
            emit(o, "(`ran(");
            if(s < stop && *s >= '0' && *s <= '9') { char d[2] = { *s++, 0 }; emit(o, d); }
            emit(o, "))");
            continue;
        }
        if(!strncmp(s, "Rnd", 3) && s[3] != '(' && s[3] != 'F') {
            s += 3;
            emit(o, "(`rnd())");
            continue;
        }
        char c[2] = { *s++, 0 };
        emit(o, c);
    }
}

/* Is there anything to rewrite? (Most lines: no, and graphs ask often) */
static bool wanted(char const *s)
{
    for(; *s; s++)
        switch(*s) {
        case '#': case '?': return true;
        case 'n': if(s[1] == 'P' || s[1] == 'C') return true; break;
        case 'R': if(s[1] == 'm' || s[1] == 'n') return true; break;
        case 'S': if(!strncmp(s, "Solve", 5)) return true; break;
        case 'F': if(s[1] == 'M') return true; break;
        case 'I': if(!strncmp(s, "Int/", 4)) return true; break;
        case 'd': if(!strncmp(s, "deriv2(", 7)) return true; break;
        case 's': if(!strncmp(s, "sigma(", 6)) return true; break;
        case 'i': if(!strncmp(s, "integ(", 6)) return true; break;
        }
    return false;
}

void fn_prep(char *ascii, int size)
{
    if(!wanted(ascii)) return;
    char *buf = malloc(size);
    if(!buf) return;
    out_t o = { buf, 0, size };
    buf[0] = 0;
    /* ▸Simp [divisor] ends a line and works on all of it */
    char const *stop = ascii + strlen(ascii), *q = strstr(ascii, "?Simp");
    if(q) {
        char const *d = q + 5;
        while(*d >= '0' && *d <= '9') d++;
        if(*d) q = NULL;               /* something else follows: leave it */
    }
    if(q) {
        emit(&o, "`simp(");
        prep(&o, ascii, q);
        if(q[5]) { emit(&o, ","); emit(&o, q + 5); }
        emit(&o, ")");
    }
    else prep(&o, ascii, stop);
    memcpy(ascii, buf, o.n + 1);
    free(buf);
}

//--- Evaluating the text ---------------------------------------------------------

typedef struct { char const *s; int var; } fun_t;

static bool fun_of(value_t id, int var, fun_t *f)
{
    int i = (int)id.d;
    if(i < 0 || i >= NSLOT || !slot[i] || var < 0 || var > 28) { ev_fail(EV_SYNTAX, NULL); return false; }
    f->s = slot[i];
    f->var = var;
    return true;
}

/* f at t; NAN where it has no value */
static double at(fun_t const *f, double t)
{
    value_t old = ev_vars[f->var];
    ev_vars[f->var] = ev_real(t);
    double y;
    bool ok = ev_value(f->s, &y) && isfinite(y);
    ev_vars[f->var] = old;
    return ok ? y : NAN;
}

value_t fn_snap(double v, double tol)
{
    double x = v, h0 = 1, h1 = 0, k0 = 0, k1 = 1;
    for(int i = 0; i < 20 && fabs(v) < 1e10; i++) {
        double a = floor(x);
        double h = a * h0 + h1, k = a * k0 + k1;
        h1 = h0; h0 = h; k1 = k0; k0 = k;
        if(k > 10000) break;
        if(fabs(v - h / k) <= tol) return ev_frac((int64_t)h, (int64_t)k);
        if(x - a < 1e-12) break;
        x = 1 / (x - a);
    }
    return ev_real(v);
}

static double scale_of(double v) { return fabs(v) > 1 ? fabs(v) : 1; }

//--- d²/dx² ------------------------------------------------------------------------

/* Ridders: central second differences at shrinking steps, extrapolated to
   step 0; keeps the entry that agrees best with its neighbours */
static bool second(fun_t const *f, double x, double *out, double *err)
{
    enum { N = 10 };
    double f0 = at(f, x), t[N][N], best = 0, e = INFINITY;
    if(isnan(f0)) return false;
    double h = fabs(x) > 10 ? fabs(x) * 0.01 : 0.1;
    for(int tries = 0; tries < 9; tries++, h /= 8)
        if(!isnan(at(f, x - h)) && !isnan(at(f, x + h))) break;
    for(int i = 0; i < N; i++, h /= 1.4) {
        double hi = (x + h) - x;            /* a step x can hold exactly */
        t[0][i] = (at(f, x + hi) - 2 * f0 + at(f, x - hi)) / (hi * hi);
        if(isnan(t[0][i])) return false;
        if(!i) best = t[0][0];
        double k = 1.96;
        for(int j = 1; j <= i; j++, k *= 1.96) {
            t[j][i] = (t[j - 1][i] * k - t[j - 1][i - 1]) / (k - 1);
            double d1 = fabs(t[j][i] - t[j - 1][i]), d2 = fabs(t[j][i] - t[j - 1][i - 1]);
            double d = d1 > d2 ? d1 : d2;
            if(d <= e) e = d, best = t[j][i];
        }
        if(i && fabs(t[i][i] - t[i - 1][i - 1]) >= 2 * e) break;
    }
    *out = best;
    *err = e;
    return true;
}

static value_t d2(value_t const *a, int n)
{
    (void)n;
    fun_t f;
    if(!fun_of(a[0], 26, &f) || !fn_real(a[1])) return ev_real(0);
    double d, e;
    if(!second(&f, a[1].d, &d, &e)) return ev_fail(EV_MATH, "No second derivative here");
    double tol = 4 * e, floor_tol = 1e-10 * scale_of(d);
    if(!(tol > floor_tol)) tol = floor_tol;
    if(tol > 1e-6 * scale_of(d)) tol = 1e-6 * scale_of(d);
    ev_want_exact();                    /* as d/dx */
    return fn_snap(d, tol);
}

//--- Roots -------------------------------------------------------------------------

/* The root between a and b, where f changes sign (bisection to the last bit);
   false at a jump or a pole */
static bool bisect(fun_t const *f, double a, double fa, double b, double fb, double *root)
{
    double size = fabs(fa) < fabs(fb) ? fabs(fa) : fabs(fb), m = a, fm = fa;
    for(int i = 0; i < 200; i++) {
        m = a + (b - a) / 2;
        if(m <= a || m >= b) break;
        fm = at(f, m);
        if(isnan(fm)) return false;
        if(fm == 0) { *root = m; return true; }
        if((fm < 0) == (fa < 0)) a = m, fa = fm;
        else b = m, fb = fm;
    }
    *root = fabs(fa) < fabs(fb) ? a : b;
    double left = fabs(fa) < fabs(fb) ? fabs(fa) : fabs(fb);
    return left <= 1e-6 * (size < 1 ? size : 1) + 1e-12;
}

/* The smallest value of sign*f between a and b (golden section) */
static double lowest(fun_t const *f, double a, double b, double sign, double *value)
{
    double const g = 0.6180339887498949;
    double c = b - g * (b - a), d = a + g * (b - a), fc = sign * at(f, c), fd = sign * at(f, d);
    for(int i = 0; i < 60 && b - a > 1e-13 * scale_of(a); i++) {
        if(fc < fd) { b = d; d = c; fd = fc; c = b - g * (b - a); fc = sign * at(f, c); }
        else { a = c; c = d; fc = fd; d = a + g * (b - a); fd = sign * at(f, d); }
        if(fc < 0 || fd < 0) break;     /* it crosses: enough */
    }
    if(fc < fd) { *value = fc; return c; }
    *value = fd;
    return d;
}

/* Tidy a root: a simple fraction next to it that fits no worse */
static value_t root_value(fun_t const *f, double r)
{
    value_t v = fn_snap(r, 1e-9 * scale_of(r));
    if(v.exact && fabs(at(f, v.d)) <= fabs(at(f, r)) + 1e-12) return v;
    return ev_real(r);
}

/* The smallest root from lo to hi. Sample i of N is at point(i): evenly
   spaced inside limits, else x = sinh(t), out to ±5×10^9 */
static value_t solve_n(value_t const *a, int n)
{
    int64_t var;
    fun_t f;
    if(!ev_whole(a[1], &var) || !fun_of(a[0], (int)var, &f)) return ev_real(0);
    bool limited = n == 4;
    double lo = 0, hi = 0;
    if(limited) {
        if(!fn_real(a[2]) || !fn_real(a[3])) return ev_real(0);
        lo = a[2].d, hi = a[3].d;
        if(!(lo < hi)) return ev_fail(EV_MATH, fn_why_relation);
    }
    int N = limited ? 1000 : 2300;
    double x0 = 0, y0 = NAN, x1 = 0, y1 = NAN;
    for(int i = 0; i <= N; i++) {
        double x = limited ? (i == N ? hi : lo + (hi - lo) * i / N) : sinh((i - N / 2) * 0.02);
        double y = at(&f, x), r, low;
        if(y == 0) return root_value(&f, x);
        if(!isnan(y) && !isnan(y1)) {
            if((y < 0) != (y1 < 0)) {
                if(bisect(&f, x1, y1, x, y, &r)) return root_value(&f, r);
            }
            /* |f| dips between its neighbours without changing sign: two
               close roots, or one that only touches */
            else if(!isnan(y0) && (y0 < 0) == (y1 < 0) && fabs(y1) < fabs(y0) && fabs(y1) <= fabs(y)) {
                double sign = y1 < 0 ? -1 : 1;
                double m = lowest(&f, x0, x, sign, &low);
                if(low < 0) {
                    if(bisect(&f, x0, y0, m, sign * low, &r)) return root_value(&f, r);
                }
                else if(low <= 1e-12) return root_value(&f, m);
            }
        }
        x0 = x1, y0 = y1, x1 = x, y1 = y;
    }
    return ev_fail(EV_MATH, fn_why_none);
}

/* Solve(f, start[, lower, upper]): Newton from the start, then the sign
   change nearest to it */
static value_t solve(value_t const *a, int n)
{
    fun_t f;
    double lo = -9e99, hi = 9e99;
    if(!fun_of(a[0], 26, &f) || !fn_real(a[1])) return ev_real(0);
    if(n > 2) { if(!fn_real(a[2])) return ev_real(0); lo = a[2].d; }
    if(n > 3) { if(!fn_real(a[3])) return ev_real(0); hi = a[3].d; }
    if(!(lo < hi)) return ev_fail(EV_MATH, fn_why_relation);
    double start = a[1].d < lo ? lo : a[1].d > hi ? hi : a[1].d;
    double x = start, y = at(&f, x);
    for(int i = 0; i < 40 && !isnan(y); i++) {
        if(y == 0) return root_value(&f, x);
        double h = 1e-6 * scale_of(x);
        double slope = (at(&f, x + h) - at(&f, x - h)) / (2 * h);
        double nx = x - y / slope;
        if(!isfinite(nx) || nx < lo || nx > hi) break;
        double ny = at(&f, nx);
        if(fabs(nx - x) <= 1e-13 * scale_of(x) && fabs(ny) < 1e-6) return root_value(&f, nx);
        x = nx, y = ny;
    }
    double px = start, py = at(&f, start), mx = start, my = py;
    for(double w = 1e-3; w < 1e11; w *= 1.25) {
        double r, q = start + w > hi ? hi : start + w, fq = at(&f, q);
        if(!isnan(py) && !isnan(fq) && (fq < 0) != (py < 0) && bisect(&f, px, py, q, fq, &r))
            return root_value(&f, r);
        px = q, py = fq;
        q = start - w < lo ? lo : start - w, fq = at(&f, q);
        if(!isnan(my) && !isnan(fq) && (fq < 0) != (my < 0) && bisect(&f, q, fq, mx, my, &r))
            return root_value(&f, r);
        mx = q, my = fq;
        if(px >= hi && mx <= lo) break;
    }
    return ev_fail(EV_MATH, fn_why_solve);
}

//--- FMin, FMax ------------------------------------------------------------------

/* The x of the least value of sign*f from lo to hi: the best of 200 samples,
   closed in by golden section, then by where the slope changes sign */
static value_t extreme(value_t const *a, int n, double sign)
{
    fun_t f;
    int64_t acc;
    if(!fun_of(a[0], 26, &f) || !fn_real(a[1]) || !fn_real(a[2])) return ev_real(0);
    if(n > 3) {
        if(!fn_int(a[3], &acc)) return ev_real(0);
        if(acc < 1 || acc > 9) return ev_fail(EV_MATH, fn_why_range);
    }
    double lo = a[1].d, hi = a[2].d, best = INFINITY, v;
    if(!(lo < hi)) return ev_fail(EV_MATH, fn_why_relation);
    enum { N = 200 };
    double w = (hi - lo) / N;
    int k = -1;
    for(int i = 0; i <= N; i++) {
        double y = sign * at(&f, i == N ? hi : lo + w * i);
        if(y < best) best = y, k = i;
    }
    if(k < 0) return ev_fail(EV_MATH, "The function has no value in this range");
    double c = k == N ? hi : lo + w * k;
    double l = c - w < lo ? lo : c - w, r = c + w > hi ? hi : c + w;
    double x = lowest(&f, l, r, sign, &v);
    if(!(v <= best)) x = c, v = best;
    /* golden section stops at half the digits: bisect on the slope */
    double h = 1e-5 * scale_of(x), p = x - 100 * h, q = x + 100 * h;
    if(p - h > lo && q + h < hi) {
        double sp = sign * (at(&f, p + h) - at(&f, p - h)), sq = sign * (at(&f, q + h) - at(&f, q - h));
        if(sp < 0 && sq > 0) {
            for(int i = 0; i < 40; i++) {
                double m = (p + q) / 2, sm = sign * (at(&f, m + h) - at(&f, m - h));
                if(sm < 0) p = m;
                else q = m;
            }
            x = (p + q) / 2;
        }
    }
    double ends[2] = { lo, hi };
    for(int i = 0; i < 2; i++)
        if(fabs(x - ends[i]) < 1e-6 * scale_of(x) && sign * at(&f, ends[i]) <= sign * at(&f, x)) x = ends[i];
    return fn_snap(x, 1e-8 * scale_of(x));
}

static value_t fmin_x(value_t const *a, int n) { return extreme(a, n, 1); }
static value_t fmax_x(value_t const *a, int n) { return extreme(a, n, -1); }

//--- Σ with a step, ∫ with a tolerance ---------------------------------------------

/* Σ(f, var, first, last, step) */
static value_t sum_step(value_t const *a, int n)
{
    (void)n;
    int64_t var, lo, hi, step;
    fun_t f;
    if(!ev_whole(a[1], &var) || !fun_of(a[0], (int)var, &f)) return ev_real(0);
    if(!fn_int(a[2], &lo) || !fn_int(a[3], &hi) || !fn_int(a[4], &step)) return ev_real(0);
    if(lo > hi) return ev_fail(EV_MATH, fn_why_relation);
    if(step < 1 || (hi - lo) / step > 100000) return ev_fail(EV_MATH, fn_why_range);
    double sum = 0;
    for(int64_t k = lo; k <= hi; k += step) {
        double y = at(&f, (double)k);
        if(isnan(y)) return ev_fail(EV_MATH, "A term has no value");
        sum += y;
    }
    return fn_snap(sum, 1e-13 * scale_of(sum));
}

/* ∫'s tolerance: checked, then the upper limit goes on to the built-in ∫ */
static value_t tolerance(value_t const *a, int n)
{
    (void)n;
    if(fn_real(a[1]) && !(a[1].d > 0)) return ev_fail(EV_MATH, fn_why_range);
    return a[0];
}

void evx_extra(void)
{
    ev_register("`d2(", 2, 2, d2);
    ev_register("`sn(", 2, 4, solve_n);
    ev_register("`so(", 2, 4, solve);
    ev_register("`fmin(", 3, 4, fmin_x);
    ev_register("`fmax(", 3, 4, fmax_x);
    ev_register("`sg(", 5, 5, sum_step);
    ev_register("`tol(", 2, 2, tolerance);
}
