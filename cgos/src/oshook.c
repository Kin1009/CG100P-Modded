/* V1PWR: \\fls0\CUHOOKS.BIN, the OS hook's file (Sayer, 15 Dec: "the OS hook":
   CG100+'s power-off screen when the calculator is switched off outside
   CG100+ too, so users reflash once for 1.0.0).

   The Casio Unlocked OS image (cu-loader, branch v1pwr) has a hook table at
   0xB01000 (layout 1, REPORT-v1pwr.md): the OS's two PowerOff(1) calls
   (SHIFT AC in GetKey, Auto Power Off) go to its stub, which (on batteries,
   out of Exam Mode) reads this file, runs its power-off payload in the off
   message's own scratch and then switches off: PowerOff(0) when the payload
   answers 0. No file, or a stock image: the OS's own off, as ever.

   The file (all big-endian):
     +0  'CUHF', u16 layout 1, u16 entries (1), u32 0, u32 0
     +16 the entry: u16 id 1 (power-off), u16 flags 0, u32 offset 48, u32 size,
         u32 link 0x8C000000, u32 entry (link + offhook_entry), u32 FNV-1a 32
         of the payload, 8 bytes 0
     +48 the payload (offhook_bin, its mode word at +8 set: 1 the picture, 0
         black) */
#include "oshook.h"
#include "os.h"
#include "settings.h"
#include <stdlib.h>
#include <string.h>
#ifndef M2_HOST
#include "cg.h"
#endif

#define HOOK_FILE "CUHOOKS.BIN"
#define HEAD 48

int file_read(char const *name, void *buf, int max);
int file_write(char const *name, void const *data, int size);
int file_delete(char const *name);

static void put32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void put16(uint8_t *p, uint32_t v) { p[0] = v >> 8; p[1] = v; }

int oshook_size(void) { return HEAD + (int)offhook_len; }

void oshook_build(uint8_t *buf, int mode)
{
    memset(buf, 0, HEAD);
    memcpy(buf, "CUHF", 4);
    put16(buf + 4, 1);
    put16(buf + 6, 1);
    uint8_t *e = buf + 16;
    put16(e, 1);
    put16(e + 2, 0);
    put32(e + 4, HEAD);
    put32(e + 8, offhook_len);
    put32(e + 12, 0x8C000000);
    put32(e + 16, 0x8C000000 + offhook_entry);
    memcpy(buf + HEAD, offhook_bin, offhook_len);
    put32(buf + HEAD + 8, mode);
    uint32_t h = 0x811C9DC5;
    for(uint32_t i = 0; i < offhook_len; i++) h = (h ^ buf[HEAD + i]) * 0x01000193;
    put32(e + 20, h);
}

#ifdef M2_HOST
#include <stdlib.h>
bool oshook_present(void) { return getenv("SIM_OSHOOK") != NULL; }
#else
bool oshook_present(void)
{
    /* the table, read from flash (P1), as the stub has it (hooks.S) */
    uint8_t const *t = (uint8_t const *)0x80B01000;
    if(memcmp(t, "CUHK", 4) || t[4] != 0 || t[5] != 1) return false;
    char const *v = cg_os_version();
    uint32_t want = !memcmp(v, "02.20.0000", 10) ? 0x0220 : !memcmp(v, "02.00.0000", 10) ? 0x0200 : 0;
    uint32_t tag = (uint32_t)t[8] << 24 | t[9] << 16 | t[10] << 8 | t[11];
    if(!want || tag != want) return false;
    int slots = t[6] << 8 | t[7];
    for(int i = 0; i < slots && i < 16; i++)
        if(t[16 + 16 * i] == 0 && t[17 + 16 * i] == 1) return true;     /* id 1: power-off */
    return false;
}
#endif

void oshook_sync(void)
{
    if(!oshook_present()) return;
    int v = set_v[SI_OFFANIM];
    bool want = os_extras && v != 2;
    uint8_t got[HEAD + 12];
    int n = file_read(HOOK_FILE, got, sizeof got);
    int size = oshook_size();
    uint8_t *buf = want ? malloc(size) : NULL;
    if(want && !buf) return;
    if(want) oshook_build(buf, v == 1 ? 1 : 0);
    /* the same: the header (its size and sum) and the payload's first words (its mode) */
    bool same = want ? n == (int)sizeof got && !memcmp(got, buf, sizeof got) : n < 0;
    if(!same) {
        bool usb = cg_remote_connected();
        if(usb) cg_remote_stop();
        if(want) file_write(HOOK_FILE, buf, size);
        else file_delete(HOOK_FILE);
        if(usb) cg_remote_start();
    }
    free(buf);
}
