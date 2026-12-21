/* CG100+ (V110LEARN): Database > Formulae, the reference a student looks up (+ on only).
   - Three pages of formulae, each line checked against AQA's own documents (REPORT-v110learn.md cites
     the pages): AQA's booklet for AS/A-level Mathematics 7356/7357 (v2.0), what the 7357 specification
     says must be known without it (Appendix B), and the GCSE 8300 Higher formulae sheet given in the paper.
     Drawn as the Working viewer draws maths (the menu font, fractions and roots in the small maths
     font), headings in blue, a lit row as Casio's lists light one; a row with a chevron opens the
     screen that does that formula's sums (Solve a Question, Formula Solver, Equation's forms).
   - The unit circle: the angle's point, sin, cos and tan as lengths in Graph's colours, CAST, the
     exact values and the other angles in 0-360 (0-2pi) with the same sin, cos or tan.
   - The exact values table (0, 30, 45, 60, 90).
   The look is Database's own (dbconst.c): the title in blue, 24 px rows with chevrons. */
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "math2d.h"
#include "working.h"
#include "database.h"
#include "x_eqx.h"
#include "x_solve.h"
#include "x_formula.h"
#include "eval.h"
#include "numfmt.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern bopti_image_t img_sys_status;
bool gt_ask_number(char const *label, double *v, int first, void (*under)(void));     /* gt_graph.c */

/* in the rows: a template, then each box's contents ended by N (the next box, or out of it) */
#define F   "\x01"          /* fraction: top N bottom N */
#define N   "\x02"
#define R   "\x03"          /* square root */
#define P   "\x04"          /* power */
#define AB  "\x05"          /* |...| */
#define LG  "\x06"          /* log with a base: base N argument N */
#define IG  "\x07"          /* integral: what N lower N upper N (it draws its dx) */
#define M   "-"             /* minus */
#define NG  "\x87"          /* a negative sign (Casio's (-)) */
#define SQ  P "2" N
#define TH  "\xe6\x47"
#define PI  "\xe6\x4f"
#define MU  "\xe6\x4b"
#define SG  "\xe6\x51"
#define SUM "\xe5\x51"
#define XB  "\xc2"
#define DOTS "\xe5\x94"
#define PM  "\xe5\xbe"
#define MP  "\xe5\xbf"
#define EQV "\xe6\xb2"
#define APX "\xe6\xb1"
#define IN_ "\xe6\xbd"
#define TO  "\xe6\x91"
#define IFF "\xe6\xd6"
#define CUP "\xe6\xc3"
#define CAP "\xe6\xc4"
#define INF "\x7f\x53"
#define INT "\xe6\xbb"
#define NE  "\x11"
#define LE  "\x10"
#define GE  "\x12"
#define TM  "\xa9"
#define DV  "\xb9"
#define DEG "\x9c"
#define S0  "\xe5\xd0"
#define S1  "\xe5\xd1"
#define S2  "\xe5\xd2"
#define SN  "\xe5\xde"
#define SPL "\xe5\xdb"
#define SMI "\xe5\xdc"
#define HALF F "1" N "2" N

/* A row starts with its kind: '#' a heading, '=' a line, 'a'.. a line that opens to[kind - 'a'].
   A tab starts a second column (the booklet's tables). */
