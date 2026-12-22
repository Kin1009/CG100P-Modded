/* CG100+ (V1DB): the Database app (HOME's G), as OS 02.20 draws it. With + on it is the Periodic Table
   alone (HOME names it so): the constants are in Catalog, people's files in eActivity (cudb.c, home.c).

   Measured on the fx-CG100 emulator with Casio's own OS 02.20 (tests/v1db_ref):
   - The menu: the empty status bar; "Database" in blue (y 23-47); rows of 48 px
     from y 48: Periodic Table, Fundamental Physical Constants (two lines), each
     with its icon and a chevron; the lit row black. OK or RIGHT opens a row,
     BACK and HOME go to HOME. The pictures are the OS's own (assets/db).
   - Periodic Table and Physical Constants: dbtable.c / dbconst.c.
   The element and constant data are read from the OS itself, as its fonts are
   (db_os.c): nothing of Casio's is in CG100+. */
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "db_assets.h"
#include "database.h"
#include "cudb.h"
#include "homesearch.h"   /* V110SEARCH */
#include <string.h>

extern bopti_image_t img_sys_status;

/* a picture (or rows sy .. sy + h - 1 of it) at frame (x, y) */
void db_blit(int id, int x, int y, int sy, int h)
{
    int w, ih;
    uint16_t const *p = db_img(id, &w, &ih);
    if(!p) return;
    if(h < 0 || sy + h > ih) h = ih - sy;
    for(int r = 0; r < h; r++) {
        int yy = FR_Y + y + r;
        if(yy < 0 || yy >= DHEIGHT) continue;
        uint16_t const *s = p + (sy + r) * w;
        uint16_t *d = gint_vram + DWIDTH * yy + FR_X + x;
        int n = w;
        if(FR_X + x + n > DWIDTH) n = DWIDTH - FR_X - x;
        /* (magenta: the panel's round corners, where the screen behind shows) */
        for(int c = 0; c < n; c++) if(s[c] != 0xF81F) d[c] = s[c];
    }
}

/* V103THEME: a dialog's picture (Store, Search, Not Found...): db_blit, and in a theme its box is a
   popup's panel (theme.h theme_popup_rect: on the page even over the bottom bar) */
void db_panel(int id, int x, int y)
{
    int w, ih;
    if(!db_img(id, &w, &ih)) return;
    theme_popup_rect(FR_X + x, FR_Y + y, FR_X + x + w - 1, FR_Y + y + ih - 1);
    db_blit(id, x, y, 0, -1);
}

/* the part (sx, sy) w x h of a picture at frame (x, y) */
void db_blit_rect(int id, int x, int y, int sx, int sy, int w, int h)
{
    int iw, ih;
    uint16_t const *p = db_img(id, &iw, &ih);
    if(!p || sx < 0 || sy < 0 || sx + w > iw || sy + h > ih) return;
    for(int r = 0; r < h; r++) {
        int yy = FR_Y + y + r;
        if(yy < 0 || yy >= DHEIGHT) continue;
        uint16_t const *s = p + (sy + r) * iw + sx;
        uint16_t *d = gint_vram + DWIDTH * yy + FR_X + x;
        for(int c = 0; c < w && FR_X + x + c < DWIDTH; c++) if(s[c] != 0xF81F) d[c] = s[c];
    }
}

/* Full Screen adds 12 columns.  Database's stock pictures keep their left
   geometry, but their right edge must continue to the frame edge instead of
   leaving an unpainted strip. */
void db_extend_right(int id, int x, int y, int sy, int h)
{
    int w, ih;
    uint16_t const *p = db_img(id, &w, &ih);
    if(!p || w != OS_W || sy < 0 || sy + h > ih || FR_W <= OS_W) return;
    for(int r = 0; r < h; r++) {
        int yy = FR_Y + y + r;
        if(yy < 0 || yy >= DHEIGHT) continue;
        uint16_t c = p[(sy + r) * w + w - 1];
        for(int x2 = OS_W; x2 < FR_W; x2++) gint_vram[DWIDTH * yy + FR_X + x + x2] = c;
    }
}

/* the status bar (System's), with text in white after the battery */
void db_status(char const *text)
{
    os_status(&img_sys_status);
    if(text && text[0]) {
        /* cut to the bar */
        char t[80];
        int n = 0, w = 0;
        while(text[n] && n < (int)sizeof t - 1) {
            int k = cudb_char_len(text + n);
            char one[3] = { text[n], k > 1 ? text[n + 1] : 0, 0 };
            int cw = os_text_width(OSF_MENU, one);
            if(40 + w + cw > at_right(380)) break;
            w += cw;
            n += k;
        }
        memcpy(t, text, n);
        t[n] = 0;
        os_text(FR_X + 39, FR_Y + 3, OSF_MENU, OS_WHITE, t);
    }
}

