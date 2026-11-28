/* BlockWorld host platform: runs the same engine (../src) with scripted
   input and writes frames as PNG. Also builds for the GDB SH simulator
   (-DBW_SIM: no PNG, prints per-frame timing hooks).

   ./bw-host script.txt [outdir]       script commands, one per line:
     hold A+B N    hold buttons for N frames      tap A      press and release
     wait N        N frames with nothing held     shot NAME  write outdir/NAME.png
     bench N       N more frames, print the render time per frame
   Buttons: FWD BACK SL SR LL LR LU LD JUMP DOWN BRK PLC PREV NEXT MENU QUIT OK STATS */
#include "../src/bw.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef BW_PNG
#include <zlib.h>
#endif

static uint16_t screen[SCR_W * SCR_H] __attribute__((aligned(32)));
static uint32_t now_ms;
static char const *datadir = ".";
static char const *outdir = ".";
static bool running = true;
static long frame_no;

//--- Platform ------------------------------------------------------------------------

static void path(char *o, int n, char const *name) { snprintf(o, n, "%s/%s", datadir, name); }

int plat_save(char const *name, void const *data, int size)
{
    char p[512]; path(p, sizeof p, name);
    FILE *f = fopen(p, "wb");
    if(!f) return -2;
    int ok = (int)fwrite(data, 1, size, f) == size;
    fclose(f);
    return ok ? 0 : -3;
}
int plat_load(char const *name, void *buf, int max)
{
    char p[512]; path(p, sizeof p, name);
    FILE *f = fopen(p, "rb");
    if(!f) return -1;
    int n = (int)fread(buf, 1, max, f);
    fclose(f);
    return n;
}
int plat_file_exists(char const *name)
{
    char p[512]; path(p, sizeof p, name);
    FILE *f = fopen(p, "rb");
    if(f) fclose(f);
    return f != NULL;
}
void *plat_alloc(int size) { return malloc(size); }
void plat_free(void *p) { free(p); }
uint32_t plat_ram_free(void) { return 0; }
uint32_t plat_ms(void) { return now_ms; }

//--- PNG ---------------------------------------------------------------------------

#ifdef BW_PNG
static void be32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void chunk(FILE *f, char const *type, uint8_t const *d, uint32_t n)
{
    uint8_t h[8]; be32(h, n); memcpy(h + 4, type, 4);
    fwrite(h, 1, 8, f);
    if(n) fwrite(d, 1, n, f);
    uint32_t c = crc32(0, (uint8_t const *)type, 4);
    c = crc32(c, d, n);
    be32(h, c); fwrite(h, 1, 4, f);
}
static void write_png(char const *name)
{
    char p[512]; snprintf(p, sizeof p, "%s/%s.png", outdir, name);
    FILE *f = fopen(p, "wb");
    if(!f) { perror(p); return; }
    int rowb = 1 + SCR_W * 3;
    uint8_t *raw = malloc(rowb * SCR_H);
    for(int y = 0; y < SCR_H; y++) {
        uint8_t *o = raw + y * rowb; *o++ = 0;
        for(int x = 0; x < SCR_W; x++) {
            uint16_t c = screen[y * SCR_W + x];
            int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
            *o++ = (r << 3) | (r >> 2); *o++ = (g << 2) | (g >> 4); *o++ = (b << 3) | (b >> 2);
        }
    }
    uLongf zn = compressBound(rowb * SCR_H);
    uint8_t *z = malloc(zn);
    compress2(z, &zn, raw, rowb * SCR_H, 9);
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    uint8_t ih[13]; be32(ih, SCR_W); be32(ih + 4, SCR_H);
    ih[8] = 8; ih[9] = 2; ih[10] = ih[11] = ih[12] = 0;
    chunk(f, "IHDR", ih, 13);
    chunk(f, "IDAT", z, zn);
    chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(raw); free(z);
    printf("shot %s (frame %ld)\n", p, frame_no);
}
#else
static void write_png(char const *name) { printf("shot %s skipped (no PNG in this build)\n", name); }
#endif

//--- Script ------------------------------------------------------------------------

static char const *const bnames[] = {
    "FWD", "BACK", "SL", "SR", "LL", "LR", "LU", "LD", "JUMP", "DOWN", "BRK", "PLC",
    "PREV", "NEXT", "MENU", "QUIT", "OK", "STATS" };

static uint32_t parse_buttons(char *s)
{
    uint32_t m = 0;
    for(char *t = strtok(s, "+"); t; t = strtok(NULL, "+")) {
        unsigned i;
        for(i = 0; i < sizeof bnames / sizeof *bnames; i++)
            if(!strcmp(t, bnames[i])) { m |= 1u << i; break; }
        if(i == sizeof bnames / sizeof *bnames) fprintf(stderr, "unknown button %s\n", t);
    }
    return m;
}

static double host_sec(void)
{
#ifdef BW_SIM
    return 0;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
#endif
}

static double bench_t;
static int bench_n;

static void frame(uint32_t bt)
{
    if(!running) return;
    double t0 = host_sec();
    running = game_frame(screen, bt, 33);
    bench_t += host_sec() - t0;
    bench_n++;
    now_ms += 33;
    frame_no++;
}

int main(int argc, char **argv)
{
    if(argc < 2) { fprintf(stderr, "usage: %s script [outdir [datadir]]\n", argv[0]); return 2; }
    if(argc > 2) outdir = argv[2];
    if(argc > 3) datadir = argv[3];
    FILE *s = fopen(argv[1], "r");
    if(!s) { perror(argv[1]); return 2; }
    if(!game_init()) { fprintf(stderr, "game_init failed\n"); return 1; }
    char line[256];
    while(running && fgets(line, sizeof line, s)) {
        char cmd[32], a[128] = "";
        int n = 0;
        if(line[0] == '#' || sscanf(line, "%31s", cmd) != 1) continue;
        if(!strcmp(cmd, "hold") && sscanf(line, "%*s %127s %d", a, &n) == 2) {
            uint32_t m = parse_buttons(a);
            for(int i = 0; i < n; i++) frame(m);
        } else if(!strcmp(cmd, "tap") && sscanf(line, "%*s %127s", a) == 1) {
            frame(parse_buttons(a)); frame(0);
        } else if(!strcmp(cmd, "wait") && sscanf(line, "%*s %d", &n) == 1) {
            for(int i = 0; i < n; i++) frame(0);
        } else if(!strcmp(cmd, "shot") && sscanf(line, "%*s %127s", a) == 1) {
            write_png(a);
        } else if(!strcmp(cmd, "bench") && sscanf(line, "%*s %d", &n) == 1) {
            bench_t = 0; bench_n = 0;
            for(int i = 0; i < n; i++) frame(0);
            printf("bench: %d frames, %.3f ms per frame on this PC\n", bench_n, bench_t * 1000 / bench_n);
        } else if(!strcmp(cmd, "echo")) {
            printf("%s", line + 5);
        } else fprintf(stderr, "bad line: %s", line);
    }
    printf("%ld frames, %s\n", frame_no, running ? "still running" : "game quit");
    game_free();
    return 0;
}
