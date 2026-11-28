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

extern bopti_image_t img_gt_status_trace, img_gt_status_select, img_gt_tabs_table;
extern bopti_image_t img_gt_buttons_draw, img_gt_buttons_table, img_gt_header_sel;
extern bopti_image_t img_status_list, img_gt_header, img_gt_tabs_func, img_gt_tabs_graph,
    img_gt_buttons, img_gt_style_blue, img_gt_style_red, img_gt_style_green;
bool keypad_type(cursor_t *c, int k);
void popup_dim(void);

#define NFUNC 20
typedef struct { expr_t *e; bool on; } func_t;
static func_t fn[NFUNC];
static int nfn;                 /* rows in use (defined functions) */
static int fsel, ftop;
static int tab;                 /* 0 Function, 1 Graph, 2 Table */
static double tstart = 1, tend = 5, tstep = 1;
static int trow, tcol, ttop;

static bool no_tabs;           /* trace/G-Solve: no tab bar, the graph goes to the bottom */
static int hilite = -1;        /* G-Solve graph selection: this one is drawn yellow */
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

/* Focus on the Function tab: -1 = the header (Viewing Setup), 0..rows-1 =
   the rows, rows = Draw Graph, rows + 1 = Display Table (DOWN goes round:
   measured order rows -> Draw Graph -> Display Table -> header -> y1). */
static bool editing_new;       /* typing a new row: no empty row after it yet */
static int frows(void) { return editing_new ? nfn : (nfn + 1 < NFUNC ? nfn + 1 : NFUNC); }

static void draw_functions(cursor_t const *edit, int editing)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    int rows = frows();
    /* lay out: rows stack like Calculate's lines from top 48, then the buttons */
    int tops[NFUNC + 1], Ls[NFUNC], downs[NFUNC];
    int top = 48, w, up, down;
    for(int i = 0; i < rows; i++) {
        bool filled = i < nfn && (!m2_empty(fn[i].e) || i == editing);
        up = 0; down = 21;
        if(filled) m2_measure(fn[i].e, &w, &up, &down);
        tops[i] = top; Ls[i] = top + up; downs[i] = down;
        top = Ls[i] + down + 3;
        if(i == editing && i == nfn - 1 && m2_empty(fn[i].e)) { }
    }
    tops[rows] = top;                       /* the buttons block (47 rows) */
    /* scroll so the focused item is visible (rows 48..192) */
    int fy0 = 48, fy1 = 71;
    if(editing >= 0) { fy0 = tops[editing]; fy1 = Ls[editing] + downs[editing] + 2; }
    else if(fsel >= 0 && fsel < rows) { fy0 = tops[fsel]; fy1 = Ls[fsel] + downs[fsel] + 2; }
    else if(fsel == rows) { fy0 = tops[rows]; fy1 = tops[rows] + 23; }
    else if(fsel == rows + 1) { fy0 = tops[rows] + 24; fy1 = tops[rows] + 48; }   /* measured: block bottom at 190 */
    static int scroll;
    if(fsel == -1 && editing < 0) scroll = 0;
    if(fy1 - scroll > 192) scroll = fy1 - 192;
    if(fy0 - scroll < 48) scroll = fy0 - 48;
    if(scroll < 0) scroll = 0;

    m2_clip(48, 192);
    for(int i = 0; i < rows; i++) {
        int L = Ls[i] - scroll, t0 = tops[i] - scroll;
        if(L > 192 || L + downs[i] < 48) continue;
        bool s = (editing < 0 && i == fsel), filled = i < nfn && (!m2_empty(fn[i].e) || i == editing);
        if(s) {
            int y0 = t0 < 48 ? 48 : t0, y1 = L + downs[i] + 2 > 192 ? 192 : L + downs[i] + 2;
            drect(OS_X, OS_Y + y0, OS_X + 378, OS_Y + y1, OS_BLACK);
        }
        if(i == editing) {
            row_label(i, L, colours[i % 3], true);
            m2_draw(fn[i].e, 94, L, edit);
            continue;
        }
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
    }
    m2_clip(0, OS_H - 1);
    int by = tops[rows] - scroll;
    if(by < 193) {
        bopti_image_t const *bi = (editing < 0 && fsel == rows) ? &img_gt_buttons_draw
            : (editing < 0 && fsel == rows + 1) ? &img_gt_buttons_table : &img_gt_buttons;
        dimage(OS_X + 240, OS_Y + by, bi);
    }
    dimage(OS_X, OS_Y, &img_status_list);
    dimage(OS_X, OS_Y + 23, (editing < 0 && fsel == -1) ? &img_gt_header_sel : &img_gt_header);
    /* the list is clipped at row 191: row 192 stays white above the tabs */
    drect(OS_X, OS_Y + 192, OS_X + OS_W - 1, OS_Y + 192, OS_WHITE);
    dimage(OS_X, OS_Y + 193, &img_gt_tabs_func);
}

