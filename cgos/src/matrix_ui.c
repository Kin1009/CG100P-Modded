/* CG100+: the screens of the Vector and Matrix tabs (matrix_ui.h): the
   input window of a variable, the list's Tools menu, the dimension and row
   operation dialogs, the m x n template and the Ans window.

   The input window's geometry is measured on OS 02.20 (the manual's screen
   pictures): the name at (0, 24) in the maths font; columns 72 wide, 84
   apart from x 48, headed by their number over a rule at y 45; rows 24
   apart, their text from y 54; thin brackets at 10 outside the columns, from
   y 54; the lit entry's bar from y 51, 21 rows. */
#include "os.h"
#include "osfont.h"
#include "math2d.h"
#include "eval.h"
#include "vars.h"
#include "matrix.h"
#include "matrix_ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bopti_image_t img_status_list, img_mod_shift, img_mod_alpha, img_mod_alock;
bool keypad_type(cursor_t *c, int k);
int keypad_mod(void);
void popup_dim(void);

#define COL_X(j)  (48 + 84 * (j))
#define COL_W     72
#define ROW_Y(r)  (54 + 24 * (r))
#define VIS_COLS  ((at_right(OS_W) - 58) / 84)
#define VIS_ROWS  ((at_bottom(191) - 51) / 24 + 0)
#define ENTRY_Y   at_bottom(192)

/* The window: a variable (slot >= 0) or an answer (read only) */
typedef struct {
    int slot;
    value_t const *ans;
    int r, c, top, left;
    expr_t *entry;          /* being typed, or NULL */
    cursor_t cur;
} win_t;

static win_t *shown;        /* the window behind a popup */

static bool dims(win_t const *w, int *rows, int *cols)
{
    if(w->slot >= 0) return mat_var_dim(w->slot, rows, cols);
    if(!w->ans || !w->ans->obj) return false;
    *rows = mat_of(*w->ans)->rows;
    *cols = mat_of(*w->ans)->cols;
    return true;
}

static value_t entry_at(win_t const *w, int r, int c)
{
    if(w->slot >= 0) return mat_var_get(w->slot, r, c);
    ev_mat_t const *m = mat_of(*w->ans);
    return m->v[r * m->cols + c];
}

static void bar(int x0, int y0, int x1, int y1) { drect(FR_X + x0, FR_Y + y0, FR_X + x1, FR_Y + y1, OS_BLACK); }

static void centred(int mid, int y, uint16_t fg, char const *t)
{
    os_text(FR_X + mid - os_text_width(OSF_MENU, t) / 2, FR_Y + y, OSF_MENU, fg, t);
}

