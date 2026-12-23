/* V200HOLD: lib/keys.c on the host at CG100+'s clock (as ez2keys.c): PAGE DOWN held, the program asking for the repeat
   (key_hold_on) after each one it moves for, up to "rows" times. Prints NAME t:code:held ... */
#include <stdio.h>
#include <string.h>
#include "cg.h"

uint16_t keys_host_sc[6];
uint8_t cg_remote_rows[12];
static uint32_t now_ms;
uint32_t cg_ms(void) { return now_ms; }
void cg_sleep_ms(int ms) { now_ms += ms; }
void cg_idle(void) { now_ms += 16; }

struct iv { int code; uint32_t from, to; };
static struct iv const *ivs;
static int niv;
void cg_remote_poll(void)
{
    uint8_t rows[12] = { 0 };
    for(int i = 0; i < niv; i++)
        if(now_ms >= ivs[i].from && now_ms < ivs[i].to)
            rows[ivs[i].code >> 4] |= 1 << (7 - (ivs[i].code & 15));
    for(int i = 0; i < 6; i++) keys_host_sc[i] = rows[2 * i] | rows[2 * i + 1] << 8;
}

/* V200GLIDE: key_repeat_left() after each key, before the next one is due, and when it is let go (at 2000 ms) */
static void left(void)
{
    static struct iv const v[] = { { K_DOWN, 100, 2000 } };
    ivs = v; niv = 1; now_ms = 0;
    key_wait_release();
    printf("left");
    while(now_ms < 5000) {
        int k = key_wait_timeout(5000 - now_ms);
        if(k < 0) break;
        uint32_t t = now_ms;
        int l = key_repeat_left();
        now_ms += 10;
        printf(" %u:%d:%d", (unsigned)t, l, key_repeat_left());
    }
    now_ms = 0;
    key_wait_release();
    now_ms = 100;
    key_wait();
    now_ms = 2001;
    key_fresh_down();
    printf("\ngone %d:0:0\n", key_repeat_left());
}

static void run(char const *name, struct iv const *v, int n, int work, int rows)
{
    ivs = v; niv = n; now_ms = 0;
    key_wait_release();
    printf("%s", name);
    while(now_ms < 5000) {
        int k = key_wait_timeout(5000 - now_ms);
        if(k < 0) break;
        printf(" %u:%d:%d", (unsigned)now_ms, k, key_held_ms());
        now_ms += work;
        if(rows-- > 0) key_hold_on();
    }
    printf("\n");
}
#define RUN(name, work, rows, ...) do { static struct iv const v[] = { __VA_ARGS__ }; \
    run(name, v, sizeof v / sizeof *v, work, rows); } while(0)

int main(void)
{
    printf("CODES PGDOWN=%d DOWN=%d 1=%d\n", K_PGDOWN, K_DOWN, K_1);
    RUN("off", 2, 99, { K_PGDOWN, 100, 3100 });                 /* extras off: one press */
    RUN("offdown", 2, 99, { K_DOWN, 100, 3100 });
    key_accel = key_del_repeats = true;
    RUN("page", 2, 99, { K_PGDOWN, 100, 3100 });
    RUN("notasked", 2, 0, { K_PGDOWN, 100, 3100 });             /* a switch: one press */
    RUN("end", 2, 5, { K_PGDOWN, 100, 3100 });                  /* the list ends after five moves */
    RUN("slow", 220, 99, { K_PGDOWN, 100, 3100 });              /* 220 ms a page: nothing queued when it is let go */
    RUN("again", 2, 99, { K_PGDOWN, 100, 700 }, { K_PGDOWN, 900, 1000 });
    RUN("other", 2, 99, { K_PGDOWN, 100, 3100 }, { K_1, 1000, 1100 });      /* another key ends the hold */
    RUN("down", 2, 99, { K_DOWN, 100, 3100 });                  /* an arrow: as before */
    left();
    return 0;
}
