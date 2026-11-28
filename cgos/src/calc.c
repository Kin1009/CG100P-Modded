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

   Evaluation and the exact display rules: eval.c. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "err_assets.h"
#include "eval.h"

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
void popup_dim(void);

#define TOP       24      /* first content row with text */
#define BOTTOM    192
#define RIGHT     377     /* results end just before this x */
#define GAP       3
#define MAXHIST   30

typedef struct {
    expr_t *expr;           /* what was typed (2D) */
    expr_t *res;            /* the result, as Casio-coded text */
} entry_t;

static entry_t hist[MAXHIST];
static int nhist = 0;
static expr_t *line;        /* the input line */
static cursor_t cur;
static int sel = -1;        /* selected history line: 2i = expression i, 2i+1 = result i */
static int scroll;          /* rows of the history above the view */

enum { MOD_NONE, MOD_SHIFT, MOD_ALPHA, MOD_ALOCK, MOD_ALOCK_SHIFT };
static int mod;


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

static int line_h_(expr_t const *e, bool result)
{
    int w, u, d;
    m2_measure(e, &w, &u, &d);
    return stack_up(e, result) + d + GAP;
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
    *top = y; *h = 0;
}

#define VIEW (BOTTOM - TOP)

static void keep_visible(void)
{
    int H = total_height();
    if(sel < 0) { scroll = H > VIEW ? H - VIEW : 0; return; }
    int t, h;
    line_span(sel, &t, &h);
    if(t < scroll) scroll = t;
    if(t + h > scroll + VIEW) scroll = t + h - VIEW;
    if(scroll > (H > VIEW ? H - VIEW : 0)) scroll = H > VIEW ? H - VIEW : 0;
    if(scroll < 0) scroll = 0;
}

static void scrollbar(void)
{
    int H = total_height(), y0 = 24, y1 = 190, track = y1 - y0 + 1;
    if(H > VIEW) {
        int len = track * VIEW / H;
        int top = y0 + (2 * scroll * track + H) / (2 * H);
        if(top + len - 1 > y1) top = y1 - len + 1;
        y0 = top; y1 = top + len - 1;
    }
    drect(OS_X + 381, OS_Y + y0, OS_X + 381, OS_Y + y1, OS_BLACK);
    drect(OS_X + 380, OS_Y + y0 + 1, OS_X + 380, OS_Y + y1 - 1, OS_BLACK);
    drect(OS_X + 382, OS_Y + y0 + 1, OS_X + 382, OS_Y + y1 - 1, OS_BLACK);
}

static void draw_screen(void);

static void draw(void)
{
    draw_screen();
    dupdate();
}

static void draw_screen(void)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    dimage(OS_X, OS_Y, &img_calc_status);
    if(mod == MOD_SHIFT || mod == MOD_ALOCK_SHIFT) dimage(OS_X + 16, OS_Y, &img_mod_shift);
    else if(mod == MOD_ALPHA) dimage(OS_X + 16, OS_Y, &img_mod_alpha);
    else if(mod == MOD_ALOCK) dimage(OS_X + 16, OS_Y, &img_mod_alock);

    m2_clip(23, BOTTOM);
    int y = TOP - scroll, w, up, down;
    for(int i = 0; i < nhist; i++) {
        for(int j = 0; j < 2; j++) {
            expr_t *e = j ? hist[i].res : hist[i].expr;
            m2_measure(e, &w, &up, &down);
            up = stack_up(e, j);
            int x = j ? RIGHT - w : 0;
            if(sel == 2 * i + j) {
                int y0 = y, y1 = y + up + down + 2;
                if(y0 < 23) y0 = 23;
                if(y1 > BOTTOM) y1 = BOTTOM;
                if(y0 <= y1)
                    drect(OS_X + x, OS_Y + y0, OS_X + x + w - 1, OS_Y + y1, OS_BLACK);
                m2_draw_color(e, x, y + up, OS_WHITE);
            }
            else
                m2_draw(e, x, y + up, NULL);
            y += up + down + GAP;
        }
    }
    m2_measure(line, &w, &up, &down);
    m2_draw(line, 0, y + up, sel < 0 ? &cur : NULL);
    m2_clip(0, OS_H - 1);

    scrollbar();
    dimage(OS_X, OS_Y + 193, &img_calc_tabs);
}

//--- Error popup -----------------------------------------------------------------

static void error_popup(char const *msg)
{
    draw_screen();
    popup_dim();
    for(int r = 0; r < ERR_H; r++)
        for(int c = 0; c < ERR_W; c++) {
            int i = r * ERR_W + c;
            int v = (err_panel[i >> 2] >> (6 - 2 * (i & 3))) & 3;
            static uint16_t const col[4] = { 0, OS_WHITE, OS_BLACK, 0xf800 };
            if(v) gint_vram[DWIDTH * (OS_Y + ERR_Y + r) + OS_X + ERR_X + c] = col[v];
        }
    os_text(OS_X + 72, OS_Y + 104, OSF_MENU, OS_BLACK, msg);
    dupdate();
    key_wait_release();
    key_wait();
}

