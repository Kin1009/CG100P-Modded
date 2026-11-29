/* CG100+ symbolic core, part 2: rational expressions (one fraction, cancel),
   factorising over the rationals, and solving equations exactly.
   Built on cas.h's public interface only. */
#include "cas.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PD 32                      /* highest polynomial degree handled */
#define ZERO c_int(0)
#define ONE c_int(1)

static bool neg_exponent(cx e)
{
    int64_t p, q;
    if(c_rational(e, &p, &q)) return p < 0;
    if(c_type(e) == C_MUL && c_rational(c_arg(e, 0), &p, &q)) return p < 0;
    return false;
}

/* The letter to work in: x, theta, T, then the first letter present */
int cas_main_symbol(cx a)
{
    static int8_t const order[] = { S_X, S_THETA, 19, 23, 24, 25 };
    for(unsigned i = 0; i < sizeof order; i++) if(!c_free_of(a, order[i])) return order[i];
    for(int s = 0; s < 26; s++) if(!c_free_of(a, s)) return s;
    if(!c_free_of(a, S_R)) return S_R;
    if(!c_free_of(a, S_N)) return S_N;
    return -1;
}

//--- Polynomials with exact coefficients (arrays of cx, c[0] the constant) ---------------------

static cx poly_build(cx const *c, int deg, int s)
{
    cx t[PD + 1], x = c_sym(s);
    for(int i = 0; i <= deg; i++) t[i] = c_mul(c[i], c_powi(x, i));
    return c_sum(t, deg + 1);
}

static bool all_numbers(cx const *c, int deg)
{
    for(int i = 0; i <= deg; i++) if(c_type(c[i]) != C_NUM) return false;
    return true;
}

/* a = q b + r; returns the degree of r (-1: zero). Coefficients are divided
   by b's leading one, so it must not be zero. */
static int poly_divmod(cx const *a, int da, cx const *b, int db, cx *q, int *dq, cx *r)
{
    for(int i = 0; i <= da; i++) r[i] = a[i];
    *dq = da - db;
    for(int i = 0; i <= (da >= db ? da - db : 0); i++) q[i] = ZERO;
    if(da < db) { *dq = -1; }
    cx lead = c_pow(b[db], c_int(-1));
    for(int k = da - db; k >= 0; k--) {
        cx f = cas_expand(c_mul(r[k + db], lead));
        q[k] = f;
        for(int j = 0; j <= db; j++) r[k + j] = cas_expand(c_sub(r[k + j], c_mul(f, b[j])));
    }
    int dr = (da < db ? da : db - 1);
    while(dr >= 0 && c_is(r[dr], 0)) dr--;
    return dr;
}

/* Greatest common divisor of two polynomials with number coefficients (monic) */
static int poly_gcd(cx const *a, int da, cx const *b, int db, cx *g)
{
    cx u[PD + 1], v[PD + 1], q[PD + 1], r[PD + 1];
    int du = da, dv = db, dq;
    memcpy(u, a, (da + 1) * sizeof *u);
    memcpy(v, b, (db + 1) * sizeof *v);
    while(dv >= 0 && !(dv == 0 && c_is(v[0], 0))) {
        int dr = poly_divmod(u, du, v, dv, q, &dq, r);
        memcpy(u, v, (dv + 1) * sizeof *u); du = dv;
        if(dr < 0) break;
        memcpy(v, r, (dr + 1) * sizeof *v); dv = dr;
        if(cas_error) return -1;
    }
    cx lead = c_pow(u[du], c_int(-1));
    for(int i = 0; i <= du; i++) g[i] = c_mul(u[i], lead);
    return du;
}

/* Number coefficients -> whole numbers with no common factor, positive
   leading one; returns the number taken out (c = content * primitive) */
