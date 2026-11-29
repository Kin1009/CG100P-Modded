/* CG100+ symbolic core, part 4: trig equations in an interval (ALG11).
   cas_trigsolve(eq, s, lo, hi, half) finds every root numerically (sign
   changes, then touching roots), then writes each exactly where it can:
   k pi/q, or a base angle from the equation's own exact kernel values plus a
   whole number of periods; otherwise a decimal. half = the angle unit's half
   turn (pi, 180 or 200): the functions take radians, so s is scaled. */
#include "cas.h"
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define TMP S_K3
#define MAXR 64
#define STEPS 6000

static double F(cx f, int s, double t)
{
    static double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
    sv[s] = t;
    return cas_eval(f, sv);
}

static bool linear(cx u, int s, cx *a, cx *b)
{
    cx c[2];
    if(c_free_of(u, s) || cas_poly(u, s, c, 1) != 1) return false;
    *a = c[1]; *b = c[0];
    return true;
}

static cx rebuild(cx a, cx const *v)
{
    switch(c_type(a)) {
    case C_ADD: return c_sum(v, c_n(a));
    case C_MUL: return c_prod(v, c_n(a));
    case C_POW: return c_pow(v[0], v[1]);
    case C_FN: return c_fn(c_kind(a), v[0]);
    }
    return a;
}
static cx replace(cx a, cx u, cx w)
{
    if(!c_cmp(a, u)) return w;
    int n = c_n(a);
    if(!n) return a;
    cx v[n];
    bool ch = false;
    for(int i = 0; i < n; i++) { v[i] = replace(c_arg(a, i), u, w); if(v[i] != c_arg(a, i)) ch = true; }
    return ch ? rebuild(a, v) : a;
}

/* the argument of every sin, cos, tan times k */
static cx to_radians(cx a, cx k)
{
    if(c_type(a) == C_FN && (c_kind(a) == F_SIN || c_kind(a) == F_COS || c_kind(a) == F_TAN))
        return c_fn(c_kind(a), c_mul(k, to_radians(c_arg(a, 0), k)));
    int n = c_n(a);
    if(!n) return a;
    cx v[n];
    bool ch = false;
    for(int i = 0; i < n; i++) { v[i] = to_radians(c_arg(a, i), k); if(v[i] != c_arg(a, i)) ch = true; }
    return ch ? rebuild(a, v) : a;
}

/* sin/cos/tan of a linear argument */
static int kernels(cx a, int s, cx *k, int n, int max)
{
    cx p, q;
    if(c_type(a) == C_FN && (c_kind(a) == F_SIN || c_kind(a) == F_COS || c_kind(a) == F_TAN)
       && linear(c_arg(a, 0), s, &p, &q)) {
        for(int i = 0; i < n; i++) if(!c_cmp(k[i], a)) return n;
        if(n < max) k[n++] = a;
        return n;
    }
    for(int i = 0; i < c_n(a); i++) n = kernels(c_arg(a, i), s, k, n, max);
    return n;
}

/* an exact number close to v: p/q or +-sqrt(p/q), small q */
static cx exact_value(double v)
{
    for(int q = 1; q <= 24; q++) {
        double p = round(v * q);
        if(fabs(v - p / q) < 1e-11) return c_rat((int64_t)p, q);
        double p2 = round(v * v * q);
        if(p2 > 0 && fabs(v * v - p2 / q) < 1e-11) {
            cx r = c_sqrt(c_rat((int64_t)p2, q));
            return v < 0 ? c_neg(r) : r;
        }
    }
    return 0;
}

/* root r (radians) of f: an exact form, or 0 */
static cx logged[8][2];
static int nlogged;
static cx half_;                    /* the angle unit's half turn, for the working */

/* an angle in radians as the user's unit shows it */
static cx in_unit(cx a)
{
    if(c_type(half_) == C_SYM) return a;
    cx d = c_div(c_mul(a, half_), c_sym(S_PI));
    return c_type(d) == C_NUM ? d : c_flt(cas_eval(d, NULL));
}

