/* CG100+ symbolic core, part 3: integration (K2). Built on cas.h only.
   cas_integrate(f, s) tries, in order: the table of standard integrals (inner
   argument a*s+b, quadratics by completing the square), sums and constant
   factors, substitution u = g(s) when f / g' is a function of g alone,
   expanding, trig identities (sin^2, cos^2, tan^2, sin.cos products), partial
   fractions, integration by parts (repeated), e^(ax).sin(bx). Every answer is
   checked: its derivative must equal f at several points, or it is refused. */
#include "cas.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

#define ZERO c_int(0)
#define ONE c_int(1)
#define TMP S_K3                   /* the substitution variable */
#define MAXDEPTH 7

static int depth;
static bool wlog;                  /* the next method found is logged (only the outermost one) */
#define USYM c_sym(20)             /* the substitution variable as shown: U */
static char const *method;         /* the first method used (for the working) */
char const *cas_int_method(void) { return method; }

static cx integ(cx f, int s);

/* u = a*s + b with a != 0 (a, b free of s) */
static bool linear(cx u, int s, cx *a)
{
    cx c[2];
    if(c_free_of(u, s)) return false;
    if(cas_poly(u, s, c, 1) != 1) return false;
    *a = c[1];
    return true;
}

static bool is_sym(cx a, int s) { return c_type(a) == C_SYM && c_kind(a) == s; }
static bool is_fn(cx a, int f) { return c_type(a) == C_FN && c_kind(a) == f; }
static bool num(cx a, double *v) { if(c_type(a) != C_NUM) return false; *v = c_float(a); return true; }

static cx rebuild(cx a, cx const *v)
{
    switch(c_type(a)) {
    case C_ADD: return c_sum(v, c_n(a));
    case C_MUL: return c_prod(v, c_n(a));
    case C_POW: return c_pow(v[0], v[1]);
    case C_FN: return c_fn(c_kind(a), v[0]);
    case C_REL: return c_rel(c_kind(a), v[0], v[1]);
    case C_LIST: return c_list(v, c_n(a));
    }
    return a;
}

/* every copy of the subtree u in a becomes w */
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

static cx ln_abs(cx u) { return c_fn(F_LN, c_fn(F_ABS, u)); }

//--- The table -----------------------------------------------------------------------------

/* b = p X^2 + K with X = s + h: integrals of b^-1 and b^-1/2 */
static cx quad_table(cx b, cx e, int s)
{
    cx c[3];
    if(cas_poly(b, s, c, 2) != 2) return 0;
    double pv, qv, rv;
    if(!num(c[2], &pv) || !num(c[0], &rv)) return 0;
    if(!num(c[1], &qv) && !c_is(c[1], 0)) return 0;
    cx p = c[2], X = c_add(c_sym(s), c_div(c[1], c_mul(c_int(2), p)));
    cx K = c_sub(c[0], c_div(c_mul(c[1], c[1]), c_mul(c_int(4), p)));
    double kv = c_float(K);
    if(c_type(K) != C_NUM) return 0;
    if(c_is(e, -1)) {
        if(kv == 0) return c_neg(c_pow(c_mul(p, X), c_int(-1)));
        if(pv * kv > 0)                         /* 1/sqrt(pK) atan(X sqrt(p/K)) */
            return c_mul(c_pow(c_sqrt(c_mul(p, K)), c_int(-1)), c_fn(F_ATAN, c_mul(X, c_sqrt(c_div(p, K)))));
        if(pv < 0) { p = c_neg(p); K = c_neg(K); }
        cx sp = c_sqrt(p), sk = c_sqrt(c_neg(K));
        cx r = c_mul(c_pow(c_mul(c_int(2), c_mul(sp, sk)), c_int(-1)),
                     ln_abs(c_div(c_sub(c_mul(sp, X), sk), c_add(c_mul(sp, X), sk))));
        return pv < 0 ? c_neg(r) : r;
    }
    if(c_cmp(e, c_rat(-1, 2))) return 0;
    if(pv > 0 && kv > 0) return c_div(c_fn(F_ASINH, c_mul(X, c_sqrt(c_div(p, K)))), c_sqrt(p));
    if(pv > 0 && kv < 0) return c_div(c_fn(F_ACOSH, c_mul(X, c_sqrt(c_div(p, c_neg(K))))), c_sqrt(p));
    if(pv < 0 && kv > 0) return c_div(c_fn(F_ASIN, c_mul(X, c_sqrt(c_div(c_neg(p), K)))), c_sqrt(c_neg(p)));
    return 0;
}

