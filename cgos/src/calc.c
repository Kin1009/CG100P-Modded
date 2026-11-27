/* CG100+: the Calculate app, first version.

   Screen geometry from captures of the real app (OS 02.20):
   - status bar rows 0-22 and tab bar rows 193-215 (images cut from the OS);
   - content rows 23-192: lines every 24 px from y = 25 (7 lines);
   - text in the OS's maths font (OSF_MATH, 18 px advance) on lines at
     y = 24 k, first character at x = 0;
   - an expression is left-aligned, its result right-aligned to x = 377;
   - cursor: a 3 x 22 bar at the pen x, rows y .. y+21; an empty line
     also shows the 17 x 20 input box at x 0-16, rows y+1 .. y+20.
   Text is kept in Casio's character codes (× = A9, √ = 86, ² = E5C2...).

   This version types linear expressions and evaluates them in double
   precision; the exact engine, 2D input and the menus come next. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"

#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <stdio.h>
#include <string.h>

extern bopti_image_t img_calc_status, img_calc_tabs;

#define LINE0     24
#define PITCH     24
#define LINES     7
#define RIGHT     377     /* right edge of a result */
#define ADV       18
#define MAXLEN    60
#define MAXHIST   30

typedef struct {
    expr_t *expr;           /* what was typed (2D) */
    char result[24];        /* Casio-coded result text */
} entry_t;

static entry_t hist[MAXHIST];
static int nhist = 0;
static expr_t *line;        /* the input line */
static cursor_t cur;

//--- Evaluation (double, for now) ---------------------------------------------

static char const *p;
static int err;

static double expr(void);

static double number(void)
{
    double v = 0, scale = 1;
    int any = 0, dot = 0;
    while((*p >= '0' && *p <= '9') || *p == '.') {
        if(*p == '.') {
            if(dot) { err = 1; return 0; }
            dot = 1;
        }
        else if(dot) { scale /= 10; v += (*p - '0') * scale; }
        else v = v * 10 + (*p - '0');
        any = 1;
        p++;
    }
    if(!any) err = 1;
    return v;
}

static double primary(void)
{
    static struct { char const *name; double (*fn)(double); } const fns[] = {
        { "sin(", sin }, { "cos(", cos }, { "tan(", tan },
        { "sqrt(", sqrt }, { "ln(", log }, { "log(", log10 },
    };
    if(*p == '(') {
        p++;
        double v = expr();
        if(*p == ')') p++;              /* a missing ')' is closed at the end */
        return v;
    }
    for(unsigned i = 0; i < sizeof fns / sizeof *fns; i++) {
        size_t n = strlen(fns[i].name);
        if(!strncmp(p, fns[i].name, n)) {
            p += n;
            double v = expr();
            if(*p == ')') p++;
            /* Angle setting: degrees, as on Sayer's calculator */
            if(fns[i].fn == sin || fns[i].fn == cos || fns[i].fn == tan)
                v = v * M_PI / 180;
            return fns[i].fn(v);
        }
    }
    if(*p == 'p' && p[1] == 'i') { p += 2; return M_PI; }
    return number();
}

static double power(void)
{
    double b = primary();
    if(*p == '^') { p++; return pow(b, power()); }    /* right-associative */
    return b;
}

static double unary(void)
{
    if(*p == '-') { p++; return -unary(); }
    return power();
}

static double term(void)
{
    double v = unary();
    while(1) {
        if(*p == '*') { p++; v *= unary(); }
        else if(*p == '/') { p++; double d = unary(); if(d == 0) err = 2; else v /= d; }
        else if(*p == '(' || (*p >= 'a' && *p <= 'z')) v *= unary();   /* implicit × */
        else return v;
    }
}

static double expr(void)
{
    double v = term();
    while(*p == '+' || *p == '-') {
        char op = *p++;
        double t = term();
        v = (op == '+') ? v + t : v - t;
    }
    return v;
}

/* Norm1-style: 10 significant digits, trailing zeros dropped; plain
   decimals for 0.01 <= |v| < 10^10, otherwise mantissa and exponent.
   Done by hand: the C library's %f/%e printing does not work here. */
static void format(double v, char *out, size_t size)
{
    char digits[11], buf[40];
    int n = 0;
    if(v == 0) { snprintf(out, size, "0"); return; }
    if(v < 0) { buf[n++] = (char)0x87; v = -v; }     /* Casio's negative sign */

    int e = (int)floor(log10(v));
    double scaled = v / pow(10, e - 9);           /* 10 digits before the point */
    long long m = (long long)(scaled + 0.5);
    if(m >= 10000000000LL) { m /= 10; e++; }
    if(m < 1000000000LL)   { m *= 10; e--; }
    for(int i = 9; i >= 0; i--) { digits[i] = 0x30 + m % 10; m /= 10; }
    digits[10] = 0;
    int last = 9;
    while(last > 0 && digits[last] == 0x30) last--;  /* significant digits 0..last */

    if(e >= 10 || e < -2) {
        buf[n++] = digits[0];
        if(last > 0) { buf[n++] = 0x2e; for(int i = 1; i <= last; i++) buf[n++] = digits[i]; }
        buf[n++] = 0x0F;                                 /* exponent mark */
        if(e < 0) { buf[n++] = (char)0x87; e = -e; }
        n += snprintf(buf + n, sizeof buf - n, "%d", e);
    }
    else if(e >= 0) {
        for(int i = 0; i <= e; i++) buf[n++] = digits[i];
        if(last > e) { buf[n++] = 0x2e; for(int i = e + 1; i <= last; i++) buf[n++] = digits[i]; }
    }
    else {
        buf[n++] = 0x30; buf[n++] = 0x2e;
        for(int i = 0; i < -e - 1; i++) buf[n++] = 0x30;
        for(int i = 0; i <= last; i++) buf[n++] = digits[i];
    }
    buf[n] = 0;
    snprintf(out, size, "%s", buf);
}

