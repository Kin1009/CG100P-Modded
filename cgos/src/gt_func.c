/* CG100+: Graph&Table, the Function tab, Settings and the app's key loop.
   (The app is gt_func.c, gt_graph.c, gt_table.c; gt.h has what they share.)

   Measured on OS 02.20 (scrape: Graph&Table/wf1/...):
   Function tab: status bar as the list tabs, a header image (rows 23-47),
   rows 24 px apart from L = 54: a colour box (x 4-33), "y" (E6F1) at x 40,
   the number at 58, "=" (or ":" when empty) at 76, the expression at 94;
   the list shows the defined functions and one empty row; the selected row
   is a black bar (x 0-378) with a "•••" button; the Draw Graph / Display
   Table buttons follow the last row. */
#include "gt.h"

func_t gt_fn[NFUNC];
int gt_nfn;                 /* rows in use (defined functions) */
static int fsel, ftop;
int gt_tab;                 /* 0 Function, 1 Graph, 2 Table */
int gt_points_mode;           /* Graph tab showing the table: 1 points, 2 joined */
bool gt_show_vwin = true;     /* Settings > Show V-Win Settings */
bool gt_derivative;           /* Settings > Derivative */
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
static int frows(void) { return editing_new ? gt_nfn : (gt_nfn + 1 < NFUNC ? gt_nfn + 1 : NFUNC); }

