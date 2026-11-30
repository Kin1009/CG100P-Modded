/* CG100+: the Calculate app (Calculation tab), matched to OS 02.20.

   Reference: the scrape of the real OS (~/dev/cg100/emu/ref/scrape, laptop),
   checked by ~/dev/cg100/emu/simtest.py (simulator) and scrapetest.py (calc).

   Screen: status bar rows 0-22, tab bar rows 193-215 (images cut from the
   OS); content rows 23-192 hold the history (expression left, result right
   ending at x = 376) and the input line, stacked with a 3 px gap; the view
   scrolls to keep the input line or the selected history line visible.
   Scrollbar: 3 px at x 380-382 (the middle column one row longer at each
   end), the thumb as long as the visible share of the track rows 24-190.
   History lines are selected with UP/DOWN and drawn inverted (24 rows).
   Brackets in the input line are blue. SHIFT, ALPHA and SHIFT+ALPHA (alpha
   lock) show their indicators at x 16-39 of the status bar.
   Errors: the screen is dimmed, the error popup shown; any key goes back to
   the expression, which is not added to the history.

   Full Screen: the frame is the whole panel (os.h). The input and history
   lines use the wider width, results, markers and the scrollbar hang on the
   right edge, and the history reaches down to the tab bar.

   Evaluation and the exact display rules: eval.c. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "catalog.h"
#include "err_assets.h"
#include "eval.h"
#include "bigint.h"
#include "settings.h"
#include "vars.h"
#include "cas.h"
#include "fn_dist.h"
#include "matrix.h"
#include "matrix_ui.h"
#include "help.h"
#include <stdlib.h>

#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef M_E
#define M_E 2.7182818284590452354
#endif
#include <stdio.h>
#include <string.h>

extern bopti_image_t img_calc_status, img_calc_tabs;
extern bopti_image_t img_mod_shift, img_mod_alpha, img_mod_alock;
extern bopti_image_t img_calc_status_deg, img_calc_status_gra;
extern bopti_image_t img_tabs_vec, img_tabs_mat, img_status_list;
void popup_dim(void);

#define TOP       24      /* first content row with text */
#define BOTTOM    (at_bottom(192) - hint_h)
static int hint_h;        /* rows of the hint bar above the tab bar (CG100+: the arguments of the command at the cursor) */
static int hint_help = -1, hint_arg;
#define RIGHT     at_right(377)   /* results end just before this x */
#define GAP       3
#define MAXHIST   30

typedef struct {
    expr_t *expr;           /* what was typed (2D) */
    expr_t *res;            /* the result, as Casio-coded text */
    value_t val;            /* the value (for FORMAT) */
    bool decimal;           /* shown as a decimal now */
    bool mixed;             /* shown as a mixed fraction now */
    bool symbolic;      /* a symbolic result (cas_line): FORMAT leaves it alone */
    expr_t **work;      /* + mode: the method lines (FORMAT / Tools > Show Working) */
    expr_t *exact;      /* Exact ln and e: the exact form FORMAT returns to */
    int nwork;
    expr_t *orig;       /* edited in place and not run again yet: the line as it was run (BACK returns to it) */
} entry_t;

static entry_t hist[MAXHIST];
static int nhist = 0;
static expr_t *line;        /* the input line */
static cursor_t cur;
static int sel = -1;        /* selected history line: 2i = expression i, 2i+1 = result i; 2 nhist = the input line (when it has text) */
static int edit = -1;       /* the history entry whose calculation line the cursor is in (edited in place), or -1 */
#define ACTIVE (edit >= 0 ? hist[edit].expr : line)     /* the line being typed in */
static int scroll;          /* rows of the history above the view */
static int hscroll;         /* px of the input line scrolled off to the left */
static bool no_cursor;      /* behind a popup, or the blink's off phase: the cursor is hidden */
static int tab;             /* 0 Calculation, 1 Vector, 2 Matrix (NEXTTAB goes right, wraps) */
static int list_sel[3], list_top[3];

/* Vector / Matrix tabs (measured): title in blue in the maths font at
   (0, 24); rows of 24 px from y 48, 6 shown; " Vct A" from x 0, ":" at 216,
   the value at 234; the selected row is a black bar x 0-378 with a "•••"
   button at x 354; other rows end in a chevron at x 366, y+7; scrollbar at
   x 380-382 over rows 48-191. */
#define LIST_ITEMS 27           /* A-Z and Ans */
static uint32_t const more_icon[24] = {0,0,0,0x000f8000,0x003fe000,0x00fff800,0x00fff800,0x01fffc00,
    0x01fffc00,0x03fffe00,0x0318c600,0x0318c600,0x0318c600,0x03fffe00,0x01fffc00,0x01fffc00,
    0x00fff800,0x00fff800,0x003fe000,0x000f8000,0,0,0,0};
static uint8_t const row_chevron[10] = {0xc0,0xe0,0x70,0x38,0x1c,0x1c,0x38,0x70,0xe0,0xc0};

/* the scrollbar's thumb: 3 px at x 380-382 (the right edge), the middle
   column one row longer at each end */
static void bar3(int y0, int y1)
{
    int x = FR_X + at_right(381);
    drect(x, FR_Y + y0, x, FR_Y + y1, OS_BLACK);
    drect(x - 1, FR_Y + y0 + 1, x - 1, FR_Y + y1 - 1, OS_BLACK);
    drect(x + 1, FR_Y + y0 + 1, x + 1, FR_Y + y1 - 1, OS_BLACK);
}

static void draw_list_tab(void)
{
    char const *title = tab == 1 ? "Vector" : "Matrix";
    char const *pre = tab == 1 ? " Vct " : " Mat ";
    os_status(&img_status_list);
    os_text(FR_X, FR_Y + 24, OSF_MATH, 0x001f, title);
    int sel = list_sel[tab], top = list_top[tab];
    for(int k = 0; k < 6 && top + k < LIST_ITEMS; k++) {
        int i = top + k, y = 48 + 24 * k;
        bool s = (i == sel);
        uint16_t fg = s ? OS_WHITE : OS_BLACK;
        if(s) drect(FR_X, FR_Y + y, FR_X + at_right(378), FR_Y + y + 23, OS_BLACK);
        char name[12];
        if(i == VARS_ANS) snprintf(name, sizeof name, "%sAns", pre);
        else snprintf(name, sizeof name, "%s%c", pre, 'A' + i);
        os_text(FR_X, FR_Y + y, OSF_MATH, fg, name);
        /* the shared vectors and matrices (measured: ":  1x 11") */
        vars_mat_t const *v = tab == 1 ? vars_vct(i) : vars_mat(i);
        char dim[16] = ":None";
        if(v) snprintf(dim, sizeof dim, ":%3d" CH_MUL "%3d", v->rows, v->cols);
        os_text(FR_X + 216, FR_Y + y, OSF_MATH, fg, dim);
        if(s) {
            for(int r = 0; r < 24; r++)
                for(int b = 0; b < 25; b++)
                    if((more_icon[r] >> (31 - b)) & 1)
                        gint_vram[DWIDTH * (FR_Y + y + r) + FR_X + at_right(354) + b] = OS_WHITE;
        }
        else {
            for(int r = 0; r < 10; r++)
                for(int b = 0; b < 6; b++)
                    if((row_chevron[r] >> (7 - b)) & 1)
                        gint_vram[DWIDTH * (FR_Y + y + 7 + r) + FR_X + at_right(366) + b] = OS_BLACK;
        }
    }
    /* the thumb: both ends cut from 143 rows, each rounded down on its own */
    int t0 = 48, track = at_bottom(191) - t0;
    bar3(t0 + track * top / LIST_ITEMS, t0 + track * (top + 6) / LIST_ITEMS - 1);
    os_tabs(tab == 1 ? &img_tabs_vec : &img_tabs_mat);
}

/* Long lines (measured on OS 02.20): text stops at x 359 and a blue
   marker sits at x 361-375 (rows L+3..L+17); a scrolled input line shows a
   blue marker at x 3-17 over its text. Input line: filled; history: outline. */
