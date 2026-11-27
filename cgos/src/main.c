/* CGOS: a clone of the fx-CG100's OS as an add-in. So far: the HOME screen.
   Leave with TOOLS on the HOME screen. */
#include "os.h"

os_next_t app_placeholder(int app)
{
    key_wait_release();
    dclear(OS_BLACK);
    drect(OS_X, OS_Y + 23, OS_X + OS_W - 1, OS_Y + OS_H - 1, OS_WHITE);
    text(OS_X + 8, OS_Y + 3, OS_WHITE, &font_m, "%s", app_names[app]);
    text(OS_X + 8, OS_Y + 40, OS_BLACK, &font_m, "Not built yet.");
    text(OS_X + 8, OS_Y + 64, OS_BLACK, &font_m, "HOME or BACK returns.");
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_HOME || k == K_BACK)
            return GO_HOME;
    }
}

int main(void)
{
    if(!cg_init())
        return 1;
    while(1) {
        int app = home_run();
        if(app < 0)
            break;
        if(app_placeholder(app) == GO_QUIT)
            break;
    }
    cg_quit();
    return 0;
}