static cx table(cx f, int s)
{
    cx a;
    if(c_free_of(f, s)) return c_mul(f, c_sym(s));
    if(is_sym(f, s)) return c_mul(c_rat(1, 2), c_powi(f, 2));
    if(c_type(f) == C_POW) {
        cx b = c_arg(f, 0), e = c_arg(f, 1);
        if(c_free_of(e, s) && linear(b, s, &a)) {
            if(c_is(e, -1)) return c_div(ln_abs(b), a);
            cx e1 = c_add(e, ONE);
            return c_div(c_pow(b, e1), c_mul(e1, a));
        }
        if(c_free_of(b, s) && linear(e, s, &a)) {
            if(is_sym(b, S_E)) return c_div(f, a);
            return c_div(f, c_mul(a, c_fn(F_LN, b)));
        }
        if(c_is(e, -2) && c_type(b) == C_FN && linear(c_arg(b, 0), s, &a)) {
            cx u = c_arg(b, 0);
            if(is_fn(b, F_COS)) return c_div(c_fn(F_TAN, u), a);
            if(is_fn(b, F_SIN)) return c_neg(c_div(c_fn(F_COS, u), c_mul(a, c_fn(F_SIN, u))));
            if(is_fn(b, F_COSH)) return c_div(c_fn(F_TANH, u), a);
        }
        if(c_is(e, -1) && is_fn(b, F_COS) && linear(c_arg(b, 0), s, &a)) {   /* sec u = ln|sec u + tan u| */
            cx u = c_arg(b, 0);
            return c_div(ln_abs(c_add(f, c_fn(F_TAN, u))), a);
        }
        if(c_is(e, -1) && is_fn(b, F_SIN) && linear(c_arg(b, 0), s, &a)) {   /* cosec u = -ln|cosec u + cot u| */
            cx u = c_arg(b, 0);
            return c_neg(c_div(ln_abs(c_add(f, c_div(c_fn(F_COS, u), c_fn(F_SIN, u)))), a));
        }
        if(c_is(e, -1) && c_type(b) == C_ADD && c_n(b) == 2) {     /* 1/(1 +- cos u) by the half angle */
            for(int sg = 1; sg >= -1; sg -= 2) {
                cx cu = c_arg(b, 0) == ONE ? c_arg(b, 1) : c_arg(b, 0), u, half;
                if(sg < 0) cu = c_neg(cu);
                if(!is_fn(cu, F_COS) || !linear(c_arg(cu, 0), s, &a)) continue;
                if(c_cmp(b, c_add(ONE, sg > 0 ? cu : c_neg(cu)))) continue;
                u = c_arg(cu, 0); half = c_mul(c_rat(1, 2), u);
                if(sg > 0) return c_div(c_fn(F_TAN, half), a);
                return c_neg(c_div(c_fn(F_COS, half), c_mul(a, c_fn(F_SIN, half))));
            }
        }
        if(c_free_of(e, s)) return quad_table(b, e, s);
        return 0;
    }
    if(c_type(f) == C_FN && linear(c_arg(f, 0), s, &a)) {
        cx u = c_arg(f, 0);
        switch(c_kind(f)) {
        case F_SIN: return c_neg(c_div(c_fn(F_COS, u), a));
        case F_COS: return c_div(c_fn(F_SIN, u), a);
        case F_TAN: return c_neg(c_div(ln_abs(c_fn(F_COS, u)), a));
        case F_SINH: return c_div(c_fn(F_COSH, u), a);
        case F_COSH: return c_div(c_fn(F_SINH, u), a);
        case F_TANH: return c_div(c_fn(F_LN, c_fn(F_COSH, u)), a);
        case F_LN: return c_div(c_sub(c_mul(u, f), u), a);
        }
        return 0;
    }
    if(c_type(f) == C_MUL && c_n(f) == 2) {      /* sec u tan u, cosh/sinh pairs are left to substitution */
        cx x = c_arg(f, 0), y = c_arg(f, 1);
        if(is_fn(x, F_TAN)) { cx t = x; x = y; y = t; }
        if(is_fn(y, F_TAN) && c_type(x) == C_POW && c_is(c_arg(x, 1), -1) && is_fn(c_arg(x, 0), F_COS)
           && !c_cmp(c_arg(c_arg(x, 0), 0), c_arg(y, 0)) && linear(c_arg(y, 0), s, &a))
            return c_div(x, a);
    }
    return 0;
}