static uint16_t const mark_right_fill[15] = {0x6000,0x7800,0x7e00,0x7f80,0x7fe0,0x7ff8,0x7ffe,
    0x7fff,0x7ffe,0x7ff8,0x7fe0,0x7f80,0x7e00,0x7800,0x6000};
static uint16_t const mark_right_line[15] = {0x6000,0x7800,0x7e00,0x6f80,0x63e0,0x60f8,0x603e,
    0x600f,0x603e,0x60f8,0x63e0,0x6f80,0x7e00,0x7800,0x6000};
static uint16_t const mark_left_fill[15] = {0x0003,0x000f,0x003f,0x00ff,0x03ff,0x0fff,0x3fff,
    0x7fff,0x3fff,0x0fff,0x03ff,0x00ff,0x003f,0x000f,0x0003};
#define TEXT_END at_right(359)
#define CUR_MAX  at_right(342)  /* the cursor is kept at or left of this x */

static void marker(int x, int L, uint16_t const *bits, bool flip)
{
    /* a white halo first: 2 px on the pointed side, 1 px on the flat side */
    for(int r = 0; r < 15; r++) {
        int yy = L + 3 + r, c0 = 15, c1 = -1;
        for(int c = 0; c < 15; c++)
            if((bits[r] >> (14 - (flip ? 14 - c : c))) & 1) { if(c < c0) c0 = c; c1 = c; }
        bool left = bits == mark_left_fill;
        if(yy >= 23 && yy <= BOTTOM && c1 >= 0)
            drect(FR_X + x + c0 - (left ? 2 : 1), FR_Y + yy, FR_X + x + c1 + (left ? 1 : 2), FR_Y + yy, OS_WHITE);
        if((r == 0 || r == 14) && c1 >= 0) {    /* and a row above and below the flat edge */
            yy += r ? 1 : -1;
            if(yy >= 23 && yy <= BOTTOM) drect(FR_X + x + c0, FR_Y + yy, FR_X + x + c1, FR_Y + yy, OS_WHITE);
        }
    }
    for(int r = 0; r < 15; r++)
        for(int c = 0; c < 15; c++) {
            int b = flip ? 14 - c : c;
            if((bits[r] >> (14 - b)) & 1) {
                int yy = L + 3 + r;
                if(yy >= 23 && yy <= BOTTOM)
                    gint_vram[DWIDTH * (FR_Y + yy) + FR_X + x + c] = 0x001f;
            }
        }
}

enum { MOD_NONE, MOD_SHIFT, MOD_ALPHA, MOD_ALOCK, MOD_ALOCK_SHIFT };
static int mod;
static bool no_auto_ans;     /* typing for another app: no Ans */


//--- Layout and drawing --------------------------------------------------------

/* Heights of the lines: history (expression, result) pairs, then the input */
/* Rows a line reaches above its main line, for stacking. Results count
   the rows really drawn (a fraction ⅚ starts a row lower than √2/2). */
static int stack_up(expr_t const *e, bool result)
{
    int w, u, d;
    m2_measure(e, &w, &u, &d);
    return result ? m2_ink_up(e) : u;
}

/* + mode: a result too wide for the screen that is plain characters (a big
   whole number) is written over several rows of WRAP characters */
#define WRAP 20
static int wrap_rows(expr_t const *e)
{
    if(e->n <= 21) return 1;
    for(int i = 0; i < e->n; i++) {
        item_t const *t = &e->it[i];
        if(t->kind != IT_CHAR || !((t->code >= '0' && t->code <= '9') || t->code == 0x87 || t->code == '-')) return 1;
    }
    return (e->n + WRAP - 1) / WRAP;
}

/* A result wider than the screen with terms (a long symbolic answer) is
   written over several rows, broken before a top-level + or - (or after a
   comma in a list), each row right-aligned and as tall as its own contents.
   start[r] .. start[r + 1] are the items of row r; returns the row count. */
#define MAXROWS 32
static bool row_can_start(expr_t const *e, int i, bool list, bool outer)
{
    if(i <= 0 || i >= e->n) return false;
    item_t const *t = &e->it[i], *p = &e->it[i - 1];
    if(p->kind == IT_CHAR && p->code == ' ') return true;    /* the words of a Working label */
    if(p->kind == IT_CHAR && p->code == ',') {
        if(!outer) return true;
        int depth = 0;                     /* {{x=1,y=2},{...}}: first between the inner lists */
        for(int k = 0; k < i; k++)
            if(e->it[k].kind == IT_CHAR) depth += (e->it[k].code == '{') - (e->it[k].code == '}');
        return depth <= 1;
    }
    if(list) return false;                 /* a list breaks only between its elements */
    return t->kind == IT_CHAR && (t->code == '+' || t->code == '-' || t->code == 0x89 || t->code == 0x99);
}
static int part_w(expr_t const *e, int a, int b)
{
    expr_t part = *e;
    part.it = e->it + a;
    part.n = b - a;
    int w, u, d;
    m2_measure(&part, &w, &u, &d);
    return w;
}
static int term_rows(expr_t const *e, int *start)
{
    int w, u, d;
    m2_measure(e, &w, &u, &d);
    start[0] = 0;
    start[1] = e->n;
    if(w <= RIGHT) return 1;
    bool list = false;
    for(int i = 0; i < e->n; i++) if(e->it[i].kind == IT_CHAR && e->it[i].code == ',') list = true;
    int rows = 0, a = 0;
    for(int pass = 0; pass < 2; pass++) {
        bool outer = list && !pass, over = false;
        rows = 0; a = 0;
        while(a < e->n && rows < MAXROWS - 1) {
            int best = -1;
            for(int b = a + 1; b <= e->n; b++) {
                if(b < e->n && !row_can_start(e, b, list, outer)) continue;
                if(best < 0 || part_w(e, a, b) <= RIGHT) best = b;
                else break;
            }
            if(part_w(e, a, best) > RIGHT) over = true;
            start[++rows] = a = best;
        }
        if(!outer || !over) break;         /* outer breaks alone left a row too wide: use every comma */
    }
    if(a < e->n) start[rows] = e->n;      /* too many rows: the last takes the rest */
    return rows;
}
static expr_t row_part(expr_t const *e, int const *start, int r)
{
    expr_t part = *e;
    part.it = e->it + start[r];
    part.n = start[r + 1] - start[r];
    return part;
}

static int line_h_(expr_t const *e, bool result)
{
    int w, u, d;
    m2_measure(e, &w, &u, &d);
    if(result && wrap_rows(e) > 1) return wrap_rows(e) * (21 + GAP);
    int start[MAXROWS + 1];
    int rows = result ? term_rows(e, start) : 1;
    if(rows > 1) {
        int h = 0;
        for(int r = 0; r < rows; r++) {
            expr_t part = row_part(e, start, r);
            m2_measure(&part, &w, &u, &d);
            h += m2_ink_up(&part) + d + GAP;
        }
        return h;
    }
    return stack_up(e, result) + d + (result ? m2_ink_extra(e) : 0) + GAP;
}
#define line_h(e, r) line_h_((e), (r))

static int total_height(void)
{
    int h = 0;
    for(int i = 0; i < nhist; i++)
        h += line_h(hist[i].expr, false) + line_h(hist[i].res, true);
    return h + line_h(line, false) - GAP + 1;
}

/* Top (in history rows) and height of history line k (2i / 2i+1) */
static void line_span(int k, int *top, int *h)
{
    int y = 0;
    for(int i = 0; i < nhist; i++) {
        for(int j = 0; j < 2; j++) {
            int hh = line_h(j ? hist[i].res : hist[i].expr, j);
            if(2 * i + j == k) { *top = y; *h = hh - GAP + 2; return; }
            y += hh;
        }
    }
    *top = y; *h = line_h(line, false) - GAP + 2;
}

#define VIEW (BOTTOM - TOP)

/* CG100+: the cursor is inside a command's brackets: its arguments are named in a bar above the tabs */
static void hint_update(void)
{
    hint_help = -1;
    hint_h = 0;
    if(!os_extras || tab || sel >= 0 || !line) return;
    hint_help = cat_hint_find(ACTIVE, &cur, &hint_arg);
    if(hint_help >= 0) hint_h = CAT_HINT_H;
}