static void window_draw(win_t *w)
{
    int rows = 0, cols = 0;
    dims(w, &rows, &cols);
    os_clear();
    os_status(&img_status_list);
    int mod = keypad_mod();
    if(mod == 1 || mod == 4) dimage(FR_X + 16, FR_Y, &img_mod_shift);
    else if(mod == 2) dimage(FR_X + 16, FR_Y, &img_mod_alpha);
    else if(mod == 3) dimage(FR_X + 16, FR_Y, &img_mod_alock);

    char name[8] = "Ans";
    if(w->slot >= 0 && w->slot % 27 != VARS_ANS) { name[0] = 'A' + w->slot % 27; name[1] = 0; }
    os_text(FR_X, FR_Y + 24, OSF_MATH, OS_BLACK, name);

    int vc = VIS_COLS, vr = VIS_ROWS;
    if(w->c < w->left) w->left = w->c;
    if(w->c >= w->left + vc) w->left = w->c - vc + 1;
    if(w->r < w->top) w->top = w->r;
    if(w->r >= w->top + vr) w->top = w->r - vr + 1;
    int nc = cols - w->left < vc ? cols - w->left : vc;
    int nr = rows - w->top < vr ? rows - w->top : vr;

    for(int j = 0; j < nc; j++) {
        char t[8];
        snprintf(t, sizeof t, "%d", w->left + j + 1);
        centred(COL_X(j) + COL_W / 2, 27, OS_BLACK, t);
        bar(COL_X(j), 45, COL_X(j) + COL_W - 1, 45);
    }
    int y1 = 54 + 24 * nr - 12, xl = 38, xr = COL_X(nc - 1) + COL_W + 9;
    bar(xl, 54, xl, y1);
    bar(xl, 54, xl + 6, 54);
    bar(xl, y1, xl + 6, y1);
    bar(xr, 54, xr, y1);
    bar(xr - 6, 54, xr, 54);
    bar(xr - 6, y1, xr, y1);

    for(int i = 0; i < nr; i++) {
        char t[16];
        snprintf(t, sizeof t, "%d", w->top + i + 1);
        os_text(FR_X + 36 - os_text_width(OSF_MENU, t), FR_Y + ROW_Y(i), OSF_MENU, OS_BLACK, t);
        for(int j = 0; j < nc; j++) {
            int r = w->top + i, c = w->left + j;
            bool lit = r == w->r && c == w->c;
            if(lit) bar(COL_X(j), ROW_Y(i) - 3, COL_X(j) + COL_W - 1, ROW_Y(i) + 17);
            value_t v = entry_at(w, r, c);
            vars_element_text(v.d, t, sizeof t);
            os_text(FR_X + COL_X(j) + COL_W - os_text_width(OSF_MENU, t), FR_Y + ROW_Y(i), OSF_MENU,
                    lit ? OS_WHITE : OS_BLACK, t);
        }
    }
    /* the line under the entries: what is being typed, or the lit entry in full */
    if(w->entry) m2_draw(w->entry, 0, ENTRY_Y, &w->cur);
    else if(rows) {
        expr_t *e = m2_new(NULL, 0, false);
        value_t v = entry_at(w, w->r, w->c);
        ev_show(v, v.exact ? 1 : 2, e);
        int ew, up, down;
        m2_measure(e, &ew, &up, &down);
        /* a stacked fraction stands higher */
        m2_draw(e, at_right(378) - ew, down > 21 ? at_bottom(215) - down : ENTRY_Y, NULL);
        m2_free(e);
    }
}

static void window_behind(void) { window_draw(shown); }

//--- Dialogs ----------------------------------------------------------------------

/* Calculate's popups have the dotted rule above their first row */
static void rule_above(int i, int y, bool s)
{
    if(i == 0 && !s)
        for(int x = 32; x <= 344; x += 2) gint_vram[DWIDTH * (OS_Y + y - 4) + OS_X + x] = OS_BLACK;
}

static int menu(char const *title, char const *const *labels, int n, unsigned subs, void (*behind)(void))
{
    popitem_t it[5];
    for(int i = 0; i < n; i++) it[i] = (popitem_t){ labels[i], NULL, (subs >> i & 1) ? POP_CHEVRON : 0 };
    popup_art = rule_above;
    int r = popup_list(title, it, n, 0, behind);
    popup_art = NULL;
    return r;
}

static bool confirm(char const *title, void (*behind)(void))
{
    static char const *const ok[2] = { "OK", "Cancel" };
    popup_ask_title_y = 49;
    int r = popup_ask(title, ok, 2, behind);
    popup_ask_title_y = 45;
    return r == 0;
}

/* A line typed into e: its value, without touching Ans. 0 or the error code */
static int typed_value(expr_t const *e, value_t *out)
{
    char ascii[200];
    m2_to_ascii(e, ascii, sizeof ascii);
    value_t keep = ev_ans, other;
    expr_t *res = m2_new(NULL, 0, false);
    int rc = ev_line(ascii, res);
    if(!rc && mat_take_result(&other)) { mat_drop(&other); rc = EV_SYNTAX; }
    if(!rc) *out = ev_ans;
    ev_ans = keep;
    m2_free(res);
    return rc;
}

