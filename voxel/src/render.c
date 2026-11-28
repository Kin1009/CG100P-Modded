/* BlockWorld: textures, palettes and the voxel ray caster.

   One ray per low-res pixel walks the grid cell by cell (Amanatides-Woo DDA)
   in 16.16 fixed point. Ray directions are f + a*r + b*u with |f| = 1, so the
   ray parameter t is the depth along the view axis: fog needs no square
   root and there is no fish-eye. Colours come from a lookup table
   lut[face shade][fog level][palette index], rebuilt when the light changes. */
#include "bw.h"

#define TEX 8
#define NPAL 128
#define NFOG 8
#define NROW 5                     /* top, side X, side Z, bottom, glowing */

int rd_tx = -1, rd_ty, rd_tz;
int rd_w, rd_h, rd_scale, rd_dist = 20;
uint16_t *rd_buf;

static uint8_t tex[B_COUNT][3][TEX * TEX];   /* faces: 0 top, 1 side, 2 bottom */
static uint8_t pal[NPAL][3];
static int npal;
static uint16_t lut[NROW][NFOG][NPAL];
static uint16_t sky[33];
static uint16_t fogc, sunc, waterc, starc;
static int stars;                  /* star density 0..12 at night */
static int sun_i, sun_j, sun_r;
static int cur_light = -1, cur_sun = -1;
static bool glow[B_COUNT];

//--- Textures ------------------------------------------------------------------

static uint32_t trng = 1;
static int rnd(int n)
{
    trng = trng * 1103515245u + 12345u;
    return (int)((trng >> 16) % (unsigned)n);
}

/* Adds n shades of one hue, dark to light; returns the first index. */
static int ramp(int r, int g, int b, int n, int spread)
{
    int first = npal;
    for(int i = 0; i < n; i++) {
        int k = 256 - spread + (2 * spread * i) / (n > 1 ? n - 1 : 1);
        int c[3] = { r * k >> 8, g * k >> 8, b * k >> 8 };
        for(int j = 0; j < 3; j++) pal[npal][j] = c[j] > 255 ? 255 : c[j];
        npal++;
    }
    return first;
}

/* Noise fill: base ramp of n shades, weighted to the middle */
static void speckle(uint8_t *t, int base, int n)
{
    for(int i = 0; i < TEX * TEX; i++) {
        int s = (rnd(n) + rnd(n) + 1) / 2;
        t[i] = base + s;
    }
}