static char const sheet_book[] =        /* AQA 7356/7357 formulae booklet v2.0, pages 4-6 */
    "#Binomial expansion\0"
    "a(a+b)" P "n" N "=a" P "n" N "+nC1 a" P "n" M "1" N "b+nC2 a" P "n" M "2" N "b" SQ "+" DOTS "+nCr a" P "n" M "r" N "b" P "r" N "+" DOTS "+b" P "n" N " for n=1, 2, 3, " DOTS "\0"
    "anCr=" F "n!" N "r!(n" M "r)!" N "\0"
    "a(1+x)" P "n" N "=1+nx+" F "n(n" M "1)" N "2!" N "x" SQ "+" DOTS "+" F "n(n" M "1)" DOTS "(n" M "r+1)" N "r!" N "x" P "r" N "+" DOTS " for " AB "x" N "<1, n rational\0"
    "#Arithmetic series\0"
    "bS" SN "=" HALF "n(a+l)=" HALF "n(2a+(n" M "1)d)\0"
    "#Geometric series\0"
    "cS" SN "=" F "a(1" M "r" P "n" N ")" N "1" M "r" N "\0"
    "cS" INF "=" F "a" N "1" M "r" N " for " AB "r" N "<1\0"
    "#Trigonometry: small angles\0"
    "=For small angle " TH ", measured in radians:\0"
    "=sin " TH APX TH ",  cos " TH APX "1" M F TH SQ N "2" N ",  tan " TH APX TH "\0"
    "#Trigonometric identities\0"
    "usin(A" PM "B)=sin A cos B" PM "cos A sin B\0"
    "ucos(A" PM "B)=cos A cos B" MP "sin A sin B\0"
    "utan(A" PM "B)=" F "tan A" PM "tan B" N "1" MP "tan A tan B" N "\0"
    "ufor A" PM "B" NE "(k+" HALF ")" PI "\0"
    "#Differentiation\0"
    "=f(x)\tf'(x)\0"
    "=tan x\tsec" SQ "x\0"
    "=cosec x\t" NG "cosec x cot x\0"
    "=sec x\tsec x tan x\0"
    "=cot x\t" NG "cosec" SQ "x\0"
    "=" F "f(x)" N "g(x)" N "\t" F "f'(x)g(x)" M "f(x)g'(x)" N "(g(x))" SQ N "\0"
    "#Differentiation from first principles\0"
    "=f'(x)=lim " F "f(x+h)" M "f(x)" N "h" N " as h" TO "0\0"
    "#Integration\0"
    "e" INT "u" F "dv" N "dx" N "dx=uv" M INT "v" F "du" N "dx" N "dx\0"
    "=" INT F "f'(x)" N "f(x)" N "dx=ln" AB "f(x)" N "+c\0"
    "=f(x)\t" INT "f(x)dx\0"
    "=tan x\tln" AB "sec x" N "+c\0"
    "=cot x\tln" AB "sin x" N "+c\0"
    "#Numerical solution of equations\0"
    "fNewton-Raphson, for solving f(x)=0:\0"
    "fx" SN SPL S1 "=x" SN M F "f(x" SN ")" N "f'(x" SN ")" N "\0"
    "#Numerical integration\0"
    "gThe trapezium rule:\0"
    "g" IG "y" N "a" N "b" N "\0"
    "g" APX HALF "h((y" S0 "+y" SN ")+2(y" S1 "+y" S2 "+" DOTS "+y" SN SMI S1 "))\0"
    "gwhere h=" F "b" M "a" N "n" N "\0"
    "#Mechanics: constant acceleration\0"
    "hs=ut+" HALF "at" SQ "\0"
    "hs=vt" M HALF "at" SQ "\0"
    "hv=u+at\0"
    "hs=" HALF "(u+v)t\0"
    "hv" SQ "=u" SQ "+2as\0"
    "hThe first four hold for vectors too\0"
    "#Probability\0"
    "iP(A" CUP "B)=P(A)+P(B)" M "P(A" CAP "B)\0"
    "iP(A" CAP "B)=P(A)" TM "P(B|A)\0"
    "#Standard deviation\0"
    "=" R F SUM "(x" M XB ")" SQ N "n" N N "=" R F SUM "x" SQ N "n" N M XB SQ N "\0"
    "#Discrete distributions\0"
    "jBinomial B(n, p):\0"
    "jP(X=x)=nCx p" P "x" N "(1" M "p)" P "n" M "x" N "\0"
    "jMean np, variance np(1" M "p)\0"
    "#Sampling distributions\0"
    "kFor a random sample of n observations from N(" MU ", " SG SQ "):\0"
    "k" F XB M MU N F SG N R "n" N N N " ~ N(0, 1)\0";

