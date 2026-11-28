/* BlockWorld: game state, physics, HUD, menus, save/load. */
#include "bw.h"
#include "font.h"
#include <string.h>

#define SAVE_NAME "BWORLD.SAV"
#define SAVE_MAGIC 0x42573031u     /* "BW01" */
#define TICK_MS 33

int stat_render_ms, stat_frame_ms;

enum { ST_TITLE, ST_GEN, ST_PLAY, ST_MENU, ST_HELP, ST_PICK, ST_QUIT, ST_DONE };

typedef struct {
    uint32_t magic, seed;
    int32_t x, y, z, yaw, pitch;
    uint32_t todf;
    uint8_t hotbar[9], sel, fly, mode, dist, stats, timestop, pad;
    uint32_t rle_len;
} save_hdr;

static struct {
    int state, back_state;         /* back_state: where help / pick return */
    fix x, y, z, vx, vy, vz;       /* feet position, velocity in blocks per tick */
    int yaw, pitch;
    bool ground, fly, in_water;
    uint8_t hotbar[9];
    int sel;
    uint32_t todf;                 /* time of day << 16; 0 = midnight */
    bool timestop, stats;
    int mode, dist;
    int acc_ms, act_cool;
    uint32_t prev;
    int menu_i, pick_i, title_i, quit_i;
    char toast[48];
    int toast_ms, name_ms;
    int fps10, frames, fps_ms;
    uint32_t gen_seed;
    int gen_then;                  /* state after ST_GEN */
    bool gen_load;
    bool have_save;
} G;

//--- Text and boxes ------------------------------------------------------------------

void fill_rect(uint16_t *scr, int x, int y, int w, int h, uint16_t c)
{
    if(x < 0) { w += x; x = 0; }
    if(y < 0) { h += y; y = 0; }
    if(x + w > SCR_W) w = SCR_W - x;
    if(y + h > SCR_H) h = SCR_H - y;
    for(int j = 0; j < h; j++) {
        uint16_t *p = scr + (y + j) * SCR_W + x;
        for(int i = 0; i < w; i++) p[i] = c;
    }
}

void shade_rect(uint16_t *scr, int x, int y, int w, int h)
{
    if(x < 0) { w += x; x = 0; }
    if(y < 0) { h += y; y = 0; }
    if(x + w > SCR_W) w = SCR_W - x;
    if(y + h > SCR_H) h = SCR_H - y;
    for(int j = 0; j < h; j++) {
        uint16_t *p = scr + (y + j) * SCR_W + x;
        for(int i = 0; i < w; i++) p[i] = ((p[i] >> 1) & 0x7BEF) - ((p[i] >> 3) & 0x18E3);
    }
}

int text_w(char const *s, int scale)
{
    int w = 0;
    for(; *s; s++) {
        int c = (unsigned char)*s;
        if(c < 32 || c > 127) c = '?';
        w += font_w[c - 32] * scale;
    }
    return w;
}

int draw_text(uint16_t *scr, int x, int y, uint16_t color, int scale, char const *s)
{
    for(; *s; s++) {
        int c = (unsigned char)*s;
        if(c < 32 || c > 127) c = '?';
        c -= 32;
        unsigned short const *g = &font_bits[c * FONT_H];
        for(int r = 0; r < FONT_H; r++) {
            unsigned bits = g[r];
            for(int b = 0; bits; b++, bits >>= 1) {
                if(!(bits & 1)) continue;
                int px = x + b * scale, py = y + r * scale;
                for(int sy = 0; sy < scale; sy++)
                for(int sx = 0; sx < scale; sx++) {
                    int X = px + sx, Y = py + sy;
                    if(X >= 0 && X < SCR_W && Y >= 0 && Y < SCR_H) scr[Y * SCR_W + X] = color;
                }
            }
        }
        x += font_w[c] * scale;
    }
    return x;
}

static void text_shadow(uint16_t *scr, int x, int y, uint16_t c, int scale, char const *s)
{
    draw_text(scr, x + scale, y + scale, 0, scale, s);
    draw_text(scr, x, y, c, scale, s);
}
static void text_mid(uint16_t *scr, int y, uint16_t c, int scale, char const *s)
{
    text_shadow(scr, (SCR_W - text_w(s, scale)) / 2, y, c, scale, s);
}

