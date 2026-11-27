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
   CG100+ adds a 22nd cell, "Add-ins" (badge +), after E-CON5. */
#include "os.h"

extern bopti_image_t img_home_cells, img_statusbar_home;

#define COLS 4
#define ROWS 3
#define CELL_W 92
#define CELL_H 64
#define TOTAL_ROWS ((APP_COUNT + COLS - 1) / COLS)
#define MAX_SCROLL (TOTAL_ROWS - ROWS)

/* HOME order with Country = United Kingdom (System > Country), the setting
   Sayer chose. Other countries order the apps differently (International,
   United States): the order comes from this setting, not the hardware. */
char const *const app_names[APP_COUNT] = {
    "Calculate", "Equation", "Distribution", "Statistics", "Graph&Table",
    "Num Ineq", "Recursion", "Conic Graphs", "3D Graph", "Dyna Graph",
    "Spreadsheet", "Database", "Python", "Base-N", "Financial", "Geometry",
    "Prob Sim", "Memory", "System", "Exam Mode", "E-CON5",
    "Add-ins",
};

/* Badge keys: 1-9 then A-L (the letters printed above these keys). */
static int const badge_keys[APP_COUNT] = {
    K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9,
    K_XTT, K_FRAC, K_SQRT, K_POW, K_SQUARE, K_EXP,
    K_COMMA, K_SIN, K_COS, K_TAN, K_LPAR, K_RPAR,
    K_PLUS,                 /* Add-ins: the "+" badge */
};

static int sel = 0, scroll = 0;

static void keep_visible(void)
{
    int row = sel / COLS;
    if(row < scroll) scroll = row;
    if(row >= scroll + ROWS) scroll = row - ROWS + 1;
}

static void draw_screen(void)
{
    dclear(OS_BLACK);
    dimage(OS_X, OS_Y, &img_statusbar_home);
    drect(OS_X, OS_Y + 23, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);

    for(int i = scroll * COLS; i < APP_COUNT && i < (scroll + ROWS) * COLS; i++) {
        int x = OS_X + CELL_W * (i % COLS);
        int y = OS_Y + 24 + CELL_H * (i / COLS - scroll);
        dsubimage(x, y, &img_home_cells, CELL_W * i, (i == sel) ? CELL_H : 0,
                  CELL_W, CELL_H, DIMAGE_NONE);
    }

    /* Track 190 rows from y = 24; the thumb covers the visible share. */
    int thumb = 190 * ROWS / TOTAL_ROWS;
    int top = OS_Y + 24 + 190 * scroll / TOTAL_ROWS;
    drect(OS_X + 374, top, OS_X + 377, top + thumb - 1, OS_BLACK);
    /* The real thumb has its four corner pixels cut off */
    dpixel(OS_X + 374, top, OS_WHITE);
    dpixel(OS_X + 377, top, OS_WHITE);
    dpixel(OS_X + 374, top + thumb - 1, OS_WHITE);
    dpixel(OS_X + 377, top + thumb - 1, OS_WHITE);
}

static void draw(void)
{
    draw_screen();
    dupdate();
}

int home_run(void)
{
    key_wait_release();
    keep_visible();
    while(1) {
        draw();
        int k = key_wait();

        if(k == K_OK || k == K_EXE)
            return sel;
        if(k == K_TOOLS) {
            static char const *const items[] = { "Switch to Casio OS", "Add-ins" };
            int c = popup_menu("CG100+", items, 2, draw_screen);
            if(c == 0) return HOME_TO_CASIO;
            if(c == 1) return APP_ADDINS;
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
        if(k == K_RIGHT) sel = (sel + 1) % APP_COUNT;
        if(k == K_LEFT)  sel = (sel + APP_COUNT - 1) % APP_COUNT;
        if(k == K_DOWN) {
            row = (row + 1) % TOTAL_ROWS;
            sel = row * COLS + col;
            if(sel >= APP_COUNT) sel = APP_COUNT - 1;
        }
        if(k == K_UP) {
            row = (row + TOTAL_ROWS - 1) % TOTAL_ROWS;
            sel = row * COLS + col;
            if(sel >= APP_COUNT) sel = APP_COUNT - 1;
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
            if(last >= APP_COUNT) last = APP_COUNT - 1;
            if(sel == last) {
                scroll = (scroll + ROWS < MAX_SCROLL) ? scroll + ROWS : MAX_SCROLL;
                last = (scroll + ROWS) * COLS - 1;
                if(last >= APP_COUNT) last = APP_COUNT - 1;
            }
            sel = last;
        }
        keep_visible();
    }
}
