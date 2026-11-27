/* cg: remote link. With the calculator on USB, the laptop's `cg100-remote`
   can take screenshots and press keys in any add-in built on this base.

   gint's fxlink bulk interface carries the messages. Screenshots are gint's
   standard "fxlink/image" message. Keys are our own message, application "cg":
     type "k" + hex pairs: the codes of the keys held down, e.g. "k7484"
                  (up to 7); replaces the previous set, so "k" releases all
     type "shot": answer with a screenshot of what is on screen
   Neither has a payload.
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

static int hex(char c)
{
    return (c >= '0' && c <= '9') ? c - '0'
         : (c >= 'a' && c <= 'f') ? c - 'a' + 10
         : (c >= 'A' && c <= 'F') ? c - 'A' + 10 : 0;
}

void cg_remote_poll(void)
{
    if(!g_open || !usb_is_open())
        return;

    usb_fxlink_header_t h;
    while(usb_fxlink_handle_messages(&h)) {
        bool ours = !strncmp(h.application, "cg", 16);

        if(ours && h.type[0] == 'k') {
            /* The codes travel in the type itself, as hex pairs: reading a
               payload from the pipe made the next screenshot lose its first
               packet on the calculator. */
            if(h.size > 0)
                usb_fxlink_drop_transaction();
            memset(cg_remote_rows, 0, sizeof cg_remote_rows);
            for(int i = 1; i + 1 < 16 && h.type[i] && h.type[i + 1]; i += 2) {
                int code = (hex(h.type[i]) << 4) | hex(h.type[i + 1]);
                int row = code >> 4, col = 7 - (code & 15);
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