static void keep_visible(void)
{
    hint_update();
    int H = total_height();
    int k = sel >= 0 ? sel : edit >= 0 ? 2 * edit : -1;
    if(k < 0 || k >= 2 * nhist) { scroll = H > VIEW ? H - VIEW : 0; return; }
    int t, h;
    line_span(k, &t, &h);
    if(t < scroll) scroll = t;
    if(t + h > scroll + VIEW) scroll = t + h - VIEW;
    if(scroll > (H > VIEW ? H - VIEW : 0)) scroll = H > VIEW ? H - VIEW : 0;
    if(scroll < 0) scroll = 0;
}

static void scrollbar(void)
{
    int H = total_height(), y0 = 24, y1 = BOTTOM - 2, track = y1 - y0 + 1;
    if(H > VIEW) {
        int len = track * VIEW / H;
        int top = y0 + (2 * scroll * track + H) / (2 * H);
        if(top + len - 1 > y1) top = y1 - len + 1;
        y0 = top; y1 = top + len - 1;
    }
    bar3(y0, y1);
}

static void draw_screen(void);

/* CG100+ Working viewer: the question, then the method lines; UP/DOWN and
   LEFT/RIGHT scroll, any other key returns */
void working_view(expr_t const *q, expr_t *const *work, int nwork)
{
    int top = 0, hx = 0;
    hint_h = 0;
    key_wait_release();
    while(1) {
        os_clear();
        os_status(ev_angle == ANGLE_DEG ? &img_calc_status_deg
                  : ev_angle == ANGLE_GRA ? &img_calc_status_gra : &img_calc_status);
        m2_clip(23, BOTTOM);
        int y = TOP - top, H = 0, W = 0;
        for(int i = -1; i < nwork; i++) {
            expr_t const *e = i < 0 ? q : work[i];
            int start[MAXROWS + 1], rows = term_rows(e, start);
            for(int r = 0; r < rows; r++) {        /* too wide: on several rows, the rest indented */
                expr_t part = rows > 1 ? row_part(e, start, r) : *e;
                int w, u, d, x = r ? 24 : 0;
                m2_measure(&part, &w, &u, &d);
                m2_draw(&part, x - hx, y + u, NULL);
                y += u + d + GAP; H += u + d + GAP;
                if(x + w > W) W = x + w;
            }
            if(i < 0) {                             /* a dotted rule under the question */
                int ry = y - GAP + 1;
                for(int x = 0; x < FR_W; x += 2)
                    if(ry >= 23 && ry <= BOTTOM) gint_vram[DWIDTH * (FR_Y + ry) + FR_X + x] = OS_BLACK;
                y += 3; H += 3;
            }
        }
        m2_clip(23, BOTTOM);
        dupdate();
        int k;
        while((k = key_wait_timeout(500)) < 0) {}
        int maxt = H > VIEW ? H - VIEW : 0, maxx = W > RIGHT ? W - RIGHT : 0;
        if(k == K_UP) { top -= 24; if(top < 0) top = 0; }
        else if(k == K_DOWN) { top += 24; if(top > maxt) top = maxt; }
        else if(k == K_LEFT) { hx -= 24; if(hx < 0) hx = 0; }
        else if(k == K_RIGHT) { hx += 24; if(hx > maxx) hx = maxx; }
        else if(k != K_SHIFT && k != K_ALPHA) return;
    }
}
static void show_working(entry_t const *h) { working_view(h->expr, h->work, h->nwork); }

/* What a popup sees behind it: the screen without the cursor */
static void draw_behind(void)
{
    no_cursor = true;
    draw_screen();
    no_cursor = false;
}

static void draw(void)
{
    draw_screen();
    dupdate();
}

/* A line that is typed in (the input line, or a history line edited in place),
   main line at L: with the cursor when it is the active one, scrolled sideways
   to keep the cursor in view, with the blue markers where it goes on */
static void draw_typing(expr_t *e, int L, int w, bool active)
{
    if(active) {
        /* Keep the cursor in view: measure where it lands, scroll, redraw */
        m2_clip(-1000, -1000);
        m2_draw(e, -hscroll, L, &cur);
        int cx = m2_cursor_x;
        if(cx > CUR_MAX) hscroll += cx - CUR_MAX;
        /* moving left, the line scrolls right 24 px at a time whenever the
           cursor would be left of x 318 (measured: it stays at x 318-336) */
        while(cx < at_right(318) && hscroll > 0) { hscroll -= 24; cx += 24; }
        if(hscroll < 0) hscroll = 0;
        if(hscroll > w - CUR_MAX) hscroll = w > CUR_MAX ? w - CUR_MAX : 0;
        m2_clip(23, BOTTOM);
    }
    else if(sel >= 0) hscroll = 0;
    int hs = active ? hscroll : 0;
    m2_clip_x(0, at_right(377));
    m2_whole_chars = true;
    m2_draw(e, -hs, L, (active && !no_cursor) ? &cur : NULL);
    m2_whole_chars = false;
    m2_clip_x(0, FR_W - 1);
    if(hs > 0) marker(3, L, mark_left_fill, false);
    if(w - hs > at_right(378)) marker(at_right(361), L, mark_right_fill, false);
}

static void draw_screen(void)
{
    os_clear();
    hint_update();
    if(tab) { draw_list_tab(); return; }
    os_status(ev_angle == ANGLE_DEG ? &img_calc_status_deg
              : ev_angle == ANGLE_GRA ? &img_calc_status_gra : &img_calc_status);
    if(mod == MOD_SHIFT || mod == MOD_ALOCK_SHIFT) dimage(FR_X + 16, FR_Y, &img_mod_shift);
    else if(mod == MOD_ALPHA) dimage(FR_X + 16, FR_Y, &img_mod_alpha);
    else if(mod == MOD_ALOCK) dimage(FR_X + 16, FR_Y, &img_mod_alock);

    m2_clip(23, BOTTOM);
    int y = TOP - scroll, w, up, down;
    for(int i = 0; i < nhist; i++) {
        for(int j = 0; j < 2; j++) {
            expr_t *e = j ? hist[i].res : hist[i].expr;
            m2_measure(e, &w, &up, &down);
            up = stack_up(e, j);
            if(j && wrap_rows(e) > 1) {
                int rows = wrap_rows(e);
                int first = e->n % WRAP ? e->n % WRAP : WRAP;   /* the short row goes first */
                for(int r = 0; r < rows; r++) {
                    int a = r ? first + (r - 1) * WRAP : 0, b = r ? a + WRAP : first;
                    expr_t part = *e;
                    part.it = e->it + a;
                    part.n = b - a;
                    int pw, pu, pd;
                    m2_measure(&part, &pw, &pu, &pd);
                    if(sel == 2 * i + j)
                        drect(FR_X + RIGHT - pw, FR_Y + y, FR_X + RIGHT - 1, FR_Y + y + 23, OS_BLACK);
                    if(sel == 2 * i + j) m2_draw_color(&part, RIGHT - pw, y, OS_WHITE);
                    else m2_draw(&part, RIGHT - pw, y, NULL);
                    y += 21 + GAP;
                }
                continue;
            }
            int start[MAXROWS + 1];
            int rows = j ? term_rows(e, start) : 1;
            if(rows > 1) {
                for(int r = 0; r < rows; r++) {
                    expr_t part = row_part(e, start, r);
                    int pw, pu, pd;
                    m2_measure(&part, &pw, &pu, &pd);
                    pu = m2_ink_up(&part);
                    if(sel == 2 * i + j) {
                        int y0 = y, y1 = y + pu + pd + 2;
                        if(y0 < 23) y0 = 23;
                        if(y1 > BOTTOM) y1 = BOTTOM;
                        if(y0 <= y1) drect(FR_X + RIGHT - pw, FR_Y + y0, FR_X + RIGHT - 1, FR_Y + y1, OS_BLACK);
                        m2_draw_color(&part, RIGHT - pw, y + pu, OS_WHITE);
                    }
                    else m2_draw(&part, RIGHT - pw, y + pu, NULL);
                    y += pu + pd + GAP;
                }
                continue;
            }
            int x = j ? RIGHT - w : 0;
            if(!j && i == edit) {                   /* edited in place: drawn as the input line is */
                draw_typing(e, y + up, w, true);
                m2_clip(23, BOTTOM);
                y += up + down + GAP;
                continue;
            }
            if(sel == 2 * i + j) {
                int y0 = y, y1 = y + up + down + 2;
                if(y0 < 23) y0 = 23;
                if(y1 > BOTTOM) y1 = BOTTOM;
                if(y0 <= y1)
                    drect(FR_X + x, FR_Y + y0, FR_X + x + w - 1, FR_Y + y1, OS_BLACK);
                m2_draw_color(e, x, y + up, OS_WHITE);
            }
            else {
                if(!j && w > TEXT_END + 1) m2_clip_x(0, TEXT_END);
                m2_draw(e, x, y + up, NULL);
                m2_clip_x(0, FR_W - 1);
                if(!j && w > TEXT_END + 1) marker(at_right(361), y + up, mark_right_line, false);
            }
            y += up + down + (j ? m2_ink_extra(e) : 0) + GAP;
        }
    }
    m2_measure(line, &w, &up, &down);
    if(sel == 2 * nhist && sel >= 0 && !m2_empty(line)) {        /* the input line, highlighted */
        int y0 = y, y1 = y + up + down + 2;
        if(y1 > BOTTOM) y1 = BOTTOM;
        if(y0 <= y1) drect(FR_X, FR_Y + y0, FR_X + w - 1, FR_Y + y1, OS_BLACK);
        m2_draw_color(line, 0, y + up, OS_WHITE);
    }
    else draw_typing(line, y + up, w, sel < 0 && edit < 0);
    m2_clip(0, FR_H - 1);

    scrollbar();
    if(hint_help >= 0) cat_hint_draw(hint_help, hint_arg, FR_X, FR_Y + BOTTOM + 1, FR_W);
    os_tabs(&img_calc_tabs);
}

