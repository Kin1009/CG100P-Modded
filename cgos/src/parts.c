/* V200CORE: opening and closing the parts (parts.h) */
#include "parts.h"
#include <stdlib.h>
#include <string.h>

char const *part_why(int why)
{
    return why == PART_MISSING ? "It isn't installed"
        : why == PART_OTHER ? "It's from another version of CG100+"
        : why == PART_DAMAGED ? "Its file is damaged"
        : why == PART_MEMORY ? "Not enough memory" : "";
}

#if (defined CG_COLD || defined CG_PARTS) && !defined M2_HOST
#include "cg.h"
#include "../../lib/codemap.h"
#include <gint/kmalloc.h>

extern part_t const part_list[];
extern char const part_set[];           /* "CGSET:1a2b3c4d" */
enum { PARTS_MAX = 16, PAGE = 4096, HEAD = 96, ROW = 32 };
static struct { void *mem, *raw; uint32_t used; } open_[PARTS_MAX];
static uint32_t turn;
/* A part that would not open: its stubs answer 0 at once, with no look at storage at each key. part_open_ (its app is
   opened) looks again, so a file added meanwhile is found */
static uint8_t failed[PARTS_MAX];

static int index_of(late_t const *p)
{
    for(int i = 0; i < PARTS_MAX && part_list[i].pack; i++) if(part_list[i].pack == p) return i;
    return -1;
}

/* coldlink.py's word_sum: over the packed bytes, whole words, then the bytes left */
static uint32_t sum(uint8_t const *p, int n)
{
    uint32_t s = 0x43472B;
    uint32_t const *w = (uint32_t const *)p;
    for(; n >= 4; n -= 4) s = (s << 5 | s >> 27) + *w++;
    for(p = (uint8_t const *)w; n > 0; n--) s = (s << 5 | s >> 27) + *p++;
    return s;
}

/* An LZ4 block of n bytes unpacked (lib/host/lzpack.c made it, coldlink.py tried it, and sum() says it is that one) */
__attribute__((optimize("O2")))
static int unlz(uint8_t *out, uint8_t const *z, int n)
{
    uint8_t *o = out;
    uint8_t const *end = z + n;
    while(1) {
        int t = *z++, l = t >> 4, b;
        if(l == 15) do l += b = *z++; while(b == 255);
        if(l > 24) { memcpy(o, z, l); o += l; z += l; }
        else for(; l; l--) *o++ = *z++;
        if(z >= end) return (int)(o - out);
        uint8_t const *from = o - (z[0] | z[1] << 8);
        z += 2;
        l = t & 15;
        if(l == 15) do l += b = *z++; while(b == 255);
        l += 4;
        if(l > 24 && o - from >= l) { memcpy(o, from, l); o += l; }
        else {
            if(l & 1) *o++ = *from++;
            for(l >>= 1; l; l--) { o[0] = from[0]; o[1] = from[1]; o += 2; from += 2; }
        }
    }
}

/* Is anything running in it? A return address (or any other word) on the stack that points into it says so */
static bool busy(part_t const *q)
{
    uint32_t a = (uint32_t)q->pack->ram, e = a + (uint32_t)q->len;
    uint32_t here, *s = &here;
    if((uint32_t)s < 0x08100000u || (uint32_t)s >= 0x08200000u) return true;     /* (another stack, a script's: leave all as it is) */
    uint32_t top = 0x0817C000u;
    for(; (uint32_t)s < top; s++) if(*s >= a && *s < e) return true;
    return false;
}

static void shut(int i)
{
    part_t const *q = &part_list[i];
    *q->pack->done = 0;
    cg_codemap_part(q->pack->ram, (uint32_t)q->len, NULL);
    kfree(open_[i].raw);
    open_[i].mem = open_[i].raw = NULL;
}

/* the open part used least recently that nothing runs in; false: there is none */
static bool shut_one(int keep)
{
    int best = -1;
    for(int i = 0; i < PARTS_MAX && part_list[i].pack; i++)
        if(i != keep && open_[i].raw && (best < 0 || open_[i].used < open_[best].used) && !busy(&part_list[i])) best = i;
    if(best >= 0) shut(best);
    return best >= 0;
}

