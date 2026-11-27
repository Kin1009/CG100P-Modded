/* CGOS: shared definitions. The real OS draws 384 x 216; the panel is
   396 x 224, so everything is drawn at an offset with a black border. */
#ifndef CGOS_H
#define CGOS_H

#include "cg.h"

#define OS_W   384
#define OS_H   216
#define OS_X   ((DWIDTH - OS_W) / 2)
#define OS_Y   ((DHEIGHT - OS_H) / 2)
#define OS_WHITE 0xffff
#define OS_BLACK 0x0000

/* The 21 apps of the HOME screen, in the OS's order, then CG100+'s own
   "Add-ins" (opens MPM's add-in list). */
#define APP_COUNT 22
#define APP_ADDINS 21
extern char const *const app_names[APP_COUNT];

typedef enum { GO_HOME, GO_QUIT } os_next_t;

/* What the HOME screen asks main() to do */
#define HOME_TO_CASIO  -2      /* leave CG100+ for the stock OS */

/* HOME screen. Returns the index of the app to open. */
int home_run(void);
/* The OS's list popup over the screen that behind() draws (without dupdate).
   Returns the item picked, or -1 (BACK). */
int popup_menu(char const *title, char const *const *items, int n, void (*behind)(void));
/* Calculate */
os_next_t calc_run(void);
/* An app that is not built yet. */
os_next_t app_placeholder(int app);

#endif
