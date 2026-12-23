/* V200CRASH: which code a run reached, for tests/crashhunt.py (its build only: SIM_OUT=build-hunt). Every block of
   the simulator calls __sanitizer_cov_trace_pc (gcc -fsanitize-coverage=trace-pc); at the end the places reached go
   to SIM_COVOUT, one bit each. This file is compiled without that flag. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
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