//--- Helpers for the methods ---------------------------------------------------------------

/* try a method: errors it raises on the way (ln of a negative number...) just mean "no" */
#define TRY(expr) do { int e0_ = cas_error; cx r_ = (expr); if(cas_error) { cas_error = e0_; r_ = 0; } \
                       if(r_) return r_; } while(0)

static int collect(cx a, int s, cx *out, int n, int max)
{
    if(c_free_of(a, s) || is_sym(a, s) || n >= max) return n;
    bool dup = false;
    for(int i = 0; i < n; i++) if(!c_cmp(out[i], a)) dup = true;
    cx lc;
    if(!dup && !linear(a, s, &lc)) out[n++] = a;
    for(int i = 0; i < c_n(a); i++) n = collect(c_arg(a, i), s, out, n, max);
    return n;
}

static cx by_substitution(cx f, int s)
{
    cx cand[24];
    int n = collect(f, s, cand, 0, 24);
    for(int i = 0; i < n; i++) {
        cx u = cand[i];
        if(!c_cmp(u, f)) continue;
        cx du = cas_diff(u, s);
        if(c_is(du, 0)) continue;
        for(int pass = 0; pass < 2; pass++) {
            int e0 = cas_error;
            cx q = c_div(f, du);
            if(pass) q = cas_simplify(q);
            cx r = replace(q, u, c_sym(TMP));
            if(cas_error) { cas_error = e0; continue; }
            if(!c_free_of(r, s)) continue;
            bool me = wlog;
            wlog = false;
            cx F = integ(r, TMP);
            if(cas_error) { cas_error = e0; wlog = me; continue; }
            if(F) {
                if(me) {
                    cas_work("Substitution: U=", u);
                    cas_work("dU/dx=", du);
                    cas_work("Integral in U:", cas_subst(r, TMP, USYM));
                    cas_work("Integrated:", cas_subst(F, TMP, USYM));
                }
                return cas_subst(F, TMP, u);
            }
            wlog = me;
        }
    }
    return 0;
}

static cx linear_root_sub(cx f, int s, int k, cx const *cand0)
{
    (void)k; (void)cand0;
    /* find a power b^e with b linear, e not a whole number */
    cx stack[64];
    int sp = 0;
    stack[sp++] = f;
    while(sp) {
        cx a = stack[--sp], c;
        if(c_type(a) == C_POW && linear(c_arg(a, 0), s, &c) && c_type(c_arg(a, 1)) == C_NUM) {
            int64_t p, q;
            c_rational(c_arg(a, 1), &p, &q);
            if(q != 1) {
                cx b = c_arg(a, 0), coef[2];
                cas_poly(b, s, coef, 1);
                cx back = c_div(c_sub(c_sym(TMP), coef[0]), coef[1]);           /* s in terms of u */
                cx g = cas_expand(c_div(cas_subst(replace(f, b, c_sym(TMP)), s, back), coef[1]));
                if(!c_free_of(g, s)) return 0;
                bool me = wlog;
                wlog = false;
                cx F = integ(g, TMP);
                if(F && me) {
                    cas_work("Substitution: U=", b);
                    cas_work("Integral in U:", cas_subst(g, TMP, USYM));
                    cas_work("Integrated:", cas_subst(F, TMP, USYM));
                }
                if(!F) wlog = me;
                return F ? cas_subst(F, TMP, b) : 0;
            }
        }
        for(int i = 0; i < c_n(a) && sp < 64; i++) stack[sp++] = c_arg(a, i);
    }
    return 0;
}

