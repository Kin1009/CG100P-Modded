/* CG100+: GCSE Maths, algebra, sequences, graphs (inside sci_gcse.c; sci.h says how to add a form): GCSE words and GCSE methods only.
   Its fields, equations and calcs, then its groups of forms, listed in GCSE_ALG. Its cases: tests/sci_gcse_alg_cases.py.
   The algebra is the symbolic core's (cas.h); here are the lines a mark scheme pays for. Every root, factor and rearrangement is
   put back into what was typed before it is shown. */

//--- Writing: a tree as a line's text ------------------------------------------------------------------

#define AL_PM S_K1                          /* stands for +- (a square root's two signs) */
#define AL_SQ "\3"
static char *wo;
static int wn;
static bool al_dec, al_join;                /* decimals were typed; (y-5)/2 as one fraction */
static char *al_new(void) { static char b[14][220]; static int k; k = (k + 1) % 14; b[k][0] = 0; return b[k]; }
static void w(char const *s) { while(*s && wn < 212) wo[wn++] = *s++; wo[wn] = 0; }
static char al_ch(int s) { return s == AL_X ? 'x' : s < 26 ? (char)m2_shown_letter('A' + s) : s == S_E ? 'e' : s == S_R ? 'r' : s == S_N ? 'n' : '?'; }
static int al_sym(char c) { return c == 'x' || (uint8_t)c == 0x90 ? AL_X : toupper((unsigned char)c) - 'A'; }
static void w_num(int64_t p, int64_t q)
{
    char t[24];
    int64_t r = q;
    while(r % 2 == 0) r /= 2;
    while(r % 5 == 0) r /= 5;
    if(q > 1 && r == 1 && al_dec) { w(sci_n((double)p / q, -8)); return; }
    if(q > 1) w("\1");
    snprintf(t, sizeof t, "%lld", (long long)p);
    w(t);
    if(q > 1) { snprintf(t, sizeof t, "\2%lld\2", (long long)q); w(t); }
}
static void w_e(cx a);
static void al_nd(cx t, cx *n, cx *d);
static bool al_has_sym(cx a, int s) { return !c_free_of(a, s); }
/* a factor to a whole power */
static void w_fac(cx f, int e, bool alone)
{
    char t[12];
    int k = c_type(f);
    int64_t ip, iq;
    if(k == C_POW && !c_rational(c_arg(f, 1), &ip, &iq)) { w_fac(c_arg(f, 0), 1, false); w("\4"); w_e(c_arg(f, 1)); w("\2"); return; }
    bool br = k == C_ADD || k == C_MUL || k == C_POW || (k == C_NUM && e > 1 && c_float(f) != floor(c_float(f)));
    if(br && !(alone && e == 1)) w("(");
    if(k == C_SYM) { char c[2] = { al_ch(c_kind(f)), 0 }; w(c_kind(f) == S_PI ? "\xe6\x4f" : c_kind(f) == S_THETA ? "\xe6\x47" : c); }
    else if(k == C_FN) { w("f("); w_e(c_arg(f, 0)); w(")"); }
    else w_e(f);
    if(br && !(alone && e == 1)) w(")");
    if(e > 1) { snprintf(t, sizeof t, "\4%d\2", e); w(t); }
}
typedef struct { cx f; int e; } fac_t;
static int fac_rank(fac_t const *f) { return c_type(f->f) == C_NUM ? 0 : c_type(f->f) == C_SYM ? (c_kind(f->f) == S_PI ? 1 : c_kind(f->f) == AL_X ? 25 : 2 + c_kind(f->f)) : 60; }
/* a product's side of the fraction bar: number, letters, roots, brackets */
static void w_side(int64_t p, fac_t *f, int n, char const *root)
{
    char t[24];
    for(int i = 1; i < n; i++) for(int j = i; j && fac_rank(&f[j]) < fac_rank(&f[j - 1]); j--) { fac_t x = f[j]; f[j] = f[j - 1]; f[j - 1] = x; }
    if(p != 1 || (!n && !*root)) { snprintf(t, sizeof t, "%lld", (long long)p); w(t); }
    int i = 0;
    for(; i < n && fac_rank(&f[i]) < 60; i++) w_fac(f[i].f, f[i].e, false);
    w(root);
    bool alone = n == 1 && p == 1 && !*root;
    for(; i < n; i++) w_fac(f[i].f, f[i].e, alone);
}
/* a term; plus: with its + in front */
static void w_term(cx t, bool plus)
{
    fac_t top[12], bot[12], rt[2][8];       /* rt: under a root, top and bottom */
    int nt = 0, nb = 0, nr[2] = { 0, 0 }, idx = 0, n = c_type(t) == C_MUL ? c_n(t) : 1;
    int64_t p = 1, q = 1, rn[2] = { 1, 1 };
    bool pm = false, wide = false;
    char const *odd = "";
    for(int i = 0; i < n; i++) {
        cx f = c_type(t) == C_MUL ? c_arg(t, i) : t;
        int64_t a = 1, b = 1, np, nq;
        if(c_type(f) == C_SYM && c_kind(f) == AL_PM) { pm = true; continue; }
        if(c_rational(f, &np, &nq)) { p *= np; q *= nq; continue; }
        if(c_type(f) == C_FLT) { odd = sci_n(c_float(f), -8); wide = true; continue; }
        if(c_type(f) == C_POW && c_rational(c_arg(f, 1), &a, &b)) f = c_arg(f, 0);
        if(b == 1) { if(a > 0 && nt < 12) top[nt++] = (fac_t){ f, (int)a }; if(a < 0 && nb < 12) bot[nb++] = (fac_t){ f, (int)-a }; }
        else if((a == 1 || a == -1) && (!idx || idx == b) && nr[a < 0] < 8) {
            idx = (int)b;
            int64_t v;
            if(c_integer(f, &v)) rn[a < 0] *= v;
            else for(int j = 0; j < (c_type(f) == C_MUL ? c_n(f) : 1); j++) {       /* the root of 3V/(pi h): one bar */
                cx g = c_type(f) == C_MUL ? c_arg(f, j) : f;
                int64_t u, x;
                int side = a < 0;
                if(c_rational(g, &u, &x)) { rn[side] *= u; rn[!side] *= x; continue; }
                u = 1;
                if(c_type(g) == C_POW && c_integer(c_arg(g, 1), &u)) g = c_arg(g, 0); else u = 1;
                if(u < 0) { u = -u; side = !side; }
                if(nr[side] < 8) rt[side][nr[side]++] = (fac_t){ g, (int)u };
            }
        }
        else {                              /* any other power as it is */
            char *keep = wo, *o = al_new(), u[32];
            int kn = wn;
            wo = o; wn = 0;
            w_fac(f, 1, false);
            snprintf(u, sizeof u, "\4\1%lld\2%lld\2\2", (long long)a, (long long)b);
            w(u);
            wo = keep; wn = kn;
            odd = o;
        }
    }
    bool minus = p < 0;
    if(minus) p = -p;
    if(pm) w("\xe5\xbe"); else if(minus) w("-"); else if(plus) w("+");
    char *root = "";
    if(idx) {
        char *keep = wo;
        root = al_new();
        int kn = wn;
        wo = root; wn = 0;
        if(idx > 2) { char u[3] = { '\xe5', (char)(0xc0 + idx), 0 }; w(u); }
        w("\3");
        bool fr = nr[1] || rn[1] != 1;
        if(fr) w("\1");
        w_side(rn[0], rt[0], nr[0], "");
        if(fr) { w("\2"); w_side(rn[1], rt[1], nr[1], ""); w("\2"); }
        w("\2");
        wo = keep; wn = kn;
    }
    if(*odd) { if(!wide && *root) w(root); root = (char *)odd; }
    if(!nb && !nt && !*root) { w_num(p, q); return; }
    if(q > 1 && al_dec && !nb) {
        int64_t r = q;
        while(r % 2 == 0) r /= 2;
        while(r % 5 == 0) r /= 5;
        if(r == 1) { w_num(p, q); w_side(1, top, nt, root); return; }
    }
    if(nb || q > 1) { w("\1"); w_side(p, top, nt, root); w("\2"); w_side(q, bot, nb, ""); w("\2"); }
    else { bool two = (minus || pm || plus) && nt == 1 && p == 1 && !*root && c_type(top[0].f) == C_ADD && top[0].e == 1; if(two) w("("); w_side(p, top, nt, root); if(two) w(")"); }
}
static int al_main;                         /* the letter whose powers go down (-1: the first there is) */
static int t_deg(cx t, int s)
{
    int n = c_type(t) == C_MUL ? c_n(t) : 1, d = 0;
    for(int i = 0; i < n; i++) {
        cx f = c_type(t) == C_MUL ? c_arg(t, i) : t;
        int64_t a = 1, b = 1;
        if(c_type(f) == C_POW && c_rational(c_arg(f, 1), &a, &b)) f = c_arg(f, 0);
        if(c_type(f) == C_SYM && (s < 0 ? c_kind(f) < S_PI : c_kind(f) == s)) d += (int)(2 * a / b);
    }
    return d;
}
static int t_cmp(cx a, cx b, int m)
{
    int x = t_deg(a, m), y = t_deg(b, m);
    if(x != y) return y - x;
    bool la = cas_has_letter(a), lb = cas_has_letter(b);
    if(la != lb) return la ? -1 : 1;
    x = t_deg(a, -1); y = t_deg(b, -1);
    if(x != y) return y - x;
    for(int s = 0; s < 26; s++) if((x = t_deg(a, s)) != (y = t_deg(b, s))) return y - x;
    return (c_type(a) != C_NUM) - (c_type(b) != C_NUM);
}
/* a sum's terms in the order they are written; the count */
#define AL_NT 28
static int al_tl(cx a, cx *v)
{
    if(c_type(a) != C_ADD) { v[0] = a; return 1; }
    int n = c_n(a) < AL_NT ? c_n(a) : AL_NT, m = al_main >= 0 && !c_free_of(a, al_main) ? al_main : cas_main_symbol(a);
    if(al_main < 0 && c_free_of(a, AL_X)) for(m = 0; m < S_PI && c_free_of(a, m); m++) ;
    for(int i = 0; i < n; i++) { cx t = c_arg(a, i); int j = i; for(; j && t_cmp(t, v[j - 1], m) < 0; j--) v[j] = v[j - 1]; v[j] = t; }
    return n;
}
static bool t_neg(cx t) { cx f = c_type(t) == C_MUL ? c_arg(t, 0) : t; return (c_type(f) == C_NUM || c_type(f) == C_FLT) && c_float(f) < 0 && c_free_of(t, AL_PM); }
static bool al_down;                        /* -2x+5, not 5-2x (y=mx+c) */
static void w_e(cx a)
{
    if(c_type(a) == C_REL) { w_e(c_arg(a, 0)); w(c_kind(a) == R_EQ ? "=" : c_kind(a) == R_LT ? "<" : c_kind(a) == R_GT ? ">" : c_kind(a) == R_LE ? "\x10" : "\x12"); w_e(c_arg(a, 1)); return; }
    if(c_type(a) != C_ADD) { w_term(a, false); return; }
    cx v[AL_NT];
    int n = al_tl(a, v);
    bool root = al_join, i0 = false;
    int64_t l = 1;
    for(int i = 0; i < n; i++) {
        cx f = c_type(v[i]) == C_MUL ? c_arg(v[i], 0) : v[i];
        int64_t p, q, x, y;
        cx bn, bd;
        if(al_join) { al_nd(v[i], &bn, &bd); if(cas_has_letter(bd)) root = false, i0 = true; }
        for(int k = 0; c_type(v[i]) == C_MUL && k < c_n(v[i]); k++) root |= c_type(c_arg(v[i], k)) == C_POW && c_type(c_arg(c_arg(v[i], k), 0)) == C_NUM;
        if(!c_rational(f, &p, &q)) continue;
        for(x = l, y = q; y; ) { int64_t r = x % y; x = y; y = r; }
        l = l / x * q;
    }
    if(root && !i0 && l > 1 && !al_dec) { w("\1"); w_e(cas_expand(c_mul(a, c_int(l)))); char t[24]; snprintf(t, sizeof t, "\2%lld\2", (long long)l); w(t); return; }
    int first = 0;
    for(int i = 0; i < n - 1; i++) if(!c_free_of(v[i], AL_PM)) { cx t = v[i]; for(int j = i; j < n - 1; j++) v[j] = v[j + 1]; v[n - 1] = t; break; }      /* -3+-root */
    if(!al_down && c_free_of(v[n - 1], AL_PM) && t_neg(v[0]) && cas_has_letter(a)) for(int i = 1; i < n && !first; i++) if(!t_neg(v[i]) && (n == 2 || c_type(v[i]) != C_NUM)) first = i;
    if(first && n > 2 && t_deg(v[0], -1) > t_deg(v[first], -1)) first = 0;
    w_term(v[first], false);
    for(int i = 0; i < n; i++) if(i != first) w_term(v[i], true);
}
static char const *tx(cx a)                 /* a tree's text (14 at a time) */
{
    char *keep = wo, *o = al_new();
    int kn = wn;
    wo = o; wn = 0;
    w_e(a);
    wo = keep; wn = kn;
    return o;
}
static char const *txd(cx a) { al_down = true; char const *t = tx(a); al_down = false; return t; }
static char const *txj(cx a) { al_join = true; char const *t = tx(a); al_join = false; return t; }
/* in brackets unless it is one letter or a positive number */
static char const *al_br(char const *t)
{
    if(strspn(t, "0123456789.") == strlen(t) || (strlen(t) == 1 && isalpha((unsigned char)*t))) return t;
    if(*t == 1) { int d = 0; char const *p = t; do { d += *p == 1 ? 2 : *p == 3 || *p == 4 ? 1 : *p == 2 ? -1 : 0; p++; } while(d && *p); if(!*p) return t; }
    char *o = al_new();
    snprintf(o, 218, "(%s)", t);
    return o;
}

//--- Reading ---------------------------------------------------------------------------------------------

static char const *cd_next(char const *p) { uint8_t c = (uint8_t)*p; return p + ((c == 0xe5 || c == 0xe6 || c == 0xe7 || c == 0x7f) && p[1] ? 2 : 1); }
static bool cd_let(char const *p) { return isalpha((unsigned char)*p) || (uint8_t)*p == 0x90; }
/* a coded text with a letter (0: none) replaced, and the other letters as they are shown */
static char const *al_put(char const *cd, char let, char const *with)
{
    char *o = al_new();
    int n = 0, sd = 0;
    char const *was = NULL;
    char st[24];                            /* 1: in a fraction's top */
    for(char const *p = cd; *p && n < 214; ) {
        char const *e = cd_next(p);
        if((*p == 1 || *p == 3 || *p == 4) && sd < 24) st[sd++] = *p;
        if(*p == 2 && sd) { if(st[sd - 1] == 1) { st[sd - 1] = 0; o[n++] = 2; was = NULL; p = e; continue; } sd--; }
        if(cd_let(p)) {
            char c = al_ch(al_sym(*p));
            if(let && al_sym(*p) == al_sym(let)) {
                bool num = isdigit((unsigned char)*with) || (*with == 1 && isdigit((unsigned char)with[1]));
                if(num && was && (isalnum((unsigned char)*was) || *was == ')' || *was == 2 || (uint8_t)*was == 0x90)) o[n++] = '\xa9';
                n += snprintf(o + n, 216 - n, "%s", with);
                if(n > 215) n = 215;
                was = num ? "0" : p;
            }
            else o[n++] = c, was = p;
        }
        else {
            if(was && *was == '0' && was[1] == 0 && (isdigit((unsigned char)*p) || *p == '(')) o[n++] = '\xa9';
            o[n++] = *p;
            if(e == p + 2) o[n++] = p[1];
            was = p;
        }
        p = e;
    }
    o[n] = 0;
    return o;
}
#define al_sh(cd) al_put(cd, 0, "")
static cx al_parse(char const *cd)
{
    char u[224], a[300];
    int n = 0;
    if(cas_error) return 0;
    for(char const *p = cd; *p && n < 220; ) {
        char const *e = cd_next(p);
        if(e == p + 2) { u[n++] = p[0]; u[n++] = p[1]; }
        else u[n++] = *p == 'x' ? '\x90' : (char)toupper((unsigned char)*p);
        p = e;
    }
    u[n] = 0;
    cx r = sci_ascii(u, a, sizeof a) ? cas_parse(a) : 0;
    return cas_error ? 0 : r;
}
static bool al_bad;
static bool al_start(void) { al_bad = al_dec = al_join = al_down = false; al_main = -1; if(!cas_init(0, 0, 0)) return sci_fail("Not enough memory", NULL); cas_reset(); return true; }
static bool al_cant(char const *what) { al_bad = true; return sci_fail(what, "Check how it is typed: brackets, signs"); }
/* a field; 0: empty, or not readable (al_bad) */
static cx al_in(char sym, char const *name)
{
    char const *cd = sci_alg(sym);
    if(!*cd) return 0;
    if(strchr(cd, '.')) al_dec = true;
    cx r = al_parse(cd);
    if(!r) al_cant(name);
    return r;
}
/* one side of an equation typed without = counts as "= 0" is never assumed: it is asked for */
static bool al_eqn(cx e, char const *name) { return (c_type(e) == C_REL && c_kind(e) == R_EQ) || (!al_bad && sci_fail(name, "needs an = sign (SHIFT, then the ( key)")); }
/* the parts between commas */
static int al_list(char sym, char const *name, cx *v, char const **tt, int max)
{
    static char store[2][9][100];
    static int sk;
    char const *p = sci_alg(sym);
    int n = 0;
    sk ^= 1;
    if(strchr(p, '.')) al_dec = true;
    while(*p && n < max && n < 9) {
        char *t = store[sk][n];
        int k = 0, d = 0;
        while(*p && (d || *p != ',')) {
            char const *e = cd_next(p);
            d += *p == '(' || *p == 3 || *p == 4 ? 1 : *p == 1 ? 2 : *p == ')' || *p == 2 ? -1 : 0;
            while(p < e) t[k++] = *p++;
        }
        t[k] = 0;
        if(*p == ',') p++;
        if(!(v[n] = al_parse(t))) { al_cant(name); return 0; }
        if(tt) tt[n] = t;
        n++;
    }
    return n;
}
static int al_lets(cx a, int *l) { int n = 0; if(!c_free_of(a, AL_X)) l[n++] = AL_X; for(int s = 0; s < S_PI && n < 6; s++) if(s != AL_X && !c_free_of(a, s)) l[n++] = s; return n; }
static double al_at(cx a, int s, double v)  /* its value with one letter set */
{
    double sv[S_COUNT];
    for(int i = 0; i < S_COUNT; i++) sv[i] = NAN;
    if(s >= 0) sv[s] = v;
    return cas_eval(a, sv);
}
static double al_val(cx a) { return al_at(a, -1, 0); }
static bool al_zero(cx a) { return c_is(a, 0) || c_is(cas_expand(a), 0) || c_is(cas_simplify(a), 0); }

