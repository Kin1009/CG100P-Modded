/* CG100+: the Settings menu and the saved settings (CG100P.CFG).
   Split out of calc.c on 29 Nov 2026; package P3 turns this into the shared
   Settings popup builder for every app. */
#include "os.h"
#include "eval.h"
#include "settings.h"
#include <string.h>

bool set_reasons, set_bigint, set_format_menu, set_exactlog;
int set_display;             /* 0 Norm1 */

#define complex_mode ev_complex
#define format_menu set_format_menu

/* Settings survive restarts: saved to CG100P.CFG when the Settings menu
   closes, read once when Calculate first opens */
typedef struct { uint32_t magic; uint8_t angle, bigint, format_menu, complex, full, reasons, backlight, exactlog; } cfg_t;   /* exactlog: the old padding byte, so old files still load */
#define CFG_MAGIC 0x43473132u      /* "CG12" (no master switch: one setting each) */

void calc_save_settings(void)
{
    cfg_t c = { CFG_MAGIC, (uint8_t)ev_angle, set_bigint, format_menu, (uint8_t)complex_mode, os_full_screen, set_reasons, (uint8_t)os_backlight, set_exactlog };
    /* the OS call drops a USB link that is open; open it again after */
    bool usb = cg_remote_connected();
    if(usb) cg_remote_stop();
    file_write("CG100P.CFG", &c, sizeof c);
    if(usb) cg_remote_start();
}

void calc_load_settings(void)
{
    cfg_t c;
    if(file_read("CG100P.CFG", &c, sizeof c) != (int)sizeof c || c.magic != CFG_MAGIC) return;
    ev_angle = c.angle <= ANGLE_GRA ? c.angle : ANGLE_RAD;
    set_bigint = c.bigint == 1;
    set_reasons = c.reasons == 1;
    format_menu = c.format_menu;
    complex_mode = c.complex <= 2 ? c.complex : 0;
    os_full_screen = c.full == 1;
    os_backlight = c.backlight <= 34 ? c.backlight : 0;
    set_exactlog = c.exactlog == 1;
}

static void settings_menu_(void (*draw_behind)(void));
void settings_menu(void (*draw_behind)(void))
{
    settings_menu_(draw_behind);
    calc_save_settings();
}

static void settings_menu_(void (*draw_behind)(void))
{
    static char const *const angles[3] = { "Degree", "Radian", "Gradian" };
    static char const *const angle_val[3] = { "Degree", "Radian", "Gradian" };
    static int const angle_code[3] = { ANGLE_DEG, ANGLE_RAD, ANGLE_GRA };
    static char const *const cplx[3] = { "Real", "a+b\x7f\x50", "r\x7f\x54\xe6\x47" };
    int sel = 0;
    while(1) {
        int ai = ev_angle == ANGLE_DEG ? 0 : ev_angle == ANGLE_GRA ? 2 : 1;
        popitem_t items[12] = {
            { "Angle", angle_val[ai], POP_CHEVRON },
            { "Complex Mode", cplx[complex_mode], POP_CHEVRON },
            { "Display", "Norm1", POP_CHEVRON },
            { "Fraction Result", "\x01", POP_CHEVRON },
            { "Simplify", "Auto", POP_CHEVRON },
            { "\x86\xe6\x4f Result", NULL, POP_TOGGLE_ON },
            { "\xa9" "10\xe5\xb5 Key", "", POP_CHEVRON },
            { "Show Option Numbers", NULL, POP_TOGGLE_ON },
            { "FORMAT Key", format_menu ? "Menu" : "Toggle", POP_CHEVRON },
            /* CG100+: two settings Casio does not have */
            { "Unlimited Integers", NULL, set_bigint ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
            { "Error Reasons", NULL, set_reasons ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
            { "Exact ln and e", NULL, set_exactlog ? POP_TOGGLE_ON : POP_TOGGLE_OFF },
        };
        sel = popup_list("Settings", items, 12, sel, draw_behind);
        if(sel < 0) return;
        if(sel == 0) {
            popitem_t o[3];
            for(int i = 0; i < 3; i++) {
                o[i].label = angles[i]; o[i].value = NULL;
                o[i].flags = POP_CHECK_ANY | (i == ai ? POP_CHECK : 0);
            }
            int c = popup_list("Settings > Angle", o, 3, ai, draw_behind);
            if(c >= 0) ev_angle = angle_code[c];
        }
        if(sel == 1) {
            popitem_t o[3];
            for(int i = 0; i < 3; i++) {
                o[i].label = cplx[i]; o[i].value = NULL;
                o[i].flags = POP_CHECK_ANY | (i == complex_mode ? POP_CHECK : 0);
            }
            int c = popup_list("Settings > Complex Mode", o, 3, complex_mode, draw_behind);
            if(c >= 0) complex_mode = c;
        }
        if(sel == 9) { set_bigint = !set_bigint; continue; }
        if(sel == 10) { set_reasons = !set_reasons; continue; }
        if(sel == 11) { set_exactlog = !set_exactlog; continue; }
        if(sel == 8) {
            popitem_t o[2] = { { "Toggle", NULL, POP_CHECK_ANY | (format_menu ? 0 : POP_CHECK) },
                               { "Menu", NULL, POP_CHECK_ANY | (format_menu ? POP_CHECK : 0) } };
            int c = popup_list("Settings > FORMAT Key", o, 2, format_menu, draw_behind);
            if(c >= 0) format_menu = (c == 1);
        }
        if(sel == 2) {
            popitem_t o[3] = { { "Fix", NULL, POP_CHEVRON | POP_CHECK_ANY },
                               { "Sci", NULL, POP_CHEVRON | POP_CHECK_ANY },
                               { "Norm", NULL, POP_CHEVRON | POP_CHECK_ANY | POP_CHECK } };
            popup_list("Settings > Display", o, 3, 2, draw_behind);
        }
    }
}

