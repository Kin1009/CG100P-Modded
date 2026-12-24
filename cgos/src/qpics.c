/* V200KINBIG: the pictures of Question's list, after Kin1009's idea and style, drawn smaller so that five rows stay on
   the screen (tools/mkqpics.py, which makes qpics.h). They are unpacked together when the list first draws one (QPIC_N
   x 374 bytes of heap), and one is drawn only with its row: a list that moves copies the others. */
#include <gint/display.h>
#include <stdlib.h>
#include "os.h"
#include "inflate.h"
#include "x_solve.h"
#include "qpics.h"
#include "qpics_draw.h"

#define BYTES (QPIC_W / 2 * QPIC_H)
static uint8_t *pics;

bool qpic_draw(int t, int x, int y, bool lit)
{
    if(!pics) {
        uint8_t *p = malloc(QPIC_N * BYTES);
        if(p && zinflate_packed(p, QPIC_N * BYTES, qpic_z, sizeof qpic_z) != QPIC_N * BYTES) { free(p); p = NULL; }
        if(!p) return false;
        pics = p;
    }
    int k = t >= 0 && t < XS_N && qpic_of[t] ? qpic_of[t] - 1 : QPIC_N - 1;
    uint8_t const *s = pics + k * BYTES;
    uint16_t const *pal = qpic_pal[lit];
    uint16_t *d = gint_vram + DWIDTH * (OS_Y + y) + OS_X + x;
    for(int r = 0; r < QPIC_H; r++, d += DWIDTH - QPIC_W)
        for(int c = 0; c < QPIC_W / 2; c++, s++) { *d++ = pal[*s >> 4]; *d++ = pal[*s & 15]; }
    return true;
}
void qpic_free(void) { free(pics); pics = NULL; }