//--- Error popup -----------------------------------------------------------------

static void error_popup(char const *msg)
{
    draw_screen();
    popup_dim();
    for(int r = 0; r < ERR_H; r++)
        for(int c = 0; c < ERR_W; c++) {
            int i = r * ERR_W + c;
            PANEL_WHITE4(err_panel, i, c, ERR_W, ERR_X + c, ERR_Y + r)
            int v = (err_panel[i >> 2] >> (6 - 2 * (i & 3))) & 3;
            static uint16_t const col[4] = { 0, OS_WHITE, OS_BLACK, 0xf800 };
            if(v) gint_vram[DWIDTH * (OS_Y + ERR_Y + r) + OS_X + ERR_X + c] = col[v];
        }
    /* why (Settings > Error Reasons; a CG100+ command's own reason: always). A
       reason too wide for one row, or written with a line break, takes two rows
       beside the icon, and the title moves up */
    char r1[64] = "";
    char const *r2 = NULL;
    if((set_reasons || cas_reason_show) && ev_reason) {
        char const *cut = strchr(ev_reason, '\n');
        int n1 = cut ? (int)(cut - ev_reason) : (int)strlen(ev_reason);
        if(n1 > (int)sizeof r1 - 1) n1 = sizeof r1 - 1;
        memcpy(r1, ev_reason, n1);
        r1[n1] = 0;
        if(cut) r2 = cut + 1;
        else if(os_text_width(OSF_MENU, r1) > 296) {
            int at = -1;
            for(int i = n1 - 1; i > 0 && at < 0; i--) {
                if(r1[i] != ' ') continue;
                r1[i] = 0;
                if(os_text_width(OSF_MENU, r1) <= 274) at = i;
            }
            if(at >= 0) r2 = ev_reason + at + 1;
            else { memcpy(r1, ev_reason, n1); r1[n1] = 0; }
        }
    }
    char const *nl = strchr(msg, '\n');        /* the OS's two-line messages */
    if(nl) {
        char l1[32];
        int n1 = (int)(nl - msg);          /* (no "%.*s": fxlibc has no '*') */
        if(n1 > (int)sizeof l1 - 1) n1 = sizeof l1 - 1;
        memcpy(l1, msg, n1);
        l1[n1] = 0;
        os_text(OS_X + 72, OS_Y + 86, OSF_MENU, OS_BLACK, l1);
        os_text(OS_X + 72, OS_Y + 104, OSF_MENU, OS_BLACK, nl + 1);
    }
    else os_text(OS_X + 72, OS_Y + (r2 ? 80 : 104), OSF_MENU, OS_BLACK, msg);
    if(r2) {
        os_text(OS_X + 72, OS_Y + 100, OSF_MENU, OS_BLACK, r1);
        os_text(OS_X + 72, OS_Y + 120, OSF_MENU, OS_BLACK, r2);
    }
    else if(r1[0]) os_text(OS_X + 46, OS_Y + 128, OSF_MENU, OS_BLACK, r1);
    dupdate();
    key_wait_release();
    key_wait();
}


/* Calculate's Tools and Format popups also have the dotted rule above their
   first row while another row is lit (measured, OS 02.20) */
static void rule_above(int i, int y, bool s)
{
    if(i == 0 && !s)
        for(int x = 32; x <= 344; x += 2) gint_vram[DWIDTH * (OS_Y + y - 4) + OS_X + x] = OS_BLACK;
}

static int calc_popup(char const *title, popitem_t const *items, int n)
{
    popup_art = rule_above;
    int r = popup_list(title, items, n, 0, draw_behind);
    popup_art = NULL;
    return r;
}

/* "Delete Line?" / "Delete All?": popup_ask's dialog (title at y 49), which
   also has the dotted rule above OK while Cancel is lit (measured). True on OK. */
static bool calc_ask(char const *title)
{
    int sel = 0;
    bool under1 = true;
    key_wait_release();
    while(1) {
        popup_under(draw_behind, &under1);
        popup_frame(35, 132);
        os_text(OS_X + 43, OS_Y + 49, OSF_MENU, OS_BLACK, title);
        for(int k = 0; k < 2; k++) {
            int y = 111 + 25 * k;
            bool s = k == sel;
            popup_row(y, s, false, false);
            if(!k && !s) rule_above(0, y, false);
            popup_badge(40, y - 2, k, s);
            os_text(OS_X + 67, OS_Y + y, OSF_MENU, s ? OS_WHITE : OS_BLACK, k ? "Cancel" : "OK");
        }
        dupdate();
        int k = key_wait();
        if(k == K_UP || k == K_DOWN) sel ^= 1;
        if(k == K_1 || k == K_2) { sel = k != K_1; break; }
        if(k == K_OK || k == K_EXE) break;
        if(k == K_BACK || k == K_AC) { sel = 1; break; }
    }
    key_wait_release();
    return sel == 0;
}

//--- Menus: SETTINGS, VARIABLE, CATALOG (contents read off the real OS) -----------

#define format_menu set_format_menu

//--- Input ---------------------------------------------------------------------

typedef struct { int key; int kind; char const *text; } action_t;
enum { A_TEXT = 100, A_TOKEN, A_POW2, A_EPOW, A_EXP10, A_INS };

/* What each key types: plain, after SHIFT, after ALPHA (from the scrape of
   Calculate/keys on OS 02.20). Codes: ° 8C, θ E647, → E691, ∠ 7F54, i 7F50,
   π E64F, x 90, (-) 87, ×10 E6F4 E6F5. */
