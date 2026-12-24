/* V200AQAFM: AQA's Further statistics that MEI's hasn't (x_fstats.h's helpers): a test of a Poisson mean, a proportion
   or a normal mean with its critical region, its two kinds of error and its power; the exponential distribution */

/* P(lo<=X<=hi) for whole numbers; either end may be left out */
static double tp_range(dist_t const *D, double lo, double hi)
{
    if(hi < 0 || hi < lo) return 0;
    if(!isfinite(hi)) return lo <= 0 ? 1 : dm_prob(D, TAIL_GE, lo, 0);
    return lo <= 0 ? dm_prob(D, TAIL_LE, hi, 0) : dm_prob(D, TAIL_RANGE, lo, hi);
}
/* 0 what is tested, 1 H0's value, 2 H1, 3 level, 4 observed, 5 n (Poisson: times as long), 6 SD, 7 the true value,
   8 the region given, 9 its first end, 10 its second */
static bool fp_chi(A)
{
    double lv, x, n;
    if(!level_of(a[3], &lv, 3)) return false;
    if(!a[4][0]) return fail("Missing Value", "The value of the statistic", 4);
    if(!value_of(a[4], &x, 4, "A number") || !fs_n(a, 5, &n)) return false;
    double cv = fs_inv(D_CHI2, n, 1 - lv);
    head("Hypotheses");
    sy("H0: there is no association between ___ and ___ (or: the model fits)");
    sy("H1: there is an association (or: it does not fit)");
    next_part();
    head("Critical value");
    sy("Rows" TM "columns: degrees of freedom = (rows-1)" TM "(columns-1), one row or column less if an expected frequency under 5 is joined to another");
    sy("\xe6\x56" SQ " with %s degrees of freedom, %s%%: %s", gg(n), gg(lv * 100), g5(cv));
    an("Critical value=%s", g5(cv));
    next_part();
    bool rej = x > cv;
    head("Compare");
    sy("%s %s %s", gg(x), rej ? ">" : LE, g5(cv));
    fs_end(rej, lv, "there is an association between ___ and ___.", NULL);
    return true;
}
static bool fp_geo(A, uint8_t const *ch);                /* x_fmstat.h */
static bool fp_design(double m0, double m1, double sd, double part, bool two, double b);
static bool t_fptest(A, uint8_t const *ch)
{
    static char const *const nm[3] = { "\xe6\x4a", "p", "\xe6\x4b" };
    static char const *const def[3] = { "\xe6\x4a: the mean number of ___", "p: the probability (proportion) of ___", "\xe6\x4b: the population mean of ___" };
    if(ch[0] == 3) return fp_chi(a);
    if(ch[0] == 4) return fp_geo(a, ch);
    int k = ch[0] < 3 ? ch[0] : 0, h1 = ch[2] < 3 ? ch[2] : 0, given = ch[8] < 4 ? ch[8] : 0;
    double m0, lv, x, n, sd, m1, c = NAN, d = NAN;
    bool h, ho, hn, hs, ht, hc, hd;
    if(!a[1][0]) return fail("Missing Value", "H0's value", 1);
    if(!fs_num(a, 1, &m0, &h) || !level_of(a[3], &lv, 3) || !fs_num(a, 4, &x, &ho) || !fs_num(a, 5, &n, &hn) || !fs_num(a, 6, &sd, &hs) || !fs_num(a, 7, &m1, &ht)
        || !fs_num(a, 9, &c, &hc) || !fs_num(a, 10, &d, &hd)) return false;
    if(k == 1 && !(hn && n >= 1 && n == floor(n))) return fail("Missing Value", "n: how many tries", 5);
    double bt;
    bool hb = false;
    if(k == 2 && !fs_num(a, 11, &bt, &hb)) return false;
    if(hb && !hn && hs && sd > 0) {          /* n from both errors */
        if(!ht || m1 == m0) return fail("Missing Value", "The true mean", 7);
        if(bt > 1) bt /= 100;
        if(!(bt > 0 && bt < 1)) return fail("Range ERROR", "P(Type II): 0 to 1", 11);
        return fp_design(m0, m1, sd, h1 == 2 ? lv / 2 : lv, h1 == 2, bt);
    }
    if(k == 2 && !(hn && n >= 1)) return fail("Missing Value", "n: how many in the sample", 5);
    if(k == 2 && !(hs && sd > 0)) return fail("Missing Value", "SD: the population's", 6);
    if(k == 1 && (!(m0 > 0 && m0 < 1) || (ht && !(m1 >= 0 && m1 <= 1)))) return fail("Range ERROR", "p: between 0 and 1", m0 > 0 && m0 < 1 ? 7 : 1);
    if(!k && (!(m0 > 0) || (ht && !(m1 > 0)))) return fail("Range ERROR", "A mean above 0", m0 > 0 ? 7 : 1);
    if(given && !hc) return fail("Missing Value", "The region's end", 9);
    if(given == 3 && !hd) return fail("Missing Value", "The region's upper end", 10);
    if(k < 2 && ((hc && c != floor(c)) || (hd && d != floor(d)) || (ho && x != floor(x)))) return fail("Range ERROR", "A whole number", hc && c != floor(c) ? 9 : ho && x != floor(x) ? 4 : 10);
    if(!hn) n = 1;
    char s0[40], s1[40];
    snprintf(s0, sizeof s0, "%s = %s", nm[k], gg(m0));
    snprintf(s1, sizeof s1, "%s %s %s", nm[k], rel3[h1], gg(m0));
    fs_hyp(s0, s1, def[k]);
    double part = h1 == 2 ? lv / 2 : lv, lo = -INFINITY, hi = INFINITY;     /* rejected: X<=lo, X>=hi */
    dist_t D = { k == 1 ? D_BINOMIAL : k ? D_NORMAL : D_POISSON, k == 1 ? n : k ? m0 : m0 * n, k == 1 ? m0 : k ? sd / sqrt(n) : 0, 0 }, T = D;
    if(k == 1) T.b = m1; else T.a = k ? m1 : m1 * n;
    char const *X = k == 2 ? "mean" : "X";
    char dn[60], dt[60];
    for(int w = 0; w < 2; w++) {
        dist_t *q = w ? &T : &D;
        if(k == 1) snprintf(w ? dt : dn, sizeof dn, "X~B(%s, %s)", gg(n), gg(q->b));
        else if(k) snprintf(w ? dt : dn, sizeof dn, "mean~N(%s, %s" SQ DIV "%s)", gg(q->a), gg(sd), gg(n));
        else snprintf(w ? dt : dn, sizeof dn, "X~Po(%s)", gg(q->a));
    }
    if(ho) {                                /* the test itself */
        head("The test");
        if(!k && n != 1) sy("For the whole time the mean is %s" TM "%s = %s", gg(m0), gg(n), gg(m0 * n));
        sy("If H0 is true, %s", dn);
        double p;
        bool up;
        if(k == 2) {
            double z = (x - m0) / (sd / sqrt(n)), cv = fs_inv(D_NORMAL, 0, 1 - part);
            char b[160];
            snprintf(b, sizeof b, "z = " FRA("%s-%s", "%s" DIV ROOT "%s") " = %s", gg(x), gb(m0), gg(sd), gg(n), g5(z));
            fw(b);
            an("z=%s", g5(z));
            up = h1 == 1 || (h1 == 2 && z > 0);
            p = up ? fs_norm(z, INFINITY) : fs_norm(-INFINITY, z);
            sy("Critical value: %s%s", h1 == 2 ? PM : up ? "" : "-", g5(cv));
            sy("P(mean%s%s) = %s", up ? GE : LE, gg(x), g5(p));
        }
        else {
            up = h1 == 1 || (h1 == 2 && x > (k ? n * m0 : m0 * n));
            p = fs_dprob(&D, up ? 3 : 1, x, "X");
        }
        an("%s=%s", h1 == 2 ? "P (one tail)" : "p-value", g5(p));
        bool rej = p <= part;
        if(h1 == 2) sy("%s %s %s (half of %s%%: H1 is " NE ")", g5(p), rej ? LE : ">", gg(part), gg(lv * 100));
        else sy("%s %s %s", g5(p), rej ? LE : ">", gg(part));
        next_part();
        char what[70];
        snprintf(what, sizeof what, "___ has %s.", h1 == 0 ? "decreased" : h1 == 1 ? "increased" : "changed");
        fs_end(rej, lv, what, k == 1 ? "the proportion" : "the mean number");
    }
    if(given) {
        if(given != 2) lo = c;
        if(given == 2) hi = c;
        if(given == 3) hi = d;
    }
    head("The critical region");
    if(!given) {
        sy("If H0 is true, %s", dn);
        if(k == 2) {
            double z = fs_inv(D_NORMAL, 0, 1 - part), se = sd / sqrt(n);
            sy("%s" TM "%s" DIV ROOT "%s = %s", g5(z), gg(sd), gg(n), g5(z * se));
            if(h1 != 1) { lo = m0 - z * se; sy("%s-%s = %s", gg(m0), g5(z * se), g5(lo)); }
            if(h1 != 0) { hi = m0 + z * se; sy("%s+%s = %s", gg(m0), g5(z * se), g5(hi)); }
        }
        else {
            if(h1 == 2) sy("Two tails: at most %s in each", gg(part));
            if(h1 != 1) {
                double j = 0;
                while(j < 1e5 && tp_range(&D, 0, j) <= part) j++;
                if(j > 0) sy("P(X" LE "%s) = %s " LE " %s", gg(j - 1), g5(tp_range(&D, 0, j - 1)), gg(part));
                sy("P(X" LE "%s) = %s > %s", gg(j), g5(tp_range(&D, 0, j)), gg(part));
                lo = j - 1;
            }
            if(h1 != 0) {
                double j = floor(k ? n * m0 : m0 * n);
                while(j < 1e5 && tp_range(&D, j, INFINITY) > part) j++;
                sy("P(X" GE "%s) = %s > %s", gg(j - 1), g5(tp_range(&D, j - 1, INFINITY)), gg(part));
                if(k != 1 || j <= n) sy("P(X" GE "%s) = %s " LE " %s", gg(j), g5(tp_range(&D, j, INFINITY)), gg(part));
                hi = k == 1 && j > n ? INFINITY : j;
            }
            if(lo < 0) lo = -INFINITY;
        }
    }
    bool L = isfinite(lo), H = isfinite(hi);
    if(!L && !H) { sy("No value of X is unlikely enough: H0 is never rejected"); an("No critical region"); return true; }
    char cr[80], ac[80];
    snprintf(cr, sizeof cr, "%s%s%s%s%s%s%s", L ? X : "", L ? LE : "", L ? g5(lo) : "", L && H ? " or " : "", H ? X : "", H ? GE : "", H ? g5(hi) : "");
    if(k == 2) snprintf(ac, sizeof ac, "%s%s%s%s%s", L ? g5(lo) : "", L ? "<" : "", X, H ? "<" : "", H ? g5(hi) : "");
    else if(!H) snprintf(ac, sizeof ac, "X" GE "%s", gg(lo + 1));
    else snprintf(ac, sizeof ac, "%s%s%s%s%s", L ? gg(lo + 1) : "", L ? LE : "", X, H ? LE : "", H ? gg(hi - 1) : "");
    sy("Critical region: %s", cr);
    an("CR: %s", cr);
    sy("Acceptance region: %s", ac);
    next_part();
    head("Type I error");
    sy("Rejecting H0 when it is true");
    double t1;
    if(k == 2) t1 = (L ? fs_norm(-INFINITY, (lo - m0) / D.b) : 0) + (H ? fs_norm((hi - m0) / D.b, INFINITY) : 0);
    else t1 = (L ? tp_range(&D, 0, lo) : 0) + (H ? tp_range(&D, hi, INFINITY) : 0);
    sy("P(%s) when %s", cr, dn);
    if(L && H && k < 2) sy("= %s+%s", g5(tp_range(&D, 0, lo)), g5(tp_range(&D, hi, INFINITY)));
    sy("= %s", g5(t1));
    if(k < 2) sy("(the actual significance level)");
    an("P(Type I)=%s", g5(t1));
    next_part();
    if(ht) {
        head("Type II error, power");
        sy("Not rejecting H0 when it is false");
        double t2;
        if(k == 2) t2 = fs_norm(L ? (lo - m1) / T.b : -INFINITY, H ? (hi - m1) / T.b : INFINITY);
        else t2 = tp_range(&T, L ? lo + 1 : 0, H ? hi - 1 : INFINITY);
        sy("P(%s) when %s", ac, dt);
        if(k < 2 && L && !H) sy("= 1-P(X" LE "%s) = 1-%s", gg(lo), g5(tp_range(&T, 0, lo)));
        else if(k < 2 && L) sy("= P(X" LE "%s)-P(X" LE "%s)", gg(hi - 1), gg(lo));
        sy("= %s", g5(t2));
        an("P(Type II)=%s", g5(t2));
        sy("Power = 1-P(Type II) = %s", g5(1 - t2));
        an("Power=%s", g5(1 - t2));
        next_part();
    }
    head("In words");
    sy("Type I: deciding ___ has %s when it has not.", h1 == 0 ? "decreased" : h1 == 1 ? "increased" : "changed");
    sy("Type II: not finding that ___ has %s when it has.", h1 == 0 ? "decreased" : h1 == 1 ? "increased" : "changed");
    sy("Power: the probability of rejecting H0 when it is false. A larger sample makes it larger.");
    return true;
}