//--- Answers -----------------------------------------------------------------------------------------------

static void al_text(char const *name, char const *cd)
{
    char const *f = sci_flat(cd);
    if(strlen(f) < 58) sci_ans_text(name, f); else { sci_ans_text(name, "the last line below"); sci_line("%s=%s", name, cd); }
}
/* a value: whole, a short decimal, or rounded with the exact one under it */
static void al_ans(char const *name, cx v)
{
    int64_t p, q;
    char t[44];
    double d = al_val(v);
    if(isnan(d)) { al_text(name, txj(v)); return; }
    if(c_rational(v, &p, &q) && q == 1) { sci_ans_text(name, tx(v)); return; }
    double k = d * 1e4;
    if(fabs(k - round(k)) < 1e-7 && fabs(d) < 1e5) sci_ans(name, d, "", SCI_PLAIN);
    else sci_ans(name, d, "", 0);
    if(c_type(v) == C_FLT) return;
    snprintf(t, sizeof t, "%s exactly", name);
    bool dec = al_dec;
    al_dec = false;
    if(!dec || q == 1) al_text(t, txj(v));
    al_dec = dec;
}

static char const *al_fr(cx a, cx b) { char *o = al_new(); snprintf(o, 218, "\1%s\2%s\2", tx(a), tx(b)); return o; }

//--- Solving with its lines ------------------------------------------------------------------------------------

/* the whole-number and letter denominators of a sum's terms, together */
static cx al_lcd(cx a, cx D)
{
    int n = c_type(a) == C_ADD ? c_n(a) : 1;
    for(int i = 0; i < n; i++) {
        cx t = n > 1 ? c_arg(a, i) : a;
        int m = c_type(t) == C_MUL ? c_n(t) : 1;
        for(int j = 0; j < m; j++) {
            cx f = c_type(t) == C_MUL ? c_arg(t, j) : t;
            int64_t p, q, e;
            if(c_rational(f, &p, &q)) {
                int64_t dp = 1, dq, x, y;
                cx c = c_type(D) == C_MUL ? c_arg(D, 0) : D;
                if(!c_rational(c, &dp, &dq)) dp = 1;
                for(x = dp, y = q; y; ) { int64_t r = x % y; x = y; y = r; }
                D = c_mul(D, c_int(q / x));
            }
            else if(c_type(f) == C_POW && c_integer(c_arg(f, 1), &e) && e < 0) {
                /* how often D has it already */
                int64_t have = 0;
                int k = c_type(D) == C_MUL ? c_n(D) : 1;
                for(int z = 0; z < k; z++) {
                    cx g = c_type(D) == C_MUL ? c_arg(D, z) : D;
                    int64_t w1 = 1;
                    if(c_type(g) == C_POW && c_integer(c_arg(g, 1), &w1)) g = c_arg(g, 0);
                    if(!c_cmp(g, c_arg(f, 0))) have = w1;
                }
                if(-e > have) D = c_mul(D, c_powi(c_arg(f, 0), (int)(-e - have)));
            }
        }
    }
    return D;
}
static cx al_times(cx a, cx D)              /* term by term, so that the denominators go */
{
    if(c_type(a) != C_ADD) return cas_expand(c_mul(a, D));
    cx r = c_int(0);
    for(int i = 0; i < c_n(a); i++) r = c_add(r, cas_expand(c_mul(c_arg(a, i), D)));
    return cas_expand(r);
}
static cx al_r[8];                          /* the roots of the last al_solve */
static int al_nr;
enum { HOW_AUTO, HOW_FACTOR, HOW_FORMULA, HOW_SQUARE };
static void al_root(cx r) { for(int i = 0; i < al_nr; i++) if(!c_cmp(al_r[i], r)) return; if(al_nr < 8) al_r[al_nr++] = r; }
/* a square root's lines: "x=.. or x=.." with decimals */
static void al_two(char const *x, cx a, cx b)
{
    int64_t p, q;
    if(c_rational(a, &p, &q)) sci_line("%s=%s or %s=%s", x, tx(a), x, tx(b));
    else sci_line("%s=%s or %s=%s", x, sci_n(al_val(a), -6), x, sci_n(al_val(b), -6));
}
/* p x^2 + ... = 0 with numbers: its roots; false: none real */
static bool al_quad(cx const *c, int s, int how)
{
    char x[2] = { al_ch(s), 0 };
    cx a = c[2], b = c[1], k = c[0], D = cas_expand(c_sub(c_mul(b, b), c_mul(c_int(4), c_mul(a, k))));
    double d = al_val(D);
    int64_t dp, dq;
    cx rt = d >= 0 ? c_sqrt(D) : 0;
    bool whole = rt && c_rational(rt, &dp, &dq);
    cx P = c_add(c_add(c_mul(a, c_powi(c_sym(s), 2)), c_mul(b, c_sym(s))), k);
    if(how != HOW_SQUARE && !(how == HOW_FORMULA) && c_is(b, 0)) {
        cx v = c_div(c_neg(k), a);
        sci_line("%s\4""2\2=%s", x, tx(v));
        if(al_val(v) < 0) { sci_line("A square is never negative: no solutions"); return false; }
        cx r = c_sqrt(v);
        sci_line("%s=\xe5\xbe\3%s\2", x, tx(v));
        al_root(r); if(!c_is(r, 0)) al_root(c_neg(r));
        return true;
    }
    if(how == HOW_FACTOR && !whole) { sci_line("It does not factorise: b\4""2\2-4ac=%s is not a square number", tx(D)); how = HOW_FORMULA; }
    if((how == HOW_AUTO && whole) || how == HOW_FACTOR) {
        cx co, f[4], r1 = c_div(c_sub(rt, b), c_mul(c_int(2), a)), r2 = c_div(c_sub(c_neg(rt), b), c_mul(c_int(2), a));
        int m[4], n = cas_factor_list(P, s, &co, f, m, 4);
        (void)n;
        sci_line("%s=0", tx(cas_factor(P)));
        if(n > 1) sci_line("%s=0 or %s=0", tx(f[0]), tx(f[1]));
        else sci_line("%s=0", tx(f[0]));
        if(c_cmp(r1, r2)) sci_line("%s=%s or %s=%s", x, tx(r1), x, tx(r2)); else sci_line("%s=%s", x, tx(r1));
        al_root(r1); al_root(r2);
        return true;
    }
    if(how == HOW_SQUARE) {
        cx h = c_div(b, c_mul(c_int(2), a)), v = cas_expand(c_div(D, c_mul(c_int(4), c_mul(a, a))));
        cx sq = c_add(c_sym(s), h), cn = c_div(k, a);
        if(!c_is(a, 1)) sci_line("Divide by %s: %s=0", tx(a), tx(cas_expand(c_div(P, a))));
        sci_line("(%s)\4""2\2-%s\4""2\2%s%s=0", txd(sq), al_br(tx(al_val(h) < 0 ? c_neg(h) : h)), al_val(cn) < 0 ? "" : "+", tx(cn));
        sci_line("(%s)\4""2\2=%s", txd(sq), tx(v));
        if(d < 0) { sci_line("A square is never negative: no solutions"); return false; }
        cx r = c_sqrt(v);
        sci_line("%s=%s\xe5\xbe\3%s\2", x, c_is(h, 0) ? "" : tx(c_neg(h)), tx(v));
        al_root(c_sub(r, h)); al_root(c_sub(c_neg(r), h));
        return true;
    }
    sci_line("Formula: %s=\1-b\xe5\xbe\3""b\4""2\2-4ac\2\2""2a\2 with a=%s, b=%s, c=%s", x, tx(a), tx(b), tx(k));
    bool nb = al_val(b) < 0;
    sci_line("%s=\1-%s\xe5\xbe\3%s\4""2\2-4" S_X "%s" S_X "%s\2\2""2" S_X "%s\2", x, nb ? al_br(tx(b)) : tx(b), al_br(tx(b)), al_br(tx(a)), al_br(tx(k)), al_br(tx(a)));
    if(d < 0) { sci_line("b\4""2\2-4ac=%s is negative: no solutions", tx(D)); return false; }
    sci_line("%s=\1%s\xe5\xbe\3%s\2\2%s\2", x, tx(c_neg(b)), tx(D), tx(c_mul(c_int(2), a)));
    al_root(c_div(c_add(c_neg(b), rt), c_mul(c_int(2), a)));
    al_root(c_div(c_sub(c_neg(b), rt), c_mul(c_int(2), a)));
    if(al_nr == 2) al_two(x, al_r[0], al_r[1]);
    return true;
}
/* L = R for the letter s, numbers beside it: its lines (the equation itself is the caller's), the roots in al_r.
   1: solved; 0: no solutions; 2: every value; -1: can't (sci_fail said why) */
static int al_solve(cx L, cx R, int s, int how)
{
    char x[2] = { al_ch(s), 0 };
    cx D = al_lcd(R, al_lcd(L, c_int(1))), c[13];
    char was[220], to[100];
    al_nr = 0;
    al_main = s;
    cx L0 = L, R0 = R;
    snprintf(was, sizeof was, "%s=%s", tx(L), tx(R));
    cx l1, r1;
    if(!c_is(D, 1)) { l1 = al_times(L, D); r1 = al_times(R, D); sci_line("Multiply both sides by %s:", tx(D)); }
    else { l1 = cas_expand(L); r1 = cas_expand(R); }
    char const *now = tx(c_rel(R_EQ, l1, r1));
    if(strcmp(now, was)) sci_line("%s", now);
    cx P = cas_expand(c_sub(l1, r1));
    if(c_is(P, 0)) { sci_line("Both sides are the same: true for every value of %s", x); return 2; }
    int n = cas_poly(P, s, c, 12);
    if(n < 0) {                             /* a root, or the letter as a power: by its values */
        cx r = cas_solve_numeric(c_rel(R_EQ, L0, R0), s);
        if(!r || cas_error) { cas_error = CAS_OK; sci_fail("Can't solve this one", "Change the Subject may rearrange it"); return -1; }
        for(int i = 0; i < c_n(r); i++) al_root(c_type(c_arg(r, i)) == C_REL ? c_arg(c_arg(r, i), 1) : c_arg(r, i));
        sci_line("Tried values close in on %s:", x);
        for(int i = 0; i < al_nr; i++) sci_line("%s=%s", x, sci_n(al_val(al_r[i]), -8));
        return al_nr > 0;
    }
    if(n == 0) { sci_line("%s is left: no value of %s works", tx(c_rel(R_EQ, P, c_int(0))), x); return 0; }
    for(int i = 0; i <= n; i++) if(isnan(al_val(c[i]))) { sci_fail("More than one letter", "Two letters need two equations. Or: Change the Subject"); return -1; }
    bool ok = true;
    if(n == 1) {
        cx a = c[1], b = c_neg(c[0]);
        if(al_val(a) < 0) { a = c_neg(a); b = c_neg(b); }
        now = tx(c_rel(R_EQ, c_mul(a, c_sym(s)), b));
        if(strcmp(now, tx(c_rel(R_EQ, l1, r1)))) sci_line("%s", now);
        cx r = c_div(b, a);
        if(!c_is(a, 1)) { char const *f = al_fr(b, a), *g = tx(r); if(strcmp(f, g)) sci_line("%s=%s=%s", x, f, g); else sci_line("%s=%s", x, g); }
        al_root(r);
    }
    else {
        if(al_val(c[n]) < 0) for(int i = 0; i <= n; i++) c[i] = c_neg(c[i]);
        cx g = c_int(0);                    /* a common number out */
        int64_t gp = 0, p, q;
        bool ints = true;
        for(int i = 0; i <= n; i++) { ints &= c_rational(c[i], &p, &q) && q == 1; if(ints) for(int64_t v = llabs(p); v; ) { int64_t r = gp % v; gp = v; v = r; } }
        P = c_int(0);
        for(int i = 0; i <= n; i++) P = c_add(P, c_mul(c[i], c_powi(c_sym(s), i)));
        now = tx(c_rel(R_EQ, P, c_int(0)));
        bool mid = false;
        for(int i = 1; i < n; i++) mid |= !c_is(c[i], 0);
        bool pure = !mid && (n > 2 || how == HOW_AUTO);       /* k^4=81 needs no =0 */
        if(strcmp(now, was) && !pure) sci_line("%s", now);
        if(ints && gp > 1) {
            g = c_int(gp);
            for(int i = 0; i <= n; i++) c[i] = c_div(c[i], g);
            P = cas_expand(c_div(P, g));
            if(!pure) sci_line("Divide by %s: %s=0", tx(g), tx(P));
        }
        if(n == 2) ok = al_quad(c, s, how);
        else if(!mid) {                     /* x^n = k */
            cx v = c_div(c_neg(c[0]), c[n]);
            double d = al_val(v);
            snprintf(to, sizeof to, "%s\4%d\2=%s", x, n, tx(v));
            if(strcmp(to, was)) sci_line("%s", to);
            if(d < 0 && n % 2 == 0) { sci_line("An even power is never negative: no solutions"); ok = false; }
            else {
                cx r = d < 0 ? c_neg(c_pow(c_neg(v), c_rat(1, n))) : c_pow(v, c_rat(1, n));
                al_root(r);
                if(n % 2 == 0) al_root(c_neg(r));
                sci_line("%s=%s%s", x, n % 2 ? "" : "\xe5\xbe", tx(r));
            }
        }
        else {
            cx co, f[12];
            int m[12], k = cas_factor_list(P, s, &co, f, m, 12);
            if(k > 1) sci_line("%s=0", tx(cas_factor(P)));
            for(int i = 0; i < k; i++) {
                cx e[13];
                int dg = cas_poly(f[i], s, e, 12);
                if(dg == 1) { cx r = c_div(c_neg(e[0]), e[1]); sci_line("%s=0: %s=%s", tx(f[i]), x, tx(r)); al_root(r); }
                else if(dg == 2) { sci_line("%s=0:", tx(f[i])); al_quad(e, s, HOW_AUTO); }
                else {
                    cx r = cas_solve_numeric(c_rel(R_EQ, f[i], c_int(0)), s);
                    if(!r || cas_error) { cas_error = CAS_OK; sci_fail("Can't solve this one", NULL); return -1; }
                    for(int j = 0; j < c_n(r); j++) { cx v = c_type(c_arg(r, j)) == C_REL ? c_arg(c_arg(r, j), 1) : c_arg(r, j); sci_line("By trying values: %s=%s", x, sci_n(al_val(v), -8)); al_root(v); }
                }
            }
            ok = al_nr > 0;
        }
    }
    if(!ok) return 0;
    for(int i = 0; i < al_nr; ) {           /* each back in the equation as typed */
        double v = al_val(al_r[i]), a = al_at(L0, s, v), b = al_at(R0, s, v);
        if(!isfinite(a) || !isfinite(b)) { sci_line("%s=%s makes a denominator 0: not a solution", x, tx(al_r[i])); al_r[i] = al_r[--al_nr]; continue; }
        if(fabs(a - b) > 1e-6 * (1 + fabs(a))) { sci_fail("Can't solve this one", "The answer did not check"); return -1; }
        i++;
    }
    return al_nr > 0;
}
/* an equation in one letter, as typed (cd) */
static int al_solve_eq(cx e, char const *cd, int s, int how)
{
    if(cd) sci_line("%s", al_sh(cd));
    return al_solve(c_arg(e, 0), c_arg(e, 1), s, how);
}
/* "Then work out": the expression in field sym at the root; true: it was given */
static bool al_then(char sym, int s, cx v, char const *name)
{
    cx w1 = al_in(sym, "Then work out");
    if(!w1) return false;
    char const *cd = sci_alg(sym);
    cx r = cas_subst(w1, s, v);
    cx z = cas_simplify(r);
    sci_line("%s=%s=%s", al_sh(cd), al_put(cd, al_ch(s), al_br(tx(v))), tx(z));
    al_ans(name, z);
    return true;
}

