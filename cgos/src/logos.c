/* CG100+'s own menu pictures: each is unpacked when it is drawn (4 KB at most, for a moment), so
   they take no RAM the rest of the time. */
#include "os.h"
#include "logos.h"
#include <stdlib.h>
#include "logos_data.h"

_Static_assert(sizeof logos / sizeof *logos == LOGO_COUNT, "logos.h and tools/mklogos.py differ");

/* one block of the LZ format (lib/remote.c's cg_lz_unpack, db_assets.c) */
static int unlz(uint8_t const *s, int slen, uint8_t *dst, int rlen)
{
    uint8_t *d = dst, *de = dst + rlen;
    uint8_t const *se = s + slen;
    while(s < se) {
        int tok = *s++, lit = tok >> 4, b;
        if(lit == 15) do { if(s >= se) return -1; b = *s++; lit += b; } while(b == 255);
        if(lit > se - s || lit > de - d) return -1;
        while(lit--) *d++ = *s++;
        if(s >= se) break;
        if(se - s < 2) return -1;
        int off = s[0] | (s[1] << 8), ml = (tok & 15) + 4;
        s += 2;
        if((tok & 15) == 15) do { if(s >= se) return -1; b = *s++; ml += b; } while(b == 255);
        if(off <= 0 || off > d - dst || ml > de - d) return -1;
        for(int i = 0; i < ml; i++, d++) *d = d[-off];
    }
    return (int)(d - dst);
}

void logo_draw(int k, int x, int y, bool lit)
{
    if(k < 0 || k >= LOGO_COUNT) return;
    int w = logos[k].w, h = logos[k].h;
    if(x < 0 || y < 0 || x + w > DWIDTH || y + h > DHEIGHT) return;
    uint8_t *px = malloc(w * h);
    if(!px) return;
    uint16_t const *pal = logos[k].pal + (lit ? logos[k].npal : 0);
    if(unlz(logos[k].lz, logos[k].size, px, w * h) == w * h)
        for(int r = 0; r < h; r++) {
            uint16_t *v = gint_vram + DWIDTH * (y + r) + x;
            for(int c = 0; c < w; c++) v[c] = pal[px[w * r + c]];
        }
    free(px);
}
