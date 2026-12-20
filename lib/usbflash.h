/* V101FILES: USB Flash from inside an add-in (lib/usbflash.c). */
#ifndef CG_USBFLASH_H
#define CG_USBFLASH_H

#include <stdbool.h>

/* 1: the USB cable is in, 0: it is not, -1: unknown on this OS (only 02.20.0000
   with the stock bytes is known). Reads the port the OS itself reads for it
   (02.20 0x8029434C: 0xA4050162 bit 1); no OS call, so it can be polled. */
int cg_usb_cable(void);

/* Opens the OS's own "Select Connection Mode" (02.20 0x800E9310, the popup
   the OS shows when the cable goes in; its only caller is GetKey's event
   0x756A) over the add-in's screen, inside one world switch as for a file
   call. USB Flash there is the OS's own: its screens, its own checks,
   "Updating Main Memory" after it. It returns once the user has left the
   popup or the USB session has ended; the add-in then redraws and rereads its
   files. Returns false at once, having done nothing, on any other OS or
   while the rig replays keys (cg_files_sandbox). */
bool cg_usb_flash(void);

#endif