static action_t const plain[] = {
    { K_0, A_TEXT, "0" }, { K_1, A_TEXT, "1" }, { K_2, A_TEXT, "2" }, { K_3, A_TEXT, "3" },
    { K_4, A_TEXT, "4" }, { K_5, A_TEXT, "5" }, { K_6, A_TEXT, "6" }, { K_7, A_TEXT, "7" },
    { K_8, A_TEXT, "8" }, { K_9, A_TEXT, "9" }, { K_DOT, A_TEXT, "." },
    { K_PLUS, A_TEXT, "+" }, { K_MINUS, A_TEXT, "-" }, { K_MUL, A_TEXT, CH_MUL },
    { K_DIV, A_TEXT, CH_DIV }, { K_LPAR, A_TEXT, "(" }, { K_RPAR, A_TEXT, ")" },
    { K_COMMA, A_TEXT, "," }, { K_XTT, A_TEXT, "\x90" },
    { K_SIN, A_TOKEN, (char const *)(uintptr_t)TOK_SIN },
    { K_COS, A_TOKEN, (char const *)(uintptr_t)TOK_COS },
    { K_TAN, A_TOKEN, (char const *)(uintptr_t)TOK_TAN },
    { K_FRAC, IT_FRAC, NULL }, { K_SQRT, IT_SQRT, NULL }, { K_POW, IT_POW, NULL },
    { K_SQUARE, A_POW2, NULL }, { K_EXP, A_EPOW, NULL }, { K_EXP10, A_EXP10, NULL },
};
static action_t const shifted[] = {
    { K_XTT, A_TEXT, "\xE6\x91" }, { K_FRAC, IT_MIXED, NULL }, { K_SQRT, IT_NROOT, NULL },
    { K_POW, IT_LOGB, NULL },
    { K_SQUARE, A_TOKEN, (char const *)(uintptr_t)TOK_LOG },
    { K_EXP, A_TOKEN, (char const *)(uintptr_t)TOK_LN },
    { K_COMMA, A_TEXT, ":" },
    { K_SIN, A_TOKEN, (char const *)(uintptr_t)TOK_ASIN },
    { K_COS, A_TOKEN, (char const *)(uintptr_t)TOK_ACOS },
    { K_TAN, A_TOKEN, (char const *)(uintptr_t)TOK_ATAN },
    { K_LPAR, A_TEXT, "=" }, { K_PLUS, A_TEXT, "\x8C" }, { K_MINUS, A_TEXT, "\x87" },
    { K_1, A_TEXT, "r" }, { K_2, A_TEXT, "\xE6\x47" }, { K_4, A_TEXT, "[" }, { K_5, A_TEXT, "]" },
    { K_7, A_TEXT, "\xE6\x4F" }, { K_8, A_TEXT, "\x7F\x54" }, { K_9, A_TEXT, "\x7F\x50" },
    { K_DEL, A_INS, NULL },
};
static action_t const alpha[] = {
    { K_XTT, A_TEXT, "A" }, { K_FRAC, A_TEXT, "B" }, { K_SQRT, A_TEXT, "C" }, { K_POW, A_TEXT, "D" },
    { K_SQUARE, A_TEXT, "E" }, { K_EXP, A_TEXT, "F" }, { K_COMMA, A_TEXT, "G" }, { K_SIN, A_TEXT, "H" },
    { K_COS, A_TEXT, "I" }, { K_TAN, A_TEXT, "J" }, { K_LPAR, A_TEXT, "K" }, { K_RPAR, A_TEXT, "L" },
    { K_MUL, A_TEXT, "S" }, { K_DIV, A_TEXT, "T" }, { K_PLUS, A_TEXT, "X" }, { K_MINUS, A_TEXT, "Y" },
    { K_0, A_TEXT, "Z" }, { K_1, A_TEXT, "U" }, { K_2, A_TEXT, "V" }, { K_3, A_TEXT, "W" },
    { K_4, A_TEXT, "P" }, { K_5, A_TEXT, "Q" }, { K_6, A_TEXT, "R" }, { K_7, A_TEXT, "M" },
    { K_8, A_TEXT, "N" }, { K_9, A_TEXT, "O" }, { K_DOT, A_TEXT, " " }, { K_EXP10, A_TEXT, "\"" },
    { K_FORMAT, A_TOKEN, (char const *)(uintptr_t)TOK_ANS },
};

static action_t const *lookup(action_t const *t, int n, int key)
{
    for(int i = 0; i < n; i++)
        if(t[i].key == key) return &t[i];
    return NULL;
}

/* Typing an operator first on a new line puts Ans in front of it */
static void auto_ans(action_t const *a)
{
    if(no_auto_ans || nhist == 0 || edit >= 0 || !m2_empty(line) || cur.e != line) return;
    bool op = (a->kind == A_TEXT && (!strcmp(a->text, "+") || !strcmp(a->text, "-")
            || !strcmp(a->text, CH_MUL) || !strcmp(a->text, CH_DIV)))
            || a->kind == A_POW2 || a->kind == IT_POW;
    if(!op) return;
    value_t const *last = &hist[nhist - 1].val;
    if(last->kind == EVK_MAT || last->kind == EVK_VCT) mat_insert_ans(&cur);
    else m2_insert_char(&cur, TOK_ANS);
}

/* Is there a value just before the cursor for ^ / x² to raise? */
static bool has_base(void)
{
    if(cur.pos == 0) return false;
    item_t const *it = &cur.e->it[cur.pos - 1];
    if(it->kind != IT_CHAR) return true;
    uint16_t k = it->code;
    if(k >= TOK_BASE) return k == TOK_ANS;
    return !(k == '+' || k == '-' || k == 0xA9 || k == 0xB9 || k == '(' || k == ',' || k == '='
          || k == ':' || k == 0x87 || k == 0xE691);
}

/* Is the cursor in the exponent of a ×10 number? (digits and (-) only) */
static bool in_exp10(void)
{
    expr_t *e = cur.e;
    if(!e->parent) return false;
    expr_t *p = e->parent;
    int i = e->parent_item;
    return p->it[i].kind == IT_POW && i > 0 && p->it[i - 1].kind == IT_CHAR && p->it[i - 1].code == 0xE6F5;
}

static void do_action(action_t const *a)
{
    if(in_exp10() && !(a->kind == A_TEXT && ((a->text[0] >= '0' && a->text[0] <= '9' && !a->text[1])
                                             || (unsigned char)a->text[0] == 0x87)))
        return;
    auto_ans(a);
    if((a->kind == A_POW2 || a->kind == IT_POW) && cur.pos > 0 && cur.e->it[cur.pos - 1].kind == IT_POW) {
        /* A power straight after a power. Casio's OS ignores the key (3 x² x²
           stays 3²). CG100+ raises the whole power, written with the brackets
           Casio itself needs for it: (3²)², then the new exponent. */
        int s0 = m2_operand_start(cur.e, cur.pos);
        cursor_t c = { cur.e, cur.pos };
        m2_insert_char(&c, ')');
        c.pos = s0;
        m2_insert_char(&c, '(');
        cur.pos += 2;
    }
    if((a->kind == A_POW2 || a->kind == IT_POW) && !has_base()) {
        m2_insert_template(&cur, IT_POWB);               /* cursor in the base box */
        if(a->kind == A_POW2) {
            expr_t *base = cur.e;
            item_t *t = &base->parent->it[base->parent_item];
            cursor_t e = { t->b, 0 };
            m2_insert_string(&e, "2");
        }
        return;
    }
    if(a->kind == A_INS) { m2_overwrite = !m2_overwrite; return; }
    /* Overwrite mode: a typed character replaces the one at the cursor */
    if(m2_overwrite && (a->kind == A_TEXT || a->kind == A_TOKEN) && cur.pos < cur.e->n
       && cur.e->it[cur.pos].kind == IT_CHAR) {
        cur.pos++;
        m2_delete(&cur);
    }
    switch(a->kind) {
    case A_TEXT:  m2_insert_string(&cur, a->text); break;
    case A_TOKEN: m2_insert_char(&cur, (uint16_t)(uintptr_t)a->text); break;
    case A_POW2:  m2_insert_pow(&cur, "2"); break;
    case A_EPOW:  m2_insert_char(&cur, 'e'); m2_insert_template(&cur, IT_POW); break;
    case A_EXP10: m2_insert_string(&cur, "\xE6\xF4\xE6\xF5"); m2_insert_template(&cur, IT_POW); break;
    default:      m2_insert_capture(&cur, a->kind); break;     /* fraction, mixed, nth root: with the value before them */
    }
}

