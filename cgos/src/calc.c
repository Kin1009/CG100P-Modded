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
#include "bigint.h"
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
#define BOTTOM    192
#define RIGHT     377     /* results end just before this x */
#define GAP       3
#define MAXHIST   30

typedef struct {
    expr_t *expr;           /* what was typed (2D) */
    expr_t *res;            /* the result, as Casio-coded text */
    value_t val;            /* the value (for FORMAT) */
    bool decimal;           /* shown as a decimal now */
    bool mixed;             /* shown as a mixed fraction now */
} entry_t;

static entry_t hist[MAXHIST];
static int nhist = 0;
static expr_t *line;        /* the input line */
static cursor_t cur;
static int sel = -1;        /* selected history line: 2i = expression i, 2i+1 = result i */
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
#define LIST_ITEMS 26
static uint32_t const more_icon[24] = {0,0,0,0x000f8000,0x003fe000,0x00fff800,0x00fff800,0x01fffc00,
    0x01fffc00,0x03fffe00,0x0318c600,0x0318c600,0x0318c600,0x03fffe00,0x01fffc00,0x01fffc00,
    0x00fff800,0x00fff800,0x003fe000,0x000f8000,0,0,0,0};
static uint8_t const row_chevron[10] = {0xc0,0xe0,0x70,0x38,0x1c,0x1c,0x38,0x70,0xe0,0xc0};

