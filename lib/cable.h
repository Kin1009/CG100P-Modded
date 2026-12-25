/* cg: who has the USB cable (V200CABLE; docs/ARCHITECTURE.md, "The USB cable: one owner").

   One owner at a time: nobody (the module off: a computer sees nothing), CG100+'s own link (remote.c's messages), or one of
   Casio's sessions (usbflash.c). Everything that enters Casio's OS goes through cg_os_run(). */
#ifndef CG_CABLE_H
#define CG_CABLE_H

#include <stdbool.h>
#include <stdint.h>
#include <gint/defs/call.h>

typedef enum {
    CG_CABLE_OUT,       /* no cable */
    CG_CABLE_IN,        /* plugged in, nobody has it */
    CG_CABLE_ASKING,    /* our link is open, no computer has answered yet */
    CG_CABLE_LINKED,    /* ... and one has */
    CG_CABLE_CASIO,     /* a session of Casio's */
} cg_cable_t;
cg_cable_t cg_cable_state(void);

/* The one door to Casio's OS: a call in one world switch, the link closed before it, the USB module left off after it */
int cg_os_run(gint_call_t call);

/* Is our own link wanted now? Weak: yes. CG100+: only with Link > When plugged in > Remote (usblink.c) */
bool cg_link_wanted(void);

/* remote.c's: the keys a computer holds down (keys.c), and what it reads before the link opens */
extern uint8_t cg_remote_rows[12];
void cg_remote_opening(void);
/* ... and it says: a message came; the computer stopped reading in the middle of one; CG100+ is about to leave */
void cg_cable_heard(void);
void cg_cable_lost(void);
/* usbflash.c: a session begins (after a moment without any device) and ends */
void cg_cable_casio(bool on);

/* What happened to the cable, with the time: the last CG_CABLE_NOTES, in RAM (cg100-remote log). what: a constant text */
#define CG_CABLE_NOTES 64
void cg_cable_note(char const *what);
int cg_cable_text(char *out, int size);         /* its length */

#endif