static void reset_line(void)
{
    m2_clear(line);
    cur.e = line;
    cur.pos = 0;
}

static void entry_free(entry_t *h)
{
    m2_free(h->expr);
    m2_free(h->res);
    mat_drop(&h->val);
    for(int i = 0; i < h->nwork; i++) m2_free(h->work[i]);
    free(h->work);
    h->work = NULL;
    if(h->exact) m2_free(h->exact);
    h->exact = NULL;
    if(h->orig) m2_free(h->orig);
    h->orig = NULL;
    h->nwork = 0;
}

static void clear_history(void)
{
    if(edit >= 0) { edit = -1; cur.e = line; cur.pos = line->n; }
    while(nhist > 0) {
        nhist--;
        entry_free(&hist[nhist]);
    }
    sel = -1;
}

/* On EXE the history shows a ×10 number in brackets: (1.5×10³) */
static void bracket_exp10(expr_t *e)
{
    for(int i = 2; i < e->n; i++) {
        if(e->it[i].kind != IT_POW || e->it[i - 1].kind != IT_CHAR || e->it[i - 1].code != 0xE6F5
           || e->it[i - 2].kind != IT_CHAR || e->it[i - 2].code != 0xE6F4) continue;
        int s = i - 2;
        while(s > 0 && e->it[s - 1].kind == IT_CHAR
              && ((e->it[s - 1].code >= '0' && e->it[s - 1].code <= '9') || e->it[s - 1].code == '.'
                  || e->it[s - 1].code == 0x87)) s--;
        cursor_t c = { e, i + 1 };
        m2_insert_char(&c, ')');
        c.pos = s;
        m2_insert_char(&c, '(');
        i += 2;
    }
}

/* A ×10 exponent with more than two digits is a Syntax ERROR */
static bool exp10_too_long(expr_t const *e)
{
    for(int i = 1; i < e->n; i++)
        if(e->it[i].kind == IT_POW && e->it[i - 1].kind == IT_CHAR && e->it[i - 1].code == 0xE6F5) {
            int digits = 0;
            for(int k = 0; k < e->it[i].a->n; k++)
                if(e->it[i].a->it[k].code != 0x87) digits++;
            if(digits > 2) return true;
        }
    return false;
}

/* Settings > Exact ln and e (CG100+): a line with ln, log or e whose answer
   is a decimal, written exactly when the symbolic core finds a short exact
   form with the same value (letters and trig in degrees fall back by that check) */
static bool has_ln(cx a)
{
    if(c_type(a) == C_FN && c_kind(a) == F_LN) return true;
    for(int i = 0; i < c_n(a); i++) if(has_ln(c_arg(a, i))) return true;
    return false;
}
static bool exact_log(char const *ascii, expr_t *res, double want)
{
    if(!strstr(ascii, "ln(") && !strstr(ascii, "log") && !strstr(ascii, "e^")) return false;
    if(strstr(ascii, "Ans") || !isfinite(want) || !cas_init(0, 0, 0)) return false;
    cas_reset();
    cx a = cas_parse(ascii);
    if(!a || cas_error) return false;
    for(int s = 0; s < S_PI; s++) if(!c_free_of(a, s)) return false;   /* letters: the evaluator's values */
    cx r = cas_simplify(a);
    if(!r || cas_error || c_has_float(r) || (c_free_of(r, S_E) && !has_ln(r))) return false;
    double v = cas_eval(r, NULL);
    if(!isfinite(v) || fabs(v - want) > 1e-9 * (1 + fabs(want))) return false;
    expr_t *t = m2_new(NULL, 0, false);
    cas_show(r, t);
    int w, u, d;
    m2_measure(t, &w, &u, &d);
    bool ok = t->n <= 40 && w <= RIGHT;
    m2_free(t);
    if(ok) cas_show(r, res);
    return ok;
}

/* CG100+: is this line an equation or inequality in a letter, with no command of
   its own? (EXE alone then solves it. On the OS such a line is a Syntax ERROR.) */
static bool solvable_line(char const *s)
{
    bool rel = false, letter = false;
    int depth = 0;
    if(strstr(s, "->") || strstr(s, "Ans")) return false;
    for(char const *p = s; *p; p++) {
        if(*p == '(' || *p == '{' || *p == '[') depth++;
        else if(*p == ')' || *p == '}' || *p == ']') depth--;
        else if(depth == 0 && (*p == '=' || *p == '<' || *p == '>')) rel = true;
        else if(*p == ',' && depth == 0) return false;
        if((*p >= 'A' && *p <= 'Z') || *p == 'x') {
            bool word = (p > s && ((p[-1] >= 'a' && p[-1] <= 'z') || (p[-1] >= 'A' && p[-1] <= 'Z')))
                     || (p[1] >= 'a' && p[1] <= 'z') || (p[1] >= 'A' && p[1] <= 'Z');
            if(!word) letter = true;
        }
    }
    return rel && letter;
}

/* Work out the calculation line e into the history entry h. fresh: h is a new
   entry (else its old result is replaced). active: the cursor is in e. Returns
   0, or the error after showing its popup (h is then left as it was). */
static int evaluate(expr_t *e_line, entry_t *h, bool fresh, bool active, bool *matwin)
{
    char ascii[256];
    bool long_exp = exp10_too_long(e_line);
    int n0 = e_line->n;
    bracket_exp10(e_line);
    if(e_line->n != n0 && active) { cur.e = e_line; cur.pos = e_line->n; }
    m2_to_ascii(e_line, ascii, sizeof ascii);
    expr_t *res = m2_new(NULL, 0, false);
    int e = EV_SYNTAX;
    ev_reason = NULL;
    dist_warn.pending = false;
    bool symbolic = !long_exp && cas_line(ascii, res, &e);     /* expand(, factor(, solve(, diff( ...: cas_cmd.c */
    if(!long_exp && !symbolic && os_extras && solvable_line(ascii)) {
        /* CG100+: an equation with EXE alone is solved, as solve( would */
        char eq[sizeof ascii + 8];
        snprintf(eq, sizeof eq, "solve(%s)", ascii);
        m2_clear(res);
        symbolic = cas_line(eq, res, &e);
    }
    if(!long_exp && !symbolic) e = ev_line(ascii, res);
    value_t matval;                         /* a matrix, list or "Done" answer */
    bool matres = !long_exp && !symbolic && !e && mat_take_result(&matval);
    if(set_bigint && !symbolic && !matres && (e == EV_OK || e == EV_MATH)) {
        /* Settings > Unlimited Integers: whole-number answers exactly, with no size limit */
        char *big = bi_eval(ascii);
        if(big) {
            int digits = (int)strlen(big) - ((unsigned char)big[0] == 0x87);
            if(e == EV_MATH || digits > 10) {
                m2_clear(res);
                cursor_t rc = { res, 0 };
                m2_insert_string(&rc, big);
                e = EV_OK;
            }
            free(big);
        }
    }
    if(e) {
        m2_free(res);
        if(long_exp) ev_reason = "A \xa9" "10 exponent has at most 2 digits";
        char const *own = dist_error_name(ev_reason);
        error_popup(own ? own : ev_message(e));
        return e;
    }
    if(dist_warn.pending) dist_warning_show(draw_screen);
    if(!fresh) {                            /* run again: the old answer goes */
        m2_free(h->res);
        mat_drop(&h->val);
        for(int i = 0; i < h->nwork; i++) m2_free(h->work[i]);
        free(h->work);
        if(h->exact) m2_free(h->exact);
        if(h->orig) m2_free(h->orig);
    }
    h->orig = NULL;
    h->expr = e_line;
    h->res = res;
    h->val = matres ? matval : ev_ans;
    if(!symbolic) cas_set_ans(0);           /* Ans is a number again */
    {
        /* is the result shown as a decimal? (it has no fraction, root or π) */
        bool dec = true;
        for(int k = 0; k < res->n; k++)
            if(res->it[k].kind != IT_CHAR || res->it[k].code == 0xE64F) dec = false;
        h->exact = NULL;
        if(dec && !symbolic && !matres && set_exactlog && exact_log(ascii, res, ev_ans.d)) {
            h->exact = m2_copy(res, NULL, 0);
            dec = false;
        }
        h->decimal = dec;
        h->mixed = false;
        h->symbolic = symbolic;
        h->work = symbolic ? cas_work_rows : NULL;
        h->nwork = symbolic ? cas_work_nrows : 0;
        cas_work_rows = NULL;
        cas_work_nrows = 0;
    }
    if(matwin) *matwin = matres && (matval.kind == EVK_MAT || matval.kind == EVK_VCT) && res->it[0].kind != IT_GRID;
    return 0;
}