/* sin^2 u, cos^2 u, tan^2 u and products of sin/cos of linear arguments */
static cx trig_rewrite(cx a, int s, bool *ch)
{
    cx l;
    if(c_type(a) == C_POW && c_is(c_arg(a, 1), 2) && c_type(c_arg(a, 0)) == C_FN && linear(c_arg(c_arg(a, 0), 0), s, &l)) {
        cx u = c_arg(c_arg(a, 0), 0), c2 = c_fn(F_COS, c_mul(c_int(2), u));
        switch(c_kind(c_arg(a, 0))) {
        case F_SIN: *ch = true; return c_mul(c_rat(1, 2), c_sub(ONE, c2));
        case F_COS: *ch = true; return c_mul(c_rat(1, 2), c_add(ONE, c2));
        case F_TAN: *ch = true; return c_sub(c_pow(c_fn(F_COS, u), c_int(-2)), ONE);
        }
    }
    int64_t k;
    if(c_type(a) == C_POW && c_integer(c_arg(a, 1), &k) && k >= 3 && k % 2 && (is_fn(c_arg(a, 0), F_SIN) || is_fn(c_arg(a, 0), F_COS))
       && linear(c_arg(c_arg(a, 0), 0), s, &l)) {
        /* odd powers: sin^(2j+1) u = sin u (1 - cos^2 u)^j, ready for u = cos */
        cx b = c_arg(a, 0), u = c_arg(b, 0), o = c_fn(is_fn(b, F_SIN) ? F_COS : F_SIN, u);
        *ch = true;
        return c_mul(b, c_powi(c_sub(ONE, c_powi(o, 2)), (int)(k / 2)));
    }
    if(c_type(a) == C_MUL) {
        int n = c_n(a), t1 = -1, t2 = -1;
        for(int i = 0; i < n; i++) {
            cx x = c_arg(a, i);
            if((is_fn(x, F_SIN) || is_fn(x, F_COS)) && linear(c_arg(x, 0), s, &l)) { if(t1 < 0) t1 = i; else if(t2 < 0) t2 = i; }
        }
        if(t1 >= 0 && t2 >= 0) {
            cx x = c_arg(a, t1), y = c_arg(a, t2), A = c_arg(x, 0), B = c_arg(y, 0), r;
            if(is_fn(x, F_COS) && is_fn(y, F_SIN)) { cx t = x; x = y; y = t; A = c_arg(x, 0); B = c_arg(y, 0); }
            cx sum = c_add(A, B), dif = c_sub(A, B);
            if(is_fn(x, F_SIN) && is_fn(y, F_COS)) r = c_add(c_fn(F_SIN, sum), c_fn(F_SIN, dif));
            else if(is_fn(x, F_SIN)) r = c_sub(c_fn(F_COS, dif), c_fn(F_COS, sum));
            else r = c_add(c_fn(F_COS, dif), c_fn(F_COS, sum));
            cx v[n];
            int o = 0;
            for(int i = 0; i < n; i++) if(i != t1 && i != t2) v[o++] = c_arg(a, i);
            v[o++] = c_mul(c_rat(1, 2), r);
            *ch = true;
            return c_prod(v, o);
        }
    }
    int n = c_n(a);
    if(!n) return a;
    cx v[n];
    bool any = false;
    for(int i = 0; i < n; i++) { bool c = false; v[i] = trig_rewrite(c_arg(a, i), s, &c); any |= c; }
    if(!any) return a;
    *ch = true;
    return rebuild(a, v);
}