static char const sheet_know[] =        /* AQA 7357 specification v1.3, Appendix B, pages 45-48 */
    "#Quadratic equations\0"
    "=ax" SQ "+bx+c=0 has roots " F NG "b" PM R "b" SQ M "4ac" N N "2a" N "\0"
    "#Laws of indices\0"
    "=a" P "x" N "a" P "y" N EQV "a" P "x+y" N "\0"
    "=a" P "x" N DV "a" P "y" N EQV "a" P "x" M "y" N "\0"
    "=(a" P "x" N ")" P "y" N EQV "a" P "xy" N "\0"
    "#Laws of logarithms\0"
    "=x=a" P "n" N IFF "n=" LG "a" N "x" N " for a>0 and x>0\0"
    "=" LG "a" N "x" N "+" LG "a" N "y" N EQV LG "a" N "xy" N "\0"
    "=" LG "a" N "x" N M LG "a" N "y" N EQV LG "a" N "x" DV "y" N "\0"
    "=k" LG "a" N "x" N EQV LG "a" N "x" P "k" N N "\0"
    "#Coordinate geometry\0"
    "lA line with gradient m through (x" S1 ", y" S1 "):\0"
    "ly" M "y" S1 "=m(x" M "x" S1 ")\0"
    "lPerpendicular when m" S1 "m" S2 "=" NG "1\0"
    "#Sequences\0"
    "bArithmetic: u" SN "=a+(n" M "1)d\0"
    "cGeometric: u" SN "=ar" P "n" M "1" N "\0"
    "#Trigonometry\0"
    "mIn the triangle ABC:\0"
    "mSine rule: " F "a" N "sin A" N "=" F "b" N "sin B" N "=" F "c" N "sin C" N "\0"
    "mCosine rule: a" SQ "=b" SQ "+c" SQ M "2bc cos A\0"
    "mArea=" HALF "ab sin C\0"
    "ucos" SQ "A+sin" SQ "A" EQV "1\0"
    "usec" SQ "A" EQV "1+tan" SQ "A\0"
    "ucosec" SQ "A" EQV "1+cot" SQ "A\0"
    "usin 2A" EQV "2sin A cos A\0"
    "ucos 2A" EQV "cos" SQ "A" M "sin" SQ "A\0"
    "utan 2A" EQV F "2tan A" N "1" M "tan" SQ "A" N "\0"
    "#Mensuration\0"
    "=A circle, radius r, diameter d:\0"
    "=C=2" PI "r=" PI "d, A=" PI "r" SQ "\0"
    "=Pythagoras, c the hypotenuse:\0"
    "=c" SQ "=a" SQ "+b" SQ "\0"
    "=Trapezium: area=" HALF "(a+b)h\0"
    "=a and b the parallel sides, h the distance between them\0"
    "=Prism: V=area of cross section" TM "length\0"
    "nSector, angle " TH " in radians: s=r" TH ", A=" HALF "r" SQ TH "\0"
    "#Differentiation\0"
    "=Function\tDerivative\0"
    "=x" P "n" N "\tnx" P "n" M "1" N "\0"
    "=sin kx\tk cos kx\0"
    "=cos kx\t" NG "k sin kx\0"
    "=e" P "kx" N "\tke" P "kx" N "\0"
    "=ln x\t" F "1" N "x" N "\0"
    "=f(x)+g(x)\tf'(x)+g'(x)\0"
    "=f(x)g(x)\tf'(x)g(x)+f(x)g'(x)\0"
    "=f(g(x))\tf'(g(x))g'(x)\0"
    "#Integration\0"
    "=Function\tIntegral\0"
    "=x" P "n" N "\t" F "1" N "n+1" N "x" P "n+1" N "+c, n" NE NG "1\0"
    "=cos kx\t" F "1" N "k" N "sin kx+c\0"
    "=sin kx\t" NG F "1" N "k" N "cos kx+c\0"
    "=e" P "kx" N "\t" F "1" N "k" N "e" P "kx" N "+c\0"
    "=" F "1" N "x" N "\tln" AB "x" N "+c, x" NE "0\0"
    "=f'(x)+g'(x)\tf(x)+g(x)+c\0"
    "=f'(g(x))g'(x)\tf(g(x))+c\0"
    "oArea under a curve, where y" GE "0:\0"
    "oArea=" IG "y" N "a" N "b" N "\0"
    "#Vectors\0"
    "p" AB "xi+yj+zk" N "=" R "x" SQ "+y" SQ "+z" SQ N "\0"
    "#Mechanics\0"
    "rWeight=mass" TM "g\0"
    "qFriction: F" LE MU "R\0"
    "rNewton's second law: F=ma\0"
    "sIn a straight line with variable acceleration:\0"
    "sv=" F "dr" N "dt" N ", a=" F "dv" N "dt" N "=" F "d" SQ "r" N "dt" SQ N "\0"
    "sr=" INT "v dt, v=" INT "a dt\0"
    "#Statistics\0"
    "=Mean " XB "=" F SUM "x" N "n" N "=" F SUM "fx" N SUM "f" N "\0"
    "tStandard Normal, X~N(" MU ", " SG SQ "):\0"
    "tZ=" F "X" M MU N SG N "\0";

static char const sheet_gcse[] =        /* AQA GCSE 8300 Higher formulae sheet (insert, exams in 2027), page 2 */
    "#Perimeter, area and volume\0"
    "=Area of a trapezium=" HALF "(a+b)h\0"
    "=a and b the parallel sides, h the distance between them\0"
    "=Volume of a prism=area of cross section" TM "length\0"
    "=Circumference of a circle=2" PI "r=" PI "d\0"
    "=Area of a circle=" PI "r" SQ "\0"
    "=r the radius, d the diameter\0"
    "#Quadratic formula\0"
    "=The solution of ax" SQ "+bx+c=0 where a" NE "0:\0"
    "=x=" F NG "b" PM R "b" SQ M "4ac" N N "2a" N "\0"
    "#Pythagoras' Theorem and Trigonometry\0"
    "=In a right-angled triangle, c the hypotenuse:\0"
    "=a" SQ "+b" SQ "=c" SQ "\0"
    "mRight-angled triangle ABC, c the hypotenuse:\0"
    "msin A=" F "a" N "c" N ", cos A=" F "b" N "c" N ", tan A=" F "a" N "b" N "\0"
    "mIn any triangle ABC, sides a, b and c:\0"
    "msine rule: " F "a" N "sin A" N "=" F "b" N "sin B" N "=" F "c" N "sin C" N "\0"
    "mcosine rule: a" SQ "=b" SQ "+c" SQ M "2bc cos A\0"
    "mArea of triangle=" HALF "ab sin C\0"
    "#Compound Interest\0"
    "=Total accrued=P(1+" F "r" N "100" N ")" P "n" N "\0"
    "=P the principal amount, r the interest rate over a given period, n the number of times it is compounded\0"
    "#Probability\0"
    "iP(A or B)=P(A)+P(B)" M "P(A and B)\0"
    "iP(A and B)=P(A given B)P(B)\0";