static void execute(void)
{
    entry_t t;
    bool matwin = false;
    memset(&t, 0, sizeof t);
    if(evaluate(line, &t, true, true, &matwin)) return;
    if(nhist == MAXHIST) {
        entry_free(&hist[0]);
        memmove(hist, hist + 1, sizeof *hist * (MAXHIST - 1));
        nhist--;
    }
    hist[nhist++] = t;
    line = m2_new(NULL, 0, false);
    cur.e = line;
    cur.pos = 0;
    /* too big for the history ("Mat Result"): the Ans window */
    if(matwin)
    {
        mat_ui_window(&hist[nhist - 1].val);
        sel = 2 * nhist - 1;            /* back from it: "Mat Result" lit */
    }
}

//--- History lines: edit in place, run again, copy a result (as OS 02.20 does) ---

/* The cursor leaves the history line it was editing (its text stays as typed) */
static void leave_edit(void)
{
    edit = -1;
    cur.e = line;
    cur.pos = line->n;
    hscroll = 0;
}

/* The cursor goes into the highlighted calculation line k (2i, or 2 nhist: the
   input line): where 0 at its start (RIGHT), 1 at its end (LEFT), 2 emptied
   first (AC, or a typing key) */
static void start_edit(int k, int where)
{
    expr_t *e = line;
    sel = -1;
    hscroll = 0;
    edit = -1;
    if(k < 2 * nhist) {
        entry_t *h = &hist[k / 2];
        edit = k / 2;
        if(!h->orig) h->orig = m2_copy(h->expr, NULL, 0);
        e = h->expr;
    }
    if(where == 2) m2_clear(e);
    cur.e = e;
    cur.pos = where == 1 ? e->n : 0;
}

/* BACK while editing a history line: it is as it was last run, and highlighted */
static void cancel_edit(void)
{
    entry_t *h = &hist[edit];
    if(h->orig) {
        m2_free(h->expr);
        h->expr = h->orig;
        h->orig = NULL;
    }
    sel = 2 * edit;
    leave_edit();
}

/* EXE in a history line: that line and every line below it are worked out
   again in order, Ans carried from line to line. An error stops there, with
   the cursor in the line that failed. */
static void rerun(int from)
{
    for(int i = from; i < nhist; i++) {
        entry_t *h = &hist[i];
        if(m2_empty(h->expr)) continue;
        if(i > 0 && hist[i - 1].val.kind == 0) ev_ans = hist[i - 1].val;
        if(evaluate(h->expr, h, false, i == edit, NULL)) {
            if(edit != i) { start_edit(2 * i, 1); }
            return;
        }
    }
    sel = -1;
    leave_edit();
}

/* The first line from i down that was edited and not run again, or -1 */
static int edited_from(int i)
{
    for(; i < nhist; i++) if(hist[i].orig) return i;
    return -1;
}

/* The history entry a menu acts on: the one edited or highlighted, else the last */
static int menu_entry(void)
{
    if(edit >= 0) return edit;
    if(sel >= 0 && sel / 2 < nhist) return sel / 2;
    return nhist - 1;
}

/* Wait for a key; meanwhile the cursor blinks (0.5 s on, 0.5 s off) */
static int wait_key(void)
{
    bool on = true;
    while(1) {
        int k = key_wait_timeout(500);
        if(k >= 0) { no_cursor = false; return k; }
        if(tab || sel >= 0) continue;
        on = !on;
        no_cursor = !on;
        draw();
        no_cursor = false;
    }
}

