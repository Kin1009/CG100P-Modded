/* V101FILES: USB Flash from inside an add-in.

   Sayer, 18 Dec: "or you can go to the My files app inside the calc and it
   prompts you to plug in". The OS shows "Select Connection Mode" (USB Flash,
   ...) when the cable goes in while one of its own apps waits in GetKey: its
   cable check (02.20 0x802943DA, run from its key loop) posts event 0x756A,
   and GetKey's event dispatcher (0x8022DD40) calls 0x800E9310 for it. That
   function takes no arguments, saves and restores the keyboard state and the
   screen under its popup itself, and on USB Flash runs the whole mass-storage
   session (0x800E9404..: "Preparing USB", the connected screen, "Updating
   Main Memory") before it returns. An add-in on gint never waits in the OS's
   GetKey, so the OS never shows it there: here it is called the way
   lib/power.c calls PowerOff, inside one gint_world_switch(), only on the OS
   whose bytes are known (FNV-1a 32 of the function and the literal pool its
   last part shares with the two functions after it, 0x800E9310..0x800E98A0).

   The cable: 0x8029434C, the OS's own "is the cable in" (USB Flash refuses to
   start without it), is (*(u8 *)0xA4050162 & 2) != 0: a port bit, read here
   directly so it can be polled every few frames. */
#include "usbflash.h"
#include "cg.h"
#include "clock.h"
#include "codemap.h"
#include <gint/gint.h>
#include <gint/display.h>
#include <gint/usb.h>
#include <string.h>
#if defined(GINT_CU_FLASH)
#include <gint/kmalloc.h>
#endif

int gint_cg100_get_CASIOWIN_API(void);

/* The addresses, OS 02.20 and 02.00. The 02.00 ones are the same functions, found by their instructions (all but the
   PC-relative numbers equal, one match each); each is checked against its bytes before it is used. */
typedef struct {
    char version[11];
    int8_t api;
    uint32_t dialog, dialog_fnv;    /* Select Connection Mode, 0x590 bytes */
    uint32_t update, update_fnv;    /* OS Update: f(4), as System > OS Update calls it; 0x140 bytes */
    uint32_t cable, cable_pool;     /* "is the cable in" (0x0C bytes, the same in both), the port in its literal pool */
    /* the keyboard driver's "a key was pressed" word: set when it records a key, tested by the OS's key wait before it
       takes the key; its address in the two pools (02.20: 0x8029ADCE sets it, 0x8029C07A tests it) */
    uint32_t key_pending, key_set, key_test;
    /* V101GEOM3: the driver's own "the key is up": no arguments, no stack, RAM only. It forgets the key and sets the state
       (02.20 0x8C0788C8: 2 = held) to let go; the pending word alone left it at 2, and the next key pressed was lost */
    uint32_t key_up;
    uint32_t warm_pool;             /* where the "started before" word's address is, 0xFD8017C4 in both: 1 = a restart */
    uint32_t open, close, block;    /* BFile_Open, _Close, and the block a file's bytes are in (usbguard.S) */
} usb_os_t;
static usb_os_t const usb_os[] = {
    { "02.20.0000", 3, 0x800E9310, 0x58dded22, 0x800E9674, 0x153051aa, 0x8029434C, 0x80294528,
      0x8C0788C4, 0x8029AFB0, 0x8029C12C, 0x8029B1A2, 0x80293FD8, 0x803985FC, 0x8039877A, 0x80398A1E },
    { "02.00.0000", 2, 0x800E7988, 0x305a3248, 0x800E7CA0, 0x031c5b9c, 0x80230690, 0x8023086C,
      0x8C0773E4, 0x802372F4, 0x80238470, 0x802374E6, 0x8023031C, 0x803338D0, 0x80333A4E, 0x80333CF2 },
};
/* the OS's own restart: notes that it is one, caches and MMU off, and in at its start (0x54 bytes, the same in both) */
#define RESTART     0x80020766u
#define RESTART_FNV 0xecd2da98u
#define PORT        0xA4050162u
#define W32(a)      (*(uint32_t const *)(uintptr_t)(a))

/* the OS's own screen buffer, 384 x 216 (lib/power.c) */
#define OS_VRAM ((uint16_t *)0xAC000000)

static uint32_t fnv1a(uint32_t addr, uint32_t n)
{
    uint8_t const *p = (uint8_t const *)addr;
    uint32_t h = 0x811C9DC5u;
    while(n--) h = (h ^ *p++) * 0x01000193u;
    return h;
}

static bool check(usb_os_t const *o)
{
    char const *v = cg_os_version();
    return v && !memcmp(v, o->version, 10) && gint_cg100_get_CASIOWIN_API() == o->api
        && W32(o->cable_pool) == PORT && W32(o->key_set) == o->key_pending && W32(o->key_test) == o->key_pending
        && fnv1a(o->cable, 0x0C) == 0x6a39e93cu && fnv1a(o->key_up, 0x40) == 0xbbbc7bb6u
        && fnv1a(o->dialog, 0x590) == o->dialog_fnv && fnv1a(o->update, 0x140) == o->update_fnv;
}

/* (V110FIXES: the answer kept: remote.c asks for the cable once a second) */
static usb_os_t const *known(void)
{
    static usb_os_t const *os;
    static bool looked;
    if(!looked) {
        looked = true;
        for(unsigned i = 0; i < sizeof usb_os / sizeof *usb_os; i++) if(check(&usb_os[i])) os = &usb_os[i];
    }
    return os;
}

