/* V1PWR: CG100+'s power-off picture when the calculator is switched off
   outside CG100+ (Sayer, 15 Dec: the OS hook; "the huge v1.0.0 update").

   The Casio Unlocked OS image (cu-loader, src/blob/hooks.S) hooks the OS's
   PowerOff(1) calls: SHIFT AC in GetKey and Auto Power Off. On batteries, out
   of Exam Mode, it reads \\fls0\CUHOOKS.BIN, which CG100+ writes (oshook.c),
   puts this payload in the scratch the OS's own off message uses (the VRAM's
   memory, 0x8C000000, 162 KB: the VRAM is kept in SPU and on-chip RAM, as the
   message keeps it) and calls hook_main with every interrupt masked. Its
   answer: 0 = the OS's PowerOff(0) (the same off, no message: the picture is
   this one's), anything else = the OS's own off message. The VRAM is put back
   after it, so on ON the OS shows its screen as it always does.

   The picture is boot.c's own, built here with BOOT_HOOK: the same renderer,
   the same frames as in CG100+ (v1pwrtest.py compares them). There is no
   room for a whole frame, so every row goes to the panel as it is drawn: the
   still while boot_still draws it (taking the boxes' pixels as it goes), then
   each frame's rows. Frames are timed by the RTC's 128 Hz counter (the OS's
   timers do not run here), one every OFF_FRAME_MS as in CG100+; a late one
   is skipped to the next moment, as there.

   Modes (the word at +8 of the payload, set by CG100+ as it writes the
   file): 1 = the picture (Power-off Effect "CG100+"), 0 = the panel black at
   once (Power-off Effect "Off"). Power-off Effect "Casio": no file. */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define DWIDTH  396
#define DHEIGHT 224
#define CGOS_H
#define BOOT_HOOK
#define BOOT_NO_PLAY

void *memcpy(void *d, void const *s, size_t n);
void *memset(void *d, int c, size_t n);
int memcmp(void const *a, void const *b, size_t n);

#include "../src/boot.c"

/* ---- the panel (gint's r61524.c protocol). HOOK_HOST: the host test's
   stand-in (v1pwrtest.py), a 396 x 224 panel with the same window */
#ifdef HOOK_HOST
uint16_t host_panel[W * H];
int host_win0, host_win1, host_at, host_rows, host_window_calls;
uint32_t host_us, host_row_us;   /* the host clock, and what a row sent costs on it */
static int newpanel;
static void panel_open(void) { newpanel = 1; }
static void panel_close(void) {}
static void panel_window(int y0, int y1)
{
    host_win0 = y0; host_win1 = y1; host_at = y0 * W; host_window_calls++;
}
static void panel_row(uint16_t const *row)
{
    for(int x = 0; x < W; x++) {
        if(host_at < (host_win1 + 1) * W) host_panel[host_at] = row[x];
        host_at++;
    }
    host_rows++;
    host_us += host_row_us;
}
static void panel_black(int n) { for(int i = 0; i < n; i++) host_panel[host_at++] = 0; }
uint32_t host_ms(void);
void host_frame(int t);         /* the panel after each frame (t: its moment) */
static uint32_t now_ms(void) { return host_ms(); }
#define HOST_FRAME(t) host_frame(t)
static void clock_start(void) {}
#else
#define DISPLAY ((volatile uint16_t *)0xB4000000)
#define PRDR    ((volatile uint8_t *)0xA405013C)
#define R64CNT  ((volatile uint8_t *)0xA413FEC0)
#define CHCR0   ((volatile uint32_t *)0xFE00802C)

static inline void synco(void) { __asm__ volatile("synco" ::: "memory"); }

static void sel(uint16_t reg)
{
    *PRDR &= ~0x10;
    synco();
    *DISPLAY = reg;
    synco();
    *PRDR |= 0x10;
    synco();
}

/* new panels (2025-2026, version 50 or 82) take 0x2a / 0x2b windows; the
   old R61524 HSTART..VEND (mirrored), which the OS's own drawing relies on:
   kept and put back */
static int newpanel;
static uint16_t win[4];

static void panel_open(void)
{
    /* a transfer of the OS's still going: let it end (DMA channel 0, the
       panel's: enabled and not ended) */
    for(int i = 0; i < 2000000 && (*CHCR0 & 3) == 1; i++) {}
    sel(0x00da);
    (void)*DISPLAY;
    uint16_t v = *DISPLAY;
    newpanel = v == 50 || v == 82;
    if(!newpanel)
        for(int i = 0; i < 4; i++) { sel(0x210 + i); win[i] = *DISPLAY; }
}

static void panel_close(void)
{
    if(!newpanel)
        for(int i = 0; i < 4; i++) { sel(0x210 + i); *DISPLAY = win[i]; }
}

static void panel_window(int y0, int y1)
{
    if(newpanel) {
        sel(0x002a);
        *DISPLAY = 0; synco();
        *DISPLAY = 0; synco();
        *DISPLAY = (395 >> 8) & 3; synco();
        *DISPLAY = 395 & 0xff; synco();
        sel(0x002b);
        *DISPLAY = (y0 >> 8) & 3; synco();
        *DISPLAY = y0 & 0xff; synco();
        *DISPLAY = (y1 >> 8) & 3; synco();
        *DISPLAY = y1 & 0xff; synco();
        sel(0x002c);
    }
    else {
        uint16_t const v[4] = { 0, 395, (uint16_t)y0, (uint16_t)y1 };
        for(int i = 0; i < 4; i++) { sel(0x210 + i); *DISPLAY = v[i]; }
        sel(0x200); *DISPLAY = 0;
        sel(0x201); *DISPLAY = 0;
        sel(0x202);
    }
}