static cx poly_primitive(cx *c, int deg)
{
    int64_t p, q, L = 1, G = 0;
    for(int i = 0; i <= deg; i++) {
        c_rational(c[i], &p, &q);
        int64_t g = L, b = q;
        while(b) { int64_t t = g % b; g = b; b = t; }
        if(L / g > INT64_MAX / 4 / q) return 0;
        L = L / g * q;
    }
    for(int i = 0; i <= deg; i++) {
        c[i] = c_mul(c[i], c_int(L));
        c_rational(c[i], &p, &q);
        int64_t a = p < 0 ? -p : p, b = G;
        while(b) { int64_t t = a % b; a = b; b = t; }
        G = a;
    }
    if(G == 0) G = 1;
    c_rational(c[deg], &p, &q);
    if(p < 0) G = -G;
    for(int i = 0; i <= deg; i++) c[i] = c_div(c[i], c_int(G));
    return c_rat(G, L);
}

//--- One fraction ---------------------------------------------------------------------------------

static void numden(cx a, cx *n, cx *d)
{
    int64_t p, q;
    switch(c_type(a)) {
    case C_NUM:
        c_rational(a, &p, &q);
        *n = c_int(p); *d = c_int(q);
        return;
    case C_ADD: {
        cx N = ZERO, D = ONE;
        for(int i = 0; i < c_n(a); i++) {
            cx ni, di;
            numden(c_arg(a, i), &ni, &di);
            if(c_cmp(di, D) == 0) N = c_add(N, ni);
            else if(c_is(di, 1)) N = c_add(N, cas_expand(c_mul(ni, D)));
            else {
                N = c_add(cas_expand(c_mul(N, di)), cas_expand(c_mul(ni, D)));
                D = cas_expand(c_mul(D, di));
            }
        }
        *n = N; *d = D;
        return; }
    case C_MUL: {
        cx N = ONE, D = ONE;
        for(int i = 0; i < c_n(a); i++) {
            cx ni, di;
            numden(c_arg(a, i), &ni, &di);
            N = c_mul(N, ni); D = c_mul(D, di);
        }
        *n = cas_expand(N); *d = cas_expand(D);
        return; }
    case C_POW: {
        cx b = c_arg(a, 0), e = c_arg(a, 1);
        int64_t k;
        if(c_integer(e, &k)) {
            cx bn, bd;
            numden(b, &bn, &bd);
            if(k > 0) { *n = cas_expand(c_pow(bn, e)); *d = cas_expand(c_pow(bd, e)); }
            else { *n = cas_expand(c_pow(bd, c_int(-k))); *d = cas_expand(c_pow(bn, c_int(-k))); }
            return;
        }
        if(neg_exponent(e)) { *n = ONE; *d = c_pow(b, c_neg(e)); return; }
        break; }
    }
    *n = a; *d = ONE;
}

/* n/d with common polynomial factors cancelled */
static cx cancel(cx n, cx d)
{
    if(c_is(d, 0)) { cas_error = CAS_MATH; return ZERO; }
    if(c_type(d) == C_NUM || c_type(d) == C_FLT) return c_div(n, d);
    int s = cas_main_symbol(d);
    cx a[PD + 1], b[PD + 1], g[PD + 1], q1[PD + 1], q2[PD + 1], r[PD + 1];
    int da = cas_poly(n, s, a, PD), db = cas_poly(d, s, b, PD), dq1, dq2;
    if(da >= 0 && db >= 0 && all_numbers(a, da) && all_numbers(b, db)) {
        int dg = poly_gcd(a, da, b, db, g);
        if(dg > 0) {
            poly_divmod(a, da, g, dg, q1, &dq1, r);
            poly_divmod(b, db, g, dg, q2, &dq2, r);
            memcpy(a, q1, (dq1 + 1) * sizeof *a); da = dq1;
            memcpy(b, q2, (dq2 + 1) * sizeof *b); db = dq2;
        }
        /* whole-number coefficients below, the number left over in front */
        cx cb = poly_primitive(b, db);
        if(!cb) return c_div(n, d);
        cx num = c_div(poly_build(a, da, s), cb);
        if(db == 0) return cas_expand(c_div(num, b[0]));
        return c_mul(cas_expand(num), c_pow(poly_build(b, db, s), c_int(-1)));
    }
    if(da >= 0 && db >= 0 && da >= db && !c_is(b[db], 0)) {
        /* letters in the coefficients: does the bottom divide the top exactly? */
        int dr = poly_divmod(a, da, b, db, q1, &dq1, r);
        if(dr < 0 && !cas_error) return poly_build(q1, dq1, s);
    }
    return c_mul(n, c_pow(d, c_int(-1)));
}

