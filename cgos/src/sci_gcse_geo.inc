/* CG100+: GCSE Maths, geometry, trigonometry, mensuration, vectors (inside sci_gcse.c; sci.h says how to add a form): GCSE words and GCSE methods only.
   Its fields, equations and calcs, then its groups of forms, listed in GCSE_GEO. Its cases: tests/sci_gcse_geo_cases.py

   Most forms here are a list of RULES (ge_rules): each says how one letter follows from others, already the way round a
   student writes it, so that pi stays pi, a square root is worked out in two lines and an answer that is a multiple of pi
   is given so too. A rule: "V=p*R^2*H/3|words for a line above it". Letters: the form's fields. p: pi. Functions: q( square
   root, c( cube root, s( k( t( sin cos tan, S( K( T( their inverses, in degrees. In front: "C1:" only while choice C is on
   option 1, "G!:" only when G was typed, "G?:" only when it was not. The first rule that can go on does; those of a value typed must agree with it. */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define G_PI "\xe6\x4f"
#define G_DEG "\x9c"
#define S_D "\xb9"
#define G_RAD (M_PI / 180)
static SMALL bool G_NEAR(double a, double b, double r) { return fabs(a - b) <= r * fmax(1, fmax(fabs(a), fabs(b))); }

static sci_unit_t const G_ANG[] = { { G_DEG, 1, 0 }, { 0 } };
static sci_unit_t const G_TIME[] = { { "s", 1, 0 }, { "min", 60, 0 }, { "h", 3600, 0 }, { 0 } };
static sci_unit_t const G_RATE[] = { { "per s", 1, 0 }, { "per min", 1. / 60, 0 }, { "per h", 1. / 3600, 0 }, { "litres per s", 1000, 0 }, { "litres per min", 1000. / 60, 0 }, { "litres per h", 1000. / 3600, 0 }, { 0 } };

//--- Numbers ----------------------------------------------------------------------------------------

/* figures that write v exactly (at most 7), 0: it goes on */
static int ge_exact(double v)
{
    char a[32];
    for(int n = 1; n <= 7; n++) {
        char f[8];                              /* (gint's printf has no * for the figures) */
        snprintf(f, sizeof f, "%%.%de", n - 1);
        snprintf(a, sizeof a, f, v);
        if(fabs(strtod(a, NULL) - v) <= 1e-10 * fabs(v)) return n;
    }
    return 0;
}
/* a number in a line: exact, or to 6 figures (whole from 100000) */
static char const *gn(double v)
{
    static char t[16][24];
    static int k;
    char *o = t[k = (k + 1) & 15];
    if(fabs(v) < 1e-10) v = 0;
    if(fabs(v) >= 1e9 || (v != 0 && fabs(v) < 1e-4)) return sci_n(v, 0);
    if(ge_exact(v) || fabs(v) < 1e5) snprintf(o, 24, ge_exact(v) ? "%.10g" : "%.6g", v);
    else snprintf(o, 24, "%.1f", v);
    return o;
}
/* v = p/q, q to 999 */
static bool ge_ratio(double v, long *p, long *q)
{
    for(long d = 1; d < 1000; d++) {
        double n = v * d, r = floor(n + .5);
        if(fabs(n - r) < 1e-7 * d && fabs(r) < 1e7) { *p = (long)r; *q = d; return true; }
    }
    return false;
}
/* "3", "7/2" (frac: drawn as a fraction) */
static char const *gf(double v, bool frac)
{
    static char t[8][32];
    static int k;
    long p, q;
    char *o = t[k = (k + 1) & 7];
    if(!ge_ratio(v, &p, &q)) return gn(v);
    if(q == 1) snprintf(o, 32, "%ld", p);
    else snprintf(o, 32, frac ? "%s\1%ld\2%ld\2" : "%s%ld/%ld", p < 0 ? "-" : "", labs(p), q);
    return o;
}
/* an answer: all its figures when it ends, else 3 (a large one: to the nearest whole number) */
static void g_ans(char const *name, double v, char const *unit)
{
    if(fabs(v) < 1e-10) v = 0;
    int n = v ? ge_exact(v) : 1, e = v ? (int)floor(log10(fabs(v)) + 1e-9) + 1 : 1;
    if(n && n < e && e <= 9) n = e;
    if(!n) n = e > 5 && e <= 9 ? e : 3;
    sci_ans(name, v, unit, n);
}
static char const *gnb(double v)            /* after a sign: a negative in brackets */
{
    static char t[8][28];
    static int k;
    k = (k + 1) & 7;
    snprintf(t[k], sizeof t[0], v < 0 ? "(%s)" : "%s", gn(v));
    return t[k];
}
/* n/m of pi: "288pi"; NULL when it is not a tidy one */
static char const *ge_pi(double v, bool frac)
{
    static char t[4][40];
    static int k;
    char *o = t[k = (k + 1) & 3];
    double x = v / M_PI;
    if(!isfinite(x) || x == 0) return NULL;
    if(ge_exact(x) && fabs(x) < 1e7) { if(x == 1) return G_PI; snprintf(o, 40, "%s" G_PI, gn(x)); return o; }
    long p, q;
    if(!ge_ratio(x, &p, &q) || q > 60) return NULL;
    char m[16];
    snprintf(m, sizeof m, labs(p) == 1 ? "" : "%ld", labs(p));
    snprintf(o, 40, frac ? "\1%s" G_PI "\2%ld\2" : "%s" G_PI "/%ld", m, q);
    return o;
}
/* a square root in its simplest form, "2 root 41"; NULL: it comes out, or it is not of a whole number */
static char const *ge_surd(double sq)
{
    static char t[40];
    if(sq < 2 || sq > 1e6 || fabs(sq - floor(sq + .5)) > 1e-8 * sq) return NULL;
    long n = (long)floor(sq + .5), a = 1;
    for(long d = 2; d * d <= n; d++) while(n % (d * d) == 0) { n /= d * d; a *= d; }
    if(n == 1) return NULL;
    if(a == 1) snprintf(t, sizeof t, "\3%ld\2", n); else snprintf(t, sizeof t, "%ld\3%ld\2", a, n);
    return t;
}

//--- Rules --------------------------------------------------------------------------------------------

typedef struct {
    sci_field_t const *f;
    int nf;
    char const *const *r;           /* the rules, 0 at the end */
    char const *need, *bad;         /* what to fill in; what is wrong when a value can't be */
    bool words;                     /* short names are words: a times sign between them */
    bool (*post)(void);             /* after the rules, before the answers */
} ge_set_t;
static ge_set_t const *G;
static char ge_let;                 /* every length is a number of these: 3a (0: plain numbers) */
static double gv[128];              /* the values by letter, NAN unknown */
static bool gt[128];                /* typed */
static bool gpi[128];               /* a multiple of pi, by how it was found: not by chance */
static double ge_p = M_PI;
static char gb[240];
static int gl, gm;                  /* what is written, and how: 0 nothing, 1 letters, 2 numbers */
static char const *gp;
static bool ge_word;                /* the last name written is a word */

static sci_field_t const *ge_field(char c) { for(int i = 0; i < G->nf; i++) if(G->f[i].sym == c) return &G->f[i]; return NULL; }
static char const *ge_sh(char c) { sci_field_t const *f = ge_field(c); return !f ? "?" : f->sh ? f->sh : f->name; }
static void gw(char const *s) { if(gm) { while(*s && gl < (int)sizeof gb - 2) gb[gl++] = *s++; gb[gl] = 0; } }
static double ge_sum(void);
/* the letter with the power that c's value has: lengths a, areas a2, volumes a3; "" without a letter. up: raised digits, for an answer */
static char const *ge_pow_of(char c, int times, bool up)
{
    static char t[4][10];
    static int k;
    sci_field_t const *f = ge_field(c);
    char *o = t[k = (k + 1) & 3];
    if(!ge_let || !f || f->units == G_ANG) return "";
    int d = times * ((f->sh && f->sh[0] == 'V') || strstr(f->name, "olume") ? 3 : strstr(f->name, "rea") ? 2 : 1);
    snprintf(o, 10, d == 1 ? "%c" : up ? d == 2 ? "%c" S2 : "%c" S3 : "%c\4%d\2", ge_let, d);
    return o;
}
static char const *ge_val(char c, bool up)      /* 27a3, 36 pi a3, a */
{
    static char t[4][48];
    static int k;
    char *o = t[k = (k + 1) & 3];
    double v = gv[(int)c];
    char const *pi = gpi[(int)c] ? ge_pi(v, !up) : NULL, *n = pi ? pi : up && !ge_exact(v) ? sci_n(v, 3) : gn(v), *l = ge_pow_of(c, 1, up);
    if(up && *l && strchr(n, '/')) snprintf(o, 48, "(%s)%s", n, l);
    else snprintf(o, 48, "%s%s", *l && !strcmp(n, "1") ? "" : n, l);
    return o;
}
static char const *ge_text(char c)  /* a value as it goes into a line: as typed when it is a plain number */
{
    if(ge_let) return ge_val(c, false);
    char const *t = gt[(int)c] ? sci_typed(c) : "";
    sci_field_t const *f = ge_field(c);
    if(t[0] && strspn(t, "0123456789.") == strlen(t) && (!f->units || !strcmp(sci_unit(c), f->units[0].name))) return t;
    char const *pi = gt[(int)c] && gpi[(int)c] ? ge_pi(gv[(int)c], true) : NULL;
    return pi ? pi : gn(gv[(int)c]);
}
static double ge_atom(void)
{
    char c = *gp;
    if(c == '(') { gp++; gw("("); double v = ge_sum(); gp++; gw(")"); return v; }
    ge_word = false;
    if(isdigit((unsigned char)c) || c == '.') {
        char *e, t[16];
        double v = strtod(gp, &e);
        snprintf(t, sizeof t, "%s", gp);
        if(e - gp < 16) t[e - gp] = 0;
        gw(t);
        gp = e;
        return v;
    }
    if(gp[1] == '(' && strchr("qcsktSKT", c)) {
        gp += 2;
        gw(c == 'q' ? "\3" : c == 'c' ? "cube root of (" : c == 's' ? "sin(" : c == 'k' ? "cos(" : c == 't' ? "tan("
           : c == 'S' ? "sin" S_1 "(" : c == 'K' ? "cos" S_1 "(" : "tan" S_1 "(");
        double v = ge_sum();
        gp++;
        gw(c == 'q' ? "\2" : gm == 2 && strchr("skt", c) ? G_DEG ")" : ")");
        switch(c) {
        case 'q': return sqrt(v);
        case 'c': return cbrt(v);
        case 's': return sin(v * G_RAD);
        case 'k': return cos(v * G_RAD);
        case 't': return tan(v * G_RAD);
        case 'S': return asin(v) / G_RAD;
        case 'K': return acos(v) / G_RAD;
        default: return atan(v) / G_RAD;
        }
    }
    gp++;
    if(c == 'p') { gw(G_PI); return ge_p; }
    bool br = gm == 2 && ge_let && strlen(ge_text(c)) > 1 && (*gp == '^' || (gl && gb[gl - 1] == '2' && gp[-2] == '-'));      /* (3a) squared */
    if(br) gw("(");
    gw(gm == 1 ? ge_sh(c) : ge_text(c));
    if(br) gw(")");
    ge_word = strlen(ge_sh(c)) > 2 && ge_sh(c)[0] != 'V';
    return gv[(int)c];
}
static double ge_pow(void)
{
    double v = ge_atom();
    if(*gp == '^') { int n = gp[1] - '0'; gp += 2; char t[6]; snprintf(t, sizeof t, "\4%d\2", n); gw(t); v = n == 2 ? v * v : v * v * v; }
    return v;
}
static void ge_strip(int at)        /* "(a+b)" on a line of its own in a fraction: no brackets */
{
    if(gb[at] != '(' || gb[gl - 1] != ')') return;
    int d = 0;
    for(int i = at; i < gl; i++) { d += gb[i] == '('; d -= gb[i] == ')'; if(!d && i < gl - 1) return; }
    memmove(gb + at, gb + at + 1, gl - at - 2);
    gl -= 2;
    gb[gl] = 0;
}
static double ge_mul(void)
{
    int at = gl;
    double v = ge_pow();
    while(*gp == '*' || *gp == '/') {
        if(*gp++ == '*') {
            char const *nx = isalpha((unsigned char)*gp) && *gp != 'p' && gp[1] != '(' ? ge_sh(*gp) : "";
            bool plain = gm == 1 && !G->words && !isdigit((unsigned char)*gp) && !ge_word && (strlen(nx) < 3 || nx[0] == 'V');    /* 2pr, but rate x time */
            if(!plain) gw(S_X);
            v *= ge_pow();
            continue;
        }
        if(gm && gl < (int)sizeof gb - 6) {     /* what stands before it is the top */
            ge_strip(at);
            memmove(gb + at + 1, gb + at, gl - at + 1);
            gb[at] = 1;
            gl++;
        }
        gw("\2");
        int b = gl;
        v /= ge_pow();
        if(gm) ge_strip(b);
        gw("\2");
    }
    return v;
}
static double ge_sum(void)
{
    double v = ge_mul();
    while(*gp == '+' || *gp == '-') {
        bool m = *gp++ == '-';
        gw(m ? "-" : "+");
        double w = ge_mul();
        v = m ? v - w : v + w;
    }
    return v;
}
static double ge_run(char const *body, int mode)    /* body's value; its text in gb */
{
    gp = body;
    gm = mode;
    gl = 0;
    gb[0] = 0;
    double v = ge_sum();
    gm = 0;
    return v;
}
/* a rule's conditions; NULL: it does not hold now */
static char const *ge_on(char const *r)
{
    while(r[2] == ':') {
        if(r[1] == '!') { if(!gt[(int)r[0]]) return NULL; }
        else if(r[1] == '?') { if(gt[(int)r[0]]) return NULL; }
        else if(r[1] >= 'a' ? sci_opt(r[0]) == r[1] - 'a' : sci_opt(r[0]) != r[1] - '0') return NULL;     /* (Qe: not on option 4) */
        r += 3;
    }
    return r;
}
static bool ge_known(char const *e)
{
    for(; *e && *e != '|'; e++) if(isalpha((unsigned char)*e) && *e != 'p' && e[1] != '(' && isnan(gv[(int)*e])) return false;
    return true;
}
static void ge_use(char const *e) { for(; *e && *e != '|'; e++) if(isalpha((unsigned char)*e) && *e != 'p' && e[1] != '(' && gt[(int)*e]) sci_v(*e); }

static bool ge_bad(void) { return sci_fail("These values can't be right", G->bad ? G->bad : "Check them"); }
/* the lines of L=body, whose value is v */
static void ge_lines(char L, char const *body, double v)
{
    char const *w = strchr(body, '|');
    char let[240], num[240], b[120];
    snprintf(b, sizeof b, "%s", body);
    if(w) b[w - body] = 0;
    if(w) sci_line("%s", w + 1);
    if(strchr("SKT", b[0]) && b[1] == '(') {        /* sin x = opp/hyp first: the scheme's first mark */
        char in[120];
        snprintf(in, sizeof in, "%s", b + 2);
        in[strlen(in) - 1] = 0;
        char const *fn = b[0] == 'S' ? "sin" : b[0] == 'K' ? "cos" : "tan";
        double r = ge_run(in, 1);
        strcpy(let, gb);
        ge_run(in, 2);
        sci_line("%s %s=%s=%s=%s", fn, ge_sh(L), let, gb, gn(r));
        sci_line("%s=%s" S_1 "(%s)=%s" G_DEG, ge_sh(L), fn, gb, gn(v));
        return;
    }
    ge_run(b, 1);
    strcpy(let, gb);
    ge_run(b, 2);
    strcpy(num, gb);
    char mid[80] = "";
    sci_field_t const *f = ge_field(L);
    char const *u = f && f->units == G_ANG ? G_DEG : "";
    if((b[0] == 'q' || b[0] == 'c') && b[1] == '(' && b[strlen(b) - 1] == ')') {
        double x = b[0] == 'q' ? v * v : v * v * v;
        snprintf(mid, sizeof mid, b[0] == 'q' ? "\3%s%s\2=" : "cube root of %s%s=", gn(x), ge_pow_of(L, b[0] == 'q' ? 2 : 3, false));
        char const *s = b[0] == 'q' ? ge_surd(x) : NULL;
        if(s && s[0] != 3) snprintf(mid + strlen(mid), sizeof mid - strlen(mid), "%s%s=", s, ge_pow_of(L, 1, false));
    }
    else if(gpi[(int)L] && ge_pi(v, true) && strchr(b, 'p') && !strchr(num, '=') && strcmp(ge_pi(v, true), num)) snprintf(mid, sizeof mid, "%s%s=", ge_pi(v, true), ge_pow_of(L, 1, false));
    char const *tail = ge_pow_of(L, 1, false);
    if(*tail) u = tail;
    if(!strcmp(num, gn(v))) sci_line("%s=%s=%s%s", ge_sh(L), let, num, u);
    else {
        char const *nm = f ? f->name : "", *sh = ge_sh(L);
        if(strcmp(nm, sh) && !G->words) sci_line("%s: %s=%s", nm, sh, let); else sci_line("%s=%s", sh, let);
        sci_line("  =%s=%s%s%s", num, mid, gn(v), u);
    }
}
static bool ge_limit(char c, double v)
{
    sci_field_t const *f = ge_field(c);
    if(!isfinite(v) || !f) return isfinite(v);
    if((f->flags & SF_POS) && v <= 1e-9) return false;
    return !((f->flags & SF_GE0) && v < -1e-9);
}
static void ge_load(void)
{
    for(int i = 0; i < 128; i++) { gv[i] = NAN; gt[i] = gpi[i] = false; }
    for(int i = 0; i < G->nf; i++) {
        sci_field_t const *f = &G->f[i];
        if(f->opts || !sci_has(f->sym) || (f->flags & SF_HIDE)) continue;
        gv[(int)f->sym] = sci_peek(f->sym);
        gt[(int)f->sym] = true;
        char const *t = sci_typed(f->sym);
        gpi[(int)f->sym] = t[strspn(t, "0123456789.")] && ge_pi(gv[(int)f->sym], false);
    }
    ge_let = 0;
    bool plain = false;
    for(int i = 0; i < G->nf; i++) {
        sci_field_t const *f = &G->f[i];
        char const *t = gt[(int)f->sym] && f->units != G_ANG ? sci_typed(f->sym) : "";
        char c = *t ? t[strlen(t) - 1] : 0;
        if(!c) continue;
        if(!isalpha((unsigned char)c) || (strlen(t) > 1 && (uint8_t)t[strlen(t) - 2] == 0xe6)) plain = true; else if(ge_let && ge_let != c) plain = true; else ge_let = c;
        if(ge_let && f->units) plain = true;
    }
    if(ge_let && (plain || gt['N'])) sci_fail("One letter, in every length", "Type them all as 3a, 2a, or all as numbers");
}
static double ge_k(sci_field_t const *f)            /* the unit picked on its row */
{
    char const *u = sci_unit(f->sym);
    for(sci_unit_t const *p = f->units; p && p->name; p++) if(!strcmp(p->name, u)) return p->k;
    return 1;
}
static void ge_conv(char const *e)                  /* 30 min = 1800 s */
{
    static uint32_t done;
    if(!e) { done = 0; return; }
    for(; *e && *e != '|'; e++) for(int i = 0; i < G->nf; i++) {
        sci_field_t const *f = &G->f[i];
        if(f->sym != *e || e[1] == '(' || !gt[(int)*e] || !f->units || (done >> i & 1) || !strcmp(sci_unit(*e), f->units[0].name)) continue;
        done |= 1u << i;
        sci_line("%s=%s %s=%s %s", f->sh ? f->sh : f->name, gn(gv[(int)*e] / ge_k(f)), sci_unit(*e), gn(gv[(int)*e]), f->units[0].name);
    }
}
/* everything that follows, with its lines */
static bool ge_go(void)
{
    for(bool did = true; did; ) {
        did = false;
        for(char const *const *r = G->r; *r; r++) {
            char const *e = ge_on(*r);
            if(!e || !isnan(gv[(int)e[0]]) || !ge_known(e + 2)) continue;
            double v = ge_run(e + 2, 0);
            if(!ge_limit(e[0], v)) return ge_bad();
            /* with a larger pi, and all its multiples larger too: is this one of them? */
            for(int i = 0; i < 128; i++) if(gpi[i]) gv[i] *= 2;
            ge_p *= 2;
            double w = ge_run(e + 2, 0);
            ge_p = M_PI;
            for(int i = 0; i < 128; i++) if(gpi[i]) gv[i] /= 2;
            gpi[(int)e[0]] = G_NEAR(w, 2 * v, 1e-9);
            gv[(int)e[0]] = v;
            ge_use(e + 2);
            ge_conv(e + 2);
            ge_lines(e[0], e + 2, v);
            did = true;
            break;
        }
    }
    for(char const *const *r = G->r; *r; r++) {     /* a value typed that also follows from the others */
        char const *e = ge_on(*r);
        if(!e || !gt[(int)e[0]] || !ge_known(e + 2)) continue;
        double v = ge_run(e + 2, 0), w = gv[(int)e[0]];
        if(!(fabs(v - w) <= .012 * fabs(w))) {
            char t[80];
            snprintf(t, sizeof t, "%s: %s or %s?", ge_field(e[0])->name, gn(w), isfinite(v) ? gn(v) : "none");
            return sci_fail("The values don't agree", t);
        }
        sci_v(e[0]);
        ge_use(e + 2);
    }
    return true;
}
static bool ge_answers(void)
{
    bool any = false;
    for(int i = 0; i < G->nf; i++) {
        sci_field_t const *f = &G->f[i];
        char c = f->sym;
        if(f->opts || gt[(int)c] || isnan(gv[(int)c]) || (f->flags & SF_HIDE)) continue;
        any = true;
        if(ge_let && f->units != G_ANG) { sci_ans_text(f->name, ge_val(c, true)); continue; }
        g_ans(f->name, gv[(int)c] / ge_k(f), f->units ? sci_unit(c) : "");
    }
    if(!any) {
        bool full = true;
        for(int i = 0; i < G->nf; i++) full &= G->f[i].opts || (G->f[i].flags & (SF_HIDE | SF_SOFT)) || gt[(int)G->f[i].sym];
        int two = 0;
        for(int i = 0; i < G->nf; i++) two += !G->f[i].opts && gt[(int)G->f[i].sym];
        if(!full && two > 1 && !strncmp(G->need, "Two of", 6)) return sci_fail("These two don't give the rest", "Type the radius too");
        return full ? sci_fail("Nothing to find", "Clear the one you want ([DEL])") : sci_fail("Not enough values", G->need);
    }
    for(int i = 0; i < G->nf; i++) {
        sci_field_t const *f = &G->f[i];
        double v = gv[(int)f->sym];
        char const *t = ge_let || !gpi[(int)f->sym] || f->opts || f->units || gt[(int)f->sym] || isnan(v) || (f->flags & SF_HIDE) ? NULL : ge_pi(v, false);
        char nm[60];
        if(!t) continue;
        snprintf(nm, sizeof nm, "%s in terms of " G_PI, f->name);
        sci_ans_text(nm, t);
    }
    /* one value of a solid gives only its diameter: say that the rest is still open, not nothing */
    for(int i = 0; i < G->nf; i++) {
        sci_field_t const *f = &G->f[i];
        if(f->opts || !isnan(gv[(int)f->sym]) || (f->flags & (SF_HIDE | SF_SOFT | SF_IN)) || (f->when && !(f->on >> sci_opt(f->when) & 1))) continue;
        sci_ans_text("For the rest", "type one more value");
        break;
    }
    return true;
}
static ge_set_t const *const ge_sets[13];
static bool ge_calc(void)
{
    G = ge_sets[sci_arg];
    ge_load();
    ge_conv(NULL);
    return !sci_failed() && ge_go() && (!G->post || G->post()) && ge_answers();
}

