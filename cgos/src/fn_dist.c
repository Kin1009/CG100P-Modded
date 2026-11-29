/* CG100+: the Distribution commands (Catalog > Distribution, and P( Q( R( t().
   The maths is distmath.h's; this file is the command layer: argument lists,
   ranges, result variables and the discrete-inverse warning.

   ASCII names are Casio's, except the ones that would collide with typed
   letters: "@P(", "@Q(", "@R(", "@t(" (a typed P( is the variable P times a
   bracket). The result variables are "@p()", "@xInv()" ... (fn_dist.h). */
#include "eval.h"
#include "fn_dist.h"
#include "distmath.h"

#include <stddef.h>

double dist_vars[DV_COUNT];
dist_warn_t dist_warn;

/* Why a command failed: ev_reason points at one of these, which is how
   dist_error_name() tells the OS's own error from a plain Math ERROR */
static char const out_of_domain[] = "A value is outside this distribution's range";

char const *dist_error_name(char const *reason)
{
    return reason == out_of_domain ? "Out of Domain" : NULL;
}

/* 1-variable statistics (the mean and the population standard deviation) for
   t(; the statistics package defines the real one */
__attribute__((weak)) bool stat_one_var(double *mean, double *sd)
{
    (void)mean; (void)sd;
    return false;
}

static value_t domain(void) { return ev_fail(EV_MATH, out_of_domain); }

enum { C_PD, C_CD, C_INV };

typedef struct { char name[15]; uint8_t dist, kind, np, min, max; } cmd_t;

/* np: the distribution's parameters, the last values of the list */
static cmd_t const cmds[] = {
    { "NormPD(",        D_NORMAL,    C_PD,  2, 1, 3 },
    { "NormCD(",        D_NORMAL,    C_CD,  2, 2, 4 },
    { "InvNormCD(",     D_NORMAL,    C_INV, 2, 1, 4 },
    { "tPD(",           D_STUDENT,   C_PD,  1, 2, 2 },
    { "tCD(",           D_STUDENT,   C_CD,  1, 3, 3 },
    { "InvTCD(",        D_STUDENT,   C_INV, 1, 2, 2 },
    { "ChiPD(",         D_CHI2,      C_PD,  1, 2, 2 },
    { "ChiCD(",         D_CHI2,      C_CD,  1, 3, 3 },
    { "InvChiCD(",      D_CHI2,      C_INV, 1, 2, 2 },
    { "FPD(",           D_F,         C_PD,  2, 3, 3 },
    { "FCD(",           D_F,         C_CD,  2, 4, 4 },
    { "InvFCD(",        D_F,         C_INV, 2, 3, 3 },
    { "BinomialPD(",    D_BINOMIAL,  C_PD,  2, 3, 3 },
    { "BinomialCD(",    D_BINOMIAL,  C_CD,  2, 3, 4 },
    { "InvBinomialCD(", D_BINOMIAL,  C_INV, 2, 3, 3 },
    { "PoissonPD(",     D_POISSON,   C_PD,  1, 2, 2 },
    { "PoissonCD(",     D_POISSON,   C_CD,  1, 2, 3 },
    { "InvPoissonCD(",  D_POISSON,   C_INV, 1, 2, 2 },
    { "GeoPD(",         D_GEOMETRIC, C_PD,  1, 2, 2 },
    { "GeoCD(",         D_GEOMETRIC, C_CD,  1, 2, 3 },
    { "InvGeoCD(",      D_GEOMETRIC, C_INV, 1, 2, 2 },
    { "HypergeoPD(",    D_HYPER,     C_PD,  3, 4, 4 },
    { "HypergeoCD(",    D_HYPER,     C_CD,  3, 4, 5 },
    { "InvHypergeoCD(", D_HYPER,     C_INV, 3, 4, 4 },
};
#define NCMD ((int)(sizeof cmds / sizeof *cmds))

/* The OS's limits (manual, Distribution App: Precision and Input Ranges) on
   top of what the maths needs */
static bool in_range(dist_t const *D)
{
    if(!dm_valid(D)) return false;
    double a = D->a, b = D->b, c = D->c;
    switch(D->d) {
    case D_BINOMIAL:  return a < 100000;
    case D_POISSON:   return a < 1000;
    case D_HYPER:     return a < 201 && b < 100000 && c < 100000;
    case D_NORMAL:    return fabs(a) < 1e10 && b < 1e10;
    default:          return true;
    }
}

