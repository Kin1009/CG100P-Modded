/* BlockWorld: the calculator platform for the engine (bw.h) on the shared
   base (../lib/cg.h). Keys -> engine buttons, gint VRAM, save files. */

#include "cg.h"
#include "bw.h"
#include <stdlib.h>
#include <gint/clock.h>
#include <gint/cpu.h>

int plat_save(char const *name, void const *data, int size)
{
    return save_write(name, data, size);
}

int plat_load(char const *name, void *buf, int max)
{
    /* Read only as much as the file holds: save_read() allocates max bytes */
    int fs = file_size(name);
    if(fs < 0)
        return fs;
    int m = fs - 12;               /* minus the base's save header */
    if(m < 0) return -110;
    if(m > max) m = max;
    return save_read(name, buf, m);
}

int plat_file_exists(char const *name) { return file_size(name) > 0; }
void *plat_alloc(int size) { return malloc(size); }
void plat_free(void *p) { free(p); }
uint32_t plat_ram_free(void) { return (uint32_t)cg_ram_free(); }
uint32_t plat_ms(void) { return cg_ms(); }

static const struct { uint8_t key; uint32_t bt; } keymap[] = {
    { K_UP, BT_LOOKU }, { K_DOWN, BT_LOOKD }, { K_LEFT, BT_LOOKL }, { K_RIGHT, BT_LOOKR },
    { K_8, BT_FWD }, { K_5, BT_BACK }, { K_4, BT_SLEFT }, { K_6, BT_SRIGHT },
    { K_EXE, BT_JUMP }, { K_0, BT_JUMP }, { K_2, BT_DOWN },
    { K_7, BT_BREAK }, { K_9, BT_PLACE },
    { K_1, BT_PREV }, { K_MINUS, BT_PREV }, { K_3, BT_NEXT }, { K_PLUS, BT_NEXT },
    { K_OK, BT_OK }, { K_TOOLS, BT_MENU }, { K_SETTINGS, BT_MENU },
    { K_BACK, BT_QUIT }, { K_XTT, BT_STATS },
};

int main(void)
{
    if(!cg_init())
        return 1;

    /* The CPU at 236 MHz (gint's F4, as CGDoom plays); gint puts the OS
       clock back when the add-in returns. */
    clock_set_speed(CLOCK_SPEED_F4);

    if(!game_init()) {
        ui_message("BlockWorld", "Not enough memory for the world (needs about 1.5 MB).");
        cg_quit();
        return 0;
    }

    uint32_t last = cg_ms();
    while(1) {
        keys_update();
        uint32_t bt = 0;
        for(unsigned i = 0; i < sizeof keymap / sizeof *keymap; i++)
            if(key_down(keymap[i].key)) bt |= keymap[i].bt;

        uint32_t now = cg_ms();
        int dt = (int)(now - last);
        last = now;
        stat_frame_ms = dt;
        if(!game_frame(gint_vram, bt, dt))
            break;
        dupdate();
    }

    game_free();
    cg_quit();
    return 0;
}