/* what a row opens: 1 Solve a Question's type, 2 a Formula Solver form, 3 Equation's numerical form, 4 Lines */
#define SQT(t) (0x20 | (t))
#define FSF(n) (0x40 | (n))
static uint8_t const to[] = {
    SQT(XS_BINOM), FSF(XF_PURE), FSF(XF_PURE + 1), 0, SQT(XS_PARTS), 0x60 | 1, 0x60 | 3, SQT(XS_SUVAT),     /* a-h */
    SQT(XS_COND), SQT(XS_BDIST), SQT(XS_NTEST), 0x80, SQT(XS_TRIANGLE), FSF(XF_PURE + 3), SQT(XS_AREA),      /* i-o */
    SQT(XS_VECT), SQT(XS_SLOPE), SQT(XS_FMA), SQT(XS_VARACC), SQT(XS_NORMAL), SQT(XS_TRIG),                  /* p-u */
};

static bool go(int t)
{
    int i = t & 31;
    switch(t >> 5) {
    case 1: return xq_solve_only(i);
    case 2: return x_formula_form(i);
    case 3: return xq_num_form(i);
    default: return xq_lines_form();
    }
}

/* a row's maths: the templates above, the rest Casio characters */
static void put(expr_t *e, char const *s, char const *end)
{
    static uint8_t const kind[8] = { 0, IT_FRAC, 0, IT_SQRT, IT_POW, IT_ABS, IT_LOGB, IT_INTEG };
    cursor_t c = { e, 0 };
    bool big = false;                       /* an integral with limits: drawn at the big size only (its dx), so the row is */
    while(s < end) {
        unsigned ch = (uint8_t)*s++;
        big |= ch == 7;
        if(ch == 2) m2_right(&c);
        else if(ch < 8) m2_insert_template(&c, kind[ch]);
        else {
            if((ch == 0xe5 || ch == 0xe6 || ch == 0xe7 || ch == 0x7f) && s < end) ch = ch << 8 | (uint8_t)*s++;
            m2_insert_char(&c, ch);
        }
    }
    if(!big) m2_set_small(e);
}

static expr_t *made(char const *s, char const *end)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(e) put(e, s, end);
    return e;
}

//--- A page ----------------------------------------------------------------------------

#define BODY 48
#define COL 150             /* the booklet's tables: where the second column starts */
typedef struct { wvline_t a, b; char const *head; int16_t row; uint8_t h, kind; } ln_t;
static ln_t *ln;
static int nln, top, sel;
static expr_t *ex[160];
static int nex;

static void page_free(void)
{
    for(int i = 0; i < nex; i++) m2_free(ex[i]);
    nex = nln = 0;
    free(ln);
    ln = NULL;
}

static void page_build(char const *s)
{
    int cap = 0, row = 0;
    bool lw = m2_lower;
    m2_lower = false;                       /* (sin A, not sin a: the documents' capitals) */
    for(; *s; s += strlen(s) + 1, row++) {
        if(nln + 8 > cap) {
            cap += 64;
            ln_t *p = realloc(ln, cap * sizeof *p);
            if(!p) break;
            ln = p;
        }
        if(*s == '#') { ln[nln++] = (ln_t){ .head = s + 1, .row = row, .h = 22, .kind = '#' }; continue; }
        char const *end = s + strlen(s), *tab = memchr(s, '\t', end - s);
        if(nex + 2 > (int)(sizeof ex / sizeof *ex)) break;
        expr_t *a = ex[nex++] = made(s + 1, tab ? tab : end), *b = tab ? (ex[nex++] = made(tab + 1, end)) : NULL;
        wvline_t la[8], lb[8];
        int na = a ? wv_wrap(a, la, 0, 8, tab ? COL - 10 : FR_W - 22) : 0, nb = b ? wv_wrap(b, lb, 0, 8, FR_W - 14 - COL) : 0;
        for(int j = 0; j < na || j < nb; j++) {
            ln_t *l = &ln[nln++];
            *l = (ln_t){ .row = row, .kind = (uint8_t)*s };
            if(j < na) l->a = la[j];
            if(j < nb) l->b = lb[j];
            int ha = j < na ? wv_line_h(&la[j]) : 0, hb = j < nb ? wv_line_h(&lb[j]) : 0;
            l->h = ha > hb ? ha : hb;
        }
    }
    m2_lower = lw;
}

static int row_end(int i) { int r = ln[i].row; while(i < nln && ln[i].row == r) i++; return i; }
static int row_start(int i) { int r = ln[i].row; while(i > 0 && ln[i - 1].row == r) i--; return i; }

/* the last line that fits from line t */
static int fits_to(int t)
{
    int y = BODY;
    while(t < nln && y + ln[t].h - 3 <= FR_H) y += ln[t++].h;
    return t;
}

