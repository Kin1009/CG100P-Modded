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
        if(!isfinite(v) || fabs(v) > 1e6) continue;     /* UX3: tan at its asymptote (1/tan x = 0): no kernel value */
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

/* UX3: is f undefined at s = x? Each bottom of a fraction, tan's cos, ln's argument and each
   even root's argument is worked out at x EXACTLY (cas_simplify of the substitution), so
   sin 360 deg is 0 and not -2.4e-16; a decimal x (or a value the simplifier leaves) is tested
   with a small tolerance. k: the factor that turns the angles into radians (0: radians).
   When undefined, the Working gets the root and the reason, and true is returned. */
static int at_x(cx b, int s, cx x, cx k, double *val)
{
    cx br = k ? to_radians(b, k) : b;
    int e0 = cas_error;
    cx v = cas_simplify(cas_subst(br, s, x));
    if(cas_error) { cas_error = e0; v = 0; }
    if(v && c_is(v, 0)) { *val = 0; return 0; }
    double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
    sv[s] = cas_eval(x, NULL);                                  /* x in the user's unit: br turns it into radians */
    double d = v ? cas_eval(v, NULL) : cas_eval(br, sv);
    if(!isfinite(d)) d = cas_eval(br, sv);
    *val = d;
    if(v && c_type(v) == C_NUM) return d < 0 ? -1 : 1;         /* exact and not 0 */
    if(!isfinite(d)) return 2;                                    /* not real (or undefined inside) */
    return fabs(d) < 1e-9 ? 0 : d < 0 ? -1 : 1;
}

static int undef_walk(cx a, int s, cx x, cx k, cx *why)
{
    if(c_free_of(a, s)) return 0;
    double d;
    if(c_type(a) == C_POW) {
        int64_t p, q;
        cx b = c_arg(a, 0);
        if(c_rational(c_arg(a, 1), &p, &q) && p < 0 && c_type(b) == C_FN && c_kind(b) == F_TAN) {
            /* 1/tan u is cot u: undefined where sin u = 0, and 0 (not undefined) where cos u = 0 */
            cx sn = c_fn(F_SIN, c_arg(b, 0));
            if(at_x(sn, s, x, k, &d) == 0) { *why = c_rel(R_EQ, sn, c_int(0)); return 1; }
            return undef_walk(c_arg(b, 0), s, x, k, why);
        }
        if(c_rational(c_arg(a, 1), &p, &q)) {
            int z = at_x(b, s, x, k, &d);
            if(p < 0 && z == 0) { *why = c_rel(R_EQ, b, c_int(0)); return 1; }
            if(q % 2 == 0 && z == -1) { *why = c_rel(R_LT, b, c_int(0)); return 3; }
        }
    }
    if(c_type(a) == C_FN && c_kind(a) == F_TAN) {
        cx c = c_fn(F_COS, c_arg(a, 0));
        if(at_x(c, s, x, k, &d) == 0) { *why = c_rel(R_EQ, c, c_int(0)); return 2; }
    }
    if(c_type(a) == C_FN && c_kind(a) == F_LN) {
        int z = at_x(c_arg(a, 0), s, x, k, &d);
        if(z == 0 || z == -1) { *why = c_rel(R_LE, c_arg(a, 0), c_int(0)); return 4; }
    }
    for(int i = 0; i < c_n(a); i++) { int r = undef_walk(c_arg(a, i), s, x, k, why); if(r) return r; }
    return 0;
}

static bool undefined_at(cx f, int s, cx x, cx k)
{
    cx why = 0;
    int r = undef_walk(f, s, x, k, &why);
    if(!r) return false;
    static char const *const what[] = { "", "There a bottom is 0:", "There tan is undefined:",
        "There a square root of a negative:", "There ln of 0 or a negative:" };
    cas_work("Rejected (undefined):", c_rel(R_EQ, c_sym(s), x));
    cas_work(what[r], why);
    return true;
}