static void *room(uint32_t size, int keep)
{
    void *p;
    while(!(p = kmalloc(size, "_ld1")) && shut_one(keep)) { }
    return p;
}

void parts_make_room(uint32_t size)
{
    void *p = room(size, -1);
    if(p) kfree(p);
}

static int open_part(int i)
{
    part_t const *q = &part_list[i];
    /* what the file says it is: only to say why it won't do. Whether it will is for the sum the add-in was linked with */
    uint8_t *z = room((uint32_t)q->zlen > HEAD ? (uint32_t)q->zlen : HEAD, i);
    if(!z) return PART_MEMORY;
    int why = PART_OK, n = file_read_part(q->file, 0, z, HEAD);
    if(n < 0) why = PART_MISSING;
    else if(n < HEAD || memcmp(z, "CGPARTS\1", 8)) why = PART_DAMAGED;
    else if(memcmp(z + 16, part_set + 6, 8)) why = PART_OTHER;
    else if(file_read_part(q->file, q->at, z, q->zlen) != q->zlen || sum(z, q->zlen) != q->sum) why = PART_DAMAGED;
    if(why) { kfree(z); return why; }

    uint32_t size = ((uint32_t)q->len + PAGE - 1) & ~(uint32_t)(PAGE - 1);
    void *raw = room(size + PAGE - 1, i);
    if(!raw) { kfree(z); return PART_MEMORY; }
    void *mem = (void *)(((uint32_t)raw + PAGE - 1) & ~(uint32_t)(PAGE - 1));
    if(!cg_codemap_part(q->pack->ram, size, mem)) { kfree(raw); kfree(z); return PART_MEMORY; }
    open_[i].raw = raw;
    open_[i].mem = mem;
    bool ok = unlz(q->pack->ram, z, q->zlen) == q->len;
    kfree(z);
    if(!ok) { shut(i); return PART_DAMAGED; }
    /* code: out of the data cache to the memory, and nothing older of it in the instruction cache */
    uint32_t a = (uint32_t)q->pack->ram, e = a + size;
    for(uint32_t l = a; l < e; l += 32) __asm__ volatile("ocbwb @%0" :: "r"(l) : "memory");
    __asm__ volatile("synco" ::: "memory");
    for(uint32_t l = a; l < e; l += 32) __asm__ volatile("icbi @%0" :: "r"(l) : "memory");
    *q->pack->done = 1;
    return PART_OK;
}

int part_open_(late_t const *p, char const *name)
{
    (void)name;
    int i = index_of(p);
    if(i < 0) return PART_OK;           /* (not a part: it is in the add-in) */
    if(!*p->done) {
        int why = open_part(i);
        failed[i] = (uint8_t)why;
        if(why) return why;
    }
    open_[i].used = ++turn;
    return PART_OK;
}
bool part_is_open_(late_t const *p) { return index_of(p) < 0 || *p->done; }
bool part_need(late_t const *p)
{
    int i = index_of(p);
    if(i >= 0 && !*p->done && failed[i]) return false;
    return part_open_(p, "") == PART_OK;
}

#else
bool part_need(late_t const *p) { (void)p; return true; }
bool part_is_open_(late_t const *p) { (void)p; return true; }
void parts_make_room(uint32_t size) { (void)size; }
int part_open_(late_t const *p, char const *name)
{
    (void)p;
#ifdef M2_HOST
    /* SIM_NOPART=name,name: not there; name=2: from another build, and so on (PART_*) */
    char const *e = getenv("SIM_NOPART");
    int n = (int)strlen(name);
    for(; e && *e; e += strcspn(e, ","), e += *e == ',')
        if(!strncmp(e, name, n) && (!e[n] || e[n] == ',' || e[n] == '=')) return e[n] == '=' ? atoi(e + n + 1) : PART_MISSING;
#else
    (void)name;
#endif
    return PART_OK;
}
#endif
