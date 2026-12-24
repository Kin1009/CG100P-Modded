/* Question's pictures (qpics.c) */
#pragma once
#include <stdbool.h>
/* type t's picture (34 x 22), its top left corner at x, y of the OS's screen; one without its own gets a plain one.
   false: no memory for them, nothing drawn */
bool qpic_draw(int t, int x, int y, bool lit);
void qpic_free(void);