static char const *page_title;
static void page_draw(void)
{
    os_clear();
    db_title(page_title);
    int end = fits_to(top), y = BODY, e = row_end(sel);
    bool sb = top > 0 || end < nln;
    int c0, c1, c2, c3;
    bool lw = m2_lower;
    m2_lower = false;
    m2_clip_get(&c0, &c1, &c2, &c3);
    m2_clip(BODY - 1, FR_H - 1);
    for(int i = top; i < end; y += ln[i++].h) {
        ln_t const *l = &ln[i];
        if(l->kind == '#') { os_text(FR_X + 4, FR_Y + y + 2, OSF_MENU, 0x001f, l->head); continue; }
        bool lit = i >= sel && i < e;
        uint16_t fg = lit ? OS_WHITE : OS_BLACK;
        if(lit) {
            drect(FR_X, FR_Y + y - 1, FR_X + list_end(sb), FR_Y + y + l->h - 3, OS_BLACK);
            theme_sel_rect(FR_X, FR_Y + y - 1, FR_X + list_end(sb), FR_Y + y + l->h - 3);
            if(i == sel && l->kind >= 'a') db_chevron(y + (l->h - 24) / 2, fg);
        }
        int up = l->a.up > l->b.up ? l->a.up : l->b.up;
        if(l->a.e) wv_draw_at(&l->a, 4, y + up - l->a.up, fg, BODY, FR_H);
        if(l->b.e) wv_draw_at(&l->b, COL, y + up - l->b.up, fg, BODY, FR_H);
    }
    m2_clip(c0, c1);
    m2_lower = lw;
    if(sb) {                                /* the scrollbar, as the Working viewer's */
        int track = FR_H - BODY - 2, t0 = BODY + track * top / nln, len = track * (end - top) / nln, x = FR_X + LIST_SB_X;
        if(len < 4) len = 4;
        drect(x, FR_Y + t0, x, FR_Y + t0 + len - 1, OS_BLACK);
        drect(x - 1, FR_Y + t0 + 1, x + 1, FR_Y + t0 + len - 2, OS_BLACK);
    }
}

/* the next row (d 1) or the one before (d -1) that is not a heading, from line i; -1 none */
static int step(int i, int d)
{
    i = d > 0 ? row_end(i) : row_start(i) - 1;
    while(i >= 0 && i < nln && ln[i].kind == '#') i += d;
    return i < 0 || i >= nln ? -1 : row_start(i);
}

static bool page_run(char const *sheet, char const *title)
{
    page_title = title;
    page_build(sheet);
    bool home = false;
    top = 0;
    sel = nln ? step(0, 1) : 0;
    if(sel < 0) sel = 0;
    key_wait_release();
    while(nln) {
        /* the lit row in view, with its heading when it is the first under it */
        int s0 = sel > 0 && ln[sel - 1].kind == '#' ? sel - 1 : sel;
        if(s0 < top) top = s0;
        while(top < sel && fits_to(top) < row_end(sel)) top++;
        page_draw();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { home = true; break; }
        if(k == K_BACK) break;
        int n = -1;
        if(k == K_DOWN) { n = step(sel, 1); if(n < 0) { n = step(0, 1); top = 0; } }
        if(k == K_UP) { n = step(sel, -1); if(n < 0) for(int i = step(0, 1); i >= 0; i = step(i, 1)) n = i; }
        if(k == K_RIGHT || k == K_LEFT) {       /* the next part / this part's start, or the one before */
            int h = sel;
            if(k == K_RIGHT) { while(h < nln && ln[h].kind != '#') h++; }
            else {
                while(h > 0 && ln[h - 1].kind != '#') h--;
                if(h > 0 && step(h - 1, 1) == sel) for(h -= 2; h > 0 && ln[h - 1].kind != '#'; h--) ;
            }
            if(h > 0 && h < nln) { n = step(h - 1, 1); top = h - 1; }
        }
        if(n >= 0) sel = n;
        if((k == K_OK || k == K_EXE) && ln[sel].kind >= 'a' && (uint8_t)(ln[sel].kind - 'a') < sizeof to) {
            if(go(to[ln[sel].kind - 'a'])) { home = true; break; }
            key_wait_release();
        }
    }
    page_free();
    return home;
}

//--- The unit circle ---------------------------------------------------------------------

#define CX 72
#define CY 104
#define RAD 60
#define RED 0xf800
#define BLUE 0x001f
#define GREEN 0x07e0

static double deg = 30;
static bool in_rad;