static void draw_list_tab(void)
{
    char const *title = tab == 1 ? "Vector" : "Matrix";
    char const *pre = tab == 1 ? " Vct " : " Mat ";
    dimage(OS_X, OS_Y, &img_status_list);
    os_text(OS_X, OS_Y + 24, OSF_MATH, 0x001f, title);
    int sel = list_sel[tab], top = list_top[tab];
    for(int k = 0; k < 6 && top + k < LIST_ITEMS; k++) {
        int i = top + k, y = 48 + 24 * k;
        bool s = (i == sel);
        uint16_t fg = s ? OS_WHITE : OS_BLACK;
        if(s) drect(OS_X, OS_Y + y, OS_X + 378, OS_Y + y + 23, OS_BLACK);
        char name[8];
        snprintf(name, sizeof name, "%s%c", pre, 'A' + i);
        os_text(OS_X, OS_Y + y, OSF_MATH, fg, name);
        os_text(OS_X + 216, OS_Y + y, OSF_MATH, fg, ":None");
        if(s) {
            for(int r = 0; r < 24; r++)
                for(int b = 0; b < 25; b++)
                    if((more_icon[r] >> (31 - b)) & 1)
                        gint_vram[DWIDTH * (OS_Y + y + r) + OS_X + 354 + b] = OS_WHITE;
        }
        else {
            for(int r = 0; r < 10; r++)
                for(int b = 0; b < 6; b++)
                    if((row_chevron[r] >> (7 - b)) & 1)
                        gint_vram[DWIDTH * (OS_Y + y + 7 + r) + OS_X + 366 + b] = OS_BLACK;
        }
    }
    int t0 = 48, t1 = 191, track = t1 - t0 + 1;
    /* Casio's thumb (31 rows) fits 28 entries; the two after Z are not known yet */
    int len = (track * 6 + 14) / 28, y0 = t0 + track * top / 28, y1 = y0 + len - 1;
    drect(OS_X + 381, OS_Y + y0, OS_X + 381, OS_Y + y1, OS_BLACK);
    drect(OS_X + 380, OS_Y + y0 + 1, OS_X + 380, OS_Y + y1 - 1, OS_BLACK);
    drect(OS_X + 382, OS_Y + y0 + 1, OS_X + 382, OS_Y + y1 - 1, OS_BLACK);
    dimage(OS_X, OS_Y + 193, tab == 1 ? &img_tabs_vec : &img_tabs_mat);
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
#define TEXT_END 359
#define CUR_MAX  342        /* the cursor is kept at or left of this x */

static void marker(int x, int L, uint16_t const *bits, bool flip)
{
    for(int r = 0; r < 15; r++)
        for(int c = 0; c < 15; c++) {
            int b = flip ? 14 - c : c;
            if((bits[r] >> (14 - b)) & 1) {
                int yy = L + 3 + r;
                if(yy >= 23 && yy <= BOTTOM)
                    gint_vram[DWIDTH * (OS_Y + yy) + OS_X + x + c] = 0x001f;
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
    for(int i = 0; i < e->n; i++) if(e->it[i].kind != IT_CHAR) return 1;
    return (e->n + WRAP - 1) / WRAP;
}

static int line_h_(expr_t const *e, bool result)
{
    int w, u, d;
    m2_measure(e, &w, &u, &d);
    if(result && wrap_rows(e) > 1) return wrap_rows(e) * (21 + GAP);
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

static void draw_screen(void)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    if(tab) { draw_list_tab(); return; }
    dimage(OS_X, OS_Y, ev_angle == ANGLE_DEG ? &img_calc_status_deg
                     : ev_angle == ANGLE_GRA ? &img_calc_status_gra : &img_calc_status);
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
                        drect(OS_X + RIGHT - pw, OS_Y + y, OS_X + RIGHT - 1, OS_Y + y + 23, OS_BLACK);
                    if(sel == 2 * i + j) m2_draw_color(&part, RIGHT - pw, y, OS_WHITE);
                    else m2_draw(&part, RIGHT - pw, y, NULL);
                    y += 21 + GAP;
                }
                continue;
            }
            int x = j ? RIGHT - w : 0;
            if(sel == 2 * i + j) {
                int y0 = y, y1 = y + up + down + 2;
                if(y0 < 23) y0 = 23;
                if(y1 > BOTTOM) y1 = BOTTOM;
                if(y0 <= y1)
                    drect(OS_X + x, OS_Y + y0, OS_X + x + w - 1, OS_Y + y1, OS_BLACK);
                m2_draw_color(e, x, y + up, OS_WHITE);
            }
            else {
                if(!j && w > TEXT_END + 1) m2_clip_x(0, TEXT_END);
                m2_draw(e, x, y + up, NULL);
                m2_clip_x(0, OS_W - 1);
                if(!j && w > TEXT_END + 1) marker(361, y + up, mark_right_line, false);
            }
            y += up + down + GAP;
        }
    }
    m2_measure(line, &w, &up, &down);
    if(sel < 0) {
        /* Keep the cursor in view: measure where it lands, scroll, redraw */
        m2_clip(-1000, -1000);
        m2_draw(line, -hscroll, y + up, &cur);
        int cx = m2_cursor_x;
        if(cx > CUR_MAX) hscroll += cx - CUR_MAX;
        if(cx < 18 && hscroll > 0) { hscroll -= 18 - cx; if(hscroll < 0) hscroll = 0; }
        if(hscroll > w - CUR_MAX) hscroll = w > CUR_MAX ? w - CUR_MAX : 0;
        m2_clip(23, BOTTOM);
    }
    else hscroll = 0;
    m2_clip_x(0, TEXT_END);
    m2_draw(line, -hscroll, y + up, (sel < 0 && !no_cursor) ? &cur : NULL);
    m2_clip_x(0, OS_W - 1);
    if(hscroll > 0) marker(3, y + up, mark_left_fill, false);
    if(w - hscroll > TEXT_END + 1) marker(361, y + up, mark_right_fill, false);
    m2_clip(0, OS_H - 1);

    scrollbar();
    dimage(OS_X, OS_Y + 193, &img_calc_tabs);
}

//--- Error popup -----------------------------------------------------------------

extern bool plus_mode;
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
    if(plus_mode && ev_reason)              /* + mode: say why */
        os_text(OS_X + 46, OS_Y + 128, OSF_MENU, OS_BLACK, ev_reason);
    dupdate();
    key_wait_release();
    key_wait();
}


//--- Menus: SETTINGS, VARIABLE, CATALOG (contents read off the real OS) -----------

