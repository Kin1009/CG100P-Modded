/* The app table and the stubs for apps that are not built yet. */
#include "apps.h"
#include "osfont.h"
#include "parts.h"

extern bopti_image_t img_sys_status;

bool os_extras = true;
char const cg_app_name[] = "CG100+";

char const *const app_names[APP_COUNT] = {
    "Calculate", "Equation", "Distribution", "Statistics", "Graph&Table",
    "Num Ineq", "Recursion", "Conic Graphs", "3D Graph", "Dyna Graph",
    "Spreadsheet", "Database", "Python", "Base-N", "Financial", "Geometry",
    "Prob Sim", "Memory", "System", "Exam Mode", "E-CON5",
};

/* An app's page while it is not built: its name in the title bar and one line. V101FIX (Sayer,
   18 Dec): the apps being built for this release say "Not built yet", the others "Coming in a
   future update" (v1osapp's hand-off to Casio's own app is gone: CG100+ never leaves itself). */
static os_next_t app_page(int app, char const *line, char const *line2)
{
    key_wait_release();
    os_clear();
    /* V110POLISH: laid out as an OS app's first screen (My files' empty one): the status bar with the battery, the
       name as the title, the lines at x 12 (it was a black strip with the name and no battery) */
    os_status(&img_sys_status);
    os_text(FR_X, FR_Y + 24, OSF_MATH, 0x001f, app_names[app]);
    os_text(FR_X + 12, FR_Y + 56, OSF_MENU, OS_BLACK, line);
    if(line2) os_text(FR_X + 12, FR_Y + 74, OSF_MENU, OS_BLACK, line2);
    dupdate();
    while(1) {
        int k = key_wait();
        if(k == K_HOME || k == K_BACK)
            return GO_HOME;
    }
}

os_next_t app_placeholder(int app)
{
    return app_page(app, "Not built yet. HOME or BACK returns.", NULL);
}

os_next_t app_coming(int app)
{
    return app_page(app, "Coming in a future update.", "HOME or BACK returns.");
}

/* Weak: building an app means adding a file that defines its run function, nothing else (that
   definition replaces the stub). STUB: "Not built yet"; LATER: "Coming in a future update". */
#define STUB(fn, index) __attribute__((weak)) os_next_t fn(void) { return app_placeholder(index); }
#define LATER(fn, index) __attribute__((weak)) os_next_t fn(void) { return app_coming(index); }
STUB(numineq_run, 5)
STUB(db_run, 11)
STUB(basen_run, 13)
STUB(memory_run, 17)
STUB(exam_run, 19)
LATER(econ_run, 20)

/* These two are a part (docs/ARCHITECTURE.md) */
os_next_t fin_run(void) { return PART_READY(apps, NULL) ? fin_main() : GO_HOME; }
os_next_t geom_run(void) { return PART_READY(apps, NULL) ? geom_main() : GO_HOME; }

app_t const apps[APP_COUNT] = {
    {"calc", calc_run}, {"equation", eq_run}, {"dist", dist_run}, {"stat", stat_run}, {"gt", gt_run},
    {"numineq", numineq_run}, {"recur", recur_run}, {"conic", conic_run}, {"g3d", g3d_run}, {"dyna", dyna_run},
    {"sheet", sheet_run}, {"db", db_run}, {"python", python_run}, {"basen", basen_run}, {"fin", fin_run},
    {"geom", geom_run}, {"probsim", probsim_run}, {"memory", memory_run}, {"sys", sys_run},
    {"exam", exam_run}, {"econ", econ_run},
};