//--- The menu ------------------------------------------------------------------------

static int menu_sel;

<<<<<<< HEAD
/* My files' row: as the OS's rows (icon at x 4, the label at x 36, the chevron). V110LEARN: Formulae's
   too (formulae), its icon a pi; sb: the menu has its scrollbar */
static void my_files_row(int y, bool lit, bool formulae, bool sb)
{
    uint16_t fg = lit ? OS_WHITE : OS_BLACK;
    if(lit) {
        drect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 47, OS_BLACK);          /* V101FIX */
        theme_sel_rect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 47);
    }
    /* V110POLISH: 22 x 16 at x 8, as Casio's two above them (2 px lines in black, the icons' blue; were 1 px and
       the titles' blue): a folder, and the formula everyone knows, pi r squared */
    static uint32_t const ink[2][16] = {
        { 0x1f8000, 0x3fc000, 0x30fffe, 0x30ffff, 0x300003, 0x300003, 0x300003, 0x300003, 
          0x300003, 0x300003, 0x300003, 0x300003, 0x300003, 0x300003, 0x3fffff, 0x1ffffe },
        { 0x0, 0x0, 0x0, 0x0, 0x0, 0x3ff000, 0x3ff000, 0xcc000, 
          0xcc000, 0xcc000, 0xcc000, 0xcc000, 0xcc000, 0x18c000, 0x18e000, 0x0 } };
    static uint32_t const blue[2][16] = {
        { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xffffc, 0xffffc, 
          0xffffc, 0xffffc, 0xffffc, 0xffffc, 0xffffc, 0xffffc, 0x0, 0x0 },
        { 0x1e, 0x3, 0xe, 0x18, 0x1f, 0x6c0, 0x7c0, 0x700, 
          0x600, 0x600, 0x600, 0x600, 0x600, 0x600, 0x600, 0x0 } };
    for(int r = 0; r < 16; r++) for(int c = 0; c < 22; c++) {
        uint32_t b = 1u << (21 - c);
        if((ink[formulae][r] | blue[formulae][r]) & b) dpixel(FR_X + 8 + c, FR_Y + y + 16 + r, ink[formulae][r] & b ? fg : ICON_BLUE(lit));
    }
    os_text(FR_X + 36, FR_Y + y + 14, OSF_MENU, fg, formulae ? "Formulae" : "My files");
    /* the chevron: the OS's, from row 1 of the picture (the same place in every row) */
    int w, h;
    uint16_t const *p = db_img(DBI_ROWS, &w, &h);
    if(p) {
        int src = lit ? 48 : 96;          /* row 0 lit / row 1 unlit */
        for(int r = 0; r < 48; r++) for(int c = 352; c < 378; c++)     /* (V101FIX: not its x 378-383: the bar runs on there) */
            gint_vram[DWIDTH * (FR_Y + y + r) + FR_X + at_right(c)] = p[(src + r) * w + c];
    }
}

/* V110LEARN: + on, four rows (Formulae the fourth), more than the screen holds: the menu scrolls, with
   the lists' scrollbar */
