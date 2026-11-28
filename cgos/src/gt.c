/* CG100+: the Graph&Table app, first version (Function and Graph tabs).

   Measured on OS 02.20 (scrape: Graph&Table/wf1/...):
   Function tab: status bar as the list tabs, a header image (rows 23-47),
   rows 24 px apart from L = 54: a colour box (x 4-33), "y" (E6F1) at x 40,
   the number at 58, "=" (or ":" when empty) at 76, the expression at 94;
   the list shows the defined functions and one empty row; the selected row
   is a black bar (x 0-378) with a "•••" button; the Draw Graph / Display
   Table buttons follow the last row.
   Graph tab: the plot covers x 3-381 and rows 27-213 for the window
   (under the tab bar too); 3 px curves in pure blue, red, green; axes black
   with 3 px ticks at each scale step. Standard window: -10..10 both ways. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "eval.h"

#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

extern bopti_image_t img_status_list, img_gt_header, img_gt_tabs_func, img_gt_tabs_graph,
    img_gt_buttons, img_gt_style_blue, img_gt_style_red, img_gt_style_green;
bool keypad_type(cursor_t *c, int k);
void popup_dim(void);

#define NFUNC 20
typedef struct { expr_t *e; bool on; } func_t;
static func_t fn[NFUNC];
static int nfn;                 /* rows in use (defined functions) */
static int fsel, ftop;
static int tab;                 /* 0 Function, 1 Graph */

static double xmin = -6.3, xmax = 6.3, xscl = 1, ymin = -3.1, ymax = 3.1, yscl = 1;

static uint16_t const colours[3] = { 0x001f, 0xf800, 0x07e0 };
static bopti_image_t const *const styles[3] = { &img_gt_style_blue, &img_gt_style_red, &img_gt_style_green };

static uint32_t const more_icon[24] = {0,0,0,0x000f8000,0x003fe000,0x00fff800,0x00fff800,0x01fffc00,
    0x01fffc00,0x03fffe00,0x0318c600,0x0318c600,0x0318c600,0x03fffe00,0x01fffc00,0x01fffc00,
    0x00fff800,0x00fff800,0x003fe000,0x000f8000,0,0,0,0};

//--- Function tab ---------------------------------------------------------------

static void row_label(int i, int L, uint16_t col, bool filled)
{
    char t[8];
    snprintf(t, sizeof t, "\xE6\xF1%d", i + 1);
    os_text(OS_X + 40, OS_Y + L, OSF_MATH, col, t);
    os_text(OS_X + (i + 1 >= 10 ? 94 : 76), OS_Y + L, OSF_MATH, col, filled ? "=" : ":");
}

static void draw_functions(cursor_t const *edit, int editing)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    dimage(OS_X, OS_Y, &img_status_list);
    dimage(OS_X, OS_Y + 23, &img_gt_header);
    int rows = nfn + 1 < NFUNC ? nfn + 1 : NFUNC;
    /* rows stack like Calculate's lines: a row starts 3 px below the last,
       its text line sits as far down as its contents reach up */
    int top = 48, w, up, down;
    if(editing >= 0) {
        /* the rows above stay; the edited row's label takes its colour; then
           the buttons (measured: y2 typed under y1) */
        for(int i = ftop; i < editing; i++) {
            m2_measure(fn[i].e, &w, &up, &down);
            int L = top + up;
            dimage(OS_X + 4, OS_Y + L + 1, styles[i % 3]);
            row_label(i, L, OS_BLACK, true);
            m2_draw(fn[i].e, 94, L, NULL);
            top = L + down + 3;
        }
        m2_measure(fn[editing].e, &w, &up, &down);
        int L = top + up;
        row_label(editing, L, colours[editing % 3], true);
        m2_draw(fn[editing].e, 94, L, edit);
        dimage(OS_X + 240, OS_Y + L + down + 3, &img_gt_buttons);
    }
    else {
        for(int k = 0; ftop + k < rows && top < 193; k++) {
            int i = ftop + k;
            bool s = (i == fsel), filled = i < nfn && !m2_empty(fn[i].e);
            up = 0; down = 21;
            if(filled) m2_measure(fn[i].e, &w, &up, &down);
            int L = top + up;
            if(s) drect(OS_X, OS_Y + top, OS_X + 378, OS_Y + L + down + 2, OS_BLACK);
            if(filled) dimage(OS_X + 4, OS_Y + L + 1, styles[i % 3]);
            row_label(i, L, s ? OS_WHITE : OS_BLACK, filled);
            if(filled) {
                if(s) m2_draw_color(fn[i].e, 94, L, OS_WHITE);
                else m2_draw(fn[i].e, 94, L, NULL);
            }
            if(s)
                for(int r = 0; r < 24; r++)
                    for(int b = 0; b < 25; b++)
                        if((more_icon[r] >> (31 - b)) & 1)
                            gint_vram[DWIDTH * (OS_Y + L + r) + OS_X + 354 + b] = OS_WHITE;
            top = L + down + 3;
        }
        if(top < 193) dimage(OS_X + 240, OS_Y + top, &img_gt_buttons);
    }
    dimage(OS_X, OS_Y + 193, &img_gt_tabs_func);
}

