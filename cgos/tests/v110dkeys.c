/* V110DAILY: lib/keys.c's speed-up on the host (built by tests/v110dailytest.py with -DKEYS_HOST, as
   ez2keys.c is): CG100+'s 16 ms scan tick, the "program" taking work ms per key. Prints
       NAME t:code:held t:code:held ...   */
#include <stdio.h>
#include <string.h>
#include "cg.h"

uint16_t keys_host_sc[6];
uint8_t cg_remote_rows[12];
static uint32_t now_ms;
uint32_t cg_ms(void) { return now_ms; }
void cg_sleep_ms(int ms) { now_ms += ms; }
void cg_idle(void) { now_ms += 16; }
/* the calculator's build is tickless (gint-cu: cgos.map has cg_idle_for): the wait sleeps to the deadline,
   or until a key goes down or up (the key interrupt) */
struct iv { int code; uint32_t from, to; };
static struct iv const *ivs;
static int niv;
void cg_idle_for(int ms)
{
    bool down = false;              /* lib/idle.h cg_idle_plan: a key held caps a wait at the 16 ms tick */
    for(int i = 0; i < niv; i++) down |= now_ms >= ivs[i].from && now_ms < ivs[i].to;
    if(down && (ms < 0 || ms > 16)) ms = 16;
    uint32_t t = now_ms + (ms > 0 ? ms : 1);
    for(int i = 0; i < niv; i++) {
        if(ivs[i].from > now_ms && ivs[i].from < t) t = ivs[i].from;
        if(ivs[i].to > now_ms && ivs[i].to < t) t = ivs[i].to;
    }
    now_ms = t;
}

void cg_remote_poll(void)
{
    uint8_t rows[12] = { 0 };
    for(int i = 0; i < niv; i++)
        if(now_ms >= ivs[i].from && now_ms < ivs[i].to)
            rows[ivs[i].code >> 4] |= 1 << (7 - (ivs[i].code & 15));
    for(int i = 0; i < 6; i++) keys_host_sc[i] = rows[2 * i] | rows[2 * i + 1] << 8;
}

static void run(char const *name, struct iv const *v, int n, int work, uint32_t end)
{
    ivs = v; niv = n; now_ms = 0;
    key_wait_release();
    printf("%s", name);
    while(now_ms < end) {
        int k = key_wait_timeout(end - now_ms);
        if(k < 0) break;
        printf(" %u:%d:%d", (unsigned)now_ms, k, key_held_ms());
        now_ms += work;
    }
    printf("\n");
}
#define RUN(name, work, end, ...) do { static struct iv const v[] = { __VA_ARGS__ }; \
    run(name, v, sizeof v / sizeof *v, work, end); } while(0)

int main(void)
{
    printf("TIMES next=%d fast=%d from=%d to=%d\n", KEY_REPEAT_NEXT_MS, KEY_REPEAT_FAST_MS, KEY_ACCEL_FROM_MS, KEY_ACCEL_TO_MS);
    RUN("off", 2, 6000, { K_DOWN, 100, 5100 });                 /* extras off: OS 02.20's 50 ms all along */
    key_accel = key_del_repeats = true;                         /* extras on (keywait.c) */
    RUN("on", 2, 6000, { K_DOWN, 100, 5100 });
    RUN("onDEL", 2, 6000, { K_DEL, 100, 5100 });                /* DEL keeps 50 ms */
    RUN("on80", 80, 6000, { K_RIGHT, 100, 5100 });              /* a slow screen: one key a step, no burst */
    key_accel = key_del_repeats = false;
    return 0;
}