//--- Expand, factorise, fractions ----------------------------------------------------------------------------------

/* a sum's terms as they are typed: t[i] without its sign */
static int al_split(char const *p, char const **t, int *sg, int max)
{
    static char store[10][220];
    int n = 0, sign = 1;
    while(*p && n < max) {
        char *o = store[n];
        int k = 0, d = 0;
        while(*p == '-' || (uint8_t)*p == 0x87 || *p == '+' || *p == ' ') { if(*p == '-' || (uint8_t)*p == 0x87) sign = -sign; p++; }
        while(*p && (d || (*p != '+' && *p != '-' && (uint8_t)*p != 0x87) || (k && (uint8_t)o[k - 1] == 0xa9))) {
            char const *e = cd_next(p);
            d += *p == '(' || *p == 3 || *p == 4 ? 1 : *p == 1 ? 2 : *p == ')' || *p == 2 ? -1 : 0;
            while(p < e && k < 216) o[k++] = *p++;
        }
        o[k] = 0;
        if(!k) return n;
        t[n] = o; sg[n++] = sign; sign = 1;
    }
    return n;
}
/* a term's brackets (b, a power counts) and the rest of it (m); -1: a division by a bracket: not for here */
static int al_brackets(char const *t, cx *b, cx *m, int max)
{
    char *o = al_new();
    int k = 0, n = 0;
    for(char const *p = t; *p; ) {
        if((uint8_t)*p == 0xb9) return -1;
        if(*p == '(') {
            char *in = al_new();
            int d = 0, j = 0, e = 1;
            do { d += *p == '(' ? 1 : *p == ')' ? -1 : 0; in[j++] = *p++; } while(*p && d);
            in[j] = 0;
            char const *q = p;
            if(*p == 4 && isdigit((unsigned char)p[1]) && p[2] == 2) { e = p[1] - '0'; p += 3; }
            else if(*p == 4) return -1;
            else if((uint8_t)*p == 0xe5 && (uint8_t)p[1] >= 0xc2 && (uint8_t)p[1] <= 0xc9) { e = (uint8_t)p[1] - 0xc0; p += 2; }
            cx v = al_parse(in);
            if(!v) return -1;
            v = cas_expand(v);
            if(c_type(v) != C_ADD) { while(in < in + j && q > p) q--; for(int i = 0; i < e; i++) k += snprintf(o + k, 216 - k, "%s", in); continue; }
            while(e-- && n < max) b[n++] = v;
            continue;
        }
        char const *e = cd_next(p);
        int d = 0;
        do { d += *p == 1 ? 2 : *p == 3 || *p == 4 || *p == '(' ? 1 : *p == 2 || *p == ')' ? -1 : 0; e = cd_next(p); while(p < e) o[k++] = *p++; } while(d > 0 && *p);
        if((uint8_t)*p == 0xa9) p++;
    }
    o[k] = 0;
    *m = k ? al_parse(o) : c_int(1);
    return *m ? n : -1;
}
/* every product of two sums, with its sign, one after the other */
static char const *al_prod(cx a, cx b)
{
    cx u[AL_NT], v[AL_NT];
    static char store[2][220];
    static int k;
    int n = al_tl(a, u), m = al_tl(b, v), kn = wn;
    char *keep = wo, *o = store[k ^= 1];
    *o = 0;
    wo = o; wn = 0;
    for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) w_term(c_mul(u[i], v[j]), i || j);
    wo = keep; wn = kn;
    return o;
}
/* a sum of products, as typed, multiplied out with a line for each; 0: can't */
static cx al_expand(char const *cd)
{
    char const *t[10];
    char all[220] = "";
    int sg[10], n = al_split(cd, t, sg, 10), busy = 0;
    cx sum = c_int(0);
    for(int i = 0; i < n; i++) {
        cx b[8], m, v;
        int k = al_brackets(t[i], b, &m, 8);
        if(k < 0) {
            if(!(v = al_parse(t[i]))) return 0;
            v = cas_expand(v);
            if(sg[i] < 0) v = cas_expand(c_neg(v));
        }
        else if(!k) v = sg[i] < 0 ? c_neg(m) : m;
        else {
            v = b[0];
            for(int j = 1; j < k; j++) {
                cx r = cas_expand(c_mul(v, b[j]));
                char const *l = al_prod(v, b[j]), *z = tx(r);
                sci_line("(%s)(%s)=%s", tx(v), tx(b[j]), l);
                if(strcmp(l, z)) sci_line("=%s", z);
                v = r;
            }
            if(sg[i] < 0) m = c_neg(m);
            if(!c_is(m, 1)) {
                cx r = cas_expand(c_mul(m, v));
                sci_line("%s(%s)=%s", c_is(m, -1) ? "-" : tx(m), tx(v), al_prod(m, v));
                v = r;
            }
            busy++;
        }
        sum = c_add(sum, v);
        char const *z = tx(v);
        int o = (int)strlen(all);
        snprintf(all + o, sizeof all - o, "%s%s", o && *z != '-' ? "+" : "", z);
    }
    sum = cas_expand(sum);
    if(cas_error) return 0;
    if(n > 1) { sci_line("Together: %s", all); if(strcmp(all, tx(sum))) sci_line("=%s", tx(sum)); }
    return sum;
}
/* the answer beside the one the question prints (field Q) */
static bool al_shown(cx r, char sym)
{
    cx q = al_in(sym, "Printed answer");
    if(al_bad) return false;
    if(!q) return true;
    bool same = al_zero(c_sub(r, q));
    sci_ans_text("As printed", same ? "yes" : "no");
    if(same) sci_line("=%s, as required", al_sh(sci_alg(sym)));
    return true;
}
#define F_ALG(s, n, p) { s, n, NULL, NULL, SF_ALG | SF_EXACT, .ph = p }
#define AL_SHOW F_ALG('Q', "Show that it is", "(if printed)")
static bool al_need(char sym, char const *what) { return *sci_alg(sym) || sci_fail("Not enough values", what); }

static sci_field_t const exp_f[] = { F_ALG('E', "Expression", NULL), AL_SHOW };
static bool expand_calc(void)
{
    if(!al_start() || !al_need('E', "Type the expression")) return false;
    cx e = al_in('E', "Expression");
    if(!e) return false;
    if(c_type(e) == C_REL) return sci_fail("That is an equation", "Type one side, or use Solve an Equation");
    sci_line("%s", al_sh(sci_alg('E')));
    cx r = al_expand(sci_alg('E'));
    if(!r) return sci_fail("Can't expand this", "Try Algebraic Fractions");
    al_text("Expanded", tx(r));
    return al_shown(r, 'Q');
}

static sci_field_t const fac_f[] = { F_ALG('E', "Expression", NULL) };
/* 2^40-1 with no letter: a difference of two squares */
static bool fac_power(char const *cd)
{
    int a, p, b, n = 0;
    if((sscanf(cd, "%d\4%d\2-%d%n", &a, &p, &b, &n) != 3 && sscanf(cd, "%d\4%d\2\x87%d%n", &a, &p, &b, &n) != 3) || cd[n] || p % 2) return false;
    int r = (int)lround(sqrt(b));
    if(r * r != b) return false;
    sci_line("a\4""2\2-b\4""2\2=(a-b)(a+b)");
    sci_line("%s=(%d\4%d\2)\4""2\2-%d\4""2\2=(%d\4%d\2-%d)(%d\4%d\2+%d)", al_sh(cd), a, p / 2, r, a, p / 2, r, a, p / 2, r);
    char t[60];
    snprintf(t, sizeof t, "(%d\4%d\2-%d)(%d\4%d\2+%d)", a, p / 2, r, a, p / 2, r);
    al_text("Factorised", t);
    double v = pow(a, p / 2);
    if(v < 1e15) { char u[60]; snprintf(u, sizeof u, "%.0f" S_X "%.0f", v - r, v + r); sci_line("=%s", u); }
    if(a % 2 == 0 && r == 1) sci_line("A power of %d is even, so these are odd; they are 2 apart: consecutive odd numbers", a);
    return true;
}
static bool is_square(cx a) { return al_val(c_type(a) == C_MUL ? c_arg(a, 0) : a) >= 0 || (c_type(a) != C_NUM && !(c_type(a) == C_MUL && c_type(c_arg(a, 0)) == C_NUM)); }
static cx al_root_of(cx t)                  /* the root of a term that is a square, else 0 */
{
    int n = c_type(t) == C_MUL ? c_n(t) : 1;
    cx r = c_int(1);
    for(int i = 0; i < n; i++) {
        cx f = c_type(t) == C_MUL ? c_arg(t, i) : t;
        int64_t p, q, e;
        if(c_rational(f, &p, &q)) { cx s = p > 0 ? c_sqrt(f) : 0; if(!s || !c_rational(s, &p, &q)) return 0; r = c_mul(r, s); }
        else if(c_type(f) == C_POW && c_integer(c_arg(f, 1), &e) && e > 0 && e % 2 == 0) r = c_mul(r, c_powi(c_arg(f, 0), (int)e / 2));
        else return 0;
    }
    return r;
}
/* how a sum with no common factor splits, said as it is taught */
static void fac_how(cx p)
{
    cx v[AL_NT], c[3];
    int n = al_tl(p, v), l[6], nl = al_lets(p, l);
    if(n == 2) {
        cx a = al_root_of(v[0]), b = al_root_of(c_neg(v[1]));
        if(a && b && is_square(v[0])) { sci_line("Difference of two squares: %s\4""2\2-%s\4""2\2", al_br(tx(a)), al_br(tx(b))); return; }
    }
    int64_t a, b, k, q;
    if(n == 3 && nl == 1 && cas_poly(p, l[0], c, 2) == 2 && c_rational(c[2], &a, &q) && q == 1 && c_rational(c[1], &b, &q) && q == 1 && c_rational(c[0], &k, &q) && q == 1) {
        double d = sqrt((double)(b * b - 4 * a * k));
        int64_t s = (int64_t)llround((b + d) / 2), r = b - s;
        if(s * r != a * k) return;
        if(a != 1) sci_line("%lld" S_X "%s=%lld", (long long)a, al_br(tx(c[0])), (long long)(a * k));
        sci_line("Two numbers that multiply to %lld and add to %lld: %lld and %lld", (long long)(a * k), (long long)b, (long long)s, (long long)r);
        if(a != 1) {
            cx x = c_sym(l[0]), t1 = c_add(c_mul(c[2], c_powi(x, 2)), c_mul(c_int(s), x)), t2 = c_add(c_mul(c_int(r), x), c[0]);
            char const *z = tx(t2);
            al_down = true;
            sci_line("%s%s%s", tx(t1), *(z = tx(t2)) == '-' ? "" : "+", z);
            al_down = false;
        }
        return;
    }
    if(n >= 4) sci_line("Group the terms that share a bracket");
}
static cx al_factor(cx e)                   /* factorised, its lines; 0: can't */
{
    cx p = cas_expand(e), r = cas_factor_letters(p);
    if(!r || cas_error) return 0;
    cx out = c_int(1), rest = c_int(1);
    int n = c_type(r) == C_MUL ? c_n(r) : 1, br = 0;
    for(int i = 0; i < n; i++) {
        cx f = c_type(r) == C_MUL ? c_arg(r, i) : r, g = c_type(f) == C_POW ? c_arg(f, 0) : f;
        if(c_type(g) == C_ADD) { rest = c_mul(rest, f); br += c_type(f) == C_POW ? 2 : 1; } else out = c_mul(out, f);
    }
    rest = cas_expand(rest);
    if(!c_is(out, 1) && br) sci_line("Common factor %s: %s%s", tx(out), c_is(out, -1) ? "-" : tx(out), al_br(tx(rest)));
    if(br > 1) { fac_how(rest); sci_line("=%s", tx(r)); }
    return r;
}
static bool factor_calc(void)
{
    if(!al_start() || !al_need('E', "Type the expression")) return false;
    char const *cd = sci_alg('E');
    if(fac_power(cd)) return true;
    cx e = al_in('E', "Expression");
    if(!e) return false;
    if(c_type(e) == C_REL) return sci_fail("That is an equation", "Solve an Equation factorises it");
    if(!cas_has_letter(e)) return sci_fail("No letters here", "A number's factors: HCF and LCM, Primes");
    sci_line("%s", al_sh(cd));
    cx r = al_factor(e);
    if(!r) return sci_fail("Can't factorise this", "Only powers with whole numbers");
    if(c_type(r) == C_ADD) { sci_ans_text("It does not factorise", tx(r)); sci_line("No common factor, no difference of two squares, no two numbers that fit"); }
    else al_text("Factorised", tx(r));
    return true;
}

/* top and bottom of a product */
static void al_nd(cx t, cx *n, cx *d)
{
    *n = *d = c_int(1);
    int k = c_type(t) == C_MUL ? c_n(t) : 1;
    for(int i = 0; i < k; i++) {
        cx f = c_type(t) == C_MUL ? c_arg(t, i) : t;
        int64_t p, q, e;
        if(c_rational(f, &p, &q)) { *n = c_mul(*n, c_int(p)); *d = c_mul(*d, c_int(q)); }
        else if(c_type(f) == C_POW && c_rational(c_arg(f, 1), &e, &q) && e < 0) *d = c_mul(*d, c_pow(c_arg(f, 0), c_rat(-e, q)));
        else *n = c_mul(*n, f);
    }
}
/* the same of any expression, whole-number fractions in a sum too */
static void al_frac(cx t, cx *n, cx *d)
{
    t = cas_together(t);
    al_nd(t, n, d);
    if(c_type(*n) != C_ADD) return;
    cx D = al_lcd(*n, c_int(1));
    if(!c_is(D, 1)) { *n = al_times(*n, D); *d = c_mul(*d, D); }
}
static cx al_fac0(cx p) { p = cas_expand(p); cx r = cas_has_letter(p) ? cas_factor_letters(p) : p; return r ? r : p; }
static sci_field_t const frac_f[] = { F_ALG('E', "Expression", NULL), AL_SHOW };
static bool frac_calc(void)
{
    char const *t[6];
    int sg[6];
    if(!al_start() || !al_need('E', "Type the expression")) return false;
    char const *cd = sci_alg('E');
    cx e = al_in('E', "Expression");
    if(!e) return false;
    if(c_type(e) == C_REL) return sci_fail("That is an equation", "Use Solve an Equation");
    sci_line("%s", al_sh(cd));
    char was[220] = "";
    cx one = cas_together(e), n, d;
    al_frac(one, &n, &d);
    int k = al_split(cd, t, sg, 6);
    if(k == 1) {                            /* cancel, multiply, divide */
        cx a, b;
        cx v = al_parse(t[0]);
        al_nd(v, &a, &b);
        cx fa = al_fac0(a), fb = al_fac0(b);
        if(strchr(t[0], '\xb9')) sci_line("Dividing by a fraction: turn it upside down and multiply");
        sci_line("Factorise the top and the bottom:");
        sci_line("=%s", al_fr(fa, fb));
        cx g = cas_exact_div(cas_expand(b), cas_expand(d));
        if(g && !c_is(g, 1) && !c_is(g, -1)) sci_line("Cancel %s:", tx(al_fac0(g)));
    }
    else {
        cx D = c_int(1), top = c_int(0), nn[6], dd[6];
        for(int i = 0; i < k; i++) {
            cx v = al_parse(t[i]);
            if(!v) return al_cant("Expression");
            al_frac(v, &nn[i], &dd[i]);
            if(sg[i] < 0) nn[i] = c_neg(nn[i]);
            /* a denominator that is not factorised hides what is shared: x^2-4 and x+2 */
            cx f = al_fac0(dd[i]);
            cx inv = c_int(1);
            for(int j = 0; j < (c_type(f) == C_MUL ? c_n(f) : 1); j++) inv = c_mul(inv, c_pow(c_type(f) == C_MUL ? c_arg(f, j) : f, c_int(-1)));
            D = al_lcd(inv, D);
        }
        sci_line("Common denominator: %s", tx(D));
        cx Dx = cas_expand(D);
        char up[220] = "";
        for(int i = 0; i < k; i++) {
            cx m = cas_exact_div(Dx, cas_expand(dd[i]));
            if(!m) return sci_fail("Can't do these fractions", NULL);
            cx mf = al_fac0(m), nx = cas_expand(nn[i]);
            int o = (int)strlen(up);
            bool neg = c_type(nx) != C_ADD && t_neg(nx);
            if(neg) nx = c_neg(nx);
            bool minus = neg || (sg[i] < 0 && !neg);
            if(minus && !neg) nx = cas_expand(c_neg(nx));
            char const *a1 = c_is(nx, 1) && !c_is(mf, 1) ? "" : c_type(nx) == C_ADD ? al_br(tx(nx)) : tx(nx), *a2 = c_is(mf, 1) ? "" : c_type(mf) == C_ADD ? al_br(tx(mf)) : tx(mf);
            bool first = !cas_has_letter(mf) || (c_type(mf) != C_ADD && c_type(mf) != C_MUL && c_type(nx) == C_ADD);     /* 4(x-1), x(x-1) */
            snprintf(up + o, sizeof up - o, "%s%s%s%s", minus ? "-" : o ? "+" : "", first ? a2 : a1, first && isdigit((unsigned char)*a1) && *a2 ? S_X : "", first ? a1 : a2);
            top = c_add(top, c_mul(nn[i], m));
        }
        sci_line("=\1%s\2%s\2", up, tx(D));
        sci_line("The top:");
        cx r = al_expand(up);
        if(!r || !al_zero(c_sub(r, top))) return sci_fail("Can't do these fractions", NULL);
        cx f = al_fac0(r);
        snprintf(was, sizeof was, "%s", al_fr(r, D));
        sci_line("=%s", was);
        if(c_cmp(f, r) && !al_zero(c_sub(Dx, cas_expand(d)))) sci_line("=%s", al_fr(f, D));
    }
    n = cas_expand(n); d = cas_expand(d);
    char const *s = c_is(d, 1) ? tx(n) : al_fr(n, d);
    if(strcmp(s, was)) sci_line("=%s", s);
    al_text("One fraction", s);
    if(!c_is(d, 1)) { cx nf = al_fac0(n), df = al_fac0(d); if((c_cmp(nf, n) || c_cmp(df, d)) && (c_type(df) == C_MUL || c_type(nf) == C_MUL || c_type(df) == C_POW || c_type(nf) == C_POW)) al_text("Factorised", al_fr(nf, df)); }
    return al_shown(one, 'Q');
}

