/* Host harness for the Formula Solver's engine (src/x_formula.c): textbook
   mechanics questions with closed-form answers, then random states with some
   fields hidden, which must come back.
     cd cgos && gcc -O1 -g -fsanitize=address,undefined -DXF_HOST -Isrc \
         tests/formtest.c src/x_formula.c src/cas.c -lm -o /tmp/formtest
   (tests/formtest.py does that and runs it.)   -v: every case */
#include "x_formula.h"
#include "cas.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define Q NAN                       /* unknown */
#define D2R (3.14159265358979323846 / 180)
#define g 9.8
#define SIND(x) sin((x) * D2R)
#define COSD(x) cos((x) * D2R)

static int passed, total, verbose;
static double sol[XF_SOLS][XF_MAXF];

static bool near_(double a, double b) { return fabs(a - b) <= 1e-8 * (1 + fabs(b)); }

static void show(int form, double const *v)
{
    for(int i = 0; i < xf_forms[form].nf; i++) printf(" %.12g", v[i]);
    printf("\n");
}

static bool has_set(int form, int n, double const *want)
{
    for(int k = 0; k < n; k++) {
        bool ok = true;
        for(int i = 0; i < xf_forms[form].nf; i++) if(!near_(sol[k][i], want[i])) ok = false;
        if(ok) return true;
    }
    return false;
}

/* exactly the nsets expected, in their order */
static void check(char const *what, int form, double const *known, int rc_want, int nsets,
                  double const want[][XF_MAXF])
{
    int n, rc = xf_solve(form, known, sol, &n);
    bool ok = rc == rc_want;
    if(ok && rc == XF_OK) {
        ok = n == nsets;
        for(int k = 0; ok && k < nsets; k++)
            for(int i = 0; i < xf_forms[form].nf; i++) if(!near_(sol[k][i], want[k][i])) ok = false;
    }
    total++;
    passed += ok;
    if(!ok || verbose) {
        printf("%s %s: rc %d (want %d), %d sets\n", ok ? "ok  " : "FAIL", what, rc, rc_want, n);
        if(rc == XF_OK) for(int k = 0; k < n; k++) show(form, sol[k]);
        if(!ok) for(int k = 0; k < nsets; k++) { printf(" want"); show(form, want[k]); }
    }
}

#define K(...) (double const[XF_MAXF]){ __VA_ARGS__ }
#define SETS(...) (double const[][XF_MAXF]){ __VA_ARGS__ }
#define ONE_(what, form, known, ...) check(what, form, known, XF_OK, 1, SETS({ __VA_ARGS__ }))
#define TWO_(what, form, known, a, b) check(what, form, known, XF_OK, 2, SETS(a, b))
#define ONE1(what, form, known, a) check(what, form, known, XF_OK, 1, SETS(a))
#define BAD(what, form, known, rc) check(what, form, known, rc, 0, NULL)
#define S(...) { __VA_ARGS__ }

enum { SUVAT, PROJ, UP, DOWN, MOM };

