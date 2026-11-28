/* BlockWorld: world storage and generation (integer value noise, tileable
   with the 128-block period so the torus has no seams). */
#include "bw.h"
#include "sintab.h"

uint8_t *world;
uint32_t world_seed;

int fsin(int a) { return sintab[a & 1023]; }
int fcos(int a) { return sintab[(a + 256) & 1023]; }

static char const *const names[B_COUNT] = {
    "Air", "Turf", "Soil", "Slate", "Sand", "Trunk", "Foliage", "Snow",
    "Frost", "Ochre", "Copper vein", "Glow crystal", "Basalt", "Water",
    "Clay brick", "Boards", "Mosaic", "Lamp", "Needles", "Rose dye",
    "Cobalt dye",
};
char const *block_name(int b) { return (b >= 0 && b < B_COUNT) ? names[b] : "?"; }

//--- Noise ---------------------------------------------------------------------

static uint32_t h32(uint32_t a)
{
    a ^= a >> 16; a *= 0x7feb352dU;
    a ^= a >> 15; a *= 0x846ca68bU;
    a ^= a >> 16;
    return a;
}
static uint32_t hash2(int x, int z, uint32_t s)
{
    return h32((uint32_t)x * 0x8da6b343U ^ (uint32_t)z * 0xd8163841U ^ s);
}
static uint32_t hash3(int x, int y, int z, uint32_t s)
{
    return h32((uint32_t)x * 0x8da6b343U ^ (uint32_t)y * 0xcb1ab31fU
             ^ (uint32_t)z * 0xd8163841U ^ s);
}

/* Smoothstep weight for f in 0..256 -> 0..256 */
static int sstep(int f) { return (f * f * (768 - 2 * f)) >> 16; }

/* 2D value noise, lattice cell 1 << cb blocks, period WX: 0..65535 */
static int noise2(int x, int z, int cb, uint32_t s)
{
    int n = WX >> cb, m = n - 1;
    int ix = (x >> cb) & m, iz = (z >> cb) & m;
    int jx = (ix + 1) & m, jz = (iz + 1) & m;
    int fx = ((x & ((1 << cb) - 1)) << 8) >> cb;
    int fz = ((z & ((1 << cb) - 1)) << 8) >> cb;
    int wx = sstep(fx), wz = sstep(fz);
    int a = hash2(ix, iz, s) & 0xff, b = hash2(jx, iz, s) & 0xff;
    int c = hash2(ix, jz, s) & 0xff, d = hash2(jx, jz, s) & 0xff;
    int top = (a << 8) + (b - a) * wx;      /* 0..65535 */
    int bot = (c << 8) + (d - c) * wx;
    return top + (((bot - top) * wz) >> 8);
}

static int fbm(int x, int z, uint32_t s)
{
    return (noise2(x, z, 5, s) * 8 + noise2(x, z, 4, s + 1) * 4
          + noise2(x, z, 3, s + 2) * 2 + noise2(x, z, 2, s + 3)) / 15;
}

/* 3D cave lattice: 16 x 9 x 16 points (8 blocks across, 4 up), 2 fields */
#define CL 16
#define CLY 9
static uint8_t cave_lat[2][CL * CLY * CL];

static int cave_val(int f, int x, int y, int z)
{
    int ix = x >> 3, iy = y >> 2, iz = z >> 3;
    int fx = sstep((x & 7) << 5), fy = sstep((y & 3) << 6), fz = sstep((z & 7) << 5);
    int jx = (ix + 1) & (CL - 1), jz = (iz + 1) & (CL - 1), jy = iy + 1;
    uint8_t const *L = cave_lat[f];
#define P(a, b, c) L[((c) * CLY + (b)) * CL + (a)]
    int v00 = (P(ix, iy, iz) << 8) + (P(jx, iy, iz) - P(ix, iy, iz)) * fx;
    int v10 = (P(ix, jy, iz) << 8) + (P(jx, jy, iz) - P(ix, jy, iz)) * fx;
    int v01 = (P(ix, iy, jz) << 8) + (P(jx, iy, jz) - P(ix, iy, jz)) * fx;
    int v11 = (P(ix, jy, jz) << 8) + (P(jx, jy, jz) - P(ix, jy, jz)) * fx;
#undef P
    int v0 = v00 + (((v10 - v00) * fy) >> 8);
    int v1 = v01 + (((v11 - v01) * fy) >> 8);
    return (v0 + (((v1 - v0) * fz) >> 8)) >> 8;   /* 0..255 */
}

//--- Generation ------------------------------------------------------------------

enum { BI_MEADOW, BI_DESERT, BI_TUNDRA, BI_HIGHLAND };

static void put(uint8_t *w, int x, int y, int z, int b, bool over)
{
    if(y < 1 || y >= WY) return;
    uint8_t *p = &w[WIDX(x, y, z)];
    if(over || *p == B_AIR) *p = b;
}

static void tree_round(uint8_t *w, int x, int y, int z, uint32_t r)
{
    int th = 4 + (r & 1);
    for(int i = 0; i < th; i++) put(w, x, y + i, z, B_TRUNK, true);
    int top = y + th;
    for(int dy = -2; dy <= 1; dy++) {
        int rad = dy == 1 ? 1 : 2;
        for(int dx = -rad; dx <= rad; dx++)
        for(int dz = -rad; dz <= rad; dz++) {
            if(rad == 2 && (dx == 2 || dx == -2) && (dz == 2 || dz == -2)
               && (hash3(dx, dy, dz, r) & 1))
                continue;
            put(w, x + dx, top + dy, z + dz, B_FOLIAGE, false);
        }
    }
}