/* an expression in radians written back in the user's unit (exact) */
static cx arg_in_unit(cx a)
{
    return c_type(half_) == C_SYM ? a : c_div(c_mul(a, half_), c_sym(S_PI));
}

static void log_kernel(cx K, cx val, cx base, int fk)
{
    for(int i = 0; i < nlogged; i++) if(!c_cmp(logged[i][0], K) && !c_cmp(logged[i][1], val)) return;
    if(nlogged < 8) { logged[nlogged][0] = K; logged[nlogged][1] = val; nlogged++; }
    cx A = arg_in_unit(c_arg(K, 0));
    cas_work("Solve", c_rel(R_EQ, c_fn(fk, A), val));
    cas_work("Principal value:", c_rel(R_EQ, A, in_unit(base)));
    bool deg = c_type(half_) != C_SYM;
    if(fk == F_SIN) cas_work(deg ? "Also 180-it; add 360n" : "Also \xe6\x4f" "-it; add 2\xe6\x4f" "n", 0);
    if(fk == F_COS) cas_work(deg ? "Also -it; add 360n" : "Also -it; add 2\xe6\x4f" "n", 0);
    if(fk == F_TAN) cas_work(deg ? "Add 180n" : "Add \xe6\x4f" "n", 0);
}

static cx exact_root(cx f, int s, double r, cx const *ks, int nk, bool radians, double tiny)
{
    cx pi = c_sym(S_PI);
    double unit = radians ? M_PI : 1;
    for(int i = 0; i < nk; i++) {
        cx K = ks[i], A = c_arg(K, 0), a, b;
        linear(A, s, &a, &b);
        double vA = cas_eval(cas_subst(A, s, c_flt(r)), NULL), v = F(K, s, r);
        /* the kernel's exact value: from the equation in that kernel alone, else by its look */
        cx val = 0, g = replace(f, K, c_sym(TMP));
        if(c_free_of(g, s)) {
            int e0 = cas_error;
            cx sol = cas_solve(g, TMP);
            if(cas_error) { cas_error = e0; sol = 0; }
            for(int j = 0; sol && j < c_n(sol); j++) {
                double w = cas_eval(c_arg(sol, j), NULL);
                if(fabs(w - v) < 1e-9 * (1 + fabs(v))) { val = c_arg(sol, j); break; }
            }
        }
        if(!val) val = exact_value(v);
        if(!val) continue;
        int fk = c_kind(K);
        cx base = c_fn(fk == F_SIN ? F_ASIN : fk == F_COS ? F_ACOS : F_ATAN, val);
        double bv = cas_eval(base, NULL), per = fk == F_TAN ? M_PI : 2 * M_PI;
        cx cand[2] = { base, fk == F_SIN ? c_sub(pi, base) : c_neg(base) };
        int nc = fk == F_TAN ? 1 : 2;
        for(int j = 0; j < nc; j++) {
            double cv = j ? (fk == F_SIN ? M_PI - bv : -bv) : bv;
            double n = round((vA - cv) / per);
            if(fabs(vA - cv - n * per) > 1e-8) continue;
            cx Aex = c_add(cand[j], c_mul(c_int((int64_t)n), fk == F_TAN ? pi : c_mul(c_int(2), pi)));
            cx x = c_div(c_sub(Aex, b), a);
            double xv = cas_eval(x, NULL);
            if(fabs(xv - r) < 1e-8 * (1 + fabs(r))) { log_kernel(K, val, base, fk); return x; }
        }
    }
    for(int q = 1; q <= 24; q++) {
        double k = round(r * q / unit), c = k * unit / q;
        /* close, and f really is 0 there (touching roots are only found to ~1e-8) */
        if(fabs(r - c) < 1e-6 * (1 + fabs(r)) && fabs(F(f, s, c)) < tiny)
            return radians ? c_mul(c_rat((int64_t)k, q), pi) : c_rat((int64_t)k, q);
    }
    return 0;
}

