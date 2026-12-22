/* Colour18: 16-bit and 18-bit colour side by side (lib's optional 18-bit colour, ../lib/cg.h).
   LEFT / RIGHT: the three pages. OK: on the picture, the same frame in the other format; on Panel, a popup and a file
   between two 18-bit frames (the panel has to be back in the OS's format for both). BACK leaves. */
#include "cg.h"

#include <gint/dma.h>
#include <stdio.h>
#include <string.h>

#define PAGES 3
static int ms16x10, ms18x10;            /* a frame's time, tenths of a ms */

/* a colour as 16-bit shows it: the low bits of each part gone, then filled from its top ones */
static uint32_t as16(uint32_t c)
{
    uint32_t r = c >> 19 & 31, g = c >> 10 & 63, b = c >> 3 & 31;
    return (r << 3 | r >> 2) << 16 | (g << 2 | g >> 4) << 8 | (b << 3 | b >> 2);
}

static void measure(void)
{
    int const n = 25;
    dma_transfer_wait(0);
    uint32_t t = cg_ms();
    for(int i = 0; i < n; i++) dupdate();
    dma_transfer_wait(0);
    ms16x10 = (int)(cg_ms() - t) * 10 / n;
    t = cg_ms();
    for(int i = 0; i < n; i++) cg_colour18_update();
    ms18x10 = (int)(cg_ms() - t) * 10 / n;
}

/* Page 1: red, green, blue and grey from black up, slowly enough to count the steps */
static void page_bars(void)
{
    static uint8_t const part[4][3] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 }, { 1, 1, 1 } };
    ui_frame("16-bit and 18-bit colour");
    for(int i = 0; i < 4; i++) {
        int y = 32 + 38 * i;
        text(8, y + 1, CG_FG, &font_s, "16-bit");
        text(8, y + 18, CG_FG, &font_s, "18-bit");
    }
    text(8, 186, CG_FG, &font_s, "One frame: 16-bit %d.%d ms, 18-bit %d.%d ms", ms16x10 / 10, ms16x10 % 10,
         ms18x10 / 10, ms18x10 % 10);
    ui_hint("LEFT, RIGHT: page     BACK: quit");
    cg_colour18_from_vram(0, 0, DWIDTH - 1, DHEIGHT - 1, -1);
    for(int i = 0; i < 4; i++)
        for(int x = 0; x < 336; x++) {
            uint32_t v = (uint32_t)x * 128 / 336;       /* the darker half: a step is 21 pixels, or 10 */
            uint32_t c = part[i][0] * v << 16 | part[i][1] * v << 8 | part[i][2] * v;
            for(int y = 0; y < 17; y++) {
                cg_colour18_pixel(52 + x, 32 + 38 * i + y, as16(c));
                cg_colour18_pixel(52 + x, 49 + 38 * i + y, c);
            }
        }
}

/* Page 2: one picture (a dusk sky), in the buffer and in gint's screen */
static void page_picture(bool full)
{
    for(int y = 0; y < DHEIGHT; y++)
        for(int x = 0; x < DWIDTH; x++) {
            int d = y * 256 / DHEIGHT, s = x * 64 / DWIDTH;
            int r = 12 + d * 150 / 256 + s / 2, g = 16 + d * 70 / 256, b = 60 + d * 40 / 256 - s / 4;
            gint_vram[DWIDTH * y + x] = (uint16_t)((r >> 3) << 11 | (g >> 2) << 5 | b >> 3);
            cg_colour18_pixel(x, y, (uint32_t)(r << 16 | g << 8 | b));
        }
    /* the caption: gint's text, copied into the buffer */
    drect(0, DHEIGHT - 20, DWIDTH - 1, DHEIGHT - 1, C_BLACK);
    text(8, DHEIGHT - 17, C_WHITE, &font_s, full ? "18-bit     OK: the same in 16-bit" : "16-bit     OK: the same in 18-bit");
    cg_colour18_from_vram(0, DHEIGHT - 20, DWIDTH - 1, DHEIGHT - 1, -1);
}

static char const *check_text = "";
static void page_panel(void)
{
    cg_colour18_info_t p = cg_colour18_info();
    ui_frame("Panel");
    int y = 36;
    text(12, y, CG_FG, &font_m, "Panel ID %d", p.panel);                                   y += 20;
    text(12, y, CG_FG, &font_m, "18-bit colour: %s", p.ok ? "yes" : "no, shown in 16-bit"); y += 20;
    text(12, y, CG_FG, &font_m, "Format read back: at first %d", p.before);               y += 20;
    text(12, y, CG_FG, &font_m, "set to 18-bit %d, set to 16-bit %d", p.set18, p.set16);  y += 20;
    text(12, y, CG_FG, &font_m, "One frame: %d.%d ms, was %d.%d ms", ms18x10 / 10, ms18x10 % 10, ms16x10 / 10,
         ms16x10 % 10);                                                                   y += 26;
    text(12, y, CG_FG, &font_m, "%s", check_text);
    ui_hint("OK: popup and file check     BACK: quit");
    cg_colour18_from_vram(0, 0, DWIDTH - 1, DHEIGHT - 1, -1);
}

static void check(void)
{
    char const *name = "C18TEST.DAT";
    char in[16] = "", out[16] = "18-bit colour";
    ui_message("Popup", "This is gint's 16-bit screen, right after an 18-bit frame. The colours are right "
               "and nothing is shifted.");
    cg_colour18_update();
    bool ok = file_write(name, out, sizeof out) == 0 && file_read(name, in, sizeof in) == sizeof in
        && !memcmp(in, out, sizeof in);
    cg_colour18_update();
    file_delete(name);
    check_text = ok ? "Popup and file: done" : "The file check failed";
}

int main(void)
{
    if(!cg_init())
        return 1;
    if(!cg_colour18_begin()) {
        ui_message("Colour18", "Not enough free memory for the 18-bit screen.");
        cg_quit();
        return 0;
    }
    measure();
    int page = 0;
    bool full = true;
    while(1) {
        if(page == 0) page_bars();
        if(page == 1) page_picture(full);
        if(page == 2) page_panel();
        if(page == 1 && !full) dupdate();
        else cg_colour18_update();
        int k = key_wait();
        if(k == K_BACK) break;
        if(k == K_RIGHT) page = (page + 1) % PAGES;
        if(k == K_LEFT) page = (page + PAGES - 1) % PAGES;
        if(k == K_OK || k == K_EXE) {
            if(page == 1) full = !full;
            if(page == 2) check();
        }
    }
    cg_colour18_end();
    cg_quit();
    return 0;
}
