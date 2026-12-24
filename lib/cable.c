/* cg: who has the USB cable: cable.h. The rules for our own link's times are linkplan.h's.

   V200CABLE, the fault this ends (24 Dec 2026, a computer's log full of "device descriptor read, error -110"): coming back from the
   OS, gint_world_switch() powers the USB module and puts back the registers it had before, and usb_close() leaves "pull-up on" in
   them. So once the link had been open, every file call and every battery reading plugged in a device that nobody answered:
   55 times in a minute on HOME, in the middle of whatever Casio's USB Flash or the computer was doing. */
#include "cg.h"
#include "cable.h"
#include "linkplan.h"
#include "usbflash.h"
#include <gint/gint.h>
#include <gint/drivers.h>
#include <gint/clock.h>
#include <gint/intc.h>
#include <gint/usb.h>
#include <gint/usb-ff-bulk.h>
#include <gint/mpu/usb.h>
#include <string.h>
#include <stdio.h>

static bool g_open;             /* the module is on for our link, with or without a computer */
static bool g_want;             /* cg_remote_start: the add-in is up */
static bool g_casio;            /* a session of Casio's */
static bool g_told;             /* "a computer answered" is noted, since the cable went in */
static bool g_rest;             /* the OS ran: the module's clock is on for nothing */
static uint32_t g_check;        /* cg_ms() of the next look */
static uint32_t g_since;        /* opened then */
static uint32_t g_closed_at;
static int g_hold;              /* cg_remote_hold calls not released */
static bool g_was;              /* ... and it was open before the first */
static bool g_heard;            /* a message came since the cable went in, the last at g_heard_at */
static uint32_t g_heard_at;
static int g_closes;            /* times it was closed with nobody talking, since then */
static bool g_out;              /* no cable at the last look */
#define LOOK_MS   1000          /* open: is the cable still in, has a computer come */
#define PROBE_MS  10000         /* an OS whose port is not known: open to look, this often */

__attribute__((weak)) bool cg_link_wanted(void) { return true; }

//--- What happened ---------------------------------------------------------------------

static struct { uint32_t ms; char const *what; uint16_t n; } notes[CG_CABLE_NOTES];
static uint8_t note_at, note_n;

void cg_cable_note(char const *what)
{
    int last = (note_at + CG_CABLE_NOTES - 1) % CG_CABLE_NOTES, before = (last + CG_CABLE_NOTES - 1) % CG_CABLE_NOTES;
    uint32_t now = cg_ms();
    /* a link in use is closed and opened at every save: one pair, counted */
    if(note_n >= 2 && notes[before].what == what && !strncmp(what, "link", 4) && !strncmp(notes[last].what, "link", 4)) {
        notes[before].ms = now;
        if(notes[before].n < 0xffff) notes[before].n++;
        __typeof__(notes[0]) t = notes[before];
        notes[before] = notes[last];
        notes[last] = t;
        return;
    }
    notes[note_at].ms = now;
    notes[note_at].what = what;
    notes[note_at].n = 1;
    note_at = (uint8_t)((note_at + 1) % CG_CABLE_NOTES);
    if(note_n < CG_CABLE_NOTES) note_n++;
}

int cg_cable_text(char *out, int size)
{
    int o = 0;
    if(size > 0) out[0] = 0;
    for(int i = note_n; i > 0; i--) {
        int k = (note_at + CG_CABLE_NOTES - i) % CG_CABLE_NOTES;
        uint32_t ago = cg_ms() - notes[k].ms;
        char l[96];
        int n = snprintf(l, sizeof l, "%u.%u s ago: %s", (unsigned)(ago / 1000), (unsigned)(ago / 100 % 10), notes[k].what);
        if(notes[k].n > 1) n += snprintf(l + n, sizeof l - (size_t)n, " (%u times)", (unsigned)notes[k].n);
        if(o + n + 2 > size) break;
        memcpy(out + o, l, (size_t)n);
        o += n;
        out[o++] = '\n';
        out[o] = 0;
    }
    return o;
}

//--- The module ------------------------------------------------------------------------

extern gint_driver_t drv_usb;                   /* gint */
extern void usb_pipe_init_transfers(void);

