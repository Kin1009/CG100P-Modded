/* CG100+ (V110FIN, V110G3D): the text of nearly every file (those CMakeLists.txt lists as COLD and all that are link-time
   optimised), 170 KB, is in the add-in deflated, for its 2 MiB, and inflated once to where the code expects it
   (lib/coldlink.py): before main(), as a constructor, for main() starts with gint's and lib/'s own files and those are
   optimised so too. Nothing before that reads a literal of theirs; this file and inflate.c are not among them. (In the simulator and the giac build the text is as is.) */
#include "inflate.h"
#include "coldstr.h"
#ifdef CG_COLD
#include "../../lib/codemap.h"
#include "../mpy129/mpy129.h"
#endif
#include <stdlib.h>
#include <string.h>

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

uint8_t late_quiet, late_runs;
#if defined CG_COLD || defined CG_LATE_TEST
static late_t const *there, *at_work;       /* of the packs that share the area: the one in it, the one whose code runs */
#ifdef CG_LATE_TEST
void late_unpack(late_t const *p, late_t const *over);      /* (tests/latetest.py) */
#else
static void late_unpack(late_t const *p, late_t const *over)
{
    if(over) *over->done = 0;
    late_runs++;
    *p->done = zinflate_late(p->ram, p->len, p->z, p->zlen) == p->len;      /* (coldlink.py checked the stream) */
    /* code: out of the data cache to the memory, then what the instruction cache has of the pack before it is dropped */
    uint8_t *end = p->ram + p->len;
    if(p->code == end) return;
    for(uint8_t *a = (uint8_t *)((uintptr_t)p->code & ~31u); a < end; a += 32) __asm__ volatile("ocbwb @%0" :: "r"(a) : "memory");
    __asm__ volatile("synco" ::: "memory");
    for(uint8_t *a = (uint8_t *)((uintptr_t)p->code & ~31u); a < end; a += 32) __asm__ volatile("icbi @%0" :: "r"(a) : "memory");
}
uint8_t *late_copy(late_t const *p)
{
    int n = p->code - p->ram;               /* the constants only; the decoder stops up to a whole match before its end */
    if(n < p->len) n += 258;
    if(n > p->len) n = p->len;
    uint8_t *m = malloc((size_t)n);
    late_runs++;
    if(m) zinflate_late(m, n, p->z, p->zlen);
    return m;
}
#endif
static void late_put(late_t const *p)
{
    late_t const *over = p->share && there != p ? there : NULL;
    if(p->share) there = p;
    if(!*p->done) late_unpack(p, over);
}
late_t const *late_enter(late_t const *p)
{
    late_t const *was = at_work;
    if(!p) return was;
    if(p->share) at_work = p;
    late_put(p);
    return was;
}
void late_leave(late_t const **was)
{
    at_work = *was;
    if(at_work) late_put(at_work);
}
char const *late_text(char const *s)
{
    static char t[8][64];
    static int k;
    k = (k + 1) & 7;
    strncpy(t[k], s, sizeof t[0] - 1);
    return t[k];
}
#endif

#ifdef CG_COLD
void late_step(void)
{
    extern late_t const *const late_list[];
    extern late_t const late_solve;
    static int at;
    late_t const *p = late_list[at];
    if(p) { at++; if(!*p->done) late_unpack(p, NULL); }
    else if(at_work) late_quiet = 1;            /* (an app of the shared area is open: the rest when it is asked for) */
    else if(!sci_index_step()) { if(!there) late_put(&late_solve); late_quiet = 1; }
}
void *packed_ram(uint32_t size)
{
    extern uint8_t const cold_z[], packed_end[];
    uint32_t a = ((uint32_t)cold_z + 31) & ~31u, phys = cg_codemap_phys();
    if(!phys || !late_quiet || ((uint32_t)packed_end & ~31u) - a < size) return NULL;
    uint32_t p = a - 0x00300000 + phys;
    for(uint32_t l = p | 0x80000000u; l < (p | 0x80000000u) + size; l += 32) __asm__ volatile("ocbp @%0" :: "r"(l) : "memory");
    return (void *)(p | 0xa0000000u);
}
static uint32_t lent_to;        /* bytes of the area that were lent */
void *late_lend(int i, uint32_t size)
{
    extern uint8_t far_ram[];
    extern late_t const *const late_list[];
    extern late_t const late_catalog;           /* (the first behind the interpreters' packs) */
    uint8_t *a = far_ram + (uint32_t)i * size, *end = a + size;
    uint32_t phys = cg_codemap_ram(a);
    if(!phys || end > late_catalog.ram || (i && (mpy_running() || mpy129_running()))) return NULL;
    if(there && a < there->ram + there->len) { *there->done = 0; there = NULL; }
    for(int k = 0; late_list[k]; k++) {
        late_t const *p = late_list[k];
        if(p->ram < end && p->ram + p->len > a) *p->done = 0;
    }
    for(uint8_t *l = a; l < end; l += 32) __asm__ volatile("ocbp @%0" :: "r"(l) : "memory");   /* (its cache lines are under this address) */
    lent_to = (uint32_t)(end - far_ram);
    return (void *)(phys | 0xa0000000u);
}
void late_back(void)
{
    extern uint8_t far_ram[];
    /* (the frames were drawn at the P1 address: their lines go before the packs' come) */
    for(uint32_t l = cg_codemap_ram(far_ram) | 0x80000000u, end = l + lent_to; l < end; l += 32) __asm__ volatile("ocbp @%0" :: "r"(l) : "memory");
    lent_to = 0;
    if(at_work && !there) late_put(at_work);
}
#else
void late_step(void) { late_quiet = 1; }
void *packed_ram(uint32_t size) { (void)size; return NULL; }
void *late_lend(int i, uint32_t size) { (void)i; (void)size; return NULL; }
void late_back(void) { }
#endif
