/* V1PWR (v1pwrtest.py): CG100+'s own power-off frames (src/boot.c as
   CG100+ builds it, BOOT_NO_PLAY: the renderer alone, as boot2check.c), each
   drawn whole at its moment: the still (gint_vram after boot_still), then for
   each t given, off_frame(t) after the still. Same output as v1pwrhook.
     v1pwrref OUT t...      (t = 0: the still) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#define DWIDTH 396
#define DHEIGHT 224
uint16_t gint_vram[DWIDTH * DHEIGHT];
#define CGOS_H
#include "../src/boot.c"
#include "v110owner.h"

static uint16_t still[W * H], frame[W * H];

int main(int argc, char **argv)
{
    if(argc < 2) return 2;
    FILE *out = fopen(argv[1], "wb");
    if(!out) return 2;
    static boot_owner_t own;
    if(test_owner(&own)) boot_owner = &own;
    boot_still();
    memcpy(still, gint_vram, sizeof still);
    for(int i = 2; i < argc; i++) {
        int t = atoi(argv[i]), r[2];
        off_end();
        if(!off_begin(still)) return 3;
        memset(frame, 0x77, sizeof frame);
        off_frame(0, frame, r);
        if(t > 0) off_frame(t, frame, r);
        fwrite(&t, 4, 1, out);
        fwrite(frame, 2, W * H, out);
    }
    fclose(out);
    return 0;
}
