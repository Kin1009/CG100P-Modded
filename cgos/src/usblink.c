/* V200KINFIX: Link, the USB cable's app: the cable's state, USB Flash (the calculator's storage as a drive on the
   computer) and OS Update. Both are the OS's own (lib/usbflash.c): USB Flash its "Select Connection Mode", which Casio's
   HOME shows when the cable goes in, OS Update what System > OS Update runs. HOME shows that box by itself too, with
   the extras on (link_watch), unless "Pop-up on HOME" is off or the cable is in use by the installer or the rig
   (lib/remote.c): their link works from every screen, Link open or not.

   The app was Kin1009's idea (PR #149, "USB1"); the pictures are tools/mklink.py's. */
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "settings.h"
#include "usblink.h"
#include "cg.h"
#ifndef M2_HOST
#include "usbflash.h"
#endif
#include "elog.h"
#include "parts.h"

extern bopti_image_t img_sys_status, img_link_pics;
void os_save_now(void);         /* keywait.c */
bool python_leave(void (*behind)(void));

/* The OS's screen, over ours. Saved first: the storage is the computer's meanwhile, and an add-in that runs from
   flash starts again when its own file was changed (lib/usbguard.S) */
static bool os_screen(bool (*open)(void))
{
    os_save_now();
    bool ok = open();
    parts_look_again();         /* (V200CORE: the computer may have brought a part, or taken one) */
    /* the popup closes on a key's press: lib's own wait, all keys up, or
       that key (still held) comes back here as a fresh press and EXIT
       would leave My files too (cgemu) */
    (key_wait_release)();
    key_wait_release();
    return ok;
}

int link_flash(void (*draw)(int cable))
{
    key_wait_release();
    ELOG(elog_flush);           /* V101CRASH: the error log is in storage before the computer reads it */
    int cable = cg_usb_cable(), drawn = -2;
    while(1) {
        if(cable != drawn) { draw(cable); dupdate(); drawn = cable; }        /* (V200POWER: not five times a second) */
        /* the cable in (now, or already when this opened), or EXE: the OS's
           own popup; EXE also in case the cable check misses a cable */
        if(cable == 1) break;
        int k = os_key_wait_watch(200);
        if(k == K_HOME) return LINK_HOME;
        if(k == K_BACK || k == K_AC) return LINK_BACK;
        if((k == K_EXE || k == K_OK) && cable == 0) break;
        if(cable >= 0) cable = cg_usb_cable();
    }
    os_screen(cg_usb_flash);
    return LINK_DONE;
}

//--- HOME ----------------------------------------------------------------------------

/* the installer or the rig may be what the cable is for: they speak within this time of its going in */
#define BOX_WAIT_MS 2000
#define BOX_OFF 2               /* SI_OSSAVE's second bit (CG100P.CFG's 80 values are all taken) */
static bool box_on(void) { return !(set_v[SI_OSSAVE] & BOX_OFF); }
static int8_t was = -1;
static bool due;
static uint32_t in_at;

bool link_watched(void) { return os_extras && box_on() && cg_usb_cable() >= 0; }

bool link_watch(bool start)
{
    int c = cg_usb_cable();
    if(start || c == 0) due = false;
    else if(c == 1 && was == 0) { due = true; in_at = cg_ms(); }
    was = (int8_t)c;
    if(!due || (int32_t)(cg_ms() - in_at) < BOX_WAIT_MS) return false;
    due = false;
    return !cg_remote_used();
}

void link_box(void)
{
    ELOG(elog_flush);
    os_screen(cg_usb_flash);
    was = (int8_t)cg_usb_cable();
}

//--- The screen ----------------------------------------------------------------------

enum { ROW_FLASH, ROW_UPDATE, ROW_BOX, NROWS };
static char const *const row_name[NROWS] = { "USB Flash", "OS Update", "Pop-up on HOME" };
static int lsel;
static bool waiting;            /* a row was opened with no cable: it opens when the cable goes in */

static int state_now(void)
{
    return cg_usb_cable() != 1 ? 0 : cg_remote_connected() ? 2 : 1;
}

/* as Equation's Type list: the title, then rows of 48 px with a picture at the right; the cable's state has the line
   between them */
static void link_draw(void)
{
    static char const *const state_name[3] = { "Not connected", "Cable in", "Connected" };
    int st = state_now();
    assets_unpack_img(&img_link_pics);
    os_clear();
    os_status(&img_sys_status);
    os_text(FR_X, FR_Y + 24, OSF_MATH, 0x001f, "Link");
    bool ask = waiting && !st;
    os_text(FR_X + 18, FR_Y + 51, OSF_MENU, ask ? 0x001f : OS_BLACK, ask ? "Plug in the USB cable" : state_name[st]);
    dsubimage(FR_X + at_right(295), FR_Y + 47, &img_link_pics, 0, 192 + 24 * st, 84, 24, DIMAGE_NONE);
    for(int r = 0; r < NROWS; r++) {
        int y = FR_Y + 72 + 48 * r;
        bool s = r == lsel;
        if(s) {
            drect(FR_X, y, FR_X + list_end(false), y + 47, OS_BLACK);
            theme_sel_rect(FR_X, y, FR_X + list_end(false), y + 47);
        }
        os_text(FR_X + 18, y + 15, OSF_MENU, s ? OS_WHITE : OS_BLACK, row_name[r]);
        if(r == ROW_BOX) popup_toggle(FR_X + at_right(344), y + 16, box_on(), s ? OS_WHITE : OS_BLACK);
        else dsubimage(FR_X + at_right(295), y, &img_link_pics, 0, 96 * r + (s ? 48 : 0), 84, 48, DIMAGE_NONE);
    }
}

static void link_open(int row)
{
    waiting = false;
    static char const *const yn[] = { "OK", "Cancel" };
    if(row == ROW_UPDATE && popup_ask("Start OS Update?", yn, 2, link_draw) != 0) return;
    os_screen(row == ROW_UPDATE ? cg_usb_update : cg_usb_flash);
}

bool link_run(int go)
{
    waiting = go >= 0;
    if(go >= 0) lsel = go;
    key_wait_release();
    int shown = -1;
    while(1) {
        int st = state_now();
        if(waiting && st) { link_draw(); dupdate(); link_open(lsel); shown = -1; continue; }
        if(st != shown) { link_draw(); dupdate(); shown = st; }
        int k = os_key_wait_watch(250);
        if(k < 0) continue;
        shown = -1;
        if(waiting && (k == K_BACK || k == K_AC)) { waiting = false; continue; }
        if(k == K_HOME || k == K_BACK) return k == K_HOME;
        int n = k == K_1 ? 0 : k == K_2 ? 1 : k == K_3 ? 2 : -1;
        if(k == K_UP || k == K_DOWN) lsel = list_step(k, lsel, NROWS);
        else if(n >= 0) lsel = n;
        if(k == K_UP || k == K_DOWN) waiting = false;
        if(k != K_OK && k != K_EXE && n < 0) continue;
        if(lsel == ROW_BOX) {
            set_v[SI_OSSAVE] ^= BOX_OFF;
            calc_save_settings();
            continue;
        }
        if(cg_usb_cable() < 0) popup_message("Not on this OS version", "(02.00 and 02.20 only)", link_draw);
        else if(st) link_open(lsel);
        else waiting = true;
    }
}