/* No pull-up, whatever gint put back. The clock is left to the next key wait (2 ms of waiting in hpoweroff, not at every call) */
static void module_quiet(void)
{
    if(g_open || !drv_usb.hpowered()) return;
    SH7305_USB.SYSCFG.word = 0;
    g_rest = true;
}

static void link_close(char const *why)
{
    if(g_open) {
        cg_mark(CG_MARK_LINK);
        /* usb_close() waits, for ever, for every transfer to end: one cut off by the computer going away
           never does. Everything here is sent and waited for in place, so none is ours any more */
        usb_pipe_init_transfers();
        /* off the bus first, its interrupts too (V200REAL): these registers are what gint puts back after the next OS call */
        intc_priority(INTC_USB, 0);
        SH7305_USB.INTENB0.word = 0;
        SH7305_USB.BRDYENB = 0;
        SH7305_USB.BEMPENB = 0;
        SH7305_USB.SYSCFG.DPRPU = 0;
        SH7305_USB.SYSCFG.USBE = 0;
        usb_close();
        cg_mark(0);
        g_closed_at = cg_ms();
        cg_cable_note(why);
    }
    g_open = false;
    memset(cg_remote_rows, 0, sizeof cg_remote_rows);
}

static bool link_open(void)
{
    if(g_open) return true;
    if(g_hold || g_casio) return false;
    cg_remote_opening();    /* (a file is read once: before, never while it is open) */
    cg_clock_os();          /* CLK1: the USB link only ever runs at the OS's clock */
    usb_interface_t const *interfaces[] = { &usb_ff_bulk, NULL };
    cg_mark(CG_MARK_LINK);
    g_open = (usb_open(interfaces, GINT_CALL_NULL) == 0);       /* (does not wait for a computer) */
    cg_mark(0);
    g_since = cg_ms();
    if(g_open) cg_cable_note("link opened");
    return g_open;
}

/* VBUS as the module sees it (valid while it is on). It bounces as a plug goes in or out: gone is gone three times */
static bool vbus(void)
{
    for(int i = 0; i < 3; i++) {
        if(SH7305_USB.INTSTS0.VBSTS) return true;
        sleep_us(5000);
    }
    return false;
}

/* Closed because nobody was there, or for a session: not back in a moment, as after a save */
static uint32_t later(void)
{
    if(!g_closes) g_closes = 1;
    return cg_ms() + (uint32_t)cg_link_wait(g_closes++);
}

//--- The OS ----------------------------------------------------------------------------

/* Every hold is followed by one release; they nest: one close for several calls */
void cg_remote_hold(void)
{
    if(g_hold++) return;
    g_was = g_open;
    link_close("link closed: the OS has work");
}

void cg_remote_release(void)
{
    if(g_hold <= 0 || --g_hold || !g_was) return;
    uint32_t now = cg_ms();
    if(cg_link_recent(g_heard, g_heard_at, now, CG_LINK_USED_MS)) { g_check = now; return; }    /* (at the next key wait) */
    g_check = now + cg_link_wait(g_closes++);
}

int cg_os_run(gint_call_t call)
{
    cg_remote_hold();
    int r = gint_world_switch(call);
    module_quiet();
    cg_remote_release();
    return r;
}

//--- Our link --------------------------------------------------------------------------

/* cg_init: nothing is opened yet, the add-in has files to read first: the first key wait does (rule 3) */
bool cg_remote_start(void)
{
    module_quiet();
    g_want = true;
    g_check = cg_ms();
    g_out = cg_usb_cable() == 0;
    return false;
}

void cg_remote_stop(void)
{
    g_want = false;
    link_close("link closed: CG100+ leaves");
}