cx cas_together(cx a)
{
    cx n, d;
    if(c_type(a) == C_REL) return c_rel(c_kind(a), cas_together(c_arg(a, 0)), cas_together(c_arg(a, 1)));
    if(c_type(a) == C_LIST) {
        int cnt = c_n(a);
        cx v[cnt ? cnt : 1];
        for(int i = 0; i < cnt; i++) v[i] = cas_together(c_arg(a, i));
        return c_list(v, cnt);
    }
    numden(a, &n, &d);
    n = cas_expand(n);
    if(c_is(n, 0)) return n;
    return cancel(n, cas_expand(d));
}

/* sin(u)^2 + cos(u)^2 -> 1 inside sums: k R sin^2 + k R cos^2 = k R */
static cx pythagoras(cx a)
{
    if(c_type(a) != C_ADD) return a;
    int n = c_n(a);
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++) {
            if(i == j) continue;
            /* term i / sin(u)^2 must equal term j / cos(u)^2 for some u in term i */
            cx ti = c_arg(a, i), tj = c_arg(a, j);
            int cnt = (c_type(ti) == C_MUL) ? c_n(ti) : 1;
            for(int k = 0; k < cnt; k++) {
                cx f = (c_type(ti) == C_MUL) ? c_arg(ti, k) : ti;
                if(c_type(f) != C_POW || !c_is(c_arg(f, 1), 2) || c_type(c_arg(f, 0)) != C_FN || c_kind(c_arg(f, 0)) != F_SIN) continue;
                cx u = c_arg(c_arg(f, 0), 0);
                cx rest = c_div(ti, f);
                if(c_cmp(c_mul(rest, c_pow(c_fn(F_COS, u), c_int(2))), tj) == 0) {
                    cx v[n];
                    int o = 0;
                    for(int m = 0; m < n; m++) if(m != i && m != j) v[o++] = c_arg(a, m);
                    v[o++] = rest;
                    return pythagoras(c_sum(v, o));
                }
            }
        }
    return a;
}

cx cas_simplify(cx a)
{
    if(c_type(a) == C_REL) return c_rel(c_kind(a), cas_simplify(c_arg(a, 0)), cas_simplify(c_arg(a, 1)));
    cx t = cas_together(a);
    if(cas_error) return 0;
    /* identities on the top and the bottom */
    if(c_type(t) == C_ADD) return pythagoras(t);
    if(c_type(t) == C_MUL) {
        int n = c_n(t);
        cx v[n];
        for(int i = 0; i < n; i++) {
            cx f = c_arg(t, i);
            if(c_type(f) == C_ADD) f = pythagoras(f);
            else if(c_type(f) == C_POW && c_type(c_arg(f, 0)) == C_ADD) f = c_pow(pythagoras(c_arg(f, 0)), c_arg(f, 1));
            v[i] = f;
        }
        return c_prod(v, n);
    }
    return t;
}

//--- Factorising over the rationals ---------------------------------------------------------------

/* Value of the whole-number polynomial c at p/q, times q^deg; false on overflow */
static bool eval_frac(int64_t const *c, int deg, int64_t p, int64_t q, int64_t *out)
{
    int64_t acc = 0, qp = 1;
    for(int i = deg; i >= 0; i--) {
        /* acc = acc * p + c[i] * q^(deg - i) */
        int64_t t;
        if(__builtin_mul_overflow(acc, p, &acc) || __builtin_mul_overflow(c[i], qp, &t) || __builtin_add_overflow(acc, t, &acc)) return false;
        if(i && __builtin_mul_overflow(qp, q, &qp)) return false;
    }
    *out = acc;
    return true;
}