static void suvat(void)             /* s u v a t */
{
    double t = sqrt(40 / g);
    ONE_("dropped 20 m", SUVAT, K(20, 0, Q, g, Q), 20, 0, g * t, g, t);
    ONE_("car from rest", SUVAT, K(Q, 0, Q, 2.5, 8), 80, 0, 20, 2.5, 8);
    ONE_("braking", SUVAT, K(Q, 30, 0, -5, Q), 90, 30, 0, -5, 6);
    ONE_("find a, t", SUVAT, K(100, 10, 30, Q, Q), 100, 10, 30, 4, 5);
    ONE_("find u, a", SUVAT, K(60, Q, 20, Q, 4), 60, 10, 20, 2.5, 4);
    ONE_("find s, a", SUVAT, K(Q, 5, 17, Q, 6), 66, 5, 17, 2, 6);
    ONE_("find u, v", SUVAT, K(45, Q, Q, 2, 5), 45, 4, 14, 2, 5);
    ONE_("find s, u", SUVAT, K(Q, Q, 25, 3, 4), 76, 13, 25, 3, 4);
    ONE_("find v, a", SUVAT, K(50, 20, Q, Q, 5), 50, 20, 0, -4, 5);
    ONE_("find s, t", SUVAT, K(Q, 3, 15, 1.5, Q), 72, 3, 15, 1.5, 8);
    /* thrown up at 20, 15 m up: twice */
    double t1 = (20 - sqrt(400 - 2 * g * 15)) / g, t2 = (20 + sqrt(400 - 2 * g * 15)) / g;
    TWO_("up past 15 m", SUVAT, K(15, 20, Q, -g, Q),
         S(15, 20, 20 - g * t1, -g, t1), S(15, 20, 20 - g * t2, -g, t2));
    TWO_("back to the start", SUVAT, K(0, 19.6, Q, -9.8, Q),
         S(0, 19.6, 19.6, -9.8, 0), S(0, 19.6, -19.6, -9.8, 4));
    /* the very top: one t, found from a curve that only touches 0 */
    ONE_("top (touching)", SUVAT, K(400 / (2 * g), 20, Q, -g, Q), 400 / (2 * g), 20, 0, -g, 20 / g);
    ONE_("top, exact", SUVAT, K(20, 20, Q, -10, Q), 20, 20, 0, -10, 2);
    BAD("above the top", SUVAT, K(25, 20, Q, -10, Q), XF_NO_SOLUTION);
    TWO_("two close times", SUVAT, K(19.999999, 20, Q, -10, Q),
         S(19.999999, 20, sqrt(400 - 20 * 19.999999), -10, 2 - sqrt(400 - 20 * 19.999999) / 10),
         S(19.999999, 20, -sqrt(400 - 20 * 19.999999), -10, 2 + sqrt(400 - 20 * 19.999999) / 10));
    ONE_("down from a cliff", SUVAT, K(-30, 5, Q, -g, Q), -30, 5, -sqrt(25 + 2 * g * 30), -g,
         (5 + sqrt(25 + 2 * g * 30)) / g);
    ONE_("constant speed", SUVAT, K(100, 20, Q, 0, Q), 100, 20, 20, 0, 5);
    ONE_("huge time, tiny a", SUVAT, K(Q, 1.234567891e-7, 0, Q, 1e9), 1.234567891e-7 * 1e9 / 2, 1.234567891e-7, 0,
         -1.234567891e-16, 1e9);
    BAD("one value", SUVAT, K(10, Q, Q, Q, Q), XF_NOT_ENOUGH);
    BAD("two values", SUVAT, K(10, 2, Q, Q, Q), XF_NOT_ENOUGH);
    BAD("any time fits", SUVAT, K(0, 5, -5, Q, Q), XF_NOT_ENOUGH);
    BAD("negative time", SUVAT, K(Q, 1, Q, 1, -2), XF_RANGE);
    BAD("never gets there", SUVAT, K(10, 0, Q, -1, Q), XF_NO_SOLUTION);
    BAD("inconsistent", SUVAT, K(10, 0, 10, 1, 10), XF_NO_SOLUTION);
    BAD("all given", SUVAT, K(80, 0, 20, 2.5, 8), XF_NOTHING);
}

static void proj(void)              /* U angle h g t R H V */
{
#define PR(U, th, h, t) S(U, th, h, g, t, (U) * COSD(th) * (t), \
    (h) + pow((U) * SIND(th), 2) / (2 * g), sqrt((U) * (U) + 2 * g * (h)))