/* A dialog of up to three numbers: a number key (or EXE) types into the lit
   row, EXE there moves on, OK accepts. k[] gets the values, whole[] says
   which must be whole numbers from 1. */
static bool form(char const *title, char const *const *labels, int n, value_t *v, unsigned whole,
                 void (*behind)(void))
{
    char text[3][24];
    popitem_t it[3];
    int sel = 0;
    key_wait_release();
    while(1) {
        for(int i = 0; i < n; i++) {
            if(v[i].n || v[i].d) vars_value_text(v[i].d, text[i], sizeof text[i]);
            else text[i][0] = 0;
            it[i] = (popitem_t){ labels[i], text[i], POP_VALUE };
        }
        popup_draw(title, it, n, sel, behind);
        dupdate();
        int k = key_wait();
        if(k == K_UP) sel = (sel + n - 1) % n;
        else if(k == K_DOWN) sel = (sel + 1) % n;
        else if(k == K_BACK || k == K_AC || k == K_TOOLS) break;
        else if(k == K_OK) {
            bool ok = true;
            for(int i = 0; i < n; i++) {
                int64_t w;
                if((whole >> i & 1) && (!ev_whole(v[i], &w) || w < 1 || w > VARS_MAT_MAX)) ok = false;
            }
            if(ok) { key_wait_release(); return true; }
            popup_message("Argument ERROR", NULL, behind);
        }
        else if(k == K_EXE || k == K_SHIFT || (k >= K_0 && k <= K_9) || k == K_MINUS || k == K_DOT) {
            expr_t *e = m2_new(NULL, 0, false);
            if(k == K_SHIFT) keypad_type(&(cursor_t){ e, 0 }, k);
            if(popup_value(labels[sel], e, behind, k == K_EXE || k == K_SHIFT ? -1 : k) && !m2_empty(e)) {
                int rc = typed_value(e, &v[sel]);
                if(rc) popup_message(ev_message(rc), NULL, behind);
                else if(sel < n - 1) sel++;
            }
            m2_free(e);
        }
    }
    key_wait_release();
    return false;
}

/* "Dimension": rows and columns; false if cancelled */
static bool ask_dim(char const *title, int *rows, int *cols, int max, void (*behind)(void))
{
    static char const *const l[2] = { "m (Rows):", "n (Columns):" };
    value_t v[2] = { ev_frac(*rows, 1), ev_frac(*cols, 1) };
    while(form(title, l, 2, v, 3, behind)) {
        *rows = (int)v[0].d;
        *cols = (int)v[1].d;
        if(*rows <= max && *cols <= max) return true;
        popup_message("Argument ERROR", NULL, behind);
    }
    return false;
}

/* [Dimension] on a variable: false if cancelled or not possible */
static bool set_dimension(int slot, void (*behind)(void))
{
    int r = 0, c = 0;
    mat_var_dim(slot, &r, &c);
    if(!ask_dim("Dimension", &r, &c, VARS_MAT_MAX, behind)) return false;
    if(slot >= 27 && r != 1 && c != 1) { popup_message("Dimension ERROR", NULL, behind); return false; }
    if(!mat_var_dimension(slot, r, c)) { popup_message("Memory ERROR", NULL, behind); return false; }
    return true;
}

//--- Row and column operations ----------------------------------------------------

/* The variable with row (or column) at inserted (add true) or deleted */
static void change_lines(win_t *w, bool row, int at, bool add)
{
    int rows, cols;
    if(!dims(w, &rows, &cols)) return;
    if(!add && (row ? rows : cols) == 1) return;
    int nr = rows + (row ? (add ? 1 : -1) : 0), nc = cols + (row ? 0 : (add ? 1 : -1));
    if(w->slot >= 27 && nr != 1 && nc != 1) { popup_message("Dimension ERROR", NULL, window_behind); return; }
    mat_begin();
    ev_mat_t *m = mat_new(nr, nc);
    if(!m) { popup_message("Memory ERROR", NULL, window_behind); return; }
    for(int i = 0; i < nr; i++)
        for(int j = 0; j < nc; j++) {
            int k = row ? i : j;
            if(add && k == at) continue;                       /* the new line: zeros */
            if(k >= at) k += add ? -1 : 1;
            m->v[i * nc + j] = mat_var_get(w->slot, row ? k : i, row ? j : k);
        }
    if(!mat_var_store(w->slot, m)) popup_message("Memory ERROR", NULL, window_behind);
    mat_begin();
    if(w->r >= nr) w->r = nr - 1;
    if(w->c >= nc) w->c = nc - 1;
}