//--- Triangles ------------------------------------------------------------------------------------------

#define G_THREE "Fill in two of: hypotenuse, opposite, adjacent, angle"
#define PYT "Pythagoras: a\4""2\2+b\4""2\2=c\4""2\2, c is the hypotenuse"
static char const *const ra_r[] = {
    "O=H*s(T)|SOH: sin x=\1opp\2hyp\2", "A=H*k(T)|CAH: cos x=\1""adj\2hyp\2", "A=O/t(T)|TOA: tan x=\1opp\2""adj\2", "H=O/s(T)|SOH: sin x=\1opp\2hyp\2",
    "O=A*t(T)|TOA: tan x=\1opp\2""adj\2", "H=A/k(T)|CAH: cos x=\1""adj\2hyp\2", "H=q(O^2+A^2)|" PYT, "O=q(H^2-A^2)|" PYT, "A=q(H^2-O^2)|" PYT, 0 };
#define RT_F(n, H, O, A, T, w) { H, n "Hypotenuse", "hyp", 0, SF_POS, .ph = "longest side", .when = w, .on = 6 }, \
    { O, n "Opposite", "opp", 0, SF_POS, .ph = "facing the angle", .when = w, .on = 5 }, \
    { A, n "Adjacent", "adj", 0, SF_POS, .ph = "next to the angle", .when = w, .on = 3 }, { T, n "Angle", "x", G_ANG, SF_POS }
static sci_field_t const ra_f[] = {
    { 'H', "Hypotenuse", "hyp", 0, SF_POS, .ph = "longest side" }, { 'O', "Opposite", "opp", 0, SF_POS, .ph = "side facing the angle" },
    { 'A', "Adjacent", "adj", 0, SF_POS, .ph = "side next to the angle" }, { 'T', "Angle", "x", G_ANG, SF_POS },
    { 'N', "Sides to the nearest", NULL, 0, SF_POS | SF_SOFT | SF_EXACT, .ph = "(empty: exact)" },
};
/* hyp, opp, adj, angle from two of them: the form's own rules on v[4]; false: not enough (or sci_fail was called: *err) */
static ge_set_t const ra_set;
static bool ra_find(double *v, bool *err)
{
    static char const L[] = "HOAT";
    *err = false;
    int n = 0;
    for(int i = 0; i < 4; i++) n += !isnan(v[i]);
    if(n < 2) return false;
    if(v[3] >= 90) { *err = true; return sci_fail("The angle must be less than 90" G_DEG, "It is not the right angle"); }
    if(v[0] <= v[1] || v[0] <= v[2]) { *err = true; return sci_fail("Check the hypotenuse", "It is the longest side, facing the right angle"); }
    for(int i = 0; i < 4; i++) if(isnan(gv[(int)L[i]])) gv[(int)L[i]] = v[i];
    if(!ge_go()) { *err = true; return false; }
    if(isnan(gv['T'])) {
        int t = !isnan(v[0]) && !isnan(v[1]) ? 1 : !isnan(v[0]) ? 2 : 3;
        char const *b = t == 1 ? "S(O/H)" : t == 2 ? "K(A/H)" : "T(O/A)";
        gv['T'] = ge_run(b, 0);
        ge_lines('T', b, gv['T']);
    }
    for(int i = 0; i < 4; i++) v[i] = gv[(int)L[i]];
    return true;
}
static bool ra_calc(void)
{
    static char const L[] = "HOAT";
    G = &ra_set;
    ge_load();
    ge_conv(NULL);
    double v[4], n = gv['N'];
    int given = 0;
    bool err;
    for(int i = 0; i < 4; i++) { v[i] = gv[(int)L[i]]; given += gt[(int)L[i]]; if(gt[(int)L[i]]) sci_v(L[i]); }
    if(gt['H'] && gt['O'] && gt['A']) {             /* is it right-angled? */
        double s = v[1] * v[1] + v[2] * v[2], h = v[0] * v[0];
        bool yes = G_NEAR(s, h, 1e-9);
        sci_line("%s\4""2\2+%s\4""2\2=%s", ge_text('O'), ge_text('A'), gn(s));
        sci_line("%s\4""2\2=%s", ge_text('H'), gn(h));
        sci_line(yes ? "They are equal, so by Pythagoras there is a right angle" : "They are not equal, so by Pythagoras there is no right angle");
        sci_ans_text("Right-angled", yes ? "yes" : "no");
        if(yes) { v[3] = gv['T'] = asin(v[1] / v[0]) / G_RAD; ge_lines('T', "S(O/H)", v[3]); g_ans("Angle", v[3], G_DEG); }
        return true;
    }
    if(!ra_find(v, &err)) return err ? false : sci_fail("Not enough values", G_THREE);
    for(int i = 0; i < 4; i++) if(!gt[(int)L[i]]) g_ans(ge_field(L[i])->name, v[i], i == 3 ? G_DEG : "");
    if(given == 2 && !gt['T'] && !isnan(n)) {       /* the sides are rounded: the least and the greatest */
        double e = n / 2, lo, hi;
        sci_v('N');
        int c = !gt['H'] ? 3 : gt['O'] ? 1 : 2;
        double a = v[c == 1 ? 1 : c == 2 ? 2 : 1], b = c == 3 ? v[2] : v[0];
        char const *fn = c == 1 ? "sin" : c == 2 ? "cos" : "tan";
        lo = (a - e) / (b + e); hi = (a + e) / (b - e);
        #define G_INV(x) ((c == 1 ? asin(x) : c == 2 ? acos(x) : atan(x)) / G_RAD)
        sci_line("Bounds: %s to %s and %s to %s", gn(a - e), gn(a + e), gn(b - e), gn(b + e));
        double x[2] = { c == 2 ? hi : lo, c == 2 ? lo : hi };
        for(int k = 0; k < 2; k++) {
            bool top = x[k] == hi;
            if(x[k] > 1 && c != 3) return sci_fail("Not that rounded", "The hypotenuse may be the shorter side");
            sci_line("%s bound: %s x=\1%s\2%s\2, x=%s" G_DEG, k ? "Upper" : "Lower", fn, gn(top ? a + e : a - e), gn(top ? b - e : b + e), gn(G_INV(x[k])));
            g_ans(k ? "Upper bound of angle" : "Lower bound of angle", G_INV(x[k]), G_DEG);
        }
        return true;
    }
    if(!isnan(n)) sci_check("The rounding was not used: it needs two sides");
    g_ans("Other angle", 90 - v[3], G_DEG);
    double ar = v[1] * v[2] / 2;
    sci_line("Area=\1""1\2""2\2" S_X "%s" S_X "%s=%s", gn(v[1]), gn(v[2]), gn(ar));
    g_ans("Area", ar, "");
    return true;
}
static ge_set_t const ra_set = { ra_f, 5, ra_r, G_THREE, "The hypotenuse is the longest side", true, NULL };

/* two right-angled triangles with a side in common */
#define G_SH "Hypotenuse|Opposite|Adjacent"
static sci_field_t const rt_f[] = {
    { 'P', "Shared side in 1st", .opts = G_SH, .def = 2 },
    RT_F("1st: ", 'H', 'O', 'A', 'T', 'P'),
    { 'Q', "Shared side in 2nd", .opts = G_SH, .def = 1 },
    RT_F("2nd: ", 'h', 'o', 'a', 'x', 'Q'),
};
static bool rt_calc(void)
{
    static char const L[2][5] = { "HOAT", "hoax" };
    static char const *const nm[] = { "Hypotenuse", "Opposite", "Adjacent", "Angle" };
    double v[2][4];
    int sh[2] = { sci_opt('P'), sci_opt('Q') }, n[2] = { 0, 0 };
    G = &ra_set;
    for(int t = 0; t < 2; t++) for(int i = 0; i < 4; i++) {
        v[t][i] = i != sh[t] && sci_has(L[t][i]) ? sci_v(L[t][i]) : NAN;
        n[t] += !isnan(v[t][i]);
    }
    int f = n[0] >= 2 ? 0 : 1;
    if(n[f] != 2 || n[1 - f] != 1) return sci_fail("Not enough values", "Two in one triangle and one in the other");
    double share = NAN;
    for(int k = 0; k < 2; k++) {
        int t = k ? 1 - f : f;
        bool err;
        if(k) v[t][sh[t]] = share;
        ge_load();
        for(int i = 0; i < 128; i++) { gv[i] = NAN; gt[i] = gpi[i] = false; }
        sci_line(t ? "2nd triangle:" : "1st triangle:");
        if(!ra_find(v[t], &err)) return err ? false : sci_fail("Not enough values", G_THREE);
        share = v[t][sh[t]];
        if(!k) sci_line("The shared side is %s: it is in the other triangle too", gn(share));
    }
    g_ans("Shared side", share, "");
    for(int t = 0; t < 2; t++) for(int i = 0; i < 4; i++) if(i != sh[t] && !sci_has(L[t][i])) {
        char a[24];
        snprintf(a, sizeof a, "%s: %s", t ? "2nd" : "1st", nm[i]);
        g_ans(a, v[t][i], i == 3 ? G_DEG : "");
    }
    return true;
}

/* (to 2 decimal places first: 180-27.04=152.96, not 153.0) */
static void ge_obtuse(char const *when, double v)
{
    v = floor(v * 100 + .5) / 100;
    sci_check("%s: 180-%s=%s" G_DEG, when, gn(v), gn(180 - v));
}

static sci_field_t const sr_f[] = {
    { 'a', "Side a", "a", 0, SF_POS }, { 'A', "Angle A, facing a", "A", G_ANG, SF_POS }, { 'b', "Side b", "b", 0, SF_POS },
    { 'B', "Angle B, facing b", "B", G_ANG, SF_POS }, { 'C', "Third angle C", "C", G_ANG, SF_POS },
    { 'Q', "Angle to find is", .opts = "Acute (under 90" G_DEG ")|Obtuse (over 90" G_DEG ")" },
};
static bool sr_calc(void)
{
    double a = sci_v('a'), A = sci_v('A'), b = sci_v('b'), B = sci_v('B'), C = sci_v('C');
    bool sw = false;
    int na = !isnan(A) + !isnan(B) + !isnan(C);
    if(A >= 180 || B >= 180 || C >= 180 || (na > 1 && (isnan(A) ? 0 : A) + (isnan(B) ? 0 : B) + (isnan(C) ? 0 : C) >= 180 + (na == 3 ? 1e-6 : 0)))
        return sci_fail("Check the angles", "They add up to 180" G_DEG " in a triangle");
    if(na == 2) {
        char const *t = "Angles in a triangle add up to 180" G_DEG;
        sci_line(t);
        if(isnan(A)) { A = 180 - B - C; sci_line("A=180-%s-%s=%s" G_DEG, gn(B), gn(C), gn(A)); }
        else if(isnan(B)) { B = 180 - A - C; sci_line("B=180-%s-%s=%s" G_DEG, gn(A), gn(C), gn(B)); }
        else { C = 180 - A - B; sci_line("C=180-%s-%s=%s" G_DEG, gn(A), gn(B), gn(C)); }
    }
    if(!isnan(a) && !isnan(b) && isnan(A) && isnan(B))
        return isnan(C) ? sci_fail("Not enough values", "A side with the angle facing it, and one more")
                        : sci_fail("The angle is between the sides", "Cosine rule: Solve a Question > Triangle");
    /* (x, X) is the pair that is known, (y, Y) the other */
    if(isnan(a) || isnan(A)) { double t = a; a = b; b = t; t = A; A = B; B = t; sw = true; }
    if(isnan(a) || isnan(A) || (isnan(b) && isnan(B))) return sci_fail("Not enough values", "A side with the angle facing it, and one more");
    char const *x = sw ? "b" : "a", *X = sw ? "B" : "A", *y = sw ? "a" : "b", *Y = sw ? "A" : "B";
    if(!isnan(b) && !isnan(B)) return sci_fail("Nothing to find", "Clear the one you want ([DEL])");
    if(isnan(b)) {
        b = a * sin(B * G_RAD) / sin(A * G_RAD);
        sci_line("Sine rule: \1%s\2sin %s\2=\1%s\2sin %s\2", y, Y, x, X);
        sci_line("\1%s\2sin %s" G_DEG "\2=\1%s\2sin %s" G_DEG "\2", y, gn(B), gn(a), gn(A));
        sci_line("%s=\1%s" S_X "sin %s" G_DEG "\2sin %s" G_DEG "\2=%s", y, gn(a), gn(B), gn(A), gn(b));
        g_ans(sw ? "Side a" : "Side b", b, "");
        if(na == 2) g_ans(isnan(sci_v('A')) ? "Angle A" : isnan(sci_v('B')) ? "Angle B" : "Angle C", isnan(sci_v('A')) ? 180 - sci_v('B') - sci_v('C') : isnan(sci_v('B')) ? 180 - sci_v('A') - sci_v('C') : C, G_DEG);
        return true;
    }
    double s = b * sin(A * G_RAD) / a;
    sci_line("Sine rule: \1sin %s\2%s\2=\1sin %s\2%s\2", Y, y, X, x);
    sci_line("\1sin %s\2%s\2=\1sin %s" G_DEG "\2%s\2", Y, gn(b), gn(A), gn(a));
    sci_line("sin %s=\1%s" S_X "sin %s" G_DEG "\2%s\2=%s", Y, gn(b), gn(A), gn(a), gn(s));
    if(s > 1 + 1e-9) return sci_fail("No triangle has these values", "The sine of the angle would be more than 1");
    if(s > 1) s = 1;
    double ac = asin(s) / G_RAD, ob = 180 - ac, r = sci_opt('Q') ? ob : ac;
    sci_line("%s=sin" S_1 "(%s)=%s" G_DEG, Y, gn(s), gn(ac));
    if(ac + A >= 180 - 1e-9) return sci_fail("No triangle has these values", "The two angles would add up to 180" G_DEG " or more");
    bool two = ob + A < 180 - 1e-9 && ob - ac > 1e-5;
    if(sci_opt('Q')) {
        if(!two) return sci_fail("It can't be obtuse here", "The angles would add up to more than 180" G_DEG);
        sci_line("Obtuse: 180-%s=%s" G_DEG, gn(ac), gn(ob));
    }
    else if(two) ge_obtuse("If the question says it is obtuse", ac);
    char nm[12];
    snprintf(nm, sizeof nm, "Angle %s", Y);
    g_ans(nm, r, G_DEG);
    sci_line("C=180-%s-%s=%s" G_DEG, gn(A), gn(r), gn(180 - A - r));
    g_ans("Angle C", 180 - A - r, G_DEG);
    return true;
}

static sci_field_t const at_f[] = {
    { 'a', "Side a", "a", 0, SF_POS }, { 'b', "Side b", "b", 0, SF_POS }, { 'C', "Angle between them", "C", G_ANG, SF_POS }, { 'R', "Area", "Area", 0, SF_POS },
    { 'Q', "Sides a and b are", .opts = "Not said|Equal (isosceles)" }, { 'c', "Third side, facing C", "c", 0, SF_POS | SF_IN },
};
static char const *const at_r[] = {
    "Q1:a=b|Equal sides", "Q1:b=a|Equal sides", "Q1:a=q(2*R/s(C))|Equal sides: Area=\1""1\2""2\2a\4""2\2sin C, turned round",
    "Q1:R!:c!:a=q((c/2)^2+(2*R/c)^2)|Half of side c, and the height 2" S_X "area" S_D "c: Pythagoras", "c!:C=K((a^2+b^2-c^2)/(2*a*b))|Cosine rule",
    "R=1/2*a*b*s(C)|Area=\1""1\2""2\2ab sin C, C is between a and b", "a=2*R/(b*s(C))|Area=\1""1\2""2\2ab sin C, turned round", "b=2*R/(a*s(C))|Area=\1""1\2""2\2ab sin C, turned round",
    "C?:C=S(2*R/(a*b))|Area=\1""1\2""2\2ab sin C, turned round",
    "C!:c=q(a^2+b^2-2*a*b*k(C))|Cosine rule", 0 };      /* (a typed C can be obtuse: this one would not agree) */
static bool at_post(void)
{
    if(gt['C'] && gv['C'] >= 180) return sci_fail("Check the angle", "It is less than 180" G_DEG " in a triangle");
    if(!gt['C'] && !gt['c'] && !isnan(gv['C']) && gv['C'] < 90 - 1e-6) ge_obtuse("If the angle is obtuse", gv['C']);
    if(gt['C'] && gv['C'] > 90) sci_check("If you want bounds: over 90" G_DEG ", a larger angle makes the area smaller");
    return true;
}
static ge_set_t const at_set = { at_f, 6, at_r, "Two sides and the angle, or the third side", "No triangle has them", true, at_post };

/* a box, or a pyramid with its top above the middle: the diagonal, and its angle with the base */
static sci_field_t const bx_f[] = {
    { 'Q', "Solid", .opts = "Cuboid, prism|Pyramid" },
    { 'L', "Length of base", "l", 0, SF_POS }, { 'W', "Width of base", "w", 0, SF_POS }, { 'H', "Height", "h", 0, SF_POS },
    { 'D', "Diagonal of base", "d", 0, SF_POS }, { 'E', "Corner to corner", "s", 0, SF_POS, .when = 'Q', .on = 1 }, { 'e', "Sloping edge", "s", 0, SF_POS, .when = 'Q', .on = 2 },
    { 'm', "Half the diagonal", "m", 0, SF_POS | SF_HIDE },
    { 'T', "Angle with the base", "x", G_ANG, SF_POS }, { 'u', "Angle with upright edge", "y", G_ANG, SF_POS | SF_IN, .when = 'Q', .on = 1 },
    { 'f', "Diagonal of side face", "f", 0, SF_POS | SF_SOFT, .when = 'Q', .on = 1, .ph = "over l and h" }, { 'a', "Angle in the base", "z", G_ANG, SF_POS | SF_SOFT, .when = 'Q', .on = 1, .ph = "from l to the diagonal" },
};
#define PY "Pythagoras in the base"
#define PZ "Pythagoras in the upright triangle"
static char const *const bx_r[] = {
    "Q0:H=q(f^2-L^2)|Pythagoras in the side face", "Q0:D=L/k(a)|cos z=\1l\2""d\2 in the base",
    "D=q(L^2+W^2)|" PY, "Q1:m=D/2|Half the diagonal: the top is above the middle", "Q0:D=q(E^2-H^2)|" PZ, "Q1:m=q(e^2-H^2)|" PZ, "Q1:D=2*m",
    "Q0:H=q(E^2-D^2)|" PZ, "Q1:H=q(e^2-m^2)|" PZ, "Q0:H=D*t(T)|The angle is between the diagonal of the base and the line", "Q1:H=m*t(T)|The angle is between the base and the edge",
    "Q0:D=H/t(T)", "Q1:m=H/t(T)", "Q0:H=E*s(T)", "Q1:H=e*s(T)",
    "Q0:E=q(D^2+H^2)|" PZ, "Q1:e=q(m^2+H^2)|" PZ, "L=q(D^2-W^2)|" PY, "W=q(D^2-L^2)|" PY, "Q0:T=T(H/D)|The angle between the line and the base", "Q1:T=T(H/m)|The angle between the edge and the base", "Q0:u=90-T|The upright edge is at right angles to the base", 0 };
static ge_set_t const bx_set = { bx_f, 12, bx_r, "Length, width and one more, as height", "The longest is the line through the solid", false, NULL };

static char const *const cong_p[] = {
    "#Congruent triangles: the reasons", "SSS\t3 sides equal", "SAS\t2 sides and the angle between them", "ASA (AAS)\t2 angles and a matching side", "RHS\tright angle, hypotenuse, a side",
    "#Not a reason", "Angle not between the sides\t2 can fit", "3 angles\tonly similar",
    "#Similar triangles", "Say why each pair of angles is equal", "3 pairs of equal angles\tsimilar", 0 };