//--- Change the subject -------------------------------------------------------------------------------------------------

static int al_occ(cx a, int s)
{
    if(c_type(a) == C_SYM) return c_kind(a) == s;
    int k = 0;
    if(c_type(a) == C_NUM || c_type(a) == C_FLT) return 0;
    for(int i = 0; i < c_n(a); i++) k += al_occ(c_arg(a, i), s);
    return k;
}
static bool al_eqline(cx L, cx R) { sci_line("%s=%s", txj(L), txj(R)); return true; }
/* L=R rearranged to s=...: its lines, the other side in *out (AL_PM in it: both signs) */
static bool al_subject(cx L, cx R, int s, cx *out)
{
    cx L0 = L, R0 = R;
    al_main = s;
    for(int step = 0; step < 16 && !cas_error; step++) {
        if(!al_occ(L, s)) { cx t = L; L = R; R = t; if(!step && al_occ(L, s)) al_eqline(L, R); }
        int in = al_occ(L, s), out_ = al_occ(R, s);
        if(!in) return sci_fail("That letter is not there", "Choose a letter of the formula");
        if(c_type(L) == C_SYM && !out_) break;
        cx D = al_lcd(R, al_lcd(L, c_int(1)));
        if(in == 1 && !out_ && !al_has_sym(D, s)) {     /* undo what was done to it last */
            if(c_type(L) == C_ADD) {
                cx rest = c_int(0), t = 0;
                for(int i = 0; i < c_n(L); i++) if(al_occ(c_arg(L, i), s)) t = c_arg(L, i); else rest = c_add(rest, c_arg(L, i));
                sci_line(c_type(rest) != C_ADD && t_neg(rest) ? "Add %s to both sides:" : "Subtract %s from both sides:", tx(c_type(rest) != C_ADD && t_neg(rest) ? c_neg(rest) : rest));
                L = t; R = c_sub(R, rest);
            }
            else if(c_type(L) == C_MUL) {
                cx k = c_int(1), f = 0, a, b;
                for(int i = 0; i < c_n(L); i++) if(al_occ(c_arg(L, i), s)) f = c_arg(L, i); else k = c_mul(k, c_arg(L, i));
                int64_t p, q;
                if(c_type(f) == C_POW && c_rational(c_arg(f, 1), &p, &q) && p < 0) {        /* it is in the denominator */
                    cx g = c_pow(c_arg(f, 0), c_rat(-p, q));
                    sci_line("Multiply both sides by %s:", tx(g));
                    L = c_mul(R, g); R = k;
                    if(c_type(R) == C_MUL || c_type(k) == C_NUM) { al_nd(k, &a, &b); if(!c_is(b, 1)) { L = c_mul(L, b); R = a; } }
                    if(c_type(L) == C_ADD) L = cas_factor_letters(L);
                }
                else {
                    al_nd(k, &a, &b);
                    if(!c_is(b, 1)) { sci_line("Multiply both sides by %s:", tx(b)); L = c_mul(a, f); R = c_type(R) == C_ADD ? cas_expand(c_mul(R, b)) : c_mul(R, b); }
                    else { sci_line("Divide both sides by %s:", tx(k)); L = f; R = c_div(R, k); }
                }
            }
            else if(c_type(L) == C_POW) {
                int64_t p, q;
                cx b = c_arg(L, 0);
                if(!al_occ(b, s) || !c_rational(c_arg(L, 1), &p, &q)) return sci_fail("Can't rearrange this", "The letter is in a power");
                if(p < 0) { sci_line("Turn both sides upside down:"); R = c_div(c_int(1), R); L = c_pow(b, c_rat(-p, q)); }
                else if(q > 1) { sci_line(q == 2 ? "Square both sides:" : q == 3 ? "Cube both sides:" : "Raise both sides to the power %d:", (int)q); L = c_powi(b, (int)p); R = c_powi(R, (int)q); }
                else {
                    sci_line(p == 2 ? "Square root of both sides:" : p == 3 ? "Cube root of both sides:" : "Take the root, power %d, of both sides:", (int)p);
                    L = b;
                    R = c_pow(c_type(R) == C_ADD ? cas_together(R) : R, c_rat(1, p));
                    if(p % 2 == 0) R = c_mul(c_sym(AL_PM), R);
                }
            }
            else return sci_fail("Can't rearrange this", NULL);
            al_eqline(L, R);
            continue;
        }
        /* the letter is there twice, or on both sides: no fractions, no brackets, all of it on one side */
        if(!c_is(D, 1)) { sci_line("Multiply both sides by %s:", tx(D)); L = al_times(L, D); R = al_times(R, D); al_eqline(L, R); continue; }
        cx l1 = cas_expand(L), r1 = cas_expand(R), c[4];
        int n = cas_poly(cas_expand(c_sub(l1, r1)), s, c, 3);
        if(n < 0) {                         /* a root with the letter in it: square, when it is alone */
            cx a = c_type(L) == C_POW ? L : 0, b = c_type(R) == C_POW ? R : 0;
            int64_t p, q;
            if((a && c_rational(c_arg(a, 1), &p, &q) && q == 2) || (b && c_rational(c_arg(b, 1), &p, &q) && q == 2)) {
                sci_line("Square both sides:");
                L = c_powi(L, 2); R = c_powi(R, 2);
                al_eqline(L, R);
                continue;
            }
            return sci_fail("Can't rearrange this", "The letter is under a root and outside it");
        }
        if(c_cmp(l1, L) || c_cmp(r1, R)) { char const *was = tx(c_rel(R_EQ, L, R)); if(strcmp(was, tx(c_rel(R_EQ, l1, r1)))) { sci_line("Multiply out the brackets:"); al_eqline(l1, r1); } }
        if(n == 0) return sci_fail("That letter cancels", "Choose another letter");
        if(n > 2 || (n == 2 && !c_is(c[1], 0))) return sci_fail("Can't rearrange this", "The letter is there squared and not squared");
        cx a = c[n], b = c_neg(c[0]), pw = c_powi(c_sym(s), n);
        cx v[2][AL_NT];
        int na = al_tl(a, v[0]), nb = al_tl(b, v[1]), neg = 0;
        for(int i = 0; i < na; i++) neg += t_neg(v[0][i]) ? 1 : -1;
        for(int i = 0; i < nb && !c_is(b, 0); i++) neg += t_neg(v[1][i]) ? 1 : -1;
        if(na == 1 ? t_neg(a) : neg > 0) { a = c_neg(a); b = c_neg(b); }
        a = cas_expand(a); b = cas_expand(b);
        sci_line("%s on one side, the rest on the other:", tx(pw));
        al_eqline(cas_expand(c_mul(a, pw)), b);
        if(c_type(a) == C_ADD) { sci_line("Take %s out as a factor:", tx(pw)); sci_line("%s(%s)=%s", tx(pw), tx(a), tx(b)); }
        if(!c_is(a, 1)) { sci_line("Divide both sides by %s:", tx(a)); }
        L = pw;
        R = c_is(a, 1) ? b : c_div(b, a);
        if(!c_is(a, 1)) { char t[220]; snprintf(t, sizeof t, "\1%s\2%s\2", tx(b), tx(a)); sci_line("%s=%s", tx(pw), t); }
        if(!c_is(a, 1) && c_type(a) != C_NUM && cas_exact_div(b, a)) { R = cas_together(R); al_eqline(L, R); }
    }
    if(cas_error || c_type(L) != C_SYM) return sci_fail("Can't rearrange this", NULL);
    /* checked with numbers for the other letters */
    static double const pick[4][6] = { { 1.37, 2.71, 5.3, 3.19, 7.1, 4.3 }, { 9.7, 3.1, 1.9, 2.3, 1.1, 1.7 }, { 0.31, 8.3, 0.7, 5.9, 2.9, 0.9 }, { 23.0, 1.3, 11.9, 0.37, 0.19, 6.1 } };
    int good = 0;
    for(int k = 0; k < 4; k++) for(int g = 1; g >= -1; g -= 2) {
        double sv[S_COUNT];
        for(int i = 0; i < S_COUNT; i++) sv[i] = pick[k][(i * 5 + i / 6) % 6] + 0.01 * i;
        sv[S_PI] = 3.14159265358979; sv[AL_PM] = g;
        double v = cas_eval(R, sv);
        if(!isfinite(v)) continue;
        sv[s] = v;
        double x = cas_eval(L0, sv), y = cas_eval(R0, sv);
        if(isfinite(x) && isfinite(y)) { if(fabs(x - y) < 1e-7 * (1 + fabs(x))) good++; else if(al_has_sym(R, AL_PM) || g > 0) good -= al_has_sym(L0, s) && (al_occ(L0, s) + al_occ(R0, s)) ? 100 : 0; }
    }
    if(good < 1 && good > -100 * 8 && good != 0) good = 0;
    if(good <= 0 && good != 0) return sci_fail("Can't rearrange this", "The answer did not check");
    if(!good) sci_check("Not checked with numbers");
    *out = R;
    return true;
}
static sci_field_t const subj_f[] = { F_ALG('E', "Formula", "(with its = sign)"), F_ALG('L', "Make the subject", "(a letter)") };
static bool subject_calc(void)
{
    if(!al_start() || !al_need('E', "Type the formula") || !al_need('L', "Which letter is to be the subject?")) return false;
    cx e = al_in('E', "Formula"), l = al_in('L', "Make the subject"), r;
    if(!e || !l) return false;
    if(!al_eqn(e, "The formula")) return false;
    if(c_type(l) != C_SYM) return sci_fail("Make the subject", "needs one letter");
    sci_line("%s", al_sh(sci_alg('E')));
    int s = c_kind(l);
    if(!al_subject(c_arg(e, 0), c_arg(e, 1), s, &r)) return false;
    char x[2] = { al_ch(s), 0 };
    al_text(x, txj(r));
    if(al_has_sym(r, AL_PM)) sci_check("A length, a time or a speed: only the + sign");
    return true;
}

//--- Equations ------------------------------------------------------------------------------------------------------------

/* the one letter of an equation (-1: none or more, said why) */
static int al_one(cx e)
{
    int l[6], n = al_lets(e, l);
    if(n == 1) return l[0];
    if(!n) sci_fail("No letter to find", "Type the equation with its letter");
    else sci_fail("More than one letter", "One equation finds one. Or: Change the Subject");
    return -1;
}
static void al_name(char *t, int size, int s, int i, int n) { if(n > 1) snprintf(t, size, "%c, %s", al_ch(s), i == 0 ? "1st" : i == 1 ? "2nd" : i == 2 ? "3rd" : "next"); else snprintf(t, size, "%c", al_ch(s)); }
/* the roots found, as answers; pos: only the ones above 0 */
static bool al_roots(int s, bool pos)
{
    char t[16];
    int n = 0, k = 0;
    for(int i = 0; i < al_nr; i++) n += !pos || al_val(al_r[i]) > 0;
    if(!n) return sci_fail("No positive solution", "Look at the working, or choose any number");
    for(int i = 0; i < al_nr; i++) {
        if(pos && al_val(al_r[i]) <= 0) { sci_line("%c=%s can't be: it must be more than 0", al_ch(s), al_dec ? sci_n(al_val(al_r[i]), -6) : tx(al_r[i])); continue; }
        al_name(t, sizeof t, s, k++, n);
        al_ans(t, al_r[i]);
    }
    return true;
}
static bool al_none(int k, int s)           /* what al_solve said when there is no list of roots */
{
    (void)s;
    if(k < 0) return false;
    sci_ans_text("Solutions", k == 2 ? "every value" : "none");
    return true;
}
static sci_field_t const eq_f[] = {
    F_ALG('E', "Equation", NULL),
    { 'M', "Method", .opts = "Choose for me|Factorise|Quadratic formula|Completing the square" },
    { 'P', "The answer is", .opts = "Any number|Positive (a length)" },
    F_ALG('W', "Then work out", "(empty: nothing)"),
};
static bool eq_calc(void)
{
    if(!al_start() || !al_need('E', "Type the equation")) return false;
    cx e = al_in('E', "Equation");
    if(!e || !al_eqn(e, "The equation")) return false;
    int s = al_one(e);
    if(s < 0) return false;
    int k = al_solve_eq(e, sci_alg('E'), s, sci_opt('M'));
    if(k != 1) return al_none(k, s);
    if(!al_roots(s, sci_opt('P'))) return false;
    for(int i = 0; i < al_nr; i++) if(!sci_opt('P') || al_val(al_r[i]) > 0) { al_then('W', s, al_r[i], "Then"); if(al_bad) return false; }
    /* (d +- root e)/f, as some questions ask */
    int64_t p, q, d, z, h;
    cx mid = al_nr == 2 ? cas_expand(c_div(c_add(al_r[0], al_r[1]), c_int(2))) : 0;
    if(!mid || c_rational(al_r[0], &p, &q) || !c_rational(mid, &d, &z)) return true;
    cx v = cas_expand(c_powi(c_sub(al_r[0], mid), 2));
    if(!c_rational(v, &p, &q)) return true;
    for(int64_t f = z; f < 1000; f += z) if(p * f * f % q == 0) {
        h = p * f * f / q;
        sci_line("As \1d\xe5\xbe\3""e\2\2""f\2: d=%lld, e=%lld, f=%lld", (long long)(d * f / z), (long long)h, (long long)f);
        break;
    }
    return true;
}