static void edit_row(int i, int first)
{
    if(i >= nfn) {
        if(nfn >= NFUNC) return;
        fn[nfn].e = m2_new(NULL, 0, false);
        fn[nfn].on = true;
        i = nfn++;
        editing_new = true;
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
    editing_new = false;
    if(m2_empty(fn[i].e) && i == nfn - 1) { m2_free(fn[i].e); nfn--; }
    else if(fsel < NFUNC - 1) fsel = i + 1;
}


static double fval(int i, double x, bool *ok);

//--- Table tab --------------------------------------------------------------------

/* Measured (Table, y1..y3): header row y 48 (menu font, centred, the
   function colours), a 1-row underline at y 66 per column; columns x 48-119,
   132-203, 216-287, 300-371; rows every 24 px from y 78, values right-
   aligned to the column's edge, cut to 6 characters; the selected cell is a
   black bar (y-4 .. y+17); a bracket at x 36; the selected row's number in
   the maths font right-aligned to x 381 at y 168. */
static void cell_text(double v, char *out, int size)
{
    char t[32];
    ev_num_text(v, 10, (char)0x87, t, sizeof t);
    int len = (int)strlen(t);
    if(len > 6 && strchr(t, '.') && !strchr(t, 'E')) {
        int dot = (int)(strchr(t, '.') - t);
        if(dot <= 5) { t[6] = 0; len = 6; if(t[5] == '.') t[5] = 0; }
    }
    snprintf(out, size, "%s", t);
}

static void draw_table(void)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    dimage(OS_X, OS_Y, &img_status_list);
    int cols[4], nc = 1;
    cols[0] = -1;
    for(int i = 0; i < nfn && nc < 4; i++)
        if(fn[i].on && !m2_empty(fn[i].e)) cols[nc++] = i;
    for(int c = 0; c < nc; c++) {
        int x0 = 48 + 84 * c, x1 = x0 + 71;
        uint16_t col = c ? colours[cols[c] % 3] : OS_BLACK;
        char h[8];
        if(c) snprintf(h, sizeof h, "\xE6\xF1%d", cols[c] + 1);
        else snprintf(h, sizeof h, "\x90");
        int w = os_text_width(OSF_MENU, h);
        os_text(OS_X + (x0 + x1 + (c ? 1 : 0) - w) / 2, OS_Y + 48, OSF_MENU, col, h);
        drect(OS_X + x0, OS_Y + 66, OS_X + x1, OS_Y + 66, c ? col : 0x001f);
    }
    int rows = tstep > 0 ? (int)floor((tend - tstart) / tstep + 1e-9) + 1 : 0;
    if(rows > 999) rows = 999;
    for(int r = 0; r < 4 && ttop + r < rows; r++) {
        int ri = ttop + r, y = 78 + 24 * r;
        double x = tstart + ri * tstep;
        for(int c = 0; c < nc; c++) {
            int x0 = 48 + 84 * c, x1 = x0 + 71;
            bool s = (ri == trow && c == tcol);
            char t[32];
            uint16_t col = c ? colours[cols[c] % 3] : OS_BLACK;
            if(c) {
                bool ok;
                double v = fval(cols[c], x, &ok);
                if(ok) cell_text(v, t, sizeof t); else snprintf(t, sizeof t, "ERROR");
            }
            else cell_text(x, t, sizeof t);
            if(s) { drect(OS_X + x0, OS_Y + y - 3, OS_X + x1, OS_Y + y + 17, OS_BLACK); col = OS_WHITE; }
            int w = os_text_width(OSF_MENU, t);
            os_text(OS_X + x1 + 1 - w, OS_Y + y, OSF_MENU, col, t);
        }
    }
    int last = 78 + 24 * ((rows < 4 ? rows : 4) - 1) + 17;
    if(rows > 0) {
        drect(OS_X + 36, OS_Y + 78, OS_X + 36, OS_Y + last, 0x001f);
        drect(OS_X + 36, OS_Y + 78, OS_X + 41, OS_Y + 78, 0x001f);
    }
    char n[8];
    snprintf(n, sizeof n, "%d", trow + 1);
    os_text(OS_X + 381 - 18 * (int)strlen(n), OS_Y + 168, OSF_MATH, OS_BLACK, n);
    dimage(OS_X, OS_Y + 193, &img_gt_tabs_table);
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

/* Tools > Sketch: lines drawn over the graphs (green), kept until Clear
   Screen. Tangent/normal lines also mark their point (red dot, label). */
typedef struct { uint8_t kind; double x, y, m; } sketch_t;   /* 0 line through (x,y), slope m; 1 x = x; 2 y = y */
static sketch_t sk[24];
static int nsk;
#define SKETCH_COL 0x07e0

static void line_through(double x0, double y0, double m, uint16_t c)
{
    int px = -1, py = 0;
    for(int x = GX0; x <= GX1; x++) {
        double v = y0 + m * (xmin + (x - GX0) * (xmax - xmin) / (GX1 - GX0) - x0);
        int y = sy(v);
        if(y < -400) y = -400;
        if(y > 600) y = 600;
        if(px >= 0) seg3(px, py, x, y, c);
        px = x; py = y;
    }
}

static void point_label(double x, double y)
{
    char t[40], a[16], b[16];
    ev_num_text(x, 4, (char)0x87, a, sizeof a);
    ev_num_text(y, 4, (char)0x87, b, sizeof b);
    snprintf(t, sizeof t, "(%s,%s)", a, b);
    os_text(OS_X + sx(x) + 8, OS_Y + sy(y) - 16, OSF_SMALL, OS_BLACK, t);
}

static void draw_sketches(void)
{
    for(int i = 0; i < nsk; i++) {
        sketch_t const *s = &sk[i];
        if(s->kind == 1) seg3(sx(s->x), GY0, sx(s->x), GY1, SKETCH_COL);
        else if(s->kind == 2) seg3(GX0, sy(s->y), GX1, sy(s->y), SKETCH_COL);
        else line_through(s->x, s->y, s->m, SKETCH_COL);
    }
    for(int i = 0; i < nsk; i++)
        if(sk[i].kind == 0) {
            int cx = sx(sk[i].x), cy = sy(sk[i].y);
            for(int dy = -2; dy <= 2; dy++)
                for(int dx = -2; dx <= 2; dx++)
                    if(dx * dx + dy * dy <= 5) plot(cx + dx, cy + dy, 0xf800);
            point_label(sk[i].x, sk[i].y);
        }
}

#ifndef LABEL_NEG
#define LABEL_NEG ((char)0x87)
#endif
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
            for(int d = 1; d <= 3; d++) plot(ay + d, py, OS_BLACK);
        }
    /* labels (measured, Standard window): the outermost ticks inside the
       window are numbered in the small font, x below the axis centred on
       the tick, y left of the axis centred on it; "x" and "y" letters at
       the axes' ends */
    static uint16_t const xl[9] = {0x6380,0xf780,0xb600,0x1e00,0x1c00,0x3c00,0x3680,0xf780,0xe300};
    static uint16_t const yl[12] = {0x38c0,0x3cc0,0x0cc0,0x1dc0,0x1980,0x1f80,0x0f80,0x0300,0x0300,
                                    0x6700,0x7e00,0x3c00};
    char t[16];
    if(xscl > 0 && ax >= GY0 && ax <= GY1) {
        double lo = ceil(xmin / xscl + 1e-9) * xscl, hi = floor(xmax / xscl - 1e-9) * xscl;
        double v[2] = { lo, hi };
        for(int s = 0; s < 2; s++) {
            if(fabs(v[s]) < 1e-12) continue;
            ev_num_text(v[s], 10, LABEL_NEG, t, sizeof t);
            int w = os_text_width(OSF_SMALL, t);
            os_text(OS_X + sx(v[s]) - w / 2, OS_Y + ax + 3, OSF_SMALL, OS_BLACK, t);
        }
        for(int r = 0; r < 9; r++)
            for(int b = 0; b < 16; b++)
                if((xl[r] >> (15 - b)) & 1) plot(GX1 - 8 + b, ax - 13 + r, OS_BLACK);
    }
    if(yscl > 0 && ay >= GX0 && ay <= GX1) {
        double hi = floor(ymax / yscl - 1e-9) * yscl, lo = ceil(ymin / yscl + 1e-9) * yscl;
        double v[2] = { hi, lo };
        for(int s = 0; s < 2; s++) {
            if(fabs(v[s]) < 1e-12) continue;
            ev_num_text(v[s], 10, LABEL_NEG, t, sizeof t);
            int w = os_text_width(OSF_SMALL, t);
            int py = sy(v[s]) - 4;
            if(py >= 23 && py < (no_tabs ? OS_H : 193)) os_text(OS_X + ay - 1 - w, OS_Y + py, OSF_SMALL, OS_BLACK, t);
        }
        for(int r = 0; r < 12; r++)
            for(int b = 0; b < 16; b++)
                if((yl[r] >> (15 - b)) & 1) plot(ay + 4 + b, GY0 + r, OS_BLACK);
    }
    /* the origin: a bold O below left of it (measured, Standard window) */
    if(ax >= GY0 && ax <= GY1 && ay >= GX0 && ay <= GX1) {
        os_text(OS_X + ay - 13, OS_Y + ax + 6, OSF_SERIF, OS_BLACK, "O");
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
            if(px >= 0) seg3(px, py, x, y, i == hilite ? 0xffe0 : colours[i % 3]);
            px = x; py = y;
        }
    }
    draw_sketches();
    if(!no_tabs) dimage(OS_X, OS_Y + 193, &img_gt_tabs_graph);
}

