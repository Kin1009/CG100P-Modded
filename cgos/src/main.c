/* CG100+: a clone of the fx-CG100's OS as an add-in, started by MPM when you
   press TOOLS on the real HOME screen. Its "Add-ins" app returns 2, which
   tells MPM to show the add-in list (with "Casio OS" to leave). */
#include "os.h"
#include "backlight.h"
#include "osfont.h"

bool os_full_screen;
int os_backlight;

os_next_t app_placeholder(int app)
{
    key_wait_release();
    os_clear();
    drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    os_text(FR_X + 4, FR_Y + 3, OSF_MENU, OS_WHITE, app_names[app]);
    os_text(FR_X + 8, FR_Y + 34, OSF_MENU, OS_BLACK, "Not built yet. HOME or BACK returns.");
    /* Font check: every OS font, read from flash */
    int y = FR_Y + 64;
    os_text(FR_X + 8, y, OSF_MENU, OS_BLACK, "Menu: Prime Factorization");      y += 20;
    os_text(FR_X + 8, y, OSF_BOLD, OS_BLACK, "Bold: AaBbMmWw 0123456789");      y += 20;
    os_text(FR_X + 8, y, OSF_SMALL, OS_BLACK, "Small: AaBbMmWw 0123456789");    y += 13;
    os_text(FR_X + 8, y, OSF_SERIF, OS_BLACK, "Serif: AaBbMmWw 0123456789");    y += 13;
    os_text(FR_X + 8, y, OSF_NARROW, OS_BLACK, "Narrow: AaBbMmWw 0123456789");  y += 18;
    os_text(FR_X + 3, y, OSF_MATH, OS_BLACK, "sin(30)+1/2");
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_HOME || k == K_BACK)
            return GO_HOME;
    }
}

/* An app not yet drawn for Full Screen runs in the OS frame (black band) */
static os_next_t run_framed(os_next_t (*run)(void))
{
    bool full = os_full_screen;
    os_full_screen = false;
    os_next_t next = run();
    os_full_screen = full;
    return next;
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
        os_next_t next = (app == 0) ? calc_run() : (app == 1) ? run_framed(eq_run) : (app == 2) ? dist_run()
            : (app == 3) ? run_framed(stat_run)
            : (app == 4) ? gt_run() : (app == 18) ? sys_run() : app_placeholder(app);
        if(next == GO_QUIT)
            break;
    }
    backlight_restore();      /* the OS's own level again */
    cg_quit();
    return rc;
}