/* Tiny printf: %d, %s, %c and %u only */
static void fmt(char *o, int max, char const *f, ...)
{
    __builtin_va_list ap;
    __builtin_va_start(ap, f);
    char *e = o + max - 1;
    for(; *f && o < e; f++) {
        if(*f != '%') { *o++ = *f; continue; }
        f++;
        if(*f == 's') { char const *s = __builtin_va_arg(ap, char const *); while(*s && o < e) *o++ = *s++; }
        else if(*f == 'c') { *o++ = (char)__builtin_va_arg(ap, int); }
        else if(*f == 'd' || *f == 'u') {
            long v = *f == 'd' ? (long)__builtin_va_arg(ap, int) : (long)__builtin_va_arg(ap, unsigned);
            char tmp[12]; int n = 0;
            if(v < 0) { *o++ = '-'; v = -v; }
            do { tmp[n++] = '0' + v % 10; v /= 10; } while(v);
            while(n && o < e) *o++ = tmp[--n];
        }
    }
    *o = 0;
    __builtin_va_end(ap);
}

#define C_AMBER RGB565(255, 170, 40)
#define C_PANEL RGB565(20, 26, 34)
#define C_EDGE  RGB565(92, 120, 140)
#define C_TXT   RGB565(236, 240, 244)
#define C_DIMT  RGB565(150, 160, 170)

static void panel(uint16_t *scr, int x, int y, int w, int h)
{
    fill_rect(scr, x, y, w, h, C_PANEL);
    fill_rect(scr, x, y, w, 2, C_EDGE);
    fill_rect(scr, x, y + h - 2, w, 2, C_EDGE);
    fill_rect(scr, x, y, 2, h, C_EDGE);
    fill_rect(scr, x + w - 2, y, 2, h, C_EDGE);
}

static void icon(uint16_t *scr, int x, int y, int b, int s)
{
    for(int v = 0; v < 8; v++)
        for(int u = 0; u < 8; u++)
            fill_rect(scr, x + u * s, y + v * s, s, s, block_icon(b, u, v));
}

static void toast(char const *s)
{
    strncpy(G.toast, s, sizeof G.toast - 1);
    G.toast[sizeof G.toast - 1] = 0;
    G.toast_ms = 2500;
}

//--- World setup, save and load ---------------------------------------------------------

static void spawn(void)
{
    /* Nearest dry column to the middle, on a spiral */
    for(int r = 0; r < 64; r++)
    for(int dz = -r; dz <= r; dz++)
    for(int dx = -r; dx <= r; dx++) {
        if(dx != -r && dx != r && dz != -r && dz != r) continue;
        int x = 64 + dx, z = 64 + dz, y = WY - 3;
        while(y > 0 && wget(x, y, z) == B_AIR) y--;
        int b = wget(x, y, z);
        if(b == B_WATER || b == B_FROST || b == B_FOLIAGE || b == B_NEEDLES) continue;
        G.x = (x << 16) + FONE / 2; G.z = (z << 16) + FONE / 2;
        G.y = (y + 1) << 16;
        G.vx = G.vy = G.vz = 0;
        return;
    }
    G.x = G.z = 64 << 16; G.y = (WY - 4) << 16;
}

/* RLE of a XOR b: control byte c < 128: c + 1 literal bytes follow;
   c >= 128: a run of (((c & 127) << 8) | next) + 1 zero bytes. */
static int rle_xor(uint8_t const *a, uint8_t const *b, int n, uint8_t *out)
{
    int o = 0, i = 0;
    while(i < n) {
        int z = 0;
        while(i + z < n && z < 32768 && a[i + z] == b[i + z]) z++;
        if(z >= 3 || (z > 0 && i + z == n)) {
            out[o++] = 128 | ((z - 1) >> 8); out[o++] = (z - 1) & 255;
            i += z; continue;
        }
        int l = 0;
        while(i + l < n && l < 128) {
            if(i + l + 2 < n && a[i + l] == b[i + l] && a[i + l + 1] == b[i + l + 1]
               && a[i + l + 2] == b[i + l + 2]) break;
            l++;
        }
        out[o++] = l - 1;
        for(int k = 0; k < l; k++) out[o++] = a[i + k] ^ b[i + k];
        i += l;
    }
    return o;
}

static bool unrle_xor(uint8_t *dst, int n, uint8_t const *in, int len)
{
    int i = 0, p = 0;
    while(p < len && i <= n) {
        int c = in[p++];
        if(c & 128) {
            if(p >= len) return false;
            i += (((c & 127) << 8) | in[p++]) + 1;
        } else {
            int l = c + 1;
            if(p + l > len || i + l > n) return false;
            for(int k = 0; k < l; k++) dst[i + k] ^= in[p + k];
            p += l; i += l;
        }
    }
    return i == n;
}