/* The unit of the last significant digit of p (15 digits are kept): the
   second probability of a discrete inverse is p less this */
static double last_unit(double p)
{
    double unit = pow(10, floor(log10(p)) - 14);
    long long m = (long long)(p / unit + 0.5);
    while(m && m % 10 == 0) { m /= 10; unit *= 10; }
    return unit;
}

static void discrete_inverse_check(dist_t const *D, double p, double x)
{
    if(p <= 0) return;
    double unit = last_unit(p), p2 = p - unit, x2;
    if(p2 < 0) p2 = 0;
    if(!dm_inverse(D, TAIL_LE, p2, &x2)) return;
    dist_vars[DV_XINV2] = x2;
    if(x2 == x) return;
    dist_warn.pending = true;
    dist_warn.area = p;
    dist_warn.unit = unit;
    dist_warn.x = x;
    dist_warn.x2 = x2;
}

static value_t store(int var, double r)
{
    if(fabs(r) < 1e-99) r = 0;                 /* below the calculator's range */
    dist_vars[var] = r;
    return ev_real(r);
}

/* InvNormCD(p), (p,mu,sigma), (tail,p), (tail,p,mu,sigma); tail -1 Left,
   0 Centre, 1 Right (the letters are registered as names of their own) */
static value_t inv_normal(int tail, double const *v, int n)
{
    if(n != 1 && n != 3) return ev_fail(EV_SYNTAX, "Wrong number of values for this function");
    dist_t D = { D_NORMAL, n == 3 ? v[1] : 0, n == 3 ? v[2] : 1, 0 };
    if(!in_range(&D)) return domain();
    double p = v[0], x, x2;
    if(tail == 0) {
        /* Centre: p is the middle area; Lower is the answer */
        if(!dm_inverse(&D, TAIL_LE, (1 - p) / 2, &x) || !dm_inverse(&D, TAIL_GE, (1 - p) / 2, &x2))
            return domain();
        dist_vars[DV_X2INVN] = x2;
    }
    else if(!dm_inverse(&D, tail < 0 ? TAIL_LE : TAIL_GE, p, &x)) return domain();
    return store(DV_X1INVN, x);
}

static value_t run(int id, value_t const *a, int n)
{
    cmd_t const *c = &cmds[id];
    double v[8] = { 0 };
    for(int i = 0; i < n; i++) {
        if(a[i].kind) return ev_fail(EV_MATH, "Lists are not supported here yet");
        if(a[i].im) return ev_fail(EV_NONREAL, NULL);
        v[i] = a[i].d;
    }

    int np = c->np;
    if(c->dist == D_NORMAL) {
        if(c->kind == C_INV) {
            if(n == 1 || n == 3) return inv_normal(-1, v, n);
            if(v[0] != -1 && v[0] != 0 && v[0] != 1) return domain();
            return inv_normal((int)v[0], v + 1, n - 1);
        }
        if(n < 3) np = 0;                       /* mu and sigma omitted */
    }

    /* the values before the parameters: x, or [Lower,] Upper, or p */
    int lead = n - np;
    dist_t D = { c->dist, 0, 1, 0 };
    if(np) { D.a = v[lead]; if(np > 1) D.b = v[lead + 1]; if(np > 2) D.c = v[lead + 2]; }
    double lower = 0, x = v[0];

    if(c->kind == C_CD) {
        bool omitted = lead == 1 && dm_discrete(D.d) && D.d != D_NORMAL;
        if(lead != 2 && !omitted)
            return ev_fail(EV_SYNTAX, "Wrong number of values for this function");
        if(!omitted) lower = v[0], x = v[1];
    }
    else if(lead != 1) return ev_fail(EV_SYNTAX, "Wrong number of values for this function");

    if(!in_range(&D)) return domain();

    if(c->kind == C_PD) {
        if(!(fabs(x) < 1e100)) return domain();
        return store(DV_P, dm_pdf(&D, x));
    }
    if(c->kind == C_CD) {
        double r = dm_prob(&D, TAIL_RANGE, lower, x);
        if(D.d == D_NORMAL) {
            dist_vars[DV_ZLOW] = (lower - D.a) / D.b;
            dist_vars[DV_ZUP] = (x - D.a) / D.b;
        }
        if(D.d == D_STUDENT) dist_vars[DV_TLOW] = lower, dist_vars[DV_TUP] = x;
        return store(DV_P, r);
    }

    /* inverses: a continuous one answers with the Lower end of the upper
       tail (InvTCD(0.25,1) = 1), a discrete one with the smallest x */
    double r;
    bool disc = dm_discrete(D.d);
    if(!(x >= 0 && x <= 1) || !dm_inverse(&D, disc ? TAIL_LE : TAIL_GE, x, &r)) return domain();
    if(!disc) return store(DV_XINV, r);
    dist_vars[DV_XINV] = r;
    discrete_inverse_check(&D, x, r);
    return ev_frac((long long)r, 1);
}

