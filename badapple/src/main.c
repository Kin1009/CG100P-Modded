/* Bad Apple!!: plays BADAPPLE.BIN (made by ../tools/encode.py), 148 x 111
   one-bit video shown at 2x, in step with real time. No sound.

   EXE / OK: pause (at the end: play again)    LEFT / RIGHT: 5 s back, on
   BACK / HOME: quit */
#include "cg.h"
#include "codec.h"
#include "stream.h"

#include <gint/rtc.h>
#include <stdlib.h>

#define FILE_NAME "BADAPPLE.BIN"
#define VIDEO_X ((DWIDTH - 2 * BA_W) / 2)     /* 50 */
#define VIDEO_Y ((DHEIGHT - 2 * BA_H) / 2)    /* 1 */
/* At most this many frames are decoded before one is shown again */
#define CATCH_UP 8

_Static_assert(((VIDEO_Y * DWIDTH + VIDEO_X) % 2) == 0 && DWIDTH % 2 == 0,
    "the video is drawn two pixels (32 bits) at a time");

typedef uint32_t __attribute__((may_alias)) pixel_pair_t;

static ba_decoder_t *g_dec;
static ba_stream_t g_stream;
static uint8_t *g_head;
static ba_info_t g_info;
static uint32_t g_next;                       /* next frame to decode */

//--- Clock --------------------------------------------------------------------

/* cg_ms() stands still while the OS reads the file; the real-time clock does
   not. What each read took on the RTC and cg_ms() missed is added back, so
   the video stays in step with real time. In 1/128 ms. */
static int32_t g_lost;
static int g_reads, g_slowest_ms;

static uint32_t now_ms(void)
{
    return cg_ms() + g_lost / 128;
}

static int read_file(uint32_t offset, void *buf, int size)
{
    uint32_t r0 = rtc_ticks(), c0 = cg_ms();
    int rc = file_read_part(FILE_NAME, offset, buf, size);
    int32_t ticks = (int32_t)(rtc_ticks() - r0);      /* 128 Hz */
    int32_t counted = (int32_t)(cg_ms() - c0);
    /* (negative or huge: the RTC wrapped at midnight) */
    if(ticks >= 0 && ticks < 128 * 30) {
        g_lost += ticks * 1000 - counted * 128;
        if(ticks * 1000 / 128 > g_slowest_ms)
            g_slowest_ms = ticks * 1000 / 128;
    }
    g_reads++;
    return rc;
}

/* The time at which frame 0 was (or would have been) due */
static uint32_t g_start;

static void set_position(uint32_t frame)
{
    g_start = now_ms() - (frame * 1000 + g_info.fps - 1) / g_info.fps;
}

/* The frame that is due now */
static uint32_t due_frame(void)
{
    int32_t ms = (int32_t)(now_ms() - g_start);
    return (ms <= 0) ? 0 : (uint32_t)ms * g_info.fps / 1000;
}

//--- Video --------------------------------------------------------------------

static void decode_next(void)
{
    if(g_next % g_info.gop == 0) {
        int group = g_next / g_info.gop;
        ba_stream_seek(&g_stream, ba_group_offset(g_head, group));
        ba_start_group(g_dec, g_head, &g_stream.src);
    }
    ba_decode_frame(g_dec);
    g_next++;
}

/* Jumps to the first frame of a group and decodes it. */
static void jump(int group)
{
    g_next = (uint32_t)group * g_info.gop;
    decode_next();
}

/* The newest frame, doubled, into VRAM. VRAM is not cached: each source
   pixel is two 32-bit writes (two screen pixels in two rows). */
static void draw_video(void)
{
    pixel_pair_t *line = (pixel_pair_t *)(gint_vram + VIDEO_Y * DWIDTH + VIDEO_X);
    for(int y = 0; y < BA_H; y++) {
        uint8_t const *row = ba_row(g_dec, y);
        pixel_pair_t *below = line + DWIDTH / 2;
        for(int x = 0; x < BA_W; x++) {
            uint32_t colour = -(uint32_t)row[x];     /* black or all ones */
            line[x] = colour;
            below[x] = colour;
        }
        line += DWIDTH;
    }
}

/* The panel shown while paused and at the end. It lies inside the video, so
   the next frame draws over all of it. */
static void draw_panel(bool ended, int shown, int skipped)
{
    int at = (g_next - 1) / g_info.fps, all = g_info.frames / g_info.fps;
    drect(VIDEO_X + 4, 170, DWIDTH - VIDEO_X - 5, 218, C_BLACK);
    drect_border(VIDEO_X + 4, 170, DWIDTH - VIDEO_X - 5, 218, C_NONE, 1, CG_ACCENT);
    text_center(DWIDTH / 2, 173, C_WHITE, &font_s, "%s   %d:%02d / %d:%02d",
        ended ? "The end" : "Paused", at / 60, at % 60, all / 60, all % 60);
    text_center(DWIDTH / 2, 188, C_WHITE, &font_s, "EXE: %s    ← →: 5 s    BACK: quit",
        ended ? "again" : "play");
    text_center(DWIDTH / 2, 203, C_WHITE, &font_s,
        "shown %d  skipped %d  reads %d (%d ms)  waits %d",
        shown, skipped, g_reads, g_slowest_ms, g_stream.stalls);
}

