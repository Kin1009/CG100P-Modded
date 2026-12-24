/* V200CORE: opening and closing the parts (parts.h) */
#include "parts.h"
#include "inflate.h"
#include <stdlib.h>
#include <string.h>

char const *part_why(int why)
{
    return why == PART_MISSING ? "It isn't installed"
        : why == PART_OTHER ? "It's from another version of CG100+"
        : why == PART_DAMAGED ? "Its file is damaged"
        : why == PART_MEMORY ? "Not enough memory" : "";
}

#if defined CG_COLD && !defined M2_HOST
#include "cg.h"
#include "../../lib/codemap.h"
#include <gint/kmalloc.h>

extern part_t const part_list[];
extern char const part_set[];           /* "CGSET:1a2b3c4d" */
enum { PARTS_MAX = 16, PAGE = 4096, HEAD = 96, ROW = 32 };
static struct { void *mem, *raw; uint32_t used; } open_[PARTS_MAX];
static uint32_t turn;

static int index_of(late_t const *p)
{
    for(int i = 0; i < PARTS_MAX && part_list[i].pack; i++) if(part_list[i].pack == p) return i;
    return -1;
}

/* zlib's CRC-32, 16 words of table */
static uint32_t crc32(uint8_t const *p, int n)
{
    static uint32_t t[256];
    if(!t[1]) for(uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for(int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        t[i] = c;
    }
    uint32_t c = 0xFFFFFFFFu;
    while(n--) c = t[(c ^ *p++) & 255] ^ (c >> 8);
    return ~c;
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
    /* what the file says it is: only to say why it won't do. Whether it will is for the CRC the add-in was linked with */
    uint8_t *z = room((uint32_t)q->zlen > HEAD ? (uint32_t)q->zlen : HEAD, i);
    if(!z) return PART_MEMORY;
    int why = PART_OK, n = file_read_part(q->file, 0, z, HEAD);
    if(n < 0) why = PART_MISSING;
    else if(n < HEAD || memcmp(z, "CGPARTS\1", 8)) why = PART_DAMAGED;
    else if(memcmp(z + 16, part_set + 6, 8)) why = PART_OTHER;
    else if(file_read_part(q->file, q->at, z, q->zlen) != q->zlen || crc32(z, q->zlen) != q->crc) why = PART_DAMAGED;
    if(why) { kfree(z); return why; }

    uint32_t size = ((uint32_t)q->len + PAGE - 1) & ~(uint32_t)(PAGE - 1);
    void *raw = room(size + PAGE - 1, i);
    if(!raw) { kfree(z); return PART_MEMORY; }
    void *mem = (void *)(((uint32_t)raw + PAGE - 1) & ~(uint32_t)(PAGE - 1));
    if(!cg_codemap_part(q->pack->ram, size, mem)) { kfree(raw); kfree(z); return PART_MEMORY; }
    open_[i].raw = raw;
    open_[i].mem = mem;
    bool ok = zinflate_late(q->pack->ram, q->len, z, q->zlen) == q->len;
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
        if(why) return why;
    }
    open_[i].used = ++turn;
    return PART_OK;
}
bool part_is_open_(late_t const *p) { return index_of(p) < 0 || *p->done; }
bool part_need(late_t const *p) { return part_open_(p, "") == PART_OK; }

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