/* the facts, side by side and angle by angle, and the condition they make */
#define CP_S "(not known)|Given|Common to both|Both radii|Equal lengths added|Equal tangents|Parallelogram's sides|Midpoint|Regular shape"
#define CP_A "(not known)|Given|Right angle|Common to both|Vertically opposite|Alternate|Corresponding|Isosceles triangle|Same segment|Opposite, parallelogram|Tangent and radius"
static sci_field_t const cp_f[] = {
    { 'T', "Triangles", NULL, NULL, SF_ALG | SF_EXACT | SF_CAPS, .ph = "(ABC, DEF: in order)" },
    { 'a', "Side: letters 1, 2", .opts = CP_S }, { 'b', "Side: letters 2, 3", .opts = CP_S }, { 'c', "Side: letters 1, 3", .opts = CP_S },
    { 'A', "Angle at letter 1", .opts = CP_A }, { 'B', "Angle at letter 2", .opts = CP_A }, { 'C', "Angle at letter 3", .opts = CP_A },
};
/* a diagram's letters, as typed; their number */
static int ge_names(char sym, char *o, int max)
{
    int n = 0;
    for(char const *p = sci_alg(sym); *p; p = cd_next(p)) if(!cd_let(p)) n += *p == ',' ? 0 : 99; else if(n++ < max) *o++ = al_ch(al_sym(*p)) & ~32;
    *o = 0;
    return n;
}
#define CP_ORD "Letters in matching order: which corner is which?"
#define T_TAN "The angle between a tangent and a radius is 90" G_DEG
static bool cp_calc(void)
{
    static char const *const sr[] = { "given", "common to both triangles", "both are radii", "equal lengths added to, or taken from, equal lengths", "tangents from a point to a circle are equal",
        "opposite sides of a parallelogram are equal", "the midpoint cuts the line in half", "sides of a regular shape are equal" };
    static char const *const ar[] = { "given", "both are 90" G_DEG, "common to both triangles", "vertically opposite angles are equal", "alternate angles are equal", "corresponding angles are equal",
        "base angles of an isosceles triangle are equal", "angles in the same segment are equal", "opposite angles of a parallelogram are equal", T_TAN };
    char L[7], t[60];
    int s[3], a[3], ns = 0, na = 0, n = 1;
    if(ge_names('T', L, 6) != 6) return sci_fail("Triangles", "Their letters in matching order: ABC, DEF");
    int same = 0, right = 0;
    for(int i = 0; i < 6; i++) for(int j = 0; j < i; j++) if(L[i] == L[j]) { if(i / 3 == j / 3) return sci_fail("Triangles", "A letter is there twice"); same++; }
    if(same == 3) return sci_fail("Triangles", "This is one triangle, not two");
    for(int i = 0; i < 3; i++) {
        int j = i == 2 ? 0 : i, k = i == 2 ? 2 : i + 1;
        if((s[i] = sci_opt("abc"[i]))) {
            int two = (L[j] == L[j + 3] || L[j] == L[k + 3]) + (L[k] == L[j + 3] || L[k] == L[k + 3]);
            if(s[i] == 2 ? two < 2 : s[i] == 5 && !two) { snprintf(t, sizeof t, s[i] == 2 ? "%c%c and %c%c are not one side" : "%c%c and %c%c: from one point?", L[j], L[k], L[j + 3], L[k + 3]); return sci_fail(t, CP_ORD); }
            ns++; sci_line("%d  %c%c=%c%c: %s", n++, L[j], L[k], L[j + 3], L[k + 3], sr[s[i] - 1]); }
    }
    for(int i = 0; i < 3; i++) {
        int j = (i + 2) % 3, k = (i + 1) % 3;
        if((a[i] = sci_opt("ABC"[i]))) {
            if((a[i] == 3 || a[i] == 4) && (L[i] != L[i + 3] || (a[i] == 4 && same > 1))) { snprintf(t, sizeof t, a[i] == 3 ? "%c and %c are not one angle" : "%c and %c: not opposite", L[i], L[i + 3]); return sci_fail(t, CP_ORD); }
            if((a[i] == 2 || a[i] == 10) && right++) return sci_fail("Two right angles", "A triangle can have only one");
            na++; sci_line("%d  Angle %c%c%c=angle %c%c%c: %s", n++, L[j], L[i], L[k], L[j + 3], L[i + 3], L[k + 3], ar[a[i] - 1]); }
    }
    char const *c = ns == 3 ? "SSS" : NULL;
    for(int i = 0; i < 3 && !c; i++) if(a[i] && s[i] && s[(i + 2) % 3]) c = "SAS";
    for(int i = 0; i < 3 && !c; i++) if((a[i] == 2 || a[i] == 10) && s[(i + 1) % 3] && ns == 2) c = "RHS";
    for(int i = 0; i < 3 && !c; i++) if(na > 1 && s[i]) c = a[i] && a[(i + 1) % 3] ? "ASA" : "AAS";
    snprintf(t, sizeof t, "Triangles %.3s, %.3s", L, L + 3);
    if(!c && na < 2) return ns == 2 && na ? sci_fail("Not a proof yet", "The angle must be between the two sides") : sci_fail("Not enough facts", "3 sides, 2 and their angle, or 2 angles and 1");
    if(!c) { sci_line("Two pairs of equal angles, so the third pair is equal: similar"); sci_ans_text(t, "similar (no side: not congruent)"); return true; }
    sci_line("So triangles %.3s and %.3s are congruent (%s)", L, L + 3, c);
    sci_line("Their other sides and angles are then equal too");
    sci_ans_text(t, "congruent");
    sci_ans_text("Condition", c);
    return true;
}

//--- Angles -----------------------------------------------------------------------------------------------

static sci_field_t const pg_f[] = {
    { 'N', "Number of sides", "n", 0, SF_POS }, { 'E', "Exterior angle", "e", G_ANG, SF_POS }, { 'I', "Interior angle", "i", G_ANG, SF_POS },
    { 'S', "Sum of interior angles", "S", G_ANG, SF_POS },
};
static char const *const pg_r[] = {
    "E=360/N|Exterior angles add up to 360" G_DEG, "E=180-I|Interior and exterior: angles on a straight line", "N=360/E|Exterior angles add up to 360" G_DEG, "N=S/180+2|Sum of interior angles=180(n-2)",
    "I=180-E|Interior and exterior: angles on a straight line", "S=180*(N-2)|n-2 triangles", 0 };
static bool pg_post(void)
{
    double n = gv['N'];
    if(isnan(n)) return true;
    if(n < 2.9999 || fabs(n - floor(n + .5)) > 1e-6) return sci_fail("No regular polygon has this", "The number of sides must be whole, 3 or more");
    if(!gt['N']) gv['N'] = floor(n + .5);
    sci_line("More sides: the exterior angle is smaller, the interior angle greater");
    return true;
}
static ge_set_t const pg_set = { pg_f, 4, pg_r, "Fill in one of them", "An angle here is less than 180" G_DEG, false, pg_post };

static sci_grid_t const an_g = { 8, 2, { "Number of x", "Number" }, "nn", NULL, NULL };
static sci_field_t const an_f[] = {
    { 'Q', "They are", .opts = "In a triangle|On a straight line|In a quadrilateral|Around a point|In a pentagon|In a hexagon|Co-interior|Equal" },
};
static bool an_calc(void)
{
    static short const sum[] = { 180, 180, 360, 360, 540, 720, 180, 0 }, cnt[] = { 3, 0, 4, 0, 5, 6, 2, 2 };
    static char const *const why[] = { "Angles in a triangle add up to 180" G_DEG, "Angles on a straight line add up to 180" G_DEG, "Angles in a quadrilateral add up to 360" G_DEG,
        "Angles around a point add up to 360" G_DEG, "Angles in a pentagon add up to 3" S_X "180=540" G_DEG, "Angles in a hexagon add up to 4" S_X "180=720" G_DEG,
        "Co-interior angles add up to 180" G_DEG, "The angles are equal" };
    int q = sci_opt('Q'), n = 0;
    double k[8], c[8], K = 0, C = 0, v[8], x = NAN;
    char t[200] = "", a[40];
    for(int r = 0; r < 8; r++) {
        double p = sci_num(r, 0), w = sci_num(r, 1);
        if(isnan(p) && isnan(w)) continue;
        k[n] = isnan(p) ? 0 : p;
        c[n] = isnan(w) ? 0 : w;
        K += k[n]; C += c[n];
        n++;
    }
    if(!n) return sci_fail("Not enough values", "A row for each angle: 2x+15 is 2 and 15");
    if(cnt[q] && n != cnt[q]) { snprintf(a, sizeof a, "Fill in %d rows, one for each angle", cnt[q]); return sci_fail(n < cnt[q] ? "Not enough values" : "Too many angles", a); }
    for(int i = 0; i < n; i++) {
        char ks[24] = "";
        if(k[i] != 0) snprintf(ks, sizeof ks, "%sx", k[i] == 1 ? "" : k[i] == -1 ? "-" : gn(k[i]));
        snprintf(a, sizeof a, "%s%s%s", ks, c[i] > 0 && k[i] != 0 ? "+" : "", c[i] != 0 || k[i] == 0 ? gn(c[i]) : "");
        snprintf(t + strlen(t), sizeof t - strlen(t), "%s%s", !i ? "" : q == 7 ? "=" : k[i] < 0 || (k[i] == 0 && c[i] < 0) ? "" : "+", a);
    }
    sci_line("%s", why[q]);
    if(q == 7) {
        K = k[0] - k[1]; C = c[1] - c[0];
        sci_line("%s", t);
        if(K == 0) return sci_fail(G_NEAR(C, 0, 1e-9) ? "Nothing to find" : "They are not equal", "Give an angle with x in it");
        x = C / K;
        if(K != 1) sci_line("%sx=%s", gn(K), gn(C));
    }
    else {
        sci_line("%s=%d", t, sum[q]);
        if(K == 0) {
            if(!G_NEAR(C, sum[q], 1e-9)) { snprintf(a, sizeof a, "They add up to %s, not %d", gn(C), sum[q]); return sci_fail("Not possible", a); }
        }
        else {
            x = (sum[q] - C) / K;
            sci_line("%sx%s%s=%d", K == 1 ? "" : gn(K), C >= 0 ? "+" : "", gn(C), sum[q]);
            if(K != 1) sci_line("%sx=%s", gn(K), gn(sum[q] - C));
        }
    }
    if(!isnan(x)) { sci_line("x=%s", gn(x)); g_ans("x", x, ""); }
    for(int i = 0; i < n; i++) {
        v[i] = k[i] * (isnan(x) ? 0 : x) + c[i];
        if(v[i] <= 0) { snprintf(a, sizeof a, "Angle %d would be %s" G_DEG, i + 1, gn(v[i])); return sci_fail("Check the angles", a); }
        snprintf(a, sizeof a, "Angle %d", i + 1);
        if(k[i] != 0) g_ans(a, v[i], G_DEG);
    }
    #define G_EQ(p, r) G_NEAR(v[p], v[r], 1e-9)
    if(q == 0) {
        bool e1 = G_EQ(0, 1), e2 = G_EQ(1, 2), e3 = G_EQ(0, 2);
        if(e1 && e2) sci_ans_text("Triangle", "equilateral: all angles are 60" G_DEG);
        else if(e1 || e2 || e3) { sci_ans_text("Triangle", "isosceles"); sci_line("Two angles are equal, so the triangle is isosceles"); sci_line("(base angles of an isosceles triangle are equal)"); }
        else if(G_NEAR(v[0], 90, 1e-9) || G_NEAR(v[1], 90, 1e-9) || G_NEAR(v[2], 90, 1e-9)) sci_ans_text("Triangle", "right-angled");
        else sci_ans_text("Triangle", "scalene: no equal angles");
    }
    if(q == 2) {                                    /* in order round the shape */
        bool p1 = G_NEAR(v[0] + v[1], 180, 1e-9), p2 = G_NEAR(v[1] + v[2], 180, 1e-9);
        if(p1) sci_line("Angle 1+angle 2=%s+%s=180: co-interior angles add up to 180" G_DEG ", so two sides are parallel", gn(v[0]), gn(v[1]));
        if(p2) sci_line("Angle 2+angle 3=%s+%s=180: co-interior angles add up to 180" G_DEG ", so two sides are parallel", gn(v[1]), gn(v[2]));
        if(p1 && p2) sci_ans_text("Shape", G_EQ(0, 1) ? "rectangle or square" : "parallelogram or rhombus");
        else if(p1 || p2) sci_ans_text("Shape", "trapezium");
        else if(G_NEAR(v[0] + v[2], 180, 1e-9)) sci_ans_text("Opposite angles", "add up to 180" G_DEG ": cyclic");
        else if(G_EQ(0, 2) || G_EQ(1, 3)) sci_ans_text("Shape", "may be a kite");
        else sci_ans_text("Shape", "no parallel sides");
        sci_check("Angles in order round the shape");
    }
    return true;
}

static char const *const ar_p[] = {
    "#Reasons (write them in these words)", "Angles on a straight line add up to 180" G_DEG, "Angles around a point add up to 360" G_DEG, "Vertically opposite angles are equal",
    "Angles in a triangle add up to 180" G_DEG, "Angles in a quadrilateral add up to 360" G_DEG, "Base angles of an isosceles triangle", "    are equal", "Exterior angle of a triangle=sum of the", "    two opposite interior angles",
    "#Parallel lines", "Z\talternate angles are equal", "F\tcorresponding angles are equal", "C\tco-interior angles add up to 180" G_DEG,
    "#To show a triangle is isosceles", "1 Move each angle into the triangle", "    (Z, F, C or a straight line)", "2 Two of its angles are equal", "3 So it is isosceles",
    "#Polygon", "Exterior angles\tadd up to 360" G_DEG, "Interior angles\tadd up to 180(n-2)" G_DEG,
    "#Shapes by their angles", "Kite\t1 pair of opposite angles equal", "Parallelogram\topposite angles equal", "Trapezium\t2 pairs side by side: 180" G_DEG, 0 };

static sci_field_t const ct_f[] = {
    { 'Q', "You are given", .opts = "Angle at centre|Angle at the edge|Angle in semicircle|Cyclic quadrilateral|Tangent, radius|Two tangents|Tangent, chord|Cyclic, sides meet" },
    { 'A', "Angle", "x", G_ANG, SF_POS },
    { 'M', "Ratio: 1st angle", NULL, 0, SF_POS | SF_EXACT, .when = 'Q', .on = 0x88, .ph = "if given" }, { 'N', "to 2nd angle", NULL, 0, SF_POS | SF_EXACT, .when = 'Q', .on = 0x88 },
    { 'B', "Angle where they meet", NULL, G_ANG, SF_POS, .when = 'Q', .on = 0x80, .ph = "if given" },
    { 'L', "Letters", NULL, NULL, SF_ALG | SF_EXACT | SF_CAPS, .ph = "(if you like: see Notes)" },
};
static char ct_l[6];
/* an answer under its own angle's name: at = "ACB" as places in the letters typed */
static void ct_ans(char const *name, char const *at, double v)
{
    char t[60];
    snprintf(t, sizeof t, "%s", name);
    if(*ct_l) {
        snprintf(t, sizeof t, "Angle %c%c%c", at[0] == 'o' ? 'O' : ct_l[at[0] - '0'], at[1] == 'o' ? 'O' : ct_l[at[1] - '0'], ct_l[at[2] - '0']);
        sci_line("%s=%s" G_DEG, t, gn(v));
    }
    else if(sci_opt('Q') == 7) sci_line("%s: %s" G_DEG, name, gn(v));
    g_ans(t, v, G_DEG);
}
static bool ct_calc(void)
{
    int q = sci_opt('Q');
    double a = sci_v('A');
    #define T_CEN "The angle at the centre of a circle is twice the angle at the circumference"
    #define T_CYC "Opposite angles of a cyclic quadrilateral add up to 180" G_DEG
    #define T_SEG "Angles in the same segment are equal"
    static uint8_t const need[] = { 3, 3, 3, 4, 0, 3, 0, 5 };
    int nl = ge_names('L', ct_l, 5);
    if(nl && nl != need[q]) { char t[40]; snprintf(t, sizeof t, need[q] ? "%d letters here: see Notes" : "Leave them empty here", need[q]); return sci_fail("Letters", t); }
    for(int i = 0; i < nl; i++) if(ct_l[i] == 'O' || strchr(ct_l + i + 1, ct_l[i])) return sci_fail("Letters", ct_l[i] == 'O' ? "Leave out the centre O: see Notes" : "A letter is there twice");
    double m = sci_v('M'), n = sci_v('N'), c = sci_v('B');
    bool rat = !isnan(m) && !isnan(n);
    if(!rat && !(isnan(m) && isnan(n))) return sci_fail("Not enough values", "Both numbers of the ratio");
    if(q == 3 && rat && isnan(a)) {
        sci_line(T_CYC);
        a = 180 * m / (m + n);
        sci_line("%s+%s=%s parts, 1 part=180" S_D "%s=%s" G_DEG, gn(m), gn(n), gn(m + n), gn(m + n), gn(180 / (m + n)));
        sci_line("%s" S_X "%s=%s" G_DEG, gn(m), gn(180 / (m + n)), gn(a));
        ct_ans("1st angle", "301", a);
    }
    else if(q == 3 && rat) return sci_fail("Too much typed", "The angle or the ratio");
    if(isnan(a)) return sci_fail("Not enough values", "Fill in the angle you know");
    if(a >= (q == 0 ? 360 : q == 2 || q == 4 || q == 6 ? 90 : 180) && !(q == 6 && a < 180))
        return sci_fail("Check the angle", q == 2 || q == 4 ? "It must be less than 90" G_DEG : q == 0 ? "It must be less than 360" G_DEG : "It must be less than 180" G_DEG);
    char const *A = gn(a);
    switch(q) {
    case 0:
        sci_line(T_CEN);
        sci_line("%s" S_D "2=%s" G_DEG, A, gn(a / 2));
        ct_ans("At the circumference", "021", a / 2);
        sci_line(T_CYC);
        sci_line("180-%s=%s" G_DEG, gn(a / 2), gn(180 - a / 2));
        g_ans("Opposite that, on the circle", 180 - a / 2, G_DEG);
        if(a < 180) {
            sci_line("O%c and O%c are radii, so the triangle is isosceles: base angles are equal", *ct_l ? ct_l[0] : 'A', *ct_l ? ct_l[1] : 'B');
            sci_line("(180-%s)" S_D "2=%s" G_DEG, A, gn((180 - a) / 2));
            ct_ans("Between radius and chord", "o01", (180 - a) / 2);
        }
        break;
    case 1:
        sci_line(T_CEN);
        sci_line("2" S_X "%s=%s" G_DEG, A, gn(2 * a));
        ct_ans("At the centre", "0o1", 2 * a);
        sci_line(T_SEG);
        g_ans("In the same segment", a, G_DEG);
        sci_line(T_CYC);
        sci_line("180-%s=%s" G_DEG, A, gn(180 - a));
        g_ans("Opposite, on the circle", 180 - a, G_DEG);
        break;
    case 2:
        sci_line("The angle in a semicircle is 90" G_DEG);
        ct_ans("Angle facing the diameter", "021", 90);
        sci_line("Angles in a triangle add up to 180" G_DEG);
        sci_line("180-90-%s=%s" G_DEG, A, gn(90 - a));
        ct_ans("Third angle", "012", 90 - a);
        break;
    case 3:
        sci_line(T_CYC);
        sci_line("180-%s=%s" G_DEG, A, gn(180 - a));
        ct_ans("Opposite angle", "123", 180 - a);
        sci_line("Angles on a straight line add up to 180" G_DEG);
        sci_line("Outside the opposite corner: 180-%s=%s" G_DEG, gn(180 - a), A);
        g_ans("Outside the opposite corner", a, G_DEG);
        break;
    case 4:
        sci_line(T_TAN);
        g_ans("Tangent and radius", 90, G_DEG);
        sci_line("Angles in a triangle add up to 180" G_DEG);
        sci_line("180-90-%s=%s" G_DEG, A, gn(90 - a));
        g_ans("Third angle of the triangle", 90 - a, G_DEG);
        break;
    case 5:
        sci_line(T_TAN);
        sci_line("Angles in a quadrilateral add up to 360" G_DEG);
        sci_line("360-90-90-%s=%s" G_DEG, A, gn(180 - a));
        ct_ans("Between the radii, at the centre", "0o1", 180 - a);
        sci_line("Tangents from a point to a circle are equal, so that triangle is isosceles");
        sci_line("(180-%s)" S_D "2=%s" G_DEG, A, gn((180 - a) / 2));
        ct_ans("Between tangent and chord", "201", (180 - a) / 2);
        break;
    case 7:                                         /* ABDE with AB and ED made longer to C */
        if(rat == !isnan(c)) return sci_fail(rat ? "Too much typed" : "Not enough values", "The ratio, or the angle where they meet");
        if(!rat && c >= 180 - a) return sci_fail("Check the angles", "They add up to 180" G_DEG " in a triangle");
        sci_line("Angles on a straight line add up to 180" G_DEG);
        ct_ans("Inside, next to it", "012", 180 - a);
        sci_line(T_CYC);
        ct_ans("Opposite that, far corner", "032", a);
        sci_line("Angles in a triangle add up to 180" G_DEG " (the large one)");
        sci_line("The other two: 180-%s=%s" G_DEG, A, gn(180 - a));
        if(rat) { c = (180 - a) * n / (m + n); sci_line("%s+%s=%s parts, 1 part=%s" G_DEG, gn(m), gn(n), gn(m + n), gn((180 - a) / (m + n))); }
        ct_ans("Other far corner", "301", 180 - a - c);
        if(rat) ct_ans("Where the sides meet", "142", c);
        sci_line(T_CYC);
        ct_ans("Opposite the other far corner", "123", a + c);
        break;
    default:
        sci_line("Alternate segment theorem: the angle between a tangent and a chord is equal to the angle in the alternate segment");
        g_ans("In the alternate segment", a, G_DEG);
        sci_check("It is the angle that faces the chord");
        if(a < 90) {
            sci_line(T_TAN);
            sci_line("90-%s=%s" G_DEG, A, gn(90 - a));
            g_ans("Between radius and chord", 90 - a, G_DEG);
        }
    }
    return true;
}
static char const *const th_p[] = {
    "#Theorems (write them in these words)", "The angle at the centre is twice", "    the angle at the circumference", "The angle in a semicircle is 90" G_DEG, "Angles in the same segment are equal",
    "Opposite angles of a cyclic quadrilateral", "    add up to 180" G_DEG, "The angle between a tangent and", "    a radius is 90" G_DEG, "Tangents from a point to a circle are equal", "Alternate segment theorem: the angle",
    "    between a tangent and a chord is equal", "    to the angle in the alternate segment", "The perpendicular from the centre", "    to a chord bisects the chord",
    "#Parts of a circle", "Radius\tcentre to edge", "Diameter\tedge to edge through the centre", "Chord\tline from edge to edge", "Arc\tpart of the edge", "Tangent\ttouches the circle once",
    "Sector\tslice between two radii", "Segment\tcut off by a chord", 0 };

