/* V200SMOOTH: the line drawer (lines.h). Whole numbers once a point is in 256ths of a pixel.

   Each straight piece looks only at the pixels beside it. A pixel's cover is that of an endless band as wide as the line, exact
   to 1 in 40: two edges out of ln_area (tools/mklines.py). Past an end it is a round cap's. Where two pieces go nearly the
   same way the first runs a quarter of a pixel on and needs no cap, so a curve in 380 pieces costs about as much as one line.
   The covers lie in one byte a pixel on the heap, each row wiped only as far as it is used. */
#include "os.h"
#include "gt.h"
#include "theme.h"
#include "settings.h"
#include "lines.h"
#include "lines_tab.h"

typedef struct { int x0, y0, x1, y1, len; int ux, uy; bool cap; } piece_t;      /* 256ths; ux, uy: the way it goes, 1 = 16384 */
static struct {
    uint8_t *cov;                       /* a byte a pixel; behind it each row's first and last used */
    int16_t *l, *r;
    uint16_t *to;
    int x0, y0, w, h;                   /* the box */
    int half;                           /* half the width, 256ths */
    int on, gap, dot, phase;            /* Broken, Dot: lengths along the line */
    uint16_t c;
    bool raw, have, pend;
    double x, y;                        /* where the pen is */
    int ix, iy;
    piece_t p;
} L;

bool ln_smooth(void) { return os_extras && !set_v[SI_LINES]; }

/* a light colour on a light page (a dark one on a dark) is hard to see when thin: a little wider */
static int extra(uint16_t c)
{
    int k = theme_contrast(theme_cur ? theme_map(c, 0) : c, theme_cur ? theme_map(OS_WHITE, 0) : OS_WHITE);
    return k < 20 ? 128 : k < 35 ? 64 : 0;
}

static bool begin(uint16_t *to, int x0, int y0, int x1, int y1, uint16_t c, int width)
{
    int w = x1 - x0 + 1, h = y1 - y0 + 1;
    if(w <= 0 || h <= 0) return false;
    int area = (w * h + 3) & ~3;
    memset(&L, 0, sizeof L);
    if(!(L.cov = malloc(area + 4 * h))) return false;
    L.l = (int16_t *)(L.cov + area); L.r = L.l + h;
    for(int y = 0; y < h; y++) { L.l[y] = 32767; L.r[y] = -1; }
    L.to = to; L.x0 = x0; L.y0 = y0; L.w = w; L.h = h; L.c = c;
    L.half = width / 2;
    return true;
}
bool ln_begin_raw(uint16_t *to, int x0, int y0, int x1, int y1, uint16_t c, int width)
{
    if(!begin(to, x0, y0, x1, y1, c, width)) return false;
    L.raw = true;
    return true;
}
bool ln_begin(int x0, int y0, int x1, int y1, uint16_t c, int style)
{
    if(!ln_smooth()) return false;
    int width = (style == GT_THIN ? 282 : style == GT_THICK || style >= LN_WIDE ? 832 : 448) + extra(c);    if(!begin(gint_vram, x0, y0, x1, y1, c, width)) return false;
    if(style == GT_BROKEN) { L.on = 7 * 256; L.gap = 5 * 256; }
    if(style == GT_DOT) { L.gap = 7 * 256; L.dot = 400 + extra(c) / 2; }
    return true;
}

