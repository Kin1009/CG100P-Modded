/* CG100+: the VARIABLE key's menu (Alpha, Function, Vector, Matrix, List).
   Split out of calc.c on 29 Nov 2026; package P2 completes it on top of the
   shared variable store (vars.c). */
#include "os.h"
#include "eval.h"
#include "math2d.h"
#include "vars.h"
#include <stdio.h>

void varmenu_run(cursor_t *cur_, void (*draw_behind)(void))
{
    static char const *const top[5] = { "Alpha", "Function", "Vector", "Matrix", "List" };
    popitem_t items[5];
    for(int i = 0; i < 5; i++) { items[i].label = top[i]; items[i].value = NULL; items[i].flags = POP_CHEVRON; }
    int c = popup_list("Variable", items, 5, 0, draw_behind);
    if(c != 0) return;
    static char labels[26][2];
    static char values[26][24];
    popitem_t v[26];
    for(int i = 0; i < 26; i++) {
        labels[i][0] = 'A' + i; labels[i][1] = 0;
        double d = ev_vars[i].d;
        if(d == (long long)d && d > -1e9 && d < 1e9) snprintf(values[i], 24, "%lld", (long long)d);
        else snprintf(values[i], 24, "%.6g", d);
        v[i].label = labels[i]; v[i].value = values[i]; v[i].flags = POP_CHEVRON;
    }
    c = popup_list("Variable", v, 26, 0, draw_behind);
    if(c >= 0) { char t[2] = { (char)('A' + c), 0 }; m2_insert_string(cur_, t); }
}

