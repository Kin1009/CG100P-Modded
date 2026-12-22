/* V110PYTHON: scripts run by the interpreter alone (v101pythontest.py, "language"): pyharness DIR LINE...
   the .py files are DIR's; each LINE is one Shell line; an error's text is marked with !. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include "mpy.h"
static char const *dir;
static bool bol = true;
void mpy_app_out(char const *s, unsigned n, bool e) { for(unsigned i = 0; i < n; i++) { if(bol && e) putchar('!'); putchar(s[i]); bol = s[i] == '\n'; } }
int mpy_app_input(char *o, int max) { if(!fgets(o, max, stdin)) return -1; int n = strcspn(o, "\n"); o[n] = 0; return n; }
bool mpy_app_ac(void) { static int n; return getenv("PY_AC") && ++n > atoi(getenv("PY_AC")); }
char *mpy_app_file(char const *name, int *n)
{
    char p[512]; snprintf(p, sizeof p, "%s/%s", dir, name);
    FILE *f = fopen(p, "rb"); if(!f) return NULL;
    char *b = malloc(1 << 20); *n = fread(b, 1, 1 << 20, f); fclose(f); return b;
}
bool mpy_app_dir(char const *n) { return !strcmp(n, "matplotlib"); }
void mpy_draw_pixel(int x, int y, uint16_t c) {}
int mpy_draw_get(int x, int y) { return -1; }
void mpy_draw_text(int x, int y, char const *s, uint16_t c, int z) {}
void mpy_draw_show(void) {}
void mpy_draw_clear(void) {}
int mpy_draw_key(void) { return 0; }
int main(int c, char **v)
{
    dir = v[1];
    if(getenv("RZ")) fesetround(FE_TOWARDZERO);
    if(!mpy_start()) return 2;
    for(int i = 2; i < c; i++) mpy_line(v[i]);
    mpy_stop();
    return 0;
}
