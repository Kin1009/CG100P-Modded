/* CG100+: the System app. "System Manager" is drawn like OS 02.20's (status
   bar; title in the maths font, blue, at y 24; rows of 24 px from y 48 with
   an icon at x 0, the name at x 36 and a chevron at x 360; the selected row
   is a black bar to x 378 with white text; 9 rows, so it scrolls, with a
   scrollbar at x 380-382). CG100+'s Full Screen sits in Display Settings. */
#include "os.h"
#include "osfont.h"
#include "sys_assets.h"

extern bopti_image_t img_sys_status;
void calc_save_settings(void);

#define ROWS 9
#define VIS  7
static char const *const names[ROWS] = { "Reset", "Version", "Language", "Country",
    "Display Settings", "Power Properties", "Battery Settings", "CSV Format", "User Name" };
/* which icon each row uses (the last two stock icons are not cut yet: none) */
static int const icon_of[ROWS] = { 0, 1, 2, 3, 4, 5, 6, -1, -1 };
static int sel, top;

static void px(int x, int y, uint16_t c) { gint_vram[DWIDTH * (OS_Y + y) + OS_X + x] = c; }

static void icon(int k, int y, bool hl)
{
    for(int r = 0; r < 24; r++)
        for(int c = 0; c < 32; c++) {
            uint16_t v = sys_icons[k][r][c];
            if(v == 0xffff) continue;
            if(hl) {
                int R = (v >> 11) << 3, G = ((v >> 5) & 63) << 2, B = (v & 31) << 3;
                int gr = R - G < 24 && G - R < 24 && G - B < 24 && B - G < 24;
                if(gr) v = 0xffff - v;                           /* black and greys invert */
                else if((R > G ? R : G) < 140) v = 0xffff;       /* navy goes white */
            }
            px(c, y + r, v);
        }
}

static void chevron(int y, uint16_t c)
{
    for(int r = 0; r < 24; r++)
        for(int b = 0; b < 18; b++)
            if((sys_chevron[r] >> (17 - b)) & 1) px(360 + b, y + r, c);
}

/* 3 px scrollbar at x 380-382 over the rows (as Calculate's) */
static void scrollbar(int n, int vis, int first)
{
    if(n <= vis) return;
    /* thumb length measured on the real screen (116 px for 7 of 9 rows) */
    int len = 116, t = 48 + (167 - len) * first / (n - vis);
    drect(OS_X + 381, OS_Y + t, OS_X + 381, OS_Y + t + len - 1, OS_BLACK);
    drect(OS_X + 380, OS_Y + t + 1, OS_X + 380, OS_Y + t + len - 2, OS_BLACK);
    drect(OS_X + 382, OS_Y + t + 1, OS_X + 382, OS_Y + t + len - 2, OS_BLACK);
}