static int menu_top;
=======
>>>>>>> trial-ours
static void draw_menu(void)
{
    int n = os_extras ? 4 : 2, vis = (FR_H - 48) / 48;
    bool sb = n > vis;
    if(menu_sel < menu_top) menu_top = menu_sel;
    if(menu_sel >= menu_top + vis) menu_top = menu_sel - vis + 1;
    os_clear();
    os_status(&img_sys_status);
    db_blit(DBI_TITLE, 0, 23, 0, -1);
<<<<<<< HEAD
    for(int i = menu_top; i < n && i < menu_top + vis; i++) {
        int y = 48 + 48 * (i - menu_top);
        if(i >= 2) { my_files_row(y, menu_sel == i, i == 3, sb); continue; }
        /* V103THEME: in Full Screen the row's picture parts at its chevron, which keeps to the right
           edge, and the gap is the row's own colour (a white strip ran through the lit row) */
        int sy = 96 * i + 48 * (menu_sel == i);
        if(FR_DR) {
            db_blit_rect(DBI_ROWS, 0, y, 0, sy, 352, 48);
            drect(FR_X + 352, FR_Y + y, FR_X + at_right(352) - 1, FR_Y + y + 47, menu_sel == i ? OS_BLACK : OS_WHITE);
            db_blit_rect(DBI_ROWS, at_right(352), y, 352, sy, OS_W - 352, 48);
        }
        else db_blit(DBI_ROWS, 0, y, sy, 48);
=======
    for(int i = 0; i < 2; i++) {
        db_blit(DBI_ROWS, 0, 48 + 48 * i, 96 * i + 48 * (menu_sel == i), 48);
        db_extend_right(DBI_ROWS, 0, 48 + 48 * i, 96 * i + 48 * (menu_sel == i), 48);
        if(os_full_screen) {
            int y = 48 + 48 * i;
            int w, h;
            uint16_t const *p = db_img(DBI_ROWS, &w, &h);
            /* Move the picture's right-hand chevron with the frame edge. */
            if(p) {
                int src = 96 * i + 48 * (menu_sel == i);
                drect(FR_X + 352, FR_Y + y, FR_X + 363, FR_Y + y + 47,
                      menu_sel == i ? OS_BLACK : OS_WHITE);
                for(int r = 0; r < 48; r++) for(int c = 352; c < 378; c++)
                    gint_vram[DWIDTH * (FR_Y + y + r) + FR_X + at_right(c)] = p[(src + r) * w + c];
            }
        }
>>>>>>> trial-ours
        if(menu_sel == i) {             /* V101FIX: the lit bar to the right edge (Casio's picture stops at x 377) */
            drect(FR_X + at_right(378), FR_Y + y, FR_X + list_end(sb), FR_Y + y + 47, OS_BLACK);
            theme_sel_rect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 47);
        }
    }
<<<<<<< HEAD
    if(sb) {
        int track = FR_H - 48, t = 48 + track * menu_top / n, b = 48 + track * (menu_top + vis) / n - 1, x = FR_X + LIST_SB_X;
        drect(x, FR_Y + t, x, FR_Y + b, OS_BLACK);
        drect(x - 1, FR_Y + t + 1, x + 1, FR_Y + b - 1, OS_BLACK);
    }
=======
>>>>>>> trial-ours
}

/* V110SEARCH: what HOME's search opens here: the Periodic Table (an element's page), the Physical
   Constants (one lit), My files (a file in its viewer); BACK there leaves Database, back to the search */
static int preset_what = -1, preset_arg = -1;
char const *db_preset_title;
void db_preset(int what, int arg) { preset_what = what; preset_arg = arg; db_preset_title = NULL; }

os_next_t db_run(void)
{
    key_wait_release();
    if(preset_what >= 0) {
        int what = preset_what, arg = preset_arg;
        char const *title = db_preset_title;
        preset_what = -1;
        db_preset_title = NULL;
        bool home = what == 0 ? (arg >= 1 ? db_elem_open(arg) : db_table_run())
                  : what == 1 ? (arg >= 0 ? db_const_open(arg) : db_const_run())
                  : what == 3 ? (arg > 0 ? learn_open(arg - 1) : learn_run())     /* V110MERGE2: Formulae (arg: catalog.c's SC_LEARN row) */
                  : title ? cudb_open_title(title) : cudb_run();
        db_img_free();
        os_key_last = home ? K_HOME : K_BACK;
        return GO_HOME;
    }
    menu_sel = menu_top = 0;
    bool home = false;
    if(os_extras) {
        /* + on: HOME's Periodic Table (Kin, 21 Dec 2026): the constants are in Catalog > Sci Constants and
           My files is eActivity (home.c), so the table opens at once and BACK goes to HOME */
        db_table_run();
        db_img_free();
        return GO_HOME;
    }
    while(!home) {
<<<<<<< HEAD
        int n = os_extras ? 4 : 2;
=======
        int n = 2;
>>>>>>> trial-ours
        draw_menu();
        dupdate();
        int k = key_wait();
        if(k == K_HOME || k == K_BACK) break;
        if(k == K_UP) menu_sel = (menu_sel + n - 1) % n;
        if(k == K_DOWN) menu_sel = (menu_sel + 1) % n;
        if(k == K_OK || k == K_RIGHT || k == K_EXE) {
            if(menu_sel == 0) home = db_table_run();
<<<<<<< HEAD
            else if(menu_sel == 1) home = db_const_run();
            else if(menu_sel == 2) home = cudb_run();
            else home = learn_run();        /* V110LEARN */
=======
            else home = db_const_run();
>>>>>>> trial-ours
            key_wait_release();
        }
    }
    db_img_free();
    return GO_HOME;
}