static void line(int x0, int y0, int x1, int y1, uint16_t c)
{
    int dx = abs(x1 - x0), dy = -abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, err = dx + dy;
    while(1) {
        if(y0 >= 23 && y0 < FR_H) dpixel(FR_X + x0, FR_Y + y0, c);
        if(x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if(e2 >= dy) { err += dy; x0 += sx; }
        if(e2 <= dx) { err += dx; y0 += sy; }
    }
}

/* (whole degrees d that are a multiple of 30 or 45) the exact value: "1/2", "-root3/2" ... with the templates; NULL when not one */
static int special(double d)
{
    int i = (int)lround(d);
    return fabs(d - i) < 1e-9 && (i % 30 == 0 || i % 45 == 0) ? (i % 360 + 360) % 360 : -1;
}
static char const *const val[5] = { "0", F "1" N "2" N, F R "2" N N "2" N, F R "3" N N "2" N, "1" };
static char const *const tval[5] = { "0", F R "3" N N "3" N, "1", R "3" N, NULL };
static int ref_i(int r) { return r == 0 ? 0 : r == 30 ? 1 : r == 45 ? 2 : r == 60 ? 3 : 4; }

/* v to 4 decimal places, trailing zeros dropped (a value that is not exact: shown after "≈") */
static void dec4(double v, char *out)
{
    long n = lround(fabs(v) * 10000);
    int k = sprintf(out, "%s%ld.%04ld", n && v < 0 ? NG : "", n / 10000, n % 10000);
    while(out[k - 1] == '0') out[--k] = 0;
    if(out[k - 1] == '.') out[k - 1] = 0;
}

/* sin (f 0), cos (1) or tan (2) of d into out, exact for a special angle (true), else to 4 decimal
   places (false); *def false: undefined */
static bool value(int f, double d, char *out, bool *def)
{
    int s = special(d);
    *def = true;
    if(s >= 0) {
        if(f == 1) s = (s + 90) % 360;          /* cos d = sin(d + 90) */
        int r = s % 180, neg;
        if(f == 2) { neg = r > 90; if(r > 90) r = 180 - r; }
        else { neg = s > 180; if(r > 90) r = 180 - r; }
        char const *v = (f == 2 ? tval : val)[ref_i(r)];
        if(!v) { *def = false; return true; }
        sprintf(out, "%s%s", neg && r ? NG : "", v);
        return true;
    }
    double a = d * M_PI / 180, v = f == 0 ? sin(a) : f == 1 ? cos(a) : tan(a);
    if(f == 2 && fabs(cos(a)) < 1e-12) { *def = false; return true; }
    dec4(v, out);
    return false;
}

/* d in the unit shown first, then the other (both false: that one only). Whole degrees: exact (33°, 11π/60);
   else to 4 decimal places after "≈". Returns whether the first is exact */
static bool angle_text(double d, char *out, bool both)
{
    char a[40], b[40];
    int i = (int)lround(d);
    bool whole = fabs(d - i) < 1e-9;
    if(whole) {
        sprintf(a, "%d" DEG, i);
        int g = i, h = 180;
        while(h) { int t = g % h; g = h; h = t; }
        int p = g ? i / g : 0, q = g ? 180 / g : 1;
        if(!p) strcpy(b, "0");
        else if(!both && special(d) < 0) dec4(d * M_PI / 180, b);      /* (a list of them: short) */
        else {
            char k[8] = "";
            if(p != 1) sprintf(k, "%d", p);
            if(q == 1) sprintf(b, "%s" PI, k);
            else sprintf(b, F "%s" PI N "%d" N, k, q);
        }
    }
    else {
        dec4(d, a);
        strcat(a, DEG);
        dec4(d * M_PI / 180, b);
    }
    bool exact = whole && (!in_rad || both || special(d) >= 0 || !i);
    if(!both) strcpy(out, in_rad ? b : a);
    else sprintf(out, "%s%s%s", in_rad ? b : a, whole ? "=" : APX, in_rad ? a : b);
    return exact;
}

/* a row of n pieces of text and maths, piece i at frame x[i] (its middle: mid), in fg[i], their main
   lines level, its top at y; returns its height */
static int row(int y, int n, char const *const *s, int const *x, uint16_t const *fg, bool mid)
{
    wvline_t l[6];
    expr_t *e[6];
    int U = 0, D = 0;
    for(int i = 0; i < n; i++) {
        e[i] = made(s[i], s[i] + strlen(s[i]));
        l[i].e = NULL;
        if(!e[i] || !wv_wrap(e[i], &l[i], 0, 1, 400)) continue;
        if(l[i].up > U) U = l[i].up;
        if(l[i].down > D) D = l[i].down;
    }
    /* a value too wide for the column after it (a decimal): that column goes under it */
    int under = 0;
    if(n == 3 && !mid && l[1].e && l[2].e && x[1] + wv_line_w(&l[1]) + 6 > x[2]) under = l[2].up + l[2].down + 1;
    for(int i = 0; i < n; i++) {
        if(l[i].e) {
            if(i == 2 && under) wv_draw_at(&l[i], x[1], y + U + D + 1, fg[i], 23, FR_H);
            else wv_draw_at(&l[i], x[i] - (mid ? wv_line_w(&l[i]) / 2 : 0), y + U - l[i].up, fg[i], 23, FR_H);
        }
        m2_free(e[i]);
    }
    return U + D + 3 + under;
}

static void circle_draw(void)
{
    os_clear();
    db_status("Unit Circle");
    /* the axes, the circle, the CAST letters (this quadrant's lit) */
    drect(FR_X + CX - RAD - 10, FR_Y + CY, FR_X + CX + RAD + 10, FR_Y + CY, OS_BLACK);
    drect(FR_X + CX, FR_Y + CY - RAD - 10, FR_X + CX, FR_Y + CY + RAD + 10, OS_BLACK);
    for(int t = 0; t < 360; t++) {
        double a = t * M_PI / 180;
        dpixel(FR_X + CX + (int)lround(RAD * cos(a)), FR_Y + CY - (int)lround(RAD * sin(a)), OS_BLACK);
    }
    int s = (int)floor(fmod(deg, 360) + 360) % 360;
    bool axis = fabs(fmod(deg, 90)) < 1e-9;
    int q = axis ? -1 : s / 90;
    static char const cast[4] = { 'A', 'S', 'T', 'C' };
    for(int i = 0; i < 4; i++) {
        char t[2] = { cast[i], 0 };
        int x = CX + (i == 0 || i == 3 ? 24 : -32), y = CY + (i < 2 ? -40 : 22);
        if(i == q) drect(FR_X + x - 3, FR_Y + y - 1, FR_X + x + 10, FR_Y + y + 17, OS_BLACK);
        os_text(FR_X + x, FR_Y + y, OSF_MENU, i == q ? OS_WHITE : 0x8410, t);
    }
    /* the point, its cos (blue), sin (red), tan on the tangent at (1, 0) (green) */
    double a = deg * M_PI / 180, c = cos(a), sn = sin(a);
    int px = CX + (int)lround(RAD * c), py = CY - (int)lround(RAD * sn);
    for(int w = 0; w < 2; w++) {
        line(CX, CY - w, px, CY - w, BLUE);
        line(px + w, CY, px + w, py, RED);
    }
    if(fabs(c) > 1e-9) {
        double t = sn / c;
        double lo = (double)(CY - at_bottom(178) + 4) / RAD;     /* (above the angle under the circle) */
        int ty = CY - (int)lround(RAD * (t > 2 ? 2 : t < lo ? lo : t));
        line(CX + RAD, CY, CX + RAD, ty, GREEN);
        line(CX + RAD + 1, CY, CX + RAD + 1, ty, GREEN);
        line(CX, CY, CX + RAD, ty, 0x8410);         /* (OP carried on to the tangent) */
    }
    line(CX, CY, px, py, OS_BLACK);
    line(CX + 1, CY, px + 1, py, OS_BLACK);
    drect(FR_X + px - 2, FR_Y + py - 2, FR_X + px + 2, FR_Y + py + 2, OS_BLACK);
    for(int t = 0; t <= 60; t++) {          /* the angle, from the x axis */
        double b = a * t / 60;
        dpixel(FR_X + CX + (int)lround(14 * cos(b)), FR_Y + CY - (int)lround(14 * sin(b)), OS_BLACK);
    }
    /* the angle in both units under the circle (as Trace's readout); on the right each value and every
       angle in one turn that has it */
    char tx[120], v[60];
    angle_text(deg, v, true);
    sprintf(tx, TH "=%s", v);
    char const *p[3] = { tx };
    int xs[3] = { 4, 0, 0 };
    uint16_t fg[3] = { OS_BLACK, OS_BLACK, OS_BLACK };
    row(at_bottom(178), 1, p, xs, fg, false);
    int x0 = at_right(146), y = 26;
    char const *hd = in_rad ? "Same, 0" LE TH "<2" PI : "Same, 0" LE TH "<360" DEG;
    os_text(FR_X + FR_W - 4 - os_text_width(OSF_MENU, hd), FR_Y + y, OSF_MENU, BLUE, hd);
    y += 22;
    static uint16_t const col[3] = { RED, BLUE, GREEN };
    for(int f = 0; f < 3; f++) {
        char an[60] = "", lab[16];
        bool def, ex = value(f, deg, v, &def);
        sprintf(lab, "%s %s%s", f == 0 ? "sin" : f == 1 ? "cos" : "tan", TH, ex ? "=" : APX);
        if(def) {
            /* the same value: d and 180-d (sin), 360-d (cos), d+180 (tan) */
            double d = fmod(fmod(deg, 360) + 360, 360), e = fmod((f == 0 ? 180 - d : f == 1 ? 360 - d : d + 180) + 360, 360);
            if(e < d) { double k = d; d = e; e = k; }
            char x1[40], x2[40];
            angle_text(d, x1, false);
            angle_text(e, x2, false);
            if(fabs(e - d) < 1e-9) strcpy(an, x1);
            else sprintf(an, "%s, %s", x1, x2);
        }
        char const *ps[3] = { lab, def ? v : "undefined", an };
        int xx[3] = { x0, x0 + os_text_width(OSF_MENU, lab), x0 + 116 };
        uint16_t cc[3] = { col[f], OS_BLACK, OS_BLACK };
        y += row(y, 3, ps, xx, cc, false);
    }
    static char const *const qs[5] = { "A: all are +", "S: only sin is +", "T: only tan is +", "C: only cos is +", "On an axis" };
    os_text(FR_X + x0, FR_Y + y + 2, OSF_MENU, OS_BLACK, qs[q < 0 ? 4 : q]);
}

static bool table_run(void);
static int tools(bool table, void (*behind)(void));

static bool circle_run(void)
{
    key_wait_release();
    while(1) {
        circle_draw();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_BACK) return false;
        if(k == K_RIGHT || k == K_LEFT) {       /* the next angle of 30 or 45 degrees round */
            int d = k == K_RIGHT ? 1 : -1, n = (int)(d > 0 ? floor(deg + 1e-9) : ceil(deg - 1e-9));
            do n += d; while(special(n) < 0);
            deg = (n % 360 + 360) % 360;
        }
        if(k == K_UP) deg = fmod(floor(deg + 1e-9) + 1, 360);
        if(k == K_DOWN) deg = fmod(ceil(deg - 1e-9) + 359, 360);
        if(k == K_TOOLS && tools(false, circle_draw) == 2 && table_run()) return true;
        if(k == K_0 || k == K_DOT || k == K_MINUS || (k >= K_1 && k <= K_3) || (k >= K_4 && k <= K_6) || (k >= K_7 && k <= K_9)) {
            double v;
            if(gt_ask_number(in_rad ? TH " (rad):" : TH " (" DEG "):", &v, k, circle_draw)) {
                if(in_rad) v = v * 180 / M_PI;
                if(fabs(v - round(v)) < 1e-9) v = round(v);
                deg = fmod(fmod(v, 360) + 360, 360);
            }
            key_wait_release();
        }
    }
}