#define TF(U, th, h) (((U) * SIND(th) + sqrt(pow((U) * SIND(th), 2) + 2 * g * (h))) / g)
    ONE1("20 at 30", PROJ, K(20, 30, 0, g, Q, Q, Q, Q), PR(20, 30, 0, TF(20, 30, 0)));
    ONE1("25 at 60", PROJ, K(25, 60, 0, g, Q, Q, Q, Q), PR(25, 60, 0, TF(25, 60, 0)));
    ONE1("from a cliff", PROJ, K(15, 40, 50, g, Q, Q, Q, Q), PR(15, 40, 50, TF(15, 40, 50)));
    ONE1("horizontal", PROJ, K(12, 0, 20, g, Q, Q, Q, Q), PR(12, 0, 20, TF(12, 0, 20)));
    ONE_("straight up", PROJ, K(14, 90, 0, g, Q, Q, Q, Q), 14, 90, 0, g, 28 / g, 0, 10, 14);
    BAD("flat on the ground", PROJ, K(10, 0, 0, g, Q, Q, Q, Q), XF_NO_SOLUTION);
    /* any one of U, angle, R, t unknown, the others given */
    double t = TF(20, 35, 0), R = 20 * COSD(35) * t;
    ONE1("U unknown", PROJ, K(Q, 35, 0, g, t, R, Q, Q), PR(20, 35, 0, t));
    ONE1("angle unknown", PROJ, K(20, Q, 0, g, t, R, Q, Q), PR(20, 35, 0, t));
    ONE1("R unknown", PROJ, K(20, 35, 0, g, t, Q, Q, Q), PR(20, 35, 0, t));
    ONE1("t unknown", PROJ, K(20, 35, 0, g, Q, R, Q, Q), PR(20, 35, 0, t));
    /* every two of them */
    double t5 = TF(18, 50, 10), R5 = 18 * COSD(50) * t5;
    ONE1("U angle", PROJ, K(18, 50, 10, g, Q, Q, Q, Q), PR(18, 50, 10, t5));
    ONE1("U t", PROJ, K(18, Q, 10, g, t5, Q, Q, Q), PR(18, 50, 10, t5));
    ONE1("angle t", PROJ, K(Q, 50, 10, g, t5, Q, Q, Q), PR(18, 50, 10, t5));
    ONE1("angle R", PROJ, K(Q, 50, 10, g, Q, R5, Q, Q), PR(18, 50, 10, t5));
    ONE1("R t", PROJ, K(Q, Q, 10, g, t5, R5, Q, Q), PR(18, 50, 10, t5));
    /* U and R: a low and a high path */
    double a = asin(30 * g / 400) / D2R / 2;
    TWO_("U R: two angles", PROJ, K(20, Q, 0, g, Q, 30, Q, Q), PR(20, a, 0, TF(20, a, 0)),
         PR(20, 90 - a, 0, TF(20, 90 - a, 0)));
    ONE1("U R: longest throw", PROJ, K(20, Q, 0, g, Q, 400 / g, Q, Q), PR(20, 45, 0, TF(20, 45, 0)));
    BAD("U R: too far", PROJ, K(20, Q, 0, g, Q, 41, Q, Q), XF_NO_SOLUTION);
    ONE1("angle from H", PROJ, K(20, Q, 0, g, Q, Q, 5, Q),
         PR(20, asin(sqrt(10 * g) / 20) / D2R, 0, TF(20, asin(sqrt(10 * g) / 20) / D2R, 0)));
    ONE1("U from H", PROJ, K(Q, 30, 0, g, Q, Q, 5, Q),
         PR(sqrt(10 * g) / 0.5, 30, 0, TF(sqrt(10 * g) / 0.5, 30, 0)));
    ONE1("height from t", PROJ, K(10, 0, Q, g, 3, Q, Q, Q), PR(10, 0, 4.5 * g, 3.0));
    ONE_("g on the moon", PROJ, K(10, 45, 0, Q, Q, 61.7283950617284, Q, Q), 10, 45, 0, 1.62,
         2 * 10 * SIND(45) / 1.62, 61.7283950617284, 50 / (2 * 1.62), 10);
    ONE1("R H", PROJ, K(Q, Q, 10, g, Q, R5, 10 + pow(18 * SIND(50), 2) / (2 * g), Q), PR(18, 50, 10, t5));
    double a2 = atan(4 * 5 / 30.0) / D2R, U2 = sqrt(10 * g) / SIND(a2);
    ONE1("R H from the ground", PROJ, K(Q, Q, 0, g, Q, 30, 5, Q), PR(U2, a2, 0, TF(U2, a2, 0)));
    BAD("t H leave U open", PROJ, K(Q, Q, 0, g, 2, Q, 4.9, Q), XF_NOT_ENOUGH);
    BAD("angle only", PROJ, K(Q, 30, 0, g, Q, Q, Q, Q), XF_NOT_ENOUGH);
    /* landing 5 m above the launch: passed twice */
    double r5 = sqrt(pow(20 * SIND(60), 2) - 10 * g), ta = (20 * SIND(60) - r5) / g, tb = (20 * SIND(60) + r5) / g;
    TWO_("land higher up", PROJ, K(20, 60, -5, g, Q, Q, Q, Q), PR(20, 60, -5, ta), PR(20, 60, -5, tb));
    BAD("no time at all", PROJ, K(20, 60, 0, g, 0, Q, Q, Q), XF_RANGE);
    BAD("angle 120", PROJ, K(10, 120, 0, g, Q, Q, Q, Q), XF_RANGE);
}