static void save_world(void)
{
    uint8_t *gen = plat_alloc(WORLD_BYTES);
    uint8_t *buf = plat_alloc(sizeof(save_hdr) + WORLD_BYTES + WORLD_BYTES / 64 + 16);
    if(!gen || !buf) { toast("Not enough memory to save"); goto out; }
    world_generate(gen, world_seed);
    save_hdr h;
    memset(&h, 0, sizeof h);
    h.magic = SAVE_MAGIC; h.seed = world_seed;
    h.x = G.x; h.y = G.y; h.z = G.z; h.yaw = G.yaw; h.pitch = G.pitch;
    h.todf = G.todf; memcpy(h.hotbar, G.hotbar, 9); h.sel = G.sel; h.fly = G.fly;
    h.mode = G.mode; h.dist = G.dist; h.stats = G.stats; h.timestop = G.timestop;
    h.rle_len = rle_xor(world, gen, WORLD_BYTES, buf + sizeof h);
    memcpy(buf, &h, sizeof h);
    int size = sizeof h + h.rle_len;
    int rc = plat_save(SAVE_NAME, buf, size);
    char m[48];
    if(rc < 0) fmt(m, sizeof m, "Save failed (error %d)", rc);
    else fmt(m, sizeof m, "World saved: %s (%u bytes)", SAVE_NAME, (unsigned)size);
    toast(m);
    if(rc >= 0) G.have_save = true;
out:
    if(gen) plat_free(gen);
    if(buf) plat_free(buf);
}

static bool load_world(void)
{
    int max = sizeof(save_hdr) + WORLD_BYTES + WORLD_BYTES / 64 + 16;
    uint8_t *buf = plat_alloc(max);
    bool ok = false;
    if(!buf) { toast("Not enough memory to load"); return false; }
    int n = plat_load(SAVE_NAME, buf, max);
    save_hdr h;
    if(n < (int)sizeof h) { toast(n == -1 ? "No saved world yet" : "Save file unreadable"); goto out; }
    memcpy(&h, buf, sizeof h);
    if(h.magic != SAVE_MAGIC || (int)(sizeof h + h.rle_len) > n) { toast("Save file is not a BlockWorld save"); goto out; }
    world_seed = h.seed;
    world_generate(world, h.seed);
    if(!unrle_xor(world, WORLD_BYTES, buf + sizeof h, h.rle_len)) {
        toast("Save file damaged: fresh world");
        world_generate(world, h.seed);
        spawn();
        goto out;
    }
    G.x = h.x; G.y = h.y; G.z = h.z; G.yaw = h.yaw; G.pitch = h.pitch;
    G.todf = h.todf; memcpy(G.hotbar, h.hotbar, 9); G.sel = h.sel % 9; G.fly = h.fly;
    G.mode = h.mode % 3; G.dist = h.dist; G.stats = h.stats; G.timestop = h.timestop;
    if(G.dist < 8 || G.dist > 32) G.dist = 20;
    for(int i = 0; i < 9; i++) if(G.hotbar[i] == 0 || G.hotbar[i] >= B_COUNT) G.hotbar[i] = B_SLATE;
    G.vx = G.vy = G.vz = 0;
    render_set_mode(G.mode);
    toast("World loaded");
    ok = true;
out:
    plat_free(buf);
    return ok;
}

//--- Init -----------------------------------------------------------------------------

static const uint8_t default_bar[9] = {
    B_TURF, B_SLATE, B_BOARDS, B_BRICK, B_MOSAIC, B_LAMP, B_FROST, B_ROSE, B_COBALT };

bool game_init(void)
{
    memset(&G, 0, sizeof G);
    world = plat_alloc(WORLD_BYTES);
    if(!world) return false;
    render_init();
    G.mode = 0; G.dist = 20;
    if(!render_set_mode(G.mode)) return false;
    memcpy(G.hotbar, default_bar, 9);
    G.todf = 0x5000u << 16;
    world_seed = 0xB10C;
    world_generate(world, world_seed);
    spawn();
    G.have_save = plat_file_exists(SAVE_NAME);
    G.state = ST_TITLE;
    G.title_i = G.have_save ? 0 : 1;
    return true;
}

void game_teleport(int x, int y, int z, int yaw, int pitch)
{
    if(y < 0) {                     /* on the ground */
        y = WY - 3;
        while(y > 0 && !solid(wget(x, y, z)) && wget(x, y, z) != B_WATER) y--;
        y++;
    }
    G.x = (x << 16) + FONE / 2; G.y = y << 16; G.z = (z << 16) + FONE / 2;
    G.yaw = yaw & 0xFFFF; G.pitch = pitch;
    G.vx = G.vy = G.vz = 0;
}

void game_free(void)
{
    if(world) plat_free(world);
    world = 0;
}

//--- Physics -----------------------------------------------------------------------

#define HW 19661                   /* half width 0.3 */
#define PH 114688                  /* height 1.75 */
#define EYE 104858                 /* eye 1.6 above the feet */