static void evaluate(char const *s, char *out, size_t size)
{
    p = s;
    err = 0;
    double v = expr();
    if(*p && !err) err = 1;
    if(err == 2 || (!err && (isnan(v) || isinf(v))))
        snprintf(out, size, "Math ERROR");
    else if(err)
        snprintf(out, size, "Syntax ERROR");
    else
        format(v, out, size);
}

//--- Drawing -------------------------------------------------------------------

/* Lines are boxes stacked 2 px apart: a box spans L - up .. L + down. */
#define GAP 3
#define TOP 24
#define BOTTOM 192

static void text_line(int pen_x, int L, char const *s)
{
    os_text(OS_X + pen_x, OS_Y + L, OSF_MATH, OS_BLACK, s);
}

static int result_width(char const *s)
{
    return os_text_width(OSF_MATH, s);
}

static void draw_screen(void);

static void draw(void)
{
    draw_screen();
    dupdate();
}

/* Total height of the lines from history entry `from` to the input line */
static int lines_height(int from)
{
    int h = 0, w, up, down;
    for(int i = from; i < nhist; i++) {
        m2_measure(hist[i].expr, &w, &up, &down);
        h += up + down + GAP;
        h += 21 + GAP;                            /* the result line */
    }
    m2_measure(line, &w, &up, &down);
    return h + up + down + 1;
}

static void draw_screen(void)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    dimage(OS_X, OS_Y, &img_calc_status);

    /* Show as many of the latest entries as fit, input line at the bottom */
    int from = 0;
    while(from < nhist && TOP + lines_height(from) > BOTTOM)
        from++;
    int top = TOP, w, up, down;
    for(int i = from; i < nhist; i++) {
        m2_measure(hist[i].expr, &w, &up, &down);
        m2_draw(hist[i].expr, 0, top + up, NULL);
        top += up + down + GAP;
        text_line(RIGHT - result_width(hist[i].result), top, hist[i].result);
        top += 21 + GAP;
    }
    m2_measure(line, &w, &up, &down);
    m2_draw(line, 0, top + up, &cur);

    dimage(OS_X, OS_Y + 193, &img_calc_tabs);
}

//--- Input -------------------------------------------------------------------

os_next_t calc_run(void)
{
    static struct { int key; char const *text; } const keymap[] = {
        { K_0, "0" }, { K_1, "1" }, { K_2, "2" }, { K_3, "3" }, { K_4, "4" },
        { K_5, "5" }, { K_6, "6" }, { K_7, "7" }, { K_8, "8" }, { K_9, "9" },
        { K_DOT, "." }, { K_PLUS, "+" }, { K_MINUS, "-" }, { K_MUL, CH_MUL },
        { K_DIV, CH_DIV }, { K_LPAR, "(" }, { K_RPAR, ")" },
        { K_SIN, "sin(" }, { K_COS, "cos(" }, { K_TAN, "tan(" }, { K_EXP10, CH_EXP },
    };

    if(!line) {
        line = m2_new(NULL, 0, false);
        cur.e = line;
        cur.pos = 0;
    }
    key_wait_release();
    while(1) {
        draw();
        int k = key_wait();

        if(k == K_HOME)
            return GO_HOME;
        if(k == K_TOOLS) {
            static char const *const items[] = {
                "m" CH_MUL "n", "Delete Line", "Delete All", "Prime Factorization" };
            int c = popup_menu("Tools", items, 4, draw_screen);
            if(c == 1 && nhist > 0)                   /* Delete Line: the last entry */
                m2_free(hist[--nhist].expr);
            if(c == 2) {
                static char const *const yn[] = { "OK", "Cancel" };
                if(popup_menu("Delete All?", yn, 2, draw_screen) == 0) {
                    while(nhist > 0)
                        m2_free(hist[--nhist].expr);
                    m2_clear(line);
                    cur.e = line;
                    cur.pos = 0;
                }
            }
            continue;
        }
        for(unsigned i = 0; i < sizeof keymap / sizeof *keymap; i++)
            if(k == keymap[i].key)
                m2_insert_string(&cur, keymap[i].text);
        if(k == K_FRAC)   m2_insert_frac(&cur);
        if(k == K_SQRT)   m2_insert_sqrt(&cur);
        if(k == K_POW)    m2_insert_pow(&cur, NULL);
        if(k == K_SQUARE) m2_insert_pow(&cur, "2");
        if(k == K_DEL)    m2_delete(&cur);
        if(k == K_LEFT)   m2_left(&cur);
        if(k == K_RIGHT)  m2_right(&cur);
        if(k == K_UP)     m2_up(&cur);
        if(k == K_DOWN)   m2_down(&cur);
        if(k == K_AC) {
            m2_clear(line);
            cur.e = line;
            cur.pos = 0;
        }
        if((k == K_EXE || k == K_OK) && !m2_empty(line)) {
            if(nhist == MAXHIST) {
                m2_free(hist[0].expr);
                memmove(hist, hist + 1, sizeof *hist * (MAXHIST - 1));
                nhist--;
            }
            char ascii[256];
            m2_to_ascii(line, ascii, sizeof ascii);
            hist[nhist].expr = line;
            evaluate(ascii, hist[nhist].result, sizeof hist[nhist].result);
            nhist++;
            line = m2_new(NULL, 0, false);
            cur.e = line;
            cur.pos = 0;
        }
    }
}