/* angle m g mu P a R F; dir +1: moving up (friction down the slope) */
static void forces(int form, int dir)
{
#define FS(th, m, mu, a) S(th, m, g, mu, (m) * g * SIND(th) + dir * (mu) * (m) * g * COSD(th) + (m) * (a), \
    a, (m) * g * COSD(th), (mu) * (m) * g * COSD(th))
    static double const cases[6][4] = { { 30, 5, 0.2, 1 }, { 0, 10, 0.5, 2 }, { 25, 2.5, 0.3, 0 },
        { 45, 8, 0.1, -1.5 }, { 10, 0.4, 0.8, 0.25 }, { 60, 12, 0.35, 3 } };
    for(int c = 0; c < 6; c++) {
        double th = cases[c][0], m = cases[c][1], mu = cases[c][2], a = cases[c][3];
        double w[XF_MAXF] = FS(th, m, mu, a);
        char name[64];
        /* each of P, a, mu, m as the unknown, with R and F unknown too */
        static int const hide[4] = { 4, 5, 3, 1 };
        for(int h = 0; h < 4; h++) {
            double k[XF_MAXF];
            memcpy(k, w, sizeof k);
            k[6] = k[7] = Q;
            k[hide[h]] = Q;
            if(hide[h] == 1 && fabs(w[4]) < 1e-9) continue;
            snprintf(name, sizeof name, "%s %d hide %d", dir > 0 ? "up" : "down", c, hide[h]);
            check(name, form, k, XF_OK, 1, (double const (*)[XF_MAXF])w);
        }
    }
    double th[XF_MAXF] = FS(35, 3, 0.25, 0.5);
    double k[XF_MAXF];
    memcpy(k, th, sizeof k); k[0] = Q; k[4] = Q; k[7] = Q;     /* angle from R */
    check("angle from R", form, k, XF_OK, 1, (double const (*)[XF_MAXF])th);
    memcpy(k, th, sizeof k); k[3] = Q; k[5] = Q; k[4] = Q;
    BAD("not enough", form, k, XF_NOT_ENOUGH);
}

static void forces_extra(void)
{
    /* sliding down a rough slope with no push (a up the slope is negative) */
    double a = -(g * SIND(30) - 0.2 * g * COSD(30));
    ONE_("slides down", DOWN, K(30, 4, g, 0.2, 0, Q, Q, Q), 30, 4, g, 0.2, 0, a,
         4 * g * COSD(30), 0.8 * g * COSD(30));
    /* slowing on a rough floor */
    ONE_("stops on the flat", UP, K(0, 3, g, 0.4, 0, Q, Q, Q), 0, 3, g, 0.4, 0, -0.4 * g, 3 * g, 1.2 * g);
    ONE_("mu from F, R", UP, K(0, 2, g, Q, 10, Q, Q, 4.9), 0, 2, g, 0.25, 10, (10 - 4.9) / 2, 2 * g, 4.9);
    BAD("no mu fits", UP, K(0, 2, g, Q, 1, 5, Q, Q), XF_NO_SOLUTION);
    BAD("mass 0", UP, K(0, 0, g, 0.1, 1, Q, Q, Q), XF_RANGE);
}