/* two linear equations a x + b y = c: elimination */
static bool lin2(cx const *e, int x, int y, cx *vx, cx *vy, char const *n1, char const *n2, char const *const *typed)
{
    cx a[2], b[2], c[2];
    char const *nm[2] = { n1, n2 };
    int m = al_main;
    for(int i = 0; i < 2; i++) {
        cx D = al_lcd(e[i], c_int(1)), P = al_times(c_sub(c_arg(e[i], 0), c_arg(e[i], 1)), al_lcd(c_sub(c_arg(e[i], 0), c_arg(e[i], 1)), c_int(1))), k[2], z[2];
        (void)D;
        if(cas_poly(P, x, k, 1) < 0 || cas_poly(k[0], y, z, 1) < 0) return false;
        a[i] = cas_poly(P, x, k, 1) == 1 ? k[1] : c_int(0);
        cx r = k[0];
        b[i] = cas_poly(r, y, z, 1) == 1 ? z[1] : c_int(0);
        c[i] = c_neg(z[0]);
        if(isnan(al_val(a[i])) || isnan(al_val(b[i])) || isnan(al_val(c[i]))) return false;
        cx L = c_add(c_mul(a[i], c_sym(x)), c_mul(b[i], c_sym(y)));
        char o[120];
        snprintf(o, sizeof o, "%s=%s", tx(L), tx(c[i]));
        if(!typed || strcmp(o, typed[i])) sci_line("%s: %s", nm[i], o);
    }
    cx det = c_sub(c_mul(a[0], b[1]), c_mul(a[1], b[0]));
    if(c_is(det, 0)) return sci_fail("No single solution", "The two lines are parallel, or the same");
    *vx = c_div(c_sub(c_mul(c[0], b[1]), c_mul(c[1], b[0])), det);
    *vy = c_div(c_sub(c_mul(a[0], c[1]), c_mul(a[1], c[0])), det);
    /* the letter that needs the smaller multipliers goes */
    if(!c_is(a[0], 0) && !c_is(a[1], 0) && !c_is(b[0], 0) && !c_is(b[1], 0)) {
        double A = fabs(al_val(c_mul(a[0], a[1]))), B = fabs(al_val(c_mul(b[0], b[1])));
        if(fabs(al_val(a[0])) == fabs(al_val(a[1]))) A = 0;
        if(fabs(al_val(b[0])) == fabs(al_val(b[1]))) B = 0;
        bool gx = A < B;
        cx *g = gx ? a : b;
        int64_t p = llabs((int64_t)al_val(g[0])), q = llabs((int64_t)al_val(g[1])), u = p, v = q;
        while(v) { int64_t r = u % v; u = v; v = r; }
        if(!u) u = 1;
        cx f[2] = { c_int(q / u), c_int(p / u) }, L[2], R[2];
        for(int i = 0; i < 2; i++) {
            L[i] = cas_expand(c_mul(f[i], c_add(c_mul(a[i], c_sym(x)), c_mul(b[i], c_sym(y)))));
            R[i] = cas_expand(c_mul(f[i], c[i]));
            if(!c_is(f[i], 1)) sci_line("%s" S_X "%s: %s=%s", nm[i], tx(f[i]), tx(L[i]), tx(R[i]));
        }
        bool add = (al_val(g[0]) < 0) != (al_val(g[1]) < 0);
        sci_line("%s: %s=%s", add ? "Add them" : "Subtract them", tx(cas_expand(add ? c_add(L[0], L[1]) : c_sub(L[0], L[1]))), tx(cas_expand(add ? c_add(R[0], R[1]) : c_sub(R[0], R[1]))));
        int s1 = gx ? y : x, s2 = gx ? x : y;
        cx v1 = gx ? *vy : *vx, v2 = gx ? *vx : *vy, k1 = gx ? a[0] : b[0], o1 = gx ? b[0] : a[0];
        sci_line("%c=%s", al_ch(s1), tx(v1));
        cx t = c_mul(k1, c_sym(s2));
        char const *pt = tx(c_mul(o1, v1));
        sci_line("Put it into %s: %s%s%s=%s", n1, tx(t), *pt == '-' ? "" : "+", pt, tx(c[0]));
        sci_line("%c=%s", al_ch(s2), tx(v2));
    }
    else { sci_line("%c=%s", al_ch(x), tx(*vx)); sci_line("%c=%s", al_ch(y), tx(*vy)); }
    al_main = m;
    return true;
}
static int al_deg2(cx e, int x, int y)      /* the greatest total degree of a polynomial in two letters, -1: none */
{
    cx P = cas_expand(c_sub(c_arg(e, 0), c_arg(e, 1))), a[5], b[5];
    int d = 0, n = cas_poly(P, x, a, 4);
    if(n < 0) return -1;
    for(int i = 0; i <= n; i++) {
        if(c_is(a[i], 0)) continue;
        int m = cas_poly(a[i], y, b, 4);
        if(m < 0) return -1;
        if(m + i > d) d = m + i;
    }
    return d;
}
static sci_field_t const sim_f[] = {
    F_ALG('E', "Equation 1", NULL), F_ALG('F', "Equation 2", NULL), F_ALG('X', "Both true at x", "(if the question says)"),
};
static bool sim_calc(void)
{
    if(!al_start() || !al_need('E', "Type both equations") || !al_need('F', "Type both equations")) return false;
    cx e[2] = { al_in('E', "Equation 1"), 0 }, at;
    if(!e[0] || !al_eqn(e[0], "Equation 1") || !(e[1] = al_in('F', "Equation 2")) || !al_eqn(e[1], "Equation 2")) return false;
    char const *cd[2] = { sci_alg('E'), sci_alg('F') };
    sci_line("(1) %s", al_sh(cd[0]));
    sci_line("(2) %s", al_sh(cd[1]));
    if((at = al_in('X', "Both true at x"))) {
        cx y[2];
        for(int i = 0; i < 2; i++) {
            if(c_type(c_arg(e[i], 0)) != C_SYM || c_kind(c_arg(e[i], 0)) != 'Y' - 'A') return sci_fail("Can't do these at one x", "Type both as y=...");
            y[i] = cas_expand(cas_subst(c_arg(e[i], 1), AL_X, at));
            sci_line("(%d) at x=%s: %s=%s", i + 1, tx(at), al_put(cd[i], 'x', al_br(tx(at))), tx(y[i]));
        }
        sci_line("The y is the same: %s=%s", tx(y[0]), tx(y[1]));
        cx P = cas_expand(c_sub(y[1], y[0])), v[AL_NT], l = c_int(0), k = c_int(0);
        int n = al_tl(P, v), lt[6], nl = al_lets(P, lt);
        for(int i = 0; i < n; i++) if(cas_has_letter(v[i])) l = c_add(l, v[i]); else k = c_sub(k, v[i]);
        if(!nl) return sci_fail("Nothing to find", "Solve them without an x");
        cx ls = c_type(l) == C_ADD ? c_arg(l, 0) : l;
        if(t_neg(ls) && (c_type(l) != C_ADD || t_neg(c_arg(l, 1)))) { l = c_neg(l); k = c_neg(k); }
        sci_line("%s=%s", tx(l), tx(k));
        al_ans(sci_flat(tx(l)), k);
        return true;
    }
    int l[6], n = 0;
    for(int s = 0; s < S_PI; s++) if((al_has_sym(e[0], s) || al_has_sym(e[1], s)) && n < 6) l[n++] = s;
    if(n > 1 && l[1] == AL_X) { int t = l[0]; l[0] = l[1]; l[1] = t; }
    if(n != 2) return sci_fail(n < 2 ? "Only one letter" : "Too many letters", n < 2 ? "Use Solve an Equation" : "Two equations find two letters");
    int d0 = al_deg2(e[0], l[0], l[1]), d1 = al_deg2(e[1], l[0], l[1]);
    if(d0 < 0 || d1 < 0) {
        cx x = 0;
        for(int i = 0; i < 2; i++) { x = al_lcd(e[i], c_int(1)); if(cas_has_letter(x)) return sci_fail("A letter in a denominator", "Multiply it out first"); }
        return sci_fail("Can't solve these", "Only lines and curves with squares");
    }
    if(d0 == 1 && d1 == 1) {
        cx x, y;
        char ty[2][120];
        for(int i = 0; i < 2; i++) snprintf(ty[i], sizeof ty[0], "%s", al_sh(cd[i]));
        if(!lin2(e, l[0], l[1], &x, &y, "(1)", "(2)", (char const *[]){ ty[0], ty[1] })) return sci_failed() ? false : sci_fail("Can't solve these", NULL);
        char t[2] = { al_ch(l[0]), 0 };
        al_ans(t, x);
        t[0] = al_ch(l[1]);
        al_ans(t, y);
        return true;
    }
    /* a letter alone in one (the line first), put into the other */
    int from = -1, v = 0;
    cx ex = 0;
    for(int pass = 0; pass < 3 && !ex; pass++) for(int i = 0; i < 2 && !ex; i++) for(int j = 1; j >= 0 && !ex; j--) {
        if((i ? d1 : d0) != 1 && pass < 2) continue;
        cx c[2], P = cas_expand(c_sub(c_arg(e[i], 0), c_arg(e[i], 1)));
        if(cas_poly(P, l[j], c, 1) != 1 || cas_has_letter(c[1])) continue;
        if(!pass && !c_is(c[1], 1) && !c_is(c[1], -1)) continue;
        ex = cas_expand(c_neg(c_div(c[0], c[1]))); from = i; v = l[j];
    }
    if(!ex) return sci_fail("Can't solve these", "One of them must be a line");
    int u = v == l[0] ? l[1] : l[0], o = 1 - from;
    al_main = u;
    sci_line("From (%d): %c=%s", from + 1, al_ch(v), txj(ex));
    cx L = cas_subst(c_arg(e[o], 0), v, ex), R = cas_subst(c_arg(e[o], 1), v, ex);
    sci_line("Put it into (%d): %s", o + 1, al_put(cd[o], al_ch(v), al_br(txj(ex))));
    int k = al_solve(cas_expand(L), cas_expand(R), u, HOW_AUTO);
    if(k < 0) return false;
    if(k != 1) { if(k == 0) sci_line("The line and the curve do not meet"); return al_none(k, u); }
    for(int i = 0; i < al_nr; i++) {
        cx w1 = cas_simplify(cas_subst(ex, u, al_r[i]));
        char t[24], a[80];
        int64_t p, q;
        bool rat = c_rational(al_r[i], &p, &q);
        sci_line("%c=%s: %c=%s=%s", al_ch(u), rat ? tx(al_r[i]) : sci_n(al_val(al_r[i]), -6), al_ch(v), rat ? al_put(txj(ex), al_ch(u), al_br(tx(al_r[i]))) : txj(ex), rat ? tx(w1) : sci_n(al_val(w1), -6));
        snprintf(t, sizeof t, al_nr > 1 ? "%s solution" : "Solution", i ? "2nd" : "1st");
        if(rat) { snprintf(a, sizeof a, "%c=%s, %c=%s", al_ch(u), tx(al_r[i]), al_ch(v), tx(w1)); al_text(t, a); }
        else { snprintf(t, sizeof t, "%s: %c", i ? "2nd" : "1st", al_ch(u)); sci_ans(t, al_val(al_r[i]), "", 0); snprintf(t, sizeof t, "%s: %c", i ? "2nd" : "1st", al_ch(v)); sci_ans(t, al_val(w1), "", 0); }
    }
    return true;
}

//--- Inequalities -----------------------------------------------------------------------------------------------------------

typedef struct { cx lo, hi; bool lo_in, hi_in; } iv_t;      /* lo, hi 0: no end */
static double iv_lo(iv_t const *i) { return i->lo ? al_val(i->lo) : -INFINITY; }
static double iv_hi(iv_t const *i) { return i->hi ? al_val(i->hi) : INFINITY; }
static iv_t gr[8];                          /* for the number line */
static int ngr;
static char const *iv_text(iv_t const *i, char x)
{
    char *o = al_new();
    if(i->lo && i->hi && !c_cmp(i->lo, i->hi)) snprintf(o, 218, "%c=%s", x, tx(i->lo));
    else if(i->lo && i->hi) snprintf(o, 218, "%s%s%c%s%s", tx(i->lo), i->lo_in ? "\x10" : "<", x, i->hi_in ? "\x10" : "<", tx(i->hi));
    else if(i->lo) snprintf(o, 218, "%c%s%s", x, i->lo_in ? "\x12" : ">", tx(i->lo));
    else if(i->hi) snprintf(o, 218, "%c%s%s", x, i->hi_in ? "\x10" : "<", tx(i->hi));
    else snprintf(o, 218, "every %c", x);
    return o;
}
static char const *iv_all(iv_t const *v, int n, char x)
{
    char *o = al_new();
    for(int i = 0; i < n; i++) { int k = (int)strlen(o); snprintf(o + k, 218 - k, "%s%s", i ? " or " : "", iv_text(&v[i], x)); }
    return o;
}
/* a typed inequality as its two-sided parts: "-2<3x+1<=7" is two */
static int in_rels(char const *cd, char const **part, int *rel, int max)
{
    static char store[8][100];
    static int k;
    int n = 0, d = 0, j = 0;
    char *o = store[k = (k + 1) & 7];
    for(char const *p = cd; ; ) {
        int r = *p == '<' ? R_LT : *p == '>' ? R_GT : *p == 0x10 ? R_LE : *p == 0x12 ? R_GE : *p == '=' ? R_EQ : -1;
        if(!*p || (r >= 0 && !d)) {
            o[j] = 0;
            part[n] = o;
            if(!*p) return n;
            if(n == max) return -1;
            rel[n++] = r;
            o = store[k = (k + 1) & 7]; j = 0; p++;
            continue;
        }
        char const *e = cd_next(p);
        d += *p == '(' || *p == 3 || *p == 4 ? 1 : *p == 1 ? 2 : *p == ')' || *p == 2 ? -1 : 0;
        while(p < e && j < 98) o[j++] = *p++;
    }
}
static int flip(int r) { return r == R_LT ? R_GT : r == R_GT ? R_LT : r == R_LE ? R_GE : r == R_GE ? R_LE : r; }
static char const *rl(int r) { return r == R_LT ? "<" : r == R_GT ? ">" : r == R_LE ? "\x10" : r == R_GE ? "\x12" : "="; }
/* L rel R in s: where it is true; the count, -1: can't */
static int in_solve(cx L, int rel, cx R, int s, iv_t *out)
{
    char x = al_ch(s);
    al_main = s;
    cx D = al_lcd(R, al_lcd(L, c_int(1))), c[4];
    if(cas_has_letter(D)) { sci_fail("Can't solve this one", "The letter is in a denominator"); return -1; }
    char const *was = tx(c_rel(rel, L, R)), *now;
    if(!c_is(D, 1)) sci_line("Multiply both sides by %s:", tx(D));
    L = al_times(L, D); R = al_times(R, D);
    now = tx(c_rel(rel, L, R));
    if(strcmp(now, was)) sci_line("%s", now);
    cx P = cas_expand(c_sub(L, R));
    int n = cas_poly(P, s, c, 3);
    for(int i = 0; i <= n; i++) if(isnan(al_val(c[i]))) n = -1;
    if(n < 0 || n > 2) { sci_fail("Can't solve this one", "One letter, and at most its square"); return -1; }
    if(n == 0) {
        double d = al_val(P);
        bool yes = rel == R_LT ? d < 0 : rel == R_GT ? d > 0 : rel == R_LE ? d <= 0 : d >= 0;
        if(yes) out[0] = (iv_t){ 0 };
        return yes;
    }
    if(n == 1) {
        cx a = c[1], b = c_neg(c[0]);
        bool neg = al_val(a) < 0, both = al_has_sym(R, s) && !al_has_sym(L, s);
        if(neg && both) { a = c_neg(a); b = c_neg(b); rel = flip(rel); neg = false; }       /* 7<2x: read from the right */
        now = tx(c_rel(rel, c_mul(a, c_sym(s)), b));
        if(strcmp(now, was)) sci_line("%s", now);
        if(!c_is(a, 1)) { if(neg) { rel = flip(rel); sci_line("Divide by %s: a minus turns the sign round", tx(a)); } b = c_div(b, a); sci_line("%c%s%s", x, rl(rel), tx(b)); }
        bool in = rel == R_LE || rel == R_GE;
        out[0] = rel == R_LT || rel == R_LE ? (iv_t){ 0, b, false, in } : (iv_t){ b, 0, in, false };
        return 1;
    }
    if(al_val(c[2]) < 0) { P = c_neg(P); rel = flip(rel); for(int i = 0; i < 3; i++) c[i] = c_neg(c[i]); }
    P = cas_expand(P);
    now = tx(c_rel(rel, P, c_int(0)));
    if(strcmp(now, was)) sci_line("%s", now);
    sci_line("First where it is 0:");
    al_nr = 0;
    bool real = al_quad(c, s, HOW_AUTO), out_side = rel == R_GT || rel == R_GE, in = rel == R_GE || rel == R_LE;
    if(!real) { sci_line("The curve never meets 0: it is always above"); if(out_side) out[0] = (iv_t){ 0 }; return out_side; }
    if(al_nr == 1) {
        if(rel == R_GE) { out[0] = (iv_t){ 0 }; return 1; }
        if(rel == R_LT) return 0;
        if(rel == R_LE) { out[0] = (iv_t){ al_r[0], al_r[0], true, true }; return 1; }
        out[0] = (iv_t){ 0, al_r[0], false, false }; out[1] = (iv_t){ al_r[0], 0, false, false };
        return 2;
    }
    cx a = al_r[0], b = al_r[1];
    if(al_val(a) > al_val(b)) { cx t = a; a = b; b = t; }
    sci_line(out_side ? "The curve is a U: above 0 outside the two values" : "The curve is a U: below 0 between the two values");
    if(!out_side) { out[0] = (iv_t){ a, b, in, in }; return 1; }
    out[0] = (iv_t){ 0, a, false, in }; out[1] = (iv_t){ b, 0, in, false };
    return 2;
}
static int iv_and(iv_t const *a, int na, iv_t const *b, int nb, iv_t *out)
{
    int n = 0;
    for(int i = 0; i < na; i++) for(int j = 0; j < nb && n < 6; j++) {
        double l1 = iv_lo(&a[i]), l2 = iv_lo(&b[j]), h1 = iv_hi(&a[i]), h2 = iv_hi(&b[j]);
        iv_t r;
        r.lo = l1 >= l2 ? a[i].lo : b[j].lo; r.lo_in = l1 > l2 ? a[i].lo_in : l1 < l2 ? b[j].lo_in : a[i].lo_in && b[j].lo_in;
        r.hi = h1 <= h2 ? a[i].hi : b[j].hi; r.hi_in = h1 < h2 ? a[i].hi_in : h1 > h2 ? b[j].hi_in : a[i].hi_in && b[j].hi_in;
        double l = iv_lo(&r), h = iv_hi(&r);
        if(l < h || (l == h && r.lo_in && r.hi_in)) out[n++] = r;
    }
    return n;
}
static sci_field_t const in_f[] = {
    F_ALG('E', "Inequality", "(TOOLS has < \x10 > \x12)"), F_ALG('F', "And a 2nd one", "(empty: only one)"),
    { 'W', "The letter is", .opts = "Any number|A whole number" },
};
static bool in_calc(void)
{
    if(!al_start() || !al_need('E', "Type the inequality")) return false;
    iv_t v[8] = { { 0 } };
    int nv = 1, s = -1;
    ngr = 0;
    for(int k = 0; k < 2; k++) {
        char const *cd = sci_alg(k ? 'F' : 'E'), *pt[4];
        int rel[3], n;
        if(!*cd) continue;
        cx a[4];
        n = in_rels(cd, pt, rel, 3);
        if(n < 1 || rel[0] == R_EQ) return sci_fail(k ? "And a 2nd one" : "Inequality", "needs a sign < or >: TOOLS has them");
        if(strchr(cd, '.')) al_dec = true;
        sci_line("%s", al_sh(cd));
        for(int i = 0; i <= n; i++) {
            if(!(a[i] = al_parse(pt[i]))) return al_cant(k ? "And a 2nd one" : "Inequality");
            int l[6], c = al_lets(a[i], l);
            for(int j = 0; j < c; j++) { if(s >= 0 && l[j] != s) return sci_fail("Two letters", "For x and y together: Region of Inequalities"); s = l[j]; }
        }
        if(s < 0) return sci_fail("No letter to find", NULL);
        for(int i = 0; i < n; i++) {
            iv_t o[4], z[8];
            if(n > 1 && !(c_type(a[i]) == C_SYM || c_type(a[i + 1]) == C_SYM)) sci_line("%s%s%s:", tx(a[i]), rl(rel[i]), tx(a[i + 1]));
            int m = in_solve(a[i], rel[i], a[i + 1], s, o);
            if(m < 0) return false;
            nv = iv_and(v, nv, o, m, z);
            memcpy(v, z, sizeof v);
        }
    }
    char x = al_ch(s);
    if(!nv) { sci_ans_text("Solutions", "none"); return true; }
    char const *all = iv_all(v, nv, x);
    sci_line("So %s", all);
    al_text("Solution", all);
    memcpy(gr, v, sizeof gr);
    ngr = nv;
    if(sci_opt('W')) {
        char t[60] = "";
        double lo = iv_lo(&v[0]), hi = iv_hi(&v[nv - 1]);
        if(nv > 1 || (isinf(lo) && isinf(hi))) sci_ans_text("Whole numbers", "no first or last");
        else {
            double a = ceil(lo - 1e-9), b = floor(hi + 1e-9);
            if(!v[0].lo_in && fabs(a - lo) < 1e-9) a++;
            if(!v[0].hi_in && fabs(b - hi) < 1e-9) b--;
            if(a > b) sci_ans_text("Whole numbers", "none");
            else {
                if(isinf(a)) snprintf(t, sizeof t, "%.0f, %.0f, %.0f, ... (down)", b, b - 1, b - 2);
                else if(isinf(b)) snprintf(t, sizeof t, "%.0f, %.0f, %.0f, ... (up)", a, a + 1, a + 2);
                else for(double q = a; q <= b; q++) {
                    int o = (int)strlen(t);
                    if(o > 44) { snprintf(t, sizeof t, "%.0f, %.0f, ..., %.0f", a, a + 1, b); break; }
                    snprintf(t + o, sizeof t - o, "%s%.0f", o ? ", " : "", q);
                }
                sci_ans_text("Whole numbers", t);
                if(!isinf(a)) sci_ans("Smallest", a, "", SCI_PLAIN);
                if(!isinf(b)) sci_ans("Greatest", b, "", SCI_PLAIN);
            }
        }
    }
    for(int i = 0; i < nv; i++) {
        iv_t const *g = &v[i];
        char const *a = g->lo_in ? "filled" : "open", *b = g->hi_in ? "filled" : "open";
        if(g->lo && g->hi) sci_line("Number line: %s circle at %s, %s circle at %s, a line between", a, tx(g->lo), b, tx(g->hi));
        else if(g->lo || g->hi) sci_line("Number line: %s circle at %s, an arrow to the %s", g->lo ? a : b, tx(g->lo ? g->lo : g->hi), g->lo ? "right" : "left");
    }
    return true;
}
static void in_graph(void)                  /* the number line */
{
    double a = INFINITY, b = -INFINITY;
    for(int i = 0; i < ngr; i++) for(int e = 0; e < 2; e++) { double z = e ? iv_hi(&gr[i]) : iv_lo(&gr[i]); if(isfinite(z)) { a = fmin(a, z); b = fmax(b, z); } }
    if(!isfinite(a)) a = b = 0;
    double m = fmax(3, (b - a) * 0.4);
    a = floor(a - m); b = ceil(b + m);
    double st = b - a > 60 ? 20 : b - a > 24 ? 5 : b - a > 14 ? 2 : 1;
    sci_axes(a, b, 0, 1, NULL, NULL);
    sci_plot(a, 0.4, b, 0.4, 0);
    for(double x = ceil(a / st) * st; x <= b; x += st) { sci_plot(x, 0.37, x, 0.43, 0); sci_note_at(x - (b - a) * 0.03, 0.27, sci_n(x, -8)); }
    for(int i = 0; i < ngr; i++) {
        double l = iv_lo(&gr[i]), h = iv_hi(&gr[i]);
        double x0 = isfinite(l) ? l : a, x1 = isfinite(h) ? h : b;
        for(int k = -1; k < 2; k++) sci_plot(x0, 0.6 + k * 0.006, x1, 0.6 + k * 0.006, 0x001f);
        if(!isfinite(l)) { sci_plot(a, 0.6, a + (b - a) * 0.03, 0.65, 0x001f); sci_plot(a, 0.6, a + (b - a) * 0.03, 0.55, 0x001f); }
        if(!isfinite(h)) { sci_plot(b, 0.6, b - (b - a) * 0.03, 0.65, 0x001f); sci_plot(b, 0.6, b - (b - a) * 0.03, 0.55, 0x001f); }
        if(isfinite(l)) sci_ring(l, 0.6, gr[i].lo_in);
        if(isfinite(h)) sci_ring(h, 0.6, gr[i].hi_in);
    }
}