static void title(char const *t)
{
    dclear(OS_BLACK);
    drect(OS_X, OS_Y + 23, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    dimage(OS_X, OS_Y, &img_sys_status);
    os_text(OS_X, OS_Y + 24, OSF_MATH, 0x001f, t);
}

static void draw_manager(void)
{
    title("System Manager");
    for(int i = top; i < top + VIS && i < ROWS; i++) {
        int y = 48 + 24 * (i - top);
        bool hl = i == sel;
        uint16_t fg = hl ? OS_WHITE : OS_BLACK;
        if(hl) drect(OS_X, OS_Y + y, OS_X + 378, OS_Y + y + 23, OS_BLACK);
        if(icon_of[i] >= 0) icon(icon_of[i], y, hl);
        os_text(OS_X + 36, OS_Y + y, OSF_MATH, fg, names[i]);
        chevron(y, fg);
    }
    scrollbar(ROWS, VIS, top);
}

/* System Manager > Display Settings: the OS has one item, Backlight Level;
   CG100+ adds Full Screen under it */
#define PROWS 2
static int psel;
static char const *const pnames[PROWS] = { "Backlight Level", "Full Screen" };

void popup_toggle(int x, int y, bool on, uint16_t c);

#ifndef M2_HOST
#include "backlight.h"
#else
#define BACKLIGHT_MAX 34
static int sim_bl = 29;
static bool backlight_init(void) { return true; }
static int backlight_get(void) { return sim_bl; }
static void backlight_set(int l) { sim_bl = l; }
static int backlight_from_os_level(int l) { int t[6] = {0, 20, 24, 29, 31, 34}; return t[l]; }
#endif

/* Backlight Level: CG100+ has 34 steps where the OS has 5 (its 5 levels are
   steps 20, 24, 29, 31 and 34). LEFT/RIGHT change it at once; it is saved
   when the page closes. */
static void draw_backlight(int level)
{
    title("Backlight Level");
    int x0 = OS_X + 32, x1 = OS_X + 352, y = OS_Y + 92;
    /* the bar: one cell per step, filled up to the level */
    for(int i = 1; i <= BACKLIGHT_MAX; i++) {
        int a = x0 + (x1 - x0) * (i - 1) / BACKLIGHT_MAX, b = x0 + (x1 - x0) * i / BACKLIGHT_MAX - 2;
        drect(a, y, b, y + 23, i <= level ? 0x001f : 0xc618);
    }
    char t[24] = "Level ";
    int n = 6;
    if(level >= 10) t[n++] = 0 + level / 10;
    t[n++] = 0 + level % 10;
    for(char const *u = " of 34"; *u; u++) t[n++] = *u;
    t[n] = 0;
    os_text(OS_X + (OS_W - os_text_width(OSF_MATH, t)) / 2, y + 34, OSF_MATH, OS_BLACK, t);
    os_text(x0, y - 26, OSF_MENU, OS_BLACK, "Dark");
    os_text(x1 - os_text_width(OSF_MENU, "Light"), y - 26, OSF_MENU, OS_BLACK, "Light");
}

static os_next_t backlight_page(void)
{
    if(!backlight_init()) return GO_QUIT;
    int level = os_backlight > 0 ? os_backlight : backlight_get();
    if(level < 1) level = backlight_from_os_level(3);
    int start = level;
    os_next_t next = GO_QUIT;
    while(1) {
        draw_backlight(level);
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { next = GO_HOME; break; }
        if(k == K_BACK || k == K_OK || k == K_EXE) break;
        if(k == K_LEFT && level > 1) backlight_set(--level);
        if(k == K_RIGHT && level < BACKLIGHT_MAX) backlight_set(++level);
    }
    if(level != start) { os_backlight = level; calc_save_settings(); }
    return next;
}

static void draw_display(void)
{
    title("Display Settings");
    for(int i = 0; i < PROWS; i++) {
        int y = 48 + 24 * i;
        bool hl = i == psel;
        uint16_t fg = hl ? OS_WHITE : OS_BLACK;
        if(hl) drect(OS_X, OS_Y + y, OS_X + 382, OS_Y + y + 23, OS_BLACK);
        os_text(OS_X + 8, OS_Y + y, OSF_MATH, fg, pnames[i]);
        if(i == 0) chevron(y, fg);
        else popup_toggle(344, y + 4, os_full_screen, fg);
    }
}

static os_next_t display_page(void)
{
    psel = 0;
    while(1) {
        draw_display();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return GO_HOME;
        if(k == K_BACK || k == K_LEFT) return GO_QUIT;      /* back to the manager */
        if(k == K_UP) psel = (psel + PROWS - 1) % PROWS;
        if(k == K_DOWN) psel = (psel + 1) % PROWS;
        if((k == K_OK || k == K_EXE || k == K_RIGHT) && psel == 0)
            if(backlight_page() == GO_HOME) return GO_HOME;
        if((k == K_OK || k == K_EXE) && psel == 1) {
            os_full_screen = !os_full_screen;
            calc_save_settings();
        }
    }
}

os_next_t sys_run(void)
{
    key_wait_release();
    sel = top = 0;
    while(1) {
        if(sel < top) top = sel;
        if(sel >= top + VIS) top = sel - VIS + 1;
        draw_manager();
        dupdate();
        int k = key_wait();
        if(k == K_HOME || k == K_BACK) return GO_HOME;
        if(k == K_UP) sel = (sel + ROWS - 1) % ROWS;
        if(k == K_DOWN) sel = (sel + 1) % ROWS;
        if((k == K_OK || k == K_EXE || k == K_RIGHT) && sel == 4)
            if(display_page() == GO_HOME) return GO_HOME;
    }
}