static int divisors(int64_t n, int64_t *d, int max)
{
    int k = 0;
    if(n < 0) n = -n;
    for(int64_t i = 1; i * i <= n && k < max - 1 && i < 200000; i++)
        if(n % i == 0) { d[k++] = i; if(i != n / i) d[k++] = n / i; }
    return k;
}

/* Divide the whole-number polynomial by (q x - p) in place (exact) */
static void deflate(int64_t *c, int *deg, int64_t p, int64_t q)
{
    /* c(x) = (q x - p) * b(x): b[deg-1] = c[deg]/q, b[i-1] = (c[i] + p b[i]) / q */
    int64_t b[PD + 1];
    int n = *deg;
    b[n - 1] = c[n] / q;
    for(int i = n - 1; i >= 1; i--) b[i - 1] = (c[i] + p * b[i]) / q;
    memcpy(c, b, n * sizeof *c);
    *deg = n - 1;
}

/* Does the whole-number quadratic (a, b, c) divide the polynomial? If so divide. */
static bool try_quadratic(int64_t *c, int *deg, int64_t qa, int64_t qb, int64_t qc)
{
    int64_t r[PD + 1], quo[PD + 1];
    int n = *deg;
    memcpy(r, c, (n + 1) * sizeof *r);
    for(int k = n - 2; k >= 0; k--) {
        if(r[k + 2] % qa) return false;
        int64_t f = r[k + 2] / qa, t1, t2;
        quo[k] = f;
        if(__builtin_mul_overflow(f, qb, &t1) || __builtin_mul_overflow(f, qc, &t2)) return false;
        r[k + 2] = 0; r[k + 1] -= t1; r[k] -= t2;
    }
    if(r[1] || r[0]) return false;
    memcpy(c, quo, (n - 1) * sizeof *c);
    *deg = n - 2;
    return true;
}

static cx int_poly(int64_t const *c, int deg, int s)
{
    cx v[PD + 1];
    for(int i = 0; i <= deg; i++) v[i] = c_int(c[i]);
    return poly_build(v, deg, s);
}

/* Factors of a polynomial in s with number coefficients: fac[i]^mult[i],
   and the number in front. Returns the count, or -1 if a is not such a
   polynomial. Linear factors are found by the rational root test, then
   quadratic ones by a bounded search; what is left stays whole. */
int cas_factor_list(cx a, int s, cx *content, cx *fac, int *mult, int max)
{
    cx cf[PD + 1];
    int deg = cas_poly(a, s, cf, PD), nf = 0;
    if(deg < 0 || !all_numbers(cf, deg)) return -1;
    *content = poly_primitive(cf, deg);
    if(!*content) return -1;
    int64_t c[PD + 1], q;
    for(int i = 0; i <= deg; i++) c_rational(cf[i], &c[i], &q);
    /* x^k */
    int k = 0;
    while(k < deg && c[k] == 0) k++;
    if(k) {
        memmove(c, c + k, (deg - k + 1) * sizeof *c);
        deg -= k;
        fac[nf] = c_sym(s); mult[nf++] = k;
    }
    /* rational roots p/q: p | c[0], q | c[deg] */
    int64_t dp[160], dq[160];
    bool found = true;
    while(deg >= 1 && found && nf < max) {
        found = false;
        int np = divisors(c[0], dp, 160), nq = divisors(c[deg], dq, 160);
        for(int i = 0; i < np && !found; i++)
            for(int j = 0; j < nq && !found; j++)
                for(int sg = 1; sg >= -1 && !found; sg -= 2) {
                    int64_t p = sg * dp[i], qq = dq[j], v, a1 = dp[i], b1 = qq;
                    while(b1) { int64_t t = a1 % b1; a1 = b1; b1 = t; }
                    if(a1 != 1) continue;
                    if(!eval_frac(c, deg, p, qq, &v) || v != 0) continue;
                    int m = 0;
                    do { deflate(c, &deg, p, qq); m++; } while(deg >= 1 && eval_frac(c, deg, p, qq, &v) && v == 0);
                    int64_t lin[2] = { -p, qq };
                    fac[nf] = int_poly(lin, 1, s); mult[nf++] = m;
                    found = true;
                }
    }
    /* quadratic factors a x^2 + b x + c of what is left (degree 4 or more) */
    found = true;
    while(deg >= 4 && found && nf < max) {
        found = false;
        int na = divisors(c[deg], dp, 40), nc = divisors(c[0], dq, 40);
        int64_t bound = 0;
        for(int i = 0; i <= deg; i++) bound += c[i] < 0 ? -c[i] : c[i];
        if(bound > 400) bound = 400;
        for(int i = 0; i < na && !found; i++)
            for(int j = 0; j < nc && !found; j++)
                for(int sg = 1; sg >= -1 && !found; sg -= 2)
                    for(int64_t b = -bound; b <= bound && !found; b++) {
                        int64_t quad[3] = { sg * dq[j], b, dp[i] };
                        int m = 0;
                        while(deg >= 2 && try_quadratic(c, &deg, quad[2], quad[1], quad[0])) m++;
                        if(m) { fac[nf] = int_poly(quad, 2, s); mult[nf++] = m; found = true; }
                    }
    }
    if(deg >= 1 && nf < max) {
        if(c[deg] < 0) { for(int i = 0; i <= deg; i++) c[i] = -c[i]; *content = c_neg(*content); }
        fac[nf] = int_poly(c, deg, s); mult[nf++] = 1;
    }
    else if(deg == 0 && c[0] != 1) *content = c_mul(*content, c_int(c[0]));
    return nf;
}