/* up to four inequalities in x and y */
static sci_field_t const reg_f[] = { F_ALG('A', "1st inequality", "(TOOLS has < \x10 > \x12)"), F_ALG('B', "2nd", NULL), F_ALG('C', "3rd", "(empty: none)"), F_ALG('D', "4th", "(empty: none)") };
static struct { double a, b, c; bool dash; } rg[6];         /* a x + b y <= c */
static int nrg;
static bool rg_in(double x, double y, int but) { for(int i = 0; i < nrg; i++) if(i != but && rg[i].a * x + rg[i].b * y > rg[i].c + 1e-9) return false; return true; }
static bool reg_calc(void)
{
    if(!al_start() || !al_need('A', "Type the inequalities")) return false;
    nrg = 0;
    for(int k = 0; k < 4; k++) {
        char const *cd = sci_alg("ABCD"[k]), *pt[4];
        int rel[3], n;
        if(!*cd) continue;
        n = in_rels(cd, pt, rel, 3);
        if(n < 1 || rel[0] == R_EQ) return sci_fail(reg_f[k].name, "needs a sign < or >: TOOLS has them");
        for(int i = 0; i < n && nrg < 6; i++) {
            cx L = al_parse(pt[i]), R = al_parse(pt[i + 1]), P, a[2], b[2], c;
            if(!L || !R) return al_cant(reg_f[k].name);
            P = cas_expand(c_sub(L, R));
            if(cas_poly(P, AL_X, a, 1) < 0 || cas_poly(a[0], 'Y' - 'A', b, 1) < 0) return sci_fail(reg_f[k].name, "must be a line in x and y");
            cx ax = cas_poly(P, AL_X, a, 1) == 1 ? a[1] : c_int(0), by = cas_poly(a[0], 'Y' - 'A', b, 1) == 1 ? b[1] : c_int(0);
            c = c_neg(b[0]);
            double x = al_val(ax), y = al_val(by), z = al_val(c);
            if(isnan(x + y + z) || (!x && !y)) return sci_fail(reg_f[k].name, "must be a line in x and y");
            int r = rel[i];
            bool dash = r == R_LT || r == R_GT;
            sci_line("%s%s%s: %s line %s", al_sh(pt[i]), rl(r), al_sh(pt[i + 1]), dash ? "dashed" : "solid", txd(c_rel(R_EQ, L, R)));
            if(x && y) {
                double y0 = z / y, x0 = z / x;
                if(z) sci_line("through (0, %s) and (%s, 0)", sci_n(y0, -5), sci_n(x0, -5)); else sci_line("through (0, 0) and (%s, %s)", sci_n(fabs(y), -5), sci_n(y > 0 ? -x : x, -5));
            }
            else sci_line(x ? "upright, through (%s, 0)" : "level, through (0, %s)", sci_n(z / (x ? x : y), -5));
            bool le = r == R_LT || r == R_LE;
            if(y) sci_line("Keep the side %s it", (y > 0) == le ? "below" : "above"); else sci_line("Keep the side to the %s of it", (x > 0) == le ? "left" : "right");
            rg[nrg].a = le ? x : -x; rg[nrg].b = le ? y : -y; rg[nrg].c = le ? z : -z; rg[nrg++].dash = dash;
        }
    }
    int n = 0;
    char t[24];
    for(int i = 0; i < nrg; i++) for(int j = i + 1; j < nrg && n < 8; j++) {
        double d = rg[i].a * rg[j].b - rg[j].a * rg[i].b;
        if(fabs(d) < 1e-12) continue;
        double x = (rg[i].c * rg[j].b - rg[j].c * rg[i].b) / d, y = (rg[i].a * rg[j].c - rg[j].a * rg[i].c) / d;
        if(!rg_in(x, y, -1)) continue;
        char p[44];
        snprintf(p, sizeof p, "(%s, %s)", sci_n(x + 0.0, -5), sci_n(y + 0.0, -5));
        snprintf(t, sizeof t, "Corner %d of R", ++n);
        sci_ans_text(t, p);
    }
    if(!n) sci_ans_text("Region R", "no corners");
    sci_line("R is where every one is true. TOOLS > Graph draws it");
    return true;
}
static void reg_graph(void)
{
    double m = 5;
    for(int i = 0; i < nrg; i++) for(int j = i + 1; j < nrg; j++) {
        double d = rg[i].a * rg[j].b - rg[j].a * rg[i].b;
        if(fabs(d) > 1e-12) { double x = fabs((rg[i].c * rg[j].b - rg[j].c * rg[i].b) / d), y = fabs((rg[i].a * rg[j].c - rg[j].a * rg[i].c) / d); if(x < 100 && y < 100 && rg_in(x, y, -1)) m = fmax(m, fmax(x, y) + 2); }
    }
    for(int i = 0; i < nrg; i++) if(!rg[i].a || !rg[i].b) { double z = fabs(rg[i].c / (rg[i].a ? rg[i].a : rg[i].b)) + 1; if(z < 100) m = fmax(m, z); }
    m = ceil(m);
    sci_axes(-m, m, -m, m, "x", "y");
    sci_plot(0, -m, 0, m, 0x7bef); sci_plot(-m, 0, m, 0, 0x7bef);
    for(int i = -36; i <= 36; i++) for(int j = -22; j <= 22; j++) if(rg_in(i * m / 36.5, j * m / 22.5, -1)) sci_plot(i * m / 36.5, j * m / 22.5, i * m / 36.5 + m / 90, j * m / 22.5, 0x001f);
    for(int i = 0; i < nrg; i++) for(int k = 0; k < 40; k++) {
        if(rg[i].dash && k % 2) continue;
        double u = -m + k * m / 20, v = u + m / 20, a = rg[i].a, b = rg[i].b, c = rg[i].c;
        double p[4] = { u, (c - a * u) / b, v, (c - a * v) / b };
        if(!b || fabs(a) > fabs(b)) { p[1] = u; p[0] = (c - b * u) / a; p[3] = v; p[2] = (c - b * v) / a; }
        if(fabs(p[0]) <= m && fabs(p[1]) <= m && fabs(p[2]) <= m && fabs(p[3]) <= m) sci_plot(p[0], p[1], p[2], p[3], 0);
    }
    for(int i = 0; i < nrg; i++) for(int j = i + 1; j < nrg; j++) {
        double d = rg[i].a * rg[j].b - rg[j].a * rg[i].b, x, y;
        if(fabs(d) < 1e-12) continue;
        x = (rg[i].c * rg[j].b - rg[j].c * rg[i].b) / d; y = (rg[i].a * rg[j].c - rg[j].a * rg[i].c) / d;
        if(rg_in(x, y, -1) && fabs(x) <= m && fabs(y) <= m) sci_dot(x, y, 0);
    }
}

//--- Identity ----------------------------------------------------------------------------------------------------------------

static sci_field_t const id_f[] = { F_ALG('E', "Left side", NULL), F_ALG('F', "Right side", NULL) };
static bool id_calc(void)
{
    if(!al_start() || !al_need('E', "Type both sides") || !al_need('F', "Type both sides")) return false;
    cx a = al_in('E', "Left side"), b = al_in('F', "Right side");
    if(!a || !b) return false;
    if(c_type(a) == C_REL || c_type(b) == C_REL) return sci_fail("One side in each row", "Leave the = sign out");
    al_main = AL_X;
    sci_line("%s = %s", al_sh(sci_alg('E')), al_sh(sci_alg('F')));
    cx D = al_lcd(b, al_lcd(a, c_int(1)));
    cx p = al_times(a, D), q = al_times(b, D), cp[9], cq[9], v[6];
    int n = cas_poly(p, AL_X, cp, 8), m = cas_poly(q, AL_X, cq, 8), l[6], nl = 0;
    if(n < 0 || m < 0) return sci_fail("Can't compare these", "Only powers of x");
    for(int s = 0; s < 26 && nl < 6; s++) if(al_has_sym(a, s) || al_has_sym(b, s)) l[nl++] = s;
    sci_line("Multiplied out: %s = %s", tx(p), tx(q));
    int top = n > m ? n : m, found = 0;
    for(int i = n + 1; i <= top; i++) cp[i] = c_int(0);
    for(int i = m + 1; i <= top; i++) cq[i] = c_int(0);
    if(!nl) {
        bool same = al_zero(c_sub(p, q));
        sci_ans_text("Always equal", same ? "yes, an identity" : "no");
        if(!same) for(int k = 1; k < 9; k++) { double x = al_at(a, AL_X, k), y = al_at(b, AL_X, k); if(fabs(x - y) > 1e-9) { sci_line("x=%d: %s on the left, %s on the right", k, sci_n(x, -8), sci_n(y, -8)); break; } }
        return true;
    }
    for(int i = top; i >= 0; i--) {
        if(c_is(cp[i], 0) && c_is(cq[i], 0)) continue;
        char t[20];
        snprintf(t, sizeof t, i > 1 ? "x\4%d\2" : i ? "x" : "Numbers", i);
        sci_line("%s: %s=%s", t, tx(cp[i]), tx(cq[i]));
    }
    for(int i = 0; i < nl; i++) v[i] = 0;
    for(int pass = 0; pass < nl + 1; pass++) for(int i = top; i >= 0; i--) {
        cx z = cas_expand(c_sub(cp[i], cq[i]));
        for(int j = 0; j < nl; j++) if(v[j]) z = cas_expand(cas_subst(z, l[j], v[j]));
        int u[6], k = al_lets(z, u);
        if(k != 1 || c_is(z, 0)) { if(!k && !c_is(z, 0)) { sci_ans_text("Always equal", "never, whatever the letters are"); return true; } continue; }
        cx c[3];
        int dg = cas_poly(z, u[0], c, 2);
        for(int j = 0; j < nl; j++) if(l[j] == u[0]) {
            if(dg == 1) v[j] = c_neg(c_div(c[0], c[1]));
            else if(dg == 2) {              /* a^2=9: the other lines say which, or both */
                bool rest = false;
                for(int o = top; o >= 0 && !rest; o--) { cx c1[2]; rest = o != i && cas_poly(cas_expand(c_sub(cp[o], cq[o])), u[0], c1, 1) == 1; }
                if(rest) continue;
                al_nr = 0;
                if(!al_quad(c, u[0], HOW_AUTO)) return al_none(0, 0);
                if(al_nr > 1) { char t[2] = { al_ch(u[0]), 0 }; al_ans(t, al_r[0]); al_ans(t, al_r[1]); sci_check("Two values fit: choose the one the question allows"); }
                v[j] = al_r[0];
            }
            else continue;
            found++;
            char t[2] = { al_ch(l[j]), 0 };
            sci_line("%s=%s", t, tx(v[j]));
            if(dg == 1 || al_nr == 1) al_ans(t, v[j]);
        }
    }
    cx z = c_sub(p, q);
    for(int j = 0; j < nl; j++) if(v[j]) z = cas_subst(z, l[j], v[j]);
    if(found < nl) return sci_fail("Can't find every letter", "The lines give too few equations");
    if(!al_zero(z)) return sci_fail("No values make them equal", "Check the two sides");
    return true;
}

//--- Functions -----------------------------------------------------------------------------------------------------------------

