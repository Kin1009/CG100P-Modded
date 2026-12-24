/* V200KINFIX: Link: the USB cable (usblink.c). The idea and the first screen are Kin1009's (PR #149) */
#ifndef USBLINK_H
#define USBLINK_H

#include <stdbool.h>

enum { LINK_BACK, LINK_HOME, LINK_DONE };

/* Waits for the cable, draw(cable) on the screen (1 in, 0 not, -1 not known on this OS), then opens the OS's own
   Select Connection Mode; everything unsaved is saved first. LINK_DONE: it was open and is closed again (the storage may
   have other files now); LINK_BACK, LINK_HOME: left before. Database > My files > Add files is this too */
int link_flash(void (*draw)(int cable));
/* The Link screen: true when HOME closed it */
bool link_run(int go);          /* go: 0 USB Flash at once (HOME's search), -1 the list */
/* HOME: a cable put in while HOME is showing. link_watch(true) as HOME appears; link_watch(false) at each look: true
   when the OS's box is due (link_box) */
bool link_watch(bool start);
void link_box(void);
bool link_watched(void);        /* the setting, and an OS that is known: HOME looks once a second */

#endif