static void make_textures(void)
{
    npal = 0;
    trng = 7;
    int moss = ramp(96, 164, 64, 4, 70);
    int soil = ramp(126, 86, 58, 4, 60);
    int slate = ramp(118, 124, 138, 4, 50);
    int sand = ramp(222, 204, 140, 4, 30);
    int bark = ramp(104, 72, 48, 4, 60);
    int ring = ramp(186, 150, 100, 3, 40);
    int leaf = ramp(58, 128, 60, 4, 90);
    int snow = ramp(236, 242, 252, 3, 18);
    int ice = ramp(160, 214, 236, 3, 30);
    int ochre = ramp(206, 132, 70, 4, 40);
    int cop = ramp(214, 120, 54, 2, 30);
    int verd = ramp(80, 180, 150, 2, 30);
    int cry = ramp(110, 236, 255, 3, 40);
    int bas = ramp(52, 44, 62, 3, 60);
    int wat = ramp(48, 98, 186, 3, 40);
    int clay = ramp(170, 74, 60, 3, 40);
    int mortar = ramp(196, 186, 170, 2, 20);
    int wood = ramp(196, 148, 92, 4, 40);
    int teal = ramp(44, 150, 150, 2, 30);
    int cream = ramp(236, 222, 190, 2, 20);
    int grout = ramp(40, 50, 56, 1, 0);
    int lampy = ramp(255, 226, 120, 3, 30);
    int lampf = ramp(120, 90, 50, 1, 0);
    int pine = ramp(40, 96, 84, 4, 80);
    int rose = ramp(214, 82, 110, 3, 30);
    int cob = ramp(52, 84, 196, 3, 40);

    for(int b = 0; b < B_COUNT; b++) glow[b] = false;
    glow[B_LAMP] = true;

    uint8_t *t;
    /* Soil and slate are the bases of several blocks */
    speckle(tex[B_SOIL][0], soil, 4);
    for(int i = 0; i < 64; i++) if(rnd(9) == 0) tex[B_SOIL][0][i] = soil;
    for(int i = 0; i < 64; i++) if(rnd(14) == 0) tex[B_SOIL][0][i] = soil + 3;

    t = tex[B_SLATE][0];
    for(int v = 0; v < TEX; v++) {
        int band = ((v + 1) / 3) & 1;
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = slate + 1 + band + (rnd(5) == 0) - (rnd(6) == 0);
    }
    for(int u = 0; u < TEX; u++) if(rnd(3)) t[(2 + (u > 4)) * TEX + u] = slate;

    t = tex[B_TURF][0];
    speckle(t, moss, 4);
    for(int i = 0; i < 64; i++) if(rnd(7) == 0) t[i] = moss + 3;
    /* Turf sides are moss all the way down: upright blades, lighter tips */
    t = tex[B_TURF][1];
    for(int u = 0; u < TEX; u++) {
        int tip = rnd(3);
        for(int v = 0; v < TEX; v++) {
            int c = ((u + (v >> 2)) & 1) ? 1 : 2;
            if(v == tip) c = 3;
            else c -= rnd(7) == 0;
            if(v == 7) c = 0;
            t[v * TEX + u] = moss + c;
        }
    }

    t = tex[B_SAND][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = sand + 1 + (((u + 2 * v) & 3) == 0) + (rnd(5) == 0) - (((u + 2 * v) & 3) == 2);

    t = tex[B_TRUNK][1];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = bark + ((u % 3) == 1 ? 0 : 2) + (rnd(4) == 0);
    t = tex[B_TRUNK][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            int du = u < 4 ? 3 - u : u - 4, dv = v < 4 ? 3 - v : v - 4;
            int d = du > dv ? du : dv;
            t[v * TEX + u] = d == 3 ? bark + 1 : ring + (d & 1) + (d == 0);
        }

    /* Foliage: overlapping round leaves in rows, like roof tiles */
    t = tex[B_FOLIAGE][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            int cu = (u + ((v >> 2) & 1) * 2) & 3, cv = v & 3;
            int d = (cu - 1) * (cu - 1) + (cv - 1) * (cv - 1);
            t[v * TEX + u] = cv == 3 ? leaf : d <= 1 ? leaf + 2 + (cu == 1 && cv == 0) : leaf + 1;
        }

    t = tex[B_NEEDLES][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = pine + (((u + (v >> 1)) & 1) ? 1 : 2) + (rnd(6) == 0) - (rnd(5) == 0);

    t = tex[B_SNOW][0];
    for(int i = 0; i < 64; i++) t[i] = snow + 1 + (rnd(6) == 0) - (rnd(8) == 0);
    /* Snow sides: packed layers with a blue-grey line every few rows */
    t = tex[B_SNOW][1];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            int line = (v == 2 || v == 6) && ((u + v) % 5 != 0);
            t[v * TEX + u] = line ? ice : snow + 1 + (rnd(5) == 0) - (rnd(4) == 0);
        }

    t = tex[B_FROST][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = ice + ((u == v || u + v == 9) ? 2 : 1) - (rnd(9) == 0);

    t = tex[B_OCHRE][1];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = ochre + (v % 3 == 2 ? 0 : 2) + (rnd(4) == 0) - (v % 3 == 1 && rnd(3) == 0);
    t = tex[B_OCHRE][0];
    speckle(t, ochre + 1, 3);

    t = tex[B_COPPER][0];
    for(int i = 0; i < 64; i++) t[i] = tex[B_SLATE][0][i];
    for(int k = 0; k < 4; k++) {
        int u = 1 + rnd(5), v = 1 + rnd(5);
        t[v * TEX + u] = cop + 1; t[v * TEX + u + 1] = cop;
        t[(v + 1) * TEX + u] = rnd(2) ? verd : cop; t[(v + 1) * TEX + u + 1] = verd + 1;
    }

    t = tex[B_CRYSTAL][0];
    for(int i = 0; i < 64; i++) t[i] = tex[B_SLATE][0][i] - (tex[B_SLATE][0][i] > slate);
    for(int k = 0; k < 2; k++) {
        int cu = 2 + k * 3, cv = 2 + k * 3 - (k ? 1 : 0);
        t[(cv - 1) * TEX + cu] = cry + 2;
        t[cv * TEX + cu - 1] = cry; t[cv * TEX + cu] = cry + 2; t[cv * TEX + cu + 1] = cry + 1;
        t[(cv + 1) * TEX + cu] = cry + 1;
    }

    t = tex[B_BASALT][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = bas + 1 + (rnd(4) == 0) - ((u == 3 && v < 5) || (v == 4) || (u == 6 && v > 4));

    t = tex[B_WATER][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = wat + 1 + ((v == 2 && u < 5) || (v == 6 && u > 2)) - (rnd(7) == 0);

    t = tex[B_BRICK][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            int off = (v & 4) ? 2 : 6;
            bool m = (v & 3) == 3 || ((u + off) & 7) == 0;
            t[v * TEX + u] = m ? mortar + rnd(2) : clay + 1 + (rnd(4) == 0) - (rnd(5) == 0);
        }

    t = tex[B_BOARDS][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            int half = u < 4;
            int s = half ? (u + v) : (v - u + 8);
            t[v * TEX + u] = wood + ((s & 3) == 0 ? 0 : 2) + (rnd(5) == 0) - ((u == 4) ? 1 : 0) * ((s & 3) != 0);
        }

    t = tex[B_MOSAIC][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            bool g = (u & 3) == 3 || (v & 3) == 3;
            bool c = ((u >> 2) ^ (v >> 2)) & 1;
            t[v * TEX + u] = g ? grout : (c ? teal + ((u & 3) == 0) : cream + ((v & 3) == 0));
        }

    t = tex[B_LAMP][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++) {
            bool f = u == 0 || v == 0 || u == 7 || v == 7 || ((u == 3 || u == 4) && (v == 3 || v == 4));
            int d = (u < 4 ? 3 - u : u - 4) + (v < 4 ? 3 - v : v - 4);
            t[v * TEX + u] = f ? lampf : lampy + (d < 3 ? 2 : d < 5 ? 1 : 0);
        }

    t = tex[B_ROSE][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = rose + 1 + (((u + v) % 4) == 0) - (u == 0 || v == 7);
    t = tex[B_COBALT][0];
    for(int v = 0; v < TEX; v++)
        for(int u = 0; u < TEX; u++)
            t[v * TEX + u] = cob + 1 + (((u - v + 8) % 4) == 0) - (u == 7 || v == 0);

    /* Faces not drawn above copy their neighbour */
    for(int b = 1; b < B_COUNT; b++) {
        bool side_set = false, bot_set = false;
        for(int i = 0; i < 64; i++) { side_set |= tex[b][1][i] != 0; bot_set |= tex[b][2][i] != 0; }
        if(!side_set) for(int i = 0; i < 64; i++) tex[b][1][i] = tex[b][0][i];
        if(!bot_set) for(int i = 0; i < 64; i++) tex[b][2][i] = tex[b][0][i];
    }
    /* Every texel must name a palette entry */
    for(int b = 0; b < B_COUNT; b++)
        for(int f = 0; f < 3; f++)
            for(int i = 0; i < 64; i++)
                if(tex[b][f][i] >= npal) tex[b][f][i] = npal - 1;
    /* Turf and snow bottoms are soil; trunk bottom is its top */
    for(int i = 0; i < 64; i++) {
        tex[B_TURF][2][i] = tex[B_SOIL][0][i];
        tex[B_SNOW][2][i] = tex[B_SOIL][0][i];
        tex[B_TRUNK][2][i] = tex[B_TRUNK][0][i];
    }
    waterc = 0;
    (void)wat;
}

//--- Light and sky ----------------------------------------------------------------

static uint16_t to565(int r, int g, int b)
{
    r = r < 0 ? 0 : r > 255 ? 255 : r;
    g = g < 0 ? 0 : g > 255 ? 255 : g;
    b = b < 0 ? 0 : b > 255 ? 255 : b;
    return RGB565(r, g, b);
}
static int mix(int a, int b, int k, int n) { return a + (b - a) * k / n; }

static void sky_color(int light, int sun, int *hz, int *zn)
{
    /* Day, dusk and night colours; dusk weight peaks with the sun at the horizon */
    int s = fsin(sun) >> 8;                  /* -256..256, sun height */
    int dusk = 256 - (s < 0 ? -s : s) * 4;   /* near the horizon only */
    if(dusk < 0) dusk = 0;
    int day_h[3] = { 170, 206, 236 }, day_z[3] = { 70, 132, 214 };
    int ngt_h[3] = { 22, 28, 52 }, ngt_z[3] = { 6, 8, 22 };
    int dsk_h[3] = { 236, 132, 84 };
    for(int c = 0; c < 3; c++) {
        hz[c] = mix(ngt_h[c], day_h[c], light, 256);
        zn[c] = mix(ngt_z[c], day_z[c], light, 256);
        hz[c] = mix(hz[c], dsk_h[c], dusk, 400);
    }
}

void render_set_sky(int light, int sun)
{
    static uint16_t lut_fogc;
    if(light < 0) light = 0;
    if(light > 256) light = 256;
    if(light == cur_light && sun == cur_sun) return;
    bool relight = light != cur_light;
    cur_light = light; cur_sun = sun;

    int hz[3], zn[3];
    sky_color(light, sun, hz, zn);
    fogc = to565(hz[0], hz[1], hz[2]);
    for(int i = 0; i <= 32; i++) {
        int k = i < 2 ? 0 : (i - 2);
        sky[i] = to565(mix(hz[0], zn[0], k, 30), mix(hz[1], zn[1], k, 30), mix(hz[2], zn[2], k, 30));
    }
    sunc = light > 60 ? RGB565(255, 246, 200) : RGB565(214, 220, 236);
    stars = light < 64 ? (64 - light) / 5 : 0;
    starc = RGB565(200, 208, 230);
    /* The colour table only when the light or the fog colour really changed */
    if(!relight && fogc == lut_fogc) return;
    lut_fogc = fogc;

    /* Light: daylight 1.0, night 0.3 with a blue cast */
    static const int shade[4] = { 256, 216, 184, 140 };
    int fw[NFOG];
    for(int f = 0; f < NFOG; f++) fw[f] = f * 256 / (NFOG - 1);
    for(int row = 0; row < NROW; row++)
    for(int p = 0; p < npal; p++) {
        int c[3];
        for(int k = 0; k < 3; k++) {
            int base = pal[p][k];
            if(row == 4) { c[k] = base; continue; }
            int lit = base * shade[row] >> 8;
            int night = (lit * 70 >> 8) + (k == 2 ? 14 : k == 1 ? 4 : 0);
            c[k] = night + ((lit - night) * light >> 8);
        }
        for(int f = 0; f < NFOG; f++)
            lut[row][f][p] = to565(c[0] + ((hz[0] - c[0]) * fw[f] >> 8),
                                   c[1] + ((hz[1] - c[1]) * fw[f] >> 8),
                                   c[2] + ((hz[2] - c[2]) * fw[f] >> 8));
    }
    /* Water tint, blended 50% over what is seen through it */
    int wl = 60 + (196 * light >> 8);
    waterc = to565(40 * wl >> 8, 96 * wl >> 8, 190 * wl >> 8);
}

uint16_t block_icon(int b, int u, int v)
{
    uint8_t const *c = pal[tex[b][1][(v & 7) * TEX + (u & 7)]];
    return RGB565(c[0], c[1], c[2]);
}

//--- Setup ------------------------------------------------------------------------

static uint16_t *buf_alloc;

bool render_set_mode(int mode)
{
    static const short modes[3][3] = { { 132, 75, 3 }, { 198, 112, 2 }, { 99, 56, 4 } };
    if(mode < 0 || mode > 2) mode = 0;
    rd_w = modes[mode][0]; rd_h = modes[mode][1]; rd_scale = modes[mode][2];
    if(!buf_alloc) buf_alloc = plat_alloc(198 * 112 * 2 + 32);
    if(!buf_alloc) return false;
    rd_buf = (uint16_t *)(((uintptr_t)buf_alloc + 31) & ~(uintptr_t)31);
    return true;
}

static void rcp_init(void);

void render_init(void)
{
    rcp_init();
    make_textures();
    cur_light = -1;
    render_set_sky(256, 256);
}

//--- Ray caster ---------------------------------------------------------------------

#define TCLAMP 0x00FFFFFFu         /* 256 blocks: never reached */
#define TAN_H 46000                /* tan(half horizontal FOV) = 0.70 -> 70 degrees */

typedef struct { fix x, y, z; } vec;

static void cam_basis(camera_t const *c, vec *f, vec *r, vec *u)
{
    int yaw = (c->yaw >> 6) & 1023, pitch = (c->pitch >> 6) & 1023;
    fix sy = fsin(yaw), cy = fcos(yaw), sp = fsin(pitch), cp = fcos(pitch);
    f->x = fmul(cp, sy); f->y = sp; f->z = fmul(cp, cy);
    r->x = cy; r->y = 0; r->z = -sy;
    u->x = -fmul(sp, sy); u->y = cp; u->z = -fmul(sp, cy);
}

/* 2^32 / m for m = 32768 + 128 k, k = 0..256 (filled by render_init) */
static uint32_t rcp_tab[257];

static void rcp_init(void)
{
    for(int k = 0; k <= 256; k++) {
        uint32_t m = 32768 + 128 * k;
        rcp_tab[k] = (uint32_t)(((uint64_t)1 << 32) / m);
    }
}

/* t per cell = 1 / |d| in 16.16, i.e. 2^32 / |d|, clamped to TCLAMP.
   Normalise |d| into [2^15, 2^16), interpolate the table: no division. */
static inline uint32_t tdelta(int32_t d)
{
    uint32_t a = d < 0 ? -d : d;
    if(a < 256) return TCLAMP;
    if(a >= 65536) {
        if(a >= 131072) a = 131071;
        uint32_t k = (a >> 8) - 256, f = (a >> 1) & 127;
        uint32_t r = rcp_tab[k] - (((rcp_tab[k] - rcp_tab[k + 1]) * f) >> 7);
        return r >> 1;
    }
    int s = 0;
    while(a < 32768) { a <<= 1; s++; }
    uint32_t k = (a >> 7) - 256, f = a & 127;
    uint32_t r = rcp_tab[k] - (((rcp_tab[k] - rcp_tab[k + 1]) * f) >> 7);
    r <<= s;
    return r > TCLAMP ? TCLAMP : r;
}

static inline uint32_t tfirst(uint32_t frac, uint32_t td)
{
    return ((frac >> 4) * (td >> 4)) >> 8;
}

typedef struct {
    uint32_t tmx, tmy, tmz, tdx, tdy, tdz;
    int xo, zo, y;
} ray_t;

/* Walks a ray from cell to cell until a block other than air and skip.
   The step signs are constants, so each of the 8 copies keeps its state in
   registers. Returns the block's index in world[] (face and t set), or -1
   when the ray leaves the view distance or the top of the world. */
static inline __attribute__((always_inline)) int walk(ray_t *R, int const SX,
    int const SY, int const SZ, uint32_t tmax, uint8_t const *W8, int const skip,
    int *face, uint32_t *tout)
{
    uint32_t tmx = R->tmx, tmy = R->tmy, tmz = R->tmz;
    uint32_t const tdx = R->tdx, tdy = R->tdy, tdz = R->tdz;
    int xo = R->xo, zo = R->zo, y = R->y, idx, f;
    for(;;) {
        if(tmx < tmz) {
            if(tmx < tmy) {
                if(tmx > tmax) return -1;
                tmx += tdx;
                xo = (xo + SX * 32) & (WMASK << 5);
                idx = zo | xo | y;
                int b = W8[idx];
                if(b && b != skip) { f = 1; break; }
                continue;
            }
        } else if(tmz < tmy) {
            if(tmz > tmax) return -1;
            tmz += tdz;
            zo = (zo + SZ * 4096) & (WMASK << 12);
            idx = zo | xo | y;
            int b = W8[idx];
            if(b && b != skip) { f = 2; break; }
            continue;
        }
        if(tmy > tmax) return -1;
        tmy += tdy;
        y += SY;
        if(SY > 0 ? y >= WY : y < 0) return -1;
        idx = zo | xo | y;
        int b = W8[idx];
        if(b && b != skip) { f = 0; break; }
    }
    R->tmx = tmx; R->tmy = tmy; R->tmz = tmz;
    R->xo = xo; R->zo = zo; R->y = y;
    *face = f;
    *tout = f == 1 ? tmx - tdx : f == 2 ? tmz - tdz : tmy - tdy;
    return idx;
}

void render_view(camera_t const *cam)
{
    vec f, r, u;
    cam_basis(cam, &f, &r, &u);
    int W = rd_w, H = rd_h;
    fix tanh = TAN_H, tanv = (fix)((int64_t)TAN_H * H / W);

    fix px = cam->x & ((WX << 16) - 1), py = cam->y, pz = cam->z & ((WZ << 16) - 1);
    int cx0 = px >> 16, cy0 = py >> 16, cz0 = pz >> 16;
    uint32_t fxp = px & 0xFFFF, fyp = py & 0xFFFF, fzp = pz & 0xFFFF;
    uint32_t tmax = (uint32_t)rd_dist << 16;
    /* Fog over the last 8 blocks (1 block per level) */
    uint32_t fog0 = rd_dist > 8 ? (uint32_t)(rd_dist - 8) << 16 : 0;
    int fogsh = 16;
    uint8_t const *W8 = world;
    int target = rd_tx >= 0 ? WIDX(rd_tx, rd_ty, rd_tz) : -1;
    int start_b = (cy0 >= 0 && cy0 < WY) ? W8[WIDX(cx0, cy0, cz0)] : 0;
    int under = start_b == B_WATER;

    /* Sun or moon position on screen */
    {
        int sa = cur_sun & 1023;
        vec s = { fcos(sa), fsin(sa), 16000 };
        if(s.y < 0) { s.x = -s.x; s.y = -s.y; s.z = -s.z; }   /* the moon */
        fix sf = fmul(s.x, f.x) + fmul(s.y, f.y) + fmul(s.z, f.z);
        sun_r = -1;
        if(sf > 8000) {
            fix sr = fmul(s.x, r.x) + fmul(s.z, r.z);
            fix su = fmul(s.x, u.x) + fmul(s.y, u.y) + fmul(s.z, u.z);
            int64_t a = (int64_t)sr * 65536 / sf, b = (int64_t)su * 65536 / sf;
            sun_i = (int)(((a * 65536 / tanh) + 65536) * W >> 17);
            sun_j = (int)(((65536 - (b * 65536 / tanv)) * H) >> 17);
            sun_r = W / 40 + 1;
        }
    }

    /* Star field coordinates: one cell per low-res pixel at the screen centre.
       The yaw turns W / (70/360) cells per turn. */
    int32_t star_du = 256;
    int32_t star_p0 = (int32_t)((int64_t)cam->pitch * W * 360 / 70 / 65536);
    int32_t star_u0 = (int32_t)((int64_t)(cam->yaw & 0xFFFF) * W * 360 / 70 * 256 / 65536) - (W / 2) * 256;
    fix stx = (fix)(((int64_t)r.x * 2 * tanh / W) >> 16);
    fix stz = (fix)(((int64_t)r.z * 2 * tanh / W) >> 16);
    uint16_t *out = rd_buf;

    for(int j = 0; j < H; j++) {
        fix vj = tanv - (fix)(((int64_t)tanv * (2 * j + 1)) / H);
        fix hx = fmul(r.x, tanh) - stx / 2, hz = fmul(r.z, tanh) - stz / 2;
        fix dx = f.x + fmul(u.x, vj) - hx;
        fix dy = f.y + fmul(u.y, vj);
        fix dz = f.z + fmul(u.z, vj) - hz;
        bool sunrow = sun_r >= 0 && j >= sun_j - sun_r && j <= sun_j + sun_r;

        /* Y does not change along a row */
                uint32_t tdy = tdelta(dy);
        uint32_t tmy0 = tfirst(dy > 0 ? 65536 - fyp : fyp, tdy);
        int skyi = dy <= 0 ? 0 : (dy >> 11) > 32 ? 32 : (dy >> 11);
        uint16_t skyc = sky[skyi];
        uint32_t star_v = (uint32_t)(star_p0 + (H / 2 - j));
        uint32_t dith0 = (j & 1) ? 0xC000 : 0x4000;

        for(int i = 0; i < W; i++, dx += stx, dz += stz) {
            ray_t R;
            R.tdx = tdelta(dx); R.tdz = tdelta(dz); R.tdy = tdy;
            R.tmx = tfirst(dx > 0 ? 65536 - fxp : fxp, R.tdx);
            R.tmz = tfirst(dz > 0 ? 65536 - fzp : fzp, R.tdz);
            R.tmy = tmy0;
            R.xo = cx0 << 5; R.zo = cz0 << 12; R.y = cy0;
            int oct = (dx > 0) | (dy > 0) << 1 | (dz > 0) << 2;
            int skip = under ? B_WATER : 0;
            uint16_t wcol = 0;
            int wet = under, face = 0, idx;
            uint32_t t = 0;
            for(;;) {
#define WALK(a, b, c) (skip ? walk(&R, a, b, c, tmax, W8, B_WATER, &face, &t) \
                            : walk(&R, a, b, c, tmax, W8, 0, &face, &t))
                switch(oct) {
                case 0: idx = WALK(-1, -1, -1); break;
                case 1: idx = WALK(+1, -1, -1); break;
                case 2: idx = WALK(-1, +1, -1); break;
                case 3: idx = WALK(+1, +1, -1); break;
                case 4: idx = WALK(-1, -1, +1); break;
                case 5: idx = WALK(+1, -1, +1); break;
                case 6: idx = WALK(-1, +1, +1); break;
                default: idx = WALK(+1, +1, +1); break;
                }
#undef WALK
                if(idx < 0 || W8[idx] != B_WATER) break;
                /* Water surface: remember its colour, look on through it */
                skip = B_WATER; wet = 1;
                uint32_t fl = t > fog0 ? (t - fog0) >> fogsh : 0;
                wcol = fl >= NFOG ? fogc : lut[0][fl][tex[B_WATER][0][((i + j) & 7) * 8 + 3]];
            }
            int b = idx < 0 ? 0 : W8[idx];
            if(idx < 0) t = tmax + 1;

            uint16_t col;
            if(t > tmax) {
                col = skyc;
                if(sunrow && i >= sun_i - sun_r && i <= sun_i + sun_r) col = sunc;
                else if(stars && dy > 0) {
                    /* Stars fixed to the view angles (close enough over 70 degrees) */
                    uint32_t su = (uint32_t)(star_u0 + i * star_du) >> 8;
                    uint32_t h = (su * 0x9E3779B1u) ^ (star_v * 0x85EBCA77u);
                    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12;
                    if((h & 1023) < (uint32_t)stars) col = starc;
                }
            } else {
                /* Hit point on the face, for the texel */
                int tu, tv, row, side;
                int32_t ts = (int32_t)(t >> 4), ua, va;
                if(face == 1) {
                    ua = pz + (((dz >> 4) * ts) >> 8);
                    va = ~(py + (((dy >> 4) * ts) >> 8));
                    row = 1; side = 1;
                } else if(face == 2) {
                    ua = px + (((dx >> 4) * ts) >> 8);
                    va = ~(py + (((dy >> 4) * ts) >> 8));
                    row = 2; side = 1;
                } else {
                    ua = px + (((dx >> 4) * ts) >> 8);
                    va = pz + (((dz >> 4) * ts) >> 8);
                    if(dy <= 0) { row = 0; side = 0; } else { row = 3; side = 2; }
                }
                tu = (ua >> 13) & 7; tv = (va >> 13) & 7;
                if(glow[b]) row = 4;
                uint32_t fl = t > fog0 ? (t - fog0 + (dith0 ^ ((i & 1) << 15))) >> fogsh : 0;
                if(fl >= NFOG) fl = NFOG - 1;
                col = lut[row][fl][tex[b][side][tv * TEX + tu]];
                if(idx == target) {
                    /* Outline: the outer 1/20 of the face */
                    uint32_t fu = (ua + 3277) & 0xFFFF, fv = (va + 3277) & 0xFFFF;
                    if(fu < 6554 || fv < 6554) col = 0xFFFF;
                }
            }
            if(wet) {
                if(under) wcol = waterc;
                col = ((col & 0xF7DE) >> 1) + ((wcol & 0xF7DE) >> 1);
            }
            *out++ = col;
        }
    }
}

//--- Picking ---------------------------------------------------------------------

bool pick_block(camera_t const *cam, int reach, int hit[3], int prev[3])
{
    vec f, r, u;
    cam_basis(cam, &f, &r, &u);
    fix p[3] = { cam->x, cam->y, cam->z };
    fix d[3] = { f.x, f.y, f.z };
    int c[3], s[3];
    uint32_t tm[3], td[3];
    for(int k = 0; k < 3; k++) {
        c[k] = p[k] >> 16;
        s[k] = d[k] > 0 ? 1 : -1;
        td[k] = tdelta(d[k]);
        uint32_t fr = p[k] & 0xFFFF;
        tm[k] = tfirst(d[k] > 0 ? 65536 - fr : fr, td[k]);
    }
    uint32_t lim = (uint32_t)reach << 16;
    for(;;) {
        int k = tm[0] < tm[1] ? (tm[0] < tm[2] ? 0 : 2) : (tm[1] < tm[2] ? 1 : 2);
        if(tm[k] > lim) return false;
        for(int q = 0; q < 3; q++) prev[q] = c[q];
        c[k] += s[k];
        tm[k] += td[k];
        if(c[1] < 0 || c[1] >= WY) return false;
        int b = wget(c[0], c[1], c[2]);
        if(b != B_AIR && b != B_WATER) {
            for(int q = 0; q < 3; q++) hit[q] = c[q];
            hit[0] &= WMASK; hit[2] &= WMASK;
            prev[0] &= WMASK; prev[2] &= WMASK;
            return true;
        }
    }
}

//--- Upscale ---------------------------------------------------------------------

void render_blit(uint16_t *scr, bool dim)
{
    int S = rd_scale, W = rd_w;
    int rows = rd_h * S > SCR_H ? SCR_H : rd_h * S;
    uint32_t line32[SCR_W / 2];    /* 4-aligned: SH4 faults on odd 32-bit loads */
    uint16_t *line = (uint16_t *)line32;
    for(int y = 0; y < rows; y += S) {
        uint16_t const *src = rd_buf + (y / S) * W;
        uint16_t *o = line;
        if(dim) {
            for(int i = 0; i < W; i++) {
                uint16_t p = (src[i] >> 2) & 0x39E7;
                for(int k = 0; k < S; k++) *o++ = p;
            }
        } else {
            for(int i = 0; i < W; i++) {
                uint16_t p = src[i];
                for(int k = 0; k < S; k++) *o++ = p;
            }
        }
        /* Copy the line S times with 32-bit stores (the VRAM is uncached) */
        uint32_t const *l32 = line32;
        for(int k = 0; k < S && y + k < rows; k++) {
            uint32_t *d = (uint32_t *)(scr + (y + k) * SCR_W);
            for(int i = 0; i < SCR_W / 2; i++) d[i] = l32[i];
        }
    }
}
