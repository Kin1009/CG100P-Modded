/* cg: remote link. With the calculator on USB, the laptop's `cg100-remote`
   can take screenshots and press keys in any add-in built on this base.

   gint's fxlink bulk interface carries the messages. Screenshots are gint's
   standard "fxlink/image" message. Keys are our own message, application "cg":
     type "keys": payload = the codes of the keys held down (0 to 8 bytes);
                  replaces the previous set, so an empty payload releases all
     type "shot": no payload; answer with a screenshot of what is on screen
     type "osshot": no payload; answer with the OS's screen buffer instead
                  (the MPM menu as it was when the add-in was launched)
     type "put":  payload = 12-byte NUL-padded 8.3 name, then the file; saved
                  to storage, answered with text "put <name> <size> <rc>"
     type "restart": leave the add-in with code 3; MPM then starts it again
                  (from storage, so a file sent with "put" takes effect)
   keys.c merges the remote keys into every keyboard reading. */
#include "cg.h"

#include <gint/usb.h>
#include <gint/usb-ff-bulk.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <gint/defs/timeout.h>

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

/* The OS's own screen buffer (384 x 216 at 0xAC000000 on OS 02.00 and 02.20).
   Nothing touches it while an add-in runs, so it still holds the last screen
   the OS world drew: the MPM menu the add-in was launched from. */
static void os_screenshot(void)
{
    enum { W = 384, H = 216 };
    usb_fxlink_header_t header;
    usb_fxlink_image_t sub;
    int size = W * H * 2;

    usb_fxlink_fill_header(&header, "fxlink", "image", size + sizeof sub);
    sub.width = __builtin_bswap32(W);
    sub.height = __builtin_bswap32(H);
    sub.pixel_format = __builtin_bswap32(USB_FXLINK_IMAGE_RGB565);

    int pipe = usb_ff_bulk_output();
    usb_write_sync(pipe, &header, sizeof header, false);
    usb_write_sync(pipe, &sub, sizeof sub, false);
    usb_write_sync(pipe, (void const *)0xac000000, size, false);
    usb_commit_sync(pipe);
}

/* Receive a "put": read the whole payload, then save it with file_write(). */
static void receive_file(uint32_t size)
{
    char name[13] = { 0 }, reply[64];
    int pipe = usb_ff_bulk_input();
    uint8_t *buf = (size > 12) ? malloc(size - 12 + 1) : NULL;
    uint32_t got = 0;
    int rc = -200;

    while(got < size) {
        timeout_t tm = timeout_make_ms(3000);
        uint8_t tmp[512];
        int want = size - got < sizeof tmp ? (int)(size - got) : (int)sizeof tmp;
        int n = usb_read_sync_timeout(pipe, tmp, want, false, &tm);
        if(n <= 0)
            break;
        for(int i = 0; i < n; i++, got++) {
            if(got < 12) name[got] = tmp[i];
            else if(buf) buf[got - 12] = tmp[i];
        }
    }
    if(got == size && buf)
        rc = file_write(name, buf, size - 12);
    free(buf);
    snprintf(reply, sizeof reply, "put %s %u %d", name, (unsigned)(size - 12), rc);
    usb_fxlink_text(reply, 0);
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
        else if(ours && !strncmp(h.type, "put", 16)) {
            receive_file(h.size);
        }
        else if(ours && !strncmp(h.type, "restart", 16)) {
            if(h.size > 0)
                usb_fxlink_drop_transaction();
            usb_fxlink_text("restarting", 0);
            exit(3);                 /* gint returns 3 to MPM, which starts us again */
        }
        else if(ours && !strncmp(h.type, "osshot", 16)) {
            if(h.size > 0)
                usb_fxlink_drop_transaction();
            os_screenshot();
        }
        else if(h.size > 0)
            usb_fxlink_drop_transaction();
    }
}