/* numerator and denominator: factors with negative whole exponents go down */
static void split_frac(cx a, cx *nu, cx *de)
{
    cx nv[32], dv[32];
    int nn = 0, nd = 0, n = c_type(a) == C_MUL ? c_n(a) : 1;
    for(int i = 0; i < n && i < 32; i++) {
        cx t = c_type(a) == C_MUL ? c_arg(a, i) : a;
        int64_t k;
        if(c_type(t) == C_POW && c_integer(c_arg(t, 1), &k) && k < 0) dv[nd++] = c_powi(c_arg(t, 0), (int)-k);
        else if(c_type(t) == C_NUM) {
            int64_t p, q;
            c_rational(t, &p, &q);
            nv[nn++] = c_int(p);
            if(q != 1) dv[nd++] = c_int(q);
        }
        else nv[nn++] = t;
    }
    *nu = c_prod(nv, nn);
    *de = c_prod(dv, nd);
}

#define PFD 12
/* Partial fractions of a rational function, then each piece from the table */
static bool pf_only;               /* cas_partfrac: stop at the decomposition */
static cx by_partial_fractions(cx f, int s)
{
    cx nu, de;
    split_frac(cas_together(f), &nu, &de);
    if(c_free_of(de, s)) return 0;
    cx nc[PFD + 1], dc[PFD + 1], qc[PFD + 1];
    int dn = cas_poly(nu, s, nc, PFD), dd = cas_poly(de, s, dc, PFD);
    if(dn < 0 || dd < 1) return 0;
    cx parts[48];
    int np = 0;
    if(dn >= dd) {                                  /* polynomial part */
        for(int k = dn - dd; k >= 0; k--) {
            qc[k] = c_div(nc[k + dd], dc[dd]);
            for(int j = 0; j <= dd; j++) nc[k + j] = c_sub(nc[k + j], c_mul(qc[k], dc[j]));
            parts[np++] = c_mul(c_div(qc[k], c_int(k + 1)), c_powi(c_sym(s), k + 1));
        }
        dn = dd - 1;
    }
    for(int k = dn + 1; k < dd; k++) nc[k] = ZERO;
    cx content, fac[PFD];
    int mult[PFD];
    int nf = cas_factor_list(de, s, &content, fac, mult, PFD);
    if(nf < 1) return 0;
    /* unknowns: A/(lin)^k, (Bs+C)/(quad)^k */
    int deg[PFD], nu_ = 0;
    for(int i = 0; i < nf; i++) {
        cx t[3];
        deg[i] = cas_poly(fac[i], s, t, 2);
        if(deg[i] < 1) return 0;
        if(deg[i] == 2 && mult[i] > 1) return 0;
        nu_ += deg[i] * mult[i];
    }
    if(nu_ != dd || dd > PFD) return 0;
    cx M[PFD][PFD + 1], basis_den[PFD];
    int col = 0, cfac[PFD], cpow[PFD], cx_s[PFD];
    for(int i = 0; i < nf; i++)
        for(int k = 1; k <= mult[i]; k++)
            for(int j = deg[i] - 1; j >= 0; j--) {
                cx v[PFD + 1];
                int o = 0;
                v[o++] = content;
                for(int m = 0; m < nf; m++) {
                    int e = mult[m] - (m == i ? k : 0);
                    if(e) v[o++] = c_powi(fac[m], e);
                }
                if(j) v[o++] = c_sym(s);
                cx b[PFD + 1];
                int db = cas_poly(c_prod(v, o), s, b, PFD);
                for(int r = 0; r < dd; r++) M[r][col] = r <= db ? b[r] : ZERO;
                basis_den[col] = c_mul(content, c_powi(fac[i], k));
                cfac[col] = i; cpow[col] = k; cx_s[col] = j;
                col++;
            }
    for(int r = 0; r < dd; r++) M[r][dd] = r <= dn ? nc[r] : ZERO;
    /* Gauss-Jordan over exact numbers */
    for(int c = 0; c < dd; c++) {
        int p = -1;
        for(int r = c; r < dd; r++) if(!c_is(M[r][c], 0)) { p = r; break; }
        if(p < 0) return 0;
        if(p != c) for(int k = 0; k <= dd; k++) { cx t = M[p][k]; M[p][k] = M[c][k]; M[c][k] = t; }
        cx piv = M[c][c];
        for(int k = c; k <= dd; k++) M[c][k] = c_div(M[c][k], piv);
        for(int r = 0; r < dd; r++)
            if(r != c && !c_is(M[r][c], 0)) {
                cx m = M[r][c];
                for(int k = c; k <= dd; k++) M[r][k] = c_sub(M[r][k], c_mul(m, M[c][k]));
            }
        if(cas_error) return 0;
    }
    method = "Partial fractions";
    bool me = wlog;
    wlog = false;
    cx dec[PFD + 1 + PFD];
    int ndec = 0;
    for(int k = 0; k < np; k++) {                                       /* the polynomial part */
        cx t = cas_diff(parts[k], s);
        if(!c_is(t, 0)) dec[ndec++] = t;
    }
    for(int c = 0; c < dd; c++) {
        if(cx_s[c] && c + 1 < dd) {                  /* (B s + C)/(quadratic)^k as one fraction */
            int64_t p1, q1, p0, q0;
            cx top = c_add(c_mul(M[c][dd], c_sym(s)), M[c + 1][dd]);
            if(c_rational(M[c][dd], &p1, &q1) && c_rational(M[c + 1][dd], &p0, &q0)) {
                int64_t g = q1, h = q0;                  /* whole numbers on top: (12x+1)/(5(x^2+1)) */
                while(h) { int64_t t = g % h; g = h; h = t; }
                int64_t L = q1 / g * q0;
                top = c_add(c_mul(c_int(p1 * (L / q1)), c_sym(s)), c_int(p0 * (L / q0)));
                if(!c_is(top, 0)) {
                    cx k = c_div(c_int(1), c_mul(c_int(L), content)), q = c_powi(fac[cfac[c]], -cpow[c]);
                    dec[ndec++] = c_is(k, 1) ? c_mul(top, q) : c_raw(C_MUL, (cx[]){ k, top, q }, 3);
                }
                c++;
                continue;
            }
            if(!c_is(top, 0)) dec[ndec++] = c_div(top, basis_den[c]);
            c++;
            continue;
        }
        if(!c_is(M[c][dd], 0)) dec[ndec++] = c_div(M[c][dd], basis_den[c]);
    }
    if(pf_only) {
        wlog = me;
        cas_work("Factorise:", cas_factor(de));
        cas_work("Then match coefficients", 0);
        return ndec > 1 ? c_raw(C_ADD, dec, ndec) : dec[0];
    }
    for(int c = 0; c < dd; c++) {
        if(c_is(M[c][dd], 0)) continue;
        cx term = c_div(M[c][dd], basis_den[c]);
        if(cx_s[c]) {
            /* B s/(p s^2 + q s + r): (B/2p)(2ps + q)/(..) - (Bq/2p)/(..) */
            cx t[3];
            cas_poly(fac[cfac[c]], s, t, 2);
            cx B = c_div(M[c][dd], content), k2 = c_div(B, c_mul(c_int(2), t[2]));
            parts[np++] = c_mul(k2, c_fn(F_LN, c_fn(F_ABS, fac[cfac[c]])));
            if(!c_is(t[1], 0)) {
                cx g = integ(c_div(c_neg(c_mul(k2, t[1])), fac[cfac[c]]), s);
                if(!g) { wlog = me; return 0; }
                parts[np++] = g;
            }
            continue;
        }
        (void)cpow;
        cx g = integ(term, s);
        if(!g) { wlog = me; return 0; }
        parts[np++] = g;
    }
    if(me) cas_work("Partial fractions:", ndec > 1 ? c_raw(C_ADD, dec, ndec) : dec[0]);
    return c_sum(parts, np);
}