/* V101GEOM3: a key that went down during a file call (its world switch lets the OS's keyboard driver run) stays "pressed"
   for the OS: the loader's list took it as its first key after "Exit CG100+?" and started CG100+ again */
void cg_os_keys_drop(void)
{
    if(known()) ((void (*)(void))(uintptr_t)known()->key_up)();
}

int cg_usb_cable(void)
{
    if(!known()) return -1;
    return (*(volatile uint8_t *)PORT & 2) != 0;
}

//--- An add-in that runs from flash (usbguard.S) ---------------------------------------

typedef struct {
    int (*call)(int); int arg; int pages; uint32_t const *table; uint16_t const *path;
    int (*open)(uint16_t const *, int); int (*close)(int); int (*block)(int, int, void **); void (*restart)(void);
    uint32_t sum;
} guard_t;
extern char const cg_usbguard_code[], cg_usbguard_end[];
extern char const cg_app_file[];                /* remote.c: this add-in's file */

/* the guard's struct, path and code in RAM that needs no mapping; its uncached address, 0 if there is no room */
static uint32_t guard_make(usb_os_t const *o, int (*call)(int), int arg)
{
#if defined(GINT_CU_FLASH)
    static char const *const arenas[] = { "_ld1", "_ld2", "_ostk" };
    int code = (int)(cg_usbguard_end - cg_usbguard_code), len = (int)strlen(cg_app_file);
    if(!len || len > 31 || W32(o->warm_pool) != 0xFD8017C4u || fnv1a(RESTART, 0x54) != RESTART_FNV
       || fnv1a(o->open, 0x40) != 0x5e2c2f98u
       || fnv1a(o->block, 0x40) != 0x1f955619u) return 0;
    static uint32_t at;                         /* (kept: there is one, for every session) */
    for(unsigned i = 0; !at && i < sizeof arenas / sizeof *arenas; i++) {
        void *p = kmalloc(sizeof(guard_t) + 80 + code + 64, arenas[i]);
        if((uintptr_t)p >> 29 == 4) at = ((uint32_t)(uintptr_t)p + 31) & ~31u;
        else if(p) kfree(p);
    }
    if(!at) return 0;
    guard_t *g = (guard_t *)(uintptr_t)at;
    uint16_t *path = (uint16_t *)(g + 1);
    static char const root[] = "\\\\fls0\\";
    int n = 0;
    for(int i = 0; root[i]; i++) path[n++] = (uint8_t)root[i];
    for(int i = 0; i <= len; i++) path[n++] = (uint8_t)cg_app_file[i];
    memcpy((uint8_t *)path + 80, cg_usbguard_code, code);
    *g = (guard_t){ NULL, arg, cg_codemap_file_pages(), (uint32_t const *)(uintptr_t)gint_cu_flash_table, path,
        (void *)(uintptr_t)o->open, (void *)(uintptr_t)o->close, (void *)(uintptr_t)o->block, (void *)(uintptr_t)RESTART, 0 };
    for(uint32_t a = at; a < at + sizeof *g + 80 + code + 32; a += 32) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
    __asm__ volatile("synco" ::: "memory");
    uint32_t run = ((at + sizeof *g + 80) & 0x1FFFFFFFu) | 0xA0000000u;
    guard_t *u = (guard_t *)(uintptr_t)((at & 0x1FFFFFFFu) | 0xA0000000u);
    ((int (*)(guard_t *))(uintptr_t)run)(u);    /* no call yet: the sum of the pages as they are */
    u->call = call;
    return run;
#else
    (void)o; (void)call; (void)arg;
    return 0;
#endif
}

/* One of the OS's own screens over this add-in's, and back */
static bool os_screen(uint32_t (*which)(usb_os_t const *), int arg)
{
    usb_os_t const *o = known();
    if(cg_files_sandbox || !o) return false;
    int (*call)(int) = (int (*)(int))(uintptr_t)which(o);
    uint32_t run = 0;
    if(cg_flash_mode() && !(run = guard_make(o, call, arg))) return false;
    /* the popup goes over the OS's screen: make it this add-in's (the middle
       384 x 216 of the panel), as lib/power.c does for the off message */
    uint16_t const *src = gint_vram + DWIDTH * ((DHEIGHT - 216) / 2) + (DWIDTH - 384) / 2;
    for(int y = 0; y < 216; y++)
        memcpy(OS_VRAM + 384 * y, src + DWIDTH * y, 384 * 2);
    /* no key held into the popup: the OS takes a key still down as pressed
       (02.20 0x8C0788C0), so the EXE that asked for this would pick USB Flash
       at once (cgemu) */
    key_wait_release();
    /* and a key held during an earlier file call (OK, opening My files: the
       OS's driver runs in every world switch and keeps it as pressed,
       REPORT-v1osapp.md) would close the popup the same way: drop it */
    cg_os_keys_drop();
    cg_clock_os();          /* CLK1: the OS's own clock for its code (as lib/files.c) */
    cg_remote_hold();
    if(run) gint_world_switch(GINT_CALL((void *)(uintptr_t)run,
        (void *)(uintptr_t)(((run - 80 - sizeof(guard_t)) & 0x1FFFFFFFu) | 0xA0000000u)));
    else gint_world_switch(GINT_CALL((void *)call, arg));
    cg_remote_release();
    return true;
}

static uint32_t dialog_of(usb_os_t const *o) { return o->dialog; }
static uint32_t update_of(usb_os_t const *o) { return o->update; }

bool cg_usb_flash(void) { return os_screen(dialog_of, 0); }
bool cg_usb_update(void) { return os_screen(update_of, 4); }
