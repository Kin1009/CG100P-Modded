/* CG100+: settings shared by the apps, saved in CG100P.CFG. */
#pragma once
#include <stdbool.h>

extern bool set_reasons;        /* Error Reasons (CG100+) */
extern bool set_bigint;         /* Unlimited Integers (CG100+) */
extern bool set_exactlog;       /* Exact ln and e (CG100+) */
extern bool set_format_menu;    /* FORMAT Key: Toggle (false) or Menu */
extern int set_display;         /* Display: 0 Norm1 */

void calc_save_settings(void);
void calc_load_settings(void);
/* The SETTINGS key's menu; draw_behind redraws the screen under the popup */
void settings_menu(void (*draw_behind)(void));
