/* CGOS: the HOME screen, pixel for pixel.

   Layout (from captures of the real OS: the calculator's own screen and Casio's emulator, which match pixel for pixel): a 23-row black status bar, then a grid
   of 92 x 64 cells, 4 columns, 3 rows visible, starting at y = 24. Every cell
   (icon, badge, name) is an image cut from the real OS, in an unselected and a
   selected version: assets/home_cells.png, 21 columns x 2 rows. The scrollbar
   is 4 pixels wide at x = 374.

   Behaviour, each case checked on the emulator:
   - left / right step through the apps and wrap from the last to the first;
   - up / down move one row and wrap; a column with no app in the last row
     lands on the last app;
   - the view scrolls by the least needed to keep the selection visible;
   - page up selects the first visible app, or if already there the page
     before; page down the same with the last visible app;
   - an app's badge key (1-9, A-L) opens it directly.
   CG100+ adds the other add-ins in storage as cells after E-CON5, the way
   Casio's HOME shows add-ins on models that have them: the add-in's own
   icon (its top 44 rows), its name below in the narrow font. Opening one
   hands it to MPM (exit code 0x40 + its place in MPM's list), which starts
   it and comes back to CG100+ when it ends. */
#include "os.h"
#include "osfont.h"
#include <stdlib.h>
#include <string.h>

extern bopti_image_t img_home_u0, img_home_u1, img_home_u2, img_home_sel, img_statusbar_home;


#define COLS 4
#define ROWS 3
#define CELL_W 92
#define CELL_H 64
#define MAX_ADDINS 8
#define ICON_PX (92 * 64)
static int nadd;                          /* add-in cells after the apps */
static int add_index[MAX_ADDINS];         /* place in MPM's add-in list */
static char add_name[MAX_ADDINS][17];
static uint16_t *add_icon[MAX_ADDINS][2]; /* unselected, selected */

static void load_addins(void)
{
    static bool loaded;
    if(loaded) return;
    loaded = true;
    file_entry_t list[16];
    int n = file_list("*.g3a", list, 16);
    for(int i = 0; i < n && nadd < MAX_ADDINS; i++) {
        char const *f = list[i].name;
        if(!strcmp(f, "CGOS.g3a") || !strcmp(f, "CGOS.G3A")) continue;
        uint16_t *u = malloc(ICON_PX * 2), *s = malloc(ICON_PX * 2);
        char hdr[16];
        if(!u || !s || file_read_part(f, 0x040, hdr, 16) != 16
           || file_read_part(f, 0x1000, u, ICON_PX * 2) != ICON_PX * 2
           || file_read_part(f, 0x4000, s, ICON_PX * 2) != ICON_PX * 2) {
            free(u); free(s);
            continue;
        }
        memcpy(add_name[nadd], hdr, 16);
        add_name[nadd][16] = 0;
        add_icon[nadd][0] = u;
        add_icon[nadd][1] = s;
        add_index[nadd++] = i;
    }
}

#define CELLS (APP_COUNT + nadd)
#define TOTAL_ROWS ((CELLS + COLS - 1) / COLS)
#define MAX_SCROLL (TOTAL_ROWS - ROWS)

static void draw_addin(int k, int x, int y, bool selected)
{
    uint16_t const *src = add_icon[k][selected];
    for(int r = 0; r < 44; r++)
        memcpy(gint_vram + DWIDTH * (y + r) + x, src + 92 * r, 92 * 2);
    drect(x, y + 44, x + CELL_W - 1, y + CELL_H - 1, selected ? OS_BLACK : OS_WHITE);
    int len = (int)strlen(add_name[k]);
    char t[17];
    memcpy(t, add_name[k], len + 1);
    while(len > 1 && os_text_width(OSF_NARROW, t) > CELL_W - 2) t[--len] = 0;
    int w = os_text_width(OSF_NARROW, t);
    os_text(x + (CELL_W - w) / 2, y + 45, OSF_NARROW, selected ? OS_WHITE : OS_BLACK, t);
}

/* HOME order with Country = United Kingdom (System > Country), the setting
   Sayer chose. Other countries order the apps differently (International,
   United States): the order comes from this setting, not the hardware. */
char const *const app_names[APP_COUNT] = {
    "Calculate", "Equation", "Distribution", "Statistics", "Graph&Table",
    "Num Ineq", "Recursion", "Conic Graphs", "3D Graph", "Dyna Graph",
    "Spreadsheet", "Database", "Python", "Base-N", "Financial", "Geometry",
    "Prob Sim", "Memory", "System", "Exam Mode", "E-CON5",
};

/* Badge keys: 1-9 then A-L (the letters printed above these keys). */
static int const badge_keys[APP_COUNT] = {
    K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9,
    K_XTT, K_FRAC, K_SQRT, K_POW, K_SQUARE, K_EXP,
    K_COMMA, K_SIN, K_COS, K_TAN, K_LPAR, K_RPAR,
};