/* The factorised form, built without re-simplifying (so it stays factorised) */
static cx factored(cx content, cx const *fac, int const *mult, int nf)
{
    cx v[nf + 1];
    int o = 0;
    if(!c_is(content, 1)) v[o++] = content;
    for(int i = 0; i < nf; i++) v[o++] = (mult[i] == 1) ? fac[i] : c_raw(C_POW, (cx[]){ fac[i], c_int(mult[i]) }, 2);
    if(o == 0) return ONE;
    if(o == 1) return v[0];
    return c_raw(C_MUL, v, o);
}

cx cas_factor(cx a)
{
    cx n, d, cn, cd, fn[PD], fd[PD];
    int mn[PD], md[PD];
    numden(a, &n, &d);
    n = cas_expand(n); d = cas_expand(d);
    int s = cas_main_symbol(n);
    if(s < 0) s = cas_main_symbol(d);
    if(s < 0) return cas_together(a);
    int kn = cas_factor_list(n, s, &cn, fn, mn, PD);
    if(kn < 0) return cas_together(a);
    if(c_is(d, 1)) return factored(cn, fn, mn, kn);
    int kd = cas_factor_list(d, s, &cd, fd, md, PD);
    if(kd < 0) return cas_together(a);
    /* cancel equal factors, then top over bottom */
    for(int i = 0; i < kn; i++)
        for(int j = 0; j < kd; j++)
            if(mn[i] && md[j] && c_cmp(fn[i], fd[j]) == 0) {
                int m = mn[i] < md[j] ? mn[i] : md[j];
                mn[i] -= m; md[j] -= m;
            }
    cx v[2 * PD + 1];
    int o = 0;
    cx k = c_div(cn, cd);
    if(!c_is(k, 1)) v[o++] = k;
    for(int i = 0; i < kn; i++) if(mn[i]) v[o++] = (mn[i] == 1) ? fn[i] : c_raw(C_POW, (cx[]){ fn[i], c_int(mn[i]) }, 2);
    for(int j = 0; j < kd; j++) if(md[j]) v[o++] = c_raw(C_POW, (cx[]){ fd[j], c_int(-md[j]) }, 2);
    if(o == 0) return ONE;
    if(o == 1) return v[0];
    return c_raw(C_MUL, v, o);
}

//--- Solving -----------------------------------------------------------------------------------------

#define MAXSOL 24
static cx sols[MAXSOL];
static int nsols;
static bool approx_used;            /* some roots are decimals found numerically */
bool cas_solve_approx(void) { return approx_used; }

