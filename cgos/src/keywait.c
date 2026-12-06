/* CG100+: no waiting for a key to be let go (calculator only; the simulator's
   keys are a script).

   lib's key_wait_release() stops everything until no key is down, then 30 ms
   more. Every popup calls it before it draws and again before it returns, so
   a menu did not appear, and a choice was not acted on, until the finger was
   off the key: a tenth of a second or two on every menu, whatever the
   drawing costs. A key pressed before the last one was let go was lost too.

   Here (os.h turns the three calls into these) "release" only notes that
   whatever is held now must not count again: until the next fresh press,
   key_wait() drops the held key's auto-repeat. Nothing waits.

   OS_KEYS_WAIT 1 in os.h brings lib's waiting back. */
#include "os.h"
#include "vars.h"
#include "apps.h"
#include <stdlib.h>
#include <string.h>
#ifndef M2_HOST
#include "backlight.h"
#endif

/* INP1: SHIFT then AC (OFF) turns the calculator off from any screen, as on the
   OS. Every key CG100+ takes goes through here (the simulator's key_wait too).
   SHIFT reaches the app as usual (its indicator shows); AC after it does not:
   the state is saved, the screen goes dark until ON, then the same screen comes
   back and the app is handed a second SHIFT, which takes its SHIFT off again
   (as the OS has it after ON).

   Off here is not the OS's power-off: no PowerOff call is known for the
   fx-CG100 (gint's table has 0 for it, which is why gint_poweroff() crashes)
   and the loader may not make new OS calls. So CG100+ saves, turns the
   backlight off the way the OS starts its own power-off (backlight_off()),
   blacks the panel and sleeps between key scans until ON. The save also
   records the open app (vars_resume), so if CG100+ is started again after a
   reset it opens that app, in the state it was saved with. */
int os_cur_app = -1;            /* main.c: the app running, -1 on HOME */
static bool shift_on;

void os_hw_off(void);           /* below; the simulator has its own (sim.c) */

void os_power_off(void)
{
    shift_on = false;
    vars_resume = os_cur_app;
    vars_idle();                /* the open app's state, then the file if it changed */
    size_t n = (size_t)DWIDTH * DHEIGHT * sizeof *gint_vram;
    uint16_t *keep = malloc(n);
    if(keep) memcpy(keep, gint_vram, n);
    dclear(0x0000);
    dupdate();
    os_hw_off();
    if(keep) { memcpy(gint_vram, keep, n); free(keep); }
    dupdate();
    vars_resume = -1;           /* written with the next save: a normal start opens HOME */
    key_wait_release();         /* ON is held now: it must not count as a key */
}

int os_key_filter(int k)
{
    if(k < 0) return k;
    if(k == K_AC && shift_on) {
        os_power_off();
        return K_SHIFT;
    }
    shift_on = k == K_SHIFT ? !shift_on : false;
    return k;
}

/* the app to open at start instead of HOME (after an off), or -1 */
int os_resume_app(void)
{
    vars_init();
    int a = vars_resume;
    vars_resume = -1;
    return a >= 0 && a < APP_COUNT ? a : -1;
}

#ifndef M2_HOST
void os_hw_off(void)
{
    backlight_off();
    /* ON only; a scan every 50 ms, asleep in between */
    keys_update();
    while(1) {
        cg_sleep_ms(50);
        keys_update();
        if(key_pressed(K_ON)) break;
    }
    backlight_on();
}
#endif

#if !defined(M2_HOST) && !OS_KEYS_WAIT
#undef key_wait
#undef key_wait_timeout
#undef key_wait_release

static bool held;       /* a release was asked for: no repeats until a fresh press */

void os_keys_released(void) { held = true; }

/* k as key_wait gave it: itself, or -2 for the repeat of a key held since
   before the release */
static int taken(int k)
{
    if(k < 0 || !held) return k;
    if(!key_pressed(k)) return -2;
    held = false;
    return k;
}

/* SAVE1: after a burst of keys, a pause of IDLE_MS saves what changed
   (vars_idle: the open app's state, then the file if its checksum moved) */
/* INP1: 5 s (was 1.5 s). On the calculator the save is a flash write through the
   OS (remove, create, write: a world switch). Started 1.5 s into any pause it
   came just as a student began the next key, and that key waited for it: the
   "random lag". 5 s is a real stop (reading the paper, writing). Leaving
   CG100+, SHIFT+AC and a load still save at once. */
#define IDLE_MS 5000
static bool since;          /* keys since the last save check */
static uint32_t last;       /* when the last key came */
static int got(int k) { if(k >= 0) { since = true; last = cg_ms(); } return k; }
static void idle(void)
{
    if(since && (int)(cg_ms() - last) >= IDLE_MS) { since = false; vars_idle(); }
}

int os_key_wait(void)
{
    int k;
    while(since) {
        int left = IDLE_MS - (int)(cg_ms() - last);
        if(left <= 0) { idle(); break; }
        k = taken(key_wait_timeout(left));
        if(k >= 0) return got(os_key_filter(k));
    }
    while((k = taken(key_wait())) == -2) {}
    return got(os_key_filter(k));
}

int os_key_wait_timeout(int ms)
{
    uint32_t t0 = cg_ms();
    while(1) {
        int left = ms - (int)(cg_ms() - t0);
        int k = taken(key_wait_timeout(left > 0 ? left : 0));
        if(k == -1) idle();
        if(k != -2) return got(os_key_filter(k));
    }
}
#endif