static sci_field_t const bg_f[] = {
    { 'Q', "Given", .opts = "Bearing of A to B|How far N, S, E, W|B from both A and C" },
    { 'B', "Bearing", NULL, G_ANG, SF_GE0, .when = 'Q', .on = 1 },
    { 'U', "North or south", .opts = "North|South", .when = 'Q', .on = 2 }, { 'V', "Distance", NULL, 0, SF_POS, .when = 'Q', .on = 2 },
    { 'W', "East or west", .opts = "East|West", .when = 'Q', .on = 2 }, { 'X', "Its distance", NULL, 0, SF_POS, .when = 'Q', .on = 2 },
    { 'u', "B from A is", .opts = "North|South", .when = 'Q', .on = 4 }, { 'v', "Distance A to B", NULL, 0, SF_POS, .when = 'Q', .on = 4 },
    { 'w', "B from C is", .opts = "East|West", .when = 'Q', .on = 4 }, { 'x', "Distance C to B", NULL, 0, SF_POS, .when = 'Q', .on = 4 },
};
static void g_bearing(char const *name, double b)
{
    char t[24];
    b = fmod(b + 720, 360);
    if(fabs(b - 360) < 5e-8) b = 0;
    if(ge_exact(b) || b < 1e-9) { if(fabs(b - floor(b + .5)) < 1e-9) snprintf(t, sizeof t, "%03d" G_DEG, (int)floor(b + .5)); else snprintf(t, sizeof t, "%s%s" G_DEG, b < 10 ? "00" : b < 100 ? "0" : "", gn(b)); }
    else snprintf(t, sizeof t, "%05.1f" G_DEG, b);
    sci_ans_text(name, t);
}
static bool bg_calc(void)
{
    int q = sci_opt('Q');
    if(!q) {
        double b = sci_v('B');
        if(isnan(b)) return sci_fail("Not enough values", "Fill in the bearing");
        if(b > 360) return sci_fail("Check the bearing", "It is from 000" G_DEG " to 360" G_DEG);
        sci_line("The other way is a half turn: %s180" G_DEG, b < 180 ? "add " : "take away ");
        sci_line("%s%s180=%s" G_DEG, gn(b), b < 180 ? "+" : "-", gn(b < 180 ? b + 180 : b - 180));
        g_bearing("Bearing of A from B (back)", b + 180);
        sci_line("The angle of the triangle at B is between this and the way on from B");
        return true;
    }
    bool two = q == 2;
    double n = sci_v(two ? 'v' : 'V'), e = sci_v(two ? 'x' : 'X');
    if(isnan(n) || isnan(e)) return sci_fail("Not enough values", "Fill in the two distances");
    int s = sci_opt(two ? 'u' : 'U'), w = sci_opt(two ? 'w' : 'W');
    if(two) { sci_line("B is %s of A, so A is %s of B and of C's line", s ? "south" : "north", s ? "north" : "south"); s = !s; }      /* A from C */
    double x = atan(e / n) / G_RAD, b = s ? (w ? 180 + x : 180 - x) : w ? 360 - x : x;
    sci_line("From %s: %s %s and %s %s", two ? "C to A" : "the start", gn(n), s ? "south" : "north", gn(e), w ? "west" : "east");
    sci_line("Angle with the %s line: tan x=\1%s\2%s\2", s ? "south" : "north", gn(e), gn(n));
    sci_line("x=tan" S_1 "(\1%s\2%s\2)=%s" G_DEG, gn(e), gn(n), gn(x));
    if(!s && !w) sci_line("Clockwise from north: %s" G_DEG, gn(x));
    else sci_line("Clockwise from north: %s=%s" G_DEG, s ? (w ? "180+x" : "180-x") : "360-x", gn(b));
    g_bearing(two ? "Bearing of A from C" : "Bearing", b);
    g_bearing(two ? "Bearing of C from A" : "Bearing back", b + 180);
    double d = sqrt(n * n + e * e);
    sci_line("Distance=\3%s\4""2\2+%s\4""2\2\2=%s", gn(n), gn(e), gn(d));
    g_ans(two ? "Distance A to C" : "Distance", d, "");
    return true;
}

static sci_field_t const jy_f[] = {
    { 'Q', "The 2nd line starts", NULL, 0, SF_ASK, .opts = "(choose)|at B: A to B to C|at A too: A to C" },
    { 'a', "A to B: distance", NULL, 0, SF_POS }, { 'P', "A to B: bearing", NULL, G_ANG, SF_GE0 }, { 'b', "Then to C: distance", NULL, 0, SF_POS }, { 'R', "Then to C: bearing", NULL, G_ANG, SF_GE0 },
};
static bool jy_calc(void)
{
    double a = sci_v('a'), p = sci_v('P'), b = sci_v('b'), r = sci_v('R');
    if(isnan(a) || isnan(p) || isnan(b) || isnan(r)) return sci_fail("Not enough values", "Both distances and bearings (north is 0)");
    if(p > 360 || r > 360) return sci_fail("Check the bearing", "It is from 000" G_DEG " to 360" G_DEG);
    bool two = sci_opt('Q') == 2;           /* two lines from A, or A to B to C */
    double bk = two ? p : fmod(p + 180, 360), B = fabs(bk - r);
    char const *an = two ? "Angle BAC" : "Angle ABC", *sd = two ? "BC" : "CA";
    if(!two) sci_line("Bearing of A from B: %s%s180=%s" G_DEG, gn(p), p < 180 ? "+" : "-", gn(bk));
    if(B > 180) { sci_line("%s=360-(%s-%s)=%s" G_DEG, an, gn(fmax(bk, r)), gn(fmin(bk, r)), gn(360 - B)); B = 360 - B; }
    else sci_line("%s=%s-%s=%s" G_DEG, an, gn(fmax(bk, r)), gn(fmin(bk, r)), gn(B));
    if(B < 1e-9 || B > 180 - 1e-9) return sci_fail("A, B and C are in a line", "Add or take away the distances");
    double c2 = a * a + b * b - 2 * a * b * cos(B * G_RAD), c = sqrt(c2);
    sci_line("Cosine rule: %s\4""2\2=%s\4""2\2+%s\4""2\2-2" S_X "%s" S_X "%s" S_X "cos %s" G_DEG "=%s", sd, gn(a), gn(b), gn(a), gn(b), gn(B), gn(c2));
    sci_line("%s=\3%s\2=%s", sd, gn(c2), gn(c));
    g_ans(an, B, G_DEG);
    g_ans(two ? "Distance B to C" : "Distance C to A", c, "");
    if(two) a = -a;                         /* from B back to A, then on to C */
    double x = a * sin(p * G_RAD) + b * sin(r * G_RAD), y = a * cos(p * G_RAD) + b * cos(r * G_RAD);
    if(two) {
        double t = atan2(x, y) / G_RAD;
        g_bearing("Bearing of C from B", t);
        g_bearing("Bearing of B from C", t + 180);
        return true;
    }
    double co = (b * b + c2 - a * a) / (2 * b * c), C = acos(co) / G_RAD, to = fmod(atan2(x, y) / G_RAD + 360, 360), back = fmod(to + 180, 360), k2 = fmod(r + 180, 360);
    sci_line("Angle BCA: cos C=\1%s\4""2\2+%s-%s\4""2\2\2""2" S_X "%s" S_X "%s\2, C=%s" G_DEG, gn(b), gn(c2), gn(a), gn(b), gn(c), gn(C));
    sci_line("Bearing of B from C: %s%s180=%s" G_DEG, gn(r), r < 180 ? "+" : "-", gn(k2));
    bool plus = G_NEAR(fmod(k2 + C + 360, 360), back, 1e-6) || G_NEAR(fmod(k2 + C + 360, 360) , back + 360, 1e-6);
    sci_line("Bearing of A from C: %s%s%s=%s" G_DEG, gn(k2), plus ? "+" : "-", gn(C), gn(plus ? k2 + C : k2 - C));
    if(plus ? k2 + C >= 360 : k2 < C) sci_line(plus ? "Past 360" G_DEG ": %s-360=%s" G_DEG : "Below 0" G_DEG ": %s+360=%s" G_DEG, gn(plus ? k2 + C : k2 - C), gn(plus ? k2 + C - 360 : k2 - C + 360));
    g_ans("Angle BCA", C, G_DEG);
    g_bearing("Bearing of A from C", back);
    g_bearing("Bearing of C from A", to);
    return true;
}

//--- Circles and solids ----------------------------------------------------------------------------------------

static sci_field_t const ci_f[] = {
    { 'R', "Radius", "r", 0, SF_POS }, { 'D', "Diameter", "d", 0, SF_POS }, { 'C', "Circumference", "C", 0, SF_POS }, { 'A', "Area", "A", 0, SF_POS },
};
static char const *const ci_r[] = { "D=2*R", "R=D/2", "D=C/p", "R=q(A/p)", "C=p*D", "A=p*R^2", 0 };
#define G_ONE "Fill in one: radius, diameter or another"
static ge_set_t const ci_set = { ci_f, 4, ci_r, "Fill in one of them", NULL, false, NULL };

static sci_field_t const se_f[] = {
    { 'R', "Radius", "r", 0, SF_POS }, { 'T', "Angle at the centre", "x", G_ANG, SF_POS }, { 'L', "Arc length", "l", 0, SF_POS }, { 'A', "Area of sector", "A", 0, SF_POS },
    { 'P', "Perimeter of sector", "P", 0, SF_POS }, { 'S', "Area of segment", "S", 0, SF_POS | SF_IN },
};
static char const *const se_r[] = {
    "L=T/360*2*p*R", "A=T/360*p*R^2", "T=L*360/(2*p*R)", "T=A*360/(p*R^2)", "R=L*360/(2*p*T)", "R=q(A*360/(p*T))", "L=P-2*R", "R=(P-L)/2", "R=P/(2+T/360*2*p)", "R=2*A/L|A=\1""1\2""2\2rl",
    "P=2*R+L|Two radii and the arc", "S=A-1/2*R^2*s(T)|Segment: the sector without its triangle", 0 };
static bool se_post(void) { return gv['T'] > 360 + 1e-9 ? sci_fail("Check the values", "The angle would be more than 360" G_DEG) : true; }
static ge_set_t const se_set = { se_f, 6, se_r, "Fill in two: radius, angle, arc, area", NULL, false, se_post };

/* below each solid: what the volume is for */
#define SO_Q
#define SO_N { 'w', "Volume of them all", "total", 0, SF_POS | SF_SOFT, .when = 'Z', .on = 16, .ph = "the volume needed" }
#define SO_F { 'Z', "Then", .opts = "Nothing more|Time to fill it|Mass, density|Litres" SO_Q }, \
    { 'F', "Rate", "rate", G_RATE, SF_POS, .when = 'Z', .on = 2 }, { 'G', "Time", "time", G_TIME, SF_POS, .when = 'Z', .on = 2 }, \
    { 'K', "Density", "density", 0, SF_POS, .when = 'Z', .on = 4 }, { 'M', "Mass", "mass", 0, SF_POS, .when = 'Z', .on = 4 }, \
    { 'J', "Litres (lengths in cm)", "litres", 0, SF_POS, .when = 'Z', .on = 8 }, \
    { 'Y', "Volume poured in", "poured", 0, SF_POS | SF_IN, .when = 'Z', .on = 1 << 7 }, { 'X', "Percentage full", "%", 0, SF_POS | SF_IN, .when = 'Z', .on = 1 << 7 }, \
    { 'n', "How many of them", "n", 0, SF_POS | SF_SOFT, .ph = "(1)" }
#define SO_R "Z1:G!:F!:Y=F*G", "Z1:G!:F!:X=100*Y/V", "Z1:G?:G=V/F|Time=volume" "\xb9" "rate", "Z1:F?:F=V/G|Rate=volume" "\xb9" "time", "Z1:V=F*G|Volume=rate" S_X "time", \
    "Z2:M=K*V|Mass=density" S_X "volume", "Z2:K=M/V|Density=mass" "\xb9" "volume", "Z2:V=M/K|Volume=mass" "\xb9" "density", "Z3:J=V/1000|1 litre is 1000 cm" S3, "Z3:V=J*1000|1 litre is 1000 cm" S3
static bool so_post(void)
{
    if(gt['F'] && gt['G'] && gv['V'] == gv['F'] * gv['G']) gv['X'] = gv['Y'] = NAN;       /* the volume came from them */
    if(gt['w'] && !isnan(gv['V'])) {
        double k = gv['w'] / gv['V'], up = ceil(k - 1e-9);
        sci_line("How many=volume needed" S_D "volume=%s" S_D "%s=%s", ge_text('w'), ge_text('V'), gn(k));
        sci_line("To hold it all: round up to %s", gn(up));
        g_ans("Needed to hold it all", up, "");
        g_ans("Filled right up", floor(k + 1e-9), "");
    }
    if(!isnan(gv['F'])) sci_check(*sci_unit('F') == 'l' ? "!Lengths in cm: 1 litre=1000 cm" S3 : "!The rate counts the volume's units. In litres? Choose litres per min");
    if(gv['X'] > 100) sci_check("!Over 100%%: it is full before that, the rest runs over");
    if(!isnan(gv['G']) && !gt['G'] && gv['G'] >= 60) sci_line("  =%s minutes", gn(gv['G'] / 60));
    if(gt['n'] && !isnan(gv['V'])) {        /* 4 tanks */
        double n = sci_v('n'), j = gv['J'], v = n * gv['V'];
        gv['n'] = 1;
        sci_line("%s of them: %s" S_X "%s=%s%s", gn(n), gn(n), ge_text('V'), gn(v), ge_pow_of('V', 1, false));
        if(!ge_let) g_ans(isnan(j) ? "Volume of all" : "Litres in all", isnan(j) ? v : v / 1000, "");
    }
    return true;
}

#undef SO_Q
#define SO_Q "|How many needed"
static sci_field_t const cy_f[] = {
    { 'R', "Radius", "r", 0, SF_POS }, { 'D', "Diameter", "d", 0, SF_POS }, { 'H', "Height or length", "h", 0, SF_POS }, { 'V', "Volume", "V", 0, SF_POS },
    { 'C', "Curved surface area", "C", 0, SF_POS }, { 'T', "Total surface area", "S", 0, SF_POS }, SO_F, SO_N };
static char const *const cy_r[] = { "D=2*R", "R=D/2", "V=p*R^2*H", "H=V/(p*R^2)", "R=q(V/(p*H))", "H=C/(2*p*R)", "R=C/(2*p*H)", "R=2*V/C", "C=2*p*R*H", "C=T-2*p*R^2", "R=q((T-C)/(2*p))", "R=(q(p*p*H^2+2*p*T)-p*H)/(2*p)|Quadratic: 2" G_PI "r\4""2\2+2" G_PI "hr=S",
    "T=C+2*p*R^2|Curved surface and two circles", SO_R, 0 };
static ge_set_t const cy_set = { cy_f, 16, cy_r, "Radius and height, or one and the volume", NULL, false, so_post };
#undef SO_Q
#define SO_Q

static sci_field_t const co_f[] = {
    { 'R', "Radius", "r", 0, SF_POS }, { 'D', "Diameter", "d", 0, SF_POS }, { 'H', "Vertical height", "h", 0, SF_POS }, { 'L', "Slant height", "l", 0, SF_POS }, { 'V', "Volume", "V", 0, SF_POS },
    { 'C', "Curved surface area", "C", 0, SF_POS }, { 'T', "Total surface area", "S", 0, SF_POS }, SO_F };
static char const *const co_r[] = { "D=2*R", "R=D/2", "L=q(R^2+H^2)|Pythagoras", "H=q(L^2-R^2)|Pythagoras", "R=q(L^2-H^2)|Pythagoras", "V=1/3*p*R^2*H", "H=3*V/(p*R^2)", "R=q(3*V/(p*H))", "L=C/(p*R)", "R=C/(p*L)", "C=p*R*L",
    "C=T-p*R^2", "R=q((T-C)/p)", "T=C+p*R^2|Curved surface and one circle", SO_R, 0 };
static ge_set_t const co_set = { co_f, 16, co_r, "Two of: radius, height, slant height, volume", "The slant height is the longest", false, so_post };

static sci_field_t const sp_f[] = {
    { 'Q', "Solid", .opts = "Sphere|Hemisphere" }, { 'R', "Radius", "r", 0, SF_POS }, { 'D', "Diameter", "d", 0, SF_POS }, { 'V', "Volume", "V", 0, SF_POS },
    { 'C', "Curved surface area", "C", 0, SF_POS, .when = 'Q', .on = 2 }, { 'T', "Total surface area", "S", 0, SF_POS }, SO_F };
static char const *const sp_r[] = { "D=2*R", "R=D/2", "Q0:R=c(3*V/(4*p))", "Q1:R=c(3*V/(2*p))", "Q0:R=q(T/(4*p))", "Q1:R=q(C/(2*p))", "Q1:R=q(T/(3*p))", "Q0:V=4/3*p*R^3", "Q1:V=2/3*p*R^3|Half of a sphere", "Q0:T=4*p*R^2", "Q1:C=2*p*R^2|Half of 4" G_PI "r\4""2\2",
    "Q1:T=C+p*R^2|Curved surface and the flat circle", SO_R, 0 };
static ge_set_t const sp_set = { sp_f, 15, sp_r, "Fill in one: radius, volume or area", NULL, false, so_post };

#undef SO_Q
#define SO_Q "|How many needed"
static sci_field_t const pr_f[] = {
    { 'Q', "End (cross section)", .opts = "Rectangle: cuboid|Triangle|Trapezium|Area known|Square: cube" },
    { 'A', "Width or base", "a", 0, SF_POS, .when = 'Q', .on = 23 }, { 'B', "Its parallel side", "b", 0, SF_POS, .when = 'Q', .on = 4 }, { 'H', "Height of the end", "h", 0, SF_POS, .when = 'Q', .on = 7 },
    { 'E', "Area of the end", "E", 0, SF_POS }, { 'L', "Length of the prism", "l", 0, SF_POS, .when = 'Q', .on = 15 }, { 'V', "Volume", "V", 0, SF_POS }, { 'T', "Total surface area", "S", 0, SF_POS, .when = 'Q', .on = 17 }, SO_F, SO_N,
    { 'U', "All edges together", "edges", 0, SF_POS | SF_IN, .when = 'Q', .on = 17 } };
#define PR_Q "The other two edges: their sum and product are known, a quadratic"
static char const *const pr_r[] = { "Q0:E=A*H", "Q1:E=1/2*A*H", "Q2:E=1/2*(A+B)*H", "Q4:A=q(E)|Each face is a square", "Q4:A=c(V)", "Q4:A=q(T/6)|6 equal faces", "Q4:A=U/12|12 equal edges", "Q4:E=A^2", "Q4:V=A^3", "Q4:T=6*A^2|6 equal faces", "Q4:U=12*A|12 equal edges",
    "Qe:V=E*L|Volume of a prism=area of the end" S_X "length", "Q0:L=(T/2-E)/(A+H)", "Qe:L=V/E", "Qe:E=V/L", "Q0:A=E/H", "Q0:H=E/A", "Q1:A=2*E/H", "Q1:H=2*E/A", "Q2:H=2*E/(A+B)",
    "Q2:A=2*E/H-B", "Q2:B=2*E/H-A", "Q0:H=(T/2-A*L)/(A+L)", "Q0:A=(T/2-H*L)/(H+L)", "Q0:T=2*(A*H+A*L+H*L)|6 faces, 3 pairs",
    "Q0:L=U/4-A-H|4 edges of each length", "Q0:H=U/4-A-L|4 edges of each length", "Q0:A=U/4-H-L|4 edges of each length", "Q0:U=4*(A+H+L)|4 edges of each length", "Q0:A?:H?:A=(T/(2*L)-V/L^2+q((T/(2*L)-V/L^2)^2-4*V/L))/2|" PR_Q, "Q0:L?:H?:L=(T/(2*A)-V/A^2+q((T/(2*A)-V/A^2)^2-4*V/A))/2|" PR_Q, "Q0:L?:A?:L=(T/(2*H)-V/H^2+q((T/(2*H)-V/H^2)^2-4*V/H))/2|" PR_Q, SO_R, 0 };
static ge_set_t const pr_set = { pr_f, 19, pr_r, "The end's sides (or its area) and the length", NULL, false, so_post };
#undef SO_Q
#define SO_Q

static sci_field_t const py_f[] = {
    { 'Q', "Base", .opts = "Square|Rectangle|Area known" }, { 'A', "Side of base", "a", 0, SF_POS, .when = 'Q', .on = 3 }, { 'B', "Other side", "b", 0, SF_POS, .when = 'Q', .on = 2 },
    { 'E', "Area of base", "B", 0, SF_POS }, { 'H', "Vertical height", "h", 0, SF_POS }, { 'V', "Volume", "V", 0, SF_POS },
    { 'L', "Height of a side face", "l", 0, SF_POS, .when = 'Q', .on = 1 }, { 'T', "Total surface area", "S", 0, SF_POS, .when = 'Q', .on = 1 }, SO_F };
static char const *const py_r[] = { "Q0:E=A^2", "Q1:E=A*B", "V=1/3*E*H|Volume of a pyramid=\1""1\2""3\2" S_X "area of base" S_X "height", "H=3*V/E", "E=3*V/H", "Q0:A=q(E)", "Q1:A=E/B", "Q1:B=E/A",
    "Q0:H=q(L^2-(A/2)^2)|Pythagoras, half the base", "Q0:L=(T-E)/(2*A)", "Q0:L=q(H^2+(A/2)^2)|Pythagoras, half the base", "Q0:T=E+2*A*L|The base and 4 triangles, each \1""1\2""2\2al", SO_R, 0 };
static ge_set_t const py_set = { py_f, 17, py_r, "The base and the height, or the volume", NULL, false, so_post };

/* a cone with its top cut off: the small cone is similar to the large one */
static sci_field_t const fr_f[] = {
    { 'R', "Large radius (base)", "R", 0, SF_POS }, { 'r', "Small radius (top)", "r", 0, SF_POS }, { 'H', "Height, large cone", "H", 0, SF_POS }, { 'h', "Height, small cone", "h", 0, SF_POS },
    { 'g', "Height of frustum", "g", 0, SF_POS }, { 'L', "Slant, large cone", "L", 0, SF_POS }, { 'l', "Slant, small cone", "l", 0, SF_POS },
    { 'V', "Volume of frustum", "V", 0, SF_POS | SF_IN }, { 'C', "Curved surface area", "C", 0, SF_POS | SF_IN }, { 'T', "Total surface area", "S", 0, SF_POS | SF_IN },
    { 'x', "Hemisphere cut out: r", "x", 0, SF_POS | SF_SOFT, .ph = "radius (empty: none)" }, { 'W', "Volume left", "left", 0, SF_POS | SF_IN } };