void gt_draw_functions(cursor_t const *edit, int editing)
{
    os_clear();
    int rows = frows();
    int bot = at_bottom(192);               /* the row above the tab bar */
    /* lay out: rows stack like Calculate's lines from top 48, then the buttons */
    int tops[NFUNC + 1], Ls[NFUNC], downs[NFUNC];
    int top = 48, w, up, down;
    for(int i = 0; i < rows; i++) {
        bool filled = i < gt_nfn && (!m2_empty(gt_fn[i].e) || i == editing);
        up = 0; down = 21;
        if(filled) m2_measure(gt_fn[i].e, &w, &up, &down);
        tops[i] = top; Ls[i] = top + up; downs[i] = down;
        top = Ls[i] + down + 3;
        if(i == editing && i == gt_nfn - 1 && m2_empty(gt_fn[i].e)) { }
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
        bool s = (editing < 0 && i == fsel), filled = i < gt_nfn && (!m2_empty(gt_fn[i].e) || i == editing);
        if(s) {
            int y0 = t0 < 48 ? 48 : t0, y1 = L + downs[i] + 2 > bot ? bot : L + downs[i] + 2;
            drect(FR_X, FR_Y + y0, FR_X + at_right(378), FR_Y + y1, OS_BLACK);
        }
        if(i == editing) {
            row_label(i, L, gt_colours[i % NCOL], true);
            m2_draw(gt_fn[i].e, 94, L, edit);
            continue;
        }
        if(filled) {
            dimage(FR_X + 4, FR_Y + L + 1, styles[i % NCOL < 3 ? i % NCOL : 0]);
            if(i % NCOL == 3)          /* the magenta box: the blue one recoloured */
                for(int r = L + 1; r < L + 23 && r < FR_H; r++)
                    for(int x = 4; x < 36; x++)
                        if(r >= 48 && gint_vram[DWIDTH * (FR_Y + r) + FR_X + x] == gt_colours[0])
                            gint_vram[DWIDTH * (FR_Y + r) + FR_X + x] = gt_colours[3];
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
            if(s) m2_draw_color(gt_fn[i].e, 94, L, OS_WHITE);
            else m2_draw(gt_fn[i].e, 94, L, NULL);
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
    if(i >= gt_nfn) {
        if(gt_nfn >= NFUNC) return;
        gt_fn[gt_nfn].e = m2_new(NULL, 0, false);
        gt_fn[gt_nfn].on = true;
        i = gt_nfn++;
        editing_new = true;
    }
    cursor_t c = { gt_fn[i].e, gt_fn[i].e->n };
    /* BACK cancels: the row goes back to what it was (manual, "To edit a function") */
    expr_t *saved = m2_copy(gt_fn[i].e, NULL, 0);
    bool cancelled = false;
    if(first >= 0) {
        /* typing on a row starts it afresh with that key */
        m2_clear(gt_fn[i].e);
        c.pos = 0;
        keypad_type(&c, first);
    }
    while(1) {
        gt_draw_functions(&c, i);
        dupdate();
        int k = key_wait();
        if(k == K_EXE || k == K_OK) break;
        if(k == K_AC) { m2_clear(gt_fn[i].e); c.e = gt_fn[i].e; c.pos = 0; continue; }
        if(k == K_BACK || k == K_HOME) { cancelled = true; break; }
        keypad_type(&c, k);
    }
    if(cancelled && saved) { m2_free(gt_fn[i].e); gt_fn[i].e = saved; saved = NULL; }
    if(saved) m2_free(saved);
    editing_new = false;
    if(m2_empty(gt_fn[i].e) && i == gt_nfn - 1) { m2_free(gt_fn[i].e); gt_nfn--; }
    else if(!cancelled && fsel < NFUNC - 1) fsel = i + 1;
}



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
            { "Show V-Win Settings", NULL, gt_show_vwin ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
            { "Ineq Region Type", regions[intersect], POP_CHEVRON },
            { "Derivative", NULL, gt_derivative ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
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
        if(sel == 2) gt_show_vwin = !gt_show_vwin;
        if(sel == 3) intersect = !intersect;
        if(sel == 4) gt_derivative = !gt_derivative;
    }
}

//--- Table menus --------------------------------------------------------------


os_next_t gt_run(void)
{
    popup_whole_frame = true;
    key_wait_release();
    while(1) {
        if(gt_tab == 0) gt_draw_functions(NULL, -1);
        else if(gt_tab == 1) gt_graph_screen();
        else gt_draw_table();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return GO_HOME;
        if(k == K_NEXTTAB || k == K_PREVTAB) {
            gt_tab = (gt_tab + (k == K_NEXTTAB ? 1 : 2)) % 3;
            gt_points_mode = 0;
            gt_graph_full = false;
            gt_nmark = 0;
            if(gt_tab == 1 && gt_show_vwin) gt_view_window(gt_behind_func, true);
            if(gt_tab == 2) gt_table_ready();
            continue;
        }
        if(gt_tab == 2) {
            if(k == K_TOOLS) gt_tab = gt_table_tools();
            else if(k == K_SETTINGS) gt_settings(gt_draw_table);
            else if(k == K_BACK) gt_tab = 0;
            else gt_table_key(k);
            continue;
        }
        if(gt_tab == 0 && k == K_TOOLS) {
            static popitem_t const tl[3] = { { "Built-In Function", NULL, POP_CHEVRON },
                { "Linear Equation (templates)", NULL, 0 }, { "Delete", NULL, POP_CHEVRON } };
            int t = popup_list("Tools", tl, 3, 0, gt_behind_func);
            if(t == 2) {
                static popitem_t const dl[2] = { { "Delete Formula", NULL, 0 }, { "Delete All", NULL, 0 } };
                int d = popup_list("Tools > Delete", dl, 2, 0, gt_behind_func);
                static char const *const yn[2] = { "OK", "Cancel" };
                if(d == 0 && fsel >= 0 && fsel < gt_nfn) {
                    m2_free(gt_fn[fsel].e);
                    memmove(gt_fn + fsel, gt_fn + fsel + 1, sizeof *gt_fn * (gt_nfn - fsel - 1));
                    gt_nfn--;
                }
                popup_ask_title_y = 49;
                bool all = d == 1 && popup_ask("Delete All?", yn, 2, gt_behind_func) == 0;
                popup_ask_title_y = 45;
                if(all) {
                    while(gt_nfn) m2_free(gt_fn[--gt_nfn].e);
                    fsel = ftop = 0;
                }
            }
            continue;
        }
        if(gt_tab == 0 && k == K_VARIABLE) {
            /* (its submenus have not been scraped, so they open nothing yet) */
            static popitem_t const vm[5] = { { "Alpha", NULL, POP_CHEVRON }, { "Function", NULL, POP_CHEVRON },
                { "Vector", NULL, POP_CHEVRON }, { "Matrix", NULL, POP_CHEVRON }, { "List", NULL, POP_CHEVRON } };
            popup_list("Variable", vm, 5, 0, gt_behind_func);
            continue;
        }
        if(gt_tab == 0 && k == K_SETTINGS) {      /* (measured: the View Window opens) */
            if(gt_view_window(gt_behind_func, true)) { gt_tab = 1; gt_points_mode = 0; }
            continue;
        }
        if(gt_tab == 0) {
            int rows = frows();
            if(k == K_DOWN) fsel = fsel >= rows + 1 ? -1 : fsel + 1;
            if(k == K_UP) fsel = fsel <= -1 ? rows + 1 : fsel - 1;
            if(fsel == rows && (k == K_OK || k == K_EXE)) { gt_tab = 1; gt_points_mode = 0; gt_graph_full = false; gt_nmark = 0; continue; }
            if(fsel == rows + 1 && (k == K_OK || k == K_EXE)) { gt_tab = 2; gt_table_ready(); gt_trow = gt_ttop = gt_tcol = 0; continue; }
            if(fsel == -1 && (k == K_OK || k == K_EXE)) { if(gt_view_window(gt_behind_func, true)) { gt_tab = 1; gt_points_mode = 0; } continue; }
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
                int t = popup_list("Tools", tools, 7, 0, gt_behind_graph);
                if(t >= 0) gt_hold_graph();
                if(t == 0) { gt_view_window(gt_behind_tool, false); gt_graph_full = true; }
                if(t == 1) {
                    static popitem_t const gs[8] = { { "Root", NULL, 0 }, { "Maximum Value", NULL, 0 },
                        { "Minimum Value", NULL, 0 }, { "Intersection", NULL, 0 }, { "\xe6\xbb" "d\x90", NULL, POP_CHEVRON },
                        { "y-Intercept", NULL, 0 }, { "x-Cal", NULL, 0 }, { "y-Cal", NULL, 0 } };
                    int s = popup_list("Tools > Graph Solve", gs, 8, 0, gt_behind_graph);
                    if(s >= 0) { gt_gsolve(s); gt_graph_full = true; }
                }
                if(t == 2) gt_trace();
                if(t == 3) {
                    popup_message("Equation does not", "have a parameter.", gt_behind_modify);
                    gt_tab = 0;              /* (measured: OK lands on the empty row) */
                    fsel = gt_nfn;
                    continue;
                }
                if(t == 6) { gt_pan(); gt_graph_full = true; }
                if(t == 5) {
                    static popitem_t const sl[11] = { { "Clear Screen", NULL, 0 }, { "Tangent Line", NULL, 0 },
                        { "Normal Line", NULL, 0 }, { "Inverse", NULL, 0 }, { "Plot", NULL, 0 }, { "Line", NULL, 0 },
                        { "Circle", NULL, 0 }, { "Vertical Line", NULL, 0 }, { "Horizontal Line", NULL, 0 },
                        { "Pen", NULL, 0 }, { "Text", NULL, 0 } };
                    int s = popup_list("Tools > Sketch", sl, 11, 0, gt_behind_graph);
                    if(s >= 0) { gt_sketch(s); gt_graph_full = true; if(s == 0) gt_nmark = 0; }
                }
                if(t == 4) {
                    static popitem_t const zl[10] = { { "Zoom Auto", NULL, 0 }, { "Zoom Box", NULL, 0 },
                        { "Zoom In", NULL, 0 }, { "Zoom Out", NULL, 0 }, { "Zoom Square", NULL, 0 },
                        { "Zoom Integer", NULL, 0 }, { "Zoom Round", NULL, 0 }, { "Zoom Original", NULL, 0 },
                        { "Zoom In/Out Factors", NULL, 0 }, { "Zoom Previous", NULL, 0 } };
                    int z = popup_list("Tools > Zoom", zl, 10, 0, gt_behind_graph);
                    gt_hold_graph();
                    if(z >= 0) { gt_zoom(z); gt_graph_full = true; }
                }
            }
            if(k == K_SETTINGS) gt_settings(gt_behind_graph);
            if(k == K_BACK) { gt_tab = gt_points_mode ? 2 : 0; gt_points_mode = 0; }
        }
    }
}