static void moments(void)           /* L W p q W1 d1 W2 d2 R1 R2 */
{
#define R2_(L, W, p, q, A, a, B, b) (((W) * ((L) / 2.0 - (p)) + (A) * ((a) - (p)) + (B) * ((b) - (p))) / ((q) - (p)))
#define MS(L, W, p, q, A, a, B, b) S(L, W, p, q, A, a, B, b, \
    (W) + (A) + (B) - R2_(L, W, p, q, A, a, B, b), R2_(L, W, p, q, A, a, B, b))
    static double const c[7][8] = {
        { 6, 100, 1, 5, 50, 2, 0, 0 }, { 4, 200, 0, 4, 100, 1, 0, 0 }, { 5, 80, 1, 4, 40, 5, 0, 0 },
        { 8, 300, 2, 6, 150, 0, 90, 7 }, { 10, 0, 0, 10, 500, 3, 200, 8 }, { 3, 60, 0.5, 2, 20, 3, 10, 0 },
        { 12, 450, 3, 10, 120, 6, 75, 12 } };
    for(int i = 0; i < 7; i++) {
        double const *x = c[i];
        double w[XF_MAXF] = MS(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);
        double k[XF_MAXF];
        memcpy(k, w, sizeof k); k[8] = k[9] = Q;
        char name[32];
        snprintf(name, sizeof name, "beam %d", i);
        check(name, MOM, k, XF_OK, 1, (double const (*)[XF_MAXF])w);
    }
    /* about to tilt about q: R1 = 0, how far out can the load go? */
    ONE_("tipping distance", MOM, K(6, 100, 1, 4, 80, Q, 0, 0, 0, Q),
         6, 100, 1, 4, 80, 4 + 100 * 1.0 / 80, 0, 0, 0, 180);
    ONE_("tipping load", MOM, K(6, 100, 1, 4, Q, 6, 0, 0, 0, Q), 6, 100, 1, 4, 50, 6, 0, 0, 0, 150);
    ONE_("load from reactions", MOM, K(6, 100, 0, 6, Q, Q, 0, 0, 80, 60), 6, 100, 0, 6, 40, 1.5, 0, 0, 80, 60);
    ONE_("beam's weight", MOM, K(4, Q, 0, 4, 60, 1, 0, 0, Q, 65), 4, 100, 0, 4, 60, 1, 0, 0, 95, 65);
    ONE_("where the support is", MOM, K(6, 120, 0, Q, 60, 6, 0, 0, Q, 144), 6, 120, 0, 5, 60, 6, 0, 0, 36, 144);
    ONE_("beam and load", MOM, K(6, Q, 1, 5, Q, 2, 0, 0, 100, 50), 6, 50, 1, 5, 100, 2, 0, 0, 100, 50);
    ONE_("two loads", MOM, K(6, 100, 0, 6, Q, 1, Q, 5, 120, 100), 6, 100, 0, 6, 75, 1, 45, 5, 120, 100);
    BAD("two loads unknown", MOM, K(6, 100, 0, 6, Q, Q, 0, 0, Q, Q), XF_NOT_ENOUGH);
    BAD("reactions wrong", MOM, K(6, 100, 0, 6, 0, 0, 0, 0, 80, 60), XF_NO_SOLUTION);
}

//--- Random states ---------------------------------------------------------------------

static double rnd(double lo, double hi) { return lo + (hi - lo) * (rand() / (double)RAND_MAX); }

