/* cg: remote link. With the calculator on USB, the laptop's `cg100-remote`
   can take screenshots and press keys in any add-in built on this base.

   gint's fxlink bulk interface carries the messages. Screenshots are gint's
   standard "fxlink/image" message. Keys are our own message, application "cg":
     type "keys": payload = the codes of the keys held down (0 to 8 bytes);
                  replaces the previous set, so an empty payload releases all
     type "shot": no payload; answer with a screenshot of what is on screen
   keys.c merges the remote keys into every keyboard reading. */
#include "cg.h"

#include <gint/usb.h>
#include <gint/usb-ff-bulk.h>
#include <string.h>

static bool g_open;
uint8_t cg_remote_rows[12];   /* same layout as the matrix rows in keys.c */

bool cg_remote_start(void)
{
    if(g_open)
        return true;
    usb_interface_t const *interfaces[] = { &usb_ff_bulk, NULL };
    /* Does not wait for a host: with no cable this returns at once */
    g_open = (usb_open(interfaces, GINT_CALL_NULL) == 0);
    return g_open;
}

void cg_remote_stop(void)
{
    if(g_open)
        usb_close();
    g_open = false;
    memset(cg_remote_rows, 0, sizeof cg_remote_rows);
}

bool cg_remote_connected(void)
{
    return g_open && usb_is_open();
}

void cg_remote_poll(void)
{
    if(!g_open || !usb_is_open())
        return;

    usb_fxlink_header_t h;
    while(usb_fxlink_handle_messages(&h)) {
        bool ours = !strncmp(h.application, "cg", 16);

        if(ours && !strncmp(h.type, "keys", 16) && h.size <= 8) {
            uint8_t codes[8];
            if(h.size > 0)
                usb_read_sync(usb_ff_bulk_input(), codes, h.size, false);
            memset(cg_remote_rows, 0, sizeof cg_remote_rows);
            for(uint32_t i = 0; i < h.size; i++) {
                int row = codes[i] >> 4, col = 7 - (codes[i] & 15);
                if(row < 12 && col >= 0)
                    cg_remote_rows[row] |= 1 << col;
            }
        }
        else if(ours && !strncmp(h.type, "shot", 16)) {
            if(h.size > 0)
                usb_fxlink_drop_transaction();
            usb_fxlink_screenshot(true);
        }
        else if(h.size > 0)
            usb_fxlink_drop_transaction();
    }
}
