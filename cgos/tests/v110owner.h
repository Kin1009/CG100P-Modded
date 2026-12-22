/* V110FIXES (v110ontest.py): OWNER=1: a made-up name picture, the same for the hook's payload and for CG100+'s renderer */
#include <stdlib.h>
static int test_owner(boot_owner_t *o)
{
    if(!getenv("OWNER")) return 0;
    o->x0 = 61; o->x1 = OWNER_W - 1;
    for(int y = 0; y < OWNER_H; y++)
        for(int x = o->x0; x < o->x1; x++)
            if((x * 7 + y * 13 + (x >> 3) * y) % 5 < 2) o->bits[y][x >> 3] |= 0x80 >> (x & 7);
    return 1;
}