static bool box_hits(fix x, fix y, fix z)
{
    int x0 = (x - HW) >> 16, x1 = (x + HW - 1) >> 16;
    int z0 = (z - HW) >> 16, z1 = (z + HW - 1) >> 16;
    int y0 = y >> 16, y1 = (y + PH - 1) >> 16;
    for(int by = y0; by <= y1; by++)
    for(int bz = z0; bz <= z1; bz++)
    for(int bx = x0; bx <= x1; bx++)
        if(solid(wget(bx, by, bz))) return true;
    return false;
}

static void move_axis(int axis, fix d)
{
    if(!d) return;
    fix nx = G.x, ny = G.y, nz = G.z;
    if(axis == 0) nx += d; else if(axis == 1) ny += d; else nz += d;
    if(!box_hits(nx, ny, nz)) { G.x = nx; G.y = ny; G.z = nz; return; }
    /* Blocked: move up to the face of the block */
    if(axis == 0) {
        G.x = d > 0 ? (((nx + HW) >> 16) << 16) - HW - 1 : ((((nx - HW) >> 16) + 1) << 16) + HW;
        G.vx = 0;
    } else if(axis == 2) {
        G.z = d > 0 ? (((nz + HW) >> 16) << 16) - HW - 1 : ((((nz - HW) >> 16) + 1) << 16) + HW;
        G.vz = 0;
    } else {
        if(d > 0) G.y = (((ny + PH) >> 16) << 16) - PH - 1;
        else { G.y = ((ny >> 16) + 1) << 16; G.ground = true; }
        G.vy = 0;
    }
    if(box_hits(G.x, G.y, G.z)) {   /* Safety: never end inside a block */
        if(axis == 0) G.x -= d; else if(axis == 1) G.y -= d; else G.z -= d;
    }
}

static void tick(uint32_t bt)
{
    int yaw10 = (G.yaw >> 6) & 1023;
    fix fs = fsin(yaw10), fc = fcos(yaw10);
    int f = 0, s = 0;
    if(bt & BT_FWD) f++;
    if(bt & BT_BACK) f--;
    if(bt & BT_SRIGHT) s++;
    if(bt & BT_SLEFT) s--;
    int fb = wget(G.x >> 16, (G.y + 16384) >> 16, G.z >> 16);
    G.in_water = fb == B_WATER || wget(G.x >> 16, (G.y + EYE) >> 16, G.z >> 16) == B_WATER;

    fix speed = G.fly ? 17476 : G.in_water ? 5461 : 9393;   /* 8, 2.5, 4.3 blocks/s */
    fix mx = f * fs + s * fc, mz = f * fc - s * fs;
    if(f && s) { mx = fmul(mx, 46341); mz = fmul(mz, 46341); }
    G.vx = fmul(mx, speed); G.vz = fmul(mz, speed);

    if(G.fly) {
        G.vy = 0;
        if(bt & BT_JUMP) G.vy = 13107;
        if(bt & BT_DOWN) G.vy = -13107;
    } else if(G.in_water) {
        G.vy -= 600;
        if(bt & BT_JUMP) G.vy = 5000;
        if(G.vy < -6000) G.vy = -6000;
    } else {
        if((bt & BT_JUMP) && G.ground) G.vy = 17913;
        G.vy -= 1893;
        if(G.vy < -58000) G.vy = -58000;
    }
    G.ground = false;
    move_axis(0, G.vx);
    move_axis(2, G.vz);
    move_axis(1, G.vy);
    G.x &= (WX << 16) - 1;
    G.z &= (WZ << 16) - 1;
    if(G.y < FONE) G.y = FONE;
    if(G.y > ((WY - 2) << 16) - EYE) { G.y = ((WY - 2) << 16) - EYE; if(G.vy > 0) G.vy = 0; }

    /* Look: faster after the key has been held a while */
    int turn = 600;
    if(bt & BT_LOOKL) G.yaw -= turn;
    if(bt & BT_LOOKR) G.yaw += turn;
    if(bt & BT_LOOKU) G.pitch += 450;
    if(bt & BT_LOOKD) G.pitch -= 450;
    if(G.pitch > 15000) G.pitch = 15000;
    if(G.pitch < -15000) G.pitch = -15000;
    G.yaw &= 0xFFFF;
}

static void cam_of_player(camera_t *c)
{
    c->x = G.x; c->y = G.y + EYE; c->z = G.z;
    c->yaw = G.yaw; c->pitch = G.pitch;
}

