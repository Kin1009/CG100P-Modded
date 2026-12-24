/* CG100+ (V110FIN, V110G3D): the text of nearly every file (those CMakeLists.txt lists as COLD and all that are link-time
   optimised), 170 KB, is in the add-in deflated, for its 2 MiB, and inflated once to where the code expects it
   (lib/coldlink.py): before main(), as a constructor, for main() starts with gint's and lib/'s own files and those are
   optimised so too. Nothing before that reads a literal of theirs; this file and inflate.c are not among them. (In the simulator and the giac build the text is as is.) */
#include "inflate.h"
#include "coldstr.h"
#ifdef CG_COLD
#include "../../lib/codemap.h"
#endif
#include <stdbool.h>
#include <stddef.h>

#ifdef CG_COLD
__attribute__((constructor))
#endif
int cold_unpack(void)
{
#ifdef CG_COLD
    extern uint8_t cold_ram[];
    extern uint8_t const cold_z[];
    extern uint32_t const cold_len, cold_zlen;
    static uint8_t done;     /* (no Adler-32 pass: coldlink.py checked it) */
    if(!done) done = zinflate_packed(cold_ram, (int)cold_len, cold_z, (int)cold_zlen) == (int)cold_len;
    return done;
#else
    return 1;
#endif
}

uint8_t late_done;
#ifdef CG_COLD
/* late_z: every late_piece bytes of the text are a zlib stream of their own, its length before it, that refers back
   to the pieces before it (coldlink.py). true: that was
   the last one. (No memory for the decoder: that piece stays empty, 1.3 KB are never missing in practice) */
static bool late_step1(void)
{
    extern uint8_t late_ram[];
    extern uint8_t const late_z[];
    extern uint32_t const late_len, late_piece;
    static uint32_t at, from;
    if(at < late_len) {
        uint8_t const *z = late_z + from;
        int n = (int)((uint32_t)z[0] << 24 | z[1] << 16 | z[2] << 8 | z[3]);
        zinflate_piece(late_ram + at, (int)at, (int)(late_len - at < late_piece ? late_len - at : late_piece), z + 4, n);
        at += late_piece;
        from += 4 + n;
    }
    return at >= late_len;
}
void late_step(void) { if(!late_done) late_done = late_step1(); }
void late_unpack(void) { while(!late_done) late_step(); }
void *packed_ram(uint32_t size)
{
    extern uint8_t const cold_z[], late_z[];
    extern uint32_t const late_zlen;
    /* (coldlink.py puts them side by side; the lengths between them are read no more either) */
    uint32_t a = ((uint32_t)cold_z + 31) & ~31u, e = ((uint32_t)late_z + late_zlen) & ~31u, phys = cg_codemap_phys();
    if(!phys || !late_done || (uint32_t)late_z < a || (uint32_t)late_z - a > 0x10000 || e - a < size) return NULL;
    uint32_t p = a - 0x00300000 + phys;
    for(uint32_t l = p | 0x80000000u; l < (p | 0x80000000u) + size; l += 32) __asm__ volatile("ocbp @%0" :: "r"(l) : "memory");
    return (void *)(p | 0xa0000000u);
}
#else
void late_step(void) { late_done = 1; }
void late_unpack(void) { late_done = 1; }
void *packed_ram(uint32_t size) { (void)size; return 0; }
#endif