static void behind_graph(void) { draw_graph(); }

/* Trace (measured, Standard window): the graph without the tab bar, the
   status bar "[OK]: Show coordinates", the function in its colour (menu
   font, one line) at (0, 24), a 19 x 19 magenta pointer on the point, the
   coordinates (4 digits, small font) at pointer + (9, 2), X= at (0, 198)
   and Y= at (192, 198) in the menu font. LEFT/RIGHT move 3 pixels; UP/DOWN
   change graph; BACK leaves. */
static uint32_t const pointer[19] = {0x0fe000,0x0fe000,0x0c6000,0x0c6000,0x0c6000,0x0c6000,
    0xfc7e00,0xfd7e00,0xc38600,0xc7c600,0xc38600,0xfd7e00,0xfc7e00,0x0c6000,0x0c6000,0x0c6000,
    0x0c6000,0x0fe000,0x0fe000};

static void draw_pointer(int cx, int cy)
{
    for(int r = 0; r < 19; r++)
        for(int b = 0; b < 19; b++)
            if((pointer[r] >> (23 - b)) & 1) plot(cx - 9 + b, cy - 9 + r, 0xf81f);
}

static void fn_label(int i)
{
    char lin[96], t[110];
    m2_to_linear(fn[i].e, lin, sizeof lin);
    snprintf(t, sizeof t, "\xE6\xF1%d=%s", i + 1, lin);
    os_text(OS_X, OS_Y + 24, OSF_MENU, colours[i % 3], t);
}

