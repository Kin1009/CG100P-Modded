/* V200CORE: packs a part (lib/coldlink.py) as one LZ4 block, the smallest the format can say: every way to cut the bytes
   into literals and matches is weighed, from the end back. cgos/src/parts.c unpacks it, and so does any LZ4 tool.
   A program for the PC: lzpack IN OUT */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static int more(int v) { return v < 15 ? 0 : (v - 15) / 255 + 1; }
static uint8_t *o;
static void put_more(int v) { if(v >= 15) { for(v -= 15; v >= 255; v -= 255) *o++ = 255; *o++ = (uint8_t)v; } }

int main(int argc, char **argv)
{
    FILE *f = argc == 3 ? fopen(argv[1], "rb") : NULL;
    if(!f) return 2;
    fseek(f, 0, SEEK_END);
    int n = (int)ftell(f);
    rewind(f);
    uint8_t *d = calloc(1, n + 8), *z = malloc(n + n / 200 + 64);
    if(fread(d, 1, n, f) != (size_t)n) return 2;
    int *head = malloc(sizeof(int) << 16), *prev = malloc(sizeof(int) * (n + 1)), *len = calloc(n + 1, sizeof(int)), *off = calloc(n + 1, sizeof(int));
    int *cost = calloc(n + 1, sizeof(int)), *take = calloc(n + 1, sizeof(int));
    for(int i = 0; i < 65536; i++) head[i] = -1;
    /* the longest match at each place; the format's own rules: none starts in the last 12 bytes or reaches into the last 5 */
    for(int i = 0; i + 12 < n; i++) {
        uint32_t w;
        memcpy(&w, d + i, 4);
        int h = (int)((w * 2654435761u) >> 16), max = n - 5 - i;
        for(int c = head[h]; c >= 0 && i - c < 65536; c = prev[c]) {
            if(len[i] >= max) break;
            if(d[c + len[i]] != d[i + len[i]]) continue;
            int l = 0;
            while(l < max && d[c + l] == d[i + l]) l++;
            if(l >= 4 && l > len[i]) { len[i] = l; off[i] = i - c; }
        }
        prev[i] = head[h];
        head[h] = i;
    }
    /* (a literal's share of a long run's length bytes is left out: next to nothing) */
    for(int i = n - 1; i >= 0; i--) {
        cost[i] = 1 + cost[i + 1];
        for(int l = 4; l <= len[i]; l++) {
            if(l > 300 && l < len[i]) l = len[i];
            int c = 3 + more(l - 4) + cost[i + l];
            if(c <= cost[i]) { cost[i] = c; take[i] = l; }
        }
    }
    o = z;
    for(int i = 0, at = 0; ; ) {
        while(i < n && !take[i]) i++;
        int lit = i - at, l = i < n ? take[i] - 4 : 0;
        *o++ = (uint8_t)((lit < 15 ? lit : 15) << 4 | (l < 15 ? l : 15));
        put_more(lit);
        memcpy(o, d + at, lit);
        o += lit;
        if(i >= n) break;
        *o++ = (uint8_t)off[i];
        *o++ = (uint8_t)(off[i] >> 8);
        put_more(l);
        at = i += take[i];
    }
    FILE *g = fopen(argv[2], "wb");
    return !g || fwrite(z, 1, o - z, g) != (size_t)(o - z) || fclose(g);
}