/* The extension API passes no id: one small entry per command */
#define E(i) static value_t cmd##i(value_t const *a, int n) { return run(i, a, n); }
E(0) E(1) E(2) E(3) E(4) E(5) E(6) E(7) E(8) E(9) E(10) E(11)
E(12) E(13) E(14) E(15) E(16) E(17) E(18) E(19) E(20) E(21) E(22) E(23)
static ev_fn_t const entry[] = {
    cmd0, cmd1, cmd2, cmd3, cmd4, cmd5, cmd6, cmd7, cmd8, cmd9, cmd10, cmd11,
    cmd12, cmd13, cmd14, cmd15, cmd16, cmd17, cmd18, cmd19, cmd20, cmd21, cmd22, cmd23,
};
_Static_assert(sizeof entry / sizeof *entry == NCMD, "one entry per command");

/* InvNormCD("L",p[,mu,sigma]): the evaluator has no strings, so each letter
   is part of a registered name */
static value_t inv_tail(int tail, value_t const *a, int n)
{
    double v[3] = { 0 };
    for(int i = 0; i < n; i++) v[i] = a[i].d;
    return inv_normal(tail, v, n);
}
static value_t inv_left(value_t const *a, int n)   { return inv_tail(-1, a, n); }
static value_t inv_centre(value_t const *a, int n) { return inv_tail(0, a, n); }
static value_t inv_right(value_t const *a, int n)  { return inv_tail(1, a, n); }

/* Standard normal: P(t) below t, Q(t) between 0 and t, R(t) above t */
static value_t std_normal(int which, double t)
{
    double lo, hi;
    dm_norm_pq(t, &lo, &hi);
    if(which == 1) {
        double p, q;
        dm_gamma_pq(0.5, t * t / 2, &p, &q);
        return ev_real(p / 2);
    }
    return ev_real(which ? hi : lo);
}
static value_t std_p(value_t const *a, int n) { (void)n; return std_normal(0, a[0].d); }
static value_t std_q(value_t const *a, int n) { (void)n; return std_normal(1, a[0].d); }
static value_t std_r(value_t const *a, int n) { (void)n; return std_normal(2, a[0].d); }

static value_t std_t(value_t const *a, int n)
{
    (void)n;
    double mean, sd;
    if(!stat_one_var(&mean, &sd) || !(sd > 0))
        return ev_fail(EV_MATH, "t( needs 1-variable statistics first");
    return ev_real((a[0].d - mean) / sd);
}

static value_t var_value(int i) { return ev_real(dist_vars[i]); }
#define V(i) static value_t var##i(value_t const *a, int n) { (void)a; (void)n; return var_value(i); }
V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8)
static struct { char name[11]; ev_fn_t fn; } const vars[] = {
    { "@p(", var0 }, { "@xInv(", var1 }, { "@x1InvN(", var2 }, { "@x2InvN(", var3 },
    { "@zLow(", var4 }, { "@zUp(", var5 }, { "@tLow(", var6 }, { "@tUp(", var7 },
    { "@*xInv(", var8 },
};

void evx_dist(void)
{
    for(int i = 0; i < NCMD; i++) ev_register(cmds[i].name, cmds[i].min, cmds[i].max, entry[i]);
    ev_register("InvNormCD(\"L\",", 1, 3, inv_left);
    ev_register("InvNormCD(\"C\",", 1, 3, inv_centre);
    ev_register("InvNormCD(\"R\",", 1, 3, inv_right);
    ev_register("@P(", 1, 1, std_p);
    ev_register("@Q(", 1, 1, std_q);
    ev_register("@R(", 1, 1, std_r);
    ev_register("@t(", 1, 1, std_t);
    for(unsigned i = 0; i < sizeof vars / sizeof *vars; i++) ev_register(vars[i].name, 0, 0, vars[i].fn);
}