static void trace(void)
{
    int fi = 0;
    while(fi < nfn && (!fn[fi].on || m2_empty(fn[fi].e))) fi++;
    if(fi >= nfn) return;
    int col = (GX0 + GX1) / 2;
    bool coords = true;
    key_wait_release();
    while(1) {
        double x = xmin + (col - GX0) * (xmax - xmin) / (GX1 - GX0);
        if(fabs(x) < 1e-12 * (xmax - xmin)) x = 0;
        bool ok;
        double y = fval(fi, x, &ok);
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        dimage(OS_X, OS_Y, &img_gt_status_trace);
        fn_label(fi);
        char xs[24], ys[24], t[64];
        ev_num_text(x, 10, (char)0x87, xs, sizeof xs);
        if(ok) ev_num_text(y, 10, (char)0x87, ys, sizeof ys); else snprintf(ys, sizeof ys, "");
        if(ok) {
            int cy = sy(y);
            draw_pointer(col, cy);
            if(coords) {
                char a[16], b[16];
                ev_num_text(x, 4, (char)0x87, a, sizeof a);
                ev_num_text(y, 4, (char)0x87, b, sizeof b);
                snprintf(t, sizeof t, "(%s,%s)", a, b);
                os_text(OS_X + col + 9, OS_Y + cy + 2, OSF_SMALL, OS_BLACK, t);
            }
        }
        snprintf(t, sizeof t, "X=%s", xs);
        os_text(OS_X, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        snprintf(t, sizeof t, "Y=%s", ys);
        os_text(OS_X + 192, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_EXE) break;
        if(k == K_HOME) break;
        if(k == K_RIGHT) col += 3;
        if(k == K_LEFT) col -= 3;
        if(k == K_OK) coords = !coords;
        if(k == K_DOWN || k == K_UP) {
            int d = k == K_DOWN ? 1 : nfn - 1;
            for(int s = 0; s < nfn; s++) {
                fi = (fi + d) % nfn;
                if(fn[fi].on && !m2_empty(fn[fi].e)) break;
            }
        }
    }
}
static void behind_func(void) { draw_functions(NULL, -1); }

static double tmin = 0, tmax = 2 * M_PI, tpitch = M_PI / 60;
static double zoom_hist[8][6];
static int nzoom_hist;
static double orig[6] = { -6.3, 6.3, 1, -3.1, 3.1, 1 };

static void push_window(void)
{
    if(nzoom_hist == 8) { memmove(zoom_hist, zoom_hist + 1, sizeof zoom_hist[0] * 7); nzoom_hist--; }
    double w[6] = { xmin, xmax, xscl, ymin, ymax, yscl };
    memcpy(zoom_hist[nzoom_hist++], w, sizeof w);
}

static void set_window(double const *w)
{
    xmin = w[0]; xmax = w[1]; xscl = w[2]; ymin = w[3]; ymax = w[4]; yscl = w[5];
}

static void behind_func(void);

/* View Window (measured list): Draw, Pre-set Windows >, x Minimum, x Maximum,
   x Scale, x Dot Value, y Minimum, y Maximum, y Scale, T,θ Minimum/Maximum/
   Pitch. OK on a value opens the entry dialog with the old value after the
   cursor (what is typed goes in front of it, as on the OS). */
static void view_window(void)
{
    static char v[11][20];
    int sel = 0;
    while(1) {
        double dot = (xmax - xmin) / (GX1 - GX0);
        double vv[11] = { xmin, xmax, xscl, dot, ymin, ymax, yscl, tmin, tmax, tpitch, 0 };
        for(int q = 0; q < 10; q++) ev_num_text(vv[q], q == 3 ? 6 : 10, (char)0x87, v[q], 20);
        popitem_t it[12] = {
            { "", "Draw", 0 }, { "Pre-set Windows", NULL, POP_CHEVRON },
            { "\x90 Minimum", v[0], 0 }, { "\x90 Maximum", v[1], 0 }, { "\x90 Scale", v[2], 0 },
            { "\x90 Dot Value", v[3], 0 },
            { "\xE6\xF1 Minimum", v[4], 0 }, { "\xE6\xF1 Maximum", v[5], 0 }, { "\xE6\xF1 Scale", v[6], 0 },
            { "T,\xE6\x47 Minimum", v[7], 0 }, { "T,\xE6\x47 Maximum", v[8], 0 }, { "T,\xE6\x47 Pitch", v[9], 0 },
        };
        sel = popup_list("View Window", it, 12, sel, behind_func);
        if(sel <= 0) return;
        if(sel == 1) {
            static popitem_t const pre[4] = { { "Initialize", NULL, 0 }, { "Trigonometric", NULL, 0 },
                                             { "Standard", NULL, 0 }, { "Square", NULL, 0 } };
            int p = popup_list("Pre-set Windows", pre, 4, 0, behind_func);
            if(p >= 0) push_window();
            if(p == 0) { xmin = -6.3; xmax = 6.3; xscl = 1; ymin = -3.1; ymax = 3.1; yscl = 1; }
            if(p == 1) { xmin = -3 * M_PI; xmax = 3 * M_PI; xscl = M_PI / 2; ymin = -1.6; ymax = 1.6; yscl = 0.5; }
            if(p == 2) { xmin = -10; xmax = 10; xscl = 1; ymin = -10; ymax = 10; yscl = 1; }
            if(p == 3) {
                double c = (ymin + ymax) / 2, h = (xmax - xmin) * (GY1 - GY0) / (GX1 - GX0) / 2;
                ymin = c - h; ymax = c + h;
            }
            sel = 0;
            continue;
        }
        static char const *const labels[12] = { 0, 0, "\x90 Minimum:", "\x90 Maximum:", "\x90 Scale:",
            "\x90 Dot Value:", "\xE6\xF1 Minimum:", "\xE6\xF1 Maximum:", "\xE6\xF1 Scale:",
            "T,\xE6\x47 Minimum:", "T,\xE6\x47 Maximum:", "T,\xE6\x47 Pitch:" };
        double *dst[12] = { 0, 0, &xmin, &xmax, &xscl, NULL, &ymin, &ymax, &yscl, &tmin, &tmax, &tpitch };
        expr_t *e = m2_new(NULL, 0, false);
        cursor_t c = { e, 0 };
        char old[24];
        ev_num_text(sel == 5 ? dot : *dst[sel], 10, (char)0x87, old, sizeof old);
        m2_insert_string(&c, old);
        bool ok = popup_input(labels[sel], e, behind_func, -2);
        double val;
        char ascii[96];
        m2_to_ascii(e, ascii, sizeof ascii);
        if(ok && ev_value(ascii, &val)) {
            push_window();
            if(sel == 5) { double cx = (xmin + xmax) / 2; xmin = cx - val * (GX1 - GX0) / 2; xmax = cx + val * (GX1 - GX0) / 2; }
            else *dst[sel] = val;
        }
        m2_free(e);
    }
}

/* Zoom (Tools > Zoom): In/Out by the factors (2, 2) about the centre, Auto
   (y range from the graphs over the x range), Square, Integer (1 per dot),
   Round (dot 0.1), Original (as first drawn), Previous. */
static double zfx = 2, zfy = 2;
static void draw_pointer(int cx, int cy);
static void fn_label(int i);

/* "Select center position" (Zoom In/Out, measured): trace-like pointer on
   the first graph, X=/Y= readout, IN/OUT at the bottom right; OK picks */
static char const *pick_status = "Select center position";
static bool pick_center(char const *what, double *px, double *py)
{
    /* a free pointer from the middle of the window (measured: X=0 Y=0 on the
       Standard window); arrows move it 3 px */
    int col = (GX0 + GX1) / 2, row = sy((ymin + ymax) / 2);
    while(1) {
        double x = xmin + (col - GX0) * (xmax - xmin) / (GX1 - GX0);
        double y = ymin + (GY1 - row) * (ymax - ymin) / (GY1 - GY0);
        if(fabs(x) < 1e-12 * (xmax - xmin)) x = 0;
        if(fabs(y) < 1e-12 * (ymax - ymin)) y = 0;
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + 22, OS_BLACK);
        os_text(OS_X + 39, OS_Y + 3, OSF_MENU, OS_WHITE, pick_status);
        draw_pointer(col, row);
        char t[48], a[24];
        ev_num_text(x, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "X=%s", a);
        os_text(OS_X, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        ev_num_text(y, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "Y=%s", a);
        os_text(OS_X + 192, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        int w = os_text_width(OSF_MENU, what);
        os_text(OS_X + 378 - w, OS_Y + 174, OSF_MENU, OS_BLACK, what);
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME) return false;
        if(k == K_OK || k == K_EXE) { *px = x; *py = y; return true; }
        if(k == K_RIGHT) col += 3;
        if(k == K_LEFT) col -= 3;
        if(k == K_UP) row -= 3;
        if(k == K_DOWN) row += 3;
    }
}

/* Sketch > Tangent Line / Normal Line ("Select run position", measured):
   a trace pointer on the graph with the line drawn live; OK keeps the line
   (and marks the point), and another can be placed; BACK leaves */
static void sketch_line(bool normal)
{
    int fi = 0;
    while(fi < nfn && (!fn[fi].on || m2_empty(fn[fi].e))) fi++;
    if(fi >= nfn) return;
    int col = (GX0 + GX1) / 2;
    key_wait_release();
    while(1) {
        double x = xmin + (col - GX0) * (xmax - xmin) / (GX1 - GX0);
        if(fabs(x) < 1e-12 * (xmax - xmin)) x = 0;
        bool ok, o1, o2;
        double y = fval(fi, x, &ok), h = 1e-5 * (xmax - xmin);
        double m = (fval(fi, x + h, &o1) - fval(fi, x - h, &o2)) / (2 * h);
        if(fabs(m) < 1e-9) m = 0;
        ok = ok && o1 && o2;
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + 22, OS_BLACK);
        os_text(OS_X + 39, OS_Y + 3, OSF_MENU, OS_WHITE, "Select run position");
        fn_label(fi);
        char t[48], a[24];
        if(ok) {
            if(normal && m == 0) seg3(col, GY0, col, GY1, SKETCH_COL);
            else line_through(x, y, normal ? -1 / m : m, SKETCH_COL);
            draw_pointer(col, sy(y));
            char p[16], q[16];
            ev_num_text(x, 4, (char)0x87, p, sizeof p);
            ev_num_text(y, 4, (char)0x87, q, sizeof q);
            snprintf(t, sizeof t, "(%s,%s)", p, q);
            os_text(OS_X + col + 9, OS_Y + sy(y) + 2, OSF_SMALL, OS_BLACK, t);
        }
        char const *what = normal ? "Normal" : "Tangent";
        os_text(OS_X + 378 - os_text_width(OSF_MENU, what), OS_Y + 150, OSF_MENU, OS_BLACK, what);
        ev_num_text(x, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "X=%s", a);
        os_text(OS_X, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        if(ok) ev_num_text(y, 10, (char)0x87, a, sizeof a); else a[0] = 0;
        snprintf(t, sizeof t, "Y=%s", a);
        os_text(OS_X + 192, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME) break;
        if(k == K_RIGHT) col += 3;
        if(k == K_LEFT) col -= 3;
        if((k == K_OK || k == K_EXE) && ok && nsk < 24) {
            if(normal && m == 0) sk[nsk++] = (sketch_t){ 1, x, y, 0 };
            else sk[nsk++] = (sketch_t){ 0, x, y, normal ? -1 / m : m };
        }
        if(k == K_DOWN || k == K_UP) {
            int d = k == K_DOWN ? 1 : nfn - 1;
            for(int s = 0; s < nfn; s++) {
                fi = (fi + d) % nfn;
                if(fn[fi].on && !m2_empty(fn[fi].e)) break;
            }
        }
    }
}

static void sketch(int s)
{
    double px, py;
    if(s == 0) nsk = 0;
    if(s == 1 || s == 2) sketch_line(s == 2);
    pick_status = "Select run position";
    if(s == 7 && nsk < 24 && pick_center("Vertical", &px, &py)) sk[nsk++] = (sketch_t){ 1, px, py, 0 };
    if(s == 8 && nsk < 24 && pick_center("Horizontal", &px, &py)) sk[nsk++] = (sketch_t){ 2, px, py, 0 };
    pick_status = "Select center position";
}

static void zoom(int z)
{
    double cx = (xmin + xmax) / 2, cy = (ymin + ymax) / 2;
    double hx = (xmax - xmin) / 2, hy = (ymax - ymin) / 2;
    if(z == 9) { if(nzoom_hist) set_window(zoom_hist[--nzoom_hist]); return; }
    if(z == 2 || z == 3) {
        double px, py;
        if(!pick_center(z == 2 ? "IN" : "OUT", &px, &py)) return;
        cx = px; cy = py;
    }
    push_window();
    switch(z) {
    case 2: hx /= zfx; hy /= zfy; break;
    case 3: hx *= zfx; hy *= zfy; break;
    case 4: hy = hx * (GY1 - GY0) / (GX1 - GX0); break;
    case 5: hx = (GX1 - GX0) / 2.0; hy = (GY1 - GY0) / 2.0; cx = round(cx); cy = round(cy); break;
    case 6: hx = 0.1 * (GX1 - GX0) / 2; hy = hx * (GY1 - GY0) / (GX1 - GX0); break;
    case 7: set_window(orig); return;
    case 0: {
        double lo = 1e300, hi = -1e300;
        for(int i = 0; i < nfn; i++) {
            if(!fn[i].on || m2_empty(fn[i].e)) continue;
            for(int x = GX0; x <= GX1; x += 2) {
                bool ok;
                double v = fval(i, xmin + (x - GX0) * (xmax - xmin) / (GX1 - GX0), &ok);
                if(ok && !isnan(v) && fabs(v) < 1e50) { if(v < lo) lo = v; if(v > hi) hi = v; }
            }
        }
        if(lo <= hi) { double m = (hi - lo) * 0.05 + 1e-9; cy = (lo + hi) / 2; hy = (hi - lo) / 2 + m; }
        break; }
    case 8: {
        double v;
        expr_t *e = m2_new(NULL, 0, false);
        bool ok = popup_input("x Factor:", e, behind_func, -1);
        char ascii[64];
        m2_to_ascii(e, ascii, sizeof ascii);
        if(ok && ev_value(ascii, &v) && v > 0) zfx = v;
        m2_clear(e);
        ok = popup_input("y Factor:", e, behind_func, -1);
        m2_to_ascii(e, ascii, sizeof ascii);
        if(ok && ev_value(ascii, &v) && v > 0) zfy = v;
        m2_free(e);
        nzoom_hist--;
        return; }
    default: nzoom_hist--; return;
    }
    xmin = cx - hx; xmax = cx + hx; ymin = cy - hy; ymax = cy + hy;
}


//--- G-Solve --------------------------------------------------------------------

/* Measured (Root): selecting a graph shows "[↑]/[↓]: Select graph" with the
   graph in yellow and the function label; OK finds the first result from
   the left; the result name (ROOT, MAX...) is right-aligned to x 378 at
   y 174 (menu font); the readout as in Trace; coordinates appear on OK. */
static int pick_graph(int start, char const *what)
{
    int fi = start;
    while(1) {
        hilite = fi;
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        hilite = -1;
        dimage(OS_X, OS_Y, &img_gt_status_select);
        fn_label(fi);
        int w = os_text_width(OSF_MENU, what);
        os_text(OS_X + 378 - w, OS_Y + 174, OSF_MENU, OS_BLACK, what);
        dupdate();
        int k = key_wait();
        if(k == K_OK || k == K_EXE) return fi;
        if(k == K_BACK || k == K_AC || k == K_HOME) return -1;
        if(k == K_DOWN || k == K_UP) {
            int d = k == K_DOWN ? 1 : nfn - 1;
            for(int s = 0; s < nfn; s++) {
                fi = (fi + d) % nfn;
                if(fn[fi].on && !m2_empty(fn[fi].e)) break;
            }
        }
    }
}

/* g(x) for the solver: f_a(x) - f_b(x) (b < 0: just f_a), or f_a'(x) */
static double gfun(int a, int b, int deriv, double x, bool *ok)
{
    bool o1 = true, o2 = true;
    double v;
    if(deriv) {
        double h = (xmax - xmin) * 1e-6;
        v = (fval(a, x + h, &o1) - fval(a, x - h, &o2)) / (2 * h);
    }
    else {
        v = fval(a, x, &o1);
        if(b >= 0) v -= fval(b, x, &o2);
    }
    *ok = o1 && o2 && !isnan(v);
    return v;
}

/* Zeros of g over the window, left to right: sign changes between pixel
   columns refined by bisection; a sample that is exactly zero is a zero; a
   touching zero (x² at 0: no sign change) is found where |g| has a local
   minimum that refines (golden section) to practically 0. */
static int find_zeros(int a, int b, int deriv, double *out, int max)
{
    int n = 0, cols = GX1 - GX0;
    double step = (xmax - xmin) / cols, scale = 0;
    static double gx_[GX1 - GX0 + 1];
    static bool ok_[GX1 - GX0 + 1];
    for(int i = 0; i <= cols; i++) {
        gx_[i] = gfun(a, b, deriv, xmin + i * step, &ok_[i]);
        if(ok_[i] && fabs(gx_[i]) > scale && fabs(gx_[i]) < 1e30) scale = fabs(gx_[i]);
    }
    double tiny = 1e-9 * (scale > 1 ? scale : 1);
    for(int i = 0; i <= cols && n < max; i++) {
        double x = xmin + i * step;
        if(!ok_[i]) continue;
        if(gx_[i] == 0) { out[n++] = x; continue; }
        if(i > 0 && ok_[i - 1] && gx_[i - 1] != 0 && (gx_[i - 1] < 0) != (gx_[i] < 0)) {
            double lo = x - step, hi = x, glo = gx_[i - 1];
            for(int it = 0; it < 80; it++) {
                double m = (lo + hi) / 2;
                bool om;
                double gm = gfun(a, b, deriv, m, &om);
                if(!om) break;
                if(gm == 0) { lo = hi = m; break; }
                if((gm < 0) == (glo < 0)) { lo = m; glo = gm; } else hi = m;
            }
            double r = (lo + hi) / 2;
            /* a jump through infinity (tan, 1/x) is not a zero */
            bool o2;
            if(fabs(gfun(a, b, deriv, r, &o2)) < 1e-6 * (scale > 1 ? scale : 1) || deriv) {
                if(fabs(r) < 1e-10) r = 0;
                out[n++] = r;
            }
            continue;
        }
        if(i > 0 && i < cols && ok_[i - 1] && ok_[i + 1] && fabs(gx_[i]) <= fabs(gx_[i - 1])
           && fabs(gx_[i]) < fabs(gx_[i + 1]) && (gx_[i - 1] < 0) == (gx_[i] < 0)
           && (gx_[i + 1] < 0) == (gx_[i] < 0)) {
            double lo = x - step, hi = x + step, gr = 0.6180339887498949;
            for(int it = 0; it < 80; it++) {
                double m1 = hi - gr * (hi - lo), m2 = lo + gr * (hi - lo);
                bool o1, o2;
                if(fabs(gfun(a, b, deriv, m1, &o1)) < fabs(gfun(a, b, deriv, m2, &o2))) hi = m2; else lo = m1;
            }
            double r = (lo + hi) / 2;
            bool o;
            if(fabs(gfun(a, b, deriv, r, &o)) < tiny) {
                if(fabs(r) < 1e-7 * (xmax - xmin)) r = 0;
                out[n++] = r;
            }
        }
    }
    return n;
}

static void show_result(int fi, double x, double y, bool coords, char const *what)
{
    no_tabs = true;
    draw_graph();
    no_tabs = false;
    dimage(OS_X, OS_Y, &img_gt_status_trace);
    fn_label(fi);
    int col = sx(x), cy = sy(y);
    draw_pointer(col, cy);
    char xs[24], ys[24], t[64], a[16], b[16];
    if(coords) {
        ev_num_text(x, 4, (char)0x87, a, sizeof a);
        ev_num_text(y, 4, (char)0x87, b, sizeof b);
        snprintf(t, sizeof t, "(%s,%s)", a, b);
        int w = os_text_width(OSF_SMALL, t);
        int tx = col > 230 ? col - 15 - w : col + 9;
        os_text(OS_X + tx, OS_Y + cy + 2, OSF_SMALL, OS_BLACK, t);
    }
    int w = os_text_width(OSF_MENU, what);
    os_text(OS_X + 378 - w, OS_Y + 174, OSF_MENU, OS_BLACK, what);
    ev_num_text(x, 10, (char)0x87, xs, sizeof xs);
    ev_num_text(y, 10, (char)0x87, ys, sizeof ys);
    snprintf(t, sizeof t, "X=%s", xs);
    os_text(OS_X, OS_Y + 198, OSF_MENU, OS_BLACK, t);
    snprintf(t, sizeof t, "Y=%s", ys);
    os_text(OS_X + 192, OS_Y + 198, OSF_MENU, OS_BLACK, t);
    dupdate();
}

/* Ask for a number in the entry dialog; false if cancelled or not a number */
static bool ask_number(char const *label, double *v, int first)
{
    expr_t *e = m2_new(NULL, 0, false);
    bool ok = popup_input(label, e, behind_graph, first);
    if(ok) {
        char ascii[128];
        m2_to_ascii(e, ascii, sizeof ascii);
        ok = ev_value(ascii, v);
    }
    m2_free(e);
    return ok;
}

/* ∫dx (measured): bounds picked like Trace ("Select lower bound"), or typed;
   the area between the graph and the x-axis shaded as a checkerboard in the
   graph's colour; LOWER= at (0, 174), UPPER= at (192, 174), ∫dx= at
   (0, 198) with 8 digits */
static void integral(int fi)
{
    double b[2];
    for(int s = 0; s < 2; s++) {
        int col = s ? sx(b[0]) : (GX0 + GX1) / 2;
        while(1) {
            double x = xmin + (col - GX0) * (xmax - xmin) / (GX1 - GX0);
            if(fabs(x) < 1e-12 * (xmax - xmin)) x = 0;
            bool ok;
            double y = fval(fi, x, &ok);
            no_tabs = true;
            draw_graph();
            no_tabs = false;
            drect(OS_X, OS_Y, OS_X + OS_W - 1, OS_Y + 22, OS_BLACK);
            os_text(OS_X + 39, OS_Y + 3, OSF_MENU, OS_WHITE, s ? "Select upper bound" : "Select lower bound");
            fn_label(fi);
            if(ok) draw_pointer(col, sy(y));
            char t[48], a[24];
            ev_num_text(x, 10, (char)0x87, a, sizeof a);
            snprintf(t, sizeof t, "X=%s", a);
            os_text(OS_X, OS_Y + 198, OSF_MENU, OS_BLACK, t);
            if(ok) { ev_num_text(y, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "Y=%s", a);
                     os_text(OS_X + 192, OS_Y + 198, OSF_MENU, OS_BLACK, t); }
            int w = os_text_width(OSF_MENU, "\xe6\xbb" "dx");
            os_text(OS_X + 378 - w, OS_Y + 174, OSF_MENU, OS_BLACK, "\xe6\xbb" "dx");
            dupdate();
            int k = key_wait();
            if(k == K_BACK || k == K_AC || k == K_HOME) return;
            if(k == K_RIGHT) col += 3;
            if(k == K_LEFT) col -= 3;
            if(k == K_EXE || k == K_OK) { b[s] = x; break; }
            if((k >= K_1 && k <= K_9) || k == K_0 || k == K_MINUS || k == K_DOT) {
                double v;
                if(ask_number("X:", &v, k)) { b[s] = v; break; }
            }
        }
    }
    double lo = b[0], hi = b[1];
    /* Simpson on 2000 strips */
    int N = 2000;
    double h = (hi - lo) / N, sum = 0;
    bool ok = true;
    for(int i = 0; i <= N; i++) {
        bool o;
        double v = fval(fi, lo + i * h, &o);
        if(!o) { ok = false; break; }
        sum += v * (i == 0 || i == N ? 1 : (i & 1) ? 4 : 2);
    }
    double area = sum * h / 3;
    while(1) {
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        /* shading */
        int c0 = sx(lo < hi ? lo : hi), c1 = sx(lo < hi ? hi : lo), ax = sy(0);
        for(int c = c0; c <= c1; c++) {
            bool o;
            double v = fval(fi, xmin + (c - GX0) * (xmax - xmin) / (GX1 - GX0), &o);
            if(!o) continue;
            int y = sy(v), ya = y < ax ? y : ax, yb = y < ax ? ax : y;
            for(int r = ya; r <= yb; r++)
                if((c + r) & 1) plot(c, r, colours[fi % 3]);
        }
        dimage(OS_X, OS_Y, &img_status_list);
        char t[48], a[24];
        ev_num_text(lo, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "LOWER=%s", a);
        os_text(OS_X, OS_Y + 174, OSF_MENU, OS_BLACK, t);
        ev_num_text(hi, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "UPPER=%s", a);
        os_text(OS_X + 192, OS_Y + 174, OSF_MENU, OS_BLACK, t);
        if(ok) {
            /* 8 digits, cut (Casio: -32/3 shows -10.666666) */
            double r = area, sc = pow(10, 7 - (int)floor(log10(fabs(r) > 0 ? fabs(r) : 1)));
            r = trunc(r * sc) / sc;
            ev_num_text(r, 8, (char)0x87, a, sizeof a);
        }
        else snprintf(a, sizeof a, "?");
        snprintf(t, sizeof t, "\xe6\xbb" "dx=%s", a);
        os_text(OS_X, OS_Y + 198, OSF_MENU, OS_BLACK, t);
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME || k == K_EXE) return;
    }
}