/* Swap, *Row, *Row+, Row+ (rows counted from 1 in the dialogs) */
static void row_operation(win_t *w, int op)
{
    static char const *const l[4][3] = {
        { "Row m:", "Row n:", NULL }, { "k:", "Row m:", NULL },
        { "k:", "Row m:", "Row n:" }, { "Row m:", "Row n:", NULL } };
    static uint8_t const count[4] = { 2, 2, 3, 2 }, whole[4] = { 3, 2, 6, 3 };
    static char const *const titles[4] = { "Swap", CH_MUL "Row", CH_MUL "Row+", "Row+" };
    value_t v[3] = { ev_frac(0, 1), ev_frac(0, 1), ev_frac(0, 1) };
    if(!form(titles[op], l[op], count[op], v, whole[op], window_behind)) return;
    int rows, cols;
    if(!dims(w, &rows, &cols)) return;
    value_t k = ev_frac(1, 1);
    int m, n;
    if(op == 0 || op == 3) { m = (int)v[0].d; n = (int)v[1].d; }
    else if(op == 1) { k = v[0]; m = n = (int)v[1].d; }
    else { k = v[0]; m = (int)v[1].d; n = (int)v[2].d; }
    if(m > rows || n > rows) { popup_message("Argument ERROR", NULL, window_behind); return; }
    m--; n--;
    for(int j = 0; j < cols; j++) {
        value_t a = mat_var_get(w->slot, m, j), b = mat_var_get(w->slot, n, j);
        if(op == 0) { mat_var_put(w->slot, m, j, b); mat_var_put(w->slot, n, j, a); }
        else if(op == 1) mat_var_put(w->slot, m, j, ev_mul(k, a));
        else mat_var_put(w->slot, n, j, ev_add(b, ev_mul(k, a)));
    }
}

//--- The input window -------------------------------------------------------------

static void start_entry(win_t *w, bool with_value)
{
    w->entry = m2_new(NULL, 0, false);
    w->cur = (cursor_t){ w->entry, 0 };
    if(with_value) {
        value_t v = entry_at(w, w->r, w->c);
        ev_show(v, v.exact ? 1 : 2, w->entry);
        w->cur.pos = w->entry->n;
    }
}

static void end_entry(win_t *w)
{
    m2_free(w->entry);
    w->entry = NULL;
}

/* EXE on a typed entry: stores it and moves along the row, then down */
static void commit(win_t *w)
{
    value_t v;
    if(!m2_empty(w->entry)) {
        int rc = typed_value(w->entry, &v);
        if(!rc && v.im) rc = EV_NONREAL;
        if(rc) { popup_message(ev_message(rc), NULL, window_behind); return; }
        mat_var_put(w->slot, w->r, w->c, v);
    }
    end_entry(w);
    int rows, cols;
    if(!dims(w, &rows, &cols)) return;
    if(w->c + 1 < cols) w->c++;
    else if(w->r + 1 < rows) { w->r++; w->c = 0; }
}

