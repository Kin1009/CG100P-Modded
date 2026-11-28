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
   with 3 px ticks at each scale step. Standard window: -10..10 both ways.
   Full Screen: the frame is the whole panel (os.h). Lists, tables and their
   markers hang on the real edges. The graph keeps the window's scales and
   keeps it centred, and the plot goes on to the panel's sides and from the
   status bar to the bottom edge (PX0..PY1), so more of the plane shows
   around it; labels, sketches and pointers go there too. G-Solve, Zoom and
   the View Window still work on the window alone. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "eval.h"
#include "gt_art.h"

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
#define NTABLE 400
static double tx[NTABLE];
static int ntx, trow, tcol, ttop, tleft;
static bool tdirty = true;        /* the range changed: fill the table again */
static int points_mode;           /* Graph tab showing the table: 1 points, 2 joined */
static bool show_vwin = true;     /* Settings > Show V-Win Settings */
static bool derivative;           /* Settings > Derivative */

static int shade_fn = -1, shade_fn2 = -1;     /* ∫dx: down to the axis, or to graph 2 */
static double shade_lo, shade_hi;
static bool guide_on;
static double guide_x, guide_y;
static bool no_tabs;
static bool graph_full;           /* after a tool: the tab bar stays away */
#define NMARK 16
static double mark_x[NMARK], mark_y[NMARK];
static bool mark_left[NMARK];     /* which side of the point its label is */
static int8_t mark_dy[NMARK];
static int nmark;                 /* points kept with OK in Trace and Sketch */           /* trace/G-Solve: no tab bar, the graph goes to the bottom */
static int hilite = -1, hilite2 = -1, label2 = -1;        /* G-Solve graph selection: this one is drawn yellow */
static double xmin = -6.3, xmax = 6.3, xscl = 1, ymin = -3.1, ymax = 3.1, yscl = 1;

#define NCOL 4                 /* y4 is magenta (measured); y5 starts over */
static uint16_t const colours[NCOL] = { 0x001f, 0xf800, 0x07e0, 0xf81f };
static bopti_image_t const *const styles[3] = { &img_gt_style_blue, &img_gt_style_red, &img_gt_style_green };

static uint32_t const more_icon[24] = {0,0,0,0x000f8000,0x003fe000,0x00fff800,0x00fff800,0x01fffc00,
    0x01fffc00,0x03fffe00,0x0318c600,0x0318c600,0x0318c600,0x03fffe00,0x01fffc00,0x01fffc00,
    0x00fff800,0x00fff800,0x003fe000,0x000f8000,0,0,0,0};

//--- Function tab ---------------------------------------------------------------

static void row_label(int i, int L, uint16_t col, bool filled)
{
    char t[8];
    snprintf(t, sizeof t, "\xE6\xF1%d", i + 1);
    os_text(FR_X + 40, FR_Y + L, OSF_MATH, col, t);
    os_text(FR_X + (i + 1 >= 10 ? 94 : 76), FR_Y + L, OSF_MATH, col, filled ? "=" : ":");
}

/* Focus on the Function tab: -1 = the header (Viewing Setup), 0..rows-1 =
   the rows, rows = Draw Graph, rows + 1 = Display Table (DOWN goes round:
   measured order rows -> Draw Graph -> Display Table -> header -> y1). */
static bool editing_new;       /* typing a new row: no empty row after it yet */
static int frows(void) { return editing_new ? nfn : (nfn + 1 < NFUNC ? nfn + 1 : NFUNC); }

static void draw_functions(cursor_t const *edit, int editing)
{
    os_clear();
    int rows = frows();
    int bot = at_bottom(192);               /* the row above the tab bar */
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
    /* scroll so the focused item is visible (rows 48..bot) */
    int fy0 = 48, fy1 = 71;
    if(editing >= 0) { fy0 = tops[editing]; fy1 = Ls[editing] + downs[editing] + 2; }
    else if(fsel >= 0 && fsel < rows) { fy0 = tops[fsel]; fy1 = Ls[fsel] + downs[fsel] + 2; }
    else if(fsel == rows) { fy0 = tops[rows]; fy1 = tops[rows] + 23; }
    else if(fsel == rows + 1) { fy0 = tops[rows] + 24; fy1 = tops[rows] + 48; }   /* measured: block bottom at 190 */
    static int scroll;
    if(fsel == -1 && editing < 0) scroll = 0;
    if(fy1 - scroll > bot) scroll = fy1 - bot;
    if(fy0 - scroll < 48) scroll = fy0 - 48;
    if(scroll < 0) scroll = 0;

    m2_clip(48, bot);
    for(int i = 0; i < rows; i++) {
        int L = Ls[i] - scroll, t0 = tops[i] - scroll;
        if(L > bot || L + downs[i] < 48) continue;
        bool s = (editing < 0 && i == fsel), filled = i < nfn && (!m2_empty(fn[i].e) || i == editing);
        if(s) {
            int y0 = t0 < 48 ? 48 : t0, y1 = L + downs[i] + 2 > bot ? bot : L + downs[i] + 2;
            drect(FR_X, FR_Y + y0, FR_X + at_right(378), FR_Y + y1, OS_BLACK);
        }
        if(i == editing) {
            row_label(i, L, colours[i % NCOL], true);
            m2_draw(fn[i].e, 94, L, edit);
            continue;
        }
        if(filled) {
            dimage(FR_X + 4, FR_Y + L + 1, styles[i % NCOL < 3 ? i % NCOL : 0]);
            if(i % NCOL == 3)          /* the magenta box: the blue one recoloured */
                for(int r = L + 1; r < L + 23 && r < FR_H; r++)
                    for(int x = 4; x < 36; x++)
                        if(r >= 48 && gint_vram[DWIDTH * (FR_Y + r) + FR_X + x] == colours[0])
                            gint_vram[DWIDTH * (FR_Y + r) + FR_X + x] = colours[3];
            if(s)      /* on the black bar the outline is white (measured) */
                for(int r = L + 1; r < L + 22 && r <= bot; r++) {
                    if(r < 48) continue;
                    uint16_t *row = &gint_vram[DWIDTH * (FR_Y + r) + FR_X];
                    int a = 4, z = 33;
                    while(a <= 33 && row[a] != OS_BLACK) a++;
                    while(z >= a && row[z] != OS_BLACK) z--;
                    for(int x = 4; x <= 33; x++)
                        if(x < a || x > z) row[x] = OS_BLACK;
                        else if(row[x] == OS_BLACK) row[x] = OS_WHITE;
                }
        }
        row_label(i, L, s ? OS_WHITE : OS_BLACK, filled);
        if(filled) {
            if(s) m2_draw_color(fn[i].e, 94, L, OS_WHITE);
            else m2_draw(fn[i].e, 94, L, NULL);
        }
        if(s)
            for(int r = 0; r < 24; r++)
                for(int b = 0; b < 25; b++)
                    if((more_icon[r] >> (31 - b)) & 1)
                        gint_vram[DWIDTH * (FR_Y + L + r) + FR_X + at_right(354) + b] = OS_WHITE;
    }
    m2_clip(0, FR_H - 1);
    int by = tops[rows] - scroll;
    if(by <= bot) {
        bopti_image_t const *bi = (editing < 0 && fsel == rows) ? &img_gt_buttons_draw
            : (editing < 0 && fsel == rows + 1) ? &img_gt_buttons_table : &img_gt_buttons;
        dimage(FR_X + at_right(240), FR_Y + by, bi);
    }
    os_status(&img_status_list);
    os_strip(23, (editing < 0 && fsel == -1) ? &img_gt_header_sel : &img_gt_header, OS_SPLIT);
    /* the list is clipped at row 191: row 192 stays white above the tabs */
    drect(FR_X, FR_Y + bot, FR_X + FR_W - 1, FR_Y + bot, OS_WHITE);
    os_tabs(&img_gt_tabs_func);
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
    /* BACK cancels: the row goes back to what it was (manual, "To edit a function") */
    expr_t *saved = m2_copy(fn[i].e, NULL, 0);
    bool cancelled = false;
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
        if(k == K_BACK || k == K_HOME) { cancelled = true; break; }
        keypad_type(&c, k);
    }
    if(cancelled && saved) { m2_free(fn[i].e); fn[i].e = saved; saved = NULL; }
    if(saved) m2_free(saved);
    editing_new = false;
    if(m2_empty(fn[i].e) && i == nfn - 1) { m2_free(fn[i].e); nfn--; }
    else if(!cancelled && fsel < NFUNC - 1) fsel = i + 1;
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

/* The y columns on show: up to 3 of the drawn functions from tleft */
static int table_funcs(int *out)
{
    int n = 0;
    for(int i = 0; i < nfn; i++) if(fn[i].on && !m2_empty(fn[i].e)) out[n++] = i;
    return n;
}

static void table_fill(void)
{
    ntx = 0;
    if(tstep == 0) return;
    double span = (tend - tstart) / tstep;
    if(span < 0) return;
    int n = (int)floor(span + 1e-9) + 1;
    if(n > NTABLE) n = NTABLE;
    for(int i = 0; i < n; i++) {
        double v = tstart + i * tstep;
        tx[i] = fabs(v) < 1e-9 * fabs(tstep) ? 0 : v;
    }
    ntx = n;
}

/* keep the selected cell on the screen */
static void table_view(void)
{
    int f[NFUNC], nf = table_funcs(f);
    if(trow >= ntx) trow = ntx ? ntx - 1 : 0;
    if(tcol > nf) tcol = nf;
    if(trow < ttop) ttop = trow;
    if(trow >= ttop + 4) ttop = trow - 3;
    if(ttop > ntx - 4) ttop = ntx - 4;
    if(ttop < 0) ttop = 0;
    if(tcol && tcol - 1 < tleft) tleft = tcol - 1;
    if(tcol - 1 >= tleft + 3) tleft = tcol - 3;
    if(tleft > nf - 3) tleft = nf - 3;
    if(tleft < 0) tleft = 0;
}

static void fn_label(int i);

/* Readouts over the graph (the menu font, with the same white shadow) */
static void readout(int x, int y, uint16_t c, char const *t)
{
    os_text(FR_X + x + 1, FR_Y + y + 1, OSF_MENU, OS_WHITE, t);
    os_text(FR_X + x, FR_Y + y, OSF_MENU, c, t);
}

