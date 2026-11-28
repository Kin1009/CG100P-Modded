/* BlockWorld engine: portable C, no floating point, no OS calls.
   The platform (src/main.c on the calculator, host/host.c on a PC) supplies
   the functions declared under "Platform" and calls game_init / game_frame. */
#ifndef BW_H
#define BW_H

#include <stdint.h>
#include <stdbool.h>

//--- Screen ------------------------------------------------------------------
#define SCR_W 396
#define SCR_H 224

//--- World -------------------------------------------------------------------
/* 128 x 128 columns of 32 blocks, 1 byte each (512 KiB). X and Z wrap round
   (the world is a torus), Y does not. A column is 32 bytes, one cache line:
   index = (z << 12) | (x << 5) | y. */
#define WX_BITS 7
#define WX (1 << WX_BITS)
#define WZ WX
#define WY 32
#define WMASK (WX - 1)
#define WORLD_BYTES (WX * WZ * WY)
#define WIDX(x, y, z) ((((z) & WMASK) << 12) | (((x) & WMASK) << 5) | (y))
#define SEA_LEVEL 10

enum {
    B_AIR, B_TURF, B_SOIL, B_SLATE, B_SAND, B_TRUNK, B_FOLIAGE, B_SNOW,
    B_FROST, B_OCHRE, B_COPPER, B_CRYSTAL, B_BASALT, B_WATER, B_BRICK,
    B_BOARDS, B_MOSAIC, B_LAMP, B_NEEDLES, B_ROSE, B_COBALT, B_COUNT
};

extern uint8_t *world;
extern uint32_t world_seed;

static inline int wget(int x, int y, int z)
{
    if(y < 0) return B_BASALT;
    if(y >= WY) return B_AIR;
    return world[WIDX(x, y, z)];
}
static inline void wset(int x, int y, int z, int b)
{
    if(y >= 0 && y < WY) world[WIDX(x, y, z)] = b;
}
static inline bool solid(int b) { return b != B_AIR && b != B_WATER; }


/* Fills world[] from the seed. dst may be world or a scratch buffer. */
void world_generate(uint8_t *dst, uint32_t seed);
char const *block_name(int b);

//--- Fixed point -------------------------------------------------------------
typedef int32_t fix;             /* 16.16 */
#define FIX(x) ((fix)((x) * 65536))
#define FONE 65536
int fsin(int a);                 /* a: 0..1023 per turn, result 16.16 */
int fcos(int a);
static inline fix fmul(fix a, fix b) { return (fix)(((int64_t)a * b) >> 16); }

//--- Rendering ---------------------------------------------------------------
typedef struct {
    fix x, y, z;                 /* eye position */
    int yaw, pitch;              /* 1/65536 turn units; pitch in [-14000, 14000] */
} camera_t;

/* The target block (crosshair) for the outline, or tx < 0 for none. */
extern int rd_tx, rd_ty, rd_tz;
extern int rd_w, rd_h, rd_scale; /* low-res size and the upscale factor */
extern int rd_dist;              /* view distance in blocks */
extern uint16_t *rd_buf;         /* low-res frame (rd_w x rd_h) */

void render_init(void);
bool render_set_mode(int mode);  /* 0 = 132x75 x3, 1 = 198x112 x2, 2 = 99x56 x4 */
/* light: 0 (night) .. 256 (noon); sun: angle of the sun 0..1023. */
void render_set_sky(int light, int sun);
void render_view(camera_t const *cam);
/* Scales rd_buf up to the screen; dim = darken (menus). */
void render_blit(uint16_t *scr, bool dim);
/* The 8x8 texture of a block's side, as RGB565 at full light (HUD icons). */
uint16_t block_icon(int b, int u, int v);

/* Cast a ray from the eye along the view direction for at most reach blocks.
   Returns true on a hit; hit = block cell, prev = the cell before it. */
bool pick_block(camera_t const *cam, int reach, int hit[3], int prev[3]);

//--- Game --------------------------------------------------------------------
enum {
    BT_FWD = 1 << 0, BT_BACK = 1 << 1, BT_SLEFT = 1 << 2, BT_SRIGHT = 1 << 3,
    BT_LOOKL = 1 << 4, BT_LOOKR = 1 << 5, BT_LOOKU = 1 << 6, BT_LOOKD = 1 << 7,
    BT_JUMP = 1 << 8, BT_DOWN = 1 << 9, BT_BREAK = 1 << 10, BT_PLACE = 1 << 11,
    BT_PREV = 1 << 12, BT_NEXT = 1 << 13, BT_MENU = 1 << 14, BT_QUIT = 1 << 15,
    BT_OK = 1 << 16, BT_STATS = 1 << 17,
};

/* Returns false if there is not enough memory. */
bool game_init(void);
/* One frame: buttons held now, milliseconds since the last frame. Draws the
   whole screen into scr. Returns false when the player has quit. */
bool game_frame(uint16_t *scr, uint32_t buttons, int dt_ms);
void game_free(void);
/* Test hook for the host scripts: put the player at a place and view. */
void game_teleport(int x, int y, int z, int yaw, int pitch);

//--- Text (into the full-resolution screen) ------------------------------------
int draw_text(uint16_t *scr, int x, int y, uint16_t color, int scale, char const *s);
int text_w(char const *s, int scale);
void fill_rect(uint16_t *scr, int x, int y, int w, int h, uint16_t color);
void shade_rect(uint16_t *scr, int x, int y, int w, int h); /* darken */
#define RGB565(r, g, b) ((uint16_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3)))

//--- Platform ------------------------------------------------------------------
/* Save files: whole file at once. Return the size read / 0, or < 0 on error. */
int plat_save(char const *name, void const *data, int size);
int plat_load(char const *name, void *buf, int max);
int plat_file_exists(char const *name);
void *plat_alloc(int size);
void plat_free(void *p);
/* Free heap for the stats line (0 if unknown). */
uint32_t plat_ram_free(void);
/* Time spent in the last frame's render / blit, for the stats line. */
extern int stat_render_ms, stat_frame_ms;
uint32_t plat_ms(void);

#endif