#define SIM_C "Similar cones: the lengths are in the same ratio"
static char const *const fr_r[] = { "h=H-g", "H=h+g", "r=l/L*R|" SIM_C, "r=h/H*R|" SIM_C, "R=r*L/l|" SIM_C, "R=r*H/h|" SIM_C, "h=r*g/(R-r)|" SIM_C, "l=r/R*L|" SIM_C, "L=l*R/r|" SIM_C, "h=r/R*H|" SIM_C, "H=h*R/r|" SIM_C,
    "g=H-h", "L=q(R^2+H^2)|Pythagoras", "H=q(L^2-R^2)|Pythagoras", "V=1/3*p*R^2*H-1/3*p*r^2*h|Large cone-small cone", "C=p*R*L-p*r*l|Large cone-small cone", "T=C+p*R^2+p*r^2|Curved surface and two circles", "W=V-2/3*p*x^3|Frustum-hemisphere", "x=c(3*(V-W)/(2*p))|Volume cut out=\1""2\2""3\2" G_PI "x\4""3\2", 0 };
static bool fr_post(void)
{
    double x = isnan(gv['x']) ? 0 : gv['x'], R = gv['R'], H = gv['H'];
    if(x > (H - gv['h']) * 1.005 || (x > gv['r'] * 1.005 && x > R * H / hypot(R, H) * 1.005)) return sci_fail("Check the hemisphere", "It is deeper or wider than the frustum");
    return gv['r'] >= gv['R'] || gv['h'] >= gv['H'] || gv['l'] >= gv['L'] ? sci_fail("Check the values", "The small cone must be smaller") : true;
}
static ge_set_t const fr_set = { fr_f, 12, fr_r, "A radius, and heights or slants of both cones", "The slant height is the longest", false, fr_post };

/* two solids on the same circle */
static sci_field_t const jo_f[] = {
    { 'Q', "Solids", .opts = "Cone, hemisphere|Cylinder, hemisphere|Cylinder, cone" }, { 'R', "Radius", "r", 0, SF_POS }, { 'D', "Diameter", "d", 0, SF_POS },
    { 'H', "Height of the cone", "h", 0, SF_POS, .when = 'Q', .on = 5 }, { 'K', "Height of the cylinder", "k", 0, SF_POS, .when = 'Q', .on = 6 }, { 'Y', "Total height", "y", 0, SF_POS },
    { 'V', "Total volume", "V", 0, SF_POS }, { 'T', "Total surface area", "S", 0, SF_POS | SF_IN }, { 'a', "Hemisphere", "V\xe5\xd1", 0, SF_POS | SF_HIDE }, { 'b', "Cone", "V\xe5\xd2", 0, SF_POS | SF_HIDE },
    { 'c', "Cylinder", "V\xe5\xd3", 0, SF_POS | SF_HIDE }, { 'L', "Slant height", "l", 0, SF_POS | SF_HIDE } };
static char const *const jo_r[] = { "D=2*R", "R=D/2",
    "Q0:H=Y-R|Total height=cone+radius", "Q1:K=Y-R|Total height=cylinder+radius", "Q2:H=Y-K", "Q2:K=Y-H",
    "Q0:a=2/3*p*R^3|Hemisphere: half of \1""4\2""3\2" G_PI "r\4""3\2", "Q1:a=2/3*p*R^3|Hemisphere: half of \1""4\2""3\2" G_PI "r\4""3\2",
    "Q0:b=1/3*p*R^2*H", "Q2:b=1/3*p*R^2*H", "Q1:c=p*R^2*K", "Q2:c=p*R^2*K",
    "Q0:V=a+b", "Q1:V=a+c", "Q2:V=b+c", "Q0:b=V-a|Cone=total-hemisphere", "Q1:c=V-a|Cylinder=total-hemisphere", "Q2:c=V-b|Cylinder=total-cone", "Q2:b=V-c|Cone=total-cylinder",
    "Q0:H=3*b/(p*R^2)", "Q2:H=3*b/(p*R^2)", "Q1:K=c/(p*R^2)", "Q2:K=c/(p*R^2)", "Q0:Y=H+R|Total height=cone+radius", "Q1:Y=K+R|Total height=cylinder+radius", "Q2:Y=H+K",
    "Q0:L=q(R^2+H^2)|Slant height: Pythagoras", "Q2:L=q(R^2+H^2)|Slant height: Pythagoras", "Q0:T=2*p*R^2+p*R*L|Curved surfaces only", "Q1:T=2*p*R^2+2*p*R*K+p*R^2|Curved surfaces and one circle", "Q2:T=p*R*L+2*p*R*K+p*R^2|Curved surfaces and one circle", 0 };
static ge_set_t const jo_set = { jo_f, 12, jo_r, "The radius, and heights or the total volume", "The parts would be too big", false, NULL };

/* the edges are 3 : 4 : 5 : 12 and the volume is known */
static sci_field_t const er_f[] = {
    { 'Q', "Solid", .opts = "Cuboid|Triangular prism|Small boxes in a box" }, { 'A', "Ratio: edge a", NULL, 0, SF_POS | SF_EXACT, .when = 'Q', .on = 3 }, { 'B', "Edge b", NULL, 0, SF_POS | SF_EXACT, .when = 'Q', .on = 3 },
    { 'C', "Edge c, longest side", NULL, 0, SF_POS | SF_EXACT, .when = 'Q', .on = 2 }, { 'L', "Length", NULL, 0, SF_POS | SF_EXACT, .when = 'Q', .on = 3 },
    { 'V', "Volume", NULL, 0, SF_POS, .when = 'Q', .on = 3 }, { 'S', "Surface area", NULL, 0, SF_POS, .when = 'Q', .on = 3 }, { 'T', "All edges together", NULL, 0, SF_POS, .when = 'Q', .on = 3 },
    { 'X', "Large box: its edges", NULL, NULL, SF_ALG | SF_EXACT, .ph = "(60, 40, 30)", .when = 'Q', .on = 4 }, { 'Y', "Small box: its edges", NULL, NULL, SF_ALG | SF_EXACT, .ph = "(10, 8, 5)", .when = 'Q', .on = 4 } };
/* how many small boxes go in, each the same way round: by the edges, not the volumes */
static bool er_fit(void)
{
    double e[2][3], most = 0;
    int w = 0;
    #define ER_WAY(k, i) (((k) < 3 ? (k) + (i) : (k) - (i)) % 3)
    if(!al_start()) return false;
    for(int b = 0; b < 2; b++) {
        cx v[4];
        int n = al_list("XY"[b], "The edges", v, NULL, 4);
        if(al_bad) return false;
        if(n != 3 && n != 1) return sci_fail("Not enough values", "Length, width and height, with commas");
        for(int i = 0; i < 3; i++) if(!((e[b][i] = al_val(v[n == 1 ? 0 : i])) > 0)) return sci_fail("Check the edges", "Numbers more than 0");
    }
    for(int k = 0; k < 6; k++) {
        double t = 1;
        for(int i = 0; i < 3; i++) t *= floor(e[0][i] / e[1][ER_WAY(k, i)] + 1e-9);
        if(t > most) { most = t; w = k; }
    }
    if(!most) return sci_fail("It does not go in", "An edge of the small box is too long");
    for(int i = 0; i < 3; i++) { double d = e[1][ER_WAY(w, i)], q = e[0][i] / d; sci_line("%s" S_D "%s=%s, so %s whole boxes", gn(e[0][i]), gn(d), gn(q), gn(floor(q + 1e-9))); }
    sci_line("Multiply the three: %s", gn(most));
    sci_check("All turned the same way, so that the most fit");
    g_ans("Boxes that fit", most, "");
    return true;
}
static bool er_calc(void)
{
    double a = sci_v('A'), b = sci_v('B'), c = sci_v('C'), l = sci_v('L'), k;
    bool tri = sci_opt('Q') == 1;
    if(sci_opt('Q') == 2) return er_fit();
    if(!tri && isnan(a) && isnan(b) && isnan(l) && sci_has('T')) {      /* only the total: any three lengths with that sum */
        double s = sci_v('T') / 4;
        int x = 0, y = 0, z = 0, m = 0, S = s < 1000 && s == floor(s) ? (int)s : 0;
        sci_line("4 edges of each length: a+b+length=%s" S_D "4=%s", gn(sci_v('T')), gn(s));
        g_ans("a+b+length", s, "");
        for(int i = 1; i < S / 3; i++) { int j = (S - i - 1) / 2, k = S - i - j; if(j > i && i * j * k > m) { m = i * j * k; x = i; y = j; z = k; } }
        if(m) {
            char t[40];
            snprintf(t, sizeof t, "%d, %d, %d", x, y, z);
            sci_line("Any three with that total will do. Different whole numbers, volume as great as can be: %d" S_X "%d" S_X "%d=%d", x, y, z, m);
            sci_ans_text("Edges could be", t);
            g_ans("Their volume", m, "");
            if(sci_has('V')) sci_check(m > sci_v('V') ? "Volume: more than %s" : "Volume: not more than %s", gn(sci_v('V')));
        }
        return true;
    }
    if(isnan(a) || isnan(b) || isnan(l) || (tri && isnan(c))) return sci_fail("Not enough values", "Fill in every number of the ratio");
    if(tri && !G_NEAR(a * a + b * b, c * c, 1e-6)) return sci_fail("The end is not right-angled", "a\xe5\xc2+b\xe5\xc2 is not c\xe5\xc2: c is the longest");
    double v = tri ? a * b * l / 2 : a * b * l, s = tri ? a * b + (a + b + c) * l : 2 * (a * b + a * l + b * l), t = tri ? 2 * (a + b + c) + 3 * l : 4 * (a + b + l);
    double V = sci_has('V') ? sci_v('V') : NAN, S = isnan(V) && sci_has('S') ? sci_v('S') : NAN, T = isnan(V) && isnan(S) && sci_has('T') ? sci_v('T') : NAN;
    if(isnan(V) && isnan(S) && isnan(T)) return sci_fail("Not enough values", "The volume, surface area or total of the edges");
    sci_line("Edges %sk, %sk, %s%s%sk", gn(a), gn(b), tri ? gn(c) : "", tri ? "k, " : "", gn(l));
    if(!isnan(V)) {
        k = cbrt(V / v);
        sci_line("Volume=%s%sk" S_X "%sk" S_X "%sk=%sk\4""3\2", tri ? "\1""1\2""2\2" S_X : "", gn(a), gn(b), gn(l), gn(v));
        sci_line("%sk\4""3\2=%s, k\4""3\2=%s, k=%s", gn(v), gn(V), gn(V / v), gn(k));
    }
    else if(!isnan(S)) { k = sqrt(S / s); sci_line("Surface area=%sk\4""2\2=%s, k\4""2\2=%s, k=%s", gn(s), gn(S), gn(S / s), gn(k)); }
    else { k = T / t; sci_line("All edges=%sk=%s, k=%s", gn(t), gn(T), gn(k)); }
    g_ans("k (one part)", k, "");
    g_ans("Edge a", a * k, "");
    g_ans("Edge b", b * k, "");
    if(tri) g_ans("Edge c", c * k, "");
    g_ans("Length", l * k, "");
    if(tri) sci_line("All edges=2" S_X "(%s+%s+%s)+3" S_X "%s=%s", gn(a * k), gn(b * k), gn(c * k), gn(l * k), gn(t * k));
    else sci_line("All edges=4" S_X "(%s+%s+%s)=%s", gn(a * k), gn(b * k), gn(l * k), gn(t * k));
    if(isnan(T)) g_ans("All edges together", t * k, "");
    if(isnan(V)) g_ans("Volume", v * k * k * k, "");
    if(isnan(S)) g_ans("Surface area", s * k * k, "");
    return true;
}
static char const *const pe_p[] = {
    "Plan\twhat you see from above", "Front elevation\tfrom the front", "Side elevation\tfrom the side", "Every edge you can see is a line", "An edge hidden behind\tdashed line", "A slope seen from the side: a rectangle", "    as high as the solid, not as the slope",
    "#Solid\tplan; elevation", "Cuboid\trectangle; rectangle", "Cylinder\tcircle; rectangle", "Cone\tcircle with a dot; triangle", "Sphere\tcircle; circle", "Hemisphere\tcircle; half circle", "Pyramid\tsquare, diagonals; triangle", "Triangular prism\trectangle(s); triangle",
    "#Widths", "Front elevation\twidth " S_X " height", "Side elevation\tdepth " S_X " height", "Plan\twidth " S_X " depth", "Depth of a cuboid\tvolume \xb9 front area",
    "#Cubes from two elevations", "Most\tfill each place both views allow", "Fewest\tif cubes must share a face, an L:", "    front area + side area - shared tower", "    fewer if cubes may touch at an edge only", 0 };

//--- Shapes, scales -----------------------------------------------------------------------------------------------

static sci_field_t const sa_f[] = {
    { 'Q', "Shape", .opts = "Rectangle|Triangle|Parallelogram|Trapezium" }, { 'A', "Base or length", "a", 0, SF_POS }, { 'B', "Its parallel side", "b", 0, SF_POS, .when = 'Q', .on = 8 },
    { 'H', "Height or width", "h", 0, SF_POS }, { 'R', "Area", "A", 0, SF_POS }, { 'P', "Perimeter", "P", 0, SF_POS, .when = 'Q', .on = 1 } };
static char const *const sa_r[] = { "Q0:R=A*H", "Q1:R=1/2*A*H", "Q2:R=A*H", "Q3:R=1/2*(A+B)*H", "Q0:A=R/H", "Q0:H=R/A", "Q2:A=R/H", "Q2:H=R/A", "Q1:A=2*R/H", "Q1:H=2*R/A", "Q3:H=2*R/(A+B)", "Q3:A=2*R/H-B", "Q3:B=2*R/H-A",
    "Q0:H=P/2-A", "Q0:A=P/2-H", "Q0:P=2*(A+H)", 0 };
static ge_set_t const sa_set = { sa_f, 6, sa_r, "All but one of the lengths and the area", "A side would be 0 or less", false, NULL };

/* shapes joined: their areas added, or what of their edges is outside */
#define JS_S "Rectangle|Triangle|Trapezium|Circle: radius|Semicircle: radius|Quarter circle: radius|Sector: radius, angle|Straight sides"
#define JS_F(k, n, s, l, z) { k, n " shape", .opts = z JS_S }, F_ALG(l, "Its lengths" s, "(with commas)")
static sci_field_t const js_f[] = {
    { 'Q', "Find", .opts = "Area|Perimeter" }, JS_F('A', "1st", "", 'P', ""), JS_F('B', "2nd", " ", 'R', "(none)|"), JS_F('C', "3rd", "  ", 'S', "(none)|"), JS_F('D', "4th", "   ", 'T', "(none)|"),
    { 'K', "The last one is", .opts = "Added|Cut out", .when = 'Q', .on = 1 },
    { 'J', "Joined along", NULL, NULL, SF_ALG | SF_EXACT, .ph = "(the shared side)", .when = 'Q', .on = 2 },
    { 'I', "Parts of a circle", .opts = "All round them|Arc only", .when = 'Q', .on = 2 },
    F_ALG('V', "Total, if given", "(then x is found)"),
    { 'G', "One bag, tin covers", NULL, 0, SF_POS | SF_SOFT, .ph = "(empty: none)" }, { 'E', "Price of one", NULL, 0, SF_POS | SF_SOFT, .ph = "(empty: none)" },
};
static bool js_calc(void)
{
    static char const *const nm[] = { "rectangle", "triangle", "trapezium", "circle", "semicircle", "quarter circle", "sector", "straight sides" };
    static uint8_t const part[] = { 1, 2, 4 };
    if(!al_start()) return false;
    int per = sci_opt('Q'), nl = 0, flat = 0, str = 0, part_n = 0, full = 0, n = 0, s = -1, l1[6], ne = 0, own[16];
    bool only = per && sci_opt('I');
    cx ed[16], rad = 0;                     /* the straight edges, and whose they are */
    char const *w1 = per ? "Perimeter" : "Area";
    cx len[12], v[9], tot = ci(0), one = 0, val = al_in('V', "Total, if given");
    char const *t[9];
    char sum[210] = "", say[40];
    if(al_bad) return false;
    #define JS_PUT(...) snprintf(sum + strlen(sum), sizeof sum - strlen(sum), __VA_ARGS__)
    for(int i = 0; i < 4; i++) {
        int k = sci_opt("ABCD"[i]) - (i > 0);
        if(k < 0) continue;
        cx r = 0;
        bool arc = k > 2 && k < 7;
        if(!per && k == 7) return sci_fail("Not for this shape", "Straight sides are for a perimeter");
        int m = al_list("PRST"[i], "Its lengths", v, t, 9);
        if(al_bad) return false;
        flat += k < 3; str += k == 7; full += k == 3; part_n += k > 3 && k < 7;
        snprintf(say, sizeof say, "%s, %s", per && arc ? "Arc" : w1, nm[k]);
        if(k < 3) {
            if(per && k && m != k + 2) return sci_fail("Lengths missing", k == 1 ? "A perimeter: all 3 sides" : "A perimeter: all 4 sides");
            if(!(r = al_shape(per ? k ? 4 : 3 : k, "PRST"[i], len, &nl, say))) return false;
            if(per && k == 1 && !(al_lets(r, l1)) && !(al_val(r) > 2 * fmax(al_val(v[0]), fmax(al_val(v[1]), al_val(v[2]))))) return sci_fail("Check the sides", "No triangle has them");
            for(int e = 0; e < m && ne < 16; e++) { ed[ne] = v[e]; own[ne++] = n; }
        }
        else if(arc ? m != 1 + (k == 6) : !m) return sci_fail("Lengths missing", k == 6 ? "The radius, then the angle" : arc ? "Only the radius: half the diameter" : "Every outside side, with commas");
        else if(!arc) { r = cas_expand(c_sum(v, m)); al_ln("%s: %t", say, r); }
        else {
            cx a = k == 6 ? v[1] : ci(1), b = ci(k == 6 ? 360 : part[k - 3]), two = c_mul(ci(2), v[0]);
            if(k == 6 && !(al_val(a) > 0 && al_val(a) < 360)) return sci_fail("Check the angle", "The radius first, then an angle under 360" G_DEG);
            if(nl < 12) len[nl++] = v[0];
            if(k < 5) rad = v[0];
            r = c_mul(c_div(a, b), c_mul(c_sym(S_PI), per ? two : c_powi(v[0], 2)));
            al_ln(per ? "%s: %s2" S_X G_PI S_X "%b=%t" : "%s: %s" G_PI S_X "%b\4""2\2=%t", say, k == 3 ? "" : al_say("%s" S_X, al_fr(a, b)), v[0], r);
            if(per && !only && k > 3) {
                r = c_add(r, two);
                al_ln("All round: and 2 radii, 2" S_X "%b: %t", v[0], r);
                ed[ne] = k == 4 ? two : v[0]; own[ne++] = n;
            }
        }
        bool num = !al_lets(r, l1), less = sci_opt('K') && i && (i == 3 || !sci_opt("ABCD"[i + 1]));
        if(num && arc) sci_line("  =%s", gn(al_val(r)));
        char const *rt = num ? gn(al_val(r)) : tx(r);
        JS_PUT("%s%s", less ? "-" : n ? "+" : "", less || (n && *rt == '-') ? al_br(rt) : rt);
        if(!n++) one = r;
        tot = less ? c_sub(tot, r) : c_add(tot, r);
    }
    int nj = per ? al_list('J', "Joined along", v, t, 9) : 0;
    if(al_bad) return false;
    if(flat && (only || str)) return sci_fail("Only outside sides count", "For the other shapes too: Straight sides");
    if(str && part_n && !only) return sci_fail("Straight sides, and a curve", "Pick Arc only: its straight edges are not outside");
    int shared = per && !only && !str && n > 1 ? n - 1 : 0;
    if(full && shared) return sci_fail("Not for this shape", "A circle has no straight side to share");
    if(nj != shared) return sci_fail("Joined along", "One shared side for each shape after the 1st");
    if(rad && n > 1) for(int i = 0; i < ne; i++) if(al_zero(c_sub(ed[i], rad))) { sci_check("!%s is taken as the radius. If it is the diameter, type half of it", tx(rad)); break; }
    for(int i = 0; i < nj; i++) { JS_PUT("-2" S_X "%s", al_br(tx(v[i]))); tot = c_sub(tot, c_mul(ci(2), v[i])); }
    if(nj) sci_line("A shared side is inside: take it from both shapes");
    tot = cas_expand(tot);
    bool letter = al_lets(tot, l1);
    if(n > 1) sci_line("Total: %s=%s", sum, letter ? tx(tot) : gn(al_val(tot)));
    if(val) {
        if((s = al_one(c_rel(R_EQ, tot, val))) < 0) return false;
        al_ln("%t=%t", tot, val);
        if(!al_finish(tot, val, s, len, nl, false)) return false;
        if(al_nr != 1) return !nj;
        snprintf(say, sizeof say, "%s, 1st shape", w1);
        if(n > 1) al_ans(say, cas_simplify(cas_subst(one, s, al_r[0])));
    }
    else if(letter) al_text(w1, tx(tot));
    /* a shared side is no longer than the shapes that share it */
    double x = val ? al_val(al_r[0]) : 0;
    for(int i = 0; i < nj && (val || !letter); i++) {
        double j = al_at(v[i], s, x);
        bool a = false, b = false;
        for(int r = 0; r < ne; r++) if(al_at(ed[r], s, x) >= j * (1 - 1e-9)) { a |= own[r] <= i; b |= own[r] == i + 1; }
        if(!(j > 0) || !a || !b) return sci_fail("Joined along", "It is longer than a side of the shapes");
    }
    if(letter) return true;
    double T = al_val(tot), g = sci_v('G'), e = isnan(g) ? NAN : sci_v('E');
    if(!(T > 0)) return sci_fail("Check the lengths", "Nothing would be left");
    g_ans(w1, T, "");
    if(!c_free_of(tot, S_PI)) al_text(al_say("%s exactly", w1), txj(tot));
    if(isnan(g)) return true;
    double k = ceil(T / g - 1e-9);
    sci_line("%s" S_D "%s=%s, round up: %s", gn(T), gn(g), gn(T / g), gn(k));
    g_ans("How many to buy", k, "");
    if(!isnan(e)) { sci_line("Cost=%s" S_X "%s=%s", gn(k), gn(e), gn(k * e)); sci_ans("Total cost", k * e, "", -2); }
    return true;
}

