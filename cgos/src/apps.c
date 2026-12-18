/* The app table and the stubs for apps that are not built yet. */
#include "apps.h"
#include "osfont.h"
#include <stdio.h>

bool os_extras = true;
char const cg_app_name[] = "CG100+";

char const *const app_names[APP_COUNT] = {
    "Calculate", "Equation", "Distribution", "Statistics", "Graph&Table",
    "Num Ineq", "Recursion", "Conic Graphs", "3D Graph", "Dyna Graph",
    "Spreadsheet", "Database", "Python", "Base-N", "Financial", "Geometry",
    "Prob Sim", "Memory", "System", "Exam Mode", "E-CON5",
};

os_next_t app_placeholder(int app)
{
    key_wait_release();
    os_clear();
    drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    os_text(FR_X + 4, FR_Y + 3, OSF_MENU, OS_WHITE, app_names[app]);
    os_text(FR_X + 8, FR_Y + 34, OSF_MENU, OS_BLACK, "Not built yet. HOME or BACK returns.");
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_HOME || k == K_BACK)
            return GO_HOME;
    }
}

#define STUB(fn, index) __attribute__((weak)) os_next_t fn(void) { return app_placeholder(index); }
STUB(numineq_run, 5)
STUB(g3d_run, 8)
STUB(dyna_run, 9)
STUB(db_run, 11)
STUB(basen_run, 13)
STUB(fin_run, 14)
STUB(memory_run, 17)

/* V1OSAPP (Sayer, 18 Dec): the apps CG100+ doesn't build open Casio's OWN app. The real OS is still
   on the calculator under CG100+: CG100+ ends as it does when left (the app's state and the shared
   variables saved), and the loader has Casio's HOME open the app as if EXE was pressed on it (HOME's
   own checks, Exam Mode's included). HOME, then TOOLS comes back into CG100+. Extras on or off.
   An older loader can't do it (no tag 0x21): a short page says how to do it by hand. Weak, as the
   stubs: a build of CG100+'s own version replaces it. */
char const *os_handoff;         /* main.c: the OS's name of the app to open once CG100+ has ended */

static os_next_t casio_app(int app, char const *os_name)
{
    if(cg_osapp_available()) {
        /* The key that chose the app first comes up: CG100+'s save on the way out is an OS file
           call, and the OS's own keyboard driver runs in it. A key still held there is kept as a
           press, and Casio's app took it as its first key (FRAC drew a fraction mark in Spreadsheet,
           EXE opened its Select Type). lib/keys.c's own wait, not os.h's key_wait_release() macro,
           which only marks the key as held. */
        (key_wait_release)();
        os_handoff = os_name;
        return GO_QUIT;
    }
    char l1[48];
    snprintf(l1, sizeof l1, "Leave CG100+ and open %s", app_names[app]);
    key_wait_release();
    os_clear();
    drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    os_text(FR_X + 4, FR_Y + 3, OSF_MENU, OS_WHITE, app_names[app]);
    os_text(FR_X + 8, FR_Y + 34, OSF_MENU, OS_BLACK, l1);
    os_text(FR_X + 8, FR_Y + 56, OSF_MENU, OS_BLACK, "from Casio's HOME");
    os_text(FR_X + 8, FR_Y + 88, OSF_MENU, 0x001f, "HOME or BACK returns");
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_HOME || k == K_BACK)
            return GO_HOME;
    }
}
#define CASIO(fn, index, name) __attribute__((weak)) os_next_t fn(void) { return casio_app(index, name); }
CASIO(conic_run, 7, "@CONICS")
CASIO(sheet_run, 10, "@SSHEET")
CASIO(python_run, 12, "@PYTHON")
CASIO(geom_run, 15, "@GEOM")
CASIO(probsim_run, 16, "@PROBSIM")
CASIO(econ_run, 20, "@E-CON5")

/* V1ONB: Exam Mode is Casio's own. The loader never starts an add-in in Exam Mode, so CG100+ cannot
   run there, and "Not built yet" here left a student stuck the day of an exam. With the extras on the
   page says so, and OK leaves CG100+ (as HOME > TOOLS > Exit CG100+: the Add-ins list, where HOME is
   Casio's HOME). With them off: the placeholder, as before. Weak, as the stubs: a build with its own
   Exam Mode keeps it */
__attribute__((weak)) os_next_t exam_run(void)
{
    if(!os_extras) return app_placeholder(19);
    static char const *const lines[] = {
        "Exam Mode is Casio's own: CG100+",
        "never runs in it",
        "OK leaves CG100+, then press HOME",
        "and open Exam Mode on Casio's HOME",
        "BACK or HOME returns",
    };
    key_wait_release();
    os_clear();
    drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    os_text(FR_X + 4, FR_Y + 3, OSF_MENU, OS_WHITE, app_names[19]);
    for(int i = 0; i < 5; i++)
        os_text(FR_X + 8, FR_Y + 34 + 22 * i + (i == 4 ? 10 : 0), OSF_MENU, i == 4 ? 0x001f : OS_BLACK, lines[i]);
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_OK || k == K_EXE) return GO_QUIT;
        if(k == K_HOME || k == K_BACK) return GO_HOME;
    }
}

app_t const apps[APP_COUNT] = {
    {"calc", calc_run}, {"equation", eq_run}, {"dist", dist_run}, {"stat", stat_run}, {"gt", gt_run},
    {"numineq", numineq_run}, {"recur", recur_run}, {"conic", conic_run}, {"g3d", g3d_run}, {"dyna", dyna_run},
    {"sheet", sheet_run}, {"db", db_run}, {"python", python_run}, {"basen", basen_run}, {"fin", fin_run},
    {"geom", geom_run}, {"probsim", probsim_run}, {"memory", memory_run}, {"sys", sys_run},
    {"exam", exam_run}, {"econ", econ_run},
};
