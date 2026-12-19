/* V101PHOTO: host harness for src/inflate.c (tests/v101phototest.py).
   inflatecheck OUTMAX < stream > out   exit 0 and the bytes, or exit 3 if zinflate gave -1 */
#include <stdio.h>
#include <stdlib.h>
#include "../src/inflate.h"

int main(int argc, char **argv)
{
    if(argc < 2) return 2;
    int outmax = atoi(argv[1]);
    static uint8_t in[1 << 22];
    int n = (int)fread(in, 1, sizeof in, stdin);
    uint8_t *in2 = malloc(n ? n : 1);       /* exactly n bytes: ASan sees any read past the end */
    for(int i = 0; i < n; i++) in2[i] = in[i];
    uint8_t *out = malloc(outmax ? outmax : 1);
    int r = zinflate(out, outmax, in2, n);
    if(r >= 0) fwrite(out, 1, r, stdout);
    free(out);
    free(in2);
    return r < 0 ? 3 : 0;
}