static char const *fn_cd[3], *fn_inv[3];    /* f, g, h as typed; their inverses once found */
static bool fn_nested;
static bool cd_inv(char const **p)          /* the -1 of an inverse */
{
    char const *q = *p;
    if(*q == 4 && (q[1] == '-' || (uint8_t)q[1] == 0x87) && q[2] == '1' && q[3] == 2) { *p = q + 4; return true; }
    if((uint8_t)*q == 0xe5 && (uint8_t)q[1] == 0xcc && (uint8_t)q[2] == 0xe5 && (uint8_t)q[3] == 0xc1) { *p = q + 4; return true; }
    return false;
}
static bool fn_invert(int i)                /* its lines, and fn_inv */
{
    static char keep[3][120];
    if(fn_inv[i]) return true;
    cx f = al_parse(fn_cd[i]), y = c_sym('Y' - 'A'), r;
    if(!f) return al_cant("The function");
    if(al_has_sym(f, 'Y' - 'A')) return sci_fail("Use another letter", "y is needed for the inverse");
    sci_line("Inverse of %c: put y=%s and make x the subject", "fgh"[i], al_sh(fn_cd[i]));
    if(!al_subject(y, f, AL_X, &r)) return false;
    if(al_has_sym(r, AL_PM)) { sci_check("The inverse takes the + root"); r = cas_subst(r, AL_PM, c_int(1)); }
    if(cas_has_letter(r)) r = cas_subst(r, 'Y' - 'A', c_sym(AL_X));
    snprintf(keep[i], sizeof keep[0], "%s", txj(r));
    fn_inv[i] = keep[i];
    al_main = AL_X;
    sci_line("x for y: %c" S_1 "(x)=%s", "fgh"[i], keep[i]);
    return true;
}
/* the functions in a typed text put in: fg(6), 3f(x)-12f-1(x); false: sci_fail said why */
static bool fn_open(char const *p, char *out, int size, int deep)
{
    int n = 0;
    if(deep > 4) return sci_fail("Too many functions", NULL);
    while(*p) {
        int ch[4], nc = 0;
        bool inv[4];
        char const *q = p;
        while(nc < 4 && *q && cd_let(q)) {
            int c = toupper((unsigned char)*q) - 'F';
            if((uint8_t)*q == 0x90 || c < 0 || c > 2) break;
            q++;
            ch[nc] = c; inv[nc++] = cd_inv(&q);
        }
        if(!nc || *q != '(') {
            char const *e = cd_next(p);
            if(n + 3 > size) return sci_fail("Too long", NULL);
            while(p < e) out[n++] = *p++;
            out[n] = 0;
            continue;
        }
        char in[120], arg[160];
        int d = 0, k = 0;
        do { d += *q == '(' ? 1 : *q == ')' ? -1 : 0; if(k < 118) in[k++] = *q; q++; } while(*q && d);
        in[k] = 0;
        if(in[k - 1] == ')') in[k - 1] = 0;
        if(!fn_open(in + 1, arg, sizeof arg, deep + 1)) return false;
        cx a = al_parse(arg);
        if(!a) return al_cant("Work out");
        bool num = !cas_has_letter(a);
        if(num) snprintf(arg, sizeof arg, "%s", tx(a));
        for(int i = nc - 1; i >= 0; i--) {
            int c = ch[i];
            if(!*fn_cd[c]) { char t[24]; snprintf(t, sizeof t, "%c(x) is empty", "fgh"[c]); return sci_fail(t, "Type its formula first"); }
            if(inv[i] && !fn_invert(c)) return false;
            char const *f = inv[i] ? fn_inv[c] : fn_cd[c], *z = al_put(f, 'x', al_br(al_sh(arg)));
            char nm[24];
            snprintf(nm, sizeof nm, "%c%s(%s)", "fgh"[c], inv[i] ? S_1 : "", strlen(arg) < 12 ? al_sh(arg) : "...");
            if(num) {
                cx v = al_parse(z);
                if(!v) return sci_fail("No value there", "It would divide by 0, or root a negative");
                v = cas_simplify(v);
                sci_line("%s=%s=%s", nm, z, tx(v));
                snprintf(arg, sizeof arg, "%s", tx(v));
            }
            else {
                if(nc > 1 && i < nc - 1) sci_line("%s first, then put it into %c: %s", inv[i + 1] ? "The inverse" : ch[i + 1] == 0 ? "f(x)" : ch[i + 1] == 1 ? "g(x)" : "h(x)", "fgh"[c], z);
                snprintf(arg, sizeof arg, "%s", z);
                fn_nested = fn_nested || nc > 1;
            }
        }
        bool all = (!n || out[n - 1] == '=' || out[n - 1] == '(') && (!*q || *q == '=' || *q == ')');      /* no brackets needed */
        k = snprintf(out + n, size - n, all ? "%s" : "(%s)", arg);
        if(k >= size - n) return sci_fail("Too long", NULL);
        n += k;
        p = q;
    }
    return true;
}
static sci_field_t const fn_f[] = {
    F_ALG('f', "f(x)=", NULL), F_ALG('g', "g(x)=", "(if there is one)"), F_ALG('h', "h(x)=", "(if there is one)"),
    F_ALG('W', "Work out", "(as printed: fg(6), f(x)=g(x))"), AL_SHOW,
};
static bool fn_calc(void)
{
    char out[220];
    if(!al_start() || !al_need('W', "Work out: as printed, eg fg(x)")) return false;
    char const *cd = sci_alg('W');
    for(int i = 0; i < 3; i++) { fn_cd[i] = sci_alg("fgh"[i]); fn_inv[i] = NULL; if(strchr(fn_cd[i], '=')) return sci_fail("Only what comes after the = sign", "For f(x)=x+3 type x+3"); }
    fn_nested = false;
    al_main = AL_X;
    char const *lone = cd;                  /* fg or f-1 with no bracket: of x */
    int c = 0;
    while(isalpha((unsigned char)*lone) && strchr("FGHfgh", *lone)) { lone++; c++; cd_inv(&lone); }
    char whole[110];
    if(c && !*lone) { snprintf(whole, sizeof whole, "%s(x)", cd); cd = whole; }
    if(!fn_open(cd, out, sizeof out, 0)) return false;
    char *nm = (char *)al_sh(cd);
    for(char *p; (p = strstr(nm, "\4-1\2")); ) memcpy(p, S_1, 4);
    cx r = al_parse(out);
    if(!r) return al_cant("Work out");
    char name[40];
    snprintf(name, sizeof name, "%s", strlen(sci_flat(nm)) < 30 ? sci_flat(nm) : "Answer");
    if(c_type(r) == C_REL) {
        if(c_kind(r) != R_EQ) return sci_fail("Can't do this here", "Use Inequality");
        sci_line("%s: %s", nm, al_sh(out));
        int s = al_one(r);
        if(s < 0) return false;
        int k = al_solve(c_arg(r, 0), c_arg(r, 1), s, HOW_AUTO);
        return k == 1 ? al_roots(s, false) : al_none(k, s);
    }
    bool lets = false;
    for(char const *p = out; *p; p = cd_next(p)) lets |= cd_let(p);
    if(!lets) { char const *z = tx(cas_simplify(r)); if(strcmp(z, out)) sci_line("%s=%s=%s", nm, al_sh(out), z); al_ans(name, cas_simplify(r)); return true; }
    cx d = al_lcd(r, c_int(1));
    if(strcmp(out, tx(r)) || fn_nested) sci_line("%s=%s", nm, al_sh(out));
    cx z;
    if(cas_has_letter(d)) { z = cas_together(r); cx a, b; al_frac(z, &a, &b); z = c_div(cas_expand(a), cas_expand(b)); }
    else { z = strchr(out, '(') ? al_expand(out) : cas_expand(r); if(!z) z = cas_expand(r); }
    char const *t = txj(z);
    if(strcmp(t, al_sh(out))) sci_line("%s=%s", nm, t);
    al_text(name, t);
    return al_shown(z, 'Q');
}

//--- Sequences -------------------------------------------------------------------------------------------------------------------

static char const *al_commas(cx const *v, int n)
{
    char *o = al_new();
    for(int i = 0; i < n; i++) { int k = (int)strlen(o); snprintf(o + k, 218 - k, "%s%s", i ? ", " : "", tx(v[i])); }
    return o;
}
static bool all_same(cx const *v, int n) { for(int i = 1; i < n; i++) if(c_cmp(v[i], v[0])) return false; return n > 0; }
#define AL_N ('N' - 'A')
static sci_field_t const nth_f[] = {
    F_ALG('T', "First terms", "(3, 20, 47, 84)"), F_ALG('R', "Or its nth term", "(if it is given)"),
    F_ALG('N', "Find term number", "(empty: no)"), F_ALG('V', "Is this a term?", "(empty: no)"),
};
static bool nth_calc(void)
{
    if(!al_start()) return false;
    cx t[9], rule = 0, n = c_sym(AL_N), d[3][9];
    int k = al_list('T', "First terms", t, NULL, 9);
    if(al_bad) return false;
    al_main = AL_N;
    cx given = al_in('R', "Or its nth term");
    if(al_bad) return false;
    char const *kind = NULL;
    cx a = 0, r = 0;                        /* geometric: a r^(n-1) */
    bool fib = false;
    if(given) {
        int l[6];
        if(al_lets(given, l) != 1) return sci_fail("Or its nth term", "needs one letter, n");
        rule = cas_subst(given, l[0], n);
        sci_line("nth term=%s", al_sh(sci_alg('R')));
        cx v[5];
        for(int i = 0; i < 5; i++) v[i] = cas_simplify(cas_subst(rule, AL_N, c_int(i + 1)));
        for(int i = 0; i < 3; i++) sci_line("n=%d: %s=%s", i + 1, al_put(sci_alg('R'), al_ch(l[0]), tx(c_int(i + 1))), tx(v[i]));
        al_text("First five terms", al_commas(v, 5));
    }
    else {
        if(k < 3) return sci_fail("Not enough terms", "Type at least 3, with commas");
        for(int i = 0; i < k; i++) if(cas_has_letter(t[i])) return sci_fail("Letters in the terms", "Use Sequence with Letters");
        for(int j = 0; j < 3; j++) for(int i = 0; i < k - 1 - j; i++) d[j][i] = j ? c_sub(d[j - 1][i + 1], d[j - 1][i]) : c_sub(t[i + 1], t[i]);
        bool geo = true;
        for(int i = 0; i < k; i++) geo &= !c_is(t[i], 0);
        for(int i = 2; i < k && geo; i++) geo = !c_cmp(c_div(t[i], t[i - 1]), c_div(t[1], t[0]));
        fib = k > 3;
        for(int i = 2; i < k && fib; i++) fib = !c_cmp(t[i], c_add(t[i - 1], t[i - 2]));
        sci_line("%s", al_commas(t, k));
        if(all_same(d[0], k - 1)) {
            kind = "linear (arithmetic)";
            rule = c_add(c_mul(d[0][0], n), c_sub(t[0], d[0][0]));
            sci_line("Differences: %s", al_commas(d[0], k - 1));
            sci_line("So it starts %s; the term before the first is %s-%s=%s", tx(c_mul(d[0][0], n)), tx(t[0]), al_br(tx(d[0][0])), tx(c_sub(t[0], d[0][0])));
        }
        else if(geo) {
            kind = "geometric";
            a = t[0]; r = c_div(t[1], t[0]);
            sci_line("Each term is the one before " S_X "%s: %s\xb9%s=%s", al_br(tx(r)), tx(t[1]), al_br(tx(t[0])), tx(r));
        }
        else if(k > 3 && all_same(d[1], k - 2)) {
            kind = "quadratic";
            cx h = c_div(d[1][0], c_int(2)), z[9];
            sci_line("Differences: %s", al_commas(d[0], k - 1));
            sci_line("Second differences: %s", al_commas(d[1], k - 2));
            sci_line("Half of %s is %s: it starts %s", tx(d[1][0]), tx(h), tx(c_mul(h, c_powi(n, 2))));
            for(int i = 0; i < k; i++) z[i] = c_mul(h, c_int((i + 1) * (i + 1)));
            sci_line("%s: %s", tx(c_mul(h, c_powi(n, 2))), al_commas(z, k));
            for(int i = 0; i < k; i++) z[i] = c_sub(t[i], z[i]);
            cx m = c_sub(z[1], z[0]), line = c_add(c_mul(m, n), c_sub(z[0], m));
            sci_line("Take them away: %s, which has nth term %s", al_commas(z, k), txd(line));
            rule = c_add(c_mul(h, c_powi(n, 2)), line);
        }
        else if(fib) { kind = "Fibonacci type"; sci_line("Each term is the two before it added"); }
        else if(k > 4 && all_same(d[2], k - 3)) {
            kind = "cubic";
            sci_line("Third differences are all %s", tx(d[2][0]));
            cx b = c_int(1), z = t[0];
            cx df[3] = { d[0][0], d[1][0], d[2][0] };
            for(int i = 0; i < 3; i++) { b = c_div(c_mul(b, c_sub(n, c_int(i + 1))), c_int(i + 1)); z = c_add(z, c_mul(df[i], b)); }
            rule = cas_expand(z);
        }
        if(!kind) return sci_fail(k < 4 ? "Not enough terms" : "No rule found", k < 4 ? "Type at least 4 for a quadratic rule" : "Not linear, quadratic, geometric or Fibonacci");
        sci_ans_text("Sequence", kind);
        cx nx[2];
        if(r) { nx[0] = c_mul(t[k - 1], r); nx[1] = c_mul(nx[0], r); }
        else if(fib && !rule) { nx[0] = c_add(t[k - 1], t[k - 2]); nx[1] = c_add(nx[0], t[k - 1]); }
        else for(int i = 0; i < 2; i++) nx[i] = cas_expand(cas_subst(rule, AL_N, c_int(k + 1 + i)));
        if(rule) { al_text("nth term", txd(rule)); sci_line("nth term=%s", txd(rule)); }
        if(r) { char u[60]; snprintf(u, sizeof u, "%s" S_X "%s\4n-1\2", c_is(a, 1) ? "" : tx(a), al_br(tx(r))); al_text("nth term", c_is(a, 1) ? u + 1 : u); }
        al_text("Next two terms", al_commas(nx, 2));
        if(rule && !al_zero(c_sub(rule, c_div(c_mul(n, c_add(n, c_int(1))), c_int(2)))) == false) sci_check("These are the triangular numbers: \1n(n+1)\2""2\2");
        if(rule && !c_cmp(rule, c_powi(n, 2))) sci_check("These are the square numbers");
        if(rule && !c_cmp(rule, c_powi(n, 3))) sci_check("These are the cube numbers");
    }
    cx q = al_in('N', "Find term number"), v = al_in('V', "Is this a term?");
    int64_t i;
    if(al_bad) return false;
    if(q) {
        if(!c_integer(q, &i) || i < 1 || i > 100000) return sci_fail("Find term number", "must be a whole number from 1");
        cx z = rule ? cas_simplify(cas_subst(rule, AL_N, q)) : 0;
        if(r) { z = c_mul(a, c_powi(r, (int)i - 1)); sci_line("n=%lld: %s" S_X "%s\4%lld\2=%s", (long long)i, tx(a), al_br(tx(r)), (long long)i - 1, tx(z)); }
        if(!z) {
            if(i > 70) return sci_fail("Too far", "Term numbers up to 70 here");
            cx x = t[0], y = t[1];
            for(int64_t j = 1; j < i; j++) { cx w1 = c_add(x, y); x = y; y = w1; }
            z = x;
        }
        else if(rule) sci_line("n=%lld: %s=%s", (long long)i, al_put(given ? al_sh(sci_alg('R')) : txd(rule), 'n', tx(q)), tx(z));
        char nm[24];
        snprintf(nm, sizeof nm, "Term %lld", (long long)i);
        al_ans(nm, z);
    }
    if(v) {
        double g = al_val(v), at = 0;
        if(rule && cas_poly(rule, AL_N, d[0], 4) >= 1) {
            sci_line("%s=%s", txd(rule), tx(v));
            int ok = al_solve(rule, v, AL_N, HOW_AUTO);
            if(ok < 0) return false;
            for(int j = 0; j < al_nr && ok == 1; j++) { double x = al_val(al_r[j]); if(x > 0.5 && fabs(x - round(x)) < 1e-9) at = round(x); }
            sci_line(at ? "n is a whole number: yes" : "n is not a whole number from 1: no");
        }
        else {
            double x = r ? al_val(a) : rule ? NAN : al_val(t[0]), y = r ? 0 : rule ? 0 : al_val(t[1]);
            for(int j = 1; j < 80 && !at; j++) {
                if(rule) x = al_at(rule, AL_N, j);
                if(fabs(x - g) <= 1e-9 * (1 + fabs(g))) at = j;
                if(r) x *= al_val(r); else if(!rule) { double w1 = x + y; x = y; y = w1; }
            }
        }
        char nm[40], w1[24];
        snprintf(nm, sizeof nm, "Is %s a term?", tx(v));
        snprintf(w1, sizeof w1, "yes, term %.0f", at);
        sci_ans_text(nm, at ? w1 : "no");
    }
    return true;
}

