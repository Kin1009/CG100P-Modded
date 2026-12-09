/* CUCheck: measures gint-cu's additions on the real fx-CG100 (REPORT-gint1.md).
   Every page writes its numbers into cu_log too (page 8 shows the log; the crash
   screen shows its last lines). Nothing here writes a file or a setting.
   Built only with toolchain-gint1; with another gint it just says so. */

#include "cg.h"
#include <gint/display.h>
#include <gint/config.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#if defined(GINT_CU) && GINT_CU >= 1
#include <gint/cu.h>
#include <gint/gint.h>
#include <gint/rtc.h>

#define KEYSC ((volatile uint16_t *)0xa44b0000)
static bool any_key(void)
{
    for(int i = 0; i < 6; i++) if(KEYSC[i]) return true;
    return false;
}

static char g_lines[12][64];
static int g_n;
static void line(char const *fmt, ...)
{
    if(g_n >= 12) return;
    va_list a; va_start(a, fmt);
    vsnprintf(g_lines[g_n], sizeof g_lines[0], fmt, a);
    va_end(a);
    cu_log("%s", g_lines[g_n]);
    g_n++;
}
static void show(char const *title)
{
    ui_frame(title);
    for(int i = 0; i < g_n; i++)
        text(8, 30 + 15 * i, CG_FG, &font_s, "%s", g_lines[i]);
    ui_hint("any key: back");
    dupdate();
    key_wait_release();
    key_wait();
    g_n = 0;
}
static void busy(char const *title, char const *what)
{
    ui_frame(title);
    text(8, 40, CG_FG, &font_m, "%s", what);
    dupdate();
}

/* 1. Key wake: 10 s of waits with the key interrupt armed. */
static void page_keywake(void)
{
    bool ok = cu_keywake_available();
    busy("Key wake", "Press a key about 5 times in 10 s");
    key_wait_release();
    uint32_t c0 = cu_keywake_count();
    uint64_t t0 = cu_clock_ticks(), end = t0 + 10 * CU_CLOCK_HZ;
    int returns = 0, keys = 0, other = 0, presses = 0;
    bool was = false;
    while(1) {
        uint64_t now = cu_clock_ticks();
        if(now >= end) break;
        bool down = any_key();
        if(down && !was) presses++;
        was = down;
        /* while a key is down nothing is armed: look again in 20 ms */
        uint64_t d = down ? now + CU_TICKS_FROM_MS(20) : end;
        if(d > end) d = end;
        int why = cu_wait_until(d, CU_WAIT_KEY);
        returns++;
        if(why & CU_WAKE_KEY) keys++;
        if(why & CU_WAKE_OTHER) other++;
    }
    line("key interrupt available: %s", ok ? "yes" : "no");
    line("presses seen: %d", presses);
    line("woken by the key interrupt: %d (should be the presses)", keys);
    line("key interrupts taken: %u", (unsigned)(cu_keywake_count() - c0));
    line("waits: %d, other wakes: %d", returns, other);
    line("10 s took %u ms by the clock", (unsigned)CU_MS_FROM_TICKS(cu_clock_ticks() - t0));
    line("idle CG100+ (old) wakes 62.5 times a second");
    show("Key wake");
}

/* 2. Display: dupdate (DMA, the CPU asleep) and partial updates. */
static uint32_t avg_us(void (*f)(void), int n)
{
    uint64_t t = cu_clock_us();
    for(int i = 0; i < n; i++) f();
    return (uint32_t)((cu_clock_us() - t) / n);
}
static void full(void) { dupdate(); }
static void band224(void) { dupdate_rect(0, 0, DWIDTH - 1, DHEIGHT - 1); }
static void band20(void) { dupdate_rect(0, 100, DWIDTH - 1, 119); }
static void band21(void) { dupdate_rect(0, 100, DWIDTH - 1, 120); }
static void box(void) { dupdate_rect(100, 80, 199, 129); }
static void page_display(void)
{
    busy("Display", "Timing 20 of each...");
    line("dupdate (full, DMA): %u us", (unsigned)avg_us(full, 20));
    line("dupdate_rect 396x224 (DMA): %u us", (unsigned)avg_us(band224, 20));
    line("dupdate_rect 396x20 band (DMA 32B): %u us", (unsigned)avg_us(band20, 20));
    line("dupdate_rect 396x21 band (DMA 4B): %u us", (unsigned)avg_us(band21, 20));
    line("dupdate_rect 100x50 box (CPU): %u us", (unsigned)avg_us(box, 20));
    line("the screen must not change while timing");
    show("Display");
}

/* 3. World switches: the cost of one, with no CPG rewrite now. */
static int nothing(void) { return 0; }
static void page_world(void)
{
    busy("World switch", "Timing...");
    int n = 50;
    uint64_t t = cu_clock_us();
    for(int i = 0; i < n; i++) gint_world_switch(GINT_CALL(nothing));
    uint32_t one = (uint32_t)((cu_clock_us() - t) / n);
    gint_call_t calls[5];
    for(int i = 0; i < 5; i++) calls[i] = GINT_CALL(nothing);
    int res[5];
    t = cu_clock_us();
    for(int i = 0; i < 10; i++) gint_world_switch_batch(calls, 5, res);
    uint32_t batch = (uint32_t)((cu_clock_us() - t) / 10);
    t = cu_clock_us();
    for(int i = 0; i < 10; i++) file_size("CUCHECK.NO");
    uint32_t fs = (uint32_t)((cu_clock_us() - t) / 10);
    line("one world switch (there and back): %u us", (unsigned)one);
    line("5 calls in one batch: %u us (5 switches: %u)", (unsigned)batch, (unsigned)(5 * one));
    line("file_size of a missing file: %u us", (unsigned)fs);
    line("perf counter: %u ns per 1000 ticks", (unsigned)cu_perf_ns(1000));
    show("World switch");
}