static char const *const si_n[] = { "A length", "Another length", "Area", "Volume", "Mass" };
static sci_grid_t const si_g = { 5, 3, { "Shape A", "Shape B", "Shape C" }, "nnn", si_n, NULL };
/* 12 : 15 : 5, each to the power pw (a ratio of lengths gives those of areas and volumes) */
static void ge_ints(double const *v, int n, int pw, char *o, int size)
{
    long p, q, l = 1;
    bool ok = true;
    double w[3];
    for(int k = pw; k >= 1; k--) {                  /* from the lengths; else, for a root that goes on, from the powers */
        l = 1;
        ok = true;
        for(int i = 0; i < n; i++) {
            w[i] = k == pw ? v[i] / v[0] : pow(v[i] / v[0], pw);
            if(k < pw && k > 1) { ok = false; break; }
            if(!ge_ratio(w[i], &p, &q)) { ok = false; break; }
            long a = l, b = q;
            while(b) { long t = a % b; a = b; b = t; }
            l = l / a * q;
            if(l > 100000) { ok = false; break; }
        }
        if(ok) { for(int i = 0; i < n; i++) w[i] = floor(w[i] * l + .5); if(k == pw && pw > 1) for(int i = 0; i < n; i++) w[i] = pow(w[i], pw); break; }
    }
    o[0] = 0;
    for(int i = 0; i < n; i++) snprintf(o + strlen(o), size - strlen(o), "%s%s", i ? " : " : "", ok ? gn(w[i]) : sci_n(pow(v[i] / v[0], pw), 4));
}
static bool si_calc(void)
{
    static char const N[] = "ABC";
    static double const pw[] = { 1, 1, 2, 3, 3 };
    double k[3] = { 1, NAN, NAN };                  /* lengths, as many times as A's */
    int cols = 0, from = -1, used = 0;
    char t[80];
    for(int c = 0; c < 3; c++) for(int r = 0; r < 5; r++) if(!isnan(sci_num(r, c))) {
        if(sci_num(r, c) <= 0) return sci_fail("Check the values", "Each must be more than 0");
        cols = c + 1;
    }
    for(int c = 0; c < 3; c++) { bool any = false; for(int r = 0; r < 5; r++) any |= !isnan(sci_num(r, c)); used += any; }
    for(int r = 0; r < 5; r++) for(int c = 0; c < 3; c++) if(from < 0 && !isnan(sci_num(r, c))) from = c;
    if(from > 0) { k[0] = NAN; k[from] = 1; }
    bool same = true, said = false, two = false;
    for(int pass = 0; pass < 3; pass++) for(int r = 0; r < 5; r++) for(int a = 0; a < 3; a++) for(int b = 0; b < 3; b++) {
        double x = sci_num(r, a), y = sci_num(r, b);
        if(a == b || isnan(x) || isnan(y) || isnan(k[a])) continue;
        double f = y / x, l = pw[r] == 1 ? f : pw[r] == 2 ? sqrt(f) : cbrt(f);
        if(!isnan(k[b])) {
            if(pass || a > b || !(r < 2)) { same &= G_NEAR(k[b] / k[a], l, .004); continue; }
            if(isnan(sci_num(1 - r, a)) || isnan(sci_num(1 - r, b))) continue;      /* (A to C, by way of B) */
            two = true;
            sci_line("%s: %s\xb9%s=%s", si_n[r], gn(y), gn(x), gn(f));
            same &= G_NEAR(k[b] / k[a], l, .004);
            continue;
        }
        k[b] = k[a] * l;
        said = true;
        if(r == 1 || r == 0) sci_line("%s: %s\xb9%s=%s", si_n[r], gn(y), gn(x), gn(f));
        else {
            char fr[60];
            snprintf(fr, sizeof fr, "\1%s\2%s\2", gn(y), gn(x));
            sci_line("%s factor, %c to %c: %s%s%s", r == 2 ? "Area" : r == 4 ? "Volume (and mass)" : "Volume", N[a], N[b], fr, strcmp(fr, gf(f, true)) ? "=" : "", strcmp(fr, gf(f, true)) ? gf(f, true) : "");
            sci_line(r == 2 ? "Length factor=\3%s\2=%s" : "Length factor=cube root of %s=%s", gf(f, true), gf(l, true));
        }
    }
    if(!said) return sci_fail("Not enough values", "One row filled in for two shapes");
    if(!same) {
        if(!two) return sci_fail("The values don't agree", "These shapes are not similar");
        sci_ans_text("Similar", "no: the factors are not equal");
        return true;
    }
    if(two) { sci_line("The sides are in the same ratio, so the shapes are similar"); sci_ans_text("Similar", "yes: the factors are equal"); }
    double L[3];
    int n = 0;
    for(int c = 0; c < cols; c++) if(!isnan(k[c])) L[n++] = k[c];
    if(n < used) return sci_fail("Not enough values", "A shape has no row in common with another");
    char h[24], u[60];
    int hn = 0;
    for(int c = 0; c < cols; c++) if(!isnan(k[c])) { if(hn) h[hn++] = ':'; h[hn++] = N[c]; }
    h[hn] = 0;
    ge_ints(L, n, 1, t, sizeof t); snprintf(u, sizeof u, "Lengths %s", h); sci_ans_text(u, t); sci_line("Lengths %s=%s", h, t);
    ge_ints(L, n, 2, t, sizeof t); snprintf(u, sizeof u, "Areas %s", h); sci_ans_text(u, t); sci_line("Areas (square them) %s=%s", h, t);
    ge_ints(L, n, 3, t, sizeof t); snprintf(u, sizeof u, "Volumes %s", h); sci_ans_text(u, t); sci_line("Volumes (cube them) %s=%s", h, t);
    if(n == 3 && L[1] > L[0] && L[2] > L[1]) {      /* one inside the next */
        double d[3] = { L[0] * L[0], L[1] * L[1] - L[0] * L[0], L[2] * L[2] - L[1] * L[1] };
        ge_ints(d, 3, 1, t, sizeof t);
        sci_line("If A is inside B and B inside C, the areas A : between A and B : between B and C are %s", t);
    }
    for(int r = 0; r < 5; r++) for(int c = 0; c < cols; c++) {
        if(!isnan(sci_num(r, c)) || isnan(k[c])) continue;
        for(int a = 0; a < 3; a++) if(!isnan(sci_num(r, a)) && !isnan(k[a])) {
            double f = pow(k[c] / k[a], pw[r]), v = sci_num(r, a) * f;
            char nm[40];
            static char const *const up[] = { "", "", "\4""2\2", "\4""3\2" };
            sci_line("%s, shape %c: %s" S_X "(%s)%s=%s", si_n[r], N[c], gn(sci_num(r, a)), gf(k[c] / k[a], true), up[(int)pw[r]], gn(v));
            snprintf(nm, sizeof nm, "%s, shape %c", si_n[r], N[c]);
            g_ans(nm, v, "");
            break;
        }
    }
    return true;
}

static sci_field_t const sc_f[] = {
    { 'Q', "Scale", .opts = "1 cm is ...|1 : ..." }, { 'S', "1 cm represents", "scale", 0, SF_POS, .when = 'Q', .on = 1 }, { 'U', "in", .opts = "m|km|cm", .when = 'Q', .on = 1 },
    { 'N', "1 :", "n", 0, SF_POS, .when = 'Q', .on = 2 },
    { 'L', "Length on drawing (cm)", NULL, 0, SF_POS }, { 'R', "Real length", NULL, 0, SF_POS }, { 'A', "Area on drawing (cm" S2 ")", NULL, 0, SF_POS }, { 'B', "Real area", NULL, 0, SF_POS } };
static bool sc_calc(void)
{
    int q = sci_opt('Q');
    double s = q ? sci_v('N') : sci_v('S'), L = sci_v('L'), R = sci_v('R'), A = sci_v('A'), B = sci_v('B');
    static char const *const un[] = { "m", "km", "cm" };
    char const *u = q ? "m" : un[sci_opt('U')];
    char u2[8];
    snprintf(u2, sizeof u2, "%s" S2, u);
    if(q && !isnan(s)) { sci_line("1 cm represents %s cm=%s m", gn(s), gn(s / 100)); s /= 100; }
    if(isnan(s)) {
        if(!isnan(L) && !isnan(R)) { s = R / L; sci_line("1 cm represents %s\xb9%s=%s %s", gn(R), gn(L), gn(s), u); }
        else if(!isnan(A) && !isnan(B)) { s = sqrt(B / A); sci_line("Area factor=%s\xb9%s=%s", gn(B), gn(A), gn(B / A)); sci_line("1 cm represents \3%s\2=%s %s", gn(B / A), gn(s), u); }
        else return sci_fail("Not enough values", "The scale, and a length or an area");
        g_ans("1 cm represents", s, u);
        if(q) g_ans("Scale 1 :", s * 100, "");
    }
    if(q && !isnan(R)) sci_check("Real length: %s is counted in metres", gn(R));      /* (its row shows no unit) */
    if(q && !isnan(B)) sci_check("Real area: %s is counted in m" S2, gn(B));
    bool any = isnan(sci_v(q ? 'N' : 'S'));
    if(!isnan(L) != !isnan(R)) {
        any = true;
        if(isnan(R)) { sci_line("Real length=%s" S_X "%s=%s %s", gn(L), gn(s), gn(L * s), u); g_ans("Real length", L * s, u); }
        else { sci_line("Length on drawing=%s\xb9%s=%s cm", gn(R), gn(s), gn(R / s)); g_ans("Length on drawing", R / s, "cm"); }
    }
    if(!isnan(A) != !isnan(B)) {
        any = true;
        sci_line("1 cm" S2 " represents %s\4""2\2=%s %s", gn(s), gn(s * s), u2);
        if(isnan(B)) { sci_line("Real area=%s" S_X "%s=%s %s", gn(A), gn(s * s), gn(A * s * s), u2); g_ans("Real area", A * s * s, u2); }
        else { sci_line("Area on drawing=%s\xb9%s=%s cm" S2, gn(B), gn(s * s), gn(B / s / s)); g_ans("Area on drawing", B / s / s, "cm" S2); }
    }
    return any ? true : sci_fail("Not enough values", "A length or an area, on the drawing or real");
}

//--- Transformations and vectors -------------------------------------------------------------------------------------

static char const *g_pt(double x, double y)         /* "(14.5, 21)", thirds as fractions */
{
    static char t[4][64];
    static int k;
    char *o = t[k = (k + 1) & 3];
    #define G_C(v) (ge_exact(v) || fabs(v) < 1e-10 ? gn(v) : gf(v, false))
    snprintf(o, 64, "(%s, %s)", G_C(x), G_C(y));
    return o;
}
static sci_grid_t const en_g = { 6, 2, { "Corner: x", "y" }, "nn", NULL, NULL };
static sci_field_t const en_f[] = {
    { 'K', "Scale factor", "k", 0, SF_EXACT }, { 'X', "Centre: x", NULL, 0, SF_EXACT }, { 'Y', "Centre: y", NULL, 0, SF_EXACT } };
static bool en_calc(void)
{
    double k = sci_v('K'), X = sci_v('X'), Y = sci_v('Y');
    int n = 0;
    if(isnan(k) || isnan(X) || isnan(Y)) return sci_fail("Not enough values", "The scale factor and the centre (O is 0, 0)");
    if(k == 0) return sci_fail("Check the scale factor", "It can't be 0");
    sci_line("From the centre to each corner, times %s", gf(k, true));
    for(int r = 0; r < 6; r++) {
        double x = sci_num(r, 0), y = sci_num(r, 1);
        if(isnan(x) && isnan(y)) continue;
        if(isnan(x) || isnan(y)) return sci_fail("Not enough values", "Each corner needs its x and its y");
        double a = X + k * (x - X), b = Y + k * (y - Y);
        char nm[40];
        sci_line("%s: from the centre %s in x, %s in y; times %s: %s and %s; image %s", g_pt(x, y), gn(x - X), gn(y - Y), gf(k, true), gn(k * (x - X)), gn(k * (y - Y)), g_pt(a, b));
        snprintf(nm, sizeof nm, "%s goes to", g_pt(x, y));
        sci_ans_text(nm, g_pt(a, b));
        n++;
    }
    if(k < 0) sci_check("Negative: on the other side of the centre, upside down");
    else if(k < 1) sci_check("Between 0 and 1: smaller, nearer the centre");
    return n ? true : sci_fail("Not enough values", "Fill in the corners of the shape");
}

static sci_grid_t const tr_g = { 5, 4, { "x", "y", "Image x", "Image y" }, "nnnn", NULL, NULL };
static sci_field_t const ge_no_f[] = { { 0 } };
static sci_field_t const tr_f[] = { F_ALG('A', "1st mirror line", "(x=2: only if two)"), F_ALG('B', "2nd mirror line", "(x=6)") };
/* the corners reflected in the line of field sym */
static bool tr_mirror(char sym, double (*p)[4], int n)
{
    char const *nm = sym == 'A' ? "1st mirror line" : "2nd mirror line";
    cx e = al_in(sym, nm);
    if(al_bad) return false;
    if(!e || c_type(e) != C_REL || c_kind(e) != R_EQ) return sci_fail(nm, "Type it as x=2, y=-1 or y=x");
    e = c_sub(c_arg(e, 0), c_arg(e, 1));
    cx z[2] = { ci(0), ci(0) }, y1[2] = { ci(0), ci(0) };
    int d = cas_poly(e, AL_X, z, 1), h = d < 0 ? d : cas_poly(z[0], 'Y' - 'A', y1, 1);
    double c = h < 0 ? NAN : al_val(y1[0]), a = d > 0 ? al_val(z[1]) : 0, b = h > 0 ? al_val(y1[1]) : 0;
    if(isnan(a + b + c) || (!a && !b)) return sci_fail(nm, "Type it as x=2, y=-1 or y=x");
    for(int i = 0; i < n; i++) {
        double k = 2 * (a * p[i][2] + b * p[i][3] + c) / (a * a + b * b), x = p[i][2] - k * a, y = p[i][3] - k * b;
        sci_line("In %s: %s goes to %s", al_sh(sci_alg(sym)), g_pt(p[i][2], p[i][3]), g_pt(x, y));
        p[i][2] = x; p[i][3] = y;
    }
    return true;
}
static bool tr_calc(void)
{
    double p[5][4];
    int n = 0;
    if(*sci_alg('A') || *sci_alg('B')) {            /* two reflections, as one move */
        for(n = 0; n < 3; n++) { p[n][0] = p[n][2] = n == 1; p[n][1] = p[n][3] = n == 2; }
        for(int r = 0; r < 20; r++) if(*sci_cell(r / 4, r % 4)) return sci_fail("Too much typed", "The corners, or the two mirror lines");
        sci_line("Follow three points through both mirrors:");
        if(!al_start() || !tr_mirror('A', p, n) || !tr_mirror('B', p, n)) return false;
        goto go;
    }
    n = 0;
    char t[80];
    for(int r = 0; r < 5; r++) {
        int c = 0;
        for(int i = 0; i < 4; i++) c += !isnan(p[n][i] = sci_num(r, i));
        if(!c) continue;
        if(c < 4) return sci_fail("Not enough values", "Each corner and where it went");
        n++;
    }
    if(!n) return sci_fail("Not enough values", "A corner and where it went, 3 of them");
    double dx, dy;
go:
    dx = p[0][2] - p[0][0]; dy = p[0][3] - p[0][1];
    bool tl = true;
    for(int i = 1; i < n; i++) tl &= G_NEAR(p[i][2] - p[i][0], dx, 1e-7) && G_NEAR(p[i][3] - p[i][1], dy, 1e-7);
    if(tl) {
        if(G_NEAR(dx, 0, 1e-9) && G_NEAR(dy, 0, 1e-9) && n > 1) return sci_fail("Nothing has moved", "These corners are invariant");
        sci_line("%s to %s: %s in x, %s in y", g_pt(p[0][0], p[0][1]), g_pt(p[0][2], p[0][3]), gn(dx), gn(dy));
        sci_line("Translation by the vector with %s on top and %s below", gn(dx), gn(dy));
        sci_ans_text("Transformation", "Translation");
        sci_ans_text("Vector, top (x)", gn(dx));
        sci_ans_text("Vector, bottom (y)", gn(dy));
        if(n < 3) sci_check("!From %d corner%s: right if the shape has not turned, flipped or changed size", n, n > 1 ? "s" : "");
        return true;
    }
    double ux = 0, uy = 0, wx = 0, wy = 0;
    for(int i = 1; i < n; i++) if(fabs(p[i][0] - p[0][0]) + fabs(p[i][1] - p[0][1]) > 1e-9) { ux = p[i][0] - p[0][0]; uy = p[i][1] - p[0][1]; wx = p[i][2] - p[0][2]; wy = p[i][3] - p[0][3]; break; }
    double u2 = ux * ux + uy * uy, w2 = wx * wx + wy * wy;
    if(!(u2 > 0) || !(w2 > 0)) return sci_fail("Check the corners", "Two different corners are needed");
    double dot = (ux * wx + uy * wy) / u2, crs = (ux * wy - uy * wx) / u2;
    #define G_ALL(X, Y) ({ bool ok_ = true; for(int i = 0; i < n; i++) { double x = p[i][0], y = p[i][1]; ok_ &= G_NEAR(X, p[i][2], 1e-6) && G_NEAR(Y, p[i][3], 1e-6); } ok_; })
    if(G_NEAR(crs, 0, 1e-9) && !G_NEAR(dot, 1, 1e-9)) {
        double k = dot, X = (p[0][2] - k * p[0][0]) / (1 - k), Y = (p[0][3] - k * p[0][1]) / (1 - k);
        if(G_ALL(X + k * (x - X), Y + k * (y - Y))) {
            if(G_NEAR(k, -1, 1e-9)) {
                sci_line("Each corner goes through the centre to the other side: a half turn");
                sci_line("Centre: half way, %s", g_pt(X, Y));
                if(n < 3) goto more;
                sci_ans_text("Transformation", "Rotation");
                sci_ans_text("Angle", "180" G_DEG);
                sci_ans_text("Centre", g_pt(X, Y));
                return true;
            }
            sci_line("Side of the image\xb9side of the shape: %s\xb9%s=%s", gn(sqrt(w2)), gn(sqrt(u2)), gn(fabs(k)));
            if(k < 0) sci_line("The image is upside down: the scale factor is negative");
            sci_line("The lines through matching corners meet at %s", g_pt(X, Y));
            sci_ans_text("Transformation", "Enlargement");
            sci_ans_text("Scale factor", gf(k, false));
            sci_ans_text("Centre", g_pt(X, Y));
            return true;
        }
    }
    if(!G_NEAR(u2, w2, 1e-7)) return sci_fail("Not one transformation", "The corners don't match: check them, in order");
    if(n < 3) goto more;
    {   /* the same size: turned, or flipped */
        double c = dot, s = crs, d = 2 - 2 * c, a = p[0][2] - (c * p[0][0] - s * p[0][1]), b = p[0][3] - (s * p[0][0] + c * p[0][1]);
        if(d > 1e-9) {
            double X = ((1 - c) * a - s * b) / d, Y = (s * a + (1 - c) * b) / d;
            if(G_ALL(X + c * (x - X) - s * (y - Y), Y + s * (x - X) + c * (y - Y))) {
                double g = atan2(s, c) / G_RAD;
                sci_ans_text("Transformation", "Rotation");
                snprintf(t, sizeof t, "%s" G_DEG " %s", gn(fabs(g)), g > 0 ? "anticlockwise" : "clockwise");
                sci_ans_text("Angle", t);
                sci_ans_text("Centre", g_pt(X, Y));
                sci_line("The same size and not flipped: a rotation of %s about %s", t, g_pt(X, Y));
                return true;
            }
        }
        double f = atan2(uy, ux) + atan2(wy, wx), C = cos(f), Sn = sin(f);      /* f: twice the mirror line's angle */
        double mx = (p[0][0] + p[0][2]) / 2, my = (p[0][1] + p[0][3]) / 2;
        if(G_ALL(mx + C * (x - mx) + Sn * (y - my), my + Sn * (x - mx) - C * (y - my))) {
            sci_line("The same size and flipped: a reflection");
            if(fabs(Sn) < 1e-9 && C < 0) snprintf(t, sizeof t, "x=%s", gn(mx));
            else if(fabs(Sn) < 1e-9) snprintf(t, sizeof t, "y=%s", gn(my));
            else {
                double m = (1 - C) / Sn, k = my - m * mx;
                char ms[24];
                snprintf(ms, sizeof ms, "%s", G_NEAR(m, 1, 1e-9) ? "" : G_NEAR(m, -1, 1e-9) ? "-" : gf(m, false));
                if(fabs(k) < 1e-9) snprintf(t, sizeof t, "y=%sx", ms); else snprintf(t, sizeof t, "y=%sx%s%s", ms, k > 0 ? "+" : "", gf(k, false));
            }
            sci_line("The mirror line goes half way between matching corners, as %s: %s", g_pt(mx, my), t);
            sci_line("Corners on the mirror line don't move: they are invariant");
            sci_ans_text("Transformation", "Reflection");
            sci_ans_text("Mirror line", t);
            return true;
        }
    }
    return sci_fail("Not one transformation", "The corners don't match: check them, in order");
more:
    return sci_fail("Give a third corner", "Two can't tell a turn from a reflection");
}

