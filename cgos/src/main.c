/* CG100+: a clone of the fx-CG100's OS as an add-in, started by MPM when you
   press TOOLS on the real HOME screen. Its "Add-ins" app returns 2, which
   tells MPM to show the add-in list (with "Casio OS" to leave). */
#define OS_PRESENT_IMPL
#include "os.h"
#include "backlight.h"
#include "osfont.h"
#include <string.h>

bool os_full_screen;
int os_backlight;

void os_present(void)
{
    if(os_full_screen) {
        /* Carry each row's background out to the panel's edge. A solid edge
           (3 equal pixels) gives the colour; where text or an icon touches
           the edge, the row keeps the colour of the row above, so nothing
           smears. An alternating edge keeps alternating. Behind a popup
           (popup_dim) the border gets the same checkerboard as the screen. */
        int L = OS_X, R = OS_X + OS_W - 1;
        bool dim = os_dimmed;
        uint16_t fl = 0, fr = 0;
        for(int y = OS_Y; y < OS_Y + OS_H; y++) {
            uint16_t *row = gint_vram + DWIDTH * y;
            bool dimrow = dim && y - OS_Y >= 24;
            if(dimrow) {
                /* the undimmed pixel next to each edge has (x + y) odd */
                int odd = ((L - OS_X) + (y - OS_Y)) & 1 ? L : L + 1;
                int oddr = ((R - OS_X) + (y - OS_Y)) & 1 ? R : R - 1;
                for(int x = 0; x < L; x++)
                    row[x] = ((x - OS_X) + (y - OS_Y)) & 1 ? row[odd] : OS_BLACK;
                for(int x = R + 1; x < DWIDTH; x++)
                    row[x] = ((x - OS_X) + (y - OS_Y)) & 1 ? row[oddr] : OS_BLACK;
                continue;
            }
            bool la = row[L] != row[L + 1] && row[L] == row[L + 2] && row[L + 1] == row[L + 3];
            bool ra = row[R] != row[R - 1] && row[R] == row[R - 2] && row[R - 1] == row[R - 3];
            if(y == OS_Y || (row[L] == row[L + 1] && row[L] == row[L + 2])) fl = row[L];
            if(y == OS_Y || (row[R] == row[R - 1] && row[R] == row[R - 2])) fr = row[R];
            for(int x = 0; x < L; x++) row[x] = la ? (((L - x) & 1) ? row[L + 1] : row[L]) : fl;
            for(int x = R + 1; x < DWIDTH; x++) row[x] = ra ? (((x - R) & 1) ? row[R - 1] : row[R]) : fr;
        }
        uint16_t *t0 = gint_vram + DWIDTH * OS_Y, *t1 = t0 + DWIDTH;
        uint16_t *b0 = gint_vram + DWIDTH * (OS_Y + OS_H - 1), *b1 = b0 - DWIDTH;
        bool ta = memcmp(t0, t1, DWIDTH * 2) && !memcmp(t0, t1 + DWIDTH, DWIDTH * 2);
        bool ba = memcmp(b0, b1, DWIDTH * 2) && !memcmp(b0, b1 - DWIDTH, DWIDTH * 2);
        for(int y = 0; y < OS_Y; y++)
            memcpy(gint_vram + DWIDTH * y, ta && ((OS_Y - y) & 1) ? t1 : t0, DWIDTH * 2);
        for(int y = OS_Y + OS_H; y < DHEIGHT; y++)
            memcpy(gint_vram + DWIDTH * y, ba && ((y - OS_Y - OS_H + 1) & 1) ? b1 : b0, DWIDTH * 2);
    }
    os_dimmed = false;
    dupdate();
}

os_next_t app_placeholder(int app)
{
    key_wait_release();
    dclear(OS_BLACK);
    drect(OS_X, OS_Y + 23, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    os_text(OS_X + 4, OS_Y + 3, OSF_MENU, OS_WHITE, app_names[app]);
    os_text(OS_X + 8, OS_Y + 34, OSF_MENU, OS_BLACK, "Not built yet. HOME or BACK returns.");
    /* Font check: every OS font, read from flash */
    int y = OS_Y + 64;
    os_text(OS_X + 8, y, OSF_MENU, OS_BLACK, "Menu: Prime Factorization");      y += 20;
    os_text(OS_X + 8, y, OSF_BOLD, OS_BLACK, "Bold: AaBbMmWw 0123456789");      y += 20;
    os_text(OS_X + 8, y, OSF_SMALL, OS_BLACK, "Small: AaBbMmWw 0123456789");    y += 13;
    os_text(OS_X + 8, y, OSF_SERIF, OS_BLACK, "Serif: AaBbMmWw 0123456789");    y += 13;
    os_text(OS_X + 8, y, OSF_NARROW, OS_BLACK, "Narrow: AaBbMmWw 0123456789");  y += 18;
    os_text(OS_X + 3, y, OSF_MATH, OS_BLACK, "sin(30)+1/2");
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_HOME || k == K_BACK)
            return GO_HOME;
    }
}

int assets_unpack(void);

int main(void)
{
    if(!cg_init())
        return 1;
    int rc = 0;
    calc_load_settings();
    assets_unpack();          /* big images, LZ-packed in packed_assets.c */
    if(backlight_init() && os_backlight > 0) backlight_set(os_backlight);
    while(1) {
        int app = home_run();
        if(app == HOME_EXIT)
            break;                  /* back to MPM's add-in list */
        if(app >= HOME_ADDIN) {
            rc = 0x40 + (app - HOME_ADDIN);   /* MPM starts it, then CG100+ again */
            break;
        }
        os_next_t next = (app == 0) ? calc_run() : (app == 1) ? eq_run() : (app == 2) ? dist_run()
            : (app == 4) ? gt_run() : (app == 18) ? sys_run() : app_placeholder(app);
        if(next == GO_QUIT)
            break;
    }
    backlight_restore();      /* the OS's own level again */
    cg_quit();
    return rc;
}