static int complex_mode;     /* 0 Real, 1 a+bi, 2 r∠θ (shown only, for now) */
static bool format_menu;     /* Settings > FORMAT Key: Toggle (false) or Menu */
bool plus_mode;             /* CG100+ mode: the + features (Settings, last item) */

/* Turning + mode on: a rainbow rim with sparkles runs round the screen for
   about a second */
static void sparkle_rim(void)
{
    uint32_t seed = 12345;
    for(int f = 0; f < 36; f++) {
        draw_screen();
        for(int t = 0; t < 2 * (OS_W + OS_H); t++) {
            int x, y;
            if(t < OS_W) { x = t; y = 0; }
            else if(t < OS_W + OS_H) { x = OS_W - 1; y = t - OS_W; }
            else if(t < 2 * OS_W + OS_H) { x = 2 * OS_W + OS_H - 1 - t; y = OS_H - 1; }
            else { x = 0; y = 2 * (OS_W + OS_H) - 1 - t; }
            /* hue runs along the rim and moves with time */
            int h = ((t * 3 + f * 40) % 1536 + 1536) % 1536, seg = h / 256, k = h % 256;
            int r = 0, g = 0, b = 0;
            switch(seg) {
            case 0: r = 255; g = k; break;      case 1: r = 255 - k; g = 255; break;
            case 2: g = 255; b = k; break;      case 3: g = 255 - k; b = 255; break;
            case 4: r = k; b = 255; break;      default: r = 255; b = 255 - k; break;
            }
            uint16_t col = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
            int fade = f < 28 ? 4 : 4 - (f - 28) / 2;
            for(int d = 0; d < fade; d++) {
                int xx = x + (x == 0 ? d : x == OS_W - 1 ? -d : 0);
                int yy = y + (y == 0 ? d : y == OS_H - 1 ? -d : 0);
                gint_vram[DWIDTH * (OS_Y + yy) + OS_X + xx] = col;
            }
        }
        for(int s = 0; s < 14; s++) {               /* sparkles near the rim */
            seed = seed * 1103515245 + 12345;
            int edge = (seed >> 16) % 4, pos = (seed >> 3) % (edge & 1 ? OS_H : OS_W);
            int x = edge == 0 || edge == 2 ? pos : (edge == 1 ? OS_W - 7 : 6);
            int y = edge == 1 || edge == 3 ? pos : (edge == 0 ? 6 : OS_H - 7);
            for(int d = -2; d <= 2; d++) {
                if((unsigned)(x + d) < OS_W) gint_vram[DWIDTH * (OS_Y + y) + OS_X + x + d] = 0xffff;
                if((unsigned)(y + d) < OS_H) gint_vram[DWIDTH * (OS_Y + y + d) + OS_X + x] = 0xffff;
            }
        }
        dupdate();
        cg_sleep_ms(28);
    }
}
static int display_mode;     /* 0 Norm1 */

/* Settings survive restarts: saved to CG100P.CFG when the Settings menu
   closes, read once when Calculate first opens */
typedef struct { uint32_t magic; uint8_t angle, plus, format_menu, complex, full; } cfg_t;
#define CFG_MAGIC 0x43473131u      /* "CG11" (Full Screen added) */

static void save_settings(void)
{
    cfg_t c = { CFG_MAGIC, (uint8_t)ev_angle, plus_mode, format_menu, (uint8_t)complex_mode, os_full_screen };
    file_write("CG100P.CFG", &c, sizeof c);
}

void calc_load_settings(void)
{
    cfg_t c;
    if(file_read("CG100P.CFG", &c, sizeof c) != (int)sizeof c || c.magic != CFG_MAGIC) return;
    ev_angle = c.angle <= ANGLE_GRA ? c.angle : ANGLE_RAD;
    plus_mode = c.plus;
    format_menu = c.format_menu;
    complex_mode = c.complex <= 2 ? c.complex : 0;
    os_full_screen = c.full == 1;
}