static bool is_poly(cx a, int s) { cx c[PFD + 1]; return !c_free_of(a, s) && cas_poly(a, s, c, PFD) >= 0; }

static cx by_parts(cx f, int s)
{
    cx P = ONE, T = 0;
    int n = c_type(f) == C_MUL ? c_n(f) : 1;
    for(int i = 0; i < n; i++) {
        cx x = c_type(f) == C_MUL ? c_arg(f, i) : f;
        if(c_free_of(x, s) || is_poly(x, s)) P = c_mul(P, x);
        else if(!T) T = x;
        else return 0;
    }
    if(!T) return 0;
    cx a;
    bool lnlike = (c_type(T) == C_FN && (c_kind(T) == F_LN || c_kind(T) == F_ATAN || c_kind(T) == F_ASIN
                   || c_kind(T) == F_ACOS || c_kind(T) == F_ASINH || c_kind(T) == F_ACOSH || c_kind(T) == F_ATANH))
               || (c_type(T) == C_POW && is_fn(c_arg(T, 0), F_LN) && c_type(c_arg(T, 1)) == C_NUM);
    bool me = wlog;
    wlog = false;
    if(lnlike) {                                   /* u = T, dv = P */
        cx V = integ(P, s);
        if(!V) { wlog = me; return 0; }
        cx du = cas_expand(c_mul(cas_diff(T, s), V));
        cx rest = integ(du, s);
        if(!rest) rest = integ(du = c_mul(cas_diff(T, s), V), s);
        if(!rest) { wlog = me; return 0; }
        if(me) {
            cas_work("By parts: u=", T); cas_work("dv/dx=", P); cas_work("v=", V);
            cas_work("uv - \xe6\xbb" "" "v(du/dx)dx, with v(du/dx)=", du);
        }
        return c_sub(c_mul(T, V), rest);
    }
    wlog = me;
    if(c_is(P, 1)) return 0;
    bool expo = c_type(T) == C_POW && c_free_of(c_arg(T, 0), s) && linear(c_arg(T, 1), s, &a);
    bool trig = c_type(T) == C_FN && (c_kind(T) == F_SIN || c_kind(T) == F_COS || c_kind(T) == F_SINH || c_kind(T) == F_COSH)
                && linear(c_arg(T, 0), s, &a);
    if(!expo && !trig) return 0;
    cx V = table(T, s);                            /* u = P, dv = T */
    if(!V) return 0;
    wlog = false;
    cx vdu = c_mul(cas_diff(P, s), V), rest = integ(vdu, s);
    if(!rest) { wlog = me; return 0; }
    if(me) {
        cas_work("By parts: u=", P); cas_work("dv/dx=", T); cas_work("v=", V);
        cas_work("uv - \xe6\xbb" "" "v(du/dx)dx, with v(du/dx)=", vdu);
    }
    return c_sub(c_mul(P, V), rest);
}

