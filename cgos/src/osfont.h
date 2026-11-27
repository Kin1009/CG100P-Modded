/* CGOS: text in Casio's own fonts, read straight from the OS in flash
   (OS 02.20 only; cg_init() refuses other versions for this add-in). */
#ifndef OSFONT_H
#define OSFONT_H

#include <stdint.h>

typedef enum {
    OSF_MENU,     /* menus, lists, tabs: proportional, 18 rows */
    OSF_BOLD,     /* bold, 18 rows */
    OSF_SMALL,    /* small, 11 rows */
    OSF_SERIF,    /* small serif bold, 11 rows */
    OSF_NARROW,   /* condensed, 16 rows */
    OSF_MATH,     /* Calculate's input and results: fixed 18 px advance, 24 rows */
} osfont_t;

/* Draw str (ASCII) with its top-left corner at (x, y). Returns the x after it. */
int os_text(int x, int y, osfont_t font, uint16_t color, char const *str);
int os_text_width(osfont_t font, char const *str);
int os_text_height(osfont_t font);

#endif
