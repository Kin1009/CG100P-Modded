/* CG100+'s own menu pictures (assets/logos, packed by tools/mklogos.py) */
#ifndef LOGOS_H
#define LOGOS_H

#include <stdbool.h>

#define LOGO_Q 0            /* + Question's type (x_solve.h's XS_ order), 84 x 48 */
#define LOGO_E 55           /* + Equation's extra type (xq_type_name's order), 84 x 48 */
#define LOGO_D 62           /* + Distribution's extra type (xq_dist_name's order), 72 x 48 */
#define LOGO_EACT 64        /* HOME's eActivity, 24 x 32 */
#define LOGO_LINK 65        /* + Link's row (USB Flash, OS Update, Select Connection Mode), 84 x 48 */
#define LOGO_USB 68         /* + Link's state (not connected, cable in, connected), 64 x 24 */
#define LOGO_COUNT 71

/* picture k with its corner at panel pixel (x, y); lit: its selected colours */
void logo_draw(int k, int x, int y, bool lit);

#endif