/* e^(a s + c) times sin or cos of (b s + d) */
static cx exp_trig(cx f, int s)
{
    if(c_type(f) != C_MUL || c_n(f) != 2) return 0;
    cx E = c_arg(f, 0), T = c_arg(f, 1), a, b;
    if(c_type(T) == C_POW) { cx t = E; E = T; T = t; }
    if(!(c_type(E) == C_POW && is_sym(c_arg(E, 0), S_E) && linear(c_arg(E, 1), s, &a))) return 0;
    if(!((is_fn(T, F_SIN) || is_fn(T, F_COS)) && linear(c_arg(T, 0), s, &b))) return 0;
    cx u = c_arg(T, 0), sn = c_fn(F_SIN, u), cs = c_fn(F_COS, u);
    cx k = c_div(E, c_add(c_mul(a, a), c_mul(b, b)));
    if(is_fn(T, F_SIN)) return c_mul(k, c_sub(c_mul(a, sn), c_mul(b, cs)));
    return c_mul(k, c_add(c_mul(a, cs), c_mul(b, sn)));
}

//--- The driver ----------------------------------------------------------------------------

static cx integ(cx f, int s)
{
    if(cas_error || depth >= MAXDEPTH) return 0;
    depth++;
    cx r = 0;
    do {
        if((r = table(f, s))) { if(wlog) { wlog = false; cas_work("Standard integral", 0); } break; }
        if(c_type(f) == C_ADD) {
            if(wlog) { wlog = false; cas_work("Integrate term by term", 0); }
            int n = c_n(f);
            cx v[n];
            bool ok = true;
            for(int i = 0; i < n && ok; i++) ok = (v[i] = integ(c_arg(f, i), s)) != 0;
            if(ok) r = c_sum(v, n);
            break;
        }
        if(c_type(f) == C_MUL) {                   /* constant factors out */
            int n = c_n(f), nk = 0, nv = 0;
            cx k[n], v[n];
            for(int i = 0; i < n; i++) { cx x = c_arg(f, i); if(c_free_of(x, s)) k[nk++] = x; else v[nv++] = x; }
            if(nk) {
                cx g = integ(c_prod(v, nv), s);
                if(g) r = c_mul(c_prod(k, nk), g);
                break;
            }
        }
        int e0 = cas_error;
        if((r = exp_trig(f, s))) { if(!method) method = "Parts, twice"; if(wlog) { wlog = false; cas_work("By parts twice (the integral comes back)", 0); } break; }
        if((r = by_substitution(f, s))) { if(!method) method = "Substitution"; break; }
        cas_error = e0;
        cx g = cas_expand(f), nu_, de_;
        split_frac(f, &nu_, &de_);
        bool rational = !c_free_of(de_, s);            /* a fraction: partial fractions first */
        if(rational && (r = by_partial_fractions(f, s))) break;
        cas_error = e0;
        if(c_cmp(g, f) && c_type(g) == C_ADD) { if((r = integ(g, s))) break; }
        bool ch = false;
        g = trig_rewrite(f, s, &ch);
        if(ch) {
            if(!method) method = "Trig identities";
            bool me = wlog;
            wlog = false;
            if((r = integ(cas_expand(g), s))) { if(me) cas_work("Identity:", g); break; }
            wlog = me;
        }
        cas_error = e0;
        if((r = by_partial_fractions(f, s))) break;
        cas_error = e0;
        if((r = by_parts(f, s))) { if(!method) method = "Parts"; break; }
        cas_error = e0;
        if((r = linear_root_sub(f, s, 0, NULL))) { if(!method) method = "Substitution"; break; }
        cas_error = e0;
    } while(0);
    depth--;
    return r;
}