static void table_screen(bool tabs)
{
    os_clear();
    os_status(&img_status_list);
    int f[NFUNC], nf = table_funcs(f);
    int cols[4], nc = 1;
    cols[0] = -1;
    for(int i = tleft; i < nf && nc < 4; i++) cols[nc++] = f[i];
    int selc = tcol ? tcol - tleft : 0;
    if(selc > 0 && selc < nc) fn_label(cols[selc]);
    for(int c = 0; c < nc; c++) {
        int x0 = 48 + 84 * c + FR_DR * c / 3, x1 = x0 + 71;
        uint16_t col = c ? colours[cols[c] % NCOL] : OS_BLACK;
        char h[8];
        if(c) snprintf(h, sizeof h, "\xE6\xF1%d", cols[c] + 1);
        else snprintf(h, sizeof h, "\x90");
        int w = os_text_width(OSF_MENU, h);
        os_text(FR_X + (x0 + x1 + (c ? -3 : -1) - w) / 2, FR_Y + 48, OSF_MENU, col, h);
        drect(FR_X + x0, FR_Y + 66, FR_X + x1, FR_Y + 66, 0x001f);
    }
    char big[40] = "";
    for(int r = 0; r < 4 && ttop + r < ntx; r++) {
        int ri = ttop + r, y = 78 + 24 * r;
        double x = tx[ri];
        for(int c = 0; c < nc; c++) {
            int x0 = 48 + 84 * c + FR_DR * c / 3, x1 = x0 + 71;
            bool s = (ri == trow && c == selc);
            char t[32];
            uint16_t col = c ? colours[cols[c] % NCOL] : OS_BLACK;
            bool ok = true;
            double v = c ? fval(cols[c], x, &ok) : x;
            if(ok) cell_text(v, t, sizeof t); else snprintf(t, sizeof t, "ERROR");
            if(s) {
                drect(FR_X + x0, FR_Y + y - 3, FR_X + x1, FR_Y + y + 17, col);
                col = OS_WHITE;
                if(ok) ev_num_text(v, 10, (char)0x87, big, sizeof big);
                else snprintf(big, sizeof big, "ERROR");
            }
            int w = os_text_width(OSF_MENU, t);
            os_text(FR_X + x1 + 1 - w, FR_Y + y, OSF_MENU, col, t);
        }
    }
    if(ntx > 0) {
        /* the matrix bracket: a serif only where the table begins or ends */
        int shown = ntx - ttop < 4 ? ntx - ttop : 4;
        int last = 78 + 24 * (shown - 1) + 12;
        drect(FR_X + 36, FR_Y + 78, FR_X + 36, FR_Y + last, 0x001f);
        int rb = FR_X + at_right(381);         /* the right bracket */
        drect(rb, FR_Y + 78, rb, FR_Y + last, 0x001f);
        if(ttop == 0) {
            drect(FR_X + 36, FR_Y + 78, FR_X + 42, FR_Y + 78, 0x001f);
            drect(rb - 6, FR_Y + 78, rb, FR_Y + 78, 0x001f);
        }
        if(ttop + 4 >= ntx) {
            drect(FR_X + 36, FR_Y + last, FR_X + 42, FR_Y + last, 0x001f);
            drect(rb - 6, FR_Y + last, rb, FR_Y + last, 0x001f);
        }
        /* the selected value in full, in the maths font */
        int cells = 0, len = 1;
        for(unsigned char const *q = (unsigned char const *)big; *q; q += len) { math_cell(q, &len); cells++; }
        os_text(FR_X + at_right(381) - 18 * cells, FR_Y + at_bottom(168), OSF_MATH, OS_BLACK, big);
    }
    if(tabs) os_tabs(&img_gt_tabs_table);
}

static void draw_table(void) { table_screen(true); }
static void draw_table_bare(void) { table_screen(false); }

/* A status bar with a prompt: the battery stays, the text starts at x 39 */
static void status_prompt(char const *text)
{
    drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    dsubimage(FR_X, FR_Y, &img_gt_status_select, 0, 0, 30, 23, DIMAGE_NONE);
    os_text(FR_X + 39, FR_Y + 3, OSF_MENU, OS_WHITE, text);
}

//--- Graph tab ------------------------------------------------------------------

/* The View Window's columns and rows: the OS's, centred in the frame */
#define GW 378
#define GH 186
#define GX0 at_mid_x(3)
#define GX1 (GX0 + GW)
#define GY0 at_mid_y(27)
#define GY1 (GY0 + GH)

/* What of the plane is drawn: the window, or with Full Screen everything
   from edge to edge below the status bar. The mapping (sx, sy) is the
   window's either way. */
#define PX0 (os_full_screen ? 0 : GX0)
#define PX1 (os_full_screen ? FR_W - 1 : GX1)
#define PY0 (os_full_screen ? 23 : GY0)
#define PY1 (os_full_screen ? FR_H - 1 : GY1)
/* Curves and pointers go in steps of 3 columns from GX0: the first and last
   sample that cover the plot, and the pointer's first and last column */
#define CX0 (os_full_screen ? GX0 - 9 : GX0)
#define CX1 (os_full_screen ? GX1 + 9 : GX1)
#define TX0 (os_full_screen ? GX0 - 9 : GX0)
#define TX1 (os_full_screen ? GX1 + 6 : GX1)
#define TABS_ROW at_bottom(193)         /* the tab bar's first row */

static int to_px(double v) { return !(v > -20000) ? -20000 : v > 20000 ? 20000 : (int)lround(v); }
static int sx(double x) { return GX0 + to_px((x - xmin) / (xmax - xmin) * (GX1 - GX0)); }
static int sy(double y) { return GY1 - to_px((y - ymin) / (ymax - ymin) * (GY1 - GY0)); }

/* the x of a column and the y of a row */
static double col_x(int col) { return xmin + (col - GX0) * (xmax - xmin) / (GX1 - GX0); }
static double row_y(int row) { return ymin + (GY1 - row) * (ymax - ymin) / (GY1 - GY0); }

static void clamp(int *v, int lo, int hi)
{
    if(*v < lo) *v = lo;
    if(*v > hi) *v = hi;
}

static void plot(int x, int y, uint16_t c)
{
    if(x >= 0 && x < FR_W && y >= 23 && y < FR_H)
        gint_vram[DWIDTH * (FR_Y + y) + FR_X + x] = c;
}