static sci_field_t const let_f[] = {
    { 'K', "Sequence", .opts = "(choose)|Geometric|Arithmetic (linear)|Fibonacci: add last two", .flags = SF_ASK },
    F_ALG('T', "Terms in order", "(x-4, x+2, 3x+1)"),
    F_ALG('N', "Term number", "(if one more is given)"), F_ALG('V', "Its value", NULL),
    F_ALG('M', "Another number", "(empty: none)"), F_ALG('U', "Its value ", NULL),
};
static cx let_term(int kind, cx const *t, int64_t i)
{
    if(kind == 2) return cas_expand(c_add(t[0], c_mul(c_int(i - 1), c_sub(t[1], t[0]))));
    if(kind == 1) return c_mul(t[0], c_powi(c_div(t[1], t[0]), (int)i - 1));
    cx x = t[0], y = t[1];
    for(int64_t j = 1; j < i; j++) { cx z = cas_expand(c_add(x, y)); x = y; y = z; }
    return x;
}
static bool let_calc(void)
{
    if(!al_start() || !al_need('T', "Type the terms with commas")) return false;
    cx t[6], eq[3];
    int kind = sci_opt('K'), k = al_list('T', "Terms in order", t, NULL, 6), ne = 0, l[6];
    if(al_bad) return false;
    if(k < 2) return sci_fail("Not enough terms", "Type at least 2, with commas");
    if(kind == 3 && k > 1) {
        char o[200] = "";
        for(int i = 1; i <= 6; i++) { int z = (int)strlen(o); snprintf(o + z, sizeof o - z, "%s%s", i > 1 ? ", " : "", tx(let_term(3, t, i))); }
        sci_line("Each term is the two before it added: %s", o);
    }
    if(k > 2) {
        if(kind == 2) { eq[ne] = c_rel(R_EQ, c_sub(t[1], t[0]), c_sub(t[2], t[1])); sci_line("The same difference: %s-%s=%s-%s", al_br(tx(t[1])), al_br(tx(t[0])), al_br(tx(t[2])), al_br(tx(t[1]))); }
        else if(kind == 1) {
            eq[ne] = c_rel(R_EQ, c_mul(t[1], t[1]), c_mul(t[0], t[2]));
            sci_line("The same ratio: %s=%s", al_fr(t[1], t[0]), al_fr(t[2], t[1]));
            sci_line("%s\4""2\2=%s%s", al_br(tx(t[1])), al_br(tx(t[0])), al_br(tx(t[2])));
        }
        else { eq[ne] = c_rel(R_EQ, c_add(t[0], t[1]), t[2]); sci_line("%s+%s=%s", tx(t[0]), tx(t[1]), tx(t[2])); }
        if(!al_zero(c_sub(c_arg(eq[ne], 0), c_arg(eq[ne], 1)))) ne++;
    }
    for(int i = 0; i < 2; i++) {
        cx n = al_in("NM"[i], i ? "Another number" : "Term number"), v = al_in("VU"[i], "Its value");
        int64_t q;
        if(al_bad) return false;
        if(!n && !v) continue;
        if(!n || !v) return sci_fail("A term's number and its value", "Fill in both");
        if(!c_integer(n, &q) || q < 1 || q > 60) return sci_fail(i ? "Another number" : "Term number", "must be a whole number, 1 to 60");
        cx z = let_term(kind, t, q);
        sci_line("Term %d: %s=%s", (int)q, tx(z), tx(v));
        eq[ne++] = c_rel(R_EQ, z, v);
    }
    cx all = c_int(0);
    for(int i = 0; i < k; i++) all = c_add(all, c_mul(t[i], c_powi(c_sym(AL_PM), i + 1)));
    for(int i = 0; i < ne; i++) all = c_add(all, c_mul(c_sub(c_arg(eq[i], 0), c_arg(eq[i], 1)), c_powi(c_sym(AL_PM), i + 9)));
    int nl = al_lets(all, l);
    if(!nl) return sci_fail("No letters here", "Use nth Term of a Sequence");
    if(!ne || nl > 2 || (nl == 2 && ne < 2)) return sci_fail("Not enough given", nl > 1 ? "Two letters need two facts" : "Give a 3rd term, or a term's number and value");
    cx sol[8][2];
    int ns = 0;
    if(nl == 2) {
        cx x, y;
        if(!lin2(eq, l[0], l[1], &x, &y, "(1)", "(2)", NULL)) return sci_failed() ? false : sci_fail("Can't solve these", "The two facts are not linear");
        sol[0][0] = x; sol[0][1] = y; ns = 1;
    }
    else {
        int g = al_solve(c_arg(eq[0], 0), c_arg(eq[0], 1), l[0], HOW_AUTO);
        if(g != 1) return al_none(g, l[0]);
        for(int i = 0; i < al_nr; i++) if(ne < 2 || fabs(al_at(c_sub(c_arg(eq[1], 0), c_arg(eq[1], 1)), l[0], al_val(al_r[i]))) < 1e-7) sol[ns++][0] = al_r[i];
        if(!ns) { sci_ans_text("Solutions", "none"); return true; }
    }
    for(int i = 0; i < ns; i++) {
        cx z[7];
        char nm[24];
        int m = k > 5 ? k : 5;
        for(int j = 0; j < nl; j++) { if(nl > 1) snprintf(nm, sizeof nm, "%c", al_ch(l[j])); else al_name(nm, sizeof nm, l[0], i, ns); al_ans(nm, sol[i][j]); }
        bool zero = false;
        for(int j = 0; j < 2; j++) { z[j] = cas_subst(t[j], l[0], sol[i][0]); if(nl > 1) z[j] = cas_subst(z[j], l[1], sol[i][1]); z[j] = cas_simplify(z[j]); }
        zero = kind == 1 && (al_zero(z[0]) || al_zero(z[1]));
        if(zero) { sci_line("%c=%s makes a term 0: no ratio", al_ch(l[0]), tx(sol[i][0])); continue; }
        cx step = kind == 2 ? cas_expand(c_sub(z[1], z[0])) : kind == 1 ? cas_simplify(c_div(z[1], z[0])) : 0;
        for(int j = 2; j < m; j++) z[j] = cas_simplify(let_term(kind, z, j + 1));
        sci_line("Terms%s: %s, ...", ns > 1 ? i ? " (2nd)" : " (1st)" : "", al_commas(z, m > 6 ? 6 : m));
        if(step) al_ans(kind == 2 ? "Common difference" : "Common ratio", step);
    }
    return true;
}

static char al_prev;                        /* the letter that stands for the value before */
static sci_field_t const it_f[] = {
    F_ALG('S', "First value", NULL), F_ALG('R', "Next value=", "(x for the value before)"),
    { 'K', "The first is", .opts = "x\xe5\xd1 (or u\xe5\xd1)|x\xe5\xd0 (or P\xe5\xd0)" },
    F_ALG('A', "2nd value", "(to find a letter)"), F_ALG('B', "3rd value", "(to find two)"),
    { 'N', "How many values", .flags = SF_POS | SF_WHOLE | SF_EXACT, .ph = "(empty: until they settle)" },
    { 'D', "Until the same to", .opts = "3 d.p.|1 d.p.|2 d.p.|4 d.p.|5 d.p." },
};
static char const *sub_n(int n)             /* a small number under a letter */
{
    char *o = al_new(), d[8];
    int k = 0;
    snprintf(d, sizeof d, "%d", n);
    for(char *p = d; *p; p++) { o[k++] = '\xe5'; o[k++] = (char)(0xd0 + *p - '0'); }
    o[k] = 0;
    return o;
}
static bool it_calc(void)
{
    if(!al_start() || !al_need('S', "Type the first value") || !al_need('R', "Type the rule for the next value")) return false;
    cx s = al_in('S', "First value"), rule = al_in('R', "Next value="), g[2], eq[2];
    if(!s || !rule) return false;
    if(c_type(rule) == C_REL) return sci_fail("Only what comes after the = sign", "x for the value before");
    char const *cd = sci_alg('R');
    int l[6], n = al_lets(rule, l), from = sci_opt('K') ? 0 : 1, u[6], nu = 0;
    if(!n) return sci_fail("Next value=", "needs the value before: type x for it");
    int pv = l[0];                          /* (x first in the list) */
    if(pv != AL_X && n > 1) return sci_fail("Which letter is the value before?", "Type x for it, the others as they are");
    al_prev = al_ch(pv);
    for(int i = 1; i < n; i++) u[nu++] = l[i];
    if(cas_has_letter(s)) return sci_fail("First value", "must be a number");
    g[0] = al_in('A', "2nd value"); g[1] = al_in('B', "3rd value");
    if(al_bad) return false;
    sci_line("x\xe5\xde%s=%s", "\xe5\xdb\xe5\xd1", al_sh(cd));
    char shown[120];
    snprintf(shown, sizeof shown, "%s", al_sh(cd));
    if(nu) {
        if(!g[0] || nu > 2 || (nu == 2 && !g[1])) return sci_fail(nu > 2 ? "Too many letters" : "A letter in the rule", nu == 2 ? "Fill in the 2nd and the 3rd value" : "Fill in the 2nd value to find it");
        cx pre = s;
        for(int i = 0; i < nu; i++) {
            eq[i] = c_rel(R_EQ, cas_expand(cas_subst(rule, pv, pre)), g[i]);
            sci_line("%s=%s", al_put(cd, al_prev, al_br(tx(pre))), tx(g[i]));
            pre = g[i];
        }
        cx v[2];
        if(nu == 1) {
            int k = al_solve(c_arg(eq[0], 0), c_arg(eq[0], 1), u[0], HOW_AUTO);
            if(k != 1) return al_none(k, u[0]);
            if(al_nr > 1) return al_roots(u[0], false);
            v[0] = al_r[0];
        }
        else if(!lin2(eq, u[0], u[1], &v[0], &v[1], "(1)", "(2)", NULL)) return sci_failed() ? false : sci_fail("Can't solve these", NULL);
        for(int i = 0; i < nu; i++) { char t[2] = { al_ch(u[i]), 0 }; al_ans(t, v[i]); rule = cas_subst(rule, u[i], v[i]); snprintf(shown, sizeof shown, "%s", al_put(shown, t[0], al_br(tx(v[i])))); }
        sci_line("So x\xe5\xde%s=%s", "\xe5\xdb\xe5\xd1", shown);
    }
    static int8_t const dps[] = { 3, 1, 2, 4, 5 };
    int dp = dps[sci_opt('D')], want = sci_has('N') ? (int)sci_v('N') : 0, same = 0;
    if(want > 40) return sci_fail("How many values", "at most 40");
    static double xs[402];
    int m = 1, top = want ? want : 400;
    double e = pow(10, dp);
    bool stop = false;
    xs[0] = al_val(s);
    while(m < top) { xs[m] = al_at(rule, pv, xs[m - 1]); if(!isfinite(xs[m]) || fabs(xs[m]) > 1e12) { stop = true; break; } m++; }
    if(want && stop) return sci_fail("It has no next value", "A root of a negative, a division by 0, or too big");
    /* where they settle: from there on all of them round to the same (two alike in a row are not enough: 5.192, 5.192, 5.193) */
    bool set = !want && !stop && fabs(xs[m - 1] - xs[m - 2]) < 1e-9 * (1 + fabs(xs[m - 1]));
    if(set) { same = m - 1; while(same > 0 && round(xs[same - 1] * e) == round(xs[m - 1] * e)) same--; same++; }
    int show = want ? want : set ? same + 1 : m < 10 ? m : 10;
    if(show > 40) show = 40;
    sci_line("x%s=%s", sub_n(from), tx(s));
    for(int i = 1; i < show; i++) {
        if(i == 1) sci_line("x%s=%s=%s", sub_n(from + 1), al_put(shown, al_prev, al_br(tx(s))), sci_n(xs[1], -8));
        else sci_line("x%s=%s", sub_n(from + i), sci_n(xs[i], -8));
    }
    char t[40];
    if(want) { snprintf(t, sizeof t, "x%s", sub_n(from + want - 1)); sci_ans(t, xs[want - 1], "", SCI_PLAIN); }
    else if(set) {
        char f[8], z[24];
        snprintf(f, sizeof f, "%%.%df", dp);
        snprintf(z, sizeof z, f, xs[m - 1] + 0.0);
        snprintf(t, sizeof t, "Answer to %d d.p.", dp);
        sci_ans_text(t, z);
        sci_line("x%s and x%s are both %s to %d d.p., and so are all after them", sub_n(from + same - 1), sub_n(from + same), z, dp);
    }
    else { sci_ans_text("They settle", "no"); sci_line("The values do not come together"); }
    return true;
}

/* an equation has a root between a and b; the equation turned into x=... */
static sci_field_t const rt_eq_f[] = {
    F_ALG('E', "Equation", "(as printed)"), F_ALG('A', "Between", "(empty: not asked)"), F_ALG('B', "and", NULL), F_ALG('X', "Rearranged to x=", "(empty: not asked)"),
};
static bool root_calc(void)
{
    if(!al_start() || !al_need('E', "Type the equation")) return false;
    cx e = al_in('E', "Equation"), a = al_in('A', "Between"), b = al_in('B', "and"), t = al_in('X', "Rearranged to x=");
    if(al_bad || !al_eqn(e, "The equation")) return false;
    int s = al_one(e);
    if(s < 0) return false;
    char x = al_ch(s);
    al_main = s;
    if((!a) != (!b)) return sci_fail("Between", "needs both numbers");
    if(!a && !t) return sci_fail("What is asked?", "Two numbers, or the rearranged form");
    if(a) {
        cx R = c_arg(e, 1);
        bool zero = c_is(R, 0);
        cx f = c_sub(c_arg(e, 0), R);
        double u = al_val(a), v = al_val(b);
        if(isnan(u) || isnan(v) || u == v) return sci_fail("Between", "needs two different numbers");
        if(!zero) { f = cas_expand(f); sci_line("Everything on one side: %s=0", tx(f)); }
        char src[120];
        char const *cut = strchr(sci_alg('E'), '=');
        snprintf(src, sizeof src, "%s", sci_alg('E'));
        src[cut - sci_alg('E')] = 0;
        double y[2] = { al_at(f, s, u), al_at(f, s, v) };
        if(!isfinite(y[0]) || !isfinite(y[1])) return sci_fail("No value there", "The equation has none at one end");
        for(int i = 0; i < 2; i++) sci_line("%c=%s: %s=%s", x, tx(i ? b : a), al_put(zero ? src : tx(f), x, al_br(tx(i ? b : a))), sci_n(y[i], -7));
        cx D = al_lcd(f, c_int(1));
        double w0 = al_at(D, s, u), w1 = al_at(D, s, v);
        for(int i = 1; i < 40; i++) { double z = al_at(D, s, u + (v - u) * i / 40); if(!isfinite(z) || z * w0 <= 0) w1 = -w0; }
        if(cas_has_letter(D) && w0 * w1 <= 0) return sci_fail("The curve breaks in between", "It divides by 0 there: a change of sign proves nothing");
        if(y[0] * y[1] < 0) {
            sci_line("One is negative and one is positive: a change of sign");
            sci_line("The curve has no break, so it crosses 0 between %s and %s", tx(a), tx(b));
            sci_ans_text("A root in between", "yes");
        }
        else if(!y[0] || !y[1]) sci_ans_text("A root in between", y[0] ? "at the 2nd number" : "at the 1st number");
        else { sci_line("Both have the same sign: this shows nothing"); sci_ans_text("A root in between", "not shown: no change of sign"); }
    }
    if(t) {
        if(c_type(t) == C_REL) return sci_fail("Rearranged to x=", "Only what comes after x=");
        cx L = c_sym(s), R = t, D = al_lcd(e, c_int(1));
        char ln[8][160];
        int n = 0;
        #define RT_KEEP() snprintf(ln[n], sizeof ln[0], "%s=%s", tx(L), tx(R)), n++
        RT_KEEP();
        for(int g = 0; g < 6 && n < 7; g++) {      /* undone from the end, shown from the start */
            cx q = al_lcd(R, c_int(1));
            int64_t p1, q1;
            if(!c_is(q, 1)) { L = c_mul(L, q); R = al_times(R, q); RT_KEEP(); continue; }
            if(c_type(R) == C_POW && c_rational(c_arg(R, 1), &p1, &q1) && q1 > 1) { L = c_powi(L, (int)q1); R = c_powi(c_arg(R, 0), (int)p1); RT_KEEP(); continue; }
            break;
        }
        cx P = cas_expand(c_sub(L, R)), Q = cas_expand(c_sub(al_times(c_arg(e, 0), D), al_times(c_arg(e, 1), D))), c[13];
        int dp = cas_poly(P, s, c, 12), dq;
        cx lead = dp >= 0 ? c[dp] : 0;
        dq = cas_poly(Q, s, c, 12);
        if(cas_error || !lead || dq != dp || !al_zero(c_sub(c_mul(P, c[dq]), c_mul(Q, lead)))) return sci_fail("Not a rearrangement of it", "Check the equation and the form");
        sci_line("%s", al_sh(sci_alg('E')));
        for(int i = n - 1; i >= 0; i--) sci_line("%s", i ? ln[i] : al_put(sci_alg('X'), 0, "")[0] ? ln[0] : ln[0]);
        sci_line("The next value uses the one before: x\xe5\xde\xe5\xdb\xe5\xd1=%s, in Iteration", al_put(sci_alg('X'), x, "x\xe5\xde"));
        sci_ans_text("Rearranged", "yes, line by line");
    }
    return true;
}

static sci_form_t const alg_forms[] = {
    SCI_FORM("Expand Brackets", "expand", exp_f, NULL, .calc = expand_calc, .exact = true),
    SCI_FORM("Factorise", "factorise", fac_f, NULL, .calc = factor_calc, .exact = true),
    SCI_FORM("Algebraic Fractions", "simplify", frac_f, NULL, .calc = frac_calc, .exact = true),
    SCI_FORM("Change the Subject", "subject", subj_f, NULL, .calc = subject_calc, .exact = true),
    SCI_FORM("Solve an Equation", "solve", eq_f, NULL, .calc = eq_calc),
    SCI_FORM("Two Equations", "simult", sim_f, NULL, .calc = sim_calc),
    SCI_FORM("Inequality", "ineq", in_f, NULL, .calc = in_calc, .exact = true, .graph = in_graph),
    SCI_FORM("Region of Inequalities", "region", reg_f, NULL, .calc = reg_calc, .exact = true, .graph = reg_graph),
    SCI_FORM("Identity: Find a and b", "identity", id_f, NULL, .calc = id_calc),
};
static sci_form_t const seq_forms[] = {
    SCI_FORM("Functions f, g, fg", "f g", fn_f, NULL, .calc = fn_calc),
    SCI_FORM("nth Term of a Sequence", "nth", nth_f, NULL, .calc = nth_calc),
    SCI_FORM("Sequence with Letters", "letters", let_f, NULL, .calc = let_calc),
    SCI_FORM("Iteration, Next Term", "iteration", it_f, NULL, .calc = it_calc),
    SCI_FORM("Root Between, Rearrange", "root", rt_eq_f, NULL, .calc = root_calc),
};
#define GCSE_ALG SCI_GROUP("Algebra", alg_forms), SCI_GROUP("Functions, Sequences", seq_forms),