/* a true state of the form's physics */
static void truth(int form, double *w)
{
    if(form == SUVAT) {
        double u = rnd(-40, 40), a = rnd(-12, 12), t = rnd(0.05, 30);
        double v[XF_MAXF] = { u * t + a * t * t / 2, u, u + a * t, a, t };
        memcpy(w, v, sizeof v);
    }
    else if(form == PROJ) {
        double U = rnd(1, 80), th = rnd(1, 88), h = rand() & 1 ? 0 : rnd(0, 100), t = TF(U, th, h);
        double v[XF_MAXF] = PR(U, th, h, t);
        memcpy(w, v, sizeof v);
    }
    else if(form == UP || form == DOWN) {
        int dir = form == UP ? 1 : -1;
        double th = rnd(1, 85), m = rnd(0.1, 50), mu = rnd(0.01, 1.2), a = rnd(-8, 8);
        double v[XF_MAXF] = FS(th, m, mu, a);
        memcpy(w, v, sizeof v);
    }
    else {
        double L = rnd(2, 20), W = rnd(0, 500), p = rnd(0, L / 3), q = rnd(2 * L / 3, L);
        double A = rnd(1, 300), a = rnd(0, L), B = rnd(1, 300), b = rnd(0, L);
        double v[XF_MAXF] = MS(L, W, p, q, A, a, B, b);
        memcpy(w, v, sizeof v);
    }
}

/* Hide 1 .. maxhide fields. Whatever is solved must contain the true state
   (a full list of XF_SOLS sets may not), and every set must satisfy the
   form. Returns how many were solved */
static void random_states(int form, int count, int minhide, int maxhide, char const *name)
{
    int solved = 0, stalled = 0, wrong = 0;
    for(int c = 0; c < count; c++) {
        double w[XF_MAXF], k[XF_MAXF];
        truth(form, w);
        memcpy(k, w, sizeof k);
        int hide = minhide + rand() % (maxhide - minhide + 1);
        for(int h = 0; h < hide;) {
            int i = rand() % xf_forms[form].nf;
            if(isnan(k[i])) continue;
            k[i] = Q; h++;
        }
        int n, rc = xf_solve(form, k, sol, &n);
        if(rc == XF_NOT_ENOUGH) { stalled++; continue; }
        if(rc == XF_OK && (has_set(form, n, w) || n == XF_SOLS)) { solved++; continue; }
        if(wrong++ < 4) {
            printf("FAIL %s random: rc %d n %d\n known", name, rc, n); show(form, k);
            printf(" truth"); show(form, w);
            if(rc == XF_OK) for(int j = 0; j < n; j++) show(form, sol[j]);
        }
    }
    total++;
    passed += !wrong;
    printf("%-8s random: %d solved, %d not enough values, %d wrong of %d\n", name, solved, stalled, wrong, count);
}