//--- Screens ------------------------------------------------------------------

static bool quit_pressed(void)
{
    return key_pressed(K_BACK) || key_pressed(K_HOME);
}

/* A message that stays until a key. */
static void message(char const *line1, char const *line2)
{
    ui_frame("Bad Apple!!");
    text_center(DWIDTH / 2, 80, CG_FG, &font_m, "%s", line1);
    text_center(DWIDTH / 2, 104, CG_FG, &font_m, "%s", line2);
    ui_hint("BACK: quit");
    dupdate();
    do {
        keys_update();
        cg_sleep_ms(20);
    }
    while(!quit_pressed() && !key_pressed(K_OK) && !key_pressed(K_EXE));
}

//--- Player -------------------------------------------------------------------

static void play(void)
{
    bool paused = false, ended = false, redraw = false;
    int shown = 0, skipped = 0;

    dclear(C_BLACK);
    g_next = 0;
    decode_next();
    draw_video();
    dupdate();
    shown++;
    ba_stream_prefetch(&g_stream);
    set_position(0);

    while(!g_stream.src.failed) {
        keys_update();
        if(quit_pressed())
            return;

        if(key_pressed(K_EXE) || key_pressed(K_OK)) {
            if(ended) {
                ended = paused = false;
                shown = 1;
                skipped = 0;
                jump(0);
                set_position(0);
            }
            else {
                paused = !paused;
                if(!paused)
                    set_position(g_next - 1);
            }
            redraw = true;
        }

        int step = key_repeat(K_RIGHT) - key_repeat(K_LEFT);
        if(step) {
            int group = (int)((g_next - 1) / g_info.gop) + step;
            if(group < 0)
                group = 0;
            if(group >= g_info.groups)
                group = g_info.groups - 1;
            jump(group);
            set_position(g_next - 1);
            ended = false;
            redraw = true;
        }
        if(g_stream.src.failed)
            break;

        if(paused || ended) {
            if(redraw) {
                draw_video();
                draw_panel(ended, shown, skipped);
                dupdate();
                redraw = false;
            }
            cg_sleep_ms(20);
            continue;
        }

        uint32_t due = due_frame();
        if(due >= g_info.frames && g_next >= g_info.frames) {
            ended = redraw = true;
            continue;
        }
        if(due >= g_info.frames)
            due = g_info.frames - 1;

        if(due >= g_next) {
            /* Very far behind: start again at the group that is due */
            if(due - g_next >= 2u * g_info.gop) {
                uint32_t to = due / g_info.gop * g_info.gop;
                skipped += to - g_next;
                g_next = to;
            }
            int done = 0;
            while(g_next <= due && done < CATCH_UP) {
                decode_next();
                done++;
            }
            if(g_stream.src.failed)
                break;
            skipped += done - 1;
            shown++;
            draw_video();
            dupdate();
            redraw = false;
            /* The quiet moment for the next file read */
            ba_stream_prefetch(&g_stream);
        }
        else if(redraw) {
            draw_video();
            dupdate();
            redraw = false;
        }
        else cg_sleep_ms(2);
    }
    message("Reading " FILE_NAME " failed.", "Copy it to the calculator again.");
}

/* Opens the file and checks it. Returns false after saying what is wrong. */
static bool load(void)
{
    int size = file_size(FILE_NAME);
    if(size < 0) {
        message(FILE_NAME " not found", "- copy it next to the add-in");
        return false;
    }

    g_head = malloc(BA_MAX_HEAD);
    g_dec = malloc(sizeof *g_dec);
    uint8_t *buf0 = malloc(BA_CHUNK), *buf1 = malloc(BA_CHUNK);
    if(!g_head || !g_dec || !buf0 || !buf1) {
        message("Not enough memory.", "");
        free(buf0);
        free(buf1);
        return false;
    }

    int head = file_read_part(FILE_NAME, 0, g_head, BA_MAX_HEAD);
    if(head <= 0 || !ba_parse_header(g_head, head, &g_info)
        || g_info.file_size > (uint32_t)size) {
        message(FILE_NAME " is damaged", "or from another version.");
        free(buf0);
        free(buf1);
        return false;
    }
    ba_stream_init(&g_stream, read_file, g_info.file_size, buf0, buf1);
    return true;
}

int main(void)
{
    /* The OS drops an open USB link on file calls, and this reads the file
       all the way through: no remote link here. */
    cg_remote = false;
    if(!cg_init())
        return 1;

    if(load()) {
        play();
        free(g_stream.buf[0]);
        free(g_stream.buf[1]);
    }
    free(g_dec);
    free(g_head);

    cg_quit();
    return 0;
}
