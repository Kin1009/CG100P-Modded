/* CG100+: the deflated tables (tables.h), calculator only. A table's stream holds: its size, the
   number of pointers, for each its distance from the last (in words) and where it points from where
   the last one did, then the bytes. */
#include "tables.h"
#ifdef TABLES_PACKED
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "inflate.h"
#include "tables_packed.h"

static uint8_t *got[TAB_N];

void const *tables_get(int t)
{
    if(got[t]) return got[t];
    uint32_t const raw = tables_raw[t];
    uint8_t *z = malloc(raw);
    if(!z || zinflate_packed(z, raw, tables_z[t], tables_len[t]) != (int)raw) abort();
    uint8_t const *p = z;
    int n = p[0] << 8 | p[1];
    p += 2;
    uint8_t const *ghi = p, *glo = ghi + n, *hi = glo + n, *lo = hi + n;
    uint8_t *img = z + 2 + 4 * n + (-(2 + 4 * n) & 3);
    uint32_t *at = (uint32_t *)img;
    int to = 0;
    for(int i = 0; i < n; i++) {
        at += ghi[i] << 8 | glo[i];
        to = (int16_t)(to + (hi[i] << 8 | lo[i]));
        *at = (uint32_t)(img + (uint16_t)to);
    }
    return got[t] = img;
}
#endif