static void edit_row(int i, int first)
{
    if(i >= nfn) {
        if(nfn >= NFUNC) return;
        fn[nfn].e = m2_new(NULL, 0, false);
        fn[nfn].on = true;
        i = nfn++;
    }
    cursor_t c = { fn[i].e, fn[i].e->n };
    if(first >= 0) {
        /* typing on a row starts it afresh with that key */
        m2_clear(fn[i].e);
        c.pos = 0;
        keypad_type(&c, first);
    }
    while(1) {
        draw_functions(&c, i);
        dupdate();
        int k = key_wait();
        if(k == K_EXE || k == K_OK) break;
        if(k == K_AC) { m2_clear(fn[i].e); c.e = fn[i].e; c.pos = 0; continue; }
        if(k == K_BACK || k == K_HOME) break;
        keypad_type(&c, k);
    }
    if(m2_empty(fn[i].e) && i == nfn - 1) { m2_free(fn[i].e); nfn--; }
    else if(fsel < NFUNC - 1) fsel = i + 1;
}

//--- Graph tab ------------------------------------------------------------------

#define GX0 3
#define GX1 381
#define GY0 27
#define GY1 213

static int sx(double x) { return GX0 + (int)lround((x - xmin) / (xmax - xmin) * (GX1 - GX0)); }
static int sy(double y) { return GY1 - (int)lround((y - ymin) / (ymax - ymin) * (GY1 - GY0)); }

static void plot(int x, int y, uint16_t c)
{
    if(x >= 0 && x < OS_W && y >= 23 && y < OS_H)
        gint_vram[DWIDTH * (OS_Y + y) + OS_X + x] = c;
}

static void dot3(int x, int y, uint16_t c)
{
    for(int dx = -1; dx <= 1; dx++) for(int dy = -1; dy <= 1; dy++) plot(x + dx, y + dy, c);
}

static void seg3(int x0, int y0, int x1, int y1, uint16_t c)
{
    int dx = abs(x1 - x0), dy = -abs(y1 - y0), sxs = x0 < x1 ? 1 : -1, sys = y0 < y1 ? 1 : -1, e = dx + dy;
    while(1) {
        dot3(x0, y0, c);
        if(x0 == x1 && y0 == y1) break;
        int e2 = 2 * e;
        if(e2 >= dy) { e += dy; x0 += sxs; }
        if(e2 <= dx) { e += dx; y0 += sys; }
    }
}

static double fval(int i, double x, bool *ok)
{
    char ascii[256];
    m2_to_ascii(fn[i].e, ascii, sizeof ascii);
    ev_vars[26].d = x; ev_vars[26].exact = false; ev_vars[26].n = 0; ev_vars[26].im = 0;
    double v;
    *ok = ev_value(ascii, &v);
    return v;
}

static void draw_graph(void)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    dimage(OS_X, OS_Y, &img_status_list);
    /* axes and ticks */
    int ax = sy(0), ay = sx(0);
    if(ax >= GY0 && ax <= GY1) for(int x = GX0; x <= GX1; x++) plot(x, ax, OS_BLACK);
    if(ay >= GX0 && ay <= GX1) for(int y = GY0; y <= GY1; y++) plot(ay, y, OS_BLACK);
    if(xscl > 0 && ax >= GY0 && ax <= GY1)
        for(double t = ceil(xmin / xscl) * xscl; t <= xmax + 1e-9; t += xscl) {
            int px = sx(t);
            for(int d = 1; d <= 3; d++) plot(px, ax - d, OS_BLACK);
        }
    if(yscl > 0 && ay >= GX0 && ay <= GX1)
        for(double t = ceil(ymin / yscl) * yscl; t <= ymax + 1e-9; t += yscl) {
            int py = sy(t);
            for(int d = 1; d <= 2; d++) plot(ay + d, py, OS_BLACK);
        }
    /* curves */
    for(int i = 0; i < nfn; i++) {
        if(!fn[i].on || m2_empty(fn[i].e)) continue;
        int px = -1, py = 0;
        for(int x = GX0; x <= GX1; x++) {
            bool ok;
            double v = fval(i, xmin + (x - GX0) * (xmax - xmin) / (GX1 - GX0), &ok);
            if(!ok || isnan(v) || fabs(v) > 1e6) { px = -1; continue; }
            int y = sy(v);
            if(y < -400) y = -400;
            if(y > 600) y = 600;
            if(px >= 0) seg3(px, py, x, y, colours[i % 3]);
            px = x; py = y;
        }
    }
    dimage(OS_X, OS_Y + 193, &img_gt_tabs_graph);
}