static void tools(win_t *w)
{
    static char const *const mat_items[4] = { "Row Operation", "Row", "Column", "Edit" };
    static char const *const ops[4] = { "Swap", CH_MUL "Row", CH_MUL "Row+", "Row+" };
    static char const *const lines[3] = { "Delete", "Insert", "Add" };
    bool vct = w->slot >= 27;
    int first = vct ? 1 : 0;
    int s = menu("Tools", mat_items + first, 4 - first, 7 >> first, window_behind);
    if(s < 0) return;
    s += first;
    if(s == 3) start_entry(w, true);
    else if(s == 0) {
        int op = menu("Row Operation", ops, 4, 0, window_behind);
        if(op >= 0) row_operation(w, op);
    }
    else {
        bool row = s == 1;
        int a = menu(row ? "Row" : "Column", lines, 3, 0, window_behind);
        if(a >= 0) change_lines(w, row, (row ? w->r : w->c) + (a == 2), a != 0);
    }
}

/* Runs the window until BACK or OK; true if HOME was pressed */
static bool window_run(int slot, value_t const *ans)
{
    win_t w = { .slot = slot, .ans = ans };
    shown = &w;
    bool home = false;
    key_wait_release();
    while(1) {
        window_draw(&w);
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { home = true; break; }
        if(k == K_SHIFT || k == K_ALPHA) { keypad_type(&w.cur, k); continue; }
        if(w.entry) {
            if(k == K_EXE || k == K_OK) { commit(&w); continue; }
            if(k == K_BACK) { end_entry(&w); continue; }
            if(k == K_AC) { m2_clear(w.entry); w.cur = (cursor_t){ w.entry, 0 }; continue; }
            keypad_type(&w.cur, k);
            continue;
        }
        int rows, cols;
        if(!dims(&w, &rows, &cols)) break;
        if(k == K_BACK || k == K_OK) break;
        if(k == K_UP && w.r > 0) w.r--;
        else if(k == K_DOWN && w.r < rows - 1) w.r++;
        else if(k == K_LEFT && w.c > 0) w.c--;
        else if(k == K_RIGHT && w.c < cols - 1) w.c++;
        else if(slot < 0 || k == K_UP || k == K_DOWN || k == K_LEFT || k == K_RIGHT) continue;
        else if(k == K_TOOLS) tools(&w);
        else if(k != K_EXE && k != K_AC && k != K_DEL && k != K_FORMAT && k != K_SETTINGS
                && k != K_VARIABLE && k != K_CATALOG) {
            start_entry(&w, false);
            if(!keypad_type(&w.cur, k) || m2_empty(w.entry)) end_entry(&w);
        }
    }
    if(w.entry) end_entry(&w);
    shown = NULL;
    key_wait_release();
    return home;
}

//--- Calculate's calls ------------------------------------------------------------

bool mat_ui_list_key(bool vct, int i, int key, void (*behind)(void))
{
    if(key != K_OK && key != K_EXE && key != K_RIGHT && key != K_TOOLS) return false;
    vars_init();
    int slot = MAT_SLOT(vct, i), rows, cols;
    bool have = mat_var_dim(slot, &rows, &cols);
    if(key == K_TOOLS) {
        static char const *const items[3] = { "Dimension", "Delete", "Delete All" };
        int s = menu("Tools", items, 3, 0, behind);
        if(s == 0 && set_dimension(slot, behind)) return window_run(slot, NULL);
        if(s == 1 && have && confirm(vct ? "Delete Vector?" : "Delete Matrix?", behind)) mat_var_store(slot, NULL);
        if(s == 2 && confirm(vct ? "Delete All Vectors?" : "Delete All Matrices?", behind))
            for(int k = 0; k <= VARS_ANS; k++) mat_var_store(MAT_SLOT(vct, k), NULL);
        return false;
    }
    if(!have && !set_dimension(slot, behind)) return false;
    return window_run(slot, NULL);
}

void mat_ui_window(value_t const *v) { window_run(-1, v); }

void mat_ui_template(cursor_t *c, void (*behind)(void))
{
    int rows = 0, cols = 0;
    if(ask_dim("m" CH_MUL "n", &rows, &cols, 6, behind)) m2_insert_grid(c, rows, cols);
}