static void edit_blocks(uint32_t bt, uint32_t pr)
{
    camera_t c;
    cam_of_player(&c);
    int hit[3], prev[3];
    bool h = pick_block(&c, 5, hit, prev);
    if(h) { rd_tx = hit[0]; rd_ty = hit[1]; rd_tz = hit[2]; }
    else rd_tx = -1;
    if(G.act_cool > 0) G.act_cool--;
    bool brk = (pr & BT_BREAK) || ((bt & BT_BREAK) && G.act_cool == 0);
    bool plc = (pr & BT_PLACE) || ((bt & BT_PLACE) && G.act_cool == 0);
    if(!h) return;
    if(brk) {
        G.act_cool = 8;
        if(hit[1] > 0) wset(hit[0], hit[1], hit[2], B_AIR);
    } else if(plc) {
        G.act_cool = 8;
        int b = G.hotbar[G.sel];
        int cur = wget(prev[0], prev[1], prev[2]);
        if(prev[1] < 1 || prev[1] >= WY || (cur != B_AIR && cur != B_WATER)) return;
        wset(prev[0], prev[1], prev[2], b);
        if(solid(b) && box_hits(G.x, G.y, G.z)) wset(prev[0], prev[1], prev[2], cur);
    }
}

//--- Day and night -------------------------------------------------------------------

static int sun_angle(void) { return (int)((G.todf >> 22) & 1023) - 256; }
static int daylight(void)
{
    int s = fsin(sun_angle()) >> 8;
    int l = 90 + s * 2;
    return (l < 0 ? 0 : l > 256 ? 256 : l) & ~3;
}

//--- HUD ---------------------------------------------------------------------------

static void draw_hud(uint16_t *scr)
{
    /* Crosshair: a small ring of four ticks */
    int cx = SCR_W / 2, cy = (rd_h * rd_scale > SCR_H ? SCR_H : rd_h * rd_scale) / 2;
    fill_rect(scr, cx - 6, cy - 1, 4, 2, 0); fill_rect(scr, cx + 3, cy - 1, 4, 2, 0);
    fill_rect(scr, cx - 1, cy - 6, 2, 4, 0); fill_rect(scr, cx - 1, cy + 3, 2, 4, 0);
    fill_rect(scr, cx - 5, cy, 3, 1, 0xFFFF); fill_rect(scr, cx + 3, cy, 3, 1, 0xFFFF);
    fill_rect(scr, cx, cy - 5, 1, 3, 0xFFFF); fill_rect(scr, cx, cy + 3, 1, 3, 0xFFFF);

    /* Hotbar: nine slots, a tray along the bottom */
    int x0 = (SCR_W - 9 * 24) / 2, y0 = SCR_H - 25;
    shade_rect(scr, x0 - 3, y0 - 3, 9 * 24 + 4, 26);
    for(int i = 0; i < 9; i++) {
        int x = x0 + i * 24;
        if(i == G.sel) {
            fill_rect(scr, x - 2, y0 - 2, 22, 22, C_AMBER);
            fill_rect(scr, x, y0, 18, 18, 0);
        }
        icon(scr, x + 1, y0 + 1, G.hotbar[i], 2);
        char n[2] = { '1' + i, 0 };
        (void)n;
    }
    if(G.name_ms > 0) {
        char const *nm = block_name(G.hotbar[G.sel]);
        text_shadow(scr, (SCR_W - text_w(nm, 1)) / 2, y0 - 19, C_TXT, 1, nm);
    }
    if(G.fly) text_shadow(scr, x0 + 9 * 24 + 6, y0 + 3, C_AMBER, 1, "FLY");

    if(G.stats) {
        char m[64];
        int hrs = (int)((G.todf >> 16) * 24 >> 16), mins = (int)(((G.todf >> 16) * 24 * 60 >> 16) % 60);
        fmt(m, sizeof m, "%d.%d fps  view %dms  %d,%d,%d  %c%d:%c%d", G.fps10 / 10, G.fps10 % 10,
            stat_render_ms, G.x >> 16, G.y >> 16, G.z >> 16,
            '0' + hrs / 10, hrs % 10, '0' + mins / 10, mins % 10);
        shade_rect(scr, 0, 0, text_w(m, 1) + 8, 15);
        draw_text(scr, 4, 1, C_TXT, 1, m);
        fmt(m, sizeof m, "%dx%d x%d, view %d blocks, free %u KiB", rd_w, rd_h, rd_scale, rd_dist,
            (unsigned)(plat_ram_free() >> 10));
        shade_rect(scr, 0, 15, text_w(m, 1) + 8, 14);
        draw_text(scr, 4, 15, C_DIMT, 1, m);
    }
    if(G.toast_ms > 0) {
        int w = text_w(G.toast, 1) + 16;
        panel(scr, (SCR_W - w) / 2, G.stats ? 32 : 6, w, 19);
        draw_text(scr, (SCR_W - w) / 2 + 8, (G.stats ? 32 : 6) + 3, C_TXT, 1, G.toast);
    }
}