static int root(unsigned v)
{
    unsigned r = 0, b = 1u << 30;
    while(b > v) b >>= 2;
    for(; b; b >>= 2) { if(v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1; }
    return (int)r;
}
/* how much of a pixel is on the near side of an edge s away, 0 to 255 */
static inline int near_side(uint8_t const *t, int s)
{
    if(s >= 0) { s = (s + 4) >> 3; return s > 23 ? 255 : t[s]; }
    s = (4 - s) >> 3;
    return s > 23 ? 0 : 255 - t[s];
}
static inline int band(uint8_t const *t, int half, int d) { return near_side(t, half - d) + near_side(t, half + d) - 255; }
static inline void put(int x, int y, int v)
{
    if(v <= 0) return;
    uint8_t *row = L.cov + y * L.w;
    int l = L.l[y], r = L.r[y];
    if(r < 0) { L.l[y] = L.r[y] = x; row[x] = v; return; }
    if(x < l) { while(--l > x) row[l] = 0; L.l[y] = x; row[x] = v; return; }
    if(x > r) { while(++r < x) row[r] = 0; L.r[y] = x; row[x] = v; return; }
    if(v > row[x]) row[x] = v;
}

#define ON 64                           /* how far a piece runs past an end without a cap */
__attribute__((optimize("O2")))
static void draw(piece_t const *p, bool cap)
{
    int half = L.half, R = half + 192, dx = p->x1 - p->x0, dy = p->y1 - p->y0;
    bool flat = abs(dx) >= abs(dy);
    /* m: along the axis it follows more, o: the other */
    int m0 = flat ? p->x0 : p->y0, m1 = flat ? p->x1 : p->y1, o0 = flat ? p->y0 : p->x0, dm = flat ? dx : dy, dO = flat ? dy : dx;
    int um = flat ? p->ux : p->uy, uo = flat ? p->uy : p->ux;
    int slope = dO * 16384 / dm, h = R * 16384 / abs(um), lo = m0 < m1 ? m0 : m1, hi = m0 < m1 ? m1 : m0;
    uint8_t const *t = ln_area[(abs(uo) * 22) >> 14 > 15 ? 15 : (abs(uo) * 22) >> 14];
    int ma = (lo - R + 255) >> 8, mb = (hi + R) >> 8, mn = flat ? L.w : L.h, on = flat ? L.h : L.w;
    if(ma < 0) ma = 0;
    if(mb > mn - 1) mb = mn - 1;
    for(int m = ma; m <= mb; m++) {
        int q = m * 256, at = q < lo ? lo : q > hi ? hi : q, oc = o0 + (((at - m0) * slope) >> 14);
        int a = (oc - h + 255) >> 8, b = (oc + h) >> 8;
        if(a < 0) a = 0;
        if(b > on - 1) b = on - 1;
        int rm = q - m0, ro = a * 256 - o0, along = rm * um + ro * uo, off = rm * uo - ro * um;
        for(int o = a; o <= b; o++, ro += 256, along += 256 * uo, off -= 256 * um) {
            int s = along >> 14, d = off >> 14, v;
            if(d < 0) d = -d;
            if(s < 0 && p->cap) v = band(ln_area[0], half, root(rm * rm + ro * ro));
            else if(s > p->len && cap) { int em = rm - dm, eo = ro - dO; v = band(ln_area[0], half, root(em * em + eo * eo)); }
            else if(s < -ON || s > p->len + ON) continue;
            else v = band(t, half, d);
            if(flat) put(m, o, v); else put(o, m, v);
        }
    }
}
static void flush(void) { if(L.pend) draw(&L.p, true); L.pend = false; }
/* the pen's next place, 256ths, inside the box or near it */
static void go(int x, int y)
{
    piece_t n = { L.ix, L.iy, x, y };
    int dx = x - n.x0, dy = y - n.y0;
    if(abs(dx) + abs(dy) < 24) return;          /* (nothing to see yet: with the next) */
    n.len = abs(dx) < 23000 && abs(dy) < 23000 ? root(dx * dx + dy * dy) : root((dx >> 3) * (dx >> 3) + (dy >> 3) * (dy >> 3)) * 8;
    n.ux = dx * 16384 / n.len; n.uy = dy * 16384 / n.len;
    n.cap = true;
    if(L.pend) {
        n.cap = (n.ux * L.p.ux + n.uy * L.p.uy) >> 14 < 15600;      /* (a turn of more than 18 degrees) */
        draw(&L.p, n.cap);
    }
    L.p = n;
    L.pend = true;
    L.ix = x; L.iy = y;
}
static void disc(int x, int y, int half)
{
    int R = half + 192;
    for(int r = (y - R + 255) >> 8; r <= (y + R) >> 8; r++) for(int c = (x - R + 255) >> 8; c <= (x + R) >> 8; c++)
        if(r >= 0 && r < L.h && c >= 0 && c < L.w) put(c, r, near_side(ln_area[0], half - root((c * 256 - x) * (c * 256 - x) + (r * 256 - y) * (r * 256 - y))));
}
/* from the pen to (x, y), 256ths: in dashes or dots when the style has them */
static void along(int x, int y)
{
    if(!L.gap) { go(x, y); return; }
    int x0 = L.dot ? L.p.x0 : L.ix, y0 = L.dot ? L.p.y0 : L.iy, dx = x - x0, dy = y - y0;
    int len = abs(dx) < 23000 && abs(dy) < 23000 ? root(dx * dx + dy * dy) : root((dx >> 3) * (dx >> 3) + (dy >> 3) * (dy >> 3)) * 8;
    if(len < 24) return;
    int all = L.on + L.gap;
    for(int s = 0; s < len; ) {
        int to = L.phase < L.on ? L.on : all, n = to - L.phase;
        bool on = L.phase < L.on;
        if(n > len - s) n = len - s;
        s += n;
        int X = x0 + (int)((int64_t)dx * s / len), Y = y0 + (int)((int64_t)dy * s / len);
        if(on) go(X, Y);
        L.phase += n;
        if(L.phase >= all) {
            L.phase = 0;
            if(L.dot) disc(X, Y, L.dot);
        }
        if(!L.dot && !on) { flush(); L.ix = X; L.iy = Y; }
    }
    if(L.dot) { L.p.x0 = x; L.p.y0 = y; }
    else if(L.phase >= L.on) flush();
}
static void pen(double x, double y)
{
    L.ix = (int)floor((x - L.x0) * 256 + .5); L.iy = (int)floor((y - L.y0) * 256 + .5);
    if(L.dot) { L.p.x0 = L.ix; L.p.y0 = L.iy; }
}

void ln_lift(void) { flush(); L.have = false; }
void ln_move(double x, double y)
{
    flush();
    L.x = x; L.y = y;
    L.have = true;
    if(fabs(x) < 4000 && fabs(y) < 4000) pen(x, y);
}
void ln_to(double x, double y)
{
    if(!L.have) { ln_move(x, y); return; }
    double lx = L.x, ly = L.y, a = L.x0 - 12, b = L.x0 + L.w + 11, t = L.y0 - 12, u = L.y0 + L.h + 11;
    L.x = x; L.y = y;
    bool in0 = lx >= a && lx <= b && ly >= t && ly <= u, in1 = x >= a && x <= b && y >= t && y <= u;
    if(in0 && in1) { along((int)floor((x - L.x0) * 256 + .5), (int)floor((y - L.y0) * 256 + .5)); return; }
    /* only the part of it by the box */
    double k0 = 0, k1 = 1, dx = x - lx, dy = y - ly;
    double const d[4] = { -dx, dx, -dy, dy }, q[4] = { lx - a, b - lx, ly - t, u - ly };
    for(int i = 0; i < 4 && k0 <= k1; i++) {
        if(d[i] == 0) { if(q[i] < 0) k0 = 2; continue; }
        double r = q[i] / d[i];
        if(d[i] < 0) { if(r > k0) k0 = r; } else if(r < k1) k1 = r;
    }
    if(k0 < k1) {
        if(k0 > 0) { flush(); pen(lx + k0 * dx, ly + k0 * dy); }
        along((int)floor((lx + k1 * dx - L.x0) * 256 + .5), (int)floor((ly + k1 * dy - L.y0) * 256 + .5));
    }
    if(!in1) flush();
}
void ln_dot(double x, double y)
{
    if(!(x > L.x0 - 9 && x < L.x0 + L.w + 9 && y > L.y0 - 9 && y < L.y0 + L.h + 9)) return;
    disc((int)floor((x - L.x0) * 256 + .5), (int)floor((y - L.y0) * 256 + .5), L.dot ? L.dot : L.half);
}

__attribute__((optimize("O2")))
void ln_end(void)
{
    flush();
    int fx = L.raw ? 0 : FR_X, fy = L.raw ? 0 : FR_Y;
    for(int y = 0; y < L.h; y++) {
        int l = L.l[y], r = L.r[y];
        uint8_t const *v = L.cov + y * L.w;
        uint16_t *to = L.to + DWIDTH * (fy + L.y0 + y) + fx + L.x0;
        for(int x = l; x <= r; x++) {
            int k = v[x];
            if(!k) continue;
            k = (k + 4) >> 3;
            if(k >= 31) to[x] = L.c;
            else if(k) to[x] = L.raw ? theme_mix32(L.c, to[x], k) : theme_blend(L.c, to[x], k);
        }
    }
    free(L.cov);
    L.cov = NULL;
}

bool ln_line(int const b[4], double x0, double y0, double x1, double y1, uint16_t c, int style)
{
    if(!ln_begin(b[0], b[1], b[2], b[3], c, style)) return false;
    ln_move(x0, y0); ln_to(x1, y1);
    ln_end();
    return true;
}
bool ln_arc(int const b[4], double cx, double cy, double r, double a0, double a1, uint16_t c, int style)
{
    if(!ln_begin(b[0], b[1], b[2], b[3], c, style)) return false;
    /* pieces that leave the circle by a 20th of a pixel at most, turned from one to the next */
    double st = r > 2 ? acos(1 - .05 / r) * 2 : .3;
    int n = (int)((a1 - a0) / st) + 1;
    if(n > 2000) n = 2000;
    double s = (a1 - a0) / n, cs = cos(s), sn = sin(s), x = r * cos(a0), y = r * sin(a0);
    ln_move(cx + x, cy - y);
    for(int i = 0; i < n; i++) {
        double t = x * cs - y * sn;
        y = x * sn + y * cs; x = t;
        ln_to(cx + x, cy - y);
    }
    ln_end();
    return true;
}