static void gsolve(int kind)
{
    static char const *const names[8] = { "ROOT", "MAX", "MIN", "INTSECT", "\xe6\xbb" "dx",
                                           "Y-ICPT", "X-CAL", "Y-CAL" };
    int first = 0;
    while(first < nfn && (!fn[first].on || m2_empty(fn[first].e))) first++;
    if(first >= nfn) return;
    int isub = 0;
    if(kind == 4) {           /* ∫dx: its submenu comes before the graph is picked */
        static popitem_t const sub[4] = { { "\xe6\xbb" "dx", NULL, 0 }, { "Root", NULL, 0 },
                                          { "Intersection", NULL, 0 }, { "Mixed", NULL, 0 } };
        isub = popup_list("Tools > Graph Solve > \xe6\xbb" "dx", sub, 4, 0, behind_graph);
        if(isub != 0) return;
    }
    int fi = pick_graph(first, names[kind]);
    if(fi < 0) return;
    int fb = -1;
    if(kind == 3) {
        int nxt = (fi + 1) % nfn;
        fb = pick_graph(nxt, names[kind]);
        if(fb < 0 || fb == fi) return;
    }
    double xs[64], ys[64];
    int n = 0;
    if(kind == 0 || kind == 3) n = find_zeros(fi, fb, 0, xs, 64);
    if(kind == 1 || kind == 2) {
        double c[64];
        int m = find_zeros(fi, -1, 1, c, 64);
        for(int i = 0; i < m; i++) {
            bool ok;
            double h = (xmax - xmin) / (GX1 - GX0);
            double y0 = fval(fi, c[i], &ok), yl = fval(fi, c[i] - h, &ok), yr = fval(fi, c[i] + h, &ok);
            bool isMax = y0 >= yl && y0 >= yr;
            if((kind == 1) == isMax) xs[n++] = c[i];
        }
    }
    if(kind == 4) { integral(fi); return; }
    if(kind == 5) { xs[0] = 0; n = 1; }
    if(kind == 6) {            /* x-Cal: the x values where y = Y */
        double yv;
        if(!ask_number("Y:", &yv, -1)) return;
        expr_t *save = NULL; (void)save;
        /* zeros of f(x) - Y */
        double step = (xmax - xmin) / (GX1 - GX0);
        bool okp;
        double xp = xmin, gp = fval(fi, xp, &okp) - yv;
        for(int i = 1; i <= GX1 - GX0 && n < 64; i++) {
            double x = xmin + i * step;
            bool ok;
            double gx = fval(fi, x, &ok) - yv;
            if(ok && okp && (gp == 0 || (gp < 0) != (gx < 0))) {
                double lo = xp, hi = x, glo = gp;
                for(int it = 0; it < 80; it++) {
                    double m = (lo + hi) / 2;
                    bool om;
                    double gm = fval(fi, m, &om) - yv;
                    if((gm < 0) == (glo < 0) && gm != 0) { lo = m; glo = gm; } else hi = m;
                }
                xs[n++] = (lo + hi) / 2;
            }
            xp = x; gp = gx; okp = ok;
        }
    }
    if(kind == 7) {            /* y-Cal: y at a given x */
        double xv;
        if(!ask_number("X:", &xv, -1)) return;
        xs[0] = xv; n = 1;
    }
    for(int i = 0; i < n; i++) {
        bool ok;
        ys[i] = fval(fi, xs[i], &ok);
        if(fabs(ys[i]) < 1e-10) ys[i] = 0;
    }
    if(n == 0) {
        static char const *const ok1[1] = { "OK" };
        popup_ask("Not Found", ok1, 1, behind_graph);
        return;
    }
    int cur = 0;
    bool coords = false;
    while(1) {
        show_result(fi, xs[cur], ys[cur], coords, names[kind]);
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME || k == K_EXE) return;
        if(k == K_OK) coords = !coords;
        if(k == K_RIGHT && cur < n - 1) cur++;
        if(k == K_LEFT && cur > 0) cur--;
    }
}