static void behind_graph(void) { draw_graph(); }
static void behind_func(void) { draw_functions(NULL, -1); }

static void view_window(void)
{
    static char v[6][16];
    int sel = 0;
    while(1) {
        snprintf(v[0], 16, "%g", xmin); snprintf(v[1], 16, "%g", xmax); snprintf(v[2], 16, "%g", xscl);
        snprintf(v[3], 16, "%g", ymin); snprintf(v[4], 16, "%g", ymax); snprintf(v[5], 16, "%g", yscl);
        popitem_t it[8] = {
            { "", "Draw", 0 }, { "Pre-set Windows", NULL, POP_CHEVRON },
            { "\x90 Minimum", v[0], 0 }, { "\x90 Maximum", v[1], 0 }, { "\x90 Scale", v[2], 0 },
            { "y Minimum", v[3], 0 }, { "y Maximum", v[4], 0 }, { "y Scale", v[5], 0 },
        };
        sel = popup_list("View Window", it, 8, sel, behind_func);
        if(sel <= 0) return;
        if(sel == 1) {
            static popitem_t const pre[4] = { { "Initialize", NULL, 0 }, { "Trigonometric", NULL, 0 },
                                             { "Standard", NULL, 0 }, { "Square", NULL, 0 } };
            int p = popup_list("Pre-set Windows", pre, 4, 0, behind_func);
            if(p == 0) { xmin = -6.3; xmax = 6.3; xscl = 1; ymin = -3.1; ymax = 3.1; yscl = 1; }
            if(p == 1) { xmin = -3 * M_PI; xmax = 3 * M_PI; xscl = M_PI / 2; ymin = -1.6; ymax = 1.6; yscl = 0.5; }
            if(p == 2) { xmin = -10; xmax = 10; xscl = 1; ymin = -10; ymax = 10; yscl = 1; }
            if(p == 3) {
                double c = (ymin + ymax) / 2, h = (xmax - xmin) * (GY1 - GY0) / (GX1 - GX0) / 2;
                ymin = c - h; ymax = c + h;
            }
            sel = 0;
        }
    }
}

os_next_t gt_run(void)
{
    key_wait_release();
    while(1) {
        if(tab == 0) draw_functions(NULL, -1);
        else draw_graph();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return GO_HOME;
        if(k == K_NEXTTAB || k == K_PREVTAB) {
            tab = !tab;
            if(tab == 1) view_window();
            continue;
        }
        if(tab == 0 && k == K_TOOLS) {
            static popitem_t const tl[3] = { { "Built-In Function", NULL, POP_CHEVRON },
                { "Linear Equation (templates)", NULL, 0 }, { "Delete", NULL, POP_CHEVRON } };
            int t = popup_list("Tools", tl, 3, 0, behind_func);
            if(t == 2) {
                static popitem_t const dl[2] = { { "Delete Formula", NULL, 0 }, { "Delete All", NULL, 0 } };
                int d = popup_list("Tools", dl, 2, 0, behind_func);
                static char const *const yn[2] = { "OK", "Cancel" };
                if(d == 0 && fsel < nfn) {
                    m2_free(fn[fsel].e);
                    memmove(fn + fsel, fn + fsel + 1, sizeof *fn * (nfn - fsel - 1));
                    nfn--;
                }
                if(d == 1 && popup_ask("Delete All?", yn, 2, behind_func) == 0) {
                    while(nfn) m2_free(fn[--nfn].e);
                    fsel = ftop = 0;
                }
            }
            continue;
        }
        if(tab == 0) {
            int rows = nfn + 1 < NFUNC ? nfn + 1 : NFUNC;
            if(k == K_UP && fsel > 0) fsel--;
            if(k == K_DOWN && fsel < rows - 1) fsel++;
            if(fsel < ftop) ftop = fsel;
            if(fsel >= ftop + 4) ftop = fsel - 3;
            if(k == K_OK || k == K_EXE || k == K_RIGHT) edit_row(fsel, -1);
            else if(k != K_UP && k != K_DOWN && k != K_TOOLS && k != K_BACK && k != K_LEFT
                    && k != K_SETTINGS && k != K_VARIABLE && k != K_CATALOG && k != K_FORMAT)
                edit_row(fsel, k);
        }
        else {
            if(k == K_TOOLS) {
                static popitem_t const tools[5] = { { "View Window", NULL, 0 },
                    { "Graph Solve", NULL, POP_CHEVRON }, { "Trace", NULL, 0 }, { "Modify", NULL, 0 },
                    { "Zoom", NULL, POP_CHEVRON } };
                int t = popup_list("Tools", tools, 5, 0, behind_graph);
                if(t == 0) view_window();
            }
            if(k == K_BACK) tab = 0;
        }
    }
}