//--- The exact values ----------------------------------------------------------------------

static void table_draw(void)
{
    os_clear();
    db_status("Exact Values");
    static char const *const head[5] = { "0" DEG, "30" DEG, "45" DEG, "60" DEG, "90" DEG };
    static char const *const radn[5] = { "0", F PI N "6" N, F PI N "4" N, F PI N "3" N, F PI N "2" N };
    static char const *const lab[4] = { TH, "sin " TH, "cos " TH, "tan " TH };
    static uint8_t const at[5] = { 0, 30, 45, 60, 90 };
    int y = 26;
    for(int r = 0; r < 4; r++) {
        char v[5][40];
        char const *s[6] = { lab[r] };
        int x[6] = { 4 };
        uint16_t fg[6] = { OS_BLACK, OS_BLACK, OS_BLACK, OS_BLACK, OS_BLACK, OS_BLACK };
        for(int c = 0; c < 5; c++) {
            bool def = true;
            if(r) value(r - 1, at[c], v[c], &def);
            s[c + 1] = r == 0 ? (in_rad ? radn : head)[c] : def ? v[c] : "undefined";
            x[c + 1] = at_mid_x(70 + 64 * c);
        }
        /* (the label at its left, the values each in the middle of its column) */
        row(y, 1, s, x, fg, false);
        y += row(y, 5, s + 1, x + 1, fg, true) + 4 * !r;
        if(!r) for(int i = 4; i < FR_W - 8; i += 2) dpixel(FR_X + i, FR_Y + y - 3, OS_BLACK);
    }
}

