/* CG100+: the System app. "System Manager" is drawn like OS 02.20's (status
   bar; title in the maths font, blue, at y 24; rows of 24 px from y 48 with
   an icon at x 0, the name at x 36 and a chevron at x 360; the selected row
   is a black bar to x 378 with white text; 9 rows, so it scrolls, with a
   scrollbar at x 380-382). CG100+ adds a 10th row, "CG100+", with the
   settings Casio does not have. */
#include "os.h"
#include "osfont.h"
#include "sys_assets.h"

extern bopti_image_t img_sys_status;
extern bool plus_mode;
void plus_sparkle(void (*behind)(void));
void calc_save_settings(void);

#define ROWS 10
#define VIS  7
static char const *const names[ROWS] = { "Reset", "Version", "Language", "Country",
    "Display Settings", "Power Properties", "Battery Settings", "CSV Format", "User Name",
    "CG100+" };
/* which icon each row uses (the last two stock icons are not cut yet: none) */
static int const icon_of[ROWS] = { 0, 1, 2, 3, 4, 5, 6, -1, -1, 7 };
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
    int y0 = 48, track = 167, len = track * vis / n, t = y0 + track * first / n;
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

/* CG100+ settings: rows like the System Manager's, each with a switch */
#define PROWS 2
static int psel;
static char const *const pnames[PROWS] = { "CG100+ Mode", "Full Screen" };

void popup_toggle(int x, int y, bool on, uint16_t c);

static void draw_plus(void)
{
    title("CG100+");
    bool val[PROWS] = { plus_mode, os_full_screen };
    for(int i = 0; i < PROWS; i++) {
        int y = 48 + 24 * i;
        bool hl = i == psel;
        uint16_t fg = hl ? OS_WHITE : OS_BLACK;
        if(hl) drect(OS_X, OS_Y + y, OS_X + 382, OS_Y + y + 23, OS_BLACK);
        os_text(OS_X + 8, OS_Y + y, OSF_MATH, fg, pnames[i]);
        popup_toggle(344, y + 4, val[i], fg);
    }
}

static os_next_t plus_page(void)
{
    psel = 0;
    while(1) {
        draw_plus();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) return GO_HOME;
        if(k == K_BACK || k == K_LEFT) return GO_QUIT;      /* back to the manager */
        if(k == K_UP) psel = (psel + PROWS - 1) % PROWS;
        if(k == K_DOWN) psel = (psel + 1) % PROWS;
        if(k == K_1 || k == K_2) psel = k == K_1 ? 0 : 1;
        if(k == K_OK || k == K_EXE || k == K_1 || k == K_2) {
            if(psel == 0) {
                plus_mode = !plus_mode;
                if(plus_mode) plus_sparkle(draw_plus);
            }
            else os_full_screen = !os_full_screen;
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
        if((k == K_OK || k == K_EXE || k == K_RIGHT) && sel == ROWS - 1)
            if(plus_page() == GO_HOME) return GO_HOME;
    }
}