/* 4. Speeds: a fixed loop at each, timed by the RTC-crystal clock. */
static uint32_t spin(void)
{
    uint64_t t = cu_clock_us();
    for(volatile int i = 0; i < 2000000; i++) {}
    return (uint32_t)(cu_clock_us() - t);
}
static void page_speed(void)
{
    busy("Speeds", "Timing a loop at each speed...");
    cg_clock_os();
    static char const *const names[] = { "OS", "Fast", "Saver" };
    uint32_t os_us = 0;
    for(int s = 0; s < 3; s++) {
        bool ok = clock_cu_set(s);
        int got = clock_cu_get();
        uint32_t us = spin();
        if(s == 0) os_us = us;
        line("%s: set %s, now %d, loop %u us (x%u.%02u)", names[s], ok ? "ok" : "REFUSED", got,
            (unsigned)us, os_us ? (unsigned)(os_us * 100 / us) / 100 : 0,
            os_us ? (unsigned)(os_us * 100 / us) % 100 : 0);
        clock_cu_restore();
    }
    line("after restore: %d (0 = the OS's own)", clock_cu_get());
    line("expected: Fast x2.0, Saver x0.5");
    show("Speeds");
}

/* 5. OS and hardware, read only. */
static void page_hw(void)
{
    busy("Hardware", "Asking the OS...");
    line("OS: %s, API %d", cg_os_version(), cu_os_api());
    line("battery state (OS): %d", cu_battery_state());
    line("battery ADC (OS, channel 1): %d", cu_battery_adc());
    line("PowerOff checked: %s", cu_poweroff_available() ? "yes" : "no");
    line("key interrupt checked: %s", cu_keywake_available() ? "yes" : "no");
    line("clock running: %s, %u ms", cu_clock_ok() ? "yes" : "no", (unsigned)cu_clock_ms());
    show("Hardware");
}

/* 6. PowerOff through gint, and the clock across it. */
static int rtc_s(void)
{
    rtc_time_t t;
    rtc_get_time(&t);
    return t.hours * 3600 + t.minutes * 60 + t.seconds;
}
static void page_poweroff(void)
{
    if(!ui_confirm("Power off", "Off now; wait about 30 s, then ON.")) return;
    uint32_t m0 = cu_clock_ms();
    int r0 = rtc_s();
    bool ok = cu_poweroff(true);
    uint32_t m1 = cu_clock_ms();
    int r1 = rtc_s();
    line("cu_poweroff: %s", ok ? "came back" : "REFUSED");
    line("off for %u ms by the clock", (unsigned)(m1 - m0));
    line("off for %d s by the RTC", r1 - r0);
    line("these two should agree within a second");
    show("Power off");
}

/* 7. The crash screen. */
static void page_crash(void)
{
    if(!ui_confirm("Crash", "Read from an odd address? AC leaves the add-in.")) return;
    cu_log("crash test: reading 0x8c000001");
    volatile uint32_t v = *(volatile uint32_t *)0x8c000001;
    (void)v;
}

/* 8. The log. */
static void page_log(void)
{
    static char buf[1024];
    cu_log_tail(buf, sizeof buf, 12);
    char *p = buf;
    while(*p && g_n < 12) {
        char *e = strchr(p, '\n');
        int n = e ? (int)(e - p) : (int)strlen(p);
        if(n > 63) n = 63;
        memcpy(g_lines[g_n], p, n);
        g_lines[g_n][n] = 0;
        g_n++;
        p = e ? e + 1 : p + strlen(p);
    }
    ui_frame("Log");
    for(int i = 0; i < g_n; i++)
        text(8, 30 + 15 * i, CG_FG, &font_s, "%s", g_lines[i]);
    ui_hint("any key: back");
    dupdate();
    key_wait_release();
    key_wait();
    g_n = 0;
}

int main(void)
{
    if(!cg_init()) return 1;
    static char const *const items[] = {
        "1 Key wake (10 s)", "2 Display timing", "3 World switch", "4 Speeds",
        "5 Battery, OS", "6 Power off", "7 Crash screen", "8 Log",
    };
    int at = 0;
    while(1) {
        at = ui_menu("CUCheck " GINT_VERSION, items, 8, at);
        if(at < 0) break;
        switch(at) {
        case 0: page_keywake(); break;
        case 1: page_display(); break;
        case 2: page_world(); break;
        case 3: page_speed(); break;
        case 4: page_hw(); break;
        case 5: page_poweroff(); break;
        case 6: page_crash(); break;
        case 7: page_log(); break;
        }
    }
    cg_quit();
    return 0;
}

#else

int main(void)
{
    if(!cg_init()) return 1;
    ui_message("CUCheck", "Built without gint-cu: build with CG_TOOLCHAIN=~/dev/cg100/toolchain-gint1");
    cg_quit();
    return 0;
}

#endif