/* BAT1: from cg_idle(), so only while the add-in waits for keys */
void cg_remote_idle(void)
{
    if(g_rest) {
        g_rest = false;
        if(!g_open && drv_usb.hpowered()) drv_usb.hpoweroff();
    }
    if(!g_want || g_hold || g_casio) return;
    if(!cg_link_wanted()) {
        if(g_open) link_close("link closed: Remote is off");
        g_closes = 0;
        g_check = cg_ms();
        return;
    }
    uint32_t now = cg_ms();
    if((int32_t)(now - g_check) < 0) {
        /* waiting to open an unused link again: a cable pulled out and put back starts afresh */
        static uint32_t look;
        if(g_open || (int32_t)(now - look) < LOOK_MS) return;
        look = now;
        int c = cg_usb_cable();
        if(c == 0) g_out = true;
        if(c != 1 || !g_out) return;
    }
    int cable = cg_usb_cable();         /* 1, 0, or -1: not known on this OS */
    if(g_open) {
        g_check = now + LOOK_MS;
        if(usb_is_open() && !g_told) { g_told = true; cg_cable_note("a computer answered"); }
        if(cable == 0 || !vbus()) {
            link_close("link closed: the cable is out");
            g_out = true;
            g_check = now + (cable < 0 ? PROBE_MS : LOOK_MS);
        }
        else if(!usb_is_open() && (int32_t)(now - g_since) >= CG_LINK_HOST_MS) {
            link_close("link closed: no computer answered");    /* a charger, or a computer asleep */
            g_check = later();
        }
        return;
    }
    if(cable == 0) { g_out = true; g_check = now + LOOK_MS; return; }
    if(cable == 1 && g_out) { g_out = g_told = g_heard = false; g_closes = 0; }
    else if(g_closes > 1 && (int32_t)(now - key_last_at) < CG_LINK_KEYS_MS) { g_check = now + LOOK_MS; return; }
    /* V200SNAP: opening it takes a while: not in the second after a key (or after ON), unless it is in use */
    if(key_last_at && !cg_link_recent(g_heard, g_heard_at, now, CG_LINK_USED_MS) && (int32_t)(now - key_last_at) < 1000) return;
    if(g_closed_at && now - g_closed_at < CG_LINK_GAP_MS) return;
    if(!link_open()) {
        g_check = now + PROBE_MS;
        return;
    }
    g_check = cg_ms() + LOOK_MS;
    if(cable == 1) return;
    /* the port is not known: open for a moment to read VBUS */
    sleep_us(10000);
    if(!vbus()) {
        link_close("link closed: no cable");
        g_check = cg_ms() + PROBE_MS;
    }
}

/* sys.c: the key wait looks at the link every tick (else it sleeps as with no cable: a message's
   interrupt wakes it) */
bool cg_remote_busy(void)
{
    uint32_t now = cg_ms();
    return g_open && (cg_link_recent(g_heard, g_heard_at, now, CG_LINK_BUSY_MS)
        || (int32_t)(now - g_since) < CG_LINK_ENUM_MS || cg_files_sandbox);
}

/* CLK1: the module is on for our link */
bool cg_remote_open(void) { return g_open; }
bool cg_remote_connected(void) { return g_open && usb_is_open(); }
/* V200KINFIX: somebody talks over the link (the rig, cg100-remote), or its replay has the calculator */
bool cg_remote_used(void)
{
    return cg_files_sandbox || cg_link_recent(g_heard, g_heard_at, cg_ms(), CG_LINK_USED_MS);
}

void cg_cable_heard(void)
{
    g_heard = true;
    g_heard_at = cg_ms();
    g_closes = 0;
}

void cg_cable_lost(void)
{
    link_close("link closed: the computer stopped reading");
    g_heard = false;
    g_check = later();
}

//--- Casio's sessions ------------------------------------------------------------------

void cg_cable_casio(bool on)
{
    if(on) {
        link_close("link closed: for Casio's screen");
        uint32_t gone = cg_ms() - g_closed_at;
        if(g_closed_at && gone < CG_LINK_GAP_MS) sleep_us((uint64_t)(CG_LINK_GAP_MS - gone) * 1000);
    }
    g_casio = on;
    /* our link, if it is wanted, only when the cable has been out or nobody has pressed a key for a while */
    if(!on) { g_heard = false; g_check = later(); }
}

cg_cable_t cg_cable_state(void)
{
    if(g_casio) return CG_CABLE_CASIO;
    if(cg_usb_cable() == 0) return CG_CABLE_OUT;
    if(g_open) return usb_is_open() ? CG_CABLE_LINKED : CG_CABLE_ASKING;
    return cg_usb_cable() == 1 ? CG_CABLE_IN : CG_CABLE_OUT;
}