bool cas_undefined_at(cx f, int s, cx x)
{
    if(c_type(f) == C_REL) f = c_sub(c_arg(f, 0), c_arg(f, 1));
    return undefined_at(f, s, x, cas_angle_unit ? c_div(c_sym(S_PI), cas_trig_half()) : 0);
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
    cx f0 = f, k0 = radians ? 0 : c_div(c_sym(S_PI), half);      /* UX3: the equation as typed, for the root check */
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
    int no = 0;
    for(int i = 0; i < nr; i++) {
        cx x = exact_root(f, s, roots[i], ks, nk, radians, tiny);
        if(x && !radians && c_type(x) != C_NUM) x = 0;     /* degrees: exact only when rational */
        cx r = x ? x : c_flt(roots[i]);
        if(undefined_at(f0, s, r, k0)) continue;            /* UX3: sin 360 = 0 exactly: cosec undefined */
        out[no++] = r;
    }
    return c_list(out, no);
}

//--- R form (ALG12) ------------------------------------------------------------------------

/* f = A sin(u) + B cos(u) (u linear in s) -> R sin(u+-a) or R cos(u+-a).
   form 1..4 = sin(+), sin(-), cos(+), cos(-); 0 = the one with 0 < a < 90 deg,
   sin first when A > 0. half = the angle unit's half turn. */
cx cas_rform(cx f, int s, int form, cx half)
{
    cx ks[8];
    int nk = kernels(f, s, ks, 0, 8);
    if(nk < 1 || nk > 2) return 0;
    cx u = c_arg(ks[0], 0);
    for(int i = 1; i < nk; i++) if(c_cmp(c_arg(ks[i], 0), u)) return 0;
    cx S = c_sym(TMP), Cc = c_sym(S_K2);
    cx g = replace(replace(f, c_fn(F_SIN, u), S), c_fn(F_COS, u), Cc), c1[2], c2[2];
    if(!c_free_of(g, s)) return 0;
    g = cas_expand(g);
    if(cas_poly(g, TMP, c1, 1) < 0 || cas_poly(c1[0], S_K2, c2, 1) < 0) return 0;
    cx A = c1[1], B = c2[1];
    if(!c_free_of(A, S_K2) || !c_is(c2[0], 0) || c_is(A, 0) || c_is(B, 0)) return 0;
    double a = cas_eval(A, NULL), b = cas_eval(B, NULL);
    if(!isfinite(a) || !isfinite(b)) return 0;
    cx R = c_sqrt(c_add(c_mul(A, A), c_mul(B, B)));
    /* tan(alpha) and alpha in radians for each form */
    cx tn[5]; double al[5];
    tn[1] = c_div(B, A); al[1] = atan2(b, a);
    tn[2] = c_neg(c_div(B, A)); al[2] = atan2(-b, a);
    tn[3] = c_neg(c_div(A, B)); al[3] = atan2(-a, b);
    tn[4] = c_div(A, B); al[4] = atan2(a, b);
    if(!form) {
        static int const pref_s[] = { 1, 2, 4, 3 }, pref_c[] = { 4, 3, 1, 2 };
        int const *p = a > 0 ? pref_s : pref_c;
        for(int i = 0; i < 4 && !form; i++) if(al[p[i]] > 0 && al[p[i]] < M_PI / 2) form = p[i];
        if(!form) form = 1;
    }
    bool radians = c_type(half) == C_SYM;
    half_ = half;
    /* alpha: exact when atan gives a multiple of pi, else a decimal in the unit */
    cx alpha;
    cx tabs = cas_eval(tn[form], NULL) < 0 ? c_neg(tn[form]) : tn[form];
    cx at = c_fn(F_ATAN, tabs);
    bool nice = c_type(at) != C_FN;
    double av = fabs(al[form]);
    if(av > M_PI / 2) nice = false;
    if(nice) alpha = in_unit(at);
    else alpha = c_flt(radians ? av : av * cas_eval(half, NULL) / M_PI);
    if(!nice && radians && fabs(av - cas_eval(at, NULL)) < 1e-12) alpha = at;      /* tan^-1(3/4) */
    int fn = form <= 2 ? F_SIN : F_COS;
    cx A_ = u;                                  /* typed in the user's unit already */
    cx inner = (form == 1 || form == 3) ? c_add(A_, alpha) : c_sub(A_, alpha);
    cx res = c_mul(R, c_fn(fn, inner));
    cas_work("R=", R);
    cas_work("tan\xe6\x47" "=", tabs);
    cas_work("\xe6\x47" "=", alpha);
    if(c_type(alpha) == C_FN) cas_work("\xe6\x47" " (decimal)=", c_flt(av));
    /* max R where the inside is 90 deg (sin) or 0 (cos); min -R 180 deg further */
    cx q = radians ? c_div(c_sym(S_PI), c_int(2)) : c_div(half, c_int(2));
    cx at_max = fn == F_SIN ? q : c_int(0), at_min = c_add(at_max, half);
    cx co[2];
    if(cas_poly(A_, s, co, 1) == 1) {
        cx xmax = c_div(c_sub(c_sub(at_max, (form == 1 || form == 3) ? alpha : c_neg(alpha)), co[0]), co[1]);
        cx xmin = c_div(c_sub(c_sub(at_min, (form == 1 || form == 3) ? alpha : c_neg(alpha)), co[0]), co[1]);
        /* into one turn of x: 0 <= x < period */
        cx per = c_div(c_mul(c_int(2), radians ? c_sym(S_PI) : half), co[1]);
        if(cas_eval(per, NULL) < 0) per = c_neg(per);
        for(int k = 0; k < 4 && cas_eval(xmax, NULL) < 0; k++) xmax = c_add(xmax, per);
        for(int k = 0; k < 4 && cas_eval(xmin, NULL) < 0; k++) xmin = c_add(xmin, per);
        for(int k = 0; k < 4 && cas_eval(xmax, NULL) >= cas_eval(per, NULL); k++) xmax = c_sub(xmax, per);
        for(int k = 0; k < 4 && cas_eval(xmin, NULL) >= cas_eval(per, NULL); k++) xmin = c_sub(xmin, per);
        cas_work("Max R when", c_rel(R_EQ, c_sym(s), xmax));
        cas_work("Min -R when", c_rel(R_EQ, c_sym(s), xmin));
    }
    return res;
}