static void normal(void)
{
    ONE_("normal x from p", XF_NORMAL1, K(Q, 0.95, Q, 100.0, 15.0), 124.67280440427207, 0.95, 1.6448536269514715, 100.0, 15.0);
    ONE_("normal p from x", XF_NORMAL1, K(120.0, Q, Q, 100.0, 15.0), 120.0, 0.9087887802741321, 1.3333333333333333, 100.0, 15.0);
    ONE_("normal mu", XF_NORMAL1, K(52.0, 0.3, Q, Q, 4.0), 52.0, 0.3, -0.5244005127080407, 54.097602050832165, 4.0);
    ONE_("normal sigma", XF_NORMAL1, K(30.0, 0.9, Q, 25.0, Q), 30.0, 0.9, 1.2815515655446008, 25.0, 3.901520730361894);
    ONE_("normal z typed", XF_NORMAL1, K(Q, Q, 1.5, 10.0, 2.0), 13.0, 0.9331927987311419, 1.5, 10.0, 2.0);
    ONE_("normal mu sigma", XF_NORMAL2, K(50.0, 0.8, Q, 40.0, 0.1, Q, Q, Q), 50.0, 0.8, 0.8416212335729144, 40.0, 0.1, -1.2815515655446008, 46.03602102512462, 4.70993223168479);
    ONE_("normal mu sigma 2", XF_NORMAL2, K(2.5, 0.975, Q, 1.2, 0.05, Q, Q, Q), 2.5, 0.975, 1.9599639845400536, 1.2, 0.05, -1.6448536269514726, 1.7931811108058167, 0.36062850887540826);
    ONE_("normal mu sigma 3", XF_NORMAL2, K(120.0, 0.6, Q, 90.0, 0.3, Q, Q, Q), 120.0, 0.6, 0.2533471031357998, 90.0, 0.3, -0.5244005127080407, 110.22766133994806, 38.57292441514026);
    BAD("normal p 1.2", XF_NORMAL1, K(1, 1.2, Q, 0, 1), XF_RANGE);
    BAD("normal p 0", XF_NORMAL1, K(1, 0, Q, 0, 1), XF_RANGE);
    BAD("normal statements disagree", XF_NORMAL2, K(50, 0.1, Q, 40, 0.8, Q, Q, Q), XF_NO_SOLUTION);
}
/* Letters (PG01): each result checked against its formula at sample values */
static uint16_t sout[XF_SOLS][XF_MAXF];
static void sym_check(char const *what, int form, char const *const *text, double const *known, char const *const *want)
{
    int n, rc = xf_solve_sym(form, known, text, sout, &n);
    bool ok = rc == XF_OK && n >= 1;
    for(int i = 0; ok && i < xf_forms[form].nf; i++) {
        if(!want[i]) continue;
        cx w = cas_parse(want[i]);
        double sv[S_COUNT];
        for(int k = 0; k < S_COUNT; k++) sv[k] = 1.3 + 0.37 * k;
        double a = cas_eval(sout[0][i], sv), b = cas_eval(w, sv);
        if(!(fabs(a - b) <= 1e-9 * (1 + fabs(b)))) ok = false;
    }
    total++;
    passed += ok;
    if(!ok || verbose) {
        printf("%s %s: rc %d, %d sets\n", ok ? "ok  " : "FAIL", what, rc, n);
        for(int k = 0; rc == XF_OK && k < n; k++) {
            for(int i = 0; i < xf_forms[form].nf; i++) { char t[200]; cas_text(sout[k][i], t, sizeof t); printf("  %s", t); }
            printf("\n");
        }
    }
}
#define T_(...) (char const *const[XF_MAXF]){ __VA_ARGS__ }
#define NN (double const[XF_MAXF]){ Q, Q, Q, Q, Q, Q, Q, Q, Q, Q }
static void letters(void)
{
    /* suvat: s u v a t */
    sym_check("suvat s, v from u, -g, t", SUVAT, T_(NULL, "U", NULL, "~G", "T"), NN, T_("U*T-G*T^2/2", NULL, "U-G*T"));
    sym_check("suvat t from u, v, a", SUVAT, T_(NULL, "U", "V", "A", NULL), NN, T_("(V^2-U^2)/(2*A)", NULL, NULL, NULL, "(V-U)/A"));
    sym_check("suvat v^2 from u, a, s", SUVAT, T_("H", "0", NULL, "G", NULL), NN, T_(NULL, NULL, "sqrt(2*G*H)"));
    /* projectile: U, angle, h, g, t, R, H, V: range and time of flight in letters, launched from the ground */
    double k0[XF_MAXF] = { Q, Q, 0, Q, Q, Q, Q, Q };
    sym_check("projectile R and t in letters", PROJ, T_("U", "A", NULL, "G", NULL, NULL, NULL, NULL), k0,
              T_(NULL, NULL, NULL, NULL, "2*U*sin(A)/G", "2*U^2*sin(A)*cos(A)/G", "U^2*sin(A)^2/(2*G)"));
}

