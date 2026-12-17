/* V1SMALL: AC, then a digit at once (Sayer's device note, 8 Dec: "AC 1 ÷(x+1)" arrived as
   "÷(x+1)" at 150 ms between keys). lib/keys.c on the host, as inp1keys.c: a made-up clock and
   key matrix. Each scenario: keys held from..to (ms), how long the program works after the first
   key it takes (AC: clear the line and redraw) and after the others. Prints the keys key_wait()
   gave and when:  NAME t:code t:code ...  (tests/v1smalltest.py reads it) */
#include <stdio.h>
#include "cg.h"

uint16_t keys_host_sc[6];
uint8_t cg_remote_rows[12];
static uint32_t now_ms;
uint32_t cg_ms(void) { return now_ms; }
void cg_sleep_ms(int ms) { now_ms += ms; }
void cg_idle(void) { now_ms += 16; }          /* one clock tick (16 ms in CG100+), as inp1keys.c */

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

static void run(char const *name, struct iv const *v, int n, int work, int first_work, uint32_t end)
{
    ivs = v; niv = n; now_ms = 0;
    key_wait_release();
    printf("%s", name);
    int got = 0;
    while(now_ms < end) {
        int k = key_wait_timeout(end - now_ms);
        if(k < 0) break;
        printf(" %u:%d", (unsigned)now_ms, k);
        now_ms += got++ ? work : first_work;
    }
    printf("\n");
}

#define RUN(name, work, first, end, ...) do { static struct iv const v[] = { __VA_ARGS__ }; \
    run(name, v, sizeof v / sizeof *v, work, first, end); } while(0)

int main(void)
{
    printf("CODES AC=%d 1=%d DIV=%d\n", K_AC, K_1, K_DIV);
    /* a fast typist: a press every 150 ms, each held 80 ms; AC's step 20 ms (measured: 0.86M
       instructions, the same as a digit), the others 20 ms */
    RUN("ac150", 20, 20, 1500, { K_AC, 110, 190 }, { K_1, 260, 340 }, { K_DIV, 410, 490 });
    /* faster: the digit 10 ms after AC is let go */
    RUN("ac80", 20, 20, 1500, { K_AC, 110, 170 }, { K_1, 180, 240 }, { K_DIV, 250, 310 });
    /* rolled over: the digit pressed while AC is still down */
    RUN("acroll", 20, 20, 1500, { K_AC, 110, 200 }, { K_1, 160, 240 });
    /* AC's step as slow as "Delete All?" and its dialog (1.6M instructions: under 60 ms) */
    RUN("acdialog", 20, 60, 1500, { K_AC, 110, 190 }, { K_1, 260, 340 });
    /* only a step longer than the gap and the whole tap loses the tap (INP1's rule: nothing replayed) */
    RUN("acbusy", 20, 300, 1500, { K_AC, 110, 190 }, { K_1, 260, 340 });
    return 0;
}