//--- CQ1: plain solve( on a trig equation; the angle unit for the engines -------------------

int cas_angle_unit;                 /* 0 radians, 1 degrees, 2 gradians (cas_cmd.c sets it from Settings) */

cx cas_trig_half(void)
{
    return cas_angle_unit == 1 ? c_int(180) : cas_angle_unit == 2 ? c_int(200) : c_sym(S_PI);
}

/* s inside sin, cos or tan (sec, cosec and cot are powers of those) */
bool cas_has_trig(cx a, int s)
{
    if(c_type(a) == C_FN && (c_kind(a) == F_SIN || c_kind(a) == F_COS || c_kind(a) == F_TAN) && !c_free_of(c_arg(a, 0), s)) return true;
    for(int i = 0; i < c_n(a); i++) if(cas_has_trig(c_arg(a, i), s)) return true;
    return false;
}

/* f with its angles in radians whatever the unit is (for values) */
cx cas_trig_radians(cx f)
{
    return cas_angle_unit ? to_radians(f, c_div(c_sym(S_PI), cas_trig_half())) : f;
}

/* an equation with s inside sin/cos/tan and no other letter: every root in
   one turn from 0 (trigsolve's default). 0 when it is not one. */
cx cas_solve_trig(cx eq, int s)
{
    if(c_type(eq) == C_REL && c_kind(eq) != R_EQ) return 0;
    if(!cas_has_trig(eq, s)) return 0;
    for(int q = 0; q < S_PI; q++) if(q != s && !c_free_of(eq, q)) return 0;
    cx half = cas_trig_half();
    return cas_trigsolve(eq, s, c_int(0), c_mul(c_int(2), half), half);
}