static void panel_row(uint16_t const *row)
{
    for(int x = 0; x < W; x++) *DISPLAY = row[x];
}

static void panel_black(int n)
{
    for(int i = 0; i < n; i++) *DISPLAY = 0;
}

/* the RTC's 64 Hz divider counts 128 a second (bits 0-6); read until two
   reads agree (it may move under a read) */
static uint32_t ticks;
static uint8_t last;
static uint8_t r64(void)
{
    uint8_t a, b;
    do { a = *R64CNT & 0x7f; b = *R64CNT & 0x7f; } while(a != b);
    return a;
}
static void clock_start(void) { last = r64(); ticks = 0; }
#define HOST_FRAME(t) ((void)0)
static uint32_t now_ms(void)
{
    uint8_t v = r64();
    ticks += (uint8_t)(v - last) & 0x7f;
    last = v;
    return ticks * 1000 / 128;
}
#endif

/* ---- the rows */
static uint16_t rowbuf[W] __attribute__((aligned(32)));   /* (rows are written in pairs of pixels) */
static bool still_rows;          /* boot_still is drawing: take the boxes' pixels */

uint16_t *boot_row(int y) { (void)y; return rowbuf; }
void boot_rows(int y0, int y1) { panel_window(y0, y1 - 1); }
void boot_row_done(int y, uint16_t *row)
{
    if(still_rows) {
        if(y == 0) off_boxes();      /* (boot_still has set mark_box by now) */
        off_still_row(y, row);
    }
    panel_row(row);
}

/* ---- memory: the area after this payload's own bytes and bss */
static uint8_t *heap, *heap_end;
void *boot_hook_alloc(unsigned n)
{
    uint8_t *p = (uint8_t *)(((uintptr_t)heap + 31) & ~(uintptr_t)31);
    if(p + n > heap_end) return NULL;
    heap = p + n;
    return p;
}

/* ---- the entry */
typedef struct {
    uint32_t size;              /* 32 */
    uint16_t abi, id;           /* 1, 1 (power-off) */
    uint32_t flags;             /* bit 0: Auto Power Off (else SHIFT AC) */
    uint32_t os;                /* 0x0220, 0x0200 */
    uint32_t r4;                /* PowerOff's r4 (1) */
    uint32_t area0, area1;      /* the area: this payload from area0 */
    uint32_t payload;           /* its bytes (bss after them) */
} hook_ctx_t;

extern uint32_t hook_mode;      /* (offhook_start.S: the header's word) */
extern uint8_t __bss_start[], __bss_end[];

#ifndef HOOK_HOST
__attribute__((section(".text.main")))
#endif
int hook_main(hook_ctx_t const *ctx)
{
    if(ctx->size < 32 || ctx->abi != 1 || ctx->id != 1) return 1;
#ifndef HOOK_HOST
    if((uintptr_t)__bss_end > ctx->area1) return 1;
    memset(__bss_start, 0, __bss_end - __bss_start);
    heap = __bss_end;
    heap_end = (uint8_t *)ctx->area1;
#else
    static uint8_t host_heap[0x20000];
    heap = host_heap; heap_end = host_heap + sizeof host_heap;
    crt = NULL;
#endif
    panel_open();
    clock_start();
    if(hook_mode != 1 || !(crt = crt_alloc())) {
        /* Off (or no room for the tables, which the test rules out): black */
        panel_window(0, H - 1);
        panel_black(W * H);
        HOST_FRAME(-1);
        panel_close();
        return 0;
    }
    /* the still, to the panel as it is drawn (the cut) */
    panel_window(0, H - 1);
    still_rows = true;
    boot_still();
    still_rows = false;
    HOST_FRAME(0);
    uint32_t t0 = now_ms();
    off_tables();
    off_src = NULL;
    off_shown = true;
    lit0 = 0; lit1 = H;
    /* a frame every OFF_FRAME_MS from the cut, each at its moment; a late
       one goes at once and the next is the one after the time it is then */
    for(int k = 1; ; ) {
        int t = k * OFF_FRAME_MS < OFF_MS ? k * OFF_FRAME_MS : OFF_MS;
        while((int)(now_ms() - t0) < t) {}
        int r[2];
        off_frame(t, NULL, r);
        HOST_FRAME(t);
        if(t >= OFF_MS) break;
        int now = (int)(now_ms() - t0);
        k = now >= (k + 1) * OFF_FRAME_MS ? now / OFF_FRAME_MS + 1 : k + 1;
    }
    panel_close();
    return 0;
}

/* ---- what the compiler may call */
#ifndef HOOK_HOST
void *memcpy(void *d, void const *s, size_t n)
{
    uint8_t *a = d; uint8_t const *b = s;
    if(!(((uintptr_t)a | (uintptr_t)b | n) & 3)) {
        uint32_t *a4 = d; uint32_t const *b4 = s;
        for(size_t i = 0; i < n / 4; i++) a4[i] = b4[i];
        return d;
    }
    for(size_t i = 0; i < n; i++) a[i] = b[i];
    return d;
}
void *memset(void *d, int c, size_t n)
{
    uint8_t *a = d;
    if(!(((uintptr_t)a | n) & 3)) {
        uint32_t v = (uint8_t)c * 0x01010101u, *a4 = d;
        for(size_t i = 0; i < n / 4; i++) a4[i] = v;
        return d;
    }
    for(size_t i = 0; i < n; i++) a[i] = (uint8_t)c;
    return d;
}
int memcmp(void const *a, void const *b, size_t n)
{
    uint8_t const *x = a, *y = b;
    for(size_t i = 0; i < n; i++) if(x[i] != y[i]) return x[i] - y[i];
    return 0;
}
void *malloc(size_t n) { return boot_hook_alloc(n); }
void free(void *p) { (void)p; }
#endif
