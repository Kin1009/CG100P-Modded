/* CG100+: shared variables (package P2 fills this in). */
#pragma once
#include "math2d.h"

/* The VARIABLE key's menu: inserts the chosen name at the cursor.
   draw_behind redraws the screen under the popup. */
void varmenu_run(cursor_t *c, void (*draw_behind)(void));