static void add_sol(cx v)
{
    for(int i = 0; i < nsols; i++) if(c_cmp(sols[i], v) == 0) return;
    if(nsols < MAXSOL) sols[nsols++] = v;
}

/* Real roots of a number polynomial by bisection on sign changes (those of
   odd multiplicity; the exact methods have taken the rational ones first) */
static void numeric_roots(double const *c, int deg)
{
    double B = 0;
    for(int i = 0; i < deg; i++) { double t = fabs(c[i] / c[deg]); if(t > B) B = t; }
    B += 1;
    int N = 4000;
    double prev_x = -B, prev = 0;
    for(int i = 0; i <= N; i++) {
        double x = -B + 2 * B * i / N, v = 0;
        for(int k = deg; k >= 0; k--) v = v * x + c[k];
        if(i && ((prev < 0 && v > 0) || (prev > 0 && v < 0))) {
            double lo = prev_x, hi = x, flo = prev;
            for(int it = 0; it < 80; it++) {
                double mid = (lo + hi) / 2, fm = 0;
                for(int k = deg; k >= 0; k--) fm = fm * mid + c[k];
                if((flo < 0) == (fm < 0)) { lo = mid; flo = fm; } else hi = mid;
            }
            add_sol(c_flt((lo + hi) / 2));
            approx_used = true;
        }
        else if(v == 0) { add_sol(c_flt(x)); approx_used = true; }
        prev_x = x; prev = v;
    }
}

static void solve_poly(cx const *c, int deg, int s);

/* Roots of a x^2 + b x + c (exact; complex ones come out with i) */
static void solve_quadratic(cx a, cx b, cx c)
{
    cx disc = cas_expand(c_sub(c_pow(b, c_int(2)), c_mul(c_int(4), c_mul(a, c))));
    cx two_a = c_mul(c_int(2), a);
    if(c_is(disc, 0)) { add_sol(cas_together(c_div(c_neg(b), two_a))); return; }
    cx root = c_sqrt(disc);
    /* with letters: one fraction, (-b+sqrt(...))/(2a); numbers: 1+sqrt(2) */
    bool letters = cas_main_symbol(a) >= 0 || cas_main_symbol(b) >= 0 || cas_main_symbol(c) >= 0;
    cx r1 = c_div(c_add(c_neg(b), root), two_a), r2 = c_div(c_sub(c_neg(b), root), two_a);
    add_sol(letters ? r1 : cas_expand(r1));
    add_sol(letters ? r2 : cas_expand(r2));
}

static void solve_poly(cx const *c, int deg, int s)
{
    if(deg == 0) return;
    if(deg == 1) { add_sol(cas_together(c_div(c_neg(c[0]), c[1]))); return; }
    if(deg == 2) { solve_quadratic(c[2], c[1], c[0]); return; }
    if(!all_numbers(c, deg)) { cas_error = cas_error ? cas_error : CAS_MATH; return; }
    cx content, fac[PD];
    int mult[PD];
    int nf = cas_factor_list(poly_build(c, deg, s), s, &content, fac, mult, PD);
    for(int i = 0; i < nf; i++) {
        cx fc[PD + 1];
        int d = cas_poly(fac[i], s, fc, PD);
        if(d <= 2) solve_poly(fc, d, s);
        else {
            double dc[PD + 1];
            for(int k = 0; k <= d; k++) dc[k] = c_float(fc[k]);
            numeric_roots(dc, d);
        }
    }
}

/* Replace every subtree equal to `from` by `to` */
static cx replace(cx a, cx from, cx to)
{
    if(c_cmp(a, from) == 0) return to;
    int n = c_n(a);
    if(n == 0) return a;
    cx v[n];
    bool same = true;
    for(int i = 0; i < n; i++) { v[i] = replace(c_arg(a, i), from, to); if(v[i] != c_arg(a, i)) same = false; }
    if(same) return a;
    switch(c_type(a)) {
    case C_ADD: return c_sum(v, n);
    case C_MUL: return c_prod(v, n);
    case C_POW: return c_pow(v[0], v[1]);
    case C_FN: return c_fn(c_kind(a), v[0]);
    case C_REL: return c_rel(c_kind(a), v[0], v[1]);
    default: return c_list(v, n);
    }
}

