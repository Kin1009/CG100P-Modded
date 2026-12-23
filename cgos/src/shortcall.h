/* Shorter calls, for x_solve.c, x_alg.c and x_mech.c (LATE: their code is stored as it is). Include it after every other
   header. The calls are written as always: one with a constant where nearly every call has the same few (a buffer's size,
   a small whole number, false) goes to a twin that takes fewer arguments, 2 to 8 bytes less a call. A call that does not fit
   goes to the function itself. Not worth it in a smaller file: each name costs 4 bytes in every function that calls it. */
#ifndef SHORTCALL_H
#define SHORTCALL_H
#include <stdio.h>
#include "x_solve_in.h"

#define SC_SN(n) int sn##n(char *d, char const *f, ...) __attribute__((format(printf, 2, 3)))
SC_SN(24); SC_SN(40); SC_SN(64); SC_SN(80); SC_SN(96); SC_SN(120); SC_SN(160); SC_SN(200);
cx c_i(int n);
bool c_isi(cx a, int n);
double cas_val(cx a);
void xsi_num_k(double v, char *out, int k);             /* k: the size/8, then the figures in 4 bits */
void xsi_line0(char const *t);

#pragma GCC diagnostic ignored "-Waddress"              /* (cas_eval(a, sv): sv is an array) */
#define SC_IS(n, k) (__builtin_constant_p(n) && (n) == (k))
#define SC_SMALL(n) (__builtin_constant_p(n) && (n) >= -128 && (n) <= 127)
#define snprintf(d, n, ...) \
    (SC_IS(n, 200) ? sn200(d, __VA_ARGS__) : SC_IS(n, 80) ? sn80(d, __VA_ARGS__) : SC_IS(n, 120) ? sn120(d, __VA_ARGS__) \
     : SC_IS(n, 160) ? sn160(d, __VA_ARGS__) : SC_IS(n, 40) ? sn40(d, __VA_ARGS__) : SC_IS(n, 24) ? sn24(d, __VA_ARGS__) \
     : SC_IS(n, 64) ? sn64(d, __VA_ARGS__) : SC_IS(n, 96) ? sn96(d, __VA_ARGS__) : (snprintf)(d, n, __VA_ARGS__))
#define c_int(n) (SC_SMALL(n) ? c_i((int)(n)) : (c_int)(n))
#define c_is(a, n) (SC_SMALL(n) ? c_isi(a, (int)(n)) : (c_is)(a, n))
#define cas_eval(a, v) (__builtin_constant_p(!(v)) && !(v) ? cas_val(a) : (cas_eval)(a, v))
#undef num
#undef line
#define num(v, s, o, n) \
    (__builtin_constant_p(n) && __builtin_constant_p(s) && (n) % 8 == 0 && (n) <= 56 && (s) >= 0 && (s) < 16 ? xsi_num_k(v, o, (n) * 2 + (s)) \
     : xsi_num(v, s, o, n))
#define line(t, b) (SC_IS(b, 0) ? xsi_line0(t) : xsi_line(t, b))
#endif
