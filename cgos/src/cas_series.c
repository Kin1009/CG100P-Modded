/* CG100+ symbolic core, part 7: series (CLC09 Maclaurin, CLC10 binomial).
   cas_series(f, s, n): the Maclaurin terms up to s^n, f^(k)(0)/k! each (exact,
   by repeated differentiation). cas_binomial(f, s, n, &valid): f = c (a + b s)^p
   expanded the same way, plus where it is valid (|s| < |a/b| when p is not a
   whole number >= 0; valid = 0 for every s). */
#include "cas.h"
#include <math.h>
#include <stddef.h>

#define MAXN 12

static cx at0(cx d, int s)
{
    return cas_simplify(cas_subst(d, s, c_int(0)));
}

static cx series_(cx f, int s, int n, bool top);

cx cas_series(cx f, int s, int n) { return series_(f, s, n, true); }

/* a product: the factors' series multiplied, terms above s^n dropped */
static cx product_series(cx f, int s, int n)
{
    cx r = c_int(1), c[2 * MAXN + 2];
    for(int i = 0; i < c_n(f); i++) {
        cx t = c_arg(f, i);
        cx st = c_free_of(t, s) ? t : series_(t, s, n, false);
        if(!st) return 0;
        r = cas_expand(c_mul(r, st));
        int d = cas_poly(r, s, c, 2 * MAXN + 1);
        if(d < 0) return 0;
        cx keep[MAXN + 1];
        int nk = 0;
        for(int k = 0; k <= d && k <= n; k++) if(!c_is(c[k], 0)) keep[nk++] = c_mul(c[k], c_powi(c_sym(s), k));
        r = nk ? c_sum(keep, nk) : c_int(0);
    }
    return r;
}

static cx series_(cx f, int s, int n, bool top)
{
    if(n < 0 || n > MAXN) return 0;
    int nonconst = 0;
    if(c_type(f) == C_MUL) for(int i = 0; i < c_n(f); i++) if(!c_free_of(c_arg(f, i), s)) nonconst++;
    if(nonconst >= 2) {
        if(top) cas_work("Multiply the factors' series", 0);
        return product_series(f, s, n);
    }
    cx terms[MAXN + 1], d = f;
    int nt = 0;
    int64_t fact = 1;
    static char const *const lab[] = { "f(0)=", "f'(0)=", "f''(0)=", "f'''(0)=" };
    for(int k = 0; k <= n; k++) {
        if(k) { d = cas_simplify(cas_diff(d, s)); fact *= k; }
        if(cas_error) return 0;
        cx v = at0(d, s);
        if(cas_error) return 0;
        if(!isfinite(cas_eval(v, NULL)) && c_free_of(v, S_I)) {
            /* f or a derivative has no value at 0: no Maclaurin series */
            bool letters = false;
            for(int q = 0; q < 26; q++) if(!c_free_of(v, q)) letters = true;
            if(!letters) { cas_error = CAS_MATH; return 0; }
        }
        if(k < 4 && top) cas_work(lab[k], v);
        if(!c_is(v, 0)) terms[nt++] = c_mul(c_div(v, c_int(fact)), c_powi(c_sym(s), k));
    }
    return nt ? c_sum(terms, nt) : c_int(0);
}

/* f = c * (a + b s)^p ? */
static bool binom_form(cx f, int s, cx *c, cx *a, cx *b, cx *p)
{
    cx base = 0, k = c_int(1);
    int n = c_type(f) == C_MUL ? c_n(f) : 1;
    for(int i = 0; i < n; i++) {
        cx t = c_type(f) == C_MUL ? c_arg(f, i) : f;
        if(c_free_of(t, s)) { k = c_mul(k, t); continue; }
        if(base) return false;
        base = t;
    }
    if(!base) return false;
    cx e = c_int(1), lin = base;
    if(c_type(base) == C_POW) { lin = c_arg(base, 0); e = c_arg(base, 1); }
    if(!c_free_of(e, s)) return false;
    cx co[2];
    if(cas_poly(lin, s, co, 1) != 1) return false;
    *c = k; *a = co[0]; *b = co[1]; *p = e;
    return true;
}

cx cas_binomial(cx f, int s, int n, cx *valid)
{
    cx c, a, b, p;
    *valid = 0;
    if(!binom_form(f, s, &c, &a, &b, &p)) return 0;
    if(c_is(a, 0)) return 0;
    int64_t pn;
    bool whole = c_integer(p, &pn) && pn >= 0;
    /* UX4: written as taught, powers as powers (no caret) */
    cas_work_text("Expand", "(a+bx)\x04n\x03 with a = \x06" "0, b = \x06" "1, n = \x06" "2", (cx[]){ a, b, p }, 3);
    if(whole) { if(pn > MAXN) return 0; n = (int)pn; }
    else {
        cx r = c_fn(F_ABS, c_div(a, b));
        *valid = c_rel(R_LT, c_fn(F_ABS, c_sym(s)), r);
        cx w = c_mul(c_pow(a, p), c_pow(c_add(c_int(1), c_mul(c_div(b, a), c_sym(s))), p));
        cas_work_text("Write as", "a\x04n\x03(1+\x01" "b\x02" "a\x03x)\x04n\x03 = \x06" "0", &w, 1);
        cas_work_text("Valid while", "|\x01" "b\x02" "a\x03x| < 1: \x06" "0", valid, 1);
    }
    cx r = 0, terms[MAXN + 1];
    int nt = 0;
    /* coefficient k: c a^p C(p,k) (b/a)^k, C(p,k) = p(p-1)..(p-k+1)/k! */
    cx coef = c_mul(c, c_pow(a, p)), ratio = c_div(b, a);
    for(int k = 0; k <= n; k++) {
        if(k) coef = c_mul(coef, c_div(c_mul(c_sub(p, c_int(k - 1)), ratio), c_int(k)));
        if(cas_error) return 0;
        if(!c_is(coef, 0)) terms[nt++] = c_mul(coef, c_powi(c_sym(s), k));
    }
    r = nt ? c_sum(terms, nt) : c_int(0);
    return r;
}