enum { COLL = 5, ENER, POWR, CIRC, ELAS, SHMF };
static void more_forms(void)
{
    /* m1 m2 u1 u2 v1 v2 e I loss */
    ONE_("collision", COLL, K(2, 3, 4, -1, Q, Q, 0.5, Q, Q), 2, 3, 4, -1, -0.5, 2, 0.5, 9, 11.25);
    ONE_("collision e from speeds", COLL, K(2, 3, 4, -1, -0.5, 2, Q, Q, Q), 2, 3, 4, -1, -0.5, 2, 0.5, 9, 11.25);
    ONE_("collision coalesce", COLL, K(1, 1, 6, 0, Q, Q, 0, Q, Q), 1, 1, 6, 0, 3, 3, 0, 3, 9);
    BAD("collision e 1.5", COLL, K(1, 1, 6, 0, Q, Q, 1.5, Q, Q), XF_RANGE);
    /* m g u v h W R d */
    ONE_("energy fall 5 m", ENER, K(2, 9.8, 0, Q, -5, 0, 0, 0), 2, 9.8, 0, 9.899494936611665, -5, 0, 0, 0);
    ONE_("energy resistance", ENER, K(2, 9.8, 10, 0, 0, 0, Q, 25), 2, 9.8, 10, 0, 0, 0, 4, 25);
    /* P F v R m g angle a */
    ONE_("power accel", POWR, K(30000, Q, 20, 500, 1200, 9.8, 0, Q), 30000, 1500, 20, 500, 1200, 9.8, 0, 1000.0 / 1200);
    ONE_("power max speed", POWR, K(30000, Q, Q, 500, 1200, 9.8, 0, 0), 30000, 500, 60, 500, 1200, 9.8, 0, 0);
    /* m r v w a F T */
    ONE_("circular", CIRC, K(0.5, 2, 3, Q, Q, Q, Q), 0.5, 2, 3, 1.5, 4.5, 2.25, 4.1887902047863905);
    /* lambda l x T EPE k */
    ONE_("elastic", ELAS, K(20, 0.5, 0.1, Q, Q, Q), 20, 0.5, 0.1, 4, 0.2, 40);
    /* w T a x v vmax amax */
    ONE_("shm", SHMF, K(2, Q, 0.5, 0.3, Q, Q, Q), 2, 3.14159265358979323846, 0.5, 0.3, 0.8, 1, 2);
    sym_check("collision in letters", COLL, T_("M", "M", "U", "0", NULL, NULL, "E", NULL, NULL), NN,
              T_(NULL, NULL, NULL, NULL, "U*(1-E)/2", "U*(1+E)/2", NULL, "M*U*(1+E)/2", "M*U^2*(1-E^2)/4"));
    sym_check("circular in letters", CIRC, T_("M", "R", "V", NULL, NULL, NULL, NULL), NN,
              T_(NULL, NULL, NULL, "V/R", "V^2/R", "M*V^2/R", "2*pi*R/V"));
}

enum { APF = 13, GPF, TRIF, ARCF };
static void pure_forms(void)
{
    /* a d n term sum */
    ONE_("ap", APF, K(3, 2, 10, Q, Q), 3, 2, 10, 21, 120);
    ONE_("ap find d", APF, K(5, Q, 20, Q, 670), 5, 3, 20, 62, 670);
    /* a r n term sum sinf */
    ONE_("gp", GPF, K(8, 0.5, 4, Q, Q, Q), 8, 0.5, 4, 1, 15, 16);
    /* a b c A B C area: 3-4-5 */
    ONE_("triangle sss", TRIF, K(3, 4, 5, Q, Q, Q, Q), 3, 4, 5, 36.86989764584402, 53.13010235415598, 90, 6);
    TWO_("triangle ambiguous", TRIF, K(5, 6, Q, 50, Q, Q, Q),
         S(5, 6, 1.8883931653743624, 50, 113.18283291181302, 16.817167088186988, 4.339779272276663),
         S(5, 6, 5.82505815086411, 50, 66.81716708818698, 63.18283291181302, 13.386760281943085));
    /* r theta arc sector segment chord perimeter */
    ONE_("sector", ARCF, K(2, 1.5, Q, Q, Q, Q, Q), 2, 1.5, 3, 3, 1.005010026791891, 2.7265550400933365, 7);
}

int main(int argc, char **argv)
{
    verbose = argc > 1 && !strcmp(argv[1], "-v");
    suvat();
    proj();
    forces(UP, 1);
    forces(DOWN, -1);
    forces_extra();
    moments();
    normal();
    letters();
    more_forms();
    pure_forms();
    srand(1);
    random_states(SUVAT, 3000, 1, 2, "suvat");
    random_states(PROJ, 3000, 1, 5, "proj");
    random_states(UP, 2000, 1, 4, "up");
    random_states(DOWN, 2000, 1, 4, "down");
    random_states(MOM, 2000, 1, 2, "moments");
    printf("passed %d of %d\n", passed, total);
    return passed != total;
}