/* The first part of a that has s inside something other than a whole power:
   a function of s, a number to a power with s, or a root of something with s */
static cx find_kernel(cx a, int s)
{
    int64_t k;
    if(c_free_of(a, s)) return 0;
    switch(c_type(a)) {
    case C_FN: return a;
    case C_POW:
        if(c_integer(c_arg(a, 1), &k)) return find_kernel(c_arg(a, 0), s);
        return a;
    case C_ADD: case C_MUL:
        for(int i = 0; i < c_n(a); i++) {
            cx kn = find_kernel(c_arg(a, i), s);
            if(kn) return kn;
        }
    }
    return 0;
}

static void solve_expr(cx f, int s, int depth);

/* kernel = value: undo the kernel, then solve what is inside it */
static void invert(cx kernel, cx value, int s, int depth)
{
    cx inside, target = 0;
    double v = cas_eval(value, NULL);
    if(c_type(kernel) == C_FN) {
        inside = c_arg(kernel, 0);
        switch(c_kind(kernel)) {
        case F_SIN: if(v == v && fabs(v) > 1) return; target = c_fn(F_ASIN, value); break;
        case F_COS: if(v == v && fabs(v) > 1) return; target = c_fn(F_ACOS, value); break;
        case F_TAN: target = c_fn(F_ATAN, value); break;
        case F_LN: target = c_pow(c_sym(S_E), value); break;
        case F_ASIN: target = c_fn(F_SIN, value); break;
        case F_ACOS: target = c_fn(F_COS, value); break;
        case F_ATAN: target = c_fn(F_TAN, value); break;
        case F_SINH: target = c_fn(F_ASINH, value); break;
        case F_COSH: if(v == v && v < 1) return; target = c_fn(F_ACOSH, value); solve_expr(c_add(inside, target), s, depth + 1); break;
        case F_TANH: if(v == v && fabs(v) >= 1) return; target = c_fn(F_ATANH, value); break;
        case F_ABS:
            if(v == v && v < 0) return;
            solve_expr(c_add(inside, value), s, depth + 1);
            target = value;
            break;
        default: return;
        }
    }
    else {
        cx b = c_arg(kernel, 0), e = c_arg(kernel, 1);
        if(c_free_of(b, s)) {
            /* b^e = value: e = ln(value)/ln(b) */
            if(v == v && v <= 0) return;
            inside = e;
            target = c_div(c_fn(F_LN, value), c_fn(F_LN, b));
        }
        else if(c_free_of(e, s)) {
            /* b^(p/q) = value: b = value^(q/p); an even root cannot be negative */
            int64_t p, q;
            if(c_rational(e, &p, &q) && q % 2 == 0 && v == v && v < 0) return;
            inside = b;
            target = c_pow(value, c_pow(e, c_int(-1)));
        }
        else return;
    }
    solve_expr(c_sub(inside, target), s, depth + 1);
}

/* Rewrite base^(k rest) as u^k everywhere (k a number) */
static cx rewrite_exp(cx a, cx base, cx rest, cx u)
{
    int n = c_n(a);
    if(n == 0) return a;
    if(c_type(a) == C_POW && c_cmp(c_arg(a, 0), base) == 0) {
        cx e = c_arg(a, 1), k = c_int(1), r = e;
        int64_t p, q;
        if(c_type(e) == C_MUL && c_rational(c_arg(e, 0), &p, &q)) { k = c_arg(e, 0); r = c_div(e, k); }
        if(c_cmp(r, rest) == 0) return c_pow(u, k);
    }
    cx v[n];
    for(int i = 0; i < n; i++) v[i] = rewrite_exp(c_arg(a, i), base, rest, u);
    switch(c_type(a)) {
    case C_ADD: return c_sum(v, n);
    case C_MUL: return c_prod(v, n);
    case C_POW: return c_pow(v[0], v[1]);
    case C_FN: return c_fn(c_kind(a), v[0]);
    case C_REL: return c_rel(c_kind(a), v[0], v[1]);
    default: return c_list(v, n);
    }
}