//--- Menus -------------------------------------------------------------------------

static void list(uint16_t *scr, char const *title, char const *const *items, int n, int sel, int w)
{
    int h = 30 + n * 16 + 8;
    int x = (SCR_W - w) / 2, y = (SCR_H - h) / 2;
    panel(scr, x, y, w, h);
    text_shadow(scr, x + (w - text_w(title, 1)) / 2, y + 7, C_AMBER, 1, title);
    for(int i = 0; i < n; i++) {
        int yy = y + 28 + i * 16;
        if(i == sel) {
            fill_rect(scr, x + 6, yy - 1, w - 12, 15, RGB565(60, 80, 96));
            fill_rect(scr, x + 6, yy - 1, 3, 15, C_AMBER);
        }
        draw_text(scr, x + 16, yy, i == sel ? 0xFFFF : C_TXT, 1, items[i]);
    }
}

static int nav(uint32_t pr, int i, int n)
{
    if(pr & BT_LOOKU) i = (i + n - 1) % n;
    if(pr & BT_LOOKD) i = (i + 1) % n;
    return i;
}

static void help_screen(uint16_t *scr)
{
    fill_rect(scr, 0, 0, SCR_W, SCR_H, C_PANEL);
    fill_rect(scr, 0, 0, SCR_W, 24, RGB565(36, 52, 64));
    text_shadow(scr, 10, 5, C_AMBER, 1, "BlockWorld controls");
    static char const *const L[][2] = {
        { "Arrows", "look around" },
        { "8  5", "walk forward / back" },
        { "4  6", "step left / right" },
        { "EXE or 0", "jump (swim up, fly up)" },
        { "2", "fly down (in fly mode)" },
        { "7", "break the block in the sights" },
        { "9", "place the selected block" },
        { "1  3  or  -  +", "hotbar left / right" },
        { "OK", "pause menu: save, load, block list,..." },
        { "BACK", "quit (asks whether to save)" },
        { "X,\x7f,T", "show / hide frame rate and position" },
    };
    int y = 32;
    for(unsigned i = 0; i < sizeof L / sizeof L[0]; i++, y += 15) {
        draw_text(scr, 16, y, C_AMBER, 1, L[i][0]);
        draw_text(scr, 130, y, C_TXT, 1, L[i][1]);
    }
    draw_text(scr, 16, SCR_H - 18, C_DIMT, 1, "The world wraps round at its edges.  OK / BACK: return");
}

static int pick_list[B_COUNT], pick_n;

static void pick_screen(uint16_t *scr)
{
    int cols = 7, cw = 46, ch = 40;
    int rows = (pick_n + cols - 1) / cols;
    int w = cols * cw + 16, h = rows * ch + 52;
    int x0 = (SCR_W - w) / 2, y0 = (SCR_H - h) / 2;
    panel(scr, x0, y0, w, h);
    text_shadow(scr, x0 + 10, y0 + 6, C_AMBER, 1, "Choose a block for this slot");
    for(int i = 0; i < pick_n; i++) {
        int x = x0 + 8 + (i % cols) * cw + 7, y = y0 + 26 + (i / cols) * ch;
        if(i == G.pick_i) fill_rect(scr, x - 4, y - 4, 32, 32, C_AMBER);
        icon(scr, x, y, pick_list[i], 3);
    }
    char const *nm = block_name(pick_list[G.pick_i]);
    draw_text(scr, x0 + (w - text_w(nm, 1)) / 2, y0 + h - 20, C_TXT, 1, nm);
}

static void title_screen(uint16_t *scr, int dt)
{
    camera_t c;
    static int spin;
    spin += dt * 3;
    c.x = (64 << 16) + FONE / 2; c.z = (64 << 16) + FONE / 2;
    int y = WY - 3;
    while(y > 0 && wget(64, y, 64) == B_AIR) y--;
    c.y = (y + 5) << 16;
    if(c.y > (WY - 2) << 16) c.y = (WY - 2) << 16;
    c.yaw = spin & 0xFFFF; c.pitch = -2600;
    rd_tx = -1;
    render_set_sky(daylight(), sun_angle() & 1023);
    render_view(&c);
    render_blit(scr, false);
    /* The title: big letters with a thick drop shadow */
    char const *t = "BlockWorld";
    int tw = text_w(t, 4), tx = (SCR_W - tw) / 2;
    draw_text(scr, tx + 4, 24, RGB565(30, 20, 10), 4, t);
    draw_text(scr, tx, 20, RGB565(236, 240, 220), 4, t);
    draw_text(scr, tx, 20, C_AMBER, 4, "Block");
    text_mid(scr, 76, C_TXT, 1, "a voxel sandbox for the fx-CG100");
    static char const *const items[] = { "Continue saved world", "New world", "Controls", "Quit" };
    int n = 4;
    int bx = (SCR_W - 180) / 2, by = 104;
    shade_rect(scr, bx, by - 6, 180, n * 18 + 10);
    for(int i = 0; i < n; i++) {
        bool off = i == 0 && !G.have_save;
        uint16_t col = off ? C_DIMT : i == G.title_i ? 0xFFFF : C_TXT;
        if(i == G.title_i) fill_rect(scr, bx + 4, by + i * 18 - 2, 4, 15, C_AMBER);
        draw_text(scr, bx + 16, by + i * 18, col, 1, items[i]);
    }
    draw_text(scr, 6, SCR_H - 16, C_DIMT, 1, "Up/Down + OK");
}