static int sel = 0, scroll = 0;

static void keep_visible(void)
{
    int row = sel / COLS;
    if(row < scroll) scroll = row;
    if(row >= scroll + ROWS) scroll = row - ROWS + 1;
}

/* The app icons in 8-bit palette images (an image holds at most 256
   colours): unselected cells 0-7, 8-15 and 16-21, and the selected row. */
static void draw_cell(int i, int x, int y, bool selected)
{
    if(selected) {
        dsubimage(x, y, &img_home_sel, CELL_W * i, 0, CELL_W, CELL_H, DIMAGE_NONE);
        return;
    }
    bopti_image_t const *img = i < 8 ? &img_home_u0 : i < 16 ? &img_home_u1 : &img_home_u2;
    int first = i < 8 ? 0 : i < 16 ? 8 : 16;
    dsubimage(x, y, img, CELL_W * (i - first), 0, CELL_W, CELL_H, DIMAGE_NONE);
}

static void draw_screen(void)
{
    os_clear();
    /* the title stays in the middle; the battery and "UK" stay left */
    os_status(&img_statusbar_home);
    if(os_full_screen)
        dsubimage(FR_X + at_mid_x(130), FR_Y, &img_statusbar_home, 130, 0, 124, 23, DIMAGE_NONE);

    for(int i = scroll * COLS; i < CELLS && i < (scroll + ROWS) * COLS; i++) {
        /* Full Screen: the cells keep their size; the room between the
           columns and the rows grows, so the outer ones keep their indent */
        int col = i % COLS, row = i / COLS - scroll;
        int x = FR_X + CELL_W * col + FR_DR * col / (COLS - 1);
        int y = FR_Y + 24 + CELL_H * row + FR_DB * row / (ROWS - 1);
        if(i >= APP_COUNT) { draw_addin(i - APP_COUNT, x, y, i == sel); continue; }
        draw_cell(i, x, y, i == sel);
    }

    /* Track 190 rows from y = 24; the thumb covers the visible share. */
    int track = at_bottom(190), bx = FR_X + at_right(374);
    int thumb = track * ROWS / TOTAL_ROWS;
    int top = FR_Y + 24 + track * scroll / TOTAL_ROWS;
    drect(bx, top, bx + 3, top + thumb - 1, OS_BLACK);
    /* The real thumb has its four corner pixels cut off */
    dpixel(bx, top, OS_WHITE);
    dpixel(bx + 3, top, OS_WHITE);
    dpixel(bx, top + thumb - 1, OS_WHITE);
    dpixel(bx + 3, top + thumb - 1, OS_WHITE);
}

static void draw(void)
{
    draw_screen();
    dupdate();
}

int home_run(void)
{
    load_addins();
    key_wait_release();
    keep_visible();
    while(1) {
        draw();
        int k = key_wait();

        if(k == K_OK || k == K_EXE)
            return sel < APP_COUNT ? sel : HOME_ADDIN + add_index[sel - APP_COUNT];
        if(k == K_TOOLS) {
            static char const *const items[] = { "Exit CG100+" };
            if(popup_menu("CG100+", items, 1, draw_screen) == 0)
                return HOME_EXIT;
            continue;
        }
        for(int i = 0; i < APP_COUNT; i++)
            if(k == badge_keys[i]) {
                sel = i;
                keep_visible();
                draw();
                return sel;
            }

        int row = sel / COLS, col = sel % COLS;
        if(k == K_RIGHT) sel = (sel + 1) % CELLS;
        if(k == K_LEFT)  sel = (sel + CELLS - 1) % CELLS;
        if(k == K_DOWN) {
            row = (row + 1) % TOTAL_ROWS;
            sel = row * COLS + col;
            if(sel >= CELLS) sel = CELLS - 1;
        }
        if(k == K_UP) {
            row = (row + TOTAL_ROWS - 1) % TOTAL_ROWS;
            sel = row * COLS + col;
            if(sel >= CELLS) sel = CELLS - 1;
        }
        if(k == K_PGUP) {
            int first = scroll * COLS;
            if(sel == first) {
                scroll = (scroll > ROWS) ? scroll - ROWS : 0;
                first = scroll * COLS;
            }
            sel = first;
        }
        if(k == K_PGDOWN) {
            int last = (scroll + ROWS) * COLS - 1;
            if(last >= CELLS) last = CELLS - 1;
            if(sel == last) {
                scroll = (scroll + ROWS < MAX_SCROLL) ? scroll + ROWS : MAX_SCROLL;
                last = (scroll + ROWS) * COLS - 1;
                if(last >= CELLS) last = CELLS - 1;
            }
            sel = last;
        }
        keep_visible();
    }
}