/* TOOLS: Degree or Radian (both screens), and from the unit circle the table */
static int tools(bool table, void (*behind)(void))
{
    popitem_t it[3] = { { "Degree", NULL, POP_CHECK_ANY | (in_rad ? 0 : POP_CHECK) }, { "Radian", NULL, POP_CHECK_ANY | (in_rad ? POP_CHECK : 0) },
                        { "Exact Values", NULL, POP_CHEVRON } };
    int r = popup_list(table ? "Exact Values" : "Unit Circle", it, table ? 2 : 3, in_rad, behind);
    if(r == 0 || r == 1) in_rad = r;
    key_wait_release();
    return r;
}

static bool table_run(void)
{
    key_wait_release();
    while(1) {
        table_draw();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_BACK || k == K_EXE || k == K_OK || k == K_AC) return false;
        if(k == K_TOOLS) tools(true, table_draw);
    }
}

//--- Formulae --------------------------------------------------------------------------------

static char const *const items[5] = { "A-level: Booklet", "A-level: Must Know", "GCSE: Formulae", "Unit Circle", "Exact Values" };

/* item i's page (true: HOME was pressed) */
bool learn_open(int i)
{
    in_rad = ev_angle == ANGLE_RAD;         /* as Calculate's angle setting, till TOOLS changes it */
    static char const *const sheets[3] = { sheet_book, sheet_know, sheet_gcse };
    if(i < 3) return page_run(sheets[i], items[i]);
    return i == 3 ? circle_run() : table_run();
}

bool learn_run(void)
{
    int at = 0;
    key_wait_release();
    while(1) {
        os_clear();
        db_title("Formulae");
        for(int r = 0; r < 5; r++) {
            int y = 48 + 24 * r;
            bool lit = r == at;
            if(lit) db_lit_bar(y);
            os_text(FR_X + 18, FR_Y + y, OSF_MATH, lit ? OS_WHITE : OS_BLACK, items[r]);
            db_chevron(y, lit ? OS_WHITE : OS_BLACK);
        }
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return true;
        if(k == K_BACK) return false;
        if(k == K_UP) at = (at + 4) % 5;
        if(k == K_DOWN) at = (at + 1) % 5;
        if((k == K_OK || k == K_RIGHT || k == K_EXE) && learn_open(at)) return true;
    }
}