os_next_t calc_run(void)
{
    if(!line) {
        line = m2_new(NULL, 0, false);
        cur.e = line;
        cur.pos = 0;
    }
    key_wait_release();
    while(1) {
        keep_visible();
        draw();
        int k = wait_key();

        if(k == K_HOME) {
            mod = MOD_NONE;
            return GO_HOME;
        }
        if((k == K_NEXTTAB || k == K_PREVTAB) && mod == MOD_SHIFT) { mod = MOD_NONE; continue; }
        if(k == K_NEXTTAB || k == K_PREVTAB) {
            tab = (tab + (k == K_NEXTTAB ? 1 : 2)) % 3;
            mod = MOD_NONE;
            continue;
        }
        if(tab) {
            /* matrix_ui.c: the editor and the list's Tools menu */
            if(mat_ui_list_key(tab == 1, list_sel[tab], k, draw_behind)) return GO_HOME;
            int *s = &list_sel[tab], *t = &list_top[tab];
            if(k == K_UP) *s = (*s + LIST_ITEMS - 1) % LIST_ITEMS;     /* it wraps */
            if(k == K_DOWN) *s = (*s + 1) % LIST_ITEMS;
            if(*s < *t) *t = *s;
            if(*s >= *t + 6) *t = *s - 5;
            continue;
        }
        if(k == K_SHIFT) {
            if(mod == MOD_SHIFT) mod = MOD_NONE;
            else if(mod == MOD_ALOCK) mod = MOD_ALOCK_SHIFT;
            else if(mod == MOD_ALOCK_SHIFT) mod = MOD_ALOCK;
            else mod = MOD_SHIFT;
            continue;
        }
        if(k == K_ALPHA) {
            if(mod == MOD_SHIFT) mod = MOD_ALOCK;           /* SHIFT ALPHA: alpha lock */
            else if(mod == MOD_ALPHA || mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) mod = MOD_NONE;
            else mod = MOD_ALPHA;
            continue;
        }
        if(k == K_CATALOG && (mod == MOD_SHIFT || mod == MOD_ALOCK_SHIFT) && os_extras) {
            /* CG100+: SHIFT CATALOG (nothing on the OS) searches every Catalog item and command */
            mod = mod == MOD_ALOCK_SHIFT ? MOD_ALOCK : MOD_NONE;
            sel = -1;
            catalog_behind = draw_behind;
            catalog_search(&cur);
            continue;
        }
        if((k == K_SETTINGS || k == K_VARIABLE || k == K_CATALOG) && mod != MOD_SHIFT) {
            mod = (mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
            sel = -1;
            if(k == K_SETTINGS) settings_menu(draw_behind);
            if(k == K_VARIABLE) varmenu_run(&cur, draw_behind);
            if(k == K_CATALOG) { catalog_behind = draw_behind; catalog_run(&cur, 0); }
            continue;
        }
        if(k == K_TOOLS && mod == MOD_SHIFT) {
            mod = MOD_NONE;
            if(os_extras) help_run();           /* CG100+: SHIFT TOOLS (nothing on the OS) opens the Help page */
            continue;
        }
        if(k == K_TOOLS && !tab) {
            mod = (mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
            static popitem_t const items[] = { { "m" CH_MUL "n", NULL, 0 }, { "Delete Line", NULL, 0 },
                { "Delete All", NULL, 0 }, { "Prime Factorization", NULL, 0 }, { "Show Working", NULL, 0 },
                { "CG100+ Help", NULL, 0 } };
            int c = calc_popup("Tools", items, os_extras ? 6 : 4);
            if(c == 5) { help_run(); continue; }
            if(c == 0) { sel = -1; mat_ui_template(&cur, draw_behind); continue; }    /* m x n */
            if(c == 4 && nhist > 0) {                   /* CG100+: the method lines of a symbolic answer */
                entry_t *h = &hist[menu_entry()];
                if(h->nwork) show_working(h);
                continue;
            }
            if(c == 1 || c == 2) {
                bool ok = calc_ask(c == 1 ? "Delete Line?" : "Delete All?");
                if(ok && c == 1 && nhist > 0) {     /* the selected entry, else the last */
                    int i = menu_entry();
                    if(edit >= 0) leave_edit();
                    entry_free(&hist[i]);
                    memmove(hist + i, hist + i + 1, sizeof *hist * (nhist - i - 1));
                    nhist--;
                    sel = -1;
                }
                if(ok && c == 2) {
                    clear_history();
                    reset_line();
                }
            }
            continue;
        }

        /* Typing keys, by layer */
        action_t const *a = NULL;
        int m = mod;
        if(m == MOD_SHIFT || m == MOD_ALOCK_SHIFT)
            a = lookup(shifted, sizeof shifted / sizeof *shifted, k);
        else if(m == MOD_ALPHA || m == MOD_ALOCK)
            a = lookup(alpha, sizeof alpha / sizeof *alpha, k);
        else
            a = lookup(plain, sizeof plain / sizeof *plain, k);
        mod = (m == MOD_ALOCK || m == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
        if(a) {
            if(sel >= 0) {
                /* a highlighted line (measured): a result takes no typing; a calculation line is
                   emptied and typed in afresh */
                if((sel & 1) || a->kind == A_INS) continue;
                start_edit(sel, 2);
            }
            do_action(a);
            continue;
        }
        if((m == MOD_SHIFT || m == MOD_ALOCK_SHIFT) && k == K_EXE && sel < 0 && edit < 0 && !m2_empty(line)) {
            /* SHIFT EXE (the "\xe2\x89\x88" above EXE): the answer as a decimal */
            expr_t *was = line;
            execute();
            if(line != was && nhist > 0) {
                entry_t *h = &hist[nhist - 1];
                h->decimal = true;
                ev_show(h->val, 2, h->res);
            }
            continue;
        }
        if(m != MOD_NONE && m != MOD_ALOCK)
            continue;                      /* SHIFT/ALPHA + a key with nothing on it */

        if(k == K_FORMAT && nhist > 0 && edit < 0 && (sel < 0 ? m2_empty(line) : true)) {
            /* FORMAT (Toggle): standard form <-> decimal, on the selected or last result */
            entry_t *h = &hist[menu_entry()];
            if(h->symbolic) { if(h->nwork) show_working(h); continue; }
            if(h->exact) {                         /* Exact ln and e: exact <-> decimal */
                h->decimal = !h->decimal;
                if(h->decimal) ev_show(h->val, 2, h->res);
                else { m2_free(h->res); h->res = m2_copy(h->exact, NULL, 0); }
                continue;
            }
            if(format_menu) {
                static popitem_t const fm[5] = { { "\x02" "0", NULL, 0 }, { "\x02" "1", NULL, 0 },
                    { "Sexagesimal", NULL, 0 }, { "ENG Notation", NULL, 0 }, { "Reverse ENG Notation", NULL, 0 } };
                int f = calc_popup("Format", fm, 5);
                if(f == 0) { h->decimal = !h->decimal; ev_show(h->val, h->decimal ? 2 : 1, h->res); }
                if(f == 1) { h->mixed = !h->mixed; ev_show(h->val, h->mixed ? 3 : 1, h->res); }
                if(f >= 2) ev_show(h->val, f + 2, h->res);
                continue;
            }
            h->decimal = !h->decimal;
            ev_show(h->val, h->decimal ? 2 : 1, h->res);
            continue;
        }
        if(k == K_UP) {
            if(sel >= 0) { if(sel > 0) sel--; }
            else if(!m2_up(&cur)) {
                if(edit > 0) { sel = 2 * edit - 1; leave_edit(); }       /* out of an edited line: the result above */
                else if(edit < 0 && nhist > 0) sel = 2 * nhist - 1;
            }
            continue;
        }
        if(k == K_DOWN) {
            if(sel >= 0) {
                /* the input line is a line to stop on only when it has text */
                if(sel < 2 * nhist - 1 || (sel == 2 * nhist - 1 && !m2_empty(line))) sel++;
                else if(sel == 2 * nhist - 1) sel = -1;
            }
            else if(!m2_down(&cur) && edit >= 0) { sel = 2 * edit + 1; leave_edit(); }
            continue;
        }
        if(sel >= 0) {
            if(sel & 1) {
                /* a result: OK or EXE puts it in the input line (a big matrix: its Ans window) */
                if(k == K_OK || k == K_EXE) {
                    entry_t *h = &hist[sel / 2];
                    if((h->val.kind == EVK_MAT || h->val.kind == EVK_VCT) && h->res->n && h->res->it[0].kind != IT_GRID)
                        mat_ui_window(&h->val);
                    else {
                        sel = -1;
                        m2_insert_expr(&cur, h->res);
                    }
                }
                continue;
            }
            /* a calculation line: LEFT / RIGHT put the cursor in it (at its end / start), AC empties it */
            if(k == K_LEFT || k == K_RIGHT) start_edit(sel, k == K_LEFT ? 1 : 0);
            else if(k == K_AC) start_edit(sel, 2);
            else if(k == K_OK) sel = -1;
            else if(k == K_EXE) {
                if(sel == 2 * nhist) { sel = -1; execute(); }
                else {
                    int from = edited_from(sel / 2);
                    sel = -1;
                    if(from >= 0) rerun(from);
                }
            }
            continue;
        }
        if(k == K_DEL)   m2_delete(&cur);
        if(k == K_LEFT)  m2_left(&cur);
        if(k == K_RIGHT) m2_right(&cur);
        if(edit >= 0) {
            /* in a history line: AC empties it, BACK undoes the edit, EXE runs it and the lines below */
            if(k == K_AC) { m2_clear(hist[edit].expr); cur.e = hist[edit].expr; cur.pos = 0; }
            if(k == K_BACK) cancel_edit();
            if((k == K_EXE || k == K_OK) && !m2_empty(hist[edit].expr)) rerun(edit);
            continue;
        }
        if(k == K_AC) {
            /* an empty line: AC asks to clear the history (measured: the Tools > Delete All dialog) */
            if(!m2_empty(line)) reset_line();
            else if(nhist > 0 && calc_ask("Delete All?")) { clear_history(); reset_line(); }
        }
        if((k == K_EXE || k == K_OK) && !m2_empty(line))
            execute();
    }
}


/* Typing in another app's input line with Calculate's keys (SHIFT/ALPHA,
   templates, cursor keys, DEL). Returns true if the key was used. The
   status-bar indicator state is shared (keypad_mod). */
bool keypad_type(cursor_t *c, int k)
{
    if(k == K_SHIFT) {
        mod = (mod == MOD_SHIFT) ? MOD_NONE : (mod == MOD_ALOCK ? MOD_ALOCK_SHIFT : MOD_SHIFT);
        return true;
    }
    if(k == K_ALPHA) {
        if(mod == MOD_SHIFT) mod = MOD_ALOCK;
        else if(mod == MOD_ALPHA || mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) mod = MOD_NONE;
        else mod = MOD_ALPHA;
        return true;
    }
    action_t const *a;
    int m = mod;
    if(m == MOD_SHIFT || m == MOD_ALOCK_SHIFT) a = lookup(shifted, sizeof shifted / sizeof *shifted, k);
    else if(m == MOD_ALPHA || m == MOD_ALOCK) a = lookup(alpha, sizeof alpha / sizeof *alpha, k);
    else a = lookup(plain, sizeof plain / sizeof *plain, k);
    mod = (m == MOD_ALOCK || m == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
    cursor_t save = cur;
    cur = *c;
    bool used = false;
    if(a) { no_auto_ans = true; do_action(a); no_auto_ans = false; used = true; }
    else if(m == MOD_NONE || m == MOD_ALOCK) {
        if(k == K_DEL)   { m2_delete(&cur); used = true; }
        if(k == K_LEFT)  { m2_left(&cur); used = true; }
        if(k == K_RIGHT) { m2_right(&cur); used = true; }
        if(k == K_UP)    used = m2_up(&cur);
        if(k == K_DOWN)  used = m2_down(&cur);
    }
    *c = cur;
    cur = save;
    return used;
}

int keypad_mod(void) { return mod; }