//--- Input ---------------------------------------------------------------------

typedef struct { int key; int kind; char const *text; } action_t;
enum { A_TEXT = 100, A_TOKEN, A_POW2, A_EPOW, A_EXP10 };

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
    if(nhist == 0 || !m2_empty(line) || cur.e != line) return;
    bool op = (a->kind == A_TEXT && (!strcmp(a->text, "+") || !strcmp(a->text, "-")
            || !strcmp(a->text, CH_MUL) || !strcmp(a->text, CH_DIV)))
            || a->kind == A_POW2 || a->kind == IT_POW;
    if(op) m2_insert_char(&cur, TOK_ANS);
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

static void do_action(action_t const *a)
{
    auto_ans(a);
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
    switch(a->kind) {
    case A_TEXT:  m2_insert_string(&cur, a->text); break;
    case A_TOKEN: m2_insert_char(&cur, (uint16_t)(uintptr_t)a->text); break;
    case A_POW2:  m2_insert_pow(&cur, "2"); break;
    case A_EPOW:  m2_insert_char(&cur, 'e'); m2_insert_template(&cur, IT_POW); break;
    case A_EXP10: m2_insert_string(&cur, "\xE6\xF4\xE6\xF5"); m2_insert_template(&cur, IT_POW); break;
    default:      m2_insert_template(&cur, a->kind); break;
    }
}

static void reset_line(void)
{
    m2_clear(line);
    cur.e = line;
    cur.pos = 0;
}

static void clear_history(void)
{
    while(nhist > 0) {
        nhist--;
        m2_free(hist[nhist].expr);
        m2_free(hist[nhist].res);
    }
    sel = -1;
}

static void execute(void)
{
    char ascii[256];
    m2_to_ascii(line, ascii, sizeof ascii);
    expr_t *res = m2_new(NULL, 0, false);
    int e = ev_line(ascii, res);
    if(e) {
        m2_free(res);
        error_popup(ev_message(e));
        return;
    }
    if(nhist == MAXHIST) {
        m2_free(hist[0].expr);
        m2_free(hist[0].res);
        memmove(hist, hist + 1, sizeof *hist * (MAXHIST - 1));
        nhist--;
    }
    hist[nhist].expr = line;
    hist[nhist].res = res;
    nhist++;
    line = m2_new(NULL, 0, false);
    cur.e = line;
    cur.pos = 0;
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
        int k = key_wait();

        if(k == K_HOME) {
            mod = MOD_NONE;
            return GO_HOME;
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
        if(k == K_TOOLS) {
            mod = (mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
            static char const *const items[] = {
                "m" CH_MUL "n", "Delete Line", "Delete All", "Prime Factorization" };
            int c = popup_menu("Tools", items, 4, draw_screen);
            if(c == 1 && nhist > 0) {                 /* Delete Line: the selected or last entry */
                int i = sel >= 0 ? sel / 2 : nhist - 1;
                m2_free(hist[i].expr);
                m2_free(hist[i].res);
                memmove(hist + i, hist + i + 1, sizeof *hist * (nhist - i - 1));
                nhist--;
                sel = -1;
            }
            if(c == 2) {
                static char const *const yn[] = { "OK", "Cancel" };
                if(popup_menu("Delete All?", yn, 2, draw_screen) == 0) {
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
            sel = -1;
            do_action(a);
            continue;
        }
        if(m != MOD_NONE && m != MOD_ALOCK)
            continue;                      /* SHIFT/ALPHA + a key with nothing on it */

        if(k == K_UP) {
            if(sel >= 0) { if(sel > 0) sel--; }
            else if(!m2_up(&cur) && nhist > 0) sel = 2 * nhist - 1;
            continue;
        }
        if(k == K_DOWN) {
            if(sel >= 0) { sel++; if(sel >= 2 * nhist) sel = -1; }
            else m2_down(&cur);
            continue;
        }
        if(sel >= 0) {
            if(k == K_AC || k == K_EXE || k == K_OK || k == K_BACK) sel = -1;
            continue;
        }
        if(k == K_DEL)   m2_delete(&cur);
        if(k == K_LEFT)  m2_left(&cur);
        if(k == K_RIGHT) m2_right(&cur);
        if(k == K_AC) {
            if(m2_empty(line)) clear_history();
            reset_line();
        }
        if((k == K_EXE || k == K_OK) && !m2_empty(line))
            execute();
    }
}