static char const *const cv_n[] = { "Vector a", "Vector b", "Result" };
static sci_grid_t const cv_g = { 3, 3, { "How many", "Top", "Bottom" }, "nnn", cv_n, NULL };
static sci_field_t const cv_f[] = { { 'Q', "The result is", .opts = "Equal to it|Only parallel" } };
/* "3m-n=5": k0 of m, k1 of n */
static char const *cv_eq(double k0, double k1, double r)
{
    static char t[4][72];
    static int k;
    char *o = t[k = (k + 1) & 3], a[28] = "", b[28] = "";
    if(k0) snprintf(a, sizeof a, "%sm", k0 == 1 ? "" : k0 == -1 ? "-" : gn(k0));
    if(k1) snprintf(b, sizeof b, "%s%sn", k0 && k1 > 0 ? "+" : "", k1 == 1 ? "" : k1 == -1 ? "-" : gn(k1));
    snprintf(o, sizeof t[0], "%s%s=%s", a, b, gn(r));
    return o;
}
/* ma+nb=result by elimination, each step a line: x of m, y of n in the top and the bottom row */
static void cv_steps(double const *x, double const *y, double const *r, double m, double n)
{
    static char const *const T[] = { "Top", "Bottom" };
    for(int c = 0; c < 2; c++) sci_line("%s: %s", T[c], cv_eq(x[c], y[c], r[c]));
    int c = !y[0] ? 0 : !y[1] ? 1 : -1;             /* a row with m alone */
    int e = !x[0] ? 0 : !x[1] ? 1 : -1;             /* a row with n alone */
    if(c < 0 && e >= 0) {
        sci_line("%s: n=%s\xb9%s=%s", T[e], gn(r[e]), gnb(y[e]), gf(n, true));
        double k = x[1 - e];
        sci_line(k == 1 ? "Put it into the other: %sm=%s" : "Put it into the other: %sm=%s, m=%s", k == 1 ? "" : k == -1 ? "-" : gn(k), gf(r[1 - e] - y[1 - e] * n, true), gf(m, true));
        return;
    }
    if(c >= 0) sci_line("%s: m=%s\xb9%s=%s", T[c], gn(r[c]), gnb(x[c]), gf(m, true));
    else {
        double p = y[1], q = y[0];
        bool add = p == -q;
        if(fabs(p) == fabs(q)) p = q = 1;           /* already the same size: add or subtract */
        if(p != 1) sci_line("Top " S_X "%s: %s", gnb(p), cv_eq(x[0] * p, y[0] * p, r[0] * p));
        if(q != 1) sci_line("Bottom " S_X "%s: %s", gnb(q), cv_eq(x[1] * q, y[1] * q, r[1] * q));
        if(add) q = -1;
        double k = x[0] * p - x[1] * q, w = r[0] * p - r[1] * q;
        sci_line(k == 1 ? "%s: %s" : "%s: %s, m=%s", add ? "Add" : "Subtract", cv_eq(k, 0, w), gf(m, true));
        c = 1;
    }
    int o = 1 - c;                                  /* n from a row that has it */
    if(!x[o]) { sci_line("%s: n=%s\xb9%s=%s", T[o], gn(r[o]), gnb(y[o]), gf(n, true)); return; }
    sci_line(y[o] == 1 ? "Put it into the %s one: %sn=%s" : "Put it into the %s one: %sn=%s, n=%s", o ? "bottom" : "top", y[o] == 1 ? "" : y[o] == -1 ? "-" : gn(y[o]), gf(r[o] - x[o] * m, true), gf(n, true));
}
static bool cv_calc(void)
{
    double v[3][3];
    static char const *const C[] = { "", "top", "bottom" };
    static char const *const L[] = { "a", "b", "result" };
    bool none[3];
    for(int r = 0; r < 3; r++) { for(int c = 0; c < 3; c++) v[r][c] = sci_num(r, c); none[r] = isnan(v[r][1]) && isnan(v[r][2]); }
    if(!isnan(v[2][0]) && v[2][0] != 1) return sci_fail("The result is counted once", "Leave its \"How many\" empty");
    v[2][0] = 1;
    bool par = sci_opt('Q'), only = none[1] && isnan(v[1][0]) && none[2];
    if(par || (isnan(v[0][0]) && isnan(v[1][0]))) {         /* ma+nb: how many of each */
        for(int r = 0; r < 3; r++) if(isnan(v[r][1]) || isnan(v[r][2])) return sci_fail("Not enough values", "How many of a, how many of b (1: just a)");
        if(par) {
            /* (m a1+n b1)/(m a2+n b2)=r1/r2 */
            double P = v[0][1] * v[2][2] - v[0][2] * v[2][1], Q = v[1][1] * v[2][2] - v[1][2] * v[2][1];
            sci_line("\1%sa%s%sb\2%sa%s%sb\2=\1%s\2%s\2", gn(v[0][1]), v[1][1] < 0 ? "" : "+", gn(v[1][1]), gn(v[0][2]), v[1][2] < 0 ? "" : "+", gn(v[1][2]), gn(v[2][1]), gn(v[2][2]));
            sci_line("%s(%sa%s%sb)=%s(%sa%s%sb)", gn(v[2][2]), gn(v[0][1]), v[1][1] < 0 ? "" : "+", gn(v[1][1]), gn(v[2][1]), gn(v[0][2]), v[1][2] < 0 ? "" : "+", gn(v[1][2]));
            if(G_NEAR(Q, 0, 1e-12) || G_NEAR(P, 0, 1e-12)) return sci_fail("No rule between a and b", "One of the vectors is parallel to it already");
            sci_line("%sb=%sa", gn(Q), gn(-P));
            char t[40], u[40];
            double f = -P / Q;
            snprintf(t, sizeof t, "%sa", f == 1 ? "" : f == -1 ? "-" : gf(f, false));
            snprintf(u, sizeof u, "%sb", f == 1 ? "" : f == -1 ? "-" : gf(1 / f, false));
            sci_line("b=%s", t);
            sci_ans_text("b in terms of a", t);
            sci_ans_text("a in terms of b", u);
            sci_check("a and b are how many of each vector");
            return true;
        }
        double d = v[0][1] * v[1][2] - v[0][2] * v[1][1];
        if(G_NEAR(d, 0, 1e-12)) return sci_fail("a and b are parallel", "There is no single answer");
        double m = (v[2][1] * v[1][2] - v[2][2] * v[1][1]) / d, n = (v[0][1] * v[2][2] - v[0][2] * v[2][1]) / d;
        cv_steps(&v[0][1], &v[1][1], &v[2][1], m, n);
        sci_ans_text("How many of a", gf(m, false));
        sci_ans_text("How many of b", gf(n, false));
        return true;
    }
    if(only) { v[1][0] = 0; v[1][1] = v[1][2] = 0; }
    if(isnan(v[0][0]) || isnan(v[1][0])) return sci_fail("Not enough values", "How many of a, how many of b (1: just a)");
    bool any = false, whole = true;
    double res[3] = { 0, 0, 0 };
    for(int c = 1; c < 3; c++) {
        int u = -1, k = 0;
        for(int r = 0; r < 3; r++) if(isnan(v[r][c])) { u = r; k++; }
        if(k > 1) return sci_fail("Not enough values", "Leave one vector empty, the one you want");
        if(!k) { if(!G_NEAR(v[0][0] * v[0][c] + v[1][0] * v[1][c], v[2][c], 1e-7)) return sci_fail("The values don't agree", "Clear the vector you want ([DEL])"); whole = false; res[c] = v[2][c]; continue; }
        any = true;
        char nm[24], T[8];
        snprintf(T, sizeof T, "%s", c == 1 ? "Top" : "Bottom");
        double x;
        if(u == 2) {
            x = v[0][0] * v[0][c] + v[1][0] * v[1][c];
            if(only) sci_line("%s: %s" S_X "%s=%s", T, gn(v[0][0]), gnb(v[0][c]), gn(x));
            else sci_line("%s: %s" S_X "%s%s%s%s%s" S_X "%s%s%s=%s", T, gn(v[0][0]), v[0][c] < 0 ? "(" : "", gn(v[0][c]), v[0][c] < 0 ? ")" : "", v[1][0] < 0 ? "" : "+", gn(v[1][0]), v[1][c] < 0 ? "(" : "", gn(v[1][c]), v[1][c] < 0 ? ")" : "", gn(x));
            v[2][c] = x;
        }
        else {
            int o = 1 - u;
            if(v[u][0] == 0) return sci_fail("Check the values", "How many of it can't be 0");
            x = (v[2][c] - v[o][0] * v[o][c]) / v[u][0];
            sci_line("%s: %s%s=%s-%s" S_X "%s%s%s=%s, %s=%s", T, v[u][0] == 1 ? "" : v[u][0] == -1 ? "-" : gn(v[u][0]), L[u], gn(v[2][c]), gnb(v[o][0]), v[o][c] < 0 ? "(" : "", gn(v[o][c]), v[o][c] < 0 ? ")" : "", gn(v[2][c] - v[o][0] * v[o][c]), L[u], gf(x, true));
        }
        res[c] = x;
        snprintf(nm, sizeof nm, "%s, %s", u == 2 ? "Result" : cv_n[u], C[c]);
        g_ans(nm, x, "");
    }
    if(!any) return sci_fail("Nothing to find", "Clear the one you want ([DEL])");
    if(whole) {
        double l = sqrt(res[1] * res[1] + res[2] * res[2]);
        sci_line("To draw it: %s %s, %s %s, with an arrow", gn(fabs(res[1])), res[1] < 0 ? "left" : "right", gn(fabs(res[2])), res[2] < 0 ? "down" : "up");
        sci_line("Its length: \3%s\4""2\2+%s\4""2\2\2=%s", gn(fabs(res[1])), gn(fabs(res[2])), gn(l));
        g_ans("Its length", l, "");
    }
    return true;
}

/* vectors in a and b along a path: each row two letters (a vector that is given, or empty: wanted) or three (M on OR: OMR and
   its ratio OM : MR; empty: are they in a line?) */
static sci_grid_t const vp_g = { 9, 4, { "Letters", "a / ratio", "b / ratio", "3rd" }, "vnnn", NULL, NULL };
static sci_field_t const vp_f[] = { { 'Q', "3rd column is", .opts = "c|kb|ka" } };
#define VSEG 24
static struct { char p, q; double v[3]; } vs[VSEG];
static int nvs;
static char const *vt(double const *v)              /* 1/2 a - 3b */
{
    static char t[6][100];
    static int k;
    static char const *const b3[] = { "c", "kb", "ka" };
    char *o = t[k = (k + 1) % 6];
    o[0] = 0;
    for(int i = 0; i < 3; i++) {
        if(fabs(v[i]) < 1e-9) continue;
        char const *b = i == 0 ? "a" : i == 1 ? "b" : b3[sci_opt('Q')];
        double m = fabs(v[i]);
        snprintf(o + strlen(o), 100 - strlen(o), "%s%s%s", v[i] < 0 ? "-" : o[0] ? "+" : "", G_NEAR(m, 1, 1e-9) ? "" : gf(m, true), b);
    }
    if(!o[0]) strcpy(o, "0");
    return o;
}
static char const *vplain(double const *v)          /* 1/18(-a+10b+8kb), for an answer's row */
{
    static char t[100];
    static char const *const b3[] = { "c", "kb", "ka" };
    long p, q, l = 1, g = 0;
    for(int i = 0; i < 3; i++) {
        if(!ge_ratio(v[i], &p, &q)) { l = 0; break; }
        long a = l, b = q;
        while(b) { long r = a % b; a = b; b = r; }
        l = l / a * q;
    }
    if(!l || l > 9999) l = 1;
    for(int i = 0; i < 3; i++) { long a = labs(lround(v[i] * l)), b = g; while(b) { long r = a % b; a = b; b = r; } g = a; }
    char in[80] = "";
    int n = 0;
    if(l == 1) g = 1;
    if(g < 1) g = 1;
    for(int i = 0; i < 3; i++) {
        double m = v[i] * l / g;
        if(fabs(m) < 1e-9) continue;
        n++;
        snprintf(in + strlen(in), sizeof in - strlen(in), "%s%s%s", m < 0 ? "-" : in[0] ? "+" : "", G_NEAR(fabs(m), 1, 1e-9) ? "" : gn(fabs(m)), i == 0 ? "a" : i == 1 ? "b" : b3[sci_opt('Q')]);
    }
    if(!n) return "0";
    if(l == 1) return strcpy(t, in);
    bool neg = n == 1 && in[0] == '-';
    snprintf(t, sizeof t, n > 1 ? "%s%ld/%ld(%s)" : "%s%ld/%ld%s", neg ? "-" : "", g, l, in + neg);
    return t;
}
static char const *v_fac(double f, bool frac) { return f == 1 ? "" : f == -1 ? "-" : gf(f, frac); }
static void v_add(char p, char q, double const *v, double k)
{
    if(nvs == VSEG) return;
    vs[nvs].p = p; vs[nvs].q = q;
    for(int i = 0; i < 3; i++) vs[nvs].v[i] = v[i] * k;
    nvs++;
}
/* the shortest way from p to q; its lines when say */
static bool v_path(char p, char q, double *v, bool say)
{
    int8_t by[26], fr[26];
    uint8_t que[26];
    int h = 0, n = 0;
    memset(by, -1, sizeof by);
    memset(fr, -1, sizeof fr);
    que[n++] = (uint8_t)(p - 'A');
    fr[p - 'A'] = (int8_t)(p - 'A');
    while(h < n) {
        int x = que[h++];
        for(int i = 0; i < nvs; i++) {
            int a = vs[i].p - 'A', b = vs[i].q - 'A', y = a == x ? b : b == x ? a : -1;
            if(y < 0 || fr[y] >= 0) continue;
            fr[y] = (int8_t)x; by[y] = (int8_t)i;
            que[n++] = (uint8_t)y;
        }
    }
    int e = q - 'A';
    if(fr[e] < 0) return false;
    char way[27];
    int w = 0;
    for(int x = e; ; x = fr[x]) { way[w++] = (char)('A' + x); if(x == p - 'A') break; }
    v[0] = v[1] = v[2] = 0;
    char a[90] = "", b[230] = "";
    for(int i = w - 1; i > 0; i--) {
        int s = by[way[i - 1] - 'A'];
        double g = vs[s].p == way[i] ? 1 : -1, u[3];
        for(int c = 0; c < 3; c++) { u[c] = vs[s].v[c] * g; v[c] += u[c]; }
        char const *t = vt(u);
        snprintf(a + strlen(a), sizeof a - strlen(a), "%s%c%c", a[0] ? "+" : "", way[i], way[i - 1]);
        int terms = 0;
        for(int c = 0; c < 3; c++) terms += fabs(u[c]) > 1e-9;
        if(strlen(b) + strlen(t) < sizeof b - 4) snprintf(b + strlen(b), sizeof b - strlen(b), terms > 1 && b[0] ? "%s(%s)" : "%s%s", b[0] && (terms > 1 || t[0] != '-') ? "+" : "", t);
    }
    if(say && w > 2) { sci_line("%c%c=%s", p, q, a); char const *t = vt(v); if(strcmp(t, b)) sci_line("  =%s=%s", b, t); else sci_line("  =%s", b); }
    else if(say) sci_line("%c%c=%s", p, q, vt(v));
    return true;
}
#define VP_PAR "A parallelogram? Type its 4 letters as a row"
/* v is u times *f */
static bool v_times(double const *v, double const *u, double *f)
{
    int big = fabs(u[0]) > 1e-9 ? 0 : fabs(u[1]) > 1e-9 ? 1 : 2;
    *f = fabs(u[big]) > 1e-9 ? v[big] / u[big] : NAN;
    bool par = fabs(*f) > 1e-9;
    for(int i = 0; i < 3; i++) par = par && fabs(v[i] - *f * u[i]) < 1e-9;
    return par;
}
static bool v_same(double const *v, double const *u) { return G_NEAR(v[0], u[0], 1e-9) && G_NEAR(v[1], u[1], 1e-9) && G_NEAR(v[2], u[2], 1e-9); }
static bool v_two(char const *l) { char t[40]; snprintf(t, sizeof t, "%s: two different values", l); return sci_fail(t, "The rows don't agree"); }
static bool vp_calc(void)
{
    char L[9][5];
    double c[9][3], found[9][3];
    int n = 0, kind[9];                             /* 0 given, 1 wanted, 2 a ratio, 3 in a line? 4 a parallelogram */
    char t[80];
    nvs = 0;
    for(int r = 0; r < 9; r++) {
        char const *s = sci_cell(r, 0);
        int any = 0, l = (int)strlen(s);
        for(int i = 0; i < 3; i++) { c[n][i] = sci_num(r, i + 1); any += !isnan(c[n][i]); }
        if(!l && !any) continue;
        bool ok = l == 2 || l == 3 || (l == 4 && !any);
        for(int i = 0; i < l && ok; i++) { L[n][i] = (char)toupper((unsigned char)s[i]); ok = isalpha((unsigned char)s[i]); for(int j = 0; j < i; j++) ok &= L[n][j] != L[n][i]; }
        if(!ok) { snprintf(t, sizeof t, "Row %d: 2 letters, 3 in a line, 4 a parallelogram", r + 1); return sci_fail("Check the letters", t); }
        L[n][l] = 0;
        if(l == 3 && any && (isnan(c[n][0]) || isnan(c[n][1]) || !isnan(c[n][2]) || c[n][0] <= 0 || c[n][1] <= 0)) { snprintf(t, sizeof t, "%s: its ratio is two numbers", L[n]); return sci_fail("Check the ratio", t); }
        kind[n] = l == 4 ? 4 : l == 2 ? !any : any ? 2 : 3;
        for(int i = 0; i < 3; i++) if(isnan(c[n][i])) c[n][i] = 0;
        if(kind[n] == 0) {
            double v[3];
            if(v_path(L[n][0], L[n][1], v, false) && !v_same(v, c[n])) return v_two(L[n]);
            v_add(L[n][0], L[n][1], c[n], 1);
        }
        n++;
    }
    int want = 0, seek = 0, given = nvs;
    for(int r = 0; r < n; r++) want += kind[r] & 1, seek += kind[r] == 1;
    if(!given) return sci_fail("Not enough values", "A row for each vector given: OA, 1 in a");
    if(!want) return sci_fail("Nothing to find", "A row with the letters you want, no numbers");
    bool did = true, done[9] = { false };
    while(did) {
        did = false;
        for(int r = 0; r < n; r++) if(kind[r] == 4) for(int k = 0; k < 4; k++) {      /* PQRS: PQ=SR, QR=PS */
            static char const o[4][4] = { { 0, 1, 3, 2 }, { 3, 2, 0, 1 }, { 1, 2, 0, 3 }, { 0, 3, 1, 2 } };
            char const *l = L[r], *z = o[k];
            double v[3], u[3];
            if(!v_path(l[(int)z[0]], l[(int)z[1]], v, false)) continue;
            if(v_path(l[(int)z[2]], l[(int)z[3]], u, false)) { if(!v_same(v, u)) return v_two(l); continue; }
            v_add(l[(int)z[2]], l[(int)z[3]], v, 1);
            sci_line("%c%c=%c%c=%s: opposite sides of a parallelogram", l[(int)z[2]], l[(int)z[3]], l[(int)z[0]], l[(int)z[1]], vt(v));
            did = true;
        }
        for(int r = 0; r < n; r++) if(kind[r] == 2 && !done[r]) {
            char P = L[r][0], M = L[r][1], R = L[r][2];
            double m = c[r][0], k = c[r][1], v[3], u[3];
            if(v_path(P, R, v, false)) {
                if(v_path(P, M, u, false)) { for(int i = 0; i < 3; i++) v[i] *= m / (m + k); if(!v_same(u, v)) return v_two(L[r]); done[r] = true; continue; }
                v_path(P, R, v, true);
                v_add(P, M, v, m / (m + k));
                v_add(M, R, v, k / (m + k));
                sci_line("%c%c=\1%s\2%s\2%c%c=%s", P, M, gn(m), gn(m + k), P, R, vt(vs[nvs - 2].v));
            }
            else if(v_path(P, M, v, false)) { v_path(P, M, v, true); v_add(M, R, v, k / m); sci_line("%c%c=%s%c%c=%s", M, R, k == m ? "" : gf(k / m, true), P, M, vt(vs[nvs - 1].v)); }
            else if(v_path(M, R, v, false)) { v_path(M, R, v, true); v_add(P, M, v, m / k); sci_line("%c%c=%s%c%c=%s", P, M, k == m ? "" : gf(m / k, true), M, R, vt(vs[nvs - 1].v)); }
            else continue;
            done[r] = did = true;
        }
    }
    for(int r = 0; r < n; r++) if(kind[r] == 2 && !done[r]) sci_check("Not used: %s", L[r]);
    for(int r = 0; r < n; r++) {
        double v[3], w[3];
        if(kind[r] == 1) {
            if(!v_path(L[r][0], L[r][1], v, true)) { snprintf(t, sizeof t, "No way from %c to %c with these vectors", L[r][0], L[r][1]); return sci_fail(t, VP_PAR); }
            snprintf(t, sizeof t, "%s", vplain(v));
            sci_ans_text(L[r], t);
            memcpy(found[r], v, sizeof v);
            double f;
            for(int k = 0; k < r; k++) if(kind[k] == 1) {       /* beside the others that are wanted */
                bool par = v_times(v, found[k], &f);
                if(!par) { sci_line("%s is not a multiple of %s: not parallel", L[r], L[k]); continue; }
                char const *m = v_fac(f, true);
                sci_line("%s=%s(%s)=%s%s, a multiple: %s and %s are parallel", L[r], m, vt(found[k]), m, L[k], L[k], L[r]);
                sci_line(G_NEAR(fabs(f), 1, 1e-9) ? "They have the same length" : "%s is %s times as long as %s", L[r], gf(fabs(f), true), L[k]);
                char nm[12];
                snprintf(nm, sizeof nm, "%s and %s", L[k], L[r]);
                snprintf(t, sizeof t, "parallel, %s=%s%s", L[r], v_fac(f, false), L[k]);
                sci_ans_text(nm, t);
            }
            for(int g = 0; g < given; g++) {        /* is it parallel to one that is given? */
                double *u = vs[g].v;
                if((vs[g].p == L[r][0] && vs[g].q == L[r][1]) || !v_times(u, u, &f)) continue;
                bool par = v_times(v, u, &f);
                char a[100];
                snprintf(a, sizeof a, "%s", vt(u));
                if(par) sci_line("%s=%s(%s), a multiple of %c%c: parallel to it", L[r], v_fac(f, true), a, vs[g].p, vs[g].q);
                else if(seek < 2) sci_line("%s is not a multiple of %s: not parallel to %c%c", L[r], a, vs[g].p, vs[g].q);
            }
        }
        if(kind[r] == 3) {
            if(!v_path(L[r][0], L[r][1], v, false) || !v_path(L[r][1], L[r][2], w, false)) { snprintf(t, sizeof t, "No way along %s with these vectors", L[r]); return sci_fail(t, VP_PAR); }
            v_path(L[r][0], L[r][1], v, true);
            v_path(L[r][1], L[r][2], w, true);
            double f;
            bool par = v_times(v, w, &f);
            char a = L[r][0], b = L[r][1], d = L[r][2];
            if(par) {
                sci_line("%c%c=%s" S_X "%c%c, a multiple, so %c%c and %c%c are parallel", a, b, gf(f, true), b, d, a, b, b, d);
                sci_line("Both go through %c, so %c, %c and %c are on a straight line", b, a, b, d);
                snprintf(t, sizeof t, "yes, %c%c=%s%c%c", a, b, f == 1 ? "" : gf(f, false), b, d);
                sci_ans_text("In a straight line", t);
                double q[2] = { fabs(f), 1 };
                if(f > 0) { char s[40], z[24]; ge_ints(q, 2, 1, s, sizeof s); snprintf(z, sizeof z, "%c%c : %c%c", a, b, b, d); sci_ans_text(z, s); }
            }
            else {
                sci_line("%c%c is not a multiple of %c%c: not parallel", a, b, b, d);
                sci_ans_text("In a straight line", "no");
            }
        }
    }
    return true;
}