//--- The frame ------------------------------------------------------------------------

static void start_gen(uint32_t seed, bool load)
{
    G.gen_seed = seed; G.gen_load = load;
    G.state = ST_GEN;
}

static char const *const menu_items_base[] = {
    "Resume", "Save world", "Load saved world", "Choose block for slot",
    NULL, NULL, NULL, NULL, NULL, "Controls", "New world", "Quit",
};
#define MENU_N 12

bool game_frame(uint16_t *scr, uint32_t bt, int dt)
{
    uint32_t pr = bt & ~G.prev;
    G.prev = bt;
    if(dt > 250) dt = 250;
    if(G.toast_ms > 0) G.toast_ms -= dt;
    if(G.name_ms > 0) G.name_ms -= dt;

    G.frames++; G.fps_ms += dt;
    if(G.fps_ms >= 1000) { G.fps10 = G.frames * 10000 / G.fps_ms; G.frames = 0; G.fps_ms = 0; }

    switch(G.state) {
    case ST_TITLE: {
        int n = 4;
        G.title_i = nav(pr, G.title_i, n);
        if(pr & (BT_OK | BT_JUMP)) {
            if(G.title_i == 0 && G.have_save) start_gen(0, true);
            else if(G.title_i == 1) start_gen(world_seed * 1103515245u + plat_ms() + 77, false);
            else if(G.title_i == 2) { G.back_state = ST_TITLE; G.state = ST_HELP; }
            else if(G.title_i == 3) { G.state = ST_DONE; return false; }
        }
        if(pr & BT_QUIT) { G.state = ST_DONE; return false; }
        if(G.state == ST_TITLE) title_screen(scr, dt);
        if(G.state == ST_HELP) help_screen(scr);
        if(G.state == ST_GEN) goto draw_gen;
        return true;
    }
    case ST_GEN:
        if(G.gen_load) {
            if(!load_world()) { world_generate(world, world_seed); spawn(); }
        } else {
            world_seed = G.gen_seed;
            world_generate(world, world_seed);
            spawn();
            G.yaw = 0; G.pitch = 0; G.todf = 0x5000u << 16;
            toast("A new world");
        }
        G.state = ST_PLAY;
        G.acc_ms = 0;
        break;
    case ST_PLAY:
        if(pr & (BT_MENU | BT_OK)) { G.state = ST_MENU; G.menu_i = 0; break; }
        if(pr & BT_QUIT) { G.state = ST_QUIT; G.quit_i = 0; break; }
        if(pr & BT_STATS) G.stats = !G.stats;
        if(pr & BT_PREV) { G.sel = (G.sel + 8) % 9; G.name_ms = 1500; }
        if(pr & BT_NEXT) { G.sel = (G.sel + 1) % 9; G.name_ms = 1500; }
        G.acc_ms += dt;
        while(G.acc_ms >= TICK_MS) {
            G.acc_ms -= TICK_MS;
            tick(bt);
            edit_blocks(bt, pr);
            pr = 0;
        }
        if(!G.timestop) G.todf += (uint32_t)dt * 7168u;
        break;
    case ST_MENU: {
        G.menu_i = nav(pr, G.menu_i, MENU_N);
        if(pr & (BT_QUIT | BT_MENU)) { G.state = ST_PLAY; break; }
        if(pr & (BT_OK | BT_JUMP)) {
            switch(G.menu_i) {
            case 0: G.state = ST_PLAY; break;
            case 1: save_world(); G.state = ST_PLAY; break;
            case 2: start_gen(0, true); break;
            case 3:
                pick_n = 0;
                for(int b = 1; b < B_COUNT; b++) pick_list[pick_n++] = b;
                G.pick_i = 0;
                for(int i = 0; i < pick_n; i++) if(pick_list[i] == G.hotbar[G.sel]) G.pick_i = i;
                G.state = ST_PICK; break;
            case 4: G.mode = (G.mode + 1) % 3; render_set_mode(G.mode); break;
            case 5: G.dist = G.dist >= 28 ? 12 : G.dist + 4; break;
            case 6: G.fly = !G.fly; G.vy = 0; break;
            case 7: G.todf += 0x2000u << 16; break;
            case 8: G.timestop = !G.timestop; break;
            case 9: G.back_state = ST_MENU; G.state = ST_HELP; break;
            case 10: start_gen(world_seed * 1103515245u + plat_ms() + 77, false); break;
            case 11: G.state = ST_QUIT; G.quit_i = 0; break;
            }
        }
        break;
    }
    case ST_HELP:
        if(pr & (BT_OK | BT_QUIT | BT_MENU | BT_JUMP)) G.state = G.back_state;
        if(G.state == ST_TITLE) { title_screen(scr, dt); return true; }
        break;
    case ST_PICK: {
        int cols = 7;
        if(pr & BT_LOOKL) G.pick_i = (G.pick_i + pick_n - 1) % pick_n;
        if(pr & BT_LOOKR) G.pick_i = (G.pick_i + 1) % pick_n;
        if(pr & BT_LOOKU) G.pick_i = (G.pick_i + pick_n - cols) % pick_n;
        if(pr & BT_LOOKD) G.pick_i = (G.pick_i + cols) % pick_n;
        if(pr & (BT_OK | BT_JUMP | BT_PLACE)) {
            G.hotbar[G.sel] = pick_list[G.pick_i]; G.name_ms = 1500; G.state = ST_PLAY;
        }
        if(pr & (BT_QUIT | BT_MENU)) G.state = ST_MENU;
        break;
    }
    case ST_QUIT:
        G.quit_i = nav(pr, G.quit_i, 3);
        if(pr & BT_QUIT) G.state = ST_PLAY;
        if(pr & (BT_OK | BT_JUMP)) {
            if(G.quit_i == 0) save_world();
            if(G.quit_i < 2) { G.state = ST_DONE; return false; }
            G.state = ST_PLAY;
        }
        break;
    case ST_DONE:
        return false;
    }

    if(G.state == ST_GEN) {
    draw_gen:
        fill_rect(scr, 0, 0, SCR_W, SCR_H, RGB565(18, 22, 30));
        text_mid(scr, 96, C_AMBER, 2, G.gen_load ? "Loading the world" : "Shaping the land");
        text_mid(scr, 130, C_DIMT, 1, "128 x 128 x 32 blocks");
        return true;
    }

    /* The view */
    camera_t c;
    cam_of_player(&c);
    rd_dist = G.dist;
    render_set_sky(daylight(), sun_angle() & 1023);
    if(G.state != ST_PLAY) rd_tx = -1;
    uint32_t t0 = plat_ms();
    if(G.state == ST_PLAY || G.state == ST_MENU || G.state == ST_PICK || G.state == ST_QUIT)
        render_view(&c);
    stat_render_ms = (int)(plat_ms() - t0);
    bool menuish = G.state != ST_PLAY;
    if(G.state == ST_HELP) help_screen(scr);
    else render_blit(scr, menuish);
    if(G.state == ST_PLAY) draw_hud(scr);

    if(G.state == ST_MENU) {
        char m4[32], m5[32], m6[24], m8[24];
        static char const *const modes[3] = { "View: fast 132x75", "View: sharp 198x112", "View: turbo 99x56" };
        fmt(m5, sizeof m5, "View distance: %d blocks", G.dist);
        fmt(m6, sizeof m6, "Fly mode: %s", G.fly ? "on" : "off");
        fmt(m8, sizeof m8, "Time: %s", G.timestop ? "stopped" : "running");
        fmt(m4, sizeof m4, "%s", modes[G.mode]);
        char const *items[MENU_N];
        for(int i = 0; i < MENU_N; i++) items[i] = menu_items_base[i];
        items[4] = m4; items[5] = m5; items[6] = m6; items[7] = "Time: skip ahead 3 hours"; items[8] = m8;
        list(scr, "Paused", items, MENU_N, G.menu_i, 240);
    }
    if(G.state == ST_PICK) pick_screen(scr);
    if(G.state == ST_QUIT) {
        static char const *const q[] = { "Save, then quit", "Quit without saving", "Keep playing" };
        list(scr, "Leave this world?", q, 3, G.quit_i, 220);
    }
    if(G.state != ST_PLAY && G.toast_ms > 0) {
        int w = text_w(G.toast, 1) + 16;
        panel(scr, (SCR_W - w) / 2, 6, w, 19);
        draw_text(scr, (SCR_W - w) / 2 + 8, 9, C_TXT, 1, G.toast);
    }
    return true;
}
