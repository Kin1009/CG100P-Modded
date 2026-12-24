/* V200CRASH: which code a run reached, for tests/crashhunt.py (its build only: SIM_OUT=build-hunt). Every block of
   the simulator calls __sanitizer_cov_trace_pc (gcc -fsanitize-coverage=trace-pc); at the end the places reached go
   to SIM_COVOUT, one bit each. This file is compiled without that flag.
   Memory: the calculator has a few MB, this PC has no end of it. SIM_MEMCAP=<bytes>: malloc fails when more than that
   would be in use, so what does not ask whether it got its memory crashes here too. SIM_MEMLOG=1: the most in use at once. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
extern char __executable_start, etext;
static uint8_t seen[1 << 23];       /* (a bit a byte of the program: 64 MB; its code is 38 MB with the checks) */
void __sanitizer_cov_trace_pc(void)
{
    uintptr_t a = (uintptr_t)__builtin_return_address(0) - (uintptr_t)&__executable_start;
    if(a < sizeof seen * 8) seen[a >> 3] |= 1 << (a & 7);
}
__attribute__((destructor)) static void out(void)
{
    char const *n = getenv("SIM_COVOUT");
    FILE *f = n ? fopen(n, "wb") : NULL;
    if(!f) return;
    /* the places as numbers, 4 bytes each: a run reaches a few thousand */
    for(uint32_t i = 0; i < sizeof seen; i++)
        for(int b = 0; seen[i] >> b; b++)
            if(seen[i] >> b & 1) { uint32_t v = i * 8 + b; fwrite(&v, 4, 1, f); }
    fclose(f);
}

void *__real_malloc(size_t n);
void *__real_calloc(size_t n, size_t m);
void *__real_realloc(void *p, size_t n);
void __real_free(void *p);
static size_t live, peak, cap, refused;
static int memlog = -1;
static int room(size_t n)
{
    if(memlog < 0) {
        char const *c = getenv("SIM_MEMCAP");
        cap = c ? strtoul(c, NULL, 10) : 0;
        memlog = getenv("SIM_MEMLOG") != NULL;
    }
    if(!cap || live + n <= cap) return 1;
    refused++;
    return 0;
}
static void *got(void *p) { if(p) live += malloc_usable_size(p); if(live > peak) peak = live; return p; }
void *__wrap_malloc(size_t n) { return room(n) ? got(__real_malloc(n)) : NULL; }
void *__wrap_calloc(size_t n, size_t m) { return room(n * m) ? got(__real_calloc(n, m)) : NULL; }
void __wrap_free(void *p)
{
    size_t u = p ? malloc_usable_size(p) : 0;
    live -= u < live ? u : live;
    __real_free(p);
}
void *__wrap_realloc(void *p, size_t n)
{
    size_t u = p ? malloc_usable_size(p) : 0;
    if(n > u && !room(n - u)) return NULL;
    live -= u < live ? u : live;
    return got(__real_realloc(p, n));
}
__attribute__((destructor)) static void most(void) { if(memlog == 1) fprintf(stderr, "MEMPEAK %zu LEFT %zu REFUSED %zu\n", peak, live, refused); }
