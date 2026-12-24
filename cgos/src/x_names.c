/* V200CORE: what the menus and searches show of Question's solver while its part is closed or not installed (parts.h): the questions' names,
   the names and pictures of the types it adds to Equation and Distribution. Nothing here opens it. */
#include "os.h"
#include "x_eqx.h"
#include "x_solve.h"
#include "board.h"
#include "parts.h"
#include "cs.h"
#include <gint/display.h>
#include <string.h>

/* With no part there are no questions: no list, no search has them */
int xs_shown(void) { return !PART_THERE(solve) ? 0 : board()->edx ? XS_N : XS_NAPPROX; }
/* one tool for each job: where Edexcel's own does more of what 9MA0 asks, AQA's is not in its lists (a domain with <, the
   composite's value and range; two curves that meet, sets of values; AB, BC and AD with their lengths and the perimeter) */
int xs_kept(int t)
{
    return !board()->edx ? t : t == XS_FUNC ? XS_EFUNC : t == XS_DISC ? XS_CROSS : t == XS_SHAPE ? XS_VECT : t;
}
bool xs_hidden(int t) { return !xs_shown() || xs_kept(t) != t || (t == XS_P3LDS && board()->edx) || (t == XS_DISCR && !dm_there()); }       /* (the cars are AQA's large data set: Edexcel's is in Database) */

/* k: 0 the name in the lists, 1 the shorter one over its form. (Edexcel's own, if it has one: as x_eqx.c's sform()) */
static char const *solve_text(int t, int k)
{
    part_kept_t const *e = PART_KEPT(eforms);
    if(t < 0 || t >= XS_N) return "";
    if(t == XS_VTGRAPH && board_gcse()) return PART_KEPT(gform)->text[k];
    return (board()->edx && t < e->n && *e->text[2 * t] ? e : PART_KEPT(sforms))->text[2 * t + k];
}
char const *xq_solve_name(int t) { return solve_text(t, 0); }
char const *xq_solve_title(int t) { return solve_text(t, 1); }

static char const *const type_name[XQ_NTYPES] = { "Trig Solve", "Simultaneous (Curves)", "Circle", "Numerical Methods",
    "Lines and Points", "Area", "Differential Equation" };     /* NOV3FIX3: Area */     /* NOV2FIX3: Lines and Points before DE (DE stays last: UP from Simultaneous) */
char const *xq_type_name(int k) { return type_name[k]; }

/* V110POLISH: their pictures, drawn as Casio's next to them (tools/mkxqicons.py: its letters, its blues, its
   2 px axes and filled shapes): 84 x 48, Equation's seven, then Distribution's two (72 wide). A lit row's are the
   same shapes with the colours changed (xq_lit) */
extern bopti_image_t img_xq_icons;
#include "xq_lit.h"
static void xq_icon(int row, int x, int y, int w, bool lit)
{
    if(!assets_unpack_img(&img_xq_icons)) return;
    dsubimage(FR_X + x, FR_Y + y, &img_xq_icons, 0, 48 * row, w, 48, DIMAGE_NONE);
    for(int r = 0; lit && r < 48 && FR_Y + y + r < DHEIGHT; r++) for(int c = 0; c < w; c++) {
        uint16_t *p = gint_vram + DWIDTH * (FR_Y + y + r) + FR_X + x + c;
        int k = 0;
        while(k < 15 && xq_lit[k][0] != *p) k++;
        *p = xq_lit[k][1];
    }
}
void xq_type_icon(int k, int x, int y, bool lit) { xq_icon(k, x, y, 84, lit); }

char const *xq_dist_name(int k) { return k ? "Continuous pdf" : "Discrete (Table)"; }
void xq_dist_icon(int k, int x, int y, bool lit) { xq_icon(XQ_NTYPES + k, x, y, 72, lit); }
