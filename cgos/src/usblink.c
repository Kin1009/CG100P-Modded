/* CG100+ (USB1): the USB cable (usblink.h).

   The cable is seen by lib's remote link (lib/remote.c: it reads VBUS, every PROBE_MS here with no cable).
   A cable put in while CG100+ waits for a key opens the OS's own Select Connection Mode box over the
   screen (cg_usb_popup: the OS's USBConnectPopup, the call Casio Unlocked's loader makes), so USB Flash
   and the OS's other modes are the OS's. Not on the Link screen, which is that box as a screen.

   Link: "USB: Connected" (a computer answered), "USB: Cable in" (power only so far) or "USB: Not
   connected", each with its picture, then the two ways in: USB Flash (the calculator's files as a drive on
   the computer) and OS Update. Both open the OS's box, where the row of the same name is picked: the
   OS's modes can only be started from it. */
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "usblink.h"
#include "logos.h"
#include "settings.h"
#include "lock.h"
#include <string.h>

#define PROBE_MS 3000           /* no cable: look this often (the USB module is on 10 ms of it) */
#define LINK_PROBE_MS 250       /* ... while Link is open: the state is redrawn when it changes */

extern bopti_image_t img_sys_status;
void home_addins_load(void);

static bool in_link;

void usb_start(void)
{
    cg_usb_probe_ms(PROBE_MS);
}

int usb_idle_next(void)
{
    int n = cg_usb_next();
    /* LINKLIVE: a look that is due needs a sleep to happen in (lib's cg_idle looks): with 0 here
       the key wait came back without one, over and over: Link's state stood still, and on any other
       screen the CPU never slept and a cable put in was not seen (tests/linktest.py) */
    return n == 0 ? 1 : n;
}

/* the OS's box over this screen; the screen comes back after it */
static bool os_box(void)
{
    key_wait_release();
    if(!cg_usb_popup()) return false;
    key_wait_release();
    home_addins_load();         /* (USB Flash may have changed the add-ins in storage) */
    dupdate();
    return true;
}

/* one of the box's rows at once; the screen comes back after it */
static bool mode_go(int mode)
{
    key_wait_release();
    if(!cg_usb_mode(mode)) return false;
    key_wait_release();
    home_addins_load();
    dupdate();
    return true;
}

void usb_idle_step(void)
{
    if(!cg_usb_plugged() || in_link || lock_showing()) return;     /* LOCK: no USB before the password */
    os_box();
}

//--- Link ------------------------------------------------------------------------------

static int lsel;
enum { ROW_FLASH, ROW_UPDATE, ROW_BOX, NROWS };
static char const *const row_name[NROWS] = { "USB Flash", "OS Update", "Select Connection Mode" };
/* (started with 7+3+AC, main.c: USB is left alone, and the OS's modes with it) */
static bool cable_in(void) { return lock_link && cg_usb_in(); }
static int link_state(void)
{
    if(!cable_in()) return 0;
    return cg_remote_connected() ? 2 : 1;   /* 2: a computer answered */
}

/* as Equation's Type list: the title, then rows of 48 with a picture at the right (logos.h); the state
   of the cable has the line between them */
static void link_draw(void)
{
    static char const *const state_name[3] = { "USB: Not connected", "USB: Cable in", "USB: Connected" };
    int st = link_state();
    os_clear();
    os_status(&img_sys_status);
    os_text(FR_X, FR_Y + 24, OSF_MATH, 0x001f, "Link");
    os_text(FR_X + 18, FR_Y + 51, OSF_MENU, OS_BLACK, state_name[st]);
    logo_draw(LOGO_USB + st, FR_X + at_right(306), FR_Y + 48, false);
    for(int r = 0; r < NROWS; r++) {
        int y = FR_Y + 72 + 48 * r;
        bool s = r == lsel;
        if(s) {
            drect(FR_X, y, FR_X + list_end(false), y + 47, OS_BLACK);
            theme_sel_rect(FR_X, y, FR_X + list_end(false), y + 47);
        }
        os_text(FR_X + 18, y + 15, OSF_MENU, s ? OS_WHITE : OS_BLACK, row_name[r]);
        logo_draw(LOGO_LINK + r, FR_X + at_right(295), y, s);
    }
}

void link_run(void)
{
    in_link = true;
    cg_usb_probe_ms(LINK_PROBE_MS);
    cg_usb_look_now();
    key_wait_release();
    int shown = -1, shown_sel = -1;
    while(1) {
        int st = link_state();
        if(st != shown || lsel != shown_sel) {
            link_draw(); dupdate(); shown = st; shown_sel = lsel;
            if(!st) cg_usb_look_now();  /* (pulled out: the link is let go now, and the next cable seen at once) */
        }
        int k = key_wait_timeout(LINK_PROBE_MS);
        cg_usb_plugged();               /* (shown here: no box) */
        if(k < 0) continue;
        shown = -1;
        if(k == K_HOME || k == K_BACK || k == K_AC) break;
        if(k == K_UP) lsel = (lsel + NROWS - 1) % NROWS;
        else if(k == K_DOWN) lsel = (lsel + 1) % NROWS;
        else if(k == K_1 || k == K_2 || k == K_3) lsel = k == K_1 ? ROW_FLASH : k == K_2 ? ROW_UPDATE : ROW_BOX;
        if(k == K_OK || k == K_EXE || k == K_1 || k == K_2 || k == K_3) {
            if(!cable_in()) {
                popup_message("No USB cable", "Connect a cable to a computer", link_draw);
                continue;
            }
            if(lsel == ROW_UPDATE) {
                static char const *const yn[] = { "OK", "Cancel" };
                if(popup_ask("Start OS Update mode?", yn, 2, link_draw) != 0) continue;
            }
            /* USB Flash and OS Update straight in (lib: the OS's own calls after its box); the box
               itself where those are not known */
            bool done = lsel != ROW_BOX && mode_go(lsel == ROW_FLASH ? 1 : 2);
            if(!done && !os_box()) popup_message("Not on this OS version", "(02.00 and 02.20 only)", link_draw);
        }
    }
    cg_usb_probe_ms(PROBE_MS);
    in_link = false;
}