/* d/ds of F equals f at a few points? (where both are real) */
static bool checks(cx F, cx f, int s)
{
    cx d = cas_diff(F, s);
    if(cas_error) return false;
    static double const pts[] = { 0.37, 1.29, 2.71, -0.83, 0.61, 3.3, -1.7, 0.13, 4.4, -3.9, 5.9, 7.1, -6.3, 10.3 };
    double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = 0.3 + 0.17 * i;
    int good = 0;
    for(unsigned i = 0; i < sizeof pts / sizeof *pts; i++) {
        sv[s] = pts[i];
        double a = cas_eval(d, sv), b = cas_eval(f, sv);
        if(!isfinite(a) || !isfinite(b)) continue;
        if(fabs(a - b) > 1e-7 * (1 + fabs(b))) return false;
        good++;
    }
    return good >= 2;
}

/* the partial fractions of a rational function (checked at a few points), or 0 */
cx cas_partfrac(cx f, int s)
{
    depth = 0;
    method = NULL;
    wlog = true;
    pf_only = true;
    int e0 = cas_error;
    cx r = by_partial_fractions(f, s);
    pf_only = false;
    if(cas_error) { cas_error = e0; return 0; }
    if(!r) return 0;
    static double const pts[] = { 0.37, 1.29, 2.71, -0.83, 5.9, -3.3 };
    double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = 0.3 + 0.17 * i;
    int good = 0;
    for(unsigned i = 0; i < sizeof pts / sizeof *pts; i++) {
        sv[s] = pts[i];
        double a = cas_eval(r, sv), b = cas_eval(f, sv);
        if(!isfinite(a) || !isfinite(b)) continue;
        if(fabs(a - b) > 1e-8 * (1 + fabs(b))) return 0;
        good++;
    }
    return good >= 3 ? r : 0;
}

cx cas_integrate(cx f, int s)
{
    depth = 0;
    method = NULL;
    wlog = true;
    int e0 = cas_error;
    cx F = integ(f, s);
    if(cas_error) { cas_error = e0; F = 0; }
    if(!F || !checks(F, f, s)) { cas_error = e0; return 0; }
    return F;
}
