/* V110DAILY: src/inflate.c's zinflate on the host (tests/v110dailytest.py): a zlib stream on stdin,
   argv[1] the length it gives; the bytes out on stdout, exit 1 when it is not that length */
#include <stdio.h>
#include <stdlib.h>
#include "inflate.h"

int main(int argc, char **argv)
{
    static uint8_t in[1 << 20];
    int n = (int)fread(in, 1, sizeof in, stdin), want = argc > 1 ? atoi(argv[1]) : 0;
    uint8_t *out = malloc(want + 1);
    if(!out) return 2;
    int got = zinflate(out, want, in, n);
    fwrite(out, 1, got > 0 ? got : 0, stdout);
    return got == want ? 0 : 1;
}
