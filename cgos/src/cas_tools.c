/* CG100+ symbolic core, part 9: small A-level tools on top of the engines.
   compsq (ALG05), polydiv (ALG07), sumseries (CLC07), newton (NUM03),
   trap (NUM01), implicit and parametric dy/dx (CLC03, CLC04), verify (ALG10).
   Each logs its Working lines. */
#include "cas.h"
#include <math.h>
#include <stddef.h>

#define ZERO c_int(0)
#define ONE c_int(1)

/* a x^2 + b x + c  ->  a (x + p)^2 + q */
cx cas_compsq(cx f, int s)
{
    cx c[3];
    if(cas_poly(f, s, c, 2) != 2) return 0;
    cx a = c[2], p = cas_simplify(c_div(c[1], c_mul(c_int(2), a)));
    cx q = cas_simplify(c_sub(c[0], c_div(c_mul(c[1], c[1]), c_mul(c_int(4), a))));
    cx sq = c_powi(c_add(c_sym(s), p), 2);
    cx r = c_add(c_is(a, 1) ? sq : c_raw(C_MUL, (cx[]){ a, sq }, 2), q);
    cas_work("Turning point:", c_list((cx[]){ c_neg(p), q }, 2));
    cas_work("Discriminant:", cas_simplify(c_sub(c_mul(c[1], c[1]), c_mul(c_int(4), c_mul(a, c[0])))));
    return r;
}

#define PD 16
/* p / d: {quotient, remainder} */
cx cas_polydiv(cx p, cx d, int s)
{
    cx pc[PD + 1], dc[PD + 1], qc[PD + 1];
    int dp = cas_poly(p, s, pc, PD), dd = cas_poly(d, s, dc, PD);
    if(dp < 0 || dd < 1) return 0;
    cx q = ZERO, r;
    if(dp >= dd) {
        cx qt[PD + 1];
        int nq = 0;
        for(int k = dp - dd; k >= 0; k--) {
            qc[k] = cas_simplify(c_div(pc[k + dd], dc[dd]));
            for(int j = 0; j <= dd; j++) pc[k + j] = cas_simplify(c_sub(pc[k + j], c_mul(qc[k], dc[j])));
            if(!c_is(qc[k], 0)) qt[nq++] = c_mul(qc[k], c_powi(c_sym(s), k));
        }
        q = c_sum(qt, nq);
        dp = dd - 1;
    }
    cx rt[PD + 1];
    int nr = 0;
    for(int k = dp; k >= 0; k--) if(!c_is(pc[k], 0)) rt[nr++] = c_mul(pc[k], c_powi(c_sym(s), k));
    r = c_sum(rt, nr);
    cas_work("Quotient:", q);
    cas_work("Remainder:", r);
    if(c_is(r, 0)) cas_work("Remainder 0: it is a factor", 0);
    return c_list((cx[]){ q, r }, 2);
}

/* sum of k^j for k = 1..N, j = 0..4 */
static cx power_sum(int j, cx N)
{
    cx N1 = c_add(N, ONE);
    switch(j) {
    case 0: return N;
    case 1: return c_div(c_mul(N, N1), c_int(2));
    case 2: return c_div(c_mul(c_mul(N, N1), c_add(c_mul(c_int(2), N), ONE)), c_int(6));
    case 3: return c_div(c_mul(c_powi(N, 2), c_powi(N1, 2)), c_int(4));
    case 4: return c_div(c_mul(c_mul(c_mul(N, N1), c_add(c_mul(c_int(2), N), ONE)),
                               c_sub(c_add(c_mul(c_int(3), c_powi(N, 2)), c_mul(c_int(3), N)), ONE)), c_int(30));
    }
    return 0;
}

/* sum of f for s = lo .. hi (hi may be a letter): polynomials up to degree 4
   and geometric terms k c^(m s + q); the result factorised */
cx cas_sumseries(cx f, int s, cx lo, cx hi)
{
    cx g = cas_expand(f), terms[24], out[24];
    int n = c_type(g) == C_ADD ? c_n(g) : 1, no = 0;
    cx lo1 = c_sub(lo, ONE);
    bool geo = false;
    for(int i = 0; i < n && i < 24; i++) terms[i] = c_type(g) == C_ADD ? c_arg(g, i) : g;
    for(int i = 0; i < n && i < 24; i++) {
        cx t = terms[i], pc[5];
        int d = cas_poly(t, s, pc, 4);
        if(d >= 0) {
            for(int j = 0; j <= d; j++) {
                if(c_is(pc[j], 0)) continue;
                cx up = power_sum(j, hi), dn = c_is(lo, 1) ? ZERO : power_sum(j, lo1);
                out[no++] = c_mul(pc[j], c_sub(up, dn));
            }
            continue;
        }
        /* k * c^(m s + q) */
        cx k = ONE, u = t;
        if(c_type(t) == C_MUL) {
            cx kv[8]; int nk = 0; u = 0;
            for(int j = 0; j < c_n(t) && nk < 8; j++) { cx x = c_arg(t, j); if(c_free_of(x, s)) kv[nk++] = x; else if(!u) u = x; else return 0; }
            k = c_prod(kv, nk);
            if(!u) return 0;
        }
        cx e[2];
        if(c_type(u) != C_POW || !c_free_of(c_arg(u, 0), s) || cas_poly(c_arg(u, 1), s, e, 1) != 1) return 0;
        cx base = c_arg(u, 0), ratio = c_pow(base, e[1]);
        cx first = c_mul(k, c_pow(base, c_add(c_mul(e[1], lo), e[0])));
        cx count = c_add(c_sub(hi, lo), ONE);
        geo = true;
        cas_work("Geometric: first term", first);
        cas_work("ratio", ratio);
        if(c_type(hi) == C_SYM && c_kind(hi) == S_INF) {
            double rv = cas_eval(ratio, NULL);
            if(!(fabs(rv) < 1)) { cas_error = CAS_MATH; return 0; }
            out[no++] = c_div(first, c_sub(ONE, ratio));
        }
        else out[no++] = c_div(c_mul(first, c_sub(c_pow(ratio, count), ONE)), c_sub(ratio, ONE));
    }
    if(!no) return ZERO;
    cx r = c_sum(out, no);
    if(geo) return cas_simplify(r);
    cas_work("Standard results for the sums of r, r\xe5\xc2" ", r\xe5\xc3", 0);
    cx ex = cas_expand(r);
    cx fa = cas_factor(ex);
    return fa ? fa : ex;
}