cx cas_trigsolve(cx eq, int s, cx lo, cx hi, cx half)
{
    cx f = eq;
    if(c_type(eq) == C_REL) {
        if(c_kind(eq) != R_EQ) return 0;
        f = c_sub(c_arg(eq, 0), c_arg(eq, 1));
    }
    bool radians = c_type(half) == C_SYM;
    half_ = half;
    nlogged = 0;
    if(!radians) f = to_radians(f, c_div(c_sym(S_PI), half));   /* sin(A) in degrees = sin(A pi/180) */
    double a = cas_eval(lo, NULL), b = cas_eval(hi, NULL);
    if(!isfinite(a) || !isfinite(b) || b < a) { cas_error = CAS_MATH; return 0; }
    double roots[MAXR];
    int nr = 0;
    double h = (b - a) / STEPS, px = a, pv = F(f, s, a);
    #define ADD(x) do { double x_ = (x); bool d_ = false; for(int i_ = 0; i_ < nr; i_++) if(fabs(roots[i_] - x_) < h) d_ = true; \
                        if(!d_ && nr < MAXR) roots[nr++] = x_; } while(0)
    double scale_f = 0;
    for(int i = 0; i <= STEPS; i++) { double v = F(f, s, a + i * h); if(isfinite(v)) scale_f += fmin(fabs(v), 100); }
    scale_f /= STEPS + 1;                          /* typical size (asymptotes capped) */
    double tiny = 1e-9 * (1 + scale_f);
    if(isfinite(pv) && fabs(pv) < tiny) ADD(a);
    double ppv = NAN;
    for(int i = 1; i <= STEPS; i++) {
        double x = (i == STEPS) ? b : a + i * h, v = F(f, s, x);
        if(isfinite(v) && isfinite(pv) && ((pv < 0 && v > 0) || (pv > 0 && v < 0))) {
            double l = px, r = x, lv = pv;
            for(int k = 0; k < 80; k++) {
                double m = 0.5 * (l + r), mv = F(f, s, m);
                if(!isfinite(mv)) break;
                if((lv < 0) == (mv < 0)) { l = m; lv = mv; } else r = m;
            }
            double m = 0.5 * (l + r);
            if(fabs(F(f, s, m)) < 1e-6 * (1 + scale_f)) ADD(m);      /* not an asymptote */
        }
        if(isfinite(v) && fabs(v) < tiny) ADD(x);
        /* a touching root: |f| has a small local minimum at the previous point */
        if(isfinite(ppv) && isfinite(pv) && isfinite(v) && fabs(pv) <= fabs(ppv) && fabs(pv) <= fabs(v)
           && fabs(pv) < 1e-2 * (1 + scale_f) && (pv < 0) == (v < 0) && (pv < 0) == (ppv < 0)) {
            double l = px - h, r = x;
            for(int k = 0; k < 100; k++) {
                double m1 = l + (r - l) * 0.381966, m2 = l + (r - l) * 0.618034;
                if(fabs(F(f, s, m1)) < fabs(F(f, s, m2))) r = m2; else l = m1;
            }
            double m = 0.5 * (l + r);
            if(fabs(F(f, s, m)) < 1e-10 * (1 + scale_f)) ADD(m);
        }
        ppv = pv; px = x; pv = v;
    }
    /* sort */
    for(int i = 1; i < nr; i++) { double t = roots[i]; int j = i; while(j > 0 && roots[j - 1] > t) { roots[j] = roots[j - 1]; j--; } roots[j] = t; }
    cx ks[8];
    int nk = kernels(f, s, ks, 0, 8);
    {
        cas_work("Every root in", c_rel(R_LE, c_rel(R_LE, lo, c_sym(s)), hi));
    }
    cx out[MAXR];
    for(int i = 0; i < nr; i++) {
        cx x = exact_root(f, s, roots[i], ks, nk, radians, tiny);
        if(x && !radians && c_type(x) != C_NUM) x = 0;     /* degrees: exact only when rational */
        out[i] = x ? x : c_flt(roots[i]);
    }
    return c_list(out, nr);
}