static void dot3(int x, int y, uint16_t c)
{
    /* thick lines stay inside the plot, columns 3..381 and rows 27..213
       (measured: at the bottom a dot centred below it is not drawn at all) */
    if(y > PY1) return;
    for(int dx = -1; dx <= 1; dx++) for(int dy = -1; dy <= 1; dy++)
        if(x + dx >= PX0 && x + dx <= PX1 && y + dy >= PY0 && y + dy <= PY1) plot(x + dx, y + dy, c);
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

/* The OS's graph line (measured, exact on y=x²-2x-3, sin x and 2x+1): the
   curve is sampled every third column from column 3, and the samples are
   joined by 3 px lines; where a line passes exactly between two pixels it
   takes the one nearer its first point */
static void curve_line(int x0, int y0, int x1, int y1, uint16_t c)
{
    int dx = abs(x1 - x0), dy = abs(y1 - y0), ix = x1 < x0 ? -1 : 1, iy = y1 < y0 ? -1 : 1;
    int n = dx > dy ? dx : dy, m = dx > dy ? dy : dx;
    dot3(x0, y0, c);
    for(int k = 1; k <= n; k++) {
        int j = (2 * k * m + n - 1) / (2 * n);
        if(dy >= dx) dot3(x0 + ix * j, y0 + iy * k, c);
        else dot3(x0 + ix * k, y0 + iy * j, c);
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
    int px = 0, py = 0;
    for(int x = CX0; x <= CX1; x += 3) {
        double v = y0 + m * (col_x(x) - x0);
        int y = sy(v);
        if(y < -400) y = -400;
        if(y > 600) y = 600;
        if(x > CX0) curve_line(px, py, x, y, c);
        px = x; py = y;
    }
}

static void cell_text(double v, char *out, int size);

/* "(x,y)" beside a pointer: each number cut to 6 characters (measured) */
static void coord_text(double x, double y, char *out, int size)
{
    char a[16], b[16];
    cell_text(x, a, sizeof a);
    cell_text(y, b, sizeof b);
    snprintf(out, size, "(%s,%s)", a, b);
}

static void draw_sketches(void)
{
    for(int i = 0; i < nsk; i++) {
        sketch_t const *s = &sk[i];
        if(s->kind == 1) seg3(sx(s->x), PY0, sx(s->x), PY1, SKETCH_COL);
        else if(s->kind == 2) seg3(PX0, sy(s->y), PX1, sy(s->y), SKETCH_COL);
        else line_through(s->x, s->y, s->m, SKETCH_COL);
    }
}

/* Tools > Graph Points (Joined): the table's rows on the graph (not yet
   measured against the OS) */
static void draw_points(void)
{
    for(int i = 0; i < nfn; i++) {
        if(!fn[i].on || m2_empty(fn[i].e)) continue;
        uint16_t c = colours[i % NCOL];
        int px = 0, py = 0;
        bool have = false;
        for(int r = 0; r < ntx; r++) {
            bool ok;
            double v = fval(i, tx[r], &ok);
            if(!ok || isnan(v) || fabs(v) > 1e6) { have = false; continue; }
            int x = sx(tx[r]), y = sy(v);
            if(y < -400) y = -400;
            if(y > 600) y = 600;
            if(have && points_mode == 2) seg3(px, py, x, y, c);
            for(int dy = -2; dy <= 2; dy++)
                for(int dx = -2; dx <= 2; dx++)
                    if(dx * dx + dy * dy <= 5) plot(x + dx, y + dy, c);
            px = x; py = y; have = true;
        }
    }
}

/* ∫dx's area */
static void set_window(double const *w);
static void shade_area(void)
{
    int c0 = sx(shade_lo), c1 = sx(shade_hi), ax = sy(0);
    for(int c = c0; c <= c1; c++) {
        bool o;
        double v = fval(shade_fn, col_x(c), &o);
        if(!o) continue;
        int to = ax;
        if(shade_fn2 >= 0) {
            double v2 = fval(shade_fn2, col_x(c), &o);
            if(!o) continue;
            to = sy(v2);
        }
        int y = sy(v), ya = y < to ? y : to, yb = y < to ? to : y;
        for(int r = ya; r <= yb; r++)
            if((c + r) & 1) plot(c, r, colours[shade_fn % NCOL]);
    }
}

static void guides(double x, double y)
{
    int gx = sx(x), gy = sy(y), ax0 = sx(0), ay0 = sy(0);
    for(int k = 3; k < abs(gy - ay0); k += 3) plot(gx, ay0 + (gy < ay0 ? -k : k), OS_BLACK);
    for(int k = 3; k < abs(gx - ax0); k += 3) plot(ax0 + (gx < ax0 ? -k : k), gy, OS_BLACK);
}

static void coord_text(double x, double y, char *out, int size);

/* How many multiples of scl lie in lo..hi, and the first (counted, so that a
   scale too small to step the values cannot hang the drawing) */
static int ticks_in(double lo, double hi, double scl, double *first)
{
    double k0 = ceil(lo / scl - 1e-9), n = floor(hi / scl + 1e-9) - k0 + 1;
    *first = k0;
    return n >= 1 && n <= 400 ? (int)n : 0;
}

/* Full Screen: keep a label w pixels wide (with its shadow) on the panel */
static int fit_x(int x, int w)
{
    if(!os_full_screen) return x;
    clamp(&x, 0, FR_W - 1 - w);
    return x;
}

/* A label right of the point at column cx, gap pixels off it; Full Screen
   puts it on the left where it would run off the panel */
static int beside(int cx, int gap, int w)
{
    if(os_full_screen && cx + gap + w > FR_W - 1) return fit_x(cx - gap - w, w);
    return fit_x(cx + gap, w);
}

/* A label on the graph: a white copy one pixel down and right, then black */
static void graph_label(int x, int y, char const *t)
{
    os_text(FR_X + x + 1, FR_Y + y + 1, OSF_SMALL, OS_WHITE, t);
    os_text(FR_X + x, FR_Y + y, OSF_SMALL, OS_BLACK, t);
}

#ifndef LABEL_NEG
#define LABEL_NEG ((char)0x87)
#endif
static void draw_graph(void)
{
    os_clear();
    os_status(&img_status_list);
    if(shade_fn >= 0) shade_area();
    double kx = (GX1 - GX0) / (xmax - xmin), ky = (GY1 - GY0) / (ymax - ymin);
    /* the values at the plot's edges (the window's own, or Full Screen's) */
    bool fs = os_full_screen;
    double vx0 = fs ? col_x(PX0) : xmin, vx1 = fs ? col_x(PX1) : xmax;
    double vy0 = fs ? row_y(PY1) : ymin, vy1 = fs ? row_y(PY0) : ymax;
    /* the last row of the plot that is not under the tab bar */
    int seen = no_tabs ? FR_H - 1 : TABS_ROW - 1;
    /* the cyan grid, when both scales' lines are well apart (measured: there
       after Zoom In and Zoom Box, not on the Standard or Auto windows) */
    double k0;
    int nt;
    if(xscl > 0 && yscl > 0 && xscl * kx >= 16 && yscl * ky >= 16) {
        nt = ticks_in(vx0, vx1, xscl, &k0);
        for(int i = 0; i < nt; i++)
            for(int y = PY0; y <= PY1; y++) plot(sx((k0 + i) * xscl), y, 0x07ff);
        nt = ticks_in(vy0, vy1, yscl, &k0);
        for(int i = 0; i < nt; i++)
            for(int x = PX0; x <= PX1; x++) plot(x, sy((k0 + i) * yscl), 0x07ff);
    }
    /* axes and ticks */
    int ax = sy(0), ay = sx(0);
    bool xon = ax >= PY0 && ax <= PY1, yon = ay >= PX0 && ay <= PX1;
    if(xon) for(int x = PX0; x <= PX1; x++) plot(x, ax, OS_BLACK);
    if(yon) for(int y = PY0; y <= PY1; y++) plot(ay, y, OS_BLACK);
    if(xscl > 0 && xscl * kx >= 4 && (xon || vy0 > 0)) {
        /* (with the axis below the screen the ticks sit on the bottom edge) */
        int base = xon ? ax - 1 : PY1;
        nt = ticks_in(vx0, vx1, xscl, &k0);
        for(int i = 0; i < nt; i++)
            for(int d = 0; d < 3; d++) plot(sx((k0 + i) * xscl), base - d, OS_BLACK);
    }
    if(yscl > 0 && yon && yscl * ky >= 4) {
        nt = ticks_in(vy0, vy1, yscl, &k0);
        for(int i = 0; i < nt; i++)
            for(int d = 1; d <= 3; d++) plot(ay + d, sy((k0 + i) * yscl), OS_BLACK);
    }
    /* labels in the small font, x below the axis centred on the tick, y left
       of the axis centred on it. Measured: where the ticks are close (x under
       24 px, y under 12) only the outermost one a margin inside each end is
       numbered, else every tick that fits; "x" and "y" at the axes' ends */
    static uint16_t const xl[9] = {0x6380,0xf780,0xb600,0x1e00,0x1c00,0x3c00,0x3680,0xf780,0xe300};
    static uint16_t const yl[12] = {0x38c0,0x3cc0,0x0cc0,0x1dc0,0x1980,0x1f80,0x0f80,0x0300,0x0300,
                                    0x6700,0x7e00,0x3c00};
    char t[24];
    if(xscl > 0 && xon) {
        bool dense = xscl * kx < 24;
        int m = dense ? 14 : 1;
        double k0 = ceil((vx0 + m / kx) / xscl - 1e-6), k1 = floor((vx1 - m / kx) / xscl + 1e-6);
        int n = k1 - k0 >= 0 && k1 - k0 < 200 ? (int)(k1 - k0) + 1 : 0;
        /* Full Screen: below the axis, or above it where there is no room
           left below (then none under the "x"); a number at a side edge is
           moved in to be whole, and dropped if that runs it into the one
           before */
        int ly = fs && ax + 3 + 10 > FR_H - 1 ? ax - 15 : ax + 3, last = -1000;
        for(int i = 0; i < n; i++) {
            double k = k0 + i;
            if(dense && i != 0 && i != n - 1) continue;
            if(fabs(k) < 0.5) continue;
            ev_num_text(k * xscl, 10, LABEL_NEG, t, sizeof t);
            int w = os_text_width(OSF_SMALL, t);
            int at = sx(k * xscl) - w / 2, lx = fit_x(at, w);
            if(fs && lx != at && lx < last + 2) continue;
            if(fs && ly < ax && lx + w >= at_right(373) - 1) continue;
            graph_label(lx, ly, t);
            last = lx + w;
        }
    }
    if(yscl > 0 && yon) {
        bool dense = yscl * ky < 12;
        int m = dense ? 5 : 1;
        double k0 = ceil((vy0 + m / ky) / yscl - 1e-6), k1 = floor((vy1 - m / ky) / yscl + 1e-6);
        int lasty = -1000;
        int n = k1 - k0 >= 0 && k1 - k0 < 200 ? (int)(k1 - k0) + 1 : 0;
        /* Full Screen: with the axis at the left edge, where the widest
           number does not fit left of it, they all go right of it */
        bool onright = false;
        for(int i = 0; fs && i < n; i++) {
            if(dense && i != 0 && i != n - 1) continue;
            ev_num_text((k1 - i) * yscl, 10, LABEL_NEG, t, sizeof t);
            if(ay - 1 - os_text_width(OSF_SMALL, t) < 0) onright = true;
        }
        for(int i = 0; i < n; i++) {
            double k = k1 - i;
            if(dense && i != 0 && i != n - 1) continue;
            if(fabs(k) < 0.5) continue;
            ev_num_text(k * yscl, 10, LABEL_NEG, t, sizeof t);
            int w = os_text_width(OSF_SMALL, t);
            int py = sy(k * yscl) - 4, lx = ay - 1 - w;
            if(fs) {
                /* a number at the top or bottom edge is moved in to be whole;
                   with the axis at the left edge the numbers go right of it */
                if(sy(k * yscl) > seen) continue;
                int at = py;
                clamp(&py, 23, seen - 10);
                if(py != at && py < lasty + 11) continue;
                if(onright && py < 40) continue;       /* the "y" is there */
                if(onright) lx = fit_x(ay + 5, w);
            }
            /* not over the origin's O */
            if(xon && py + 9 > ax + 6 && py < ax + 18) continue;
            if(fs || (py >= 23 && py < (no_tabs ? OS_H : 193))) {
                graph_label(lx, py, t);
                lasty = py;
            }
        }
    }
    /* the letters stay on the screen when their axis is off it; at the
       edges they keep the OS's distance from the frame's */
    {
        int lx = ax;
        clamp(&lx, 40, at_bottom(214));
        if(vy0 > 0) lx = at_bottom(no_tabs ? 214 : 192);
        for(int r = 0; r < 9; r++)
            for(int b = 0; b < 16; b++)
                if((xl[r] >> (15 - b)) & 1) plot(at_right(373) + b, lx - 13 + r, OS_BLACK);
        int ly = ay;
        clamp(&ly, 3, at_right(367));
        for(int r = 0; r < 12; r++)
            for(int b = 0; b < 16; b++)
                if((yl[r] >> (15 - b)) & 1) plot(ly + 4 + b, 27 + r, OS_BLACK);
    }
    /* the origin: the menu font's O below left of it (measured, Standard
       window); Full Screen: above the axis where there is no room below */
    if(xon && yon) readout(fit_x(ay - 14, 14), fs && ax + 22 > FR_H ? ax - 18 : ax + 4, OS_BLACK, "O");
    /* curves */
    if(points_mode) draw_points();
    else
    for(int pass = 0; pass < 2; pass++)       /* the highlighted graphs go on top */
    for(int i = 0; i < nfn; i++) {
        if(!fn[i].on || m2_empty(fn[i].e)) continue;
        if((i == hilite || i == hilite2) != pass) continue;
        int px = 0, py = 0;
        bool have = false;                    /* is there a sample to join to? */
        for(int x = CX0; x <= CX1; x += 3) {
            bool ok;
            double v = fval(i, col_x(x), &ok);
            if(!ok || isnan(v) || fabs(v) > 1e9) { have = false; continue; }
            double ry = GY1 - (v - ymin) / (ymax - ymin) * (GY1 - GY0);
            int y = ry < -2000 ? -2000 : ry > 2000 ? 2000 : (int)lround(ry);
            /* picked graphs are drawn in the inverse of the colour of the one
               being chosen (measured: blue gives yellow, red cyan, green magenta) */
            if(have) curve_line(px, py, x, y, i == hilite || i == hilite2 ? (uint16_t)~colours[hilite % NCOL]
                                                                          : colours[i % NCOL]);
            px = x; py = y; have = true;
        }
    }
    /* Trace and G-Solve: dotted lines from the point to both axes */
    if(guide_on) guides(guide_x, guide_y);
    draw_sketches();
    for(int i = 0; i < nmark; i++) {
        guides(mark_x[i], mark_y[i]);
        int cx = sx(mark_x[i]), cy = sy(mark_y[i]);
        static uint8_t const half[9] = { 2, 3, 4, 4, 4, 4, 4, 3, 2 };
        for(int r = 0; r < 9; r++)
            for(int d = -half[r]; d <= half[r]; d++) plot(cx + d, cy - 4 + r, 0xf800);
        char t[40];
        coord_text(mark_x[i], mark_y[i], t, sizeof t);
        int w = os_text_width(OSF_SMALL, t);
        graph_label(mark_left[i] ? fit_x(cx - 8 - w, w) : beside(cx, 8, w), cy + mark_dy[i], t);
    }
    if(!no_tabs) {
        drect(FR_X, FR_Y + TABS_ROW - 1, FR_X + FR_W - 1, FR_Y + TABS_ROW - 1, OS_WHITE);
        os_tabs(&img_gt_tabs_graph);
    }
}

static void full_peek_mark(void)
{
    for(int r = 0; r < FULL_PEEK_H; r++)
        for(int c = 0; c < FULL_PEEK_W; c++)
            if((full_peek[r * ((FULL_PEEK_W + 7) / 8) + c / 8] >> (7 - c % 8)) & 1)
                gint_vram[DWIDTH * (FR_Y + at_bottom(213) + r) + FR_X + at_right(332) + c] = OS_BLACK;
}

static void full_marks(void)
{
    for(int r = 0; r < FULL_ICON_H; r++)
        for(int c = 0; c < FULL_ICON_W; c++)
            gint_vram[DWIDTH * (FR_Y + 2 + r) + FR_X + at_right(320) + c] =
                (full_icon[r * ((FULL_ICON_W + 7) / 8) + c / 8] >> (7 - c % 8)) & 1 ? OS_BLACK : OS_WHITE;
    full_peek_mark();
}

static void graph_screen(void)
{
    if(!graph_full) { draw_graph(); return; }
    no_tabs = true;
    draw_graph();
    no_tabs = false;
    full_marks();
}

static void behind_graph(void) { graph_screen(); }

/* Behind a tool's popups: the graph without the tab bar or the status
   chevron, as it was when the tool was chosen (it is redrawn on leaving) */
static double held[6];
static void hold_graph(void)
{
    double w[6] = { xmin, xmax, xscl, ymin, ymax, yscl };
    memcpy(held, w, sizeof w);
}
static void behind_tool(void)
{
    double w[6] = { xmin, xmax, xscl, ymin, ymax, yscl };
    set_window(held);
    no_tabs = true;
    draw_graph();
    no_tabs = false;
    full_peek_mark();
    set_window(w);
}

/* Trace (measured, Standard window): the graph without the tab bar, the
   status bar "[OK]: Show coordinates", the function in its colour (menu
   font, one line) at (0, 24), a 19 x 19 magenta pointer on the point, the
   coordinates (4 digits, small font) at pointer + (9, 2), X= at (0, 198)
   and Y= at (192, 198) in the menu font. LEFT/RIGHT move 3 pixels; UP/DOWN
   change graph; BACK leaves. */
static uint32_t const pointer[19] = {0x01fc0,0x01fc0,0x018c0,0x018c0,0x018c0,0x018c0,0x7f8ff,0x7faff,0x60703,0x60f83,0x60703,0x7faff,0x7f8ff,0x018c0,0x018c0,0x018c0,0x018c0,0x01fc0,0x01fc0};

static uint16_t pointer_colour = 0xf81f;

static void draw_pointer(int cx, int cy)
{
    /* the pointer is opaque: white inside its outline */
    for(int r = 0; r < 19; r++) {
        int a = 0, z = 18;
        while(a < 18 && !((pointer[r] >> (18 - a)) & 1)) a++;
        while(z > a && !((pointer[r] >> (18 - z)) & 1)) z--;
        for(int b = a; b <= z; b++) plot(cx - 9 + b, cy - 9 + r, OS_WHITE);
    }
    for(int r = 0; r < 19; r++)
        for(int b = 0; b < 19; b++)
            if((pointer[r] >> (18 - b)) & 1) plot(cx - 9 + b, cy - 9 + r, pointer_colour);
}

static void fn_label_at(int i, int y);
static void fn_label(int i) { fn_label_at(i, 24); }

static void fn_label_at(int i, int y)
{
    char lin[96], t[110];
    m2_to_linear(fn[i].e, lin, sizeof lin);
    snprintf(t, sizeof t, "\xE6\xF1%d=%s", i + 1, lin);
    readout(0, y, colours[i % NCOL], t);
}

static bool ask_number(char const *label, double *v, int first, void (*under)(void));
static struct { int fi, col; double x; bool coords; } tr;

static void trace_screen(void)
{
    bool ok;
    double y = fval(tr.fi, tr.x, &ok);
    no_tabs = true;
    guide_on = ok;
    guide_x = tr.x;
    guide_y = y;
    draw_graph();
    guide_on = false;
    no_tabs = false;
    os_status(&img_gt_status_trace);
    fn_label(tr.fi);
    char xs[24], ys[24] = "", t[64];
    ev_num_text(tr.x, 10, (char)0x87, xs, sizeof xs);
    if(ok) {
        ev_num_text(y, 10, (char)0x87, ys, sizeof ys);
        int cx = sx(tr.x), cy = sy(y);
        draw_pointer(cx, cy);
        if(tr.coords) {
            coord_text(tr.x, y, t, sizeof t);
            graph_label(beside(cx, 9, os_text_width(OSF_SMALL, t)), cy + 2, t);
        }
    }
    snprintf(t, sizeof t, "X=%s", xs);
    readout(0, at_bottom(198), OS_BLACK, t);
    snprintf(t, sizeof t, "Y=%s", ys);
    readout(at_mid_x(192), at_bottom(198), OS_BLACK, t);
}

/* Trace: LEFT/RIGHT move 3 columns, UP/DOWN change graph, a number goes to
   that x, OK keeps the point with its coordinates, BACK leaves */
static void trace(void)
{
    tr.fi = 0;
    while(tr.fi < nfn && (!fn[tr.fi].on || m2_empty(fn[tr.fi].e))) tr.fi++;
    if(tr.fi >= nfn) return;
    tr.col = (GX0 + GX1) / 2;
    tr.x = col_x(tr.col);
    tr.coords = true;
    key_wait_release();
    while(1) {
        if(fabs(tr.x) < 1e-12 * (xmax - xmin)) tr.x = 0;
        trace_screen();
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_EXE || k == K_HOME) break;
        if(k == K_RIGHT || k == K_LEFT) {
            tr.col += k == K_RIGHT ? 3 : -3;
            clamp(&tr.col, TX0, TX1);
            tr.x = col_x(tr.col);
        }
        if(k == K_OK && nmark < NMARK) {
            bool ok;
            double y = fval(tr.fi, tr.x, &ok);
            if(ok) { mark_x[nmark] = tr.x; mark_y[nmark] = y; mark_left[nmark] = true; mark_dy[nmark] = -11; nmark++; }
        }
        if((k >= K_1 && k <= K_9) || k == K_0 || k == K_MINUS || k == K_DOT) {
            double v;
            if(ask_number("X:", &v, k, trace_screen)) {
                tr.x = v;
                tr.col = sx(v);
            }
        }
        if(k == K_DOWN || k == K_UP) {
            int d = k == K_DOWN ? 1 : nfn - 1;
            for(int s = 0; s < nfn; s++) {
                tr.fi = (tr.fi + d) % nfn;
                if(fn[tr.fi].on && !m2_empty(fn[tr.fi].e)) break;
            }
        }
    }
    graph_full = true;
}
static void behind_func(void) { draw_functions(NULL, -1); }

static double tmin = 0, tmax = 2 * M_PI, tpitch = M_PI / 50;
static double zoom_hist[8][6];
static int nzoom_hist;
/* Zoom Original goes back to the window as it was before the first zoom since
   the graph was drawn or the window was set */
static double orig[6];
static bool zoomed;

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

//--- Popups with values (View Window, Table Setting) -------------------------

/* Their button rows are pills (cut from the OS); the values are underlined */
static int pill_row;           /* the item popup_art draws, and which picture */
static uint8_t const *pill_off, *pill_on;
static int pill_x, pill_w;

static void pill_art(int i, int y, bool sel)
{
    if(i != pill_row) return;
    uint8_t const *b = sel ? pill_on : pill_off;
    int nb = (pill_w + 7) / 8;
    for(int r = 0; r < PILL_TABLE_OFF_H; r++)
        for(int c = 0; c < pill_w; c++) {
            bool black = (b[r * nb + c / 8] >> (7 - c % 8)) & 1;
            /* only the pill itself: the dotted line above it stays */
            int first = 0, last = pill_w - 1;
            while(first < pill_w && !((b[r * nb + first / 8] >> (7 - first % 8)) & 1)) first++;
            while(last > first && !((b[r * nb + last / 8] >> (7 - last % 8)) & 1)) last--;
            if(c >= first && c <= last)
                gint_vram[DWIDTH * (OS_Y + y - 3 + r) + OS_X + pill_x + c] = black ? OS_BLACK : OS_WHITE;
        }
}

static void pill_set(int row, bool draw)
{
    pill_row = row;
    pill_off = draw ? pill_draw_off : pill_table_off;
    pill_on = draw ? pill_draw_on : pill_table_on;
    pill_x = draw ? 286 : 209;
    pill_w = draw ? PILL_DRAW_ON_W : PILL_TABLE_ON_W;
}

/* The popup on show, so a dialog can be put over it */
static struct { char const *title; popitem_t const *it; int n, sel; void (*under)(void); } form;
static void behind_form(void)
{
    popup_art = pill_art;
    popup_draw(form.title, form.it, form.n, form.sel, form.under);
    popup_art = NULL;
}

static int form_run(char const *title, popitem_t const *it, int n, int sel, void (*under)(void))
{
    popup_art = pill_art;
    sel = popup_list(title, it, n, sel, under);
    popup_art = NULL;
    return sel;
}

/* A value as these popups write it: 8 digits, at most 8 decimals */
static void value_text(double v, char *out, int size)
{
    for(int sig = 8; sig > 0; sig--) {
        ev_num_text(v, sig, (char)0x87, out, size);
        char const *dot = strchr(out, '.');
        if(!dot || strchr(out, 'E') || strchr(out, 0x0F)) break;
        if(strlen(dot + 1) <= 8) break;
    }
}

/* Edit a value in the entry dialog over the form: OK on the row shows the
   old value with the cursor before it; a typed key (popup_typed) starts
   afresh. True if *v was given a new number. */
static bool form_edit(char const *label, double *v)
{
    int first = popup_typed;
    expr_t *e = m2_new(NULL, 0, false);
    if(first < 0) {
        cursor_t c = { e, 0 };
        char old[24];
        value_text(*v, old, sizeof old);
        m2_insert_string(&c, old);
        first = -2;
    }
    bool ok;
    while((ok = popup_input(label, e, behind_form, first))) {
        char ascii[128];
        double val;
        m2_to_ascii(e, ascii, sizeof ascii);
        /* a (-) sign straight after a digit is an error, as on the OS */
        bool bad = false;
        for(char const *p = ascii; *p; p++)
            if(*p == '~' && p > ascii && ((p[-1] >= '0' && p[-1] <= '9') || p[-1] == '.')) bad = true;
        if(!bad && ev_value(ascii, &val)) { *v = val; break; }
        popup_message("Syntax ERROR", NULL, behind_form);
        first = -1;          /* back to what was typed */
    }
    m2_free(e);
    return ok;
}

/* View Window (measured): [Draw], Pre-set Windows >, x Minimum, x Maximum,
   x Scale, x Dot Value, y Minimum, y Maximum, y Scale, T,θ Minimum/Maximum/
   Pitch. The Draw button is there when the popup opens on the way to the
   graph, not from the graph's own Tools. True if Draw was pressed. */
static bool view_window(void (*under)(void), bool with_draw)
{
    static char v[10][24];
    int sel = 0, d = with_draw ? 1 : 0;
    while(1) {
        double dot = (xmax - xmin) / (GX1 - GX0);
        double vv[10] = { xmin, xmax, xscl, dot, ymin, ymax, yscl, tmin, tmax, tpitch };
        for(int q = 0; q < 10; q++) value_text(vv[q], v[q], 24);
        static char const *const names[10] = { "\x90 Minimum", "\x90 Maximum", "\x90 Scale",
            "\x90 Dot Value", "\xE6\xF0 Minimum", "\xE6\xF0 Maximum", "\xE6\xF0 Scale",
            "T,\xE6\x47 Minimum", "T,\xE6\x47 Maximum", "T,\xE6\x47 Pitch" };
        static popitem_t it[12];
        int n = 0;
        if(with_draw) it[n++] = (popitem_t){ "", NULL, POP_PILL };
        it[n++] = (popitem_t){ "Pre-set Windows", NULL, POP_CHEVRON };
        for(int q = 0; q < 10; q++) it[n++] = (popitem_t){ names[q], v[q], POP_VALUE };
        pill_set(with_draw ? 0 : -1, true);
        sel = form_run("View Window", it, n, sel, under);
        if(sel < 0) return false;
        form.title = "View Window"; form.it = it; form.n = n; form.sel = popup_from; form.under = under;
        if(with_draw && sel == 0) return true;
        if(sel == d) {
            static popitem_t const pre[4] = { { "Initialize", NULL, 0 }, { "Trigonometric", NULL, 0 },
                                             { "Standard", NULL, 0 }, { "Square", NULL, POP_CHEVRON } };
            int p = popup_list("View Window > Pre-set Windows", pre, 4, 0, under);
            if(p >= 0) push_window();
            if(p == 0) { xmin = -6.3; xmax = 6.3; xscl = 1; ymin = -3.1; ymax = 3.1; yscl = 1; }
            if(p == 1) { xmin = -3 * M_PI; xmax = 3 * M_PI; xscl = M_PI / 2; ymin = -1.6; ymax = 1.6; yscl = 0.5; }
            if(p == 2) { xmin = -10; xmax = 10; xscl = 1; ymin = -10; ymax = 10; yscl = 1; }
            if(p == 3) {
                double c = (ymin + ymax) / 2, h = (xmax - xmin) * (GY1 - GY0) / (GX1 - GX0) / 2;
                ymin = c - h; ymax = c + h;
            }
            if(p >= 0) { sel = 0; zoomed = false; }        /* back on the first row, Draw */
            continue;
        }
        int q = sel - d - 1;
        double *dst[10] = { &xmin, &xmax, &xscl, &dot, &ymin, &ymax, &yscl, &tmin, &tmax, &tpitch };
        char label[32];
        snprintf(label, sizeof label, "%s:", names[q]);
        double w[6] = { xmin, xmax, xscl, ymin, ymax, yscl };
        double val = *dst[q];
        if(form_edit(label, &val)) {
            push_window();
            zoomed = false;
            if(q == 3) { double cx = (xmin + xmax) / 2; if(val > 0) { xmin = cx - val * (GX1 - GX0) / 2; xmax = cx + val * (GX1 - GX0) / 2; } }
            else *dst[q] = val;
            /* (the ends may cross while both are being typed) */
            if(xmax == xmin || ymax == ymin) set_window(w);
            if(sel < n - 1) sel++;
        }
    }
}


/* Zoom (Tools > Zoom): In/Out by the factors (2, 2) about the centre, Auto
   (y range from the graphs over the x range), Square, Integer (1 per dot),
   Round (dot 0.1), Original (as first drawn), Previous. */
static double zfx = 2, zfy = 2;
static void behind_graph(void);
static void draw_pointer(int cx, int cy);
static void fn_label(int i);

/* "Select center position" (Zoom In/Out, measured): trace-like pointer on
   the first graph, X=/Y= readout, IN/OUT at the bottom right; OK picks */
static char const *pick_status = "Select center position";
static int pick_col, pick_row;     /* where the pointer was left */
static bool box_on;                /* Zoom Box: a box from (box_col, box_row) */
static int box_col, box_row;
static double box_x, box_y;
static bool pick_center(char const *what, double *px, double *py)
{
    /* a free pointer from the middle of the window (measured: X=0 Y=0 on the
       Standard window); arrows move it 3 px */
    int col = (GX0 + GX1) / 2, row = sy((ymin + ymax) / 2);
    if(box_on) { col = box_col; row = box_row; }
    key_wait_release();
    while(1) {
        double x = col_x(col);
        double y = row_y(row);
        if(fabs(x) < 1e-12 * (xmax - xmin)) x = 0;
        if(fabs(y) < 1e-12 * (ymax - ymin)) y = 0;
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        status_prompt(pick_status);
        if(box_on) {
            int x0 = box_col < col ? box_col : col, x1 = box_col < col ? col : box_col;
            int y0 = box_row < row ? box_row : row, y1 = box_row < row ? row : box_row;
            for(int x = x0 - 1; x <= x1 + 1; x++) for(int d = -1; d <= 0; d++) { plot(x, y0 + d, 0xf81f); plot(x, y1 - d, 0xf81f); }
            for(int y = y0 - 1; y <= y1 + 1; y++) for(int d = -1; d <= 0; d++) { plot(x0 + d, y, 0xf81f); plot(x1 - d, y, 0xf81f); }
        }
        draw_pointer(col, row);
        char t[48], a[24];
        ev_num_text(x, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "X=%s", a);
        readout(0, at_bottom(198), OS_BLACK, t);
        ev_num_text(y, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "Y=%s", a);
        readout(at_mid_x(192), at_bottom(198), OS_BLACK, t);
        int w = os_text_width(OSF_MENU, what);
        readout(at_right(379) - w, at_bottom(174), OS_BLACK, what);
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME) return false;
        if(k == K_OK || k == K_EXE) { *px = x; *py = y; pick_col = col; pick_row = row; return true; }
        if(k == K_RIGHT) col += 3;
        if(k == K_LEFT) col -= 3;
        if(k == K_UP) row -= 3;
        if(k == K_DOWN) row += 3;
        clamp(&col, TX0, TX1);
        clamp(&row, PY0, PY1);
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
        guide_on = ok;
        guide_x = x;
        guide_y = y;
        draw_graph();
        guide_on = false;
        no_tabs = false;
        status_prompt("Select run position");
        fn_label(fi);
        char t[48], a[24];
        char const *what = normal ? "Normal" : "Tangent";
        os_text(FR_X + at_right(379) - os_text_width(OSF_MENU, what), FR_Y + at_bottom(150), OSF_MENU, OS_BLACK, what);
        ev_num_text(x, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "X=%s", a);
        readout(0, at_bottom(198), OS_BLACK, t);
        if(ok) ev_num_text(y, 10, (char)0x87, a, sizeof a); else a[0] = 0;
        snprintf(t, sizeof t, "Y=%s", a);
        readout(at_mid_x(192), at_bottom(198), OS_BLACK, t);
        if(ok) {      /* over the readouts (measured) */
            if(normal && m == 0) seg3(col, PY0, col, PY1, SKETCH_COL);
            else line_through(x, y, normal ? -1 / m : m, SKETCH_COL);
            pointer_colour = 0x07e0;
            draw_pointer(col, sy(y));
            pointer_colour = 0xf81f;
        }
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME) break;
        if(k == K_RIGHT) col += 3;
        if(k == K_LEFT) col -= 3;
        if((k == K_OK || k == K_EXE) && ok && nsk < 24) {
            if(normal && m == 0) sk[nsk++] = (sketch_t){ 1, x, y, 0 };
            else sk[nsk++] = (sketch_t){ 0, x, y, normal ? -1 / m : m };
            if(nmark < NMARK) {
                /* right and above; left and below if that would sit on an
                   earlier label */
                bool over = false;
                for(int i = 0; i < nmark; i++)
                    if(abs(sx(mark_x[i]) - sx(x)) < 40 && abs(sy(mark_y[i]) - sy(y)) < 12) over = true;
                mark_x[nmark] = x; mark_y[nmark] = y;
                mark_left[nmark] = over; mark_dy[nmark] = over ? 2 : -11;
                nmark++;
            }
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

/* Zoom Box: two corners picked with the pointer, the box drawn from the first */
static void zoom_box(void)
{
    double x0, y0, x1, y1;
    pick_status = "Select range start point";
    bool ok = pick_center("BOX", &x0, &y0);
    if(ok) {
        pick_status = "Select range end point";
        box_on = true;
        box_x = x0; box_y = y0;
        box_col = pick_col; box_row = pick_row;
        ok = pick_center("BOX", &x1, &y1);
        box_on = false;
    }
    pick_status = "Select center position";
    if(!ok || x0 == x1 || y0 == y1) return;
    push_window();
    zoomed = true;
    xmin = x0 < x1 ? x0 : x1; xmax = x0 < x1 ? x1 : x0;
    ymin = y0 < y1 ? y0 : y1; ymax = y0 < y1 ? y1 : y0;
}

/* Zoom In/Out Factors (measured): two value rows in the popup */
static void zoom_factors(void)
{
    int sel = 0;
    while(1) {
        static char v[2][24];
        static popitem_t it[2];
        value_text(zfx, v[0], 24);
        value_text(zfy, v[1], 24);
        it[0] = (popitem_t){ "X factor", v[0], POP_VALUE };
        it[1] = (popitem_t){ "Y factor", v[1], POP_VALUE };
        pill_set(-1, false);
        sel = form_run("Zoom In/Out Factors", it, 2, sel, behind_tool);
        if(sel < 0) return;
        form.title = "Zoom In/Out Factors"; form.it = it; form.n = 2; form.sel = popup_from; form.under = behind_tool;
        double val = sel ? zfy : zfx;
        if(form_edit(sel ? "Y factor:" : "X factor:", &val) && val > 0) {
            if(sel) zfy = val;
            else zfx = val;
            if(sel < 1) sel++;
        }
    }
}

/* 1, 2 or 5 times a power of ten, at most v */
static double nice_scale(double v)
{
    if(!(v > 0)) return 1;
    double p = pow(10, floor(log10(v) + 1e-9));
    return v >= 5 * p * (1 - 1e-9) ? 5 * p : v >= 2 * p * (1 - 1e-9) ? 2 * p : p;
}

static double round_to(double v, double unit) { return round(v / unit) * unit; }

/* Zoom Square and Zoom Round open the scales up when the ticks would crowd
   (measured: 5 became 10 at 7 px a tick) */
static void open_scales(void)
{
    for(int i = 0; i < 20 && xscl > 0 && xscl * (GX1 - GX0) / (xmax - xmin) < 9; i++) xscl = nice_scale(xscl * 2.5);
    for(int i = 0; i < 20 && yscl > 0 && yscl * (GY1 - GY0) / (ymax - ymin) < 9; i++) yscl = nice_scale(yscl * 2.5);
}

/* Zoom (items as listed): 0 Auto, 1 Box, 2 In, 3 Out, 4 Square, 5 Integer,
   6 Round, 7 Original, 8 In/Out Factors, 9 Previous */
static void zoom(int z)
{
    double cx = (xmin + xmax) / 2, cy = (ymin + ymax) / 2;
    double hx = (xmax - xmin) / 2, hy = (ymax - ymin) / 2;
    if(z == 9) { if(nzoom_hist) set_window(zoom_hist[--nzoom_hist]); return; }
    if(z == 7) { if(zoomed) { push_window(); set_window(orig); zoomed = false; } return; }
    if(!zoomed && z <= 6) {
        double w[6] = { xmin, xmax, xscl, ymin, ymax, yscl };
        memcpy(orig, w, sizeof w);
    }
    if(z == 8) { zoom_factors(); return; }
    if(z == 1) { zoom_box(); return; }
    if(z == 2 || z == 3 || z == 5) {
        double px, py;
        if(!pick_center(z == 2 ? "IN" : z == 3 ? "OUT" : "INTEGER", &px, &py)) return;
        cx = px; cy = py;
    }
    if(z == 0) {
        /* the x range stays; y runs exactly from the lowest value to the highest */
        double lo = 1e300, hi = -1e300;
        for(int i = 0; i < nfn; i++) {
            if(!fn[i].on || m2_empty(fn[i].e)) continue;
            for(int x = GX0; x <= GX1; x++) {
                bool ok;
                double v = fval(i, xmin + (x - GX0) * (xmax - xmin) / (GX1 - GX0), &ok);
                if(ok && !isnan(v) && fabs(v) < 1e50) { if(v < lo) lo = v; if(v > hi) hi = v; }
            }
        }
        if(lo > hi) return;
        zoomed = true;
        push_window();
        if(lo == hi) { lo -= 1; hi += 1; }
        ymin = lo; ymax = hi;
        xscl = nice_scale((xmax - xmin) / 4);
        yscl = nice_scale((ymax - ymin) / 12);
        return;
    }
    zoomed = true;
    push_window();
    if(z == 6) {
        /* the dots rounded to 2 digits; the left and bottom edges stay, written
           to as many decimals (measured: gives -138.19 and 0.73 from Square) */
        double *lo[2] = { &xmin, &ymin }, *hi[2] = { &xmax, &ymax };
        int n[2] = { GX1 - GX0, GY1 - GY0 };
        for(int a = 0; a < 2; a++) {
            double d = (*hi[a] - *lo[a]) / n[a];
            double unit = pow(10, floor(log10(d) + 1e-9) - 1);
            d = round_to(d, unit);
            *lo[a] = round_to(*lo[a], unit);
            *hi[a] = *lo[a] + n[a] * d;
        }
        open_scales();
        return;
    }
    switch(z) {
    case 2: hx /= zfx; hy /= zfy; break;
    case 3: hx *= zfx; hy *= zfy; break;
    case 4:       /* equal dots: the narrower axis is widened */
        if(hx / (GX1 - GX0) > hy / (GY1 - GY0)) hy = hx * (GY1 - GY0) / (GX1 - GX0);
        else hx = hy * (GX1 - GX0) / (GY1 - GY0);
        break;
    case 5: hx = (GX1 - GX0) / 2.0; hy = (GY1 - GY0) / 2.0; cx = round(cx); cy = round(cy);
        xscl = yscl = 10; break;
    default: nzoom_hist--; return;
    }
    xmin = cx - hx; xmax = cx + hx; ymin = cy - hy; ymax = cy + hy;
    if(z == 4) open_scales();
}


static void behind_modify(void)     /* (measured: no peek mark here) */
{
    no_tabs = true;
    draw_graph();
    no_tabs = false;
}

/* Tools > Pan (measured: "Select grab location", the arrow starting at the
   middle, moving 3 px a press). OK takes hold: the arrows then drag the graph
   with the pointer, and OK lets go (the second prompt is not measured) */
static void pan(void)
{
    static uint16_t const arrow[24] = { 0x8000,0xc000,0xe000,0xf000,0xf800,0xfc00,0xfe00,0xff00,0xff80,
        0xffc0,0xffe0,0xfff0,0xfff8,0xfff0,0xffc0,0xff00,0xff80,0xf380,0xc1c0,0x01c0,0x00e0,0x00e0,0x0070,0x0060 };
    int col = (GX0 + GX1) / 2, row = (GY0 + GY1) / 2;
    bool grabbed = false;
    key_wait_release();
    while(1) {
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        status_prompt(grabbed ? "Select release location" : "Select grab location");
        for(int r = 0; r < 24; r++)
            for(int b = 0; b < 16; b++)
                if((arrow[r] >> (15 - b)) & 1) plot(col + b, row + r, 0xf81f);
        readout(at_right(379) - os_text_width(OSF_MENU, "PAN"), at_bottom(174), OS_BLACK, "PAN");
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME) return;
        if(k == K_OK || k == K_EXE) { grabbed = !grabbed; continue; }
        int dx = k == K_RIGHT ? 3 : k == K_LEFT ? -3 : 0;
        int dy = k == K_DOWN ? 3 : k == K_UP ? -3 : 0;
        col += dx; row += dy;
        clamp(&col, TX0, TX1);
        clamp(&row, PY0, PY1);
        if(grabbed) {
            double ux = (xmax - xmin) / (GX1 - GX0), uy = (ymax - ymin) / (GY1 - GY0);
            xmin -= dx * ux; xmax -= dx * ux;
            ymin += dy * uy; ymax += dy * uy;
        }
    }
}


//--- G-Solve --------------------------------------------------------------------

/* Measured (Root): selecting a graph shows "[↑]/[↓]: Select graph" with the
   graph in yellow and the function label; OK finds the first result from
   the left; the result name (ROOT, MAX...) is right-aligned to x 378 at
   y 174 (menu font); the readout as in Trace; coordinates appear on OK. */
static int picked;              /* the graph last picked, for dialogs over it */
static void behind_pick(void)
{
    no_tabs = true;
    draw_graph();
    no_tabs = false;
    os_status(&img_gt_status_select);
}

static void integral_text(int x, int y, char const *t);
static int integral_width(char const *t);

static int pick_graph(int start, char const *what, char const *prompt, int other)
{
    int fi = start;
    while(1) {
        hilite = fi;
        hilite2 = other;
        no_tabs = true;
        draw_graph();
        no_tabs = false;
        hilite = hilite2 = -1;
        os_status(&img_gt_status_select);
        if(prompt) {
            status_prompt(prompt);
        }
        fn_label(fi);
        if(what[0] == '\xe6') integral_text(at_right(379) - integral_width(what), at_bottom(174), what);
        else os_text(FR_X + at_right(379) - os_text_width(OSF_MENU, what), FR_Y + at_bottom(174), OSF_MENU, OS_BLACK, what);
        dupdate();
        int k = key_wait();
        if(k == K_OK || k == K_EXE) { picked = fi; return fi; }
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

static int next_graph(int fi)
{
    for(int s = 0; s < nfn; s++) {
        fi = (fi + 1) % nfn;
        if(fn[fi].on && !m2_empty(fn[fi].e)) break;
    }
    return fi;
}

/* The second graph of two: OK on the first one again starts over */
static int pick_second(int first, char const *what)
{
    int fb;
    do fb = pick_graph(next_graph(first), what, "Select second graph", first);
    while(fb == first && next_graph(first) != first);
    return fb == first ? -1 : fb;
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
    static double gx_[GW + 1];
    static bool ok_[GW + 1];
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

/* G-Solve's coordinates go right of the pointer: level with it for a rising
   curve, above a falling one or a maximum, below a minimum; if that would
   cross an axis (or leave the screen), left of the pointer and below
   (fits the seven measured results) */
static void place_coords(int fi, double x, int col, int cy, char const *t)
{
    bool o1, o2, o3;
    double h = (xmax - xmin) / (GX1 - GX0);
    double l = fval(fi, x - h, &o1), m = fval(fi, x, &o2), r = fval(fi, x + h, &o3);
    double slope = (r - l) / (2 * h);
    int dy = slope > 1e-6 ? -5 : slope < -1e-6 ? -11 : (l + r - 2 * m > 0 ? 2 : -11);
    int w = os_text_width(OSF_SMALL, t), tx = col + 8, ty = cy + dy;
    bool clash = tx + w > PX1 + 1 || (sy(0) >= ty && sy(0) < ty + 10)
        || (sx(0) >= tx && sx(0) < tx + w);
    if(clash) { tx = col - 8 - w; ty = cy + 2; }
    graph_label(fit_x(tx, w), ty, t);
}

static void show_result(int fi, double x, double y, bool coords, char const *what)
{
    no_tabs = true;
    guide_on = true;
    guide_x = x;
    guide_y = y;
    draw_graph();
    guide_on = false;
    no_tabs = false;
    os_status(&img_gt_status_trace);
    fn_label(fi);
    if(label2 >= 0) fn_label_at(label2, 43);
    int col = sx(x), cy = sy(y);
    draw_pointer(col, cy);
    char xs[24], ys[24], t[64];
    if(coords) {
        coord_text(x, y, t, sizeof t);
        place_coords(fi, x, col, cy, t);
        draw_pointer(col, cy);      /* over the label's first column */
    }
    int w = os_text_width(OSF_MENU, what);
    readout(at_right(379) - w, at_bottom(174), OS_BLACK, what);
    ev_num_text(x, 10, (char)0x87, xs, sizeof xs);
    ev_num_text(y, 10, (char)0x87, ys, sizeof ys);
    snprintf(t, sizeof t, "X=%s", xs);
    readout(0, at_bottom(198), OS_BLACK, t);
    snprintf(t, sizeof t, "Y=%s", ys);
    readout(at_mid_x(192), at_bottom(198), OS_BLACK, t);
    dupdate();
}

/* Ask for a number in the entry dialog; false if cancelled or not a number */
static bool ask_number(char const *label, double *v, int first, void (*under)(void))
{
    expr_t *e = m2_new(NULL, 0, false);
    bool ok = popup_input(label, e, under, first);
    if(ok) {
        char ascii[128];
        m2_to_ascii(e, ascii, sizeof ascii);
        ok = ev_value(ascii, v);
    }
    m2_free(e);
    return ok;
}

/* ∫dx is written with the maths italic x (measured) */
#define INTDX "\xe6\xbb" "d\x90"
static int integral_width(char const *t) { return os_text_width(OSF_MENU, t); }
static void integral_text(int x, int y, char const *t) { readout(x, y, OS_BLACK, t); }

static double simpson(int fi, double lo, double hi, bool *ok)
{
    int N = 600;
    double h = (hi - lo) / N, sum = 0;
    *ok = true;
    for(int i = 0; i <= N; i++) {
        bool o;
        double v = fval(fi, lo + i * h, &o);
        if(!o) { *ok = false; return 0; }
        sum += v * (i == 0 || i == N ? 1 : (i & 1) ? 4 : 2);
    }
    return sum * h / 3;
}

/* 8 digits, cut (Casio: -32/3 shows -10.666666) */
static void area_text(double r, bool ok, char *a, int size)
{
    if(!ok) { snprintf(a, size, "?"); return; }
    if(fabs(r) < 1e-12) r = 0;
    double sc = pow(10, 7 - (int)floor(log10(fabs(r) > 0 ? fabs(r) : 1)));
    r = trunc(r * sc + (r < 0 ? -1e-4 : 1e-4)) / sc;
    ev_num_text(r, 8, (char)0x87, a, size);
}

/* The bound-picking screen: bound 0 is a, 1 is b (the line stays at a) */
static struct { int fi, stage, col; double a, x; bool typing; } ig;

static void integral_screen(void)
{
    bool ok;
    double y = fval(ig.fi, ig.x, &ok);
    no_tabs = true;
    draw_graph();
    no_tabs = false;
    if(ig.stage) {
        int la = sx(ig.a);
        for(int r = PY0; r <= PY1; r++) for(int d = -1; d <= 1; d++) plot(la + d, r, 0x07e0);
    }
    else
        for(int r = PY0; r <= PY1; r++)
            if((r - (GY0 - 1) + 9) % 9 < 6) for(int d = -1; d <= 1; d++) plot(sx(ig.x) + d, r, 0x07e0);
    status_prompt(ig.stage ? "Select upper bound" : "Select lower bound");
    fn_label(ig.fi);
    if(ok) draw_pointer(sx(ig.x), sy(y));
    char t[48], v[24];
    if(ig.stage) {
        ev_num_text(ig.a, 10, (char)0x87, v, sizeof v); snprintf(t, sizeof t, "a=%s", v);
        readout(0, at_bottom(174), OS_BLACK, t);
        ev_num_text(ig.x, 10, (char)0x87, v, sizeof v); snprintf(t, sizeof t, "b=%s", v);
        readout(at_mid_x(192), at_bottom(174), OS_BLACK, t);
        bool oi = true;
        double area = simpson(ig.fi, ig.a, ig.x, &oi);
        if(ig.typing) v[0] = 0; else area_text(area, oi, v, sizeof v);
        snprintf(t, sizeof t, INTDX "=%s", v);
        integral_text(0, at_bottom(198), t);
    }
    else {
        ev_num_text(ig.x, 10, (char)0x87, v, sizeof v); snprintf(t, sizeof t, "X=%s", v);
        readout(0, at_bottom(198), OS_BLACK, t);
    }
    if(ok) { ev_num_text(y, 10, (char)0x87, v, sizeof v); snprintf(t, sizeof t, "Y=%s", v);
             readout(at_mid_x(192), at_bottom(198), OS_BLACK, t); }
    integral_text(at_right(379) - integral_width(INTDX), at_bottom(174), INTDX);
}

/* The result: the area shaded, LOWER=, UPPER= and ∫dx=. With a second graph
   (Intersection) the area between the two */
static void integral_of(int fi, int fb, double lo, double hi)
{
    bool ok, ok2 = true;
    double area = simpson(fi, lo, hi, &ok);
    if(fb >= 0) area -= simpson(fb, lo, hi, &ok2);
    ok = ok && ok2;
    key_wait_release();
    while(1) {
        no_tabs = true;
        shade_fn = fi;
        shade_fn2 = fb;
        shade_lo = lo < hi ? lo : hi;
        shade_hi = lo < hi ? hi : lo;
        draw_graph();
        shade_fn = shade_fn2 = -1;
        no_tabs = false;
        os_status(&img_status_list);
        char t[48], a[24];
        ev_num_text(lo, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "LOWER=%s", a);
        readout(0, at_bottom(174), OS_BLACK, t);
        ev_num_text(hi, 10, (char)0x87, a, sizeof a); snprintf(t, sizeof t, "UPPER=%s", a);
        readout(at_mid_x(192), at_bottom(174), OS_BLACK, t);
        area_text(area, ok, a, sizeof a);
        snprintf(t, sizeof t, INTDX "=%s", a);
        integral_text(0, at_bottom(198), t);
        dupdate();
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME || k == K_EXE) return;
    }
}

/* ∫dx (measured): bounds picked like Trace ("Select lower bound") or typed;
   the area between the graph and the x-axis shaded as a checkerboard in the
   graph's colour, under the axes; LOWER= at (0, 174), UPPER= at (192, 174),
   ∫dx= at (0, 198) with 8 digits */
static void integral(int fi)
{
    double b[2];
    ig.fi = fi;
    ig.col = (GX0 + GX1) / 2;
    for(int s = 0; s < 2; s++) {
        ig.stage = s;
        ig.x = s ? b[0] : col_x(ig.col);
        if(s) { ig.a = b[0]; ig.col = sx(b[0]); }
        while(1) {
            if(fabs(ig.x) < 1e-12 * (xmax - xmin)) ig.x = 0;
            ig.typing = false;
            integral_screen();
            dupdate();
            int k = key_wait();
            if(k == K_BACK || k == K_AC || k == K_HOME) return;
            if(k == K_RIGHT || k == K_LEFT) {
                ig.col += k == K_RIGHT ? 3 : -3;
                clamp(&ig.col, TX0, TX1);
                ig.x = col_x(ig.col);
            }
            if(k == K_EXE || k == K_OK) { b[s] = ig.x; break; }
            if((k >= K_1 && k <= K_9) || k == K_0 || k == K_MINUS || k == K_DOT) {
                double v;
                ig.typing = true;
                if(ask_number(s ? "Upper Bound:" : "Lower Bound:", &v, k, integral_screen)) { b[s] = v; break; }
            }
        }
    }
    integral_of(fi, -1, b[0], b[1]);
}

/* ∫dx Root, Intersection and Mixed (measured): the bounds are picked among
   the roots and/or intersections, LEFT/RIGHT stepping through them; a dashed
   green line follows the pointer for the lower bound, a solid one stays there
   while the upper is picked. Mixed's value after two good bounds has not been
   measured: it integrates the first graph. */
#define NBOUND 64
static struct { double x; uint8_t mask; } bnd[NBOUND];     /* mask: graph a 1, b 2 */
static int nbnd;
static struct { int kind, fa, fb, stage, at; double a; } iv;

static void add_bounds(int a, int b, uint8_t mask)
{
    double z[NBOUND];
    int n = find_zeros(a, b, 0, z, NBOUND);
    for(int i = 0; i < n; i++) {
        int j = 0;
        while(j < nbnd && bnd[j].x < z[i] - 1e-6) j++;
        if(j < nbnd && fabs(bnd[j].x - z[i]) <= 1e-6) { bnd[j].mask |= mask; continue; }
        if(nbnd == NBOUND) return;
        memmove(bnd + j + 1, bnd + j, (nbnd - j) * sizeof *bnd);
        bnd[j].x = z[i];
        bnd[j].mask = mask;
        nbnd++;
    }
}

static char const *const ivname[4] = { "", "\xe6\xbb" "d\x90 ROOT", "\xe6\xbb" "d\x90 ISECT",
                                       "\xe6\xbb" "d\x90 MIXED" };

static bool iv_quiet;              /* behind the error message: no pointer */
static void bound_screen(void)
{
    double x = bnd[iv.at].x;
    int mask = bnd[iv.at].mask, g = mask & 1 ? iv.fa : iv.fb;
    bool ok;
    double y = fval(g, x, &ok);
    if(fabs(y) < 1e-10) y = 0;
    no_tabs = true;
    draw_graph();
    no_tabs = false;
    status_prompt(iv.stage ? "Select upper bound" : "Select lower bound");
    int ly = 24;
    if(mask & 1) { fn_label_at(iv.fa, ly); ly += 19; }
    if(mask & 2) fn_label_at(iv.fb, ly);
    char t[48], v[24];
    ev_num_text(x, 10, (char)0x87, v, sizeof v); snprintf(t, sizeof t, "X=%s", v);
    readout(0, at_bottom(198), OS_BLACK, t);
    ev_num_text(y, 10, (char)0x87, v, sizeof v); snprintf(t, sizeof t, "Y=%s", v);
    readout(at_mid_x(192), at_bottom(198), OS_BLACK, t);
    /* the bound's line goes over the readouts, under the pointer */
    int lx = sx(iv.stage ? iv.a : x);
    for(int r = PY0; r <= PY1; r++)
        if(iv.stage || (r - (GY0 - 1) + 9) % 9 < 6)
            for(int d = -1; d <= 1; d++) plot(lx + d, r, 0x07e0);
    if(!iv_quiet) draw_pointer(sx(x), sy(y));
    integral_text(at_right(379) - integral_width(ivname[iv.kind]), at_bottom(174), ivname[iv.kind]);
}

static void integral_between(int kind, int fa, int fb)
{
    iv.kind = kind; iv.fa = fa; iv.fb = fb;
    nbnd = 0;
    if(kind != 2) add_bounds(fa, -1, 1);
    if(kind == 3) add_bounds(fb, -1, 2);
    if(kind != 1) add_bounds(fa, fb, 3);
    if(!nbnd) {
        static char const *const ok1[1] = { "OK" };
        popup_ask("Not Found", ok1, 1, behind_graph);
        return;
    }
    iv.at = 0;
    for(iv.stage = 0; iv.stage < 2; iv.stage++) {
        key_wait_release();
        while(1) {
            bound_screen();
            dupdate();
            int k = key_wait();
            if(k == K_BACK || k == K_AC || k == K_HOME) return;
            if(k == K_RIGHT && iv.at < nbnd - 1) iv.at++;
            if(k == K_LEFT && iv.at > 0) iv.at--;
            if(k == K_OK || k == K_EXE) {
                if(!iv.stage) { iv.a = bnd[iv.at].x; break; }
                if(bnd[iv.at].x > iv.a) break;
                iv_quiet = true;
                popup_message("Wrong argument size", "relationship.", bound_screen);
                iv_quiet = false;
                key_wait_release();
            }
        }
    }
    integral_of(fa, kind == 2 ? fb : -1, iv.a, bnd[iv.at].x);
}

static void gsolve(int kind)
{
    static char const *const names[8] = { "ROOT", "MAX", "MIN", "INTSECT", INTDX,
                                           "Y-ICEPT", "X-CAL", "Y-CAL" };
    int first = 0;
    while(first < nfn && (!fn[first].on || m2_empty(fn[first].e))) first++;
    if(first >= nfn) return;
    int isub = 0;
    if(kind == 4) {           /* ∫dx: its submenu comes before the graph is picked */
        static popitem_t const sub[4] = { { "\xe6\xbb" "d\x90", NULL, 0 }, { "Root", NULL, 0 },
                                          { "Intersection", NULL, 0 }, { "Mixed", NULL, 0 } };
        isub = popup_list("Tools > Graph Solve > \xe6\xbb" "d\x90", sub, 4, 0, behind_graph);
        if(isub < 0) return;
        if(isub > 0) {
            int a = pick_graph(first, ivname[isub], isub >= 2 ? "Select first graph" : NULL, -1);
            if(a < 0) return;
            int b = -1;
            if(isub >= 2 && (b = pick_second(a, ivname[isub])) < 0) return;
            integral_between(isub, a, b);
            return;
        }
    }
    int fi = pick_graph(first, names[kind], kind == 3 ? "Select first graph" : NULL, -1);
    if(fi < 0) return;
    int fb = -1;
    if(kind == 3) {
        fb = pick_second(fi, names[kind]);
        if(fb < 0) return;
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
        if(!ask_number("Y:", &yv, -1, behind_pick)) return;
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
        if(!ask_number("X:", &xv, -1, behind_pick)) return;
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
    label2 = fb;                   /* an intersection names both graphs */
    while(1) {
        show_result(fi, xs[cur], ys[cur], coords, names[kind]);
        int k = key_wait();
        if(k == K_BACK || k == K_AC || k == K_HOME || k == K_EXE) break;
        if(k == K_OK) coords = true;
        if(k == K_RIGHT && cur < n - 1) cur++;
        if(k == K_LEFT && cur > 0) cur--;
    }
    label2 = -1;
}

//--- Settings -----------------------------------------------------------------

static void gt_settings(void (*under)(void))
{
    static char const *const angles[3] = { "Radian", "Degree", "Gradian" };
    static char const *const regions[2] = { "Union", "Intersect" };
    static bool with_graph, intersect;
    int sel = 0;
    while(1) {
        popitem_t it[5] = {
            { "Angle", angles[ev_angle], POP_CHEVRON },
            { "Table with Graph", NULL, with_graph ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
            { "Show V-Win Settings", NULL, show_vwin ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
            { "Ineq Region Type", regions[intersect], POP_CHEVRON },
            { "Derivative", NULL, derivative ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
        };
        sel = popup_list("Settings", it, 5, sel, under);
        if(sel < 0) return;
        if(sel == 0) {
            popitem_t al[3];
            for(int i = 0; i < 3; i++) al[i] = (popitem_t){ angles[i], NULL, POP_CHECK_ANY | (ev_angle == i ? POP_CHECK : 0) };
            int a = popup_list("Settings > Angle", al, 3, ev_angle, under);
            if(a >= 0) ev_angle = a;
        }
        if(sel == 1) with_graph = !with_graph;
        if(sel == 2) show_vwin = !show_vwin;
        if(sel == 3) intersect = !intersect;
        if(sel == 4) derivative = !derivative;
    }
}

//--- Table menus --------------------------------------------------------------

#define NLISTS 26
static double *lists[NLISTS];      /* Store List keeps columns here */
static int list_len[NLISTS];
static int tlist = -1;             /* -1: x from the range, else from this list */

static void table_ready(void)
{
    if(!tdirty) return;
    if(tlist >= 0) {
        ntx = list_len[tlist];
        if(ntx) memcpy(tx, lists[tlist], ntx * sizeof *tx);
    }
    else table_fill();
    tdirty = false;
    trow = ttop = tcol = tleft = 0;
}

static int list_pick(char const *title, int sel)
{
    static char names[NLISTS][8];
    static popitem_t it[NLISTS];
    for(int i = 0; i < NLISTS; i++) {
        snprintf(names[i], 8, "List%d", i + 1);
        /* (measured: indented for a tick on the list in use) */
        it[i] = (popitem_t){ names[i], NULL, POP_CHECK_ANY | (tlist == i && strstr(title, "Setting") ? POP_CHECK : 0) };
    }
    return popup_list(title, it, NLISTS, sel, draw_table);
}

/* Table Setting > Range (measured): Start, End, Step and [Display Table].
   True when the table is to be shown. */
static bool table_range(void)
{
    double val[3] = { tstart, tend, tstep };
    int sel = 0;
    while(1) {
        static char v[3][24];
        static popitem_t it[4];
        static char const *const names[3] = { "Start", "End", "Step" };
        for(int q = 0; q < 3; q++) {
            value_text(val[q], v[q], 24);
            it[q] = (popitem_t){ names[q], v[q], POP_VALUE };
        }
        it[3] = (popitem_t){ "", NULL, POP_PILL };
        pill_set(3, false);
        sel = form_run("Table Setting > Range", it, 4, sel, draw_table);
        bool done = sel == 3 || sel < 0;
        if(done) {
            if(sel == 3 || val[0] != tstart || val[1] != tend || val[2] != tstep) {
                tstart = val[0]; tend = val[1]; tstep = val[2];
                tlist = -1;
                tdirty = true;
                table_ready();
            }
            return sel == 3;
        }
        form.title = "Table Setting > Range"; form.it = it; form.n = 4; form.sel = popup_from;
        form.under = draw_table;
        char label[8];
        snprintf(label, sizeof label, "%s:", names[sel]);
        if(form_edit(label, &val[sel])) sel++;
    }
}

static void table_domain(void)
{
    popitem_t ts[2] = { { "Range", NULL, POP_CHEVRON | POP_CHECK_ANY | (tlist < 0 ? POP_CHECK : 0) },
                        { "List", NULL, POP_CHEVRON | POP_CHECK_ANY | (tlist >= 0 ? POP_CHECK : 0) } };
    int sel = 0;
    while((sel = popup_list("Table Setting", ts, 2, sel, draw_table)) >= 0) {
        if(sel == 0 && table_range()) return;
        if(sel == 1) {
            int l = list_pick("Table Setting > List", tlist < 0 ? 0 : tlist);
            if(l >= 0) {
                if(!list_len[l]) { popup_message("The list is", "empty .", draw_table); continue; }
                tlist = l;
                tdirty = true;
                table_ready();
                return;
            }
        }
    }
}

/* Type a new x for the selected row (first: the key already typed, or -1) */
static void table_edit_x(int first)
{
    if(trow >= ntx) return;
    expr_t *e = m2_new(NULL, 0, false);
    if(popup_input("\x90:", e, draw_table, first)) {
        char ascii[128];
        double v;
        m2_to_ascii(e, ascii, sizeof ascii);
        if(ev_value(ascii, &v)) tx[trow] = v;
    }
    m2_free(e);
}

static void table_insert(int at)
{
    if(ntx >= NTABLE) return;
    memmove(tx + at + 1, tx + at, (ntx - at) * sizeof *tx);
    tx[at] = at < ntx ? tx[at + 1] : (ntx ? tx[ntx - 1] : 0);
    ntx++;
    trow = at;
}

static void table_store(void)
{
    if(!ntx) return;
    int l = list_pick("Tools > Store List", 0);
    if(l < 0) return;
    double *p = realloc(lists[l], ntx * sizeof *p);
    if(!p) return;
    lists[l] = p;
    list_len[l] = ntx;
    int f[NFUNC];
    table_funcs(f);
    for(int r = 0; r < ntx; r++) {
        bool ok = true;
        double v = tcol ? fval(f[tcol - 1], tx[r], &ok) : tx[r];
        p[r] = ok ? v : 0;
    }
}

/* Table > Tools. Returns the tab to be on afterwards. */
static int table_tools(void)
{
    static popitem_t const tt[8] = { { "Set Table Domain", NULL, 0 }, { "Graph Points", NULL, 0 },
        { "Graph Points (Joined)", NULL, 0 }, { "View Window", NULL, 0 }, { "Row", NULL, POP_CHEVRON },
        { "Edit", NULL, 0 }, { "Store List", NULL, 0 }, { "Delete", NULL, POP_CHEVRON } };
    int t = popup_list("Tools", tt, 8, 0, draw_table);
    if(t == 0) table_domain();
    if(t == 1 || t == 2) {
        if(view_window(draw_table_bare, true)) { points_mode = t; return 1; }
    }
    if(t == 3) view_window(draw_table, false);
    if(t == 4) {
        static popitem_t const rw[2] = { { "Insert", NULL, 0 }, { "Add", NULL, 0 } };
        int r = popup_list("Tools > Row", rw, 2, 0, draw_table);
        if(r == 0) table_insert(trow);
        if(r == 1) table_insert(ntx);
    }
    if(t == 5) table_edit_x(-1);
    if(t == 6) table_store();
    if(t == 7) {
        static popitem_t const dl[2] = { { "Row", NULL, 0 }, { "Table", NULL, 0 } };
        int r = popup_list("Tools > Delete", dl, 2, 0, draw_table);
        if(r == 0 && trow < ntx) { memmove(tx + trow, tx + trow + 1, (ntx - trow - 1) * sizeof *tx); ntx--; }
        if(r == 1) ntx = 0;
    }
    table_view();
    return 2;
}

static void table_key(int k)
{
    int f[NFUNC], nf = table_funcs(f);
    if(k == K_DOWN && ntx) trow = (trow + 1) % ntx;
    if(k == K_UP && ntx) trow = (trow + ntx - 1) % ntx;
    if(k == K_RIGHT && tcol < nf) tcol++;
    if(k == K_LEFT && tcol > 0) tcol--;
    /* PGDOWN: to the last row on show, then a screen at a time */
    if(k == K_PGDOWN) {
        if(trow < ttop + 3) trow = ttop + 3;
        else { trow += 4; ttop += 4; }
        if(trow > ntx - 1) trow = ntx ? ntx - 1 : 0;
    }
    if(k == K_PGUP) {
        if(trow > ttop) trow = ttop;
        else { trow -= 4; ttop -= 4; }
        if(trow < 0) trow = 0;
    }
    if(tcol == 0 && ((k >= K_1 && k <= K_9) || k == K_0 || k == K_MINUS || k == K_DOT)) table_edit_x(k);
    table_view();
}

os_next_t gt_run(void)
{
    popup_whole_frame = true;
    key_wait_release();
    while(1) {
        if(tab == 0) draw_functions(NULL, -1);
        else if(tab == 1) graph_screen();
        else draw_table();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return GO_HOME;
        if(k == K_NEXTTAB || k == K_PREVTAB) {
            tab = (tab + (k == K_NEXTTAB ? 1 : 2)) % 3;
            points_mode = 0;
            graph_full = false;
            nmark = 0;
            if(tab == 1 && show_vwin) view_window(behind_func, true);
            if(tab == 2) table_ready();
            continue;
        }
        if(tab == 2) {
            if(k == K_TOOLS) tab = table_tools();
            else if(k == K_SETTINGS) gt_settings(draw_table);
            else if(k == K_BACK) tab = 0;
            else table_key(k);
            continue;
        }
        if(tab == 0 && k == K_TOOLS) {
            static popitem_t const tl[3] = { { "Built-In Function", NULL, POP_CHEVRON },
                { "Linear Equation (templates)", NULL, 0 }, { "Delete", NULL, POP_CHEVRON } };
            int t = popup_list("Tools", tl, 3, 0, behind_func);
            if(t == 2) {
                static popitem_t const dl[2] = { { "Delete Formula", NULL, 0 }, { "Delete All", NULL, 0 } };
                int d = popup_list("Tools > Delete", dl, 2, 0, behind_func);
                static char const *const yn[2] = { "OK", "Cancel" };
                if(d == 0 && fsel >= 0 && fsel < nfn) {
                    m2_free(fn[fsel].e);
                    memmove(fn + fsel, fn + fsel + 1, sizeof *fn * (nfn - fsel - 1));
                    nfn--;
                }
                popup_ask_title_y = 49;
                bool all = d == 1 && popup_ask("Delete All?", yn, 2, behind_func) == 0;
                popup_ask_title_y = 45;
                if(all) {
                    while(nfn) m2_free(fn[--nfn].e);
                    fsel = ftop = 0;
                }
            }
            continue;
        }
        if(tab == 0 && k == K_VARIABLE) {
            /* (its submenus have not been scraped, so they open nothing yet) */
            static popitem_t const vm[5] = { { "Alpha", NULL, POP_CHEVRON }, { "Function", NULL, POP_CHEVRON },
                { "Vector", NULL, POP_CHEVRON }, { "Matrix", NULL, POP_CHEVRON }, { "List", NULL, POP_CHEVRON } };
            popup_list("Variable", vm, 5, 0, behind_func);
            continue;
        }
        if(tab == 0 && k == K_SETTINGS) {      /* (measured: the View Window opens) */
            if(view_window(behind_func, true)) { tab = 1; points_mode = 0; }
            continue;
        }
        if(tab == 0) {
            int rows = frows();
            if(k == K_DOWN) fsel = fsel >= rows + 1 ? -1 : fsel + 1;
            if(k == K_UP) fsel = fsel <= -1 ? rows + 1 : fsel - 1;
            if(fsel == rows && (k == K_OK || k == K_EXE)) { tab = 1; points_mode = 0; graph_full = false; nmark = 0; continue; }
            if(fsel == rows + 1 && (k == K_OK || k == K_EXE)) { tab = 2; table_ready(); trow = ttop = tcol = 0; continue; }
            if(fsel == -1 && (k == K_OK || k == K_EXE)) { if(view_window(behind_func, true)) { tab = 1; points_mode = 0; } continue; }
            if(fsel < 0 || fsel >= rows) continue;
            if(k == K_OK || k == K_EXE || k == K_RIGHT || k == K_LEFT) edit_row(fsel, -1);   /* manual: l, r or E */
            else if(k != K_UP && k != K_DOWN && k != K_TOOLS && k != K_BACK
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
                if(t >= 0) hold_graph();
                if(t == 0) { view_window(behind_tool, false); graph_full = true; }
                if(t == 1) {
                    static popitem_t const gs[8] = { { "Root", NULL, 0 }, { "Maximum Value", NULL, 0 },
                        { "Minimum Value", NULL, 0 }, { "Intersection", NULL, 0 }, { "\xe6\xbb" "d\x90", NULL, POP_CHEVRON },
                        { "y-Intercept", NULL, 0 }, { "x-Cal", NULL, 0 }, { "y-Cal", NULL, 0 } };
                    int s = popup_list("Tools > Graph Solve", gs, 8, 0, behind_graph);
                    if(s >= 0) { gsolve(s); graph_full = true; }
                }
                if(t == 2) trace();
                if(t == 3) {
                    popup_message("Equation does not", "have a parameter.", behind_modify);
                    tab = 0;              /* (measured: OK lands on the empty row) */
                    fsel = nfn;
                    continue;
                }
                if(t == 6) { pan(); graph_full = true; }
                if(t == 5) {
                    static popitem_t const sl[11] = { { "Clear Screen", NULL, 0 }, { "Tangent Line", NULL, 0 },
                        { "Normal Line", NULL, 0 }, { "Inverse", NULL, 0 }, { "Plot", NULL, 0 }, { "Line", NULL, 0 },
                        { "Circle", NULL, 0 }, { "Vertical Line", NULL, 0 }, { "Horizontal Line", NULL, 0 },
                        { "Pen", NULL, 0 }, { "Text", NULL, 0 } };
                    int s = popup_list("Tools > Sketch", sl, 11, 0, behind_graph);
                    if(s >= 0) { sketch(s); graph_full = true; if(s == 0) nmark = 0; }
                }
                if(t == 4) {
                    static popitem_t const zl[10] = { { "Zoom Auto", NULL, 0 }, { "Zoom Box", NULL, 0 },
                        { "Zoom In", NULL, 0 }, { "Zoom Out", NULL, 0 }, { "Zoom Square", NULL, 0 },
                        { "Zoom Integer", NULL, 0 }, { "Zoom Round", NULL, 0 }, { "Zoom Original", NULL, 0 },
                        { "Zoom In/Out Factors", NULL, 0 }, { "Zoom Previous", NULL, 0 } };
                    int z = popup_list("Tools > Zoom", zl, 10, 0, behind_graph);
                    hold_graph();
                    if(z >= 0) { zoom(z); graph_full = true; }
                }
            }
            if(k == K_SETTINGS) gt_settings(behind_graph);
            if(k == K_BACK) { tab = points_mode ? 2 : 0; points_mode = 0; }
        }
    }
}