/* All exponentials of one base as powers of one of them: e^(2x), e^x ->
   u^2, u with u = e^x. Returns the unit (u's meaning), or 0. */
static cx exp_unit(cx f, int s, cx *rewritten)
{
    cx k = find_kernel(f, s);
    int64_t p, q;
    if(!k || c_type(k) != C_POW || !c_free_of(c_arg(k, 0), s)) return 0;
    cx base = c_arg(k, 0), e = c_arg(k, 1), rest = e;
    if(c_type(e) == C_MUL && c_rational(c_arg(e, 0), &p, &q)) rest = c_div(e, c_arg(e, 0));
    *rewritten = rewrite_exp(f, base, rest, c_sym(S_K3));
    return c_pow(base, rest);
}

static void solve_expr(cx f, int s, int depth)
{
    cx n, d, c[PD + 1];
    if(depth > 6 || cas_error) return;
    numden(f, &n, &d);
    n = cas_expand(n);
    if(c_free_of(n, s)) return;
    int deg = cas_poly(n, s, c, PD);
    int before = nsols;
    if(deg >= 0) solve_poly(c, deg, s);
    else {
        cx k = find_kernel(n, s), u = c_sym(S_K3), g = 0, unit;
        if(!k) { cas_error = CAS_MATH; return; }
        g = replace(n, k, u);
        if(!c_free_of(g, s)) {
            /* exponentials with different multiples: e^(2x) - 3e^x + 2 */
            cx rw;
            unit = exp_unit(n, s, &rw);
            if(unit) {
                cx gd;
                numden(rw, &g, &gd);
                g = cas_expand(g);
                k = unit;
            }
            if(!unit || !c_free_of(g, s)) { cas_error = CAS_MATH; return; }
        }
        /* solve for the kernel's value, then undo the kernel for each */
        cx save[MAXSOL];
        int ns = nsols;
        memcpy(save, sols, sizeof save);
        nsols = 0;
        solve_expr(g, S_K3, depth + 1);
        cx vals[MAXSOL];
        int nv = nsols;
        memcpy(vals, sols, sizeof vals);
        memcpy(sols, save, sizeof save);
        nsols = ns;
        for(int i = 0; i < nv && !cas_error; i++) invert(k, vals[i], s, depth);
    }
    /* drop values that make the bottom zero or do not satisfy the equation */
    double sv[S_COUNT];
    for(int i = before; i < nsols; ) {
        bool keep = true;
        if(cas_main_symbol(sols[i]) < 0 || c_has_float(sols[i])) {
            double x = cas_eval(sols[i], NULL);
            if(x == x) {
                for(int k = 0; k < S_COUNT; k++) sv[k] = NAN;
                sv[s] = x;
                double vd = cas_eval(d, sv), vf = cas_eval(f, sv);
                if(vd == vd && fabs(vd) < 1e-12) keep = false;
                if(vf == vf && fabs(vf) > 1e-6 * (1 + fabs(x))) keep = false;
            }
        }
        if(keep) i++;
        else { memmove(sols + i, sols + i + 1, (nsols - i - 1) * sizeof *sols); nsols--; }
    }
}

/* Solve eq (lhs = rhs, or an expression = 0) for s: a list of the values */
cx cas_solve(cx eq, int s)
{
    cx f = eq;
    if(c_type(eq) == C_REL) {
        if(c_kind(eq) != R_EQ) return 0;
        f = c_sub(c_arg(eq, 0), c_arg(eq, 1));
    }
    nsols = 0;
    approx_used = false;
    solve_expr(f, s, 0);
    if(cas_error) return 0;
    /* in increasing order when they are numbers */
    for(int i = 1; i < nsols; i++) {
        cx v = sols[i];
        double x = cas_eval(v, NULL);
        int j = i;
        while(j > 0 && cas_eval(sols[j - 1], NULL) > x) { sols[j] = sols[j - 1]; j--; }
        sols[j] = v;
    }
    return c_list(sols, nsols);
}