static void tree_pine(uint8_t *w, int x, int y, int z, uint32_t r)
{
    int th = 5 + (r & 1);
    for(int i = 0; i < th; i++) put(w, x, y + i, z, B_TRUNK, true);
    static const signed char rads[] = { 2, 1, 2, 1, 1, 0 };
    int base = y + 2;
    for(int k = 0; k < 6; k++) {
        int rad = rads[k];
        for(int dx = -rad; dx <= rad; dx++)
        for(int dz = -rad; dz <= rad; dz++) {
            if(rad == 2 && dx * dx + dz * dz > 5) continue;
            put(w, x + dx, base + k, z + dz, B_NEEDLES, false);
        }
    }
    put(w, x, base + 6, z, B_SNOW, false);
}

void world_generate(uint8_t *w, uint32_t seed)
{
    for(int f = 0; f < 2; f++)
        for(int i = 0; i < CL * CLY * CL; i++)
            cave_lat[f][i] = h32(i * 0x9e3779b9U ^ seed ^ (f ? 0x51ed27u : 0x1234567u)) & 0xff;

    for(int z = 0; z < WZ; z++)
    for(int x = 0; x < WX; x++) {
        int temp = noise2(x, z, 5, seed ^ 0xa1);
        int moist = noise2(x, z, 4, seed ^ 0xb2);
        int mount = noise2(x, z, 5, seed ^ 0xc3);
        int fb = fbm(x, z, seed);
        int bio = BI_MEADOW;
        if(temp < 22000) bio = BI_TUNDRA;
        else if(temp > 40000 && moist < 34000) bio = BI_DESERT;
        else if(mount > 40000) bio = BI_HIGHLAND;

        int h = 12 + (((fb - 32768) * 22) >> 16);
        if(bio == BI_DESERT) h = 12 + (((fb - 32768) * 10) >> 16);
        if(mount > 36000 && bio != BI_DESERT) h += ((mount - 36000) * 22) / 29535;
        if(h > WY - 4) h = WY - 4;
        if(h < 3) h = 3;

        int top = B_TURF, sub = B_SOIL, deep = 3;
        if(bio == BI_TUNDRA) top = B_SNOW;
        if(bio == BI_DESERT) { top = B_SAND; sub = B_SAND; deep = 3; }
        if(bio == BI_HIGHLAND && h >= 20) { top = B_SLATE; sub = B_SLATE; }
        if(h >= 24) { top = B_SNOW; sub = B_SLATE; }
        if(h <= SEA_LEVEL + 1 && bio != BI_TUNDRA) { top = B_SAND; sub = B_SAND; }

        uint8_t *col = &w[WIDX(x, 0, z)];
        col[0] = B_BASALT;
        for(int y = 1; y < WY; y++) {
            int b = B_AIR;
            if(y == h) b = top;
            else if(y < h && y > h - deep) b = sub;
            else if(y < h) {
                b = B_SLATE;
                if(bio == BI_DESERT && y > h - 7) b = B_OCHRE;
                uint32_t r = hash3(x, y, z, seed ^ 0x0e);
                if((r & 1023) < 14 && y < 18) b = B_COPPER;
                else if((r & 1023) < 18 && y < 8) b = B_CRYSTAL;
            }
            else if(y <= SEA_LEVEL)
                b = (bio == BI_TUNDRA && y == SEA_LEVEL) ? B_FROST : B_WATER;
            if(y == 1 && b == B_SLATE && (hash3(x, 0, z, seed) & 3) == 0) b = B_BASALT;
            col[y] = b;
        }
        /* Caves: where both fields are near their middle -> winding tunnels */
        if(h > SEA_LEVEL + 1) {
            int ymax = h - 1;
            for(int y = 2; y <= ymax; y++) {
                int a = cave_val(0, x, y, z) - 128;
                if(a < -16 || a > 16) continue;
                int b = cave_val(1, x, y, z) - 128;
                if(b < -16 || b > 16) continue;
                if(a * a + b * b < 200) col[y] = B_AIR;
            }
            /* Do not leave the surface block floating over a cave mouth */
            if(col[h] != B_AIR && col[h - 1] == B_AIR && top != B_SLATE) col[h] = B_AIR;
        }
    }

    /* Trees and rock spires on a second pass (they cross columns) */
    for(int z = 0; z < WZ; z++)
    for(int x = 0; x < WX; x++) {
        uint32_t r = hash2(x, z, seed ^ 0x7ee);
        if((r & 1023) >= 22) continue;
        int y = WY - 2;
        uint8_t *col = &w[WIDX(x, 0, z)];
        while(y > 0 && col[y] == B_AIR) y--;
        if(y >= WY - 9) continue;
        int t = col[y];
        if(t == B_TURF && (r & 1023) < 16) tree_round(w, x, y + 1, z, r >> 10);
        else if(t == B_SNOW && (r & 1023) < 12 && y < 22) tree_pine(w, x, y + 1, z, r >> 10);
        else if(t == B_SAND && y > SEA_LEVEL + 1 && (r & 1023) < 4) {
            int hh = 2 + ((r >> 12) & 3);
            for(int i = 1; i <= hh; i++) put(w, x, y + i, z, B_OCHRE, true);
            if(r & 0x100000) put(w, x + 1, y + 1, z, B_OCHRE, true);
        }
    }
}
