/* The twins of shortcall.h (not a LATE file) */
#include <stdarg.h>
#include "shortcall.h"
#undef c_int
#undef c_is
#undef cas_eval

#define SN(n) int sn##n(char *d, char const *f, ...) { va_list a; va_start(a, f); int r = vsnprintf(d, n, f, a); va_end(a); return r; }
SN(24) SN(40) SN(64) SN(80) SN(96) SN(120) SN(160) SN(200)
cx c_i(int n) { return c_int(n); }
bool c_isi(cx a, int n) { return c_is(a, n); }
double cas_val(cx a) { return cas_eval(a, NULL); }
void xsi_num_k(double v, char *out, int k) { xsi_num(v, k & 15, out, k >> 4 << 3); }
void xsi_line0(char const *t) { xsi_line(t, false); }