/* Newton-Raphson from x0: the iterates (decimals) */
cx cas_newton(cx f, int s, cx x0, int n)
{
    cx d = cas_simplify(cas_diff(f, s)), it[24];
    double sv[S_COUNT], x = cas_eval(x0, NULL);
    for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
    if(!isfinite(x) || n < 1 || n > 20) return 0;
    cas_work("f'(x)=", d);
    cas_work("x(n+1) = x(n) - f(x(n))/f'(x(n))", 0);
    int k = 0;
    it[k++] = c_flt(x);
    for(int i = 0; i < n; i++) {
        sv[s] = x;
        double fv = cas_eval(f, sv), dv = cas_eval(d, sv);
        if(!isfinite(fv) || !isfinite(dv)) { cas_work("f or f' has no value here: it fails", 0); break; }
        if(dv == 0) { cas_work("f'(x)=0 here: it fails (a turning point)", 0); break; }
        double nx = x - fv / dv;
        it[k++] = c_flt(nx);
        if(fabs(nx - x) < 1e-12 * (1 + fabs(nx))) { x = nx; break; }
        if(fabs(nx) > 1e12) { cas_work("The iterates grow: it diverges", 0); break; }
        x = nx;
    }
    return c_list(it, k);
}

/* trapezium rule with n strips */
cx cas_trap(cx f, int s, cx a, cx b, int n)
{
    double sv[S_COUNT], av = cas_eval(a, NULL), bv = cas_eval(b, NULL);
    for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
    if(!isfinite(av) || !isfinite(bv) || n < 1 || n > 200) return 0;
    double h = (bv - av) / n, sum = 0;
    cx ys[9];
    for(int i = 0; i <= n; i++) {
        sv[s] = av + i * h;
        double y = cas_eval(f, sv);
        if(!isfinite(y)) { cas_error = CAS_MATH; return 0; }
        sum += (i == 0 || i == n) ? y : 2 * y;
        if(i < 9) ys[i] = c_flt(y);
    }
    cas_work("h=", cas_simplify(c_div(c_sub(b, a), c_int(n))));
    cas_work("Ordinates:", c_list(ys, n + 1 < 9 ? n + 1 : 9));
    cas_work("h/2 (first + last + 2(the rest))", 0);
    /* over or under: the sign of f'' on the interval */
    cx d2 = cas_diff(cas_diff(f, s), s);
    int pos = 0, neg = 0;
    for(int i = 0; i <= 40; i++) {
        sv[s] = av + (bv - av) * i / 40;
        double v = cas_eval(d2, sv);
        if(v > 1e-12) pos++; else if(v < -1e-12) neg++;
    }
    if(pos && !neg) cas_work("Curve convex (f''>0): an overestimate", 0);
    else if(neg && !pos) cas_work("Curve concave (f''<0): an underestimate", 0);
    return c_flt(sum * h / 2);
}

/* F(x, y) = 0: dy/dx = -Fx/Fy */
cx cas_implicit(cx F, int xs, int ys)
{
    if(c_type(F) == C_REL) F = c_sub(c_arg(F, 0), c_arg(F, 1));
    cx fx = cas_diff(F, xs), fy = cas_diff(F, ys);
    if(c_is(cas_simplify(fy), 0)) return 0;
    cas_work("Differentiate each term (y terms get dy/dx)", 0);
    cas_work("Treating y as fixed, d/dx:", fx);
    cas_work("Treating x as fixed, d/dy:", fy);
    cas_work("dy/dx = -(first)/(second)", 0);
    return cas_simplify(c_neg(c_div(fx, fy)));
}

/* x(t), y(t): dy/dx = (dy/dt)/(dx/dt) */
cx cas_paramdiff(cx x, cx y, int ts)
{
    cx dx = cas_diff(x, ts), dy = cas_diff(y, ts);
    if(c_is(cas_simplify(dx), 0)) return 0;
    cas_work("dx/dt=", dx);
    cas_work("dy/dt=", dy);
    return cas_simplify(c_div(dy, dx));
}

/* 1 identical (symbolically), 2 equal at every point tried, 0 not: *where = a value they differ at */
int cas_verify(cx l, cx r, int s, double *where)
{
    cx d = cas_simplify(cas_expand(c_sub(l, r)));
    if(c_is(d, 0)) return 1;
    static double const pts[] = { 0.37, 1.29, 2.71, -0.83, 0.61, 3.3, -1.7, 0.13, 4.4, -3.9 };
    double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = 0.3 + 0.17 * i;
    int good = 0;
    for(unsigned i = 0; i < sizeof pts / sizeof *pts; i++) {
        if(s >= 0) sv[s] = pts[i];
        double a = cas_eval(l, sv), b = cas_eval(r, sv);
        if(!isfinite(a) || !isfinite(b)) continue;
        if(fabs(a - b) > 1e-9 * (1 + fabs(a) + fabs(b))) { *where = pts[i]; return 0; }
        good++;
    }
    return good >= 3 ? 2 : 0;
}