os_next_t gt_run(void)
{
    key_wait_release();
    while(1) {
        if(tab == 0) draw_functions(NULL, -1);
        else if(tab == 1) draw_graph();
        else draw_table();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return GO_HOME;
        if(k == K_NEXTTAB || k == K_PREVTAB) {
            tab = (tab + (k == K_NEXTTAB ? 1 : 2)) % 3;
            if(tab == 1) view_window();
            continue;
        }
        if(tab == 2) {
            int rows = tstep > 0 ? (int)floor((tend - tstart) / tstep + 1e-9) + 1 : 0;
            int nc = 1;
            for(int i = 0; i < nfn && nc < 4; i++) if(fn[i].on && !m2_empty(fn[i].e)) nc++;
            if(k == K_DOWN && trow < rows - 1) trow++;
            if(k == K_UP && trow > 0) trow--;
            if(k == K_RIGHT && tcol < nc - 1) tcol++;
            if(k == K_LEFT && tcol > 0) tcol--;
            if(k == K_PGDOWN) { trow += 4; if(trow > rows - 1) trow = rows - 1; }
            if(k == K_PGUP) { trow -= 4; if(trow < 0) trow = 0; }
            if(trow < ttop) ttop = trow;
            if(trow >= ttop + 4) ttop = trow - 3;
            if(k == K_TOOLS) {
                static popitem_t const tt[5] = { { "Set Table Domain", NULL, 0 }, { "Graph Points", NULL, 0 },
                    { "Graph Points (Joined)", NULL, 0 }, { "View Window", NULL, 0 }, { "Row", NULL, POP_CHEVRON } };
                int t = popup_list("Tools", tt, 5, 0, draw_table);
                if(t == 0) {
                    static popitem_t const ts[2] = { { "Range", NULL, POP_CHEVRON | POP_CHECK_ANY | POP_CHECK },
                                                     { "List", NULL, POP_CHEVRON | POP_CHECK_ANY } };
                    if(popup_list("Table Setting", ts, 2, 0, draw_table) == 0) {
                        double v;
                        expr_t *e;
                        char const *labels[3] = { "Start:", "End:", "Step:" };
                        double *dst[3] = { &tstart, &tend, &tstep };
                        for(int q = 0; q < 3; q++) {
                            e = m2_new(NULL, 0, false);
                            bool ok = popup_input(labels[q], e, draw_table, -1);
                            char ascii[96];
                            m2_to_ascii(e, ascii, sizeof ascii);
                            if(ok && ev_value(ascii, &v)) *dst[q] = v;
                            m2_free(e);
                            if(!ok) break;
                        }
                        trow = ttop = 0;
                    }
                }
                if(t == 3) view_window();
            }
            if(k == K_BACK) tab = 0;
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
            int rows = frows();
            if(k == K_DOWN) fsel = fsel >= rows + 1 ? -1 : fsel + 1;
            if(k == K_UP) fsel = fsel <= -1 ? rows + 1 : fsel - 1;
            if(fsel == rows && (k == K_OK || k == K_EXE)) { tab = 1; continue; }
            if(fsel == rows + 1 && (k == K_OK || k == K_EXE)) { tab = 2; trow = ttop = tcol = 0; continue; }
            if(fsel == -1 && (k == K_OK || k == K_EXE)) { view_window(); continue; }
            if(fsel < 0 || fsel >= rows) continue;
            if(k == K_OK || k == K_EXE || k == K_RIGHT) edit_row(fsel, -1);
            else if(k != K_UP && k != K_DOWN && k != K_TOOLS && k != K_BACK && k != K_LEFT
                    && k != K_SETTINGS && k != K_VARIABLE && k != K_CATALOG && k != K_FORMAT
                    && k != K_PGUP && k != K_PGDOWN)
                edit_row(fsel, k);
        }
        else {
            if(k == K_TOOLS) {
                static popitem_t const tools[7] = { { "View Window", NULL, 0 },
                    { "Graph Solve", NULL, POP_CHEVRON }, { "Trace", NULL, 0 }, { "Modify", NULL, 0 },
                    { "Zoom", NULL, POP_CHEVRON }, { "Sketch", NULL, POP_CHEVRON }, { "Pan", NULL, 0 } };
                int t = popup_list("Tools", tools, 7, 0, behind_graph);
                if(t == 0) view_window();
                if(t == 1) {
                    static popitem_t const gs[8] = { { "Root", NULL, 0 }, { "Maximum Value", NULL, 0 },
                        { "Minimum Value", NULL, 0 }, { "Intersection", NULL, 0 }, { "\xe6\xbb" "dx", NULL, 0 },
                        { "y-Intercept", NULL, 0 }, { "x-Cal", NULL, 0 }, { "y-Cal", NULL, 0 } };
                    int s = popup_list("Graph Solve", gs, 8, 0, behind_graph);
                    if(s >= 0) gsolve(s);
                }
                if(t == 2) trace();
                if(t == 3) popup_message("Equation does not", "have a parameter .", behind_graph);
                if(t == 5) {
                    static popitem_t const sl[11] = { { "Clear Screen", NULL, 0 }, { "Tangent Line", NULL, 0 },
                        { "Normal Line", NULL, 0 }, { "Inverse", NULL, 0 }, { "Plot", NULL, 0 }, { "Line", NULL, 0 },
                        { "Circle", NULL, 0 }, { "Vertical Line", NULL, 0 }, { "Horizontal Line", NULL, 0 },
                        { "Pen", NULL, 0 }, { "Text", NULL, 0 } };
                    int s = popup_list("Tools > Sketch", sl, 11, 0, behind_graph);
                    if(s >= 0) sketch(s);
                }
                if(t == 4) {
                    static popitem_t const zl[10] = { { "Zoom Auto", NULL, 0 }, { "Zoom Box", NULL, 0 },
                        { "Zoom In", NULL, 0 }, { "Zoom Out", NULL, 0 }, { "Zoom Square", NULL, 0 },
                        { "Zoom Integer", NULL, 0 }, { "Zoom Round", NULL, 0 }, { "Zoom Original", NULL, 0 },
                        { "Zoom In/Out Factors", NULL, 0 }, { "Zoom Previous", NULL, 0 } };
                    int z = popup_list("Zoom", zl, 10, 0, behind_graph);
                    if(z >= 0) zoom(z);
                }
            }
            if(k == K_BACK) tab = 0;
        }
    }
}