/* 0 rate, 1 mean, 2 SD, 3 X<, 4 X>, 5 a, 6 b, 7 given X>, 8 P(X<x) */
static bool t_fexpo(A)
{
    double r = NAN, m, sd, v;
    bool hr, hm, hs, h;
    char b[200];
    bool ok = true, let = false;            /* a letter for the rate: everything with lambda, the proofs too */
    if(a[0][0]) { cx q = parse(a[0], 0, &ok); if(!ok) return false; let = !isfinite(fval(q)); }
    hr = false;
    if((!let && !fs_num(a, 0, &r, &hr)) || !fs_num(a, 1, &m, &hm) || !fs_num(a, 2, &sd, &hs)) return false;
    if(!hr && hm) r = 1 / m;
    else if(!hr && hs) r = 1 / sd;
    bool num_ = hr || hm || hs;
    if(num_ && !(r > 0 && isfinite(r))) return fail("Range ERROR", "More than 0", hr ? 0 : hm ? 1 : 2);
    char L[32], l[40], e[60];
    snprintf(L, sizeof L, "%s", num_ ? g5(r) : "\xe6\x4a");
    snprintf(l, sizeof l, "%s", num_ && r == 1 ? "" : L);
    snprintf(e, sizeof e, "-%sx", l);
    head("The distribution");
    if(!hr && hm) { sy("Mean = 1" DIV "\xe6\x4a, so \xe6\x4a = 1" DIV "%s = %s", gg(m), g5(r)); an("\xe6\x4a=%s", g5(r)); }
    else if(!hr && hs) { sy("SD = mean = 1" DIV "\xe6\x4a, so \xe6\x4a = 1" DIV "%s = %s", gg(sd), g5(r)); an("\xe6\x4a=%s", g5(r)); }
    snprintf(b, sizeof b, "f(x) = %se" SUP("%s") " for x" GE "0, 0 otherwise", l, e); fw(b);
    fa(plab(""), b);
    snprintf(b, sizeof b, "F(x) = 1-e" SUP("%s"), e); fw(b);
    fa(plab(""), b);
    snprintf(b, sizeof b, "(\xe6\xbb" "0 to x of f: [-e" SUP("%s") "] = -e" SUP("%s") "+1)", e, e); fw(b);
    if(num_) { an("Mean=%s", g5(1 / r)); an("Variance=%s", g5(1 / (r * r))); an("SD=%s", g5(1 / r)); }
    else { an("Mean=1" DIV "\xe6\x4a, SD=1" DIV "\xe6\x4a"); an("Variance=1" DIV "\xe6\x4a" SQ); }
    an("Median=%s", num_ ? g5(log(2) / r) : "(ln 2)" DIV "\xe6\x4a");
    if(num_) sy("How many happen in one unit of time: Poisson, mean \xe6\x4a = %s", g5(r));
    next_part();
    if(num_) {
        double x, y;
        if(a[3][0]) {
            if(!value_of(a[3], &x, 3, "A number")) return false;
            head("Less than");
            v = x > 0 ? 1 - exp(-r * x) : 0;
            snprintf(b, sizeof b, "P(X<%s) = 1-e" SUP("-%s\xa9%s") " = %s", gg(x), L, gg(x), g5(v)); fw(b);
            an("P(X<%s)=%s", gg(x), g5(v));
            next_part();
        }
        if(a[4][0]) {
            if(!value_of(a[4], &x, 4, "A number")) return false;
            head("More than");
            v = x > 0 ? exp(-r * x) : 1;
            snprintf(b, sizeof b, "P(X>%s) = e" SUP("-%s\xa9%s") " = %s", gg(x), L, gg(x), g5(v)); fw(b);
            an("P(X>%s)=%s", gg(x), g5(v));
            if(a[7][0]) {
                if(!value_of(a[7], &y, 7, "A number")) return false;
                if(!(x >= y && y >= 0)) return fail("Range ERROR", "Given X>: less than the\nvalue above", 7);
                snprintf(b, sizeof b, "P(X>%s given X>%s) = " FRA("P(X>%s)", "P(X>%s)") " = " FRA("e" SUP("-%s\xa9%s"), "e" SUP("-%s\xa9%s")), gg(x), gg(y), gg(x), gg(y), L, gg(x), L, gg(y)); fw(b);
                v = exp(-r * (x - y));
                snprintf(b, sizeof b, "= e" SUP("-%s\xa9%s") " = %s", L, gg(x - y), g5(v)); fw(b);
                sy("The same as P(X>%s): it has no memory of the time already waited", gg(x - y));
                an("P(X>%s, given >%s)=%s", gg(x), gg(y), g5(v));
            }
            next_part();
        }
        if(a[5][0] || a[6][0]) {
            if(!value_of(a[5], &x, 5, "A number") || !value_of(a[6], &y, 6, "A number")) return false;
            if(!(y > x && x >= 0)) return fail("Range ERROR", "Between: 0 or more, a then b", 5);
            head("Between");
            v = exp(-r * x) - exp(-r * y);
            snprintf(b, sizeof b, "P(%s<X<%s) = F(%s)-F(%s)", gg(x), gg(y), gg(y), gg(x)); fw(b);
            snprintf(b, sizeof b, "= e" SUP("-%s\xa9%s") "-e" SUP("-%s\xa9%s") " = %s", L, gg(x), L, gg(y), g5(v)); fw(b);
            an("P(%s<X<%s)=%s", gg(x), gg(y), g5(v));
            next_part();
        }
        if(!fs_num(a, 8, &v, &h)) return false;
        if(h) {
            if(!(v > 0 && v < 1)) return fail("Range ERROR", "A probability", 8);
            head("The value with this probability below");
            snprintf(b, sizeof b, "1-e" SUP("%s") " = %s, so e" SUP("%s") " = %s", e, gg(v), e, gg(1 - v)); fw(b);
            sy("x = -ln(%s)" DIV "%s = %s", gg(1 - v), L, g5(-log(1 - v) / r));
            an("x=%s", g5(-log(1 - v) / r));
            next_part();
        }
    }
    head("Show the mean and the variance");
    snprintf(b, sizeof b, "E(X) = \xe6\xbb" "%sxe" SUP("%s") "dx, 0 to \x7f\x53", l, e); fw(b);
    snprintf(b, sizeof b, "= [-xe" SUP("%s") "]+\xe6\xbb" "e" SUP("%s") "dx (by parts)", e, e); fw(b);
    snprintf(b, sizeof b, "= 0+[-" FRA("1", "%s") "e" SUP("%s") "] = " FRA("1", "%s"), L, e, L); fw(b);
    snprintf(b, sizeof b, "E(X" SQ ") = [-x" SQ "e" SUP("%s") "]+\xe6\xbb" "2xe" SUP("%s") "dx = " FRA("2", "%s") "E(X) = " FRA("2", "%s" SQ), e, e, L, L); fw(b);
    snprintf(b, sizeof b, "Var(X) = " FRA("2", "%s" SQ) "-(" FRA("1", "%s") ")" SQ " = " FRA("1", "%s" SQ), L, L, L); fw(b);
    next_part();
    head("When is it exponential?");
    sy("The time (or distance) between events of a Poisson distribution: %s events in each unit, on average", L);
    sy("They happen randomly, independently, one at a time, at a constant average rate");
    return !cas_error || fail("Math ERROR", NULL, 0);
}