static void settings_menu_(void);
static void settings_menu(void)
{
    settings_menu_();
    save_settings();
}

static void settings_menu_(void)
{
    static char const *const angles[3] = { "Degree", "Radian", "Gradian" };
    static char const *const angle_val[3] = { "Degree", "Radian", "Gradian" };
    static int const angle_code[3] = { ANGLE_DEG, ANGLE_RAD, ANGLE_GRA };
    static char const *const cplx[3] = { "Real", "a+b\x7f\x50", "r\x7f\x54\xe6\x47" };
    int sel = 0;
    while(1) {
        int ai = ev_angle == ANGLE_DEG ? 0 : ev_angle == ANGLE_GRA ? 2 : 1;
        popitem_t items[11] = {
            { "Angle", angle_val[ai], POP_CHEVRON },
            { "Complex Mode", cplx[complex_mode], POP_CHEVRON },
            { "Display", "Norm1", POP_CHEVRON },
            { "Fraction Result", "\x01", POP_CHEVRON },
            { "Simplify", "Auto", POP_CHEVRON },
            { "\x86\xe6\x4f Result", NULL, POP_TOGGLE_ON },
            { "\xa9" "10\xe5\xb5 Key", "", POP_CHEVRON },
            { "Show Option Numbers", NULL, POP_TOGGLE_ON },
            { "FORMAT Key", format_menu ? "Menu" : "Toggle", POP_CHEVRON },
            { "CG100+ Mode", NULL, plus_mode ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
            { "Full Screen", NULL, os_full_screen ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
        };
        sel = popup_list("Settings", items, 11, sel, draw_behind);
        if(sel < 0) return;
        if(sel == 0) {
            popitem_t o[3];
            for(int i = 0; i < 3; i++) {
                o[i].label = angles[i]; o[i].value = NULL;
                o[i].flags = POP_CHECK_ANY | (i == ai ? POP_CHECK : 0);
            }
            int c = popup_list("Settings > Angle", o, 3, ai, draw_behind);
            if(c >= 0) ev_angle = angle_code[c];
        }
        if(sel == 1) {
            popitem_t o[3];
            for(int i = 0; i < 3; i++) {
                o[i].label = cplx[i]; o[i].value = NULL;
                o[i].flags = POP_CHECK_ANY | (i == complex_mode ? POP_CHECK : 0);
            }
            int c = popup_list("Settings > Complex Mode", o, 3, complex_mode, draw_behind);
            if(c >= 0) complex_mode = c;
        }
        if(sel == 10) { os_full_screen = !os_full_screen; continue; }
        if(sel == 9) {
            plus_mode = !plus_mode;
            if(plus_mode) sparkle_rim();
            continue;
        }
        if(sel == 8) {
            popitem_t o[2] = { { "Toggle", NULL, POP_CHECK_ANY | (format_menu ? 0 : POP_CHECK) },
                               { "Menu", NULL, POP_CHECK_ANY | (format_menu ? POP_CHECK : 0) } };
            int c = popup_list("Settings > FORMAT Key", o, 2, format_menu, draw_behind);
            if(c >= 0) format_menu = (c == 1);
        }
        if(sel == 2) {
            popitem_t o[3] = { { "Fix", NULL, POP_CHEVRON | POP_CHECK_ANY },
                               { "Sci", NULL, POP_CHEVRON | POP_CHECK_ANY },
                               { "Norm", NULL, POP_CHEVRON | POP_CHECK_ANY | POP_CHECK } };
            popup_list("Settings > Display", o, 3, 2, draw_behind);
        }
    }
}

static void variable_menu(void)
{
    static char const *const top[5] = { "Alpha", "Function", "Vector", "Matrix", "List" };
    popitem_t items[5];
    for(int i = 0; i < 5; i++) { items[i].label = top[i]; items[i].value = NULL; items[i].flags = POP_CHEVRON; }
    int c = popup_list("Variable", items, 5, 0, draw_behind);
    if(c != 0) return;
    static char labels[26][2];
    static char values[26][24];
    popitem_t v[26];
    for(int i = 0; i < 26; i++) {
        labels[i][0] = 'A' + i; labels[i][1] = 0;
        double d = ev_vars[i].d;
        if(d == (long long)d && d > -1e9 && d < 1e9) snprintf(values[i], 24, "%lld", (long long)d);
        else snprintf(values[i], 24, "%.6g", d);
        v[i].label = labels[i]; v[i].value = values[i]; v[i].flags = POP_CHEVRON;
    }
    c = popup_list("Variable", v, 26, 0, draw_behind);
    if(c >= 0) { char t[2] = { (char)('A' + c), 0 }; m2_insert_string(&cur, t); }
}

/* Catalog: categories and the functions they insert (Casio-coded text,
   or a template). Entries without an action are listed but do nothing yet. */
typedef struct { char const *label; char const *insert; int tmpl; } cat_item_t;
typedef struct { char const *name; cat_item_t const *items; int n; } cat_t;

static cat_item_t const cat_func[] = {
    { "1st Derivative (d/d\x90)", NULL, IT_DERIV }, { "2nd Derivative (d\xe5\xc2/d\x90\xe5\xc2)", NULL, 0 },
    { "Integration (\xe6\xbb)", NULL, IT_INTEG }, { "Summation (\xe5\x51)", NULL, IT_SUM },
    { "Solve Equation (SolveN)", NULL, 0 }, { "Remainder of Integer\xb9Integer", NULL, 0 },
    { "Integer Part of Int\xb9Int", NULL, 0 }, { "Simplification", NULL, 0 },
    { "Function Minimum", NULL, 0 }, { "Function Maximum", NULL, 0 },
};
static cat_item_t const cat_prob[] = {
    { "Factorial (!)", "!", 0 }, { "Permutation (P)", NULL, 0 }, { "Combination (C)", NULL, 0 },
    { "Random Number (0 to 1)", NULL, 0 }, { "Random Integer (n to m)", NULL, 0 },
    { "Random Number (Normal)", NULL, 0 }, { "Random Number (Binomial)", NULL, 0 },
    { "Random Num (0 to 1) to List", NULL, 0 }, { "Random Sample from List", NULL, 0 },
};
static cat_item_t const cat_num[] = {
    { "Absolute Value", NULL, IT_ABS }, { "GCD", "GCD(", 0 }, { "LCM", "LCM(", 0 },
    { "Integer Part", "Int(", 0 }, { "Fraction Part", "Frac(", 0 }, { "Round Off", "Rnd(", 0 },
    { "Largest Integer", "Intg(", 0 }, { "Round Internal", NULL, 0 }, { "Division Remainder", NULL, 0 },
    { "Remainder Exponentiation", NULL, 0 },
};
static cat_item_t const cat_hyp[] = {
    { "sinh", "sinh(", 0 }, { "cosh", "cosh(", 0 }, { "tanh", "tanh(", 0 },
    { "sinh\xe5\xca", "asinh(", 0 }, { "cosh\xe5\xca", "acosh(", 0 }, { "tanh\xe5\xca", "atanh(", 0 },
};
static cat_item_t const cat_empty[] = { { "", NULL, 0 } };
static cat_t const catalog[] = {
    { "History (Pin \xe6\xea)", cat_empty, 0 }, { "Function Analysis", cat_func, 10 },
    { "Probability", cat_prob, 9 }, { "Numeric Calc", cat_num, 10 }, { "Vector", cat_empty, 0 },
    { "Matrix", cat_empty, 0 }, { "Complex Number", cat_empty, 0 }, { "Hyperbolic Calc", cat_hyp, 6 },
    { "Variable Data", cat_empty, 0 }, { "Unit Conversions", cat_empty, 0 },
    { "Angle/Coord/Sexa", cat_empty, 0 }, { "Distribution", cat_empty, 0 },
    { "Statistics", cat_empty, 0 }, { "Engineer Symbol", cat_empty, 0 }, { "All", cat_empty, 0 },
};

static void catalog_menu(void)
{
    int n = sizeof catalog / sizeof *catalog, sel = 0;
    popitem_t items[16];
    for(int i = 0; i < n; i++) { items[i].label = catalog[i].name; items[i].value = NULL; items[i].flags = POP_CHEVRON; }
    while(1) {
        sel = popup_list("Catalog", items, n, sel, draw_behind);
        if(sel < 0) return;
        cat_t const *c = &catalog[sel];
        if(!c->n) continue;
        popitem_t sub[16];
        for(int i = 0; i < c->n; i++) { sub[i].label = c->items[i].label; sub[i].value = NULL; sub[i].flags = 0; }
        int k = popup_list("Catalog", sub, c->n, 0, draw_behind);
        if(k < 0) continue;
        if(c->items[k].tmpl) m2_insert_template(&cur, c->items[k].tmpl);
        else if(c->items[k].insert) m2_insert_string(&cur, c->items[k].insert);
        return;
    }
}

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
    if(no_auto_ans || nhist == 0 || !m2_empty(line) || cur.e != line) return;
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

static void execute(void)
{
    char ascii[256];
    bool long_exp = exp10_too_long(line);
    int n0 = line->n;
    bracket_exp10(line);
    if(line->n != n0) { cur.e = line; cur.pos = line->n; }
    m2_to_ascii(line, ascii, sizeof ascii);
    expr_t *res = m2_new(NULL, 0, false);
    int e = long_exp ? EV_SYNTAX : ev_line(ascii, res);
    if(plus_mode && (e == EV_OK || e == EV_MATH)) {
        /* + mode: whole-number answers exactly, with no size limit */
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
    hist[nhist].val = ev_ans;
    {
        /* is the result shown as a decimal? (it has no fraction, root or π) */
        bool dec = true;
        for(int k = 0; k < res->n; k++)
            if(res->it[k].kind != IT_CHAR || res->it[k].code == 0xE64F) dec = false;
        hist[nhist].decimal = dec;
        hist[nhist].mixed = false;
    }
    nhist++;
    line = m2_new(NULL, 0, false);
    cur.e = line;
    cur.pos = 0;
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
            int *s = &list_sel[tab], *t = &list_top[tab];
            if(k == K_UP && *s > 0) (*s)--;
            if(k == K_DOWN && *s < LIST_ITEMS - 1) (*s)++;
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
        if((k == K_SETTINGS || k == K_VARIABLE || k == K_CATALOG) && mod != MOD_SHIFT) {
            mod = (mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
            sel = -1;
            if(k == K_SETTINGS) settings_menu();
            if(k == K_VARIABLE) variable_menu();
            if(k == K_CATALOG) catalog_menu();
            continue;
        }
        if(k == K_TOOLS && mod == MOD_SHIFT) { mod = MOD_NONE; continue; }
        if(k == K_TOOLS) {
            mod = (mod == MOD_ALOCK || mod == MOD_ALOCK_SHIFT) ? MOD_ALOCK : MOD_NONE;
            static char const *const items[] = {
                "m" CH_MUL "n", "Delete Line", "Delete All", "Prime Factorization" };
            int c = popup_menu("Tools", items, 4, draw_behind);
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
                if(popup_ask("Delete All?", yn, 2, draw_behind) == 0) {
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

        if(k == K_FORMAT && nhist > 0 && (sel < 0 ? m2_empty(line) : true)) {
            /* FORMAT (Toggle): standard form <-> decimal, on the selected or last result */
            entry_t *h = &hist[sel >= 0 ? sel / 2 : nhist - 1];
            if(format_menu) {
                static popitem_t const fm[5] = { { "\x02" "0", NULL, 0 }, { "\x02" "1", NULL, 0 },
                    { "Sexagesimal", NULL, 0 }, { "ENG Notation", NULL, 0 }, { "Reverse ENG Notation", NULL, 0 } };
                int f = popup_list("Format", fm, 5, 0, draw_behind);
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
