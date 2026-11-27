/* CGOS: Casio's fonts, read from the OS image in flash (OS 02.20).

   Proportional fonts: a glyph block and an index of 256 entries
   (offset16, width16), big-endian; (0, 0) = no glyph. A glyph is `rows`
   rows of 1 byte (width <= 8) or 2 bytes (wider), leftmost pixel in the
   MSB. The width is also the advance.

   OSF_MATH: fixed cells of 24 rows x 3 bytes from ' ', advance 18 px.

   Offsets found in the OS image and checked pixel for pixel against the
   emulator: see ~/dev/cg100/CG100-KNOWLEDGE.md (laptop). */
#include "osfont.h"
#include <gint/display.h>

typedef struct { uint32_t data, index; uint8_t rows; } propfont_t;

static propfont_t const fonts[] = {
    [OSF_MENU]   = { 0x804b4e1c, 0x804b6040, 18 },
    [OSF_BOLD]   = { 0x804baac8, 0x804bb2f0, 18 },
    [OSF_SMALL]  = { 0x804bb718, 0x804bbbb2, 11 },
    [OSF_SERIF]  = { 0x804bccc6, 0x804bd2c0, 11 },
    [OSF_NARROW] = { 0x804bd75c, 0x804bde7c, 16 },
};

#define MATH_BASE  0x8049ba86u
#define MATH_ADV   18

static inline uint8_t rd8(uint32_t a) { return *(uint8_t const *)a; }

static void plot(int x, int y, uint16_t color)
{
    if((unsigned)x < DWIDTH && (unsigned)y < DHEIGHT)
        gint_vram[DWIDTH * y + x] = color;
}

static int prop_char(int x, int y, propfont_t const *f, unsigned c, uint16_t color, int draw)
{
    uint32_t e = f->index + 4 * (c & 0xff);
    int off = (rd8(e) << 8) | rd8(e + 1);
    int w = (rd8(e + 2) << 8) | rd8(e + 3);
    if(!w)
        return 0;
    if(draw) {
        int bpr = (w <= 8) ? 1 : 2;
        uint32_t g = f->data + off;
        for(int r = 0; r < f->rows; r++) {
            unsigned bits = rd8(g + bpr * r);
            if(bpr == 2)
                bits = (bits << 8) | rd8(g + 2 * r + 1);
            int top = 8 * bpr - 1;
            for(int i = 0; i < w; i++)
                if((bits >> (top - i)) & 1)
                    plot(x + i, y + r, color);
        }
    }
    return w;
}

static void math_char(int x, int y, unsigned c, uint16_t color)
{
    if(c < 32 || c > 126)
        return;
    uint32_t g = MATH_BASE + 72 * (c - 32);
    for(int r = 0; r < 24; r++) {
        uint32_t bits = (rd8(g + 3 * r) << 16) | (rd8(g + 3 * r + 1) << 8) | rd8(g + 3 * r + 2);
        if(!bits)
            continue;
        for(int i = 0; i < 24; i++)
            if((bits >> (23 - i)) & 1)
                plot(x + i, y + r, color);
    }
}

static int run(int x, int y, osfont_t font, uint16_t color, char const *s, int draw)
{
    if(font == OSF_MATH) {
        for(; *s; s++, x += MATH_ADV)
            if(draw)
                math_char(x, y, (unsigned char)*s, color);
        return x;
    }
    propfont_t const *f = &fonts[font];
    for(; *s; s++)
        x += prop_char(x, y, f, (unsigned char)*s, color, draw);
    return x;
}

int os_text(int x, int y, osfont_t font, uint16_t color, char const *str)
{
    return run(x, y, font, color, str, 1);
}

int os_text_width(osfont_t font, char const *str)
{
    return run(0, 0, font, 0, str, 0);
}

int os_text_height(osfont_t font)
{
    return (font == OSF_MATH) ? 24 : fonts[font].rows;
}