static char const *const pl_n[] = { "A, first", "B, middle", "C, last" };
static sci_grid_t const pl_g = { 3, 2, { "x", "y" }, "nn", pl_n, NULL };
static sci_field_t const pl_f[] = { { 'M', "AB : BC, 1st number", NULL, 0, SF_POS | SF_EXACT }, { 'N', "2nd number", NULL, 0, SF_POS | SF_EXACT } };
static bool pl_calc(void)
{
    double p[3][2], m = sci_v('M'), n = sci_v('N');
    int u = -1, k = 0;
    for(int r = 0; r < 3; r++) {
        for(int c = 0; c < 2; c++) p[r][c] = sci_num(r, c);
        if(isnan(p[r][0]) != isnan(p[r][1])) return sci_fail("Not enough values", "Each point needs its x and its y");
        if(isnan(p[r][0])) { u = r; k++; }
    }
    if(k > 1) return sci_fail("Not enough values", "Two points, and the ratio AB : BC");
    if(!k) {                                        /* the ratio, if they are in a line */
        double ax = p[1][0] - p[0][0], ay = p[1][1] - p[0][1], bx = p[2][0] - p[1][0], by = p[2][1] - p[1][1];
        if(!G_NEAR(ax * by, ay * bx, 1e-9)) return sci_fail("Not in a straight line", "The steps A to B and B to C are not parallel");
        double a = fabs(ax) > fabs(ay) ? ax : ay, b = fabs(ax) > fabs(ay) ? bx : by, q[2] = { a, b };
        if(!(a / b > 0)) return sci_fail("B is not between A and C", "Type them in order along the line");
        char t[60];
        sci_line("A to B: %s in x, %s in y", gn(ax), gn(ay));
        sci_line("B to C: %s in x, %s in y", gn(bx), gn(by));
        ge_ints(q, 2, 1, t, sizeof t);
        sci_line("AB : BC=%s", t);
        sci_ans_text("AB : BC", t);
        return true;
    }
    if(isnan(m) || isnan(n)) return sci_fail("Not enough values", "The ratio AB : BC (middle point: 1 : 1)");
    double r[2];
    static char const N[] = "ABC";
    int from = u == 2 ? 0 : u == 1 ? 0 : 2, to = u == 1 ? 2 : 1;
    double have = u == 1 ? m + n : u == 2 ? m : n, take = u == 1 ? m : m + n;       /* parts from..to, parts from..the point wanted */
    for(int c = 0; c < 2; c++) {
        double d = p[to][c] - p[from][c];
        r[c] = p[from][c] + d / have * take;
        sci_line("%c: %c to %c is %s-%s%s%s=%s, %s part%s", c ? 'y' : 'x', N[from], N[to], gn(p[to][c]), p[from][c] < 0 ? "(" : "", gn(p[from][c]), p[from][c] < 0 ? ")" : "", gn(d), gn(have), have == 1 ? "" : "s");
        sci_line("  %c to %c is %s part%s: %s\xb9%s" S_X "%s=%s", N[from], N[u], gn(take), take == 1 ? "" : "s", gn(d), gn(have), gn(take), gf(d / have * take, true));
        sci_line("  %s%s%s=%s", gn(p[from][c]), d / have * take < 0 ? "" : "+", gf(d / have * take, true), gf(r[c], true));
    }
    sci_ans_text(u == 0 ? "A" : u == 1 ? "B (between)" : "C (beyond B)", g_pt(r[0], r[1]));
    return true;
}

static char const *const pp_n[] = { "1st line: at", "   and at", "New line: at", "   and at" };
static sci_grid_t const pp_g = { 4, 2, { "x", "y" }, "nn", pp_n, NULL };
static sci_field_t const pp_f[] = {
    { 'Q', "The new line is", .opts = "At right angles|Parallel" }, { 'M', "Gradient of 1st line", NULL, 0, SF_EXACT, .ph = "if given" } };
static bool pp_calc(void)
{
    double p[4][2], m = sci_has('M') ? sci_v('M') : NAN;
    for(int r = 0; r < 4; r++) for(int c = 0; c < 2; c++) p[r][c] = sci_num(r, c);
    #define FULL(r) (!isnan(p[r][0]) && !isnan(p[r][1]))
    bool up = false, q = sci_opt('Q');
    if(FULL(0) && FULL(1)) {
        double dx = p[1][0] - p[0][0], dy = p[1][1] - p[0][1];
        if(!dx && !dy) return sci_fail("Check the points", "They are the same point");
        if(!isnan(m) && (!dx || !G_NEAR(dy / dx, m, 1e-6))) return sci_fail("The values don't agree", "The gradient is not that of the two points");
        up = !dx;
        if(up) sci_line("The 1st line is vertical");
        else {
            m = dy / dx;
            sci_line("Gradient of 1st line=\1%s-%s%s%s\2%s-%s%s%s\2=%s", gn(p[1][1]), p[0][1] < 0 ? "(" : "", gn(p[0][1]), p[0][1] < 0 ? ")" : "", gn(p[1][0]), p[0][0] < 0 ? "(" : "", gn(p[0][0]), p[0][0] < 0 ? ")" : "", gf(m, true));
        }
    }
    else if(isnan(m)) return sci_fail("Not enough values", "Two points of the 1st line, or its gradient");
    if(!FULL(2)) return sci_fail("Not enough values", "The point that the new line goes through");
    bool vert = up;
    double g = m;
    if(!q) {
        vert = !up && m == 0;
        g = up ? 0 : -1 / m;
        if(vert) sci_line("At right angles to a horizontal line: vertical");
        else if(up) sci_line("At right angles to a vertical line: horizontal, gradient 0");
        else sci_line("Gradient at right angles=-1\xb9(%s)=%s", gf(m, true), gf(g, true));
    }
    else if(!up) sci_line("Parallel: the same gradient, %s", gf(g, true));
    double x = p[2][0], y = p[2][1], c = y - g * x;
    char t[60];
    if(vert) { snprintf(t, sizeof t, "x=%s", gn(x)); sci_line("%s", t); sci_ans_text("New line", t); }
    else {
        char ms[24];
        snprintf(ms, sizeof ms, "%s", g == 1 ? "" : g == -1 ? "-" : gf(g, true));
        g_ans("Gradient of new line", g, "");
        sci_line("y=mx+c through (%s, %s): %s=%s" S_X "%s%s%s+c", gn(x), gn(y), gn(y), gf(g, true), x < 0 ? "(" : "", gn(x), x < 0 ? ")" : "");
        sci_line("c=%s", gf(c, true));
        if(g == 0) sci_line("y=%s", gf(c, true));
        else if(fabs(c) < 1e-9) sci_line("y=%sx", ms);
        else sci_line("y=%sx%s%s", ms, c > 0 ? "+" : "", gf(c, true));
        snprintf(ms, sizeof ms, "%s", g == 1 ? "" : g == -1 ? "-" : gf(g, false));
        if(g == 0) snprintf(t, sizeof t, "y=%s", gf(c, false));
        else if(fabs(c) < 1e-9) snprintf(t, sizeof t, "y=%s%s%sx", strchr(ms, '/') ? "(" : "", ms, strchr(ms, '/') ? ")" : "");
        else snprintf(t, sizeof t, "y=%s%s%sx%s%s", strchr(ms, '/') ? "(" : "", ms, strchr(ms, '/') ? ")" : "", c > 0 ? "+" : "", gf(c, false));
        sci_ans_text("New line", t);
    }
    if(isnan(p[3][0]) != isnan(p[3][1])) {
        if(!isnan(p[3][0])) {
            if(vert) return sci_fail("The new line is vertical", "Every y is on it, or none");
            double v = g * p[3][0] + c;
            sci_line("At x=%s: y=%s" S_X "%s%s%s%s%s=%s", gn(p[3][0]), gf(g, true), p[3][0] < 0 ? "(" : "", gn(p[3][0]), p[3][0] < 0 ? ")" : "", c < 0 ? "" : "+", gf(c, true), gf(v, true));
            g_ans("Missing y", v, "");
        }
        else {
            if(!vert && g == 0) return sci_fail("The new line is horizontal", "Every x is on it, or none");
            double v = vert ? x : (p[3][1] - c) / g;
            if(!vert) sci_line("At y=%s: %s=%sx%s%s, x=%s", gn(p[3][1]), gn(p[3][1]), gf(g, true), c < 0 ? "" : "+", gf(c, true), gf(v, true));
            g_ans("Missing x", v, "");
        }
    }
    else if(FULL(3)) {
        bool on = vert ? G_NEAR(p[3][0], x, 1e-9) : G_NEAR(p[3][1], g * p[3][0] + c, 1e-9);
        if(!vert) sci_line("At x=%s: y=%s", gn(p[3][0]), gn(g * p[3][0] + c));
        sci_ans_text("The other point is on it", on ? "yes" : "no");
    }
    return true;
}

//--- The lists --------------------------------------------------------------------------------------------------------

static ge_set_t const *const ge_sets[13] = { &at_set, &bx_set, &pg_set, &ci_set, &se_set, &cy_set, &co_set, &sp_set, &pr_set, &py_set, &fr_set, &jo_set, &sa_set };
enum { GS_AT, GS_BX, GS_PG, GS_CI, GS_SE, GS_CY, GS_CO, GS_SP, GS_PR, GS_PY, GS_FR, GS_JO, GS_SA };
#define GE_FORM(n, k, fld, set, ...) SCI_FORM(n, k, fld, NULL, .lets = true, .calc = ge_calc, .arg = set, __VA_ARGS__)
#define GE_CALC(n, k, fld, fn, ...) SCI_FORM(n, k, fld, NULL, .calc = fn, __VA_ARGS__)
#define ONE_UNIT "All lengths in the same unit: change them first."
#define SOLID_N ONE_UNIT "|A volume may be typed as it is worked out: 6" S3 ", or 120" G_PI ".|Then: the time to fill it, its mass, or litres.|Letters: 3a goes in as it is, every length with the same letter."

static sci_form_t const ge_tri[] = {
    GE_CALC("Right-Angled Triangle", "right angled triangle pythagoras theorem hypotenuse trigonometry sohcahtoa sin cos tan opposite adjacent side length angle ladder diagonal rectangle lower upper bound", ra_f, ra_calc,
        .note = "The hypotenuse faces the right angle (the little square) and is the longest side.|Opposite faces the angle you know or want; adjacent is next to it.|Only two short sides? Type them as opposite and adjacent.|The diagonal of a rectangle is the hypotenuse of a right-angled triangle.|Sides rounded to the nearest 0.1: type 0.1 for the bounds of the angle."),
    GE_CALC("Two Right Triangles", "two right angled triangles joined shared common side pythagoras trigonometry sin cos tan", rt_f, rt_calc,
        .note = "For two right-angled triangles with one side in common.|First say what that side is in each: the hypotenuse, facing the angle, or next to it.|Then the two values of one triangle and the one of the other."),
    GE_CALC("Sine Rule", "sine rule triangle side angle obtuse acute not right angled", sr_f, sr_calc,
        .note = "Side a faces angle A, side b faces angle B.|Two sides with the angle between them, or three sides: the cosine rule, in Solve a Question > Triangle.|Two sides and an angle that is not between them can fit two triangles: an acute and an obtuse angle."),
    GE_FORM("Area: 1/2 ab sin C", "area of triangle half ab sin c two sides angle between included equal regular", at_f, GS_AT, .note = "The angle is between the two sides.|Any one of the four can be found.|In a regular polygon two sides and a diagonal make an isosceles triangle."),
    GE_FORM("3-D: Line and Base", "3d three dimensional cuboid prism pyramid diagonal angle between line and plane base size of the angle pythagoras trigonometry", bx_f, GS_BX,
        .note = "The angle between a line and the base is in the upright triangle: height, line, and its shadow on the base.|For a line inside a prism, length and width are how far it goes along and across, height how far up."),
    GE_CALC("Congruence Proof", "prove triangle congruent congruence proof sss sas asa aas rhs triangles equal common reasons", cp_f, cp_calc, .exact = true,
        .note = "Matching order: in ACE and DBE, A goes with D, C with B.|For each side or angle you know is equal, pick why."),
    { .name = "Congruent, Similar", .keys = "congruent congruence reason reasons sss sas asa aas rhs similar triangles prove proof tangents equal", .page = cong_p },
};
static sci_form_t const ge_ang[] = {
    GE_CALC("Angles with x", "angles angle x triangle straight line quadrilateral point isosceles equilateral trapezium parallelogram kite rhombus parallel lines co interior vertically opposite alternate corresponding missing ratio", an_f, an_calc, .grid = &an_g,
        .note = "A row for each angle: 2x+15 is 2 and 15; a plain 70 is only a Number; an angle you want is 1 in Number of x.|Equal: alternate, corresponding, vertically opposite, or the base angles of an isosceles triangle.|A quadrilateral's angles in order round the shape.|Angles in the ratio 2 : 1 are 2x and x: 2 and 1 in Number of x."),
    { .name = "Angle Reasons", .keys = "angles angle reasons reason parallel lines alternate corresponding co interior vertically opposite isosceles kite rhombus quadrilateral give a reason for each stage", .page = ar_p },
    GE_FORM("Regular Polygon", "regular polygon interior exterior angle angles sides pentagon hexagon heptagon octagon nonagon decagon dodecagon sum number of sides", pg_f, GS_PG),
    GE_CALC("Circle Theorem Angle", "circle theorem theorems angle centre circumference semicircle cyclic quadrilateral tangent radius chord alternate segment ratio straight lines", ct_f, ct_calc,
        .note = "Pick what the diagram shows, type the angle.|At the edge: its corner is on the circle.|Write the theorem's words as the working shows them: they are a mark.|Letters name the angles. Centre O: ABC, C at the edge. Semicircle: ABC, the angle at A. Cyclic: ABCD, the angle at A. Two tangents: ABP from P.|Cyclic, sides meet: AB and ED of ABDE meet at C: ABDEC. The angle is DBC, the ratio EAB : BCD."),
    { .name = "Circle Theorems", .keys = "circle theorems theorem reasons centre circumference cyclic tangent chord segment sector arc radius diameter parts names region", .page = th_p },
    GE_CALC("Bearings", "bearing bearings back north south east west due", bg_f, bg_calc, .note = "A bearing is measured clockwise from north, with three figures.|\"B is south of A and west of C\": pick B from both A and C."),
    GE_CALC("Journey, Two Bearings", "bearing bearings journey ship boat sails north distance cosine rule back to start", jy_f, jy_calc, .note = "Ship 1 and ship 2 leave the same port: both lines start at A.|A to B, then B to C, each with its distance and bearing; due north is 0.|It gives the angle of the triangle, the way back and its bearing."),
};
static sci_form_t const ge_sol[] = {
    GE_FORM("Prism, Cuboid", "prism cuboid cube box edges face side how many needed volume surface area cross section triangular trapezium length density mass litres fill tank rate", pr_f, GS_PR, .note = SOLID_N),
    GE_FORM("Cylinder", "cylinder how many tanks needed volume surface area curved radius height tank pool fill rate minutes litres mass density", cy_f, GS_CY, .note = SOLID_N),
    GE_FORM("Cone", "cone volume surface area curved slant height radius vertical", co_f, GS_CO, .note = SOLID_N),
    GE_FORM("Sphere, Hemisphere", "sphere hemisphere volume surface area radius ball bowl fill rate percentage full", sp_f, GS_SP, .note = SOLID_N "|Rate and time and radius: how full it is."),
    GE_FORM("Pyramid", "pyramid volume height base square surface area", py_f, GS_PY, .note = SOLID_N),
    GE_FORM("Frustum", "frustum cone cut off removed hemisphere bowl slant height surface area volume", fr_f, GS_FR, .note = ONE_UNIT "|A frustum is a large cone with a small cone taken off its top."),
    GE_FORM("Two Solids Joined", "joined cone hemisphere cylinder on top volume total height solid compound", jo_f, GS_JO, .note = ONE_UNIT "|Both have the same radius.|A volume in terms of " G_PI ": type 120" G_PI "."),
    GE_CALC("Edges in a Ratio", "edges ratio cuboid prism volume total length of the edges surface area boxes fit pack box how many different whole numbers", er_f, er_calc, .note = "For the edges a : b : c : d of a solid, with its volume, surface area or the total of its edges.|Triangular prism: a and b meet at the right angle, c is the longest side of the end."),
    { .name = "Plans, Elevations", .keys = "plan plans elevation elevations front side solid cubes view maximum minimum", .page = pe_p },
};
static sci_form_t const ge_shp[] = {
    GE_FORM("Area of a Shape", "area shape rectangle triangle parallelogram trapezium perimeter height base", sa_f, GS_SA, .note = ONE_UNIT "|Two shapes joined: Joined Shapes adds them."),
    GE_CALC("Joined Shapes", "joined shapes two compound area perimeter l-shape pentagon semicircle quarter circle rectangle triangle trapezium cut out shaded floor garden track bag tin cost how many", js_f, js_calc,
        .note = "Rectangle: length, width. Triangle: base, height. Trapezium: both parallel sides, height. Circle, its parts: radius. Sector: radius, angle.|Perimeter: every side of a triangle or trapezium. A semicircle counts all round, or pick Arc only.|Joined along: a semicircle on a side of 8 shares 8. Or Arc only, and the outside edges as Straight sides."),
    GE_FORM("Circle", "circle circumference area radius diameter perimeter semicircle", ci_f, GS_CI, .note = "A rectangle in a circle: its diagonal is the diameter (Right-Angled Triangle).|Part of a circle: Arc and Sector."),
    GE_FORM("Arc, Sector (Degrees)", "arc sector segment area length perimeter degrees angle at the centre radius semicircle quarter circle", se_f, GS_SE, .note = "Semicircle: 180" G_DEG ". Quarter circle: 90" G_DEG ".|Any two of radius, angle, arc, area."),
    GE_CALC("Similar Shapes", "similar shapes triangles solids scale factor length area volume mass ratio rectangles enlarged", ge_no_f, si_calc, .grid = &si_g,
        .note = "Fill in one row for two shapes: the scale factor follows.|Then what you know of a shape gives the same of the other.|Two rows of lengths: it says if the shapes are similar.|A ratio of lengths 1 : 3 : 6 may be typed as lengths."),
    GE_CALC("Scale Drawing, Map", "scale drawing map represents real length distance area plan", sc_f, sc_calc),
};
static sci_form_t const ge_vec[] = {
    GE_CALC("Enlargement", "enlargement enlarge scale factor centre negative fractional image shape transformation", en_f, en_calc, .grid = &en_g,
        .note = "The corners of the shape, the scale factor and the centre (the origin O is 0, 0).|To find the scale factor or the centre: Describe the Move."),
    GE_CALC("Describe the Move", "describe fully the single transformation translation vector rotation reflection enlargement maps invariant mirror line centre two reflections reflected then one after the other shape a b c", tr_f, tr_calc, .grid = &tr_g,
        .note = "Three corners of the shape, each with the corner it went to.|A corner that does not move is invariant: in a reflection, one on the mirror line.|Reflected twice? Type only the two mirror lines, in order."),
    GE_CALC("Column Vectors", "column vector vectors add subtract multiply top bottom draw parallel", cv_f, cv_calc, .grid = &cv_g,
        .note = "3a-2b: 3 and -2 in How many; just a is 1.|Leave empty the vector you want.|Only parallel: gives b in terms of a."),
    GE_CALC("Vectors in a and b", "vector vectors path a b in terms of midpoint point ratio side straight line prove parallel triangle quadrilateral parallelogram hexagon express", vp_f, vp_calc, .grid = &vp_g,
        .note = "A row for each vector given: OA is 1 in a.|A point on a line: three letters and the ratio. OM : MR=2 : 3 is OMR, 2, 3; a midpoint is 1, 1.|A row with letters and no numbers is what you want: MT. Three letters: are they in a straight line?|A parallelogram: its four letters in order. Opposite sides are the same vector, PQ=SR. Congruent shapes: give the matching side the same vector."),
    GE_CALC("Ratio on a Line", "point points line ratio beyond extend extended between divides coordinates midpoint equally spaced straight", pl_f, pl_calc, .grid = &pl_g,
        .note = "A, B and C in order along the line. Leave empty the point you want: C is beyond B.|Equal steps: each step is one part."),
    GE_CALC("Line at Right Angles", "line perpendicular right angles parallel equation gradient through point passes", pp_f, pp_calc, .grid = &pp_g,
        .note = "Two points of the first line (or its gradient), then the point the new line goes through.|In the last row type an x or a y of the new line: the other is found."),
};
#define GCSE_GEO SCI_GROUP("Triangles", ge_tri), SCI_GROUP("Angles, Circle Theorems", ge_ang), SCI_GROUP("Solids: Volume, Area", ge_sol), \
    SCI_GROUP("Shapes and Scale", ge_shp), SCI_GROUP("Moves and Vectors", ge_vec),
